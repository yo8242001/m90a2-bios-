//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file NbPciDeviceInitRoutineLib.c
    This file provide whole NB devices Pci init routine for PciBus
    call out.

    This template just provide two example.
    If you want append or modify please follow below naming rule.

    1. Append CspNbPciInit prior to your particular device name.
    for example : CspNbPciInitPciRoot, CspNbPciInitXXX

**/
//*************************************************************************

#include <Token.h>
#include <AmiDxeLib.h>
#include <PciBus.h>
#include <PciHostBridge.h>
#include <SetupVariable.h>
#include <Protocol/PciRootBridgeIo.h>
#include <Protocol/PciIo.h>
#include <Protocol/AmiBoardInitPolicy.h>
#include <Library/AmiPciBusLib.h>
#include <Nb.h>
#include <Library/AmiNbMiscLib.h>
#include <Protocol/LegacyBiosExt.h>
#include <Protocol/AmiCsmOpromPolicy.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/PciLib.h>
#include <Library/DebugLib.h>

extern EFI_RUNTIME_SERVICES *pRS;
extern EFI_BOOT_SERVICES    *pBS;

typedef struct {
  BOOLEAN    isGetRomDone;
  ///
  /// The size, in bytes, of the ROM image.
  ///
  UINT64     RomSize;
  ///
  /// A pointer to the in memory copy of the ROM image. The PCI Bus Driver is responsible 
  /// for allocating memory for the ROM image, and copying the contents of the ROM to memory. 
  /// The contents of this buffer are either from the PCI option ROM that can be accessed 
  /// through the ROM BAR of the PCI controller, or it is from a platform-specific location. 
  /// The Attributes() function can be used to determine from which of these two sources 
  /// the RomImage buffer was initialized.
  /// 
  VOID       *RomImage;
} NB_PEGROM_TEMPORARY;

typedef VOID (*DEVICE_PARSER)(
  IN  PCI_DEV_INFO    *Device,
  IN  BOOLEAN     *PciOutOfResHit    
);

typedef enum {
  IGD               = 0,
  PEG,
  PCI,
  AUTO,
  SG,
  DISPLAY_DEVICE_MAX
} SETUP_PRIMARY_DISPLAY_SELECTION;

BOOLEAN  gAtleastOneVideoFound = FALSE;

STATIC BOOLEAN ExecuteUefiRom(PCI_DEV_INFO *Dev)
{
    EFI_STATUS Status;
    AMI_OPROM_POLICY_PROTOCOL *AmiOpromPolicyProtocol;
    AMI_CSM_OPROM_POLICY_PROTOCOL *AmiOpromPolicyByPciHandleProtocol;

    Status = pBS->LocateProtocol(&gAmiOpromPolicyProtocolGuid, NULL, (VOID**)&AmiOpromPolicyProtocol); 
    if(EFI_ERROR(Status))   //if CSM OptOut is disabled we should always launch UEFI OpROM
        return TRUE;

    Status = pBS->LocateProtocol(&gAmiCsmOpromPolicyProtocolGuid, NULL, (VOID**)&AmiOpromPolicyByPciHandleProtocol);
    if (!EFI_ERROR(Status)) {
        Status = AmiOpromPolicyByPciHandleProtocol->CheckOpromPolicy(AmiOpromPolicyByPciHandleProtocol, Dev->Handle);
        return (EFI_ERROR(Status)) ? FALSE : TRUE;
    }

    Status = AmiOpromPolicyProtocol->CheckUefiOpromPolicy(AmiOpromPolicyProtocol, Dev->Class.BaseClassCode);
    return (EFI_ERROR(Status)) ? FALSE : TRUE;
}

/**
    Check to see if this device uses this resource type

    @param *Device              Pointer to Device Data to check
    @param Type                 PCI BAR Type

    @retval BOOLEAN

**/
BOOLEAN 
DoesDeviceUseMmio (
  IN  PCI_DEV_INFO          *Device,
  IN  PCI_BAR_TYPE          Type
)
{
    UINT8                   BarIndex;

    for (BarIndex = 0; BarIndex <= PCI_MAX_BAR_NO; BarIndex++) {
        if (Device->Bar[BarIndex].Type == Type)
            return TRUE;
    }

    return FALSE;
}

/**
    Disable this device's Resources of the given type
    
    @param *Device              Pointer to Device Data to check
    @param Type                 PCI BAR Type

    @retval VOID       

**/
VOID 
DisableDevResourceType (
  IN  PCI_DEV_INFO              *Device,
  IN  PCI_BAR_TYPE              Type
)
{
    UINT8   BarIndex;

    for (BarIndex = 0; BarIndex <= PCI_MAX_BAR_NO; BarIndex++) {
        if (Device->Bar[BarIndex].Type == Type) {
            Device->Bar[BarIndex].Type = tBarUnused;
            Device->Bar[BarIndex].DiscoveredType = tBarUnused;
            Device->Bar[BarIndex].Base = 0;
            Device->Bar[BarIndex].Length = 0;
        }
    }
}

