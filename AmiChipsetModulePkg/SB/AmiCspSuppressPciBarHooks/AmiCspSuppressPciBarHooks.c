//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiCspSuppressPciBarHooks.c
    This file contains Suppress Specific Pci Devices Bar hooks for PCI Bus.

    @note

**/

//---------------------------------------------------------------------------
// Include(s)
//---------------------------------------------------------------------------
#include <Base.h>
#include <Uefi.h>
#include <Token.h>
#include <PciBus.h>
#include <Library/DebugLib.h>
#include <Protocol/AmiBoardInitPolicy.h>
#include <Protocol/LegacyBiosExt.h>
#include <Protocol/AmiCsmOpromPolicy.h>
#include <Library/AmiChipsetIoLib.h>
//---------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//---------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)

//---------------------------------------------------------------------------
// Variable and External Declaration(s)
//---------------------------------------------------------------------------
// Variable Declaration(s)
typedef struct _CSP_PCI_BAD_BAR {
    PCI_INCOMPATIBILITY_TYPE    IncompType;
    UINT16                      VendorId;
    UINT16                      DeviceId;
    UINT16                      BarOffset[PCI_MAX_BAR_NO];
} CSP_PCI_BAD_BAR;

/**
 Description:
  This file used for OEM increase Pci Bad Devices List table (Default).
  NOTE: Standard PCI Base Address Registers (Offset 10h - 24h)
 The Rule:
  1. IncompType is icBad64BitBar.
  2. If need to skip specific Pci Devices bar adjusting, please set its BarOffset is 0xFFFF.
**/
GLOBAL_REMOVE_IF_UNREFERENCED CSP_PCI_BAD_BAR mAmiSbBadPciDevList[] =
{
//-------------------------------------------------------------------------------------------------------------------------------------
// enum        | UINT16    | UINT16    | UINT16        | UINT16        | UINT16        | UINT16        | UINT16        | UINT16     
// IncompType; | VendorId; | DeviceId; | BarOffset[0]; | BarOffset[1]; | BarOffset[2]; | BarOffset[3]; | BarOffset[4]; | BarOffset[5];
//-------------------------------------------------------------------------------------------------------------------------------------
{icBad64BitBar,  0x55AA,     0xAA55,     0xFFFF,         0xFFFF,         0xFFFF,         0xFFFF,         0xFFFF,         0xFFFF      },
// Create Additional Pci Devices can override this table.
#include <AmiCspPciBadDevicesTable.h>
};

//---------------------------------------------------------------------------
/**
    This function decide to launch or not UEFI compatible  
    Option ROM
        
    @param Dev PCI Device.
  
    @retval BOOLEAN
        TRUE                     Launch UEFI Option ROM
        FALSE                   NOT Launch UEFI Option ROM
**/
STATIC BOOLEAN ExecuteUefiRom(PCI_DEV_INFO *Dev)
{
    EFI_STATUS Status;
    AMI_OPROM_POLICY_PROTOCOL *AmiOpromPolicyProtocol;
    AMI_CSM_OPROM_POLICY_PROTOCOL *AmiOpromPolicyByPciHandleProtocol;

    Status = pBS->LocateProtocol(&gAmiOpromPolicyProtocolGuid, NULL, (VOID**)&AmiOpromPolicyProtocol); 
    if(EFI_ERROR(Status))   //if CSM OptOut is disabled we should always launch UEFI OpROM
        return TRUE;

    Status = pBS->LocateProtocol(&gAmiCsmOpromPolicyProtocolGuid, NULL, (VOID**)&AmiOpromPolicyByPciHandleProtocol);
    if (!EFI_ERROR(Status) && Dev->Handle != NULL) {
        Status = AmiOpromPolicyByPciHandleProtocol->CheckOpromPolicy(AmiOpromPolicyByPciHandleProtocol, Dev->Handle);
        return (EFI_ERROR(Status)) ? FALSE : TRUE;
    }

    Status = AmiOpromPolicyProtocol->CheckUefiOpromPolicy(AmiOpromPolicyProtocol, Dev->Class.BaseClassCode);
    return (EFI_ERROR(Status)) ? FALSE : TRUE;
}

/**
    This function is called by PCI Bus Driver before configuring
    or disabling any PCI device. This function should examine the
    Vendor/Device ID or PCI Bus, Device and Function numbers to
    make sure it is not a south bridge device or any other device
    which should no be configured by PCI Bus Driver.

    @param *This - Pointer to ami board init protocol
    @param *Function - Pointer to Function
    @param *ParameterBlock - Pointer to ami board init parameter block

    @retval EFI_SUCCESS SKIP this device, do not touch
        PCI Command register.
    @retval EFI_UNSUPPORTED DON'T SKIP this device do complete
        enumeration as usual.
**/

