//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file CrbPei.c
    This file contains code for Chipset Reference Board Template
    initialization in the PEI stage

**/

//----------------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------------
#include <Efi.h>
#include <Pei.h>
#include <Token.h>
#include <AmiPeiLib.h>
#include <Ppi/CrbInfo.h>
#include <Library/PciLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/PeiServicesLib.h>
#include <Library/AmiCspFlashLib.h>

#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY) && (FV_BB_VERIFY_FV_AFTER_MEMORY == 1)  
EFI_STATUS
BootGuardVerificationForPeiToPeiAfterMem(
    CONST EFI_PEI_SERVICES **PeiServices
);
#endif
//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)
UINT8
EFIAPI
CrbPeiGetChipsetVendorNo (
  IN  CONST AMI_PEI_CRBINFO_PPI  *This
);

UINT32
EFIAPI
CrbPeiGetCpuId (
  IN  CONST AMI_PEI_CRBINFO_PPI  *This
);

UINT32
EFIAPI
CrbPeiGetNorthBridgePciId (
  IN  CONST AMI_PEI_CRBINFO_PPI  *This
);

UINT32
EFIAPI
CrbPeiGetSouthBridgePciId (
  IN  CONST AMI_PEI_CRBINFO_PPI  *This
);

CHAR8*
EFIAPI
CrbPeiGetProjectId (
  IN  CONST AMI_PEI_CRBINFO_PPI  *This
);

UINT16
EFIAPI
CrbPeiGetBiosRevision (
  IN  CONST AMI_PEI_CRBINFO_PPI  *This
);

EFI_STATUS
EFIAPI
PeiMemoryDiscoveredNotify (
  IN EFI_PEI_SERVICES          **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDesc,
  IN VOID                      *Ppi
);

//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
// Variable Declaration(s)
CHAR8 ProjectTag[6] = CONVERT_TO_STRING(CRB_PROJECT_TAG);

// GUID Definition(s)

// PPI Definition(s)
AMI_PEI_CRBINFO_PPI gAmiCrbInforPpi = {
    CrbPeiGetChipsetVendorNo,
    CrbPeiGetCpuId,
    CrbPeiGetNorthBridgePciId,
    CrbPeiGetSouthBridgePciId,
    CrbPeiGetProjectId,
    CrbPeiGetBiosRevision,
};

// Function Definition(s)