VOID 
EnableDisableResources (
  IN  PCI_DEV_INFO              *Device,
  IN  BOOLEAN                   *PciOutOfResHit
)
{
    EFI_STATUS                Status = EFI_SUCCESS;

    if (Device->Address.Addr.Bus == 0) {
        DEBUG ((DEBUG_INFO, "\n Bus 0 onboard Devices won't be SKIPPED\n"));
        return;   // Do not skip the device
    }else {
        if (Device->Class.BaseClassCode == PCI_CLASS_BRIDGE ) {       // this is the bridge device
            DEBUG ((DEBUG_INFO, "\nBridge Device won't be SKIPPED\n"));
            return ;    // Do not skip the device
        }
    }

    if (gAtleastOneVideoFound == TRUE) {
        if ((Device->Class.BaseClassCode == PCI_CLASS_DISPLAY && Device->Class.SubClassCode == PCI_CLASS_DISPLAY_VGA) ||
            (Device->Class.BaseClassCode == PCI_CLASS_DISPLAY && Device->Class.SubClassCode == PCI_CLASS_DISPLAY_OTHER) ||
            (Device->Class.BaseClassCode == PCI_CLASS_MEDIA && Device->Class.SubClassCode == PCI_CLASS_DISPLAY_VGA))
                Status = EFI_SUCCESS; // FLAG VGA Device for Disabling and SKIP THE VIDEO
    } else {
          if ((Device->Class.BaseClassCode == PCI_CLASS_DISPLAY && Device->Class.SubClassCode == PCI_CLASS_DISPLAY_VGA) ||
              (Device->Class.BaseClassCode == PCI_CLASS_DISPLAY && Device->Class.SubClassCode == PCI_CLASS_DISPLAY_OTHER) ||
              (Device->Class.BaseClassCode == PCI_CLASS_MEDIA && Device->Class.SubClassCode == PCI_CLASS_DISPLAY_VGA)) {
                  Status = EFI_UNSUPPORTED ; // Don't skip this device.
                  gAtleastOneVideoFound = TRUE;
              }
    }

    if (Status != EFI_SUCCESS) {
        DEBUG ((DEBUG_INFO, "Enabling the PCI device : VENDDORID = %x DEVICEID = %x\n", Device->DevVenId.VenId, Device->DevVenId.DevId));
        return;
    }

    // Does this device use  MMIO/IO?
    if (DoesDeviceUseMmio(Device, tBarMmio32) || DoesDeviceUseMmio(Device, tBarMmio32pf)||
        DoesDeviceUseMmio(Device, tBarIo16)|| DoesDeviceUseMmio(Device, tBarIo32)) {
            // yes, disable its  MMIO/IO
            DEBUG ((DEBUG_INFO, "Disabling the PCI device : BUS = %x DEVICE = %x FUNCTION = %x", Device->Address.Addr.Bus, Device->Address.Addr.Device, Device->Address.Addr.Function));
            DEBUG ((DEBUG_INFO, "VENDDORID = %x DEVICEID = %x\n", Device->DevVenId.VenId, Device->DevVenId.DevId));

            DisableDevResourceType (Device ,tBarIo16);
            DisableDevResourceType (Device ,tBarIo32);
            DisableDevResourceType (Device ,tBarMmio32);
            DisableDevResourceType (Device ,tBarMmio32pf);
            // Prevent UEFI driver/legacy OpROM from connecting/starting
            // SetAmiBdsConnectPolicyDisable(Device); 
            *PciOutOfResHit = TRUE;
    }
}

/**
    Execute passed in function on all devices behind this bridge.
    
    @param *Bridge              Pointer to Bridge Data
    @param Parser               Parsing Function
    @param *Context             Any data the parsing function needs

    @retval VOID       

**/
VOID 
ParseAllDevices(
  IN  PCI_BRG_INFO              *Bridge,
  IN  BOOLEAN                   *PciOutOfResHit,
  IN  DEVICE_PARSER             Parser
    )
{
    UINTN   Index;

    for (Index = 0; Index < Bridge->Bridge.ChildCount; Index++) {
        switch (Bridge->Bridge.ChildList[Index]->Type) {
            case  tPci2PciBrg:
            case  tPci2CrdBrg:
                //call recursively on next-level bridges
                ParseAllDevices ((PCI_BRG_INFO*)(Bridge->Bridge.ChildList[Index]),
                                PciOutOfResHit,
                                Parser);
            default:
                //call parse function on this device
                Parser (Bridge->Bridge.ChildList[Index],PciOutOfResHit);
        }
    }
}