EFI_STATUS 
EFIAPI 
CspPciBadDeviceOverride (
    IN VOID              *This,
    IN UINTN             *Function,
    IN OUT VOID          *ParameterBlock
)
{
    EFI_STATUS                          Status = EFI_UNSUPPORTED;
    //Update Standard parameter block
    AMI_BOARD_INIT_PARAMETER_BLOCK      *Args = (AMI_BOARD_INIT_PARAMETER_BLOCK*)ParameterBlock;
    PCI_DEV_INFO                        *PciDev;
    CSP_PCI_BAD_BAR                     *AmiSbBadPciDevice;
    UINTN                               PciDevCount;
    UINTN                               BarCount;
    UINTN                               mAmiSbBadPciDevCount = sizeof(mAmiSbBadPciDevList)/sizeof(CSP_PCI_BAD_BAR);

    //Check passed parameters first...
    if((This==NULL) || (*Function != 0) || (ParameterBlock==NULL) || (Args->Param1==NULL)){
        return EFI_INVALID_PARAMETER;
    }
    
    PciDev =  (PCI_DEV_INFO*)Args->Param1;

    for (PciDevCount = 0; PciDevCount < mAmiSbBadPciDevCount; PciDevCount++) {

        AmiSbBadPciDevice = &mAmiSbBadPciDevList[PciDevCount];
        //
        // Check Pci Device Vendor/Device ID, and the mission is suppress Device 64-Bit Bar
        //
        if ( (AmiSbBadPciDevice->IncompType == icBad64BitBar)
          && (PciDev->DevVenId.VenId == AmiSbBadPciDevice->VendorId)
          && (PciDev->DevVenId.DevId == AmiSbBadPciDevice->DeviceId) ) {

            DEBUG (( DEBUG_INFO, "AmiCspSuppressPciBarHooks: "));
            DEBUG (( DEBUG_INFO, "PCI Device is matched with list - VID:0x%04X DID:0x%04X : ", PciDev->DevVenId.VenId, PciDev->DevVenId.DevId ));

            //
            // Check the Standard PCI Device Bar Address numbers.
            //
            for (BarCount = 0; BarCount < PCI_MAX_BAR_NO; BarCount++) {

                if (AmiSbBadPciDevice->BarOffset[BarCount] == 0xFFFF) continue;
                DEBUG(( DEBUG_INFO, "0x%04X, ", PciDev->Bar[BarCount].Offset));
                if (PciDev->Bar[BarCount].Offset == AmiSbBadPciDevice->BarOffset[BarCount]) {
                    //
                    // Checking the allocate type and suppress to 32-Bit.
                    //
                    if (PciDev->Bar[BarCount].Type == tBarMmio64) {
                        PciDev->Bar[BarCount].Type = tBarMmio32;
                    } else if (PciDev->Bar[BarCount].Type == tBarMmio64pf){
#if defined(PCI_AMI_COMBINE_MEM_PMEM32) && (PCI_AMI_COMBINE_MEM_PMEM32 == 1)
                        PciDev->Bar[BarCount].Type = tBarMmio32;
#else
                        PciDev->Bar[BarCount].Type = tBarMmio32pf;
#endif
                    }
                    Status = EFI_SUCCESS;  // Devices are match in the bad list, system returns EFI_SUCCESS.
                }
            }
            DEBUG(( DEBUG_INFO, "%r \n", Status));
        }
    }

#if defined(CSM_SUPPORT) && (CSM_SUPPORT == 1)
    if (!ExecuteUefiRom(PciDev)) { // is Legacy VGA OpRom
        if (PciDev->Class.BaseClassCode == PCI_CL_DISPLAY ) {
            for (BarCount = 0; BarCount <= PCI_MAX_BAR_NO; BarCount++) {
                //
                // Because Legacy VGA OpRom is not support memory address 4G above, here is to prevent MMIO resource from locating 4G above.
                //
                if (PciDev->Bar[BarCount].Type == tBarMmio64) {
                    PciDev->Bar[BarCount].Type = tBarMmio32;
                } else if (PciDev->Bar[BarCount].Type == tBarMmio64pf){
#if defined(PCI_AMI_COMBINE_MEM_PMEM32) && (PCI_AMI_COMBINE_MEM_PMEM32 == 1)
                    PciDev->Bar[BarCount].Type = tBarMmio32;
#else
                    PciDev->Bar[BarCount].Type = tBarMmio32pf;
#endif
                }
                Status = EFI_SUCCESS;  // Devices are match in the bad list, system returns EFI_SUCCESS.
            }
        }
        return EFI_SUCCESS;
    }
#endif // End of CSM_SUPPORT

    return Status;
}
