//*************************************************************************
//*************************************************************************
//**                                                                     **
//**  (C)Copyright 1985-2019, American Megatrends International LLC.     **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
/** @file BootGuardPei.c
    Chain of trust for Pei

**/
//*************************************************************************

#include "BootGuardPei.h"
#include <CpuRegs.h>
#include <Library/TimerLib.h>
#include <Library/MtrrLib.h>
#include <Register/ArchitecturalMsr.h>
#include <Register/Cpuid.h>
//EIP578088 [Lenovo][USI][M90a-2] Support NIST BIOS Self-healing. >>++
//LVIF_Files_Override_EC_RoT_Start
#if defined (LenovoSelfhealingEC_RoT_SUPPORT) && (LenovoSelfhealingEC_RoT_SUPPORT == 1)
#include <Library/EcrotCmdLib.h>
#endif
//LVIF_Files_Override_EC_RoT_End
//EIP578088 [Lenovo][USI][M90a-2] Support NIST BIOS Self-healing. <<++

#if defined (TCG2_VERSION) && (TCG2_VERSION < 13)
#define AMI_SKIP_TPM_STARTUP_GUID \
    { 0x6ee1b483, 0xa9b8, 0x4eaf, 0x9a, 0xe1, 0x3b, 0x28, 0xc5, 0xcf, 0xf3,\
      0x6b}
EFI_GUID            gSkipTpmStartupGuid = AMI_SKIP_TPM_STARTUP_GUID;
#endif

#ifndef CRB_DELAY_TIMEOUT
#define CRB_DELAY_TIMEOUT 100
#endif

STATIC
EFI_STATUS
EFIAPI
BootGuardHandleTpm (
    IN  EFI_PEI_SERVICES            **PeiServices,
    IN  EFI_PEI_NOTIFY_DESCRIPTOR   *NotifyDesc,
    IN  VOID                        *Ppi
);

static EFI_PEI_NOTIFY_DESCRIPTOR  mBootModePpi[] =
{
        { EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK |  EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
          &gEfiPeiMasterBootModePpiGuid,//&gMasterBootModeGuid,
          BootGuardHandleTpm
        },
};

#if (defined INTEL_BOOT_GUARD_CHAIN_OF_TRUST_SUPPORT) && (INTEL_BOOT_GUARD_CHAIN_OF_TRUST_SUPPORT == 1)
STATIC
EFI_STATUS
EFIAPI
BootGuardVerificationForPeiToDxeHandoffEndOfPei (
    IN      CONST EFI_PEI_SERVICES          **PeiServices,
    IN      EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDesc,
    IN      VOID                      *Ppi
);

EFI_GUID ReserveBootGuardFvMainHashKeyGuid = RESERVE_BOOT_GUARD_FV_MAIN_HASH_KEY_FFS_FILE_RAW_GUID;