// PPI that are installed
static EFI_PEI_PPI_DESCRIPTOR gCrbPpiList[] =
{
    {
        (EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
        &gAmiPeiCrbInfoPpiGuid,
        &gAmiCrbInforPpi
    }
};

// PPI that are notified
EFI_PEI_NOTIFY_DESCRIPTOR gPeiMemoryDiscoveredNotifyDesc = {
  (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
  &gEfiPeiMemoryDiscoveredPpiGuid,
  PeiMemoryDiscoveredNotify
};
//----------------------------------------------------------------------------

/**
    Provide the chipset vendor number.

    @param VOID

    @retval 0 Unknown.
    @retval 1 Intel.
    @retval 2 AMD.

    @note  .
**/
UINT8
EFIAPI
CrbPeiGetChipsetVendorNo (
  IN  CONST AMI_PEI_CRBINFO_PPI  *This
  )
{
/*
    UINT32      Index;
    UINT32      RegisterEax;
    UINT32      RegisterEbx;
    UINT32      RegisterEcx;
    UINT32      RegisterEdx;
    // Intel
    // EBX 756E6547 "uneG"
    // ECX 6C65746E "letn"
    // EDX 49656e69 "Ieni"
    // AMD
    //EBX 68747541 "htuA"
    //ECX 444D4163 "DMAc"
    //EDX 69746E65 "itne"
    CHAR8 CONST Intel[6] = "letnI";
    CHAR8 CONST Amd[4] = "DMA";
    CHAR8 MyString[5];
    UINT8 CpuString;
    UINT8 ChipsetVendorNo = 0;

    Index = 0;
    Index = AsmCpuid(Index, &RegisterEax, &RegisterEbx, &RegisterEcx, &RegisterEdx);
    CpuString = (UINT8)(RegisterEdx >> 24);
    MyString[4] = (CHAR8)CpuString;
    CpuString = (UINT8)(RegisterEcx & 0xFF);
    MyString[3] = (CHAR8)CpuString;
    CpuString = (UINT8)((RegisterEcx >> 8) & 0xFF);
    MyString[2] = (CHAR8)CpuString;
    CpuString = (UINT8)((RegisterEcx >> 16) & 0xFF);
    MyString[1] = (CHAR8)CpuString;
    CpuString = (UINT8)((RegisterEcx >> 24) & 0xFF);
    MyString[0] = (CHAR8)CpuString;

    if (CompareMem(MyString, Intel, 5) == 0) {
        ChipsetVendorNo = 1;
    } else if (CompareMem(MyString, Amd, 3) == 0) {
        ChipsetVendorNo = 2;
    }
*/
    // It's Intel platform.
    return 1;
}

/**
    Provide the CPU ID.

    @param
        AMI_PEI_CRBINFO_PPI   *This

    @retval EAX : Version Information (Type, Family, Model, and Stepping ID)

    @note  .
**/
UINT32
EFIAPI
CrbPeiGetCpuId (
  IN  CONST AMI_PEI_CRBINFO_PPI     *This
  )
{
    UINT32  Index = 1;
    UINT32  RegisterEax = (UINT32)-1;
    // EAX : Version Information (Type, Family, Model, and Stepping ID)
    Index = AsmCpuid(Index, &RegisterEax, NULL, NULL, NULL);
    return RegisterEax;
}

/**
    Provide the PCI DID/VID of the north bridge.

    @param VOID

    @retval -1 - Undefined.
    @retval others PCI DID/VID.

    @note  .
**/
UINT32
EFIAPI
CrbPeiGetNorthBridgePciId (
  IN  CONST AMI_PEI_CRBINFO_PPI  *This
  )
{
    UINT32 PciId = (UINT32)-1;

    if (This->GetChipsetVendorNo(This) == 1) {
        PciId = PciRead32(PCI_LIB_ADDRESS(0, 0, 0, 0));
    } else if (This->GetChipsetVendorNo(This) == 2) {
        PciId = PciRead32(PCI_LIB_ADDRESS(0, 0, 0, 0));
    }

    return PciId;
}

/**
    Provide the PCI DID/VID of the south bridge.

    @param VOID

    @retval -1 - Undefined.
    @retval others PCI DID/VID.

    @note  .
**/
UINT32
EFIAPI
CrbPeiGetSouthBridgePciId (
  IN  CONST AMI_PEI_CRBINFO_PPI  *This
  )
{
    UINT32 PciId = (UINT32)-1;

    if (This->GetChipsetVendorNo(This) == 1) {
        PciId = PciRead32(PCI_LIB_ADDRESS(0, 31, 0, 0));
    } else if (This->GetChipsetVendorNo(This) == 2){
        PciId = PciRead32(PCI_LIB_ADDRESS(0, 20, 0, 0));
    }

    return PciId;
}

/**
    Provide the project ID.

    @param VOID

    @retval NULL Undefined / error.
    @retval others Project ID.

    @note  .
**/
CHAR8*
EFIAPI
CrbPeiGetProjectId (
  IN  CONST AMI_PEI_CRBINFO_PPI  *This
  )
{
    return ProjectTag;
}

/**
    Provide the BIOS revision.

    @param VOID

    @retval -1 - Undefined / error.
    @retval others BIOS revision.

    @note  .
**/
UINT16
EFIAPI
CrbPeiGetBiosRevision (
  IN  CONST AMI_PEI_CRBINFO_PPI  *This
  )
{
    return (CRB_PROJECT_MAJOR_VERSION << 8) | CRB_PROJECT_MINOR_VERSION;
}

/**
    Function that will force the system into recovery mode

    @param PeiServices Pointer to the Pointer to the Pei Services Table
**/
VOID InitRecovery(
    IN EFI_PEI_SERVICES **PeiServices
)
{
    static EFI_PEI_PPI_DESCRIPTOR RecoveryModePpi = {
        EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
        &gEfiPeiBootInRecoveryModePpiGuid, NULL
    };

    EFI_BOOT_MODE BootMode;
    EFI_STATUS Status;

    Status = (*PeiServices)->GetBootMode(PeiServices, &BootMode);

    if(EFI_ERROR(Status) || (BootMode != BOOT_IN_RECOVERY_MODE)) {
        (*PeiServices)->SetBootMode(PeiServices, BOOT_IN_RECOVERY_MODE);
        (*PeiServices)->InstallPpi(PeiServices, &RecoveryModePpi);
        PEI_PROGRESS_CODE(PeiServices, PEI_RECOVERY_AUTO);
    }
}

/**
This function is called after PEI core discover memory and finish migration.

@param[in] PeiServices    Pointer to PEI Services Table.
@param[in] NotifyDesc     Pointer to the descriptor for the Notification event that
caused this function to execute.
@param[in] Ppi            Pointer to the PPI data associated with this function.

@retval EFI_STATUS        Always return EFI_SUCCESS
**/
EFI_STATUS
EFIAPI
PeiMemoryDiscoveredNotify (
  IN EFI_PEI_SERVICES          **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDesc,
  IN VOID                      *Ppi
  )
{  
    DEBUG((DEBUG_INFO, "CrbPei PeiMemoryDiscoveredNotify()\n"));
#if defined(FSP_WRAPPER_ENABLE) && (FSP_WRAPPER_ENABLE == 1)
    EFI_STATUS      Status;
    EFI_BOOT_MODE   BootMode;
    BOOLEAN         PublicFvBbAfterMemory = TRUE;            
#endif

#if defined(FSP_WRAPPER_ENABLE) && (FSP_WRAPPER_ENABLE == 1)
    Status = PeiServicesGetBootMode(&BootMode);
    ASSERT_EFI_ERROR(Status);
    
    if (BootMode != BOOT_ON_S3_RESUME) {
#ifdef FV_BB_AFTER_MEMORY_BACKUP_ADDRESS
{
        EFI_FIRMWARE_VOLUME_HEADER *FvHdr = (EFI_FIRMWARE_VOLUME_HEADER*)FV_BB_AFTER_MEMORY_BACKUP_ADDRESS;

        if (IsTopSwapOn()) {
            if (FvHdr->Signature == EFI_FVH_SIGNATURE) {
                DEBUG((DEBUG_INFO, "Setting PcdFvAfterMemorybaseAddress to :%x \n",FV_BB_AFTER_MEMORY_BACKUP_ADDRESS));
                PcdSetEx32S(&gCrbPkgTokenSpaceGuid, PcdFvAfterMemorybaseAddress, FV_BB_AFTER_MEMORY_BACKUP_ADDRESS);
			}else {
			    DEBUG((DEBUG_INFO, "Setting PcdFaultTolerancePublishOriFvFlag\n"));
                PcdSetEx8S(&gIntelFitPkgTokenSpaceGuid, PcdFaultTolerancePublishOriFvFlag, 1);
			}
        }
}
#endif
#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY) && (FV_BB_VERIFY_FV_AFTER_MEMORY == 1)  
        Status = BootGuardVerificationForPeiToPeiAfterMem(PeiServices);
        DEBUG((DEBUG_INFO, "BootGuardVerificationForPeiToPeiAfterMem Status = %r\n", Status));
        if ((Status != EFI_SUCCESS) && (Status != EFI_UNSUPPORTED)) {
            PublicFvBbAfterMemory = FALSE;
        }
#endif
    }
    
    if (PublicFvBbAfterMemory == TRUE) {
        PeiServicesInstallFvInfo2Ppi(
                &(((EFI_FIRMWARE_VOLUME_HEADER *)(UINTN) PcdGetEx32(&gCrbPkgTokenSpaceGuid, PcdFvAfterMemorybaseAddress))->FileSystemGuid),
                (VOID *) (UINTN) PcdGetEx32(&gCrbPkgTokenSpaceGuid, PcdFvAfterMemorybaseAddress),
                PcdGetEx32(&gCrbPkgTokenSpaceGuid, PcdFvAfterMemorysize),
                NULL,
                NULL,
                0
                );
    }
#endif

    return EFI_SUCCESS;
}

/**
    This function is the entry point for this PEI. This function
    initializes the chipset CRB

    @param FfsHeader   Pointer to the FFS file header
    @param PeiServices Pointer to the PEI services table

    @retval Return Status based on errors that occurred while waiting for
        time to expire.

    @note  This function could initialize CRB for anything.

**/

EFI_STATUS EFIAPI CrbPeiInit (
    IN       EFI_PEI_FILE_HANDLE   FileHandle,
    IN CONST EFI_PEI_SERVICES     **PeiServices )
{
    EFI_STATUS  Status;

    Status = (*PeiServices)->InstallPpi(PeiServices, &gCrbPpiList[0]);
    ASSERT_EFI_ERROR (Status);
    
    Status = (*PeiServices)->NotifyPpi(PeiServices, &gPeiMemoryDiscoveredNotifyDesc);
    ASSERT_EFI_ERROR(Status);

    return EFI_SUCCESS;
}