/**
    Find Root Bridge of this device
    
    @param *Device              Pointer to device data

    @retval PCI_DEV_INFO        Pointer to Root bridge data  

**/
PCI_DEV_INFO *
GetRootBridge (
  IN  PCI_DEV_INFO      *Device
)
{
    if (Device->Type == tPciRootBrg) return Device;
    return GetRootBridge (Device->ParentBrg);
}

/**
    If there was a resource overflow, implement the following
    
    @param *Device             Current device (not necessarily problematic device)
    @param *PciOutOfResHit     Out of resource condition

    @retval EFI_STATUS          EFI_SUCCESS       
                                EFI_UNSUPPORTED

**/
EFI_STATUS 
EnableDisableDevices (
  IN  PCI_DEV_INFO              *Device,
  IN  BOOLEAN                   *PciOutOfResHit
)
{
    PCI_DEV_INFO                *RootBridge;
    EFI_HANDLE                  *Handle = NULL;
    
    RootBridge = GetRootBridge(Device);
    ParseAllDevices ((PCI_BRG_INFO*)RootBridge, PciOutOfResHit, EnableDisableResources);
    return EFI_UNSUPPORTED;
}

/**
    If there was a resource overflow, implement the following
    
    @param *Device             Current device (not necessarily problematic device)
    @param Count               Count of already disabled devices
    @param LowResType          MRES_TYPE - type of resource causing overflow
    @param *PciOutOfResHit     Out of resource condition

    @retval EFI_STATUS          EFI_SUCCESS       
                                EFI_UNSUPPORTED

**/
EFI_STATUS 
DefaultPciOutOfResourceHandling (
  IN  PCI_DEV_INFO              *Device,
  IN  UINTN                     Count,
  IN  UINTN                     LowResType,
  IN  BOOLEAN                   **PciOutOfResHit
    )
{
    EFI_STATUS                  Status = EFI_UNSUPPORTED;
    DEBUG ((DEBUG_INFO,"In DefaultPciOutOfResourceHandling(): LowResType : %lx \n", LowResType));
    Status =  EnableDisableDevices (Device,*PciOutOfResHit);
    gAtleastOneVideoFound = FALSE;
    
    return Status;
}