STATIC EFI_PEI_NOTIFY_DESCRIPTOR  BootGuardVerificationForPeiToDxeHandoffEndOfPeiNotifyDesc = {
    (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
    &BOOTGUARD_FVMAIN_NOTIFY_GUID,
    (EFI_PEIM_NOTIFY_ENTRY_POINT)BootGuardVerificationForPeiToDxeHandoffEndOfPei
};
#endif

#if (defined FV_BB_VERIFY_FV_AREA) && (FV_BB_VERIFY_FV_AREA == 1)
STATIC
EFI_STATUS
EFIAPI
BootGuardVerificationForPeiToOtherFVArea (
    IN      CONST EFI_PEI_SERVICES          **PeiServices,
    IN      EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDesc,
    IN      VOID                      *Ppi
);

EFI_GUID ReserveBootGuardFvAreaHashKeyGuid = RESERVE_BOOT_GUARD_FV_AREA_HASH_KEY_FFS_FILE_RAW_GUID;

STATIC EFI_PEI_NOTIFY_DESCRIPTOR  BootGuardVerificationForPeiToOtherFVAreaNotifyDesc = {
    (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
    &BOOTGUARD_FVAREA_NOTIFY_GUID,
    BootGuardVerificationForPeiToOtherFVArea
};
#endif

#if TCG_SUPPORT || TCG2Support
static EFI_PEI_PPI_DESCRIPTOR SkipTPMStartDesc[] = {
    { (EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST), \
      &gSkipTpmStartupGuid, \
      NULL }
};

static EFI_PEI_PPI_DESCRIPTOR HandleTpmS3Failure[] = {
    { (EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST), \
      &gHandleTpmS3ResumeFailure, \
      NULL }
};
#endif

static EFI_PEI_PPI_DESCRIPTOR VerifyFvMainFailPpi[] = {
    { EFI_PEI_PPI_DESCRIPTOR_PPI, \
      &gIntelFitPkgVerifyFailGuid, \
      NULL },
    { (EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST), \
      &gIntelFitPkgVerifyFailFvMainGuid, \
      NULL }
};

static EFI_PEI_PPI_DESCRIPTOR VerifyFvAreaFailPpi[] = {
    { EFI_PEI_PPI_DESCRIPTOR_PPI, \
      &gIntelFitPkgVerifyFailGuid, \
      NULL },
    { (EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST), \
      &gIntelFitPkgVerifyFailFvAreaGuid, \
      NULL }
};

/**    
    Action for verify fail

    @param PeiServices - PeiServices
    @param FailAction - 0 : Enter Recovery Mode
                        1 : Hang and show post code
    @param FailPostCode - FailPostCode                    
**/
void
VerifyFailAction(
    CONST EFI_PEI_SERVICES          **PeiServices,
    UINT8                           FailAction,
    UINT16                          FailPostCode,
    VERIFY_FV                       VerifyFv
)
{
    UINT8 ErrorCode = 0xFF;		//EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC +
    switch(VerifyFv){
        case VerifyFvMain:
            PeiServicesInstallPpi(&VerifyFvMainFailPpi[0]);
            break;
        case VerifyFvArea:
            PeiServicesInstallPpi(&VerifyFvAreaFailPpi[0]);
            break;
    }
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
//Lenovo_Innovation_Selfhealing >>>
//EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC >>--
#if defined (LenovoSelfhealingEC_RoT_SUPPORT) && (LenovoSelfhealingEC_RoT_SUPPORT == 1)		//EIP598929 [USI][Lenovo-AIO][M90a2] top swap function test fail *
//EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC <<--
//Make FV_Main hang at boot guard fail to make EC WDT timeout and trigger HW TopSwap GPP_B14
#if (defined INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION) && (INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION == 0)
    FailAction = 1; //Force FailAction = 1 for hang and show checkpoint 0x99
#endif
//EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC >>--
#endif																						//EIP598929 [USI][Lenovo-AIO][M90a2] top swap function test fail *
//EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC <<--
//Lenovo_Innovation_Selfhealing <<<
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++
#if defined (AMI_MODULE_PKG_VERSION) && (AMI_MODULE_PKG_VERSION < 41)
    if(FailAction == 0) {
        DEBUG((DEBUG_INFO, "[BootGuardPei.c] : AmiModulePkg Version is %d < 41, Enter Recorey is not supported. Force hang and show post code\n", AMI_MODULE_PKG_VERSION));
        FailAction = 1;
    }
#endif
    if(FailAction == 0) {
#if (defined INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION) && (INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION == 0)
            PeiServicesSetBootMode(BOOT_IN_RECOVERY_MODE);
            PeiServicesInstallPpi(&RecoveryModePpi);
            if(!PcdGetBool(AmiPcdForceShutdownOnFailedRecovery)){
                PcdSetBoolS(AmiPcdForceShutdownOnFailedRecovery,TRUE);            
            }
#endif
    } else {
            (*PeiServices)->ReportStatusCode (
                      PeiServices,
                      EFI_ERROR_CODE,   // Type
                      FailPostCode,     // Value
                      0,
                      NULL,
                      NULL
            );
            PostCode (FailPostCode);
//LVIF_Files_Override_EC_RoT_Start
#if defined (LenovoSelfhealingEC_RoT_SUPPORT) && (LenovoSelfhealingEC_RoT_SUPPORT == 1)
            if (CheckSupportEcModelWrapper()) {
                //Notify EC recvery the main rom
				//EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC >>++
                ErrorCode = EcRotSendCmdToEC(EcRotCommandRecovery,EC_ROT_CMD_RECOVERY,ECROT_SAVE_REGISTER);
                if (ErrorCode == 0){
                    IoWrite8(0xCF9, 0x06);   
                }
				//EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC <<++
            } else {
#endif         
//LVIF_Files_Override_EC_RoT_End
                //SetEcWatchDog ();
//LVIF_Files_Override_EC_RoT_Start
#if defined (LenovoSelfhealingEC_RoT_SUPPORT) && (LenovoSelfhealingEC_RoT_SUPPORT == 1)
            }
#endif
//LVIF_Files_Override_EC_RoT_End
            CpuDeadLoop ();
    }
}

/**
    Loads binary from RAW section of X firwmare volume


    @retval Buffer returns a pointer to allocated memory. Caller
        must free it when done.
    @retval Size returns the size of the binary loaded into the
        buffer.

**/

EFI_STATUS
LocateBootGuardHashKey (
    IN CONST EFI_PEI_SERVICES  **PpSv,
    IN EFI_GUID          *Guid,
    IN OUT VOID          **Buffer
)
{
    EFI_STATUS                    Status;
    EFI_FIRMWARE_VOLUME_HEADER    *pFV;
    UINTN                         FvNum=0;
    EFI_FFS_FILE_HEADER           *ppFile=NULL;
    BOOLEAN                       Found = FALSE;

    Status = (*PpSv)->FfsFindNextVolume (PpSv, FvNum, (EFI_PEI_FV_HANDLE*)&pFV);

    while ( TRUE ) {
        Status = (*PpSv)->FfsFindNextVolume( PpSv, FvNum, (EFI_PEI_FV_HANDLE*)&pFV );
        if ( EFI_ERROR( Status ) ) {
            return Status;
        }

        ppFile = NULL;

        while ( TRUE ) {
            Status = (*PpSv)->FfsFindNextFile( PpSv,
                                               EFI_FV_FILETYPE_FREEFORM,
                                               pFV,
                                               (EFI_PEI_FV_HANDLE*)&ppFile );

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
        DEBUG((DEBUG_INFO, "[BootGuardPei.c] : ACM_TPMSuccess : EFI_SUCCESS\n"));
        return EFI_SUCCESS;
    }

    DEBUG((DEBUG_INFO,"[BootGuardPei.c] : ACM_TPMSuccess : EFI_UNSUPPORTED\n"));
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
        DEBUG((DEBUG_INFO, "[BootGuardPei.c] : ACM_TPMS3Success : EFI_SUCCESS\n"));
        return EFI_SUCCESS;
    }

    DEBUG((DEBUG_INFO,"[BootGuardPei.c] : ACM_TPMS3Success : EFI_UNSUPPORTED\n"));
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
        DEBUG((DEBUG_INFO, "[BootGuardPei.c] : ACM_VerifyBootSuccess : EFI_SUCCESS\n"));
        return EFI_SUCCESS;
    }

    DEBUG((DEBUG_INFO,"[BootGuardPei.c] : ACM_VerifyBootSuccess : EFI_UNSUPPORTED\n"));
    return EFI_UNSUPPORTED;
}

//**********************************************************************
/**
    BootGuardHandleTpm, notify function for MasterBootModePpi

    @retval PeiServices Pointer to PEI Services Table.
    @retval NotifyDesc Pointer to the descriptor for the Notification
        event that caused this function to execute.
    @retval Ppi Pointer to the PPI data associated with
        this function.

**/
//**********************************************************************
STATIC
EFI_STATUS
EFIAPI
BootGuardHandleTpm (
    IN  EFI_PEI_SERVICES            **PeiServices,
    IN  EFI_PEI_NOTIFY_DESCRIPTOR   *NotifyDesc,
    IN  VOID                        *Ppi
)
{
#if TCG_SUPPORT || TCG2Support
    AMI_TCG_PEI_FUNCTION_OVERRIDE_PPI      *PpiOverride;
#endif
    EFI_STATUS          Status = EFI_SUCCESS;
    EFI_STATUS          AcmTpmStatus;
    EFI_BOOT_MODE       BootMode;
    CONST UINTN         MMIO_ACM_STATUS = 0xFED30328;
    UINT32              AcmStatus = MmioRead32 (MMIO_ACM_STATUS);
    UINT8               ModuleType = 0;
    UINT8               ClassCode = 0;
    UINT8               MajorErrorCode = 0;
    UINT16              MiniorErrorCode = 0;
    BOOLEAN             Flag_TpmS3Fail = FALSE;
    
    ModuleType = (AcmStatus) & 0x0F;
    ClassCode = (AcmStatus >> 4) & 0x3F;
    MajorErrorCode = (AcmStatus >> 10) & 0x1F;
    MiniorErrorCode = (AcmStatus >> 16) & 0xFFF;
    
    Status = PeiServicesGetBootMode (&BootMode);
    if ( EFI_ERROR( Status ) ) {
        DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] Get Boot Mode is fail\n"));
        return Status;
    }
    
    if ( BootMode == BOOT_ON_S3_RESUME ) {
        UINT32  u32TpmType;
        AcmTpmStatus = ACM_MeasuredBootSuccess();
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
		
        // Security Solution for BootGuard handle TPM failure.
        if (BOOT_GUARD_SPECIFICATION_VERSION == 10) {
            // check error code form BootGuard Spec 1.0 #557867
            if (    ClassCode == 0x0B ||        // ANC_TPM_FIFO_STARTUP_LOCALITY_ERROR_CLASS
                    ClassCode == 0x13 ||        // ANC_DTPM20_HIERARCHY_ERROR_CLASS
                    ClassCode == 0x14 ||        // ANC_TPM_CRB_HIERARCHY_ERROR_CLASS
                    ClassCode == 0x15 ||        // ANC_TPM_CRB_STARTUUP_ERROR_CLASS
                    ClassCode == 0x0C           // ANC_TPM_STARTUP_CMD_ERROR_CLASS
                    )
                Flag_TpmS3Fail = TRUE;
        } else {
            // check error code form CBnT Spec [Doc#575623] & BPT_Error_201612.xlsx [Kit#127383]
            if (    ModuleType      == 0x0 &&   // S-ACM
                    ClassCode       == 0x0 &&   // CLASS_ACM_PROGRESS
                    MajorErrorCode  == 0x0 &&   // ERR_OK
                    MiniorErrorCode == 0x8      // ANC_PROGRESS_TPM_STARTUP_FAIL
                    ) 
                Flag_TpmS3Fail = TRUE;
            
            if (    ModuleType      == 0x0 &&   // S-ACM
                    ClassCode       == 0x4 &&   // CLASS_TPM_ACCESS
                    MajorErrorCode  == 0x1      // ERR_TPM_ERROR
                    )
                Flag_TpmS3Fail = TRUE;
        }
            
        if(Flag_TpmS3Fail) {
#if TCG_SUPPORT || TCG2Support
            DEBUG ((DEBUG_INFO, "[BootGuardPei.c][%d] Install HandleTpmS3Failure PPI\n", __LINE__));
            Status = (*PeiServices)->InstallPpi(( CONST EFI_PEI_SERVICES **)PeiServices, &HandleTpmS3Failure[0]);
            if(EFI_ERROR(Status))
            {
                DEBUG ((DEBUG_ERROR, "[BootGuardPei.c][%d] Failed to install HandleTpmS3Failure PPI\n", __LINE__));
            }
#endif
        }
    } else {           
        AcmTpmStatus = ACM_Success();
    }
    
    if(!EFI_ERROR(AcmTpmStatus)){
#if TCG_SUPPORT || TCG2Support
        ///
        /// Install the Skip TpmStartup
        ///
        Status = (*PeiServices)->LocatePpi(
                     ( CONST EFI_PEI_SERVICES **)PeiServices,
                     &gSkipTpmStartupGuid,
                     0, NULL,
                     (VOID**)&PpiOverride);
        if(EFI_ERROR(Status)){
            DEBUG ((DEBUG_INFO, "[BootGuardPei.c][%d] Locate Skip TPM Startup Ppi fail, install it.\n", __LINE__));
            Status = (*PeiServices)->InstallPpi(( CONST EFI_PEI_SERVICES **)PeiServices, &SkipTPMStartDesc[0]);
            if(EFI_ERROR(Status)){
                DEBUG ((DEBUG_ERROR, "[BootGuardPei.c][%d] Failed to install Skip TPM Startup\n", __LINE__));
                return Status;
            }
        }
#endif
    }
    return Status;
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
STATIC
EFI_STATUS
EFIAPI
BootGuardVerificationForPeiToOtherFVArea (
    IN      CONST EFI_PEI_SERVICES          **PeiServices,
    IN      EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDesc,
    IN      VOID                      *Ppi
)
{
    EFI_STATUS                             Status;
    UINTN                                  BootGuardHashDataSize;
    EFI_BOOT_MODE                          BootMode;
    UINTN                                  i;
    UINT8                                  CurrentBootGuardFvAreaHash256Val[32];    
    VOID                                   *BootGuardSha256Context;
    UINT8                                  *BootGuardOrgFvAreaHash256;
    RESERVE_BOOT_GUARD_FV_AREA_HASH_KEY    *ReserveBootGuardFvAreaHashKey;
    BOOLEAN                                Verification = TRUE;

    Status = PeiServicesGetBootMode (&BootMode);
    if ( EFI_ERROR( Status ) ) {
        DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] Get Boot Mode is fail\n"));
        return   Status;
    }

    Status = ACM_VerifyBootSuccess();
    if(EFI_ERROR(Status))
        Verification = FALSE;  // if ACM verify IBB failed, skip this verification.
#if (defined INTEL_BOOT_GUARD_S3_VERIFY_ON_ACM_SKIP) && (INTEL_BOOT_GUARD_S3_VERIFY_ON_ACM_SKIP == 1)
    // During S3 resume, verification of IBB is only enforced on every 16th S3 resume. 
    // BIOS should ignore MSR 0x13A NEMEnable bit until Verified Boot is enforced. 
    if((BootMode == BOOT_ON_S3_RESUME) && (EFI_ERROR(Status)))
        Verification = TRUE;  // if ACM don't verify IBB on S3, still perform this verification.
#endif
    if(Verification) {

        BootGuardHashDataSize = Sha256GetContextSize ();
        Status = ((*PeiServices)->AllocatePool) ((CONST EFI_PEI_SERVICES **)PeiServices, BootGuardHashDataSize, &BootGuardSha256Context);
        if ( EFI_ERROR( Status ) ) {
            DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] VerificationForPeiToOtherFVArea :: AllocatePool is fail for BootGuardSha256Context\n"));
            return   Status;
        }
    
        BootGuardOrgFvAreaHash256 = AllocateZeroPool (sizeof(RESERVE_BOOT_GUARD_FV_AREA_HASH_KEY));
        if (BootGuardOrgFvAreaHash256 == NULL) {
            DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] VerificationForPeiToOtherFVArea :: AllocateZeroPool is fail for RESERVE_BOOT_GUARD_FV_AREA_HASH_KEY\n"));
            return Status;
        }
    
        Status  = LocateBootGuardHashKey((CONST EFI_PEI_SERVICES **)PeiServices ,&ReserveBootGuardFvAreaHashKeyGuid, &BootGuardOrgFvAreaHash256);
        if ( EFI_ERROR( Status ) ) {
            DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] VerificationForPeiToOtherFVArea :: LocateBootGuardHashKey is fail\n"));
            VerifyFailAction(
                             (CONST EFI_PEI_SERVICES **)PeiServices, 
                             INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION, 
                             INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_POSTCODE,
                             VerifyFvArea
                             );
            return   Status;
        }
    
        ReserveBootGuardFvAreaHashKey = (RESERVE_BOOT_GUARD_FV_AREA_HASH_KEY*)BootGuardOrgFvAreaHash256;
    
        for ( i = 0; i < sizeof(ReserveBootGuardFvAreaHashKey->BootGuardFvAreaHashKey0); i++ ) {
            DEBUG ((DEBUG_INFO, "[BootGuardPei.c] VerificationForPeiToOtherFVArea :: BootGuardFVAreaHashKey0[%x]= %x.\n", i, ReserveBootGuardFvAreaHashKey->BootGuardFvAreaHashKey0[i]));
        }
        DEBUG ((DEBUG_INFO, "\n[BootGuardPei.c] VerificationForPeiToOtherFVArea :: BootGuardFVAreaSegmentBase0= %x.\n", ReserveBootGuardFvAreaHashKey->BootGuardFvAreaSegmentBase0));
        DEBUG ((DEBUG_INFO, "\n[BootGuardPei.c] VerificationForPeiToOtherFVArea :: BootGuardFVAreaSegmentSize0= %x.\n", ReserveBootGuardFvAreaHashKey->BootGuardFvAreaSegmentSize0));
    
        Sha256Init (BootGuardSha256Context);
        Sha256Update (BootGuardSha256Context, (UINT8 *)(ReserveBootGuardFvAreaHashKey->BootGuardFvAreaSegmentBase0), (UINTN)ReserveBootGuardFvAreaHashKey->BootGuardFvAreaSegmentSize0);
        Sha256Final (BootGuardSha256Context,  CurrentBootGuardFvAreaHash256Val);
    
        for ( i = 0; i < sizeof (CurrentBootGuardFvAreaHash256Val); i++ ) {
            DEBUG ((DEBUG_INFO, "[BootGuardPei.c] VerificationForPeiToOtherFVArea :: CurrentBootGuardFvAreaHash256Val[%x]= %x.\n", i, CurrentBootGuardFvAreaHash256Val[i]));
        }
    
        if ( CompareMem(ReserveBootGuardFvAreaHashKey->BootGuardFvAreaHashKey0, CurrentBootGuardFvAreaHash256Val, 32) ) {
            DEBUG ((DEBUG_INFO, "[BootGuardPei.c] FvArea Verify Fail.\n"));
            VerifyFailAction(
                             (CONST EFI_PEI_SERVICES **)PeiServices, 
                             INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION, 
                             INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_POSTCODE,
                             VerifyFvArea
                             );
        }
    }    
    return   Status;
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
STATIC
EFI_STATUS
EFIAPI
BootGuardVerificationForPeiToDxeHandoffEndOfPei (
    IN      CONST EFI_PEI_SERVICES          **PeiServices,
    IN      EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDesc,
    IN      VOID                      *Ppi
)
{
    EFI_STATUS                                  Status;
    UINTN                                       BootGuardHashDataSize, i;
    UINT8                                       CurrentBootGuardFvMainHash256Val[32];  
    VOID                                        *BootGuardSha256Context;
    UINT8                                       *BootGuardOrgFvMainHash256;
    EFI_BOOT_MODE                               BootMode;
    RESERVE_BOOT_GUARD_FV_MAIN_HASH_KEY     *ReserveBootGuardFvMainHashKey;

    Status = PeiServicesGetBootMode (&BootMode);
    if ( EFI_ERROR( Status ) ) {
        DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] Get Boot Mode is fail\n"));
        return   Status;
    }

    if ( BootMode == BOOT_ON_S3_RESUME ) {
        DEBUG ((DEBUG_INFO, "[BootGuardPei.c] In the BOOT_ON_S3_RESUME\n"));
        return   Status;
    }
   
    BootGuardHashDataSize = Sha256GetContextSize ();
    Status = ((*PeiServices)->AllocatePool) ((CONST EFI_PEI_SERVICES **)PeiServices, BootGuardHashDataSize, &BootGuardSha256Context);
    if ( EFI_ERROR( Status ) ) {
        DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] AllocatePool is fail for BootGuardSha256Context\n"));
        return   Status;
    }

    BootGuardOrgFvMainHash256 = AllocateZeroPool (sizeof(RESERVE_BOOT_GUARD_FV_MAIN_HASH_KEY));
    if (BootGuardOrgFvMainHash256 == NULL) {
        DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] AllocateZeroPool is fail for RESERVE_BOOT_GUARD_FV_MAIN_HASH_KEY\n"));
        return Status;
    }

    Status  = LocateBootGuardHashKey((CONST EFI_PEI_SERVICES **)PeiServices ,&ReserveBootGuardFvMainHashKeyGuid, (VOID**)&BootGuardOrgFvMainHash256);
    if ( EFI_ERROR( Status ) ) {
        DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] LocateBootGuardHashKey is fail\n"));
        VerifyFailAction(
                         (CONST EFI_PEI_SERVICES **)PeiServices, 
                         INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION, 
                         INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_POSTCODE,
                         VerifyFvMain
                         );
        return   Status;
    }

    ReserveBootGuardFvMainHashKey = (RESERVE_BOOT_GUARD_FV_MAIN_HASH_KEY*)BootGuardOrgFvMainHash256;

    for ( i = 0; i < sizeof(ReserveBootGuardFvMainHashKey->BootGuardFvMainHashKey); i++ ) {
        DEBUG ((DEBUG_INFO, "[BootGuardPei.c] BootGuardFvMainHashKey[%x]= %x.\n", i, ReserveBootGuardFvMainHashKey->BootGuardFvMainHashKey[i]));
    }
    Sha256Init (BootGuardSha256Context);
    for( i = 0; i < NUMBER_FVMAIN_SEGMAMENT; i++) {
        DEBUG ((DEBUG_INFO, "\n[BootGuardPei.c] BootGuardFvMainSegmentBase[%x]= %x.\n", i, ReserveBootGuardFvMainHashKey->BootGuardFvMainSegmentBase[i]));
        DEBUG ((DEBUG_INFO, "\n[BootGuardPei.c] BootGuardFvMainSegmentSize[%x]= %x.\n", i, ReserveBootGuardFvMainHashKey->BootGuardFvMainSegmentSize[i]));
        if ((ReserveBootGuardFvMainHashKey->BootGuardFvMainSegmentSize[i] != 0) && (ReserveBootGuardFvMainHashKey->BootGuardFvMainSegmentBase[i] != 0xFFFFFFFF)) {
            Sha256Update (BootGuardSha256Context, (UINT8 *)(ReserveBootGuardFvMainHashKey->BootGuardFvMainSegmentBase[i]), (UINTN)ReserveBootGuardFvMainHashKey->BootGuardFvMainSegmentSize[i]);
        }
    }
    if(ReserveBootGuardFvMainHashKey->BootGuardNestedFvBase != 0) {
        DEBUG ((DEBUG_INFO, "\n[BootGuardPei.c] BootGuardNestedFvBase[%x]= %x.\n", i, ReserveBootGuardFvMainHashKey->BootGuardNestedFvBase));
        DEBUG ((DEBUG_INFO, "\n[BootGuardPei.c] BootGuardNestedFvSize[%x]= %x.\n", i, ReserveBootGuardFvMainHashKey->BootGuardNestedFvSize));
        Sha256Update (BootGuardSha256Context, (UINT8 *)(ReserveBootGuardFvMainHashKey->BootGuardNestedFvBase), (UINTN)ReserveBootGuardFvMainHashKey->BootGuardNestedFvSize);
    }
    Sha256Final (BootGuardSha256Context,  CurrentBootGuardFvMainHash256Val);

    for ( i = 0; i < sizeof (CurrentBootGuardFvMainHash256Val); i++ ) {
        DEBUG ((DEBUG_INFO, "[BootGuardPei.c] CurrentBootGuardFvMainHash256Val[%x]= %x.\n", i, CurrentBootGuardFvMainHash256Val[i]));
    }

    if ( CompareMem(ReserveBootGuardFvMainHashKey->BootGuardFvMainHashKey, CurrentBootGuardFvMainHash256Val, 32) ) {
        DEBUG ((DEBUG_INFO, "[BootGuardPei.c] FvMainHashKey Verify Fail.\n"));
        VerifyFailAction(
                         (CONST EFI_PEI_SERVICES **)PeiServices, 
                         INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION, 
                         INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_POSTCODE,
                         VerifyFvMain
                         );
        return   EFI_SUCCESS;
    }
           
    return   Status;
}
#endif

