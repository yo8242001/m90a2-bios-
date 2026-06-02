//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file
  This file contains FV before publishing hook

**/
#include <Token.h>
#include <AmiRomLayout.h>
#include "FitPeiProcessFvBeforePublishing.h"
#include <Library/TimerLib.h>

#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY) && (FV_BB_VERIFY_FV_AFTER_MEMORY == 1)
EFI_GUID ReserveBootGuardFvBbAfterMemHashKeyGuid = RESERVE_BOOT_GUARD_FV_BB_AFTER_MEM_HASH_KEY_FFS_FILE_RAW_GUID;
#endif

#if (defined INTEL_BOOT_GUARD_CHAIN_OF_TRUST_SUPPORT) && (INTEL_BOOT_GUARD_CHAIN_OF_TRUST_SUPPORT == 1)
EFI_GUID ReserveBootGuardFvMainHashKeyGuid = RESERVE_BOOT_GUARD_FV_MAIN_HASH_KEY_FFS_FILE_RAW_GUID;
#endif

#if (defined FV_BB_VERIFY_FV_AREA) && (FV_BB_VERIFY_FV_AREA == 1)
EFI_GUID ReserveBootGuardFvAreaHashKeyGuid = RESERVE_BOOT_GUARD_FV_AREA_HASH_KEY_FFS_FILE_RAW_GUID;
#endif

static EFI_PEI_PPI_DESCRIPTOR RecoveryModePpi = {
    EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
    &gEfiPeiBootInRecoveryModePpiGuid, NULL
};

static EFI_PEI_PPI_DESCRIPTOR SkipTPMStartDesc[] = {
    { (EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST), \
      &gSkipTpmStartupGuid, \
      NULL }
};
//**********************************************************************
/**
    Loads binary from RAW section of X firwmare volume


    @retval Buffer returns a pointer to allocated memory. Caller
        must free it when done.
    @retval Size returns the size of the binary loaded into the
        buffer.

**/
//**********************************************************************
EFI_STATUS
LocateBootGuardHashKey (
    IN EFI_PEI_SERVICES  **PpSv,
    IN EFI_GUID          *Guid,
    IN OUT VOID          **Buffer
)
{
    EFI_STATUS                    Status;
    EFI_FIRMWARE_VOLUME_HEADER    *pFV;
    UINTN                         FvNum=0;
    EFI_FFS_FILE_HEADER           *ppFile=NULL;
    BOOLEAN                       Found = FALSE;

    Status = (*PpSv)->FfsFindNextVolume (PpSv, FvNum, &pFV);

    while ( TRUE ) {
        Status = (*PpSv)->FfsFindNextVolume( PpSv, FvNum, &pFV );
        if ( EFI_ERROR( Status ) ) {
            return Status;
        }

        ppFile = NULL;

        while ( TRUE ) {
            Status = (*PpSv)->FfsFindNextFile( PpSv,
                                               EFI_FV_FILETYPE_FREEFORM,
                                               pFV,
                                               &ppFile );

            if ( Status == EFI_NOT_FOUND ) {
                break;
            }

            if (CompareGuid( &ppFile->Name, Guid )) {
                Found = TRUE;
                break;
            }
        }

        if ( Found ) {
            break;
        } else {
            FvNum++;
        }
    }

    Status = (*PpSv)->FfsFindSectionData( PpSv,
                                          EFI_SECTION_RAW,
                                          ppFile,
                                          Buffer );

    if ( EFI_ERROR( Status ) ) {
        return EFI_NOT_FOUND;
    }

    return Status;
}

/**
    ACM_Success
    Check if Boot Guard ACM Verify and Measured Boot success.

    @retval EFI_STATUS
**/

