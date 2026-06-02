//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************

/** @file AmiOemSsidLibSample.c
    This file contains code for Oem SSID Table hooks library function
    in the PEI stage

**/

#include <Efi.h>
#include <Token.h>
#include <AmiCspLib.h>
#include <Register/PchRegs.h>
#include <Library/ConfigBlockLib.h>
#include <Library/PeiServicesLib.h>
#include <Library/DebugLib.h>
#include <Library/PciSegmentLib.h>
#include <Ppi/SiPolicy.h>
#include <Ppi/NbPpi.h>
#include <Ppi/SbPpi.h>
#include <PolicyUpdateMacro.h>
#include <Library/PcieHelperLib.h>
#if FixedPcdGetBool(PcdFspModeSelection) == 1
#include <FspsUpd.h>
#endif

#define  FILTER_REG    0xFFFFFFFFFFFFFF00

STATIC
AMI_NB_PCI_SSID_TABLE_STRUCT
mNbSsidTable[] = {
  NB_PCI_DEVICES_SSID_TABLE
};

STATIC
AMI_SB_PCI_SSID_TABLE_STRUCT
mSbSsidTable[] = {
  SB_PCI_DEVICES_SSID_TABLE
};

VOID
GetPciDeviceLocation (
  IN  UINT64 PciAddress,
  OUT UINTN  *Bus,
  OUT UINTN  *Device,
  OUT UINTN  *Function
  )
{
  *Bus      = ((PciAddress >> 24) & 0xFF);
  *Device   = ((PciAddress >> 16) & 0x1F);
  *Function = ((PciAddress >>  8) & 0x07);
}

UINT16
GetSvidOffset (
  UINT64 PciCfgBase
  )
{
  UINT16    SvidOffset;
  UINT16    BccScc;
  UINT8     CapList;

  //
  // Get Svid offset
  //
  SvidOffset = 0;
  BccScc = PciSegmentRead16 (PciCfgBase + R_PCI_SCC_OFFSET);
  if (BccScc == ((PCI_CLASS_BRIDGE << 8) | PCI_CLASS_BRIDGE_P2P)) {
    CapList = PcieBaseFindCapId (PciCfgBase, PCI_CAP_ID_SUBSYSTEM_VENDOR);
    if (CapList != 0) {
      SvidOffset = CapList + R_PCIE_SUBSYSTEM_VENDOR_ID_OFFSET;
    }
  }
  if (SvidOffset == 0) {
    SvidOffset = PCI_SVID_OFFSET;
  }
  return SvidOffset;
}