EFI_STATUS
EFIAPI
BootGuardPeiEntryPoint (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  )
{
    EFI_STATUS          Status;
    CONST UINTN         MMIO_ACM_STATUS = 0xFED30328;
    UINT32              AcmStatus = MmioRead32 (MMIO_ACM_STATUS);
    UINT8               ModuleType = 0;
    UINT8               ClassCode = 0;
    UINT8               MajorErrorCode = 0;
    UINT16              MiniorErrorCode = 0;
    
    // cppcheck-suppress unreadVariable
    ModuleType = (AcmStatus) & 0x0F;
    // cppcheck-suppress unreadVariable
    ClassCode = (AcmStatus >> 4) & 0x3F;
    // cppcheck-suppress unreadVariable
    MajorErrorCode = (AcmStatus >> 10) & 0x1F;
    // cppcheck-suppress unreadVariable
    MiniorErrorCode = (AcmStatus >> 16) & 0xFFF;
    
    DEBUG ((DEBUG_INFO, "[BootGuardPei.c] ACM ERROR CODE  [0x%x]\n", AcmStatus));
    DEBUG ((DEBUG_INFO, "[BootGuardPei.c] ModuleType      [0x%x]\n", ModuleType));
    DEBUG ((DEBUG_INFO, "[BootGuardPei.c] ClassCode       [0x%x]\n", ClassCode));
    DEBUG ((DEBUG_INFO, "[BootGuardPei.c] MajorErrorCode  [0x%x]\n", MajorErrorCode));
    DEBUG ((DEBUG_INFO, "[BootGuardPei.c] MiniorErrorCode [0x%x]\n", MiniorErrorCode));
    MtrrDebugPrintAllMtrrs();
    
    if ( IsBootGuardSupported() == FALSE ) {
        return   EFI_SUCCESS;
    }

    if ( (UINT32)AsmReadMsr64 (MSR_BOOT_GUARD_SACM_INFO) == 0 ) {
        DEBUG ((DEBUG_INFO, "[BootGuardPei.c] Boot Guard is disabled by Boot Guard Profile Configuration in the Intel Fitc\n"));
        return   EFI_SUCCESS;
    }
    
    //Install the notify function for MasterBootModePpi to check boot mode when boot mode has been updated.
    Status = (*PeiServices)->NotifyPpi( PeiServices, mBootModePpi);
    if( EFI_ERROR(Status) )
    {
        DEBUG ((DEBUG_ERROR, "[BootGuardPei.c][%d] Failed to install boot mode notify ppi\n", __LINE__));
    }

#if (defined INTEL_BOOT_GUARD_CHAIN_OF_TRUST_SUPPORT) && (INTEL_BOOT_GUARD_CHAIN_OF_TRUST_SUPPORT == 1)
    Status = PeiServicesNotifyPpi (&BootGuardVerificationForPeiToDxeHandoffEndOfPeiNotifyDesc);
    if ( EFI_ERROR( Status ) ) {
        return   Status;
    }
#endif 

#if (defined FV_BB_VERIFY_FV_AREA) && (FV_BB_VERIFY_FV_AREA == 1) 
    Status = PeiServicesNotifyPpi (&BootGuardVerificationForPeiToOtherFVAreaNotifyDesc);
    if ( EFI_ERROR( Status ) ) {
        return   Status;
    }    
#endif

    return   Status;
}

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**  (C)Copyright 1985-2019, American Megatrends International LLC.     **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