EFI_STATUS 
ACM_Success(
)
{
    UINT32  MsrValue;

    MsrValue = (UINT32) AsmReadMsr64 (MSR_BOOT_GUARD_SACM_INFO);
    if ( ((MsrValue & B_BOOT_GUARD_SACM_INFO_NEM_ENABLED) == B_BOOT_GUARD_SACM_INFO_NEM_ENABLED)  &&
         ((MsrValue & B_BOOT_GUARD_SACM_INFO_MEASURED_BOOT) == B_BOOT_GUARD_SACM_INFO_MEASURED_BOOT)  &&
         ((MsrValue & B_BOOT_GUARD_SACM_INFO_TPM_SUCCESS) == B_BOOT_GUARD_SACM_INFO_TPM_SUCCESS) ) {
        DEBUG((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] : ACM_TPMSuccess : EFI_SUCCESS\n"));
        return EFI_SUCCESS;
    }

    DEBUG((DEBUG_INFO,"[FitPeiProcessFvBeforePublishing.c] : ACM_TPMSuccess : EFI_UNSUPPORTED\n"));
    return EFI_UNSUPPORTED;
}

/**
    ACM_MeasuredBootS3Success
    Check if Boot Guard ACM Measured Boot success.

    @retval EFI_STATUS
**/

EFI_STATUS 
ACM_MeasuredBootSuccess(
)
{
    UINT32  MsrValue;

    MsrValue = (UINT32) AsmReadMsr64 (MSR_BOOT_GUARD_SACM_INFO);
    if ( ((MsrValue & B_BOOT_GUARD_SACM_INFO_MEASURED_BOOT) == B_BOOT_GUARD_SACM_INFO_MEASURED_BOOT)  &&
         ((MsrValue & B_BOOT_GUARD_SACM_INFO_TPM_SUCCESS) == B_BOOT_GUARD_SACM_INFO_TPM_SUCCESS) ) {
        DEBUG((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] : ACM_TPMS3Success : EFI_SUCCESS\n"));
        return EFI_SUCCESS;
    }

    DEBUG((DEBUG_INFO,"[FitPeiProcessFvBeforePublishing.c] : ACM_TPMS3Success : EFI_UNSUPPORTED\n"));
    return EFI_UNSUPPORTED;
}

/**
    ACM_PostSuccess
    Check if Boot Guard ACM Verify Boot success.

    @retval EFI_STATUS
**/

EFI_STATUS 
ACM_VerifyBootSuccess(
)
{
    UINT32  MsrValue;

    MsrValue = (UINT32) AsmReadMsr64 (MSR_BOOT_GUARD_SACM_INFO);
    if ((MsrValue & B_BOOT_GUARD_SACM_INFO_NEM_ENABLED) == B_BOOT_GUARD_SACM_INFO_NEM_ENABLED) {
        DEBUG((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] : ACM_VerifyBootSuccess : EFI_SUCCESS\n"));
        return EFI_SUCCESS;
    }

    DEBUG((DEBUG_INFO,"[FitPeiProcessFvBeforePublishing.c] : ACM_VerifyBootSuccess : EFI_UNSUPPORTED\n"));
    return EFI_UNSUPPORTED;
}

/**
    BootGuardVerificationForPeiToOtherFVArea
    handler.

    @retval PeiServices Pointer to PEI Services Table.
    @retval NotifyDesc Pointer to the descriptor for the Notification
        event that caused this function to execute.
    @retval Ppi Pointer to the PPI data associated with
        this function.

**/

#if (defined FV_BB_VERIFY_FV_AREA) && (FV_BB_VERIFY_FV_AREA == 1) 
BOOLEAN
BootGuardVerificationFVArea (
        IN      EFI_PEI_SERVICES          **PeiServices
)
{
    EFI_STATUS                             Status;
    UINTN                                  BootGuardHashDataSize = 0;
    UINTN                                  i;
    UINT8                                  CurrentBootGuardFvAreaHash256Val[32];    
    VOID                                   *BootGuardSha256Context;
    UINT8                                  *BootGuardOrgFvAreaHash256;
    RESERVE_BOOT_GUARD_FV_AREA_HASH_KEY    *ReserveBootGuardFvAreaHashKey;

    BootGuardHashDataSize = Sha256GetContextSize ();
    Status = ((*PeiServices)->AllocatePool) (PeiServices, BootGuardHashDataSize, &BootGuardSha256Context);
    if ( EFI_ERROR( Status ) ) {
        DEBUG ((DEBUG_ERROR, "[FitPeiProcessFvBeforePublishing.c] BootGuardVerificationFVArea :: AllocatePool is fail for BootGuardSha256Context\n"));
        return   FALSE;
    }

    BootGuardOrgFvAreaHash256 = AllocateZeroPool (sizeof(RESERVE_BOOT_GUARD_FV_AREA_HASH_KEY));
    if (BootGuardOrgFvAreaHash256 == NULL) {
        DEBUG ((DEBUG_ERROR, "[FitPeiProcessFvBeforePublishing.c] BootGuardVerificationFVArea :: AllocateZeroPool is fail for RESERVE_BOOT_GUARD_FV_AREA_HASH_KEY\n"));
        return FALSE;
    }

    Status  = LocateBootGuardHashKey(PeiServices ,&ReserveBootGuardFvAreaHashKeyGuid, &BootGuardOrgFvAreaHash256);
    if ( EFI_ERROR( Status ) ) {
        DEBUG ((DEBUG_ERROR, "[FitPeiProcessFvBeforePublishing.c] BootGuardVerificationFVArea :: LocateBootGuardHashKey is fail\n"));
        return   FALSE;
    }

    ReserveBootGuardFvAreaHashKey = (RESERVE_BOOT_GUARD_FV_AREA_HASH_KEY*)BootGuardOrgFvAreaHash256;

    for ( i = 0; i < sizeof(ReserveBootGuardFvAreaHashKey->BootGuardFvAreaHashKey0); i++ ) {
        DEBUG ((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] BootGuardVerificationFVArea :: BootGuardFVAreaHashKey0[%x]= %x.\n", i, ReserveBootGuardFvAreaHashKey->BootGuardFvAreaHashKey0[i]));
    }
    DEBUG ((DEBUG_INFO, "\n[FitPeiProcessFvBeforePublishing.c] BootGuardVerificationFVArea :: BootGuardFVAreaSegmentBase0= %x.\n", ReserveBootGuardFvAreaHashKey->BootGuardFvAreaSegmentBase0));
    DEBUG ((DEBUG_INFO, "\n[FitPeiProcessFvBeforePublishing.c] BootGuardVerificationFVArea :: BootGuardFVAreaSegmentSize0= %x.\n", ReserveBootGuardFvAreaHashKey->BootGuardFvAreaSegmentSize0));

    Sha256Init (BootGuardSha256Context);
    Sha256Update (BootGuardSha256Context, (UINT8 *)(ReserveBootGuardFvAreaHashKey->BootGuardFvAreaSegmentBase0), (UINTN)ReserveBootGuardFvAreaHashKey->BootGuardFvAreaSegmentSize0);
    Sha256Final (BootGuardSha256Context,  CurrentBootGuardFvAreaHash256Val);

    for ( i = 0; i < sizeof (CurrentBootGuardFvAreaHash256Val); i++ ) {
        DEBUG ((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] VerificationForPeiToOtherFVArea :: CurrentBootGuardFvAreaHash256Val[%x]= %x.\n", i, CurrentBootGuardFvAreaHash256Val[i]));
    }

    if ( CompareMem(ReserveBootGuardFvAreaHashKey->BootGuardFvAreaHashKey0, CurrentBootGuardFvAreaHash256Val, 32) ) {
        DEBUG ((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] FvArea Verify Fail.\n"));
        return   FALSE;

    }
    
    return  TRUE;
}
#endif

/**
    BootGuardVerificationForPeiToPeiAfterMemory
    handler.

    @retval PeiServices Pointer to PEI Services Table.
    @retval NotifyDesc Pointer to the descriptor for the Notification
        event that caused this function to execute.
    @retval Ppi Pointer to the PPI data associated with
        this function.

**/

#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY) && (FV_BB_VERIFY_FV_AFTER_MEMORY == 1) 
BOOLEAN
BootGuardVerificationBeforeFVAfterMemoryPublishing (
        IN      EFI_PEI_SERVICES          **PeiServices
)
{
    EFI_STATUS                             Status;
    UINTN                                  BootGuardHashDataSize = 0;
    UINTN                                  i;
    UINT8                                  CurrentBootGuardFvBbAfterMemHash256Val[32];    
    VOID                                   *BootGuardSha256Context;
    UINT8                                  *BootGuardOrgFvBbAfterMemHash256;
    RESERVE_BOOT_GUARD_FV_BB_AFTER_MEM_HASH_KEY    *ReserveBootGuardFvBbAfterMemHashKey;    
    
    BootGuardHashDataSize = Sha256GetContextSize ();
    Status = ((*PeiServices)->AllocatePool) (PeiServices, BootGuardHashDataSize, &BootGuardSha256Context);
    if ( EFI_ERROR( Status ) ) {
        DEBUG ((DEBUG_ERROR, "[FitPeiProcessFvBeforePublishing.c] BootGuardVerificationBeforeFVAfterMemoryPublishing :: AllocatePool is fail for BootGuardSha256Context\n"));
        return   FALSE;
    }

    BootGuardOrgFvBbAfterMemHash256 = AllocateZeroPool (sizeof(RESERVE_BOOT_GUARD_FV_BB_AFTER_MEM_HASH_KEY));
    if (BootGuardOrgFvBbAfterMemHash256 == NULL) {
        DEBUG ((DEBUG_ERROR, "[FitPeiProcessFvBeforePublishing.c] BootGuardVerificationBeforeFVAfterMemoryPublishing :: AllocateZeroPool is fail for RESERVE_BOOT_GUARD_FV_BB_AFTER_MEM_HASH_KEY\n"));
        return FALSE;
    }

    Status  = LocateBootGuardHashKey(PeiServices ,&ReserveBootGuardFvBbAfterMemHashKeyGuid, &BootGuardOrgFvBbAfterMemHash256);
    if ( EFI_ERROR( Status ) ) {
        DEBUG ((DEBUG_ERROR, "[FitPeiProcessFvBeforePublishing.c] BootGuardVerificationBeforeFVAfterMemoryPublishing :: LocateBootGuardHashKey is fail\n"));
        return   FALSE;
    }

    ReserveBootGuardFvBbAfterMemHashKey = (RESERVE_BOOT_GUARD_FV_BB_AFTER_MEM_HASH_KEY*)BootGuardOrgFvBbAfterMemHash256;

    for ( i = 0; i < sizeof(ReserveBootGuardFvBbAfterMemHashKey->BootGuardFvBbAfterMemHashKey0); i++ ) {
        DEBUG ((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] BootGuardVerificationBeforeFVAfterMemoryPublishing :: BootGuardFvBbAfterMemHashKey0[%x]= %x.\n", i, ReserveBootGuardFvBbAfterMemHashKey->BootGuardFvBbAfterMemHashKey0[i]));
    }
    DEBUG ((DEBUG_INFO, "\n[FitPeiProcessFvBeforePublishing.c] BootGuardVerificationBeforeFVAfterMemoryPublishing :: BootGuardFvBbAfterMemSegmentBase0= %x.\n", ReserveBootGuardFvBbAfterMemHashKey->BootGuardFvBbAfterMemSegmentBase0));
    DEBUG ((DEBUG_INFO, "\n[FitPeiProcessFvBeforePublishing.c] BootGuardVerificationBeforeFVAfterMemoryPublishing :: BootGuardFvBbAfterMemSegmentSize0= %x.\n", ReserveBootGuardFvBbAfterMemHashKey->BootGuardFvBbAfterMemSegmentSize0));

    Sha256Init (BootGuardSha256Context);
    Sha256Update (BootGuardSha256Context, (UINT8 *)(ReserveBootGuardFvBbAfterMemHashKey->BootGuardFvBbAfterMemSegmentBase0), (UINTN)ReserveBootGuardFvBbAfterMemHashKey->BootGuardFvBbAfterMemSegmentSize0);
    Sha256Final (BootGuardSha256Context,  CurrentBootGuardFvBbAfterMemHash256Val);

    for ( i = 0; i < sizeof (CurrentBootGuardFvBbAfterMemHash256Val); i++ ) {
        DEBUG ((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] BootGuardVerificationBeforeFVAfterMemoryPublishing :: CurrentBootGuardFvBbAfterMemHash256Val[%x]= %x.\n", i, CurrentBootGuardFvBbAfterMemHash256Val[i]));
    }

    if ( CompareMem(ReserveBootGuardFvBbAfterMemHashKey->BootGuardFvBbAfterMemHashKey0, CurrentBootGuardFvBbAfterMemHash256Val, 32) ) {
        DEBUG ((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] FvAfterMemory BootGuardFvBbAfterMemHashKey0 Verify Fail.\n"));
#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY_SUPPORT_TOPSWAP) && (FV_BB_VERIFY_FV_AFTER_MEMORY_SUPPORT_TOPSWAP == 1) 
        for ( i = 0; i < sizeof(ReserveBootGuardFvBbAfterMemHashKey->BootGuardFvBbAfterMemHashKey1); i++ ) {
            DEBUG ((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] BootGuardVerificationBeforeFVAfterMemoryPublishing :: BootGuardFvBbAfterMemHashKey1[%x]= %x.\n", i, ReserveBootGuardFvBbAfterMemHashKey->BootGuardFvBbAfterMemHashKey1[i]));
        }
        DEBUG ((DEBUG_INFO, "\n[FitPeiProcessFvBeforePublishing.c] BootGuardVerificationBeforeFVAfterMemoryPublishing :: BootGuardFvBbAfterMemSegmentBase1= %x.\n", ReserveBootGuardFvBbAfterMemHashKey->BootGuardFvBbAfterMemSegmentBase1));
        DEBUG ((DEBUG_INFO, "\n[FitPeiProcessFvBeforePublishing.c] BootGuardVerificationBeforeFVAfterMemoryPublishing :: BootGuardFvBbAfterMemSegmentSize1= %x.\n", ReserveBootGuardFvBbAfterMemHashKey->BootGuardFvBbAfterMemSegmentSize1));

        Sha256Init (BootGuardSha256Context);
        Sha256Update (BootGuardSha256Context, (UINT8 *)(ReserveBootGuardFvBbAfterMemHashKey->BootGuardFvBbAfterMemSegmentBase1), (UINTN)ReserveBootGuardFvBbAfterMemHashKey->BootGuardFvBbAfterMemSegmentSize1);
        Sha256Final (BootGuardSha256Context,  CurrentBootGuardFvBbAfterMemHash256Val);

        for ( i = 0; i < sizeof (CurrentBootGuardFvBbAfterMemHash256Val); i++ ) {
            DEBUG ((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] BootGuardVerificationBeforeFVAfterMemoryPublishing :: [1]CurrentBootGuardFvBbAfterMemHash256Val[%x]= %x.\n", i, CurrentBootGuardFvBbAfterMemHash256Val[i]));
        }

        if ( CompareMem(ReserveBootGuardFvBbAfterMemHashKey->BootGuardFvBbAfterMemHashKey1, CurrentBootGuardFvBbAfterMemHash256Val, 32) ) {
            DEBUG ((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] FvAfterMemory BootGuardFvBbAfterMemHashKey1 Verify Fail.\n"));
            return   FALSE;
        } else {
            DEBUG ((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] BootGuardFvBbAfterMemHash Verify Pass.\n"));
    		return   TRUE;
        }
#endif    
        return   FALSE;
    }
    
    return   TRUE;
}
#endif

/**
    BootGuardVerificationForPeiToDxeHandoffEndOfPei at end of Pei
    handler.

    @retval PeiServices Pointer to PEI Services Table.
    @retval NotifyDesc Pointer to the descriptor for the Notification
        event that caused this function to execute.
    @retval Ppi Pointer to the PPI data associated with
        this function.

**/

#if (defined INTEL_BOOT_GUARD_CHAIN_OF_TRUST_SUPPORT) && (INTEL_BOOT_GUARD_CHAIN_OF_TRUST_SUPPORT == 1)
BOOLEAN
BootGuardVerificationBeforeFVMianPublishing (
        IN      EFI_PEI_SERVICES          **PeiServices
)
{
    EFI_STATUS                             Status;
    UINTN                                  BootGuardHashDataSize = 0, i;
    UINT8                                  CurrentBootGuardFvMainHash256Val[32];
    VOID                                   *BootGuardSha256Context;
    UINT8                                  *BootGuardOrgFvMainHash256;
    RESERVE_BOOT_GUARD_FV_MAIN_HASH_KEY    *ReserveBootGuardFvMainHashKey;
            
    BootGuardHashDataSize = Sha256GetContextSize ();
    Status = ((*PeiServices)->AllocatePool) (PeiServices, BootGuardHashDataSize, &BootGuardSha256Context);
    if ( EFI_ERROR( Status ) ) {
        DEBUG ((DEBUG_ERROR, "[FitPeiProcessFvBeforePublishing.c] AllocatePool is fail for BootGuardSha256Context\n"));
        return   FALSE;
    }

    BootGuardOrgFvMainHash256 = AllocateZeroPool (sizeof(RESERVE_BOOT_GUARD_FV_MAIN_HASH_KEY));
    if (BootGuardOrgFvMainHash256 == NULL) {
        DEBUG ((DEBUG_ERROR, "[FitPeiProcessFvBeforePublishing.c] AllocateZeroPool is fail for RESERVE_BOOT_GUARD_FV_MAIN_HASH_KEY\n"));
        return FALSE;
    }

    Status  = LocateBootGuardHashKey(PeiServices ,&ReserveBootGuardFvMainHashKeyGuid, &BootGuardOrgFvMainHash256);
    if ( EFI_ERROR( Status ) ) {
        DEBUG ((DEBUG_ERROR, "[FitPeiProcessFvBeforePublishing.c] LocateBootGuardHashKey is fail\n"));
#if (defined INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION) && (INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION == 0)
        PeiServicesSetBootMode(BOOT_IN_RECOVERY_MODE);
        PeiServicesInstallPpi(&RecoveryModePpi);
        if(!PcdGetBool (AmiPcdForceShutdownOnFailedRecovery)){
            PcdSetBoolS(AmiPcdForceShutdownOnFailedRecovery,TRUE);            
        }
#endif
#if (defined INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION) && (INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION == 1)
        (*PeiServices)->ReportStatusCode (
                  PeiServices,
                  EFI_ERROR_CODE,                                          // Type
                  INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_POSTCODE,  // Value
                  0,
                  NULL,
                  NULL
        );
        PostCode (INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_POSTCODE);
        CpuDeadLoop ();
#endif          
        return   FALSE;;
    }

    ReserveBootGuardFvMainHashKey = (RESERVE_BOOT_GUARD_FV_MAIN_HASH_KEY*)BootGuardOrgFvMainHash256;

    for ( i = 0; i < sizeof(ReserveBootGuardFvMainHashKey->BootGuardFvMainHashKey); i++ ) {
        DEBUG ((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] BootGuardFvMainHashKey[%x]= %x.\n", i, ReserveBootGuardFvMainHashKey->BootGuardFvMainHashKey[i]));
    }
    Sha256Init (BootGuardSha256Context);
    for( i = 0; i < NUMBER_FVMAIN_SEGMAMENT; i++) {
        DEBUG ((DEBUG_INFO, "\n[BootGuardPei.c] BootGuardFvMainSegmentBase[%x]= %x.\n", i, ReserveBootGuardFvMainHashKey->BootGuardFvMainSegmentBase[i]));
        DEBUG ((DEBUG_INFO, "\n[BootGuardPei.c] BootGuardFvMainSegmentSize[%x]= %x.\n", i, ReserveBootGuardFvMainHashKey->BootGuardFvMainSegmentSize[i]));
        if ((ReserveBootGuardFvMainHashKey->BootGuardFvMainSegmentSize[i] != 0) && (ReserveBootGuardFvMainHashKey->BootGuardFvMainSegmentBase[i] != 0xFFFFFFFF)) {
            Sha256Update (BootGuardSha256Context, (UINT8 *)(ReserveBootGuardFvMainHashKey->BootGuardFvMainSegmentBase[i]), (UINTN)ReserveBootGuardFvMainHashKey->BootGuardFvMainSegmentSize[i]);
        }
    }
    Sha256Final (BootGuardSha256Context,  CurrentBootGuardFvMainHash256Val);

    for ( i = 0; i < sizeof (CurrentBootGuardFvMainHash256Val); i++ ) {
            DEBUG ((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] CurrentBootGuardFvMainHash256Val[%x]= %x.\n", i, CurrentBootGuardFvMainHash256Val[i]));
    }

    if ( CompareMem(ReserveBootGuardFvMainHashKey->BootGuardFvMainHashKey, CurrentBootGuardFvMainHash256Val, 32) ) {
        DEBUG ((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] FvMainHashKey Verify Fail.\n"));
#if (defined INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION) && (INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION == 0)
        PeiServicesSetBootMode(BOOT_IN_RECOVERY_MODE);
        PeiServicesInstallPpi(&RecoveryModePpi);
        if(!PcdGetBool (AmiPcdForceShutdownOnFailedRecovery)){
            PcdSetBoolS(AmiPcdForceShutdownOnFailedRecovery,TRUE);            
        }
#endif
#if (defined INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION) && (INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION == 1)
        (*PeiServices)->ReportStatusCode (
                  PeiServices,
                  EFI_ERROR_CODE,                                          // Type
                  INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_POSTCODE,  // Value
                  0,
                  NULL,
                  NULL
        );
        PostCode (INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_POSTCODE);
        CpuDeadLoop ();
#endif 
        return   FALSE;
    }
    return   TRUE;
}
#endif

/**
  This function 

  @param PeiServices Pointer to the Pointer to the Pei Services Table
  @param Area        Pointer to the RomArea being checked
  @param FvType      The attributes of the RomArea that is being checked

  @retval TRUE       Volume should be published

**/
BOOLEAN
FitPeiProcessFvBeforePublishing (
    IN EFI_PEI_SERVICES  **PeiServices,
    IN OUT AMI_ROM_AREA  *Area,
    IN     UINT32        FvType
)
{

    EFI_STATUS                             Status;
    EFI_BOOT_MODE                          BootMode;
#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY) && (FV_BB_VERIFY_FV_AFTER_MEMORY == 1)
    EFI_GUID                               FvAfterMemoryGuid = {0x14E428FA, 0x1A12, 0x4875, {0xB6, 0x37, 0x8B, 0x3C, 0xC8, 0x7F, 0xDF, 0x07}};
    BOOLEAN                                Verification = TRUE;
#endif
#if (defined INTEL_BOOT_GUARD_CHAIN_OF_TRUST_SUPPORT) && (INTEL_BOOT_GUARD_CHAIN_OF_TRUST_SUPPORT == 1)
    EFI_GUID                               FvMainGuid = {0x4F1C52D3, 0xD824, 0x4D2A, {0xA2, 0xF0, 0xEC, 0x40, 0xC2, 0x3C, 0x59, 0x16}};
#endif
    AMI_TCG_PEI_FUNCTION_OVERRIDE_PPI      *PpiOverride;

            
    if ( IsBootGuardSupported() == FALSE ) {
        return TRUE;
    }

    if ( (UINT32)AsmReadMsr64 (MSR_BOOT_GUARD_SACM_INFO) == 0 ) {
        DEBUG ((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] Boot Guard is disabled by Boot Guard Profile Configuration in the Intel Fitc\n"));
        return TRUE;
    }
    
    Status = PeiServicesGetBootMode (&BootMode);
    if ( EFI_ERROR( Status ) ) {
        DEBUG ((DEBUG_ERROR, "[FitPeiProcessFvBeforePublishing.c] Get Boot Mode is fail\n"));
        return   FALSE;
    }

    
    if ( BootMode == BOOT_ON_S3_RESUME ) {
        UINT32  u32TpmType;
        Status = ACM_MeasuredBootSuccess();
        u32TpmType = (UINT32)(UINTN)AsmReadMsr64 (MSR_BOOT_GUARD_SACM_INFO);
        u32TpmType >>=  1;
        u32TpmType &= 3;
        // Is fTPM?
        if (3 == u32TpmType)
        {
            DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] Request TPM locality 0 and Command Ready\n"));
            // Request TPM locality 0.
            *(UINT32*)(0xfed40000 + 0x08) = 0x01;
            MicroSecondDelay(CRB_DELAY_TIMEOUT);
            // Make sure TPM Command Ready State
            *(UINT32*)(0xfed40000 + 0x40) = 0x01;

        }
    } else {           
        Status = ACM_Success();
    }
    
    if(!EFI_ERROR(Status)){
        ///
        /// Install the Skip TpmStartup
        ///
        Status = (*PeiServices)->LocatePpi(
                     PeiServices,
                     &gSkipTpmStartupGuid,
                     0, NULL,
                     &PpiOverride);
        if(EFI_ERROR(Status)){
            DEBUG ((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c][%d] Locate Skip TPM Startup Ppi fail, install it.\n", __LINE__));
            Status = (*PeiServices)->InstallPpi(PeiServices, &SkipTPMStartDesc[0]);
            if(EFI_ERROR(Status)){
                DEBUG ((DEBUG_ERROR, "[FitPeiProcessFvBeforePublishing.c][%d] Failed to install Skip TPM Startup\n", __LINE__));
                return FALSE;
            }
        }
    }
        
    Status = ACM_VerifyBootSuccess();
    
#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY) && (FV_BB_VERIFY_FV_AFTER_MEMORY == 1)
    if(EFI_ERROR(Status))
        Verification = FALSE;  // if ACM verify IBB failed, skip this verification.
#if (defined INTEL_BOOT_GUARD_S3_VERIFY_ON_ACM_SKIP) && (INTEL_BOOT_GUARD_S3_VERIFY_ON_ACM_SKIP == 1)
    // During S3 resume, verification of IBB is only enforced on every 16th S3 resume. 
    // BIOS should ignore MSR 0x13A NEMEnable bit until Verified Boot is enforced. 
    if((BootMode == BOOT_ON_S3_RESUME) && (EFI_ERROR(Status)))
        Verification = TRUE;  // if ACM don't verify IBB on S3, still perform this verification.
#endif
    if(Verification){
        ///
        /// Verify FV_BB_AFTER_MEMORY
        ///
        if (CompareGuid(&FvAfterMemoryGuid, &Area->Guid)) { 
            // Move to BootGuardPeiFvAM.c
            // FvBB After Memory has been removed the PEI attribute which can make sure this Fv be published after EfiPeiMemoryDiscovered
            // DEBUG ((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] Verify FV_BB_AFTER_MEMORY.\n")); 
            // if(!BootGuardVerificationBeforeFVAfterMemoryPublishing(PeiServices)) return  FALSE;
#if (defined FV_BB_VERIFY_FV_AREA) && (FV_BB_VERIFY_FV_AREA == 1)
            DEBUG ((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] Verify FV_AREA.\n"));
            if(!BootGuardVerificationFVArea(PeiServices)) return FALSE; 
#endif             
        }          
    }
#endif //FV_BB_VERIFY_FV_AFTER_MEMORY
    
#if (defined INTEL_BOOT_GUARD_CHAIN_OF_TRUST_SUPPORT) && (INTEL_BOOT_GUARD_CHAIN_OF_TRUST_SUPPORT == 1)    
    if(BootMode != BOOT_ON_S3_RESUME && (!EFI_ERROR(Status))){
        ///
        /// Verify FV_MAIN
        ///
        if (CompareGuid(&FvMainGuid, &Area->Guid)) { 
            DEBUG ((DEBUG_INFO, "[FitPeiProcessFvBeforePublishing.c] Verify FV_MAIN.\n"));  
            if(!BootGuardVerificationBeforeFVMianPublishing(PeiServices)) return FALSE;

        }
    }
#endif //INTEL_BOOT_GUARD_CHAIN_OF_TRUST_SUPPORT
    
   return TRUE;
        
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