/**

    An OEM Device at PEG0 PEG1 PEG2 callback Function Sample
        
    @param  AMI_BOARD_INIT_PROTOCOL*
            UINTN*
            AMI_BOARD_INIT_PARAMETER_BLOCK*

    @retval EFI_STATUS
**/
EFI_STATUS 
EFIAPI
CspNbPciInitPegSlots (
    IN AMI_BOARD_INIT_PROTOCOL               *This,
    IN UINTN                                 *Function,
    IN OUT AMI_BOARD_INIT_PARAMETER_BLOCK    *ParameterBlock
)
{
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args      = ParameterBlock;
    PCI_INIT_STEP                   InitStep   = (PCI_INIT_STEP)Args->InitStep;
    PCI_DEV_INFO                    *dev       = (PCI_DEV_INFO*)Args->Param1;
    EFI_STATUS                      Status     = EFI_UNSUPPORTED;
    EFI_PCI_IO_PROTOCOL             *PciIo     = &dev->PciIo;
    SA_SETUP                        SaSetup;
    UINTN                           VariableSize;
    UINT32                          VarAttributes = 0;
    STATIC NB_PEGROM_TEMPORARY      PegRom_Temporary;
    UINTN                           *Count;
    UINTN                           LowResType;
    BOOLEAN                         *PciOutOfResHit;

    //---------------------------------
    // Check if parameters passed are VALID.
    if( Args->Signature != AMI_PCI_PARAM_SIG ) return EFI_INVALID_PARAMETER;
    if( InitStep >= isPciMaxStep ) return EFI_INVALID_PARAMETER;

    //
    // Check if the module is enabled in Setup; if not - return EFI_UNSUPPORTED
    //
    if(!pRS || !pBS) return EFI_UNSUPPORTED;

    //
    // Get Setup Data.
    //
    VariableSize = sizeof(SA_SETUP);
    Status = pRS->GetVariable (
                    L"SaSetup",
                    &gSaSetupVariableGuid,
                    &VarAttributes,
                    &VariableSize,
                    &SaSetup
                    );
    ASSERT_EFI_ERROR(Status);

    if (EFI_ERROR(Status)) {
        return EFI_UNSUPPORTED;
	}

    Status = EFI_UNSUPPORTED;
    // ==========================
    // !!!  Porting required !!!!
    // ==========================
    if (InitStep == isPciSkipDevice) {
        DEBUG((DEBUG_INFO, " isPciSkipDevice Condition.\n"));
    } // isPciSkipDevice

    if (InitStep == isPciSetAttributes) {
        DEBUG((DEBUG_INFO, " isPciSetAttributes Condition.\n"));
    } // isPciSetAttributes

    if (InitStep == isPciGetSetupConfig) {
        DEBUG((DEBUG_INFO, " isPciGetSetupConfig Condition.\n"));
    } // isPciGetSetupConfig

    if (InitStep == isPciQueryDevice) {
        DEBUG((DEBUG_INFO, " isPciQueryDevice Condition.\n"));
    } // isPciQueryDevice

    if (InitStep == isPciGetOptionRom) {
        DEBUG((DEBUG_INFO, " isPciGetOptionRom Condition.\n"));
        if( ExecuteUefiRom(dev) ) { // EFI
          if((dev->Class.BaseClassCode == PCI_CL_DISPLAY) && (dev->Class.SubClassCode == PCI_CL_DISPLAY_SCL_VGA)) {
            if ( (SaSetup.PrimaryDisplay == SG)
#if defined(IGFX_DGPU_DISPLAY_DUPLICATE) && (IGFX_DGPU_DISPLAY_DUPLICATE == 0)
              || (SaSetup.PrimaryDisplay == IGD)
#endif
            ) {
                //
                // Let Pci RomImage and its size pass to a temporary space.
                //
                PegRom_Temporary.RomImage = PciIo->RomImage;
                PegRom_Temporary.RomSize = PciIo->RomSize;
                PegRom_Temporary.isGetRomDone = TRUE;

                //
                // Clear RomImage and its size, then PciBus driver will not execute its OptionRom.
                //
                PciIo->RomImage = NULL;
                PciIo->RomSize = 0;
                Status = EFI_SUCCESS;
            }
          }
        } // if( ExecuteUefiRom(dev) )
    } // isPciGetOptionRom

    if (InitStep == isPciProgramDevice) {
        DEBUG((DEBUG_INFO, " isPciProgramDevice Condition.\n"));
        if(ExecuteUefiRom(dev)) { // EFI
          if((dev->Class.BaseClassCode == PCI_CL_DISPLAY) && (dev->Class.SubClassCode == PCI_CL_DISPLAY_SCL_VGA)) {
            if ((SaSetup.PrimaryDisplay == SG) && (PegRom_Temporary.isGetRomDone)) { 
              //
              // Restore Pci RomImage and Size from temporary space.
              //
              PciIo->RomImage = PegRom_Temporary.RomImage;
              PciIo->RomSize = PegRom_Temporary.RomSize;

              //
              // Clear Temporary data.
              //
              PegRom_Temporary.isGetRomDone = FALSE;
              PegRom_Temporary.RomImage = NULL;
              PegRom_Temporary.RomSize = 0;

              Status = EFI_SUCCESS;
            }
          }
        } // if( ExecuteUefiRom(dev) )
    } // isPciProgramDevice

    if (InitStep == isPciOutOfResourcesCheck) {
        DEBUG((DEBUG_INFO, " isPciOutOfResourcesCheck Condition.\n"));
        DEBUG ((DEBUG_INFO,"%a:isPciOutOfResourcesCheck\n", __FUNCTION__));

        Count = (UINTN*)Args->Param2;
        LowResType = (UINTN)*((MRES_TYPE *)Args->Param3);
        PciOutOfResHit = (BOOLEAN*)Args->Param4;
        Status = DefaultPciOutOfResourceHandling (dev,*Count,LowResType,&PciOutOfResHit);

#if defined (AUTO_ENABLE_ABOVE_4G_PCI_DECODE_IN_OUT_OF_RESOURCES) && AUTO_ENABLE_ABOVE_4G_PCI_DECODE_IN_OUT_OF_RESOURCES == 1
        if (LowResType > rtIo32) {
          if (SaSetup.EnableAbove4GBMmio == 0) {
            DEBUG((DEBUG_INFO,"Enable above 4G decode\n"));
            SaSetup.EnableAbove4GBMmio = 1;
            Status = pRS->SetVariable (L"SaSetup", &gSaSetupVariableGuid, VarAttributes, sizeof(SA_SETUP), &SaSetup);
            DEBUG((DEBUG_INFO,"System reset for new config\n"));
            if (!EFI_ERROR(Status))   pRS->ResetSystem (EfiResetCold, EFI_SUCCESS, 0, NULL);
          }
        }
#endif
    } // isPciOutOfResourcesCheck

    return Status;
}