/**
  This function performs SiConfig - Oem Ssid Table Update.

  @param PeiServices   The pointer to PeiServices
  @param SiPolicy      The Silicon Policy PPI instance
  @param FspsUpd       The pointer to FSP_S UPD.

  @retval EFI_SUCCESS  The function completed successfully
**/
EFI_STATUS
EFIAPI
UpdateSiConfigOemSsidTable (
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN OUT SI_POLICY_PPI  *SiPolicy,
    IN VOID               *FspsUpd
)
{
    EFI_STATUS                      Status;
#if FixedPcdGetBool(PcdFspModeSelection) == 0
    SI_CONFIG                       *SiConfig;
#endif
    UINT32                          OemTableIndex;
    UINTN                           Bus;
    UINTN                           Device;
    UINTN                           Function;
    AMI_PEI_SB_CUSTOM_PPI           *SbCustomPpi = NULL;
    AMI_PEI_NB_CUSTOM_PPI           *NbCustomPpi = NULL;
    AMI_NB_PCI_SSID_TABLE_STRUCT    *NbSsidTblPtr;
    AMI_SB_PCI_SSID_TABLE_STRUCT    *SbSsidTblPtr;
    EFI_PEI_PCI_CFG2_PPI            *PciCfg;
    UINT16                          Vid;
    UINT64                          PciCfgBase;
    UINT16                          SvidOffset;

    DEBUG((DEBUG_INFO, "UpdateSiConfigOemSsidTable() - START\n"));

    //
    // Get pointer to the PCI config PPI
    //
    PciCfg = (*PeiServices)->PciCfg;

#if FixedPcdGetBool(PcdFspModeSelection) == 0
    Status = GetConfigBlock ((VOID *) SiPolicy, &gSiConfigGuid, (VOID *) &SiConfig);
    ASSERT_EFI_ERROR (Status);

    if (EFI_ERROR(Status)) {
        return Status;
    }
#endif

    //
    // Skip SSID programming by RC 
    //
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.SiSkipSsidProgramming, SiConfig->SkipSsidProgramming, TRUE);

    //
    // Get Oem Ssid Tables from SDL default.
    //
    NbSsidTblPtr = (AMI_NB_PCI_SSID_TABLE_STRUCT*)(UINTN)mNbSsidTable;
    SbSsidTblPtr = (AMI_SB_PCI_SSID_TABLE_STRUCT*)(UINTN)mSbSsidTable;

    //
    // Get Oem Ssid Tables by CustomPpi. (If customer intsalled.)
    //
    Status = PeiServicesLocatePpi(&gAmiPeiSbCustomPpiGuid, 0, NULL, (VOID **)&SbCustomPpi);
    if ((Status == EFI_SUCCESS)
            && (SbCustomPpi->SsidTable != NULL)) {
        DEBUG((DEBUG_INFO, "SbCustomPpi->SsidTable is found.\n"));
        SbSsidTblPtr = SbCustomPpi->SsidTable;
    }

    Status = PeiServicesLocatePpi(&gAmiPeiNbCustomPpiGuid, 0, NULL, (VOID **)&NbCustomPpi);
    if ((Status == EFI_SUCCESS)
            && (NbCustomPpi->SsidTable != NULL)) {
        DEBUG((DEBUG_INFO, "NbCustomPpi->SsidTable is found.\n"));
        NbSsidTblPtr = NbCustomPpi->SsidTable;
    }

    //
    // Update Nb Ssid Table by Ami NB PCI SSID TABLE.
    //
    for (OemTableIndex = 0; OemTableIndex < SI_MAX_DEVICE_COUNT; OemTableIndex++) {

        if (NbSsidTblPtr[OemTableIndex].PciAddr == 0xFFFFFFFFFFFFFFFF) {
            break;
        }

        GetPciDeviceLocation(NbSsidTblPtr[OemTableIndex].PciAddr, &Bus, &Device, &Function);

        if (NbSsidTblPtr[OemTableIndex].Sid != 0xFFFFFFFF) {
            //
            // Example: AMI_NB_PCI_SSID_TABLE_STRUCT.Sid =  7270  8086
            //                                             SSDID SSVID
            //
            Status = PciCfg->Read(PeiServices, PciCfg, EfiPeiPciCfgWidthUint16,
                               NbSsidTblPtr[OemTableIndex].PciAddr,
                               &Vid);

            if ((Status == EFI_SUCCESS) && (Vid != 0xFFFF)) {
                PciCfgBase = PCI_SEGMENT_LIB_ADDRESS (0, Bus, Device, Function, 0);
                SvidOffset = GetSvidOffset (PciCfgBase);
                PciCfg->Write(PeiServices, PciCfg, EfiPeiPciCfgWidthUint32,
                          (NbSsidTblPtr[OemTableIndex].PciAddr | SvidOffset),
                          &NbSsidTblPtr[OemTableIndex].Sid);
            }
        }
    }

    //
    // Update Sb Ssid Table by Ami SB PCI SSID TABLE.
    //
    for (OemTableIndex = 0; OemTableIndex < SI_MAX_DEVICE_COUNT; OemTableIndex++) {

        if (SbSsidTblPtr[OemTableIndex].PciAddr == 0xFFFFFFFFFFFFFFFF) {
            break;
        }

        GetPciDeviceLocation(SbSsidTblPtr[OemTableIndex].PciAddr, &Bus, &Device, &Function);

        if (SbSsidTblPtr[OemTableIndex].Sid != 0xFFFFFFFF) {
            //
            // Example: AMI_SB_PCI_SSID_TABLE_STRUCT.Sid =  7270  8086
            //                                             SSDID SSVID
            //
            Status = PciCfg->Read(PeiServices, PciCfg, EfiPeiPciCfgWidthUint16,
                               SbSsidTblPtr[OemTableIndex].PciAddr,
                               &Vid);

            if ((Status == EFI_SUCCESS) && (Vid != 0xFFFF)) {
                PciCfgBase = PCI_SEGMENT_LIB_ADDRESS (0, Bus, Device, Function, 0);
                SvidOffset = GetSvidOffset (PciCfgBase); 
                PciCfg->Write(PeiServices, PciCfg, EfiPeiPciCfgWidthUint32,
                          (SbSsidTblPtr[OemTableIndex].PciAddr | SvidOffset),
                          &SbSsidTblPtr[OemTableIndex].Sid);
            }
        }
    }

    DEBUG((DEBUG_INFO, "UpdateSiConfigOemSsidTable() - END\n"));

    return EFI_SUCCESS;
}

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
