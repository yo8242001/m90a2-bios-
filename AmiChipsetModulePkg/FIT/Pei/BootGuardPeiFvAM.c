//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
/** @file BootGuardPeiMemDetect.c
    Chain of trust for Pei

**/
//*************************************************************************

#include "BootGuardPei.h"
#include <CpuRegs.h>
#include <Library/TimerLib.h>
#include <CryptLib.h>
#include <AmiRomLayout.h>
#include <Library/MtrrLib.h>
#include BOOTGUARD_SAREG_HEADERFILE
#include <AmiChipsetIoLib.h>

#include <Pi/PiFirmwareFile.h>
//EIP578088 [Lenovo][USI][M90a-2] Support NIST BIOS Self-healing. >>++
//LVIF_Files_Override_EC_RoT_Start
#if defined (LenovoSelfhealingEC_RoT_SUPPORT) && (LenovoSelfhealingEC_RoT_SUPPORT == 1)
#include <Library/EcrotCmdLib.h>
#endif
//LVIF_Files_Override_EC_RoT_End
//EIP578088 [Lenovo][USI][M90a-2] Support NIST BIOS Self-healing. <<++

#ifndef R_SA_TOLUD
#define R_SA_TOLUD                (0xbc)
#endif
#ifndef B_SA_TOLUD_TOLUD_MASK
#define B_SA_TOLUD_TOLUD_MASK     (0xfff00000)
#endif

//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
#ifndef EC_Selfhealing_Support_Version
#define EC_Selfhealing_Support_Version  0x10
#endif
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++

#ifndef IsTopSwapOn
BOOLEAN IsTopSwapOn(
    VOID
);
#endif

#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY) && (FV_BB_VERIFY_FV_AFTER_MEMORY == 1)
#define FV_BB_AFTER_RE_BASE_GUID {0x54b7581d, 0x1387, 0x4fd5, {0xa5, 0x51, 0xc6, 0x69, 0x2c, 0x2f, 0x31, 0x7d}}
EFI_GUID   gFvBbAfterMemoryReBasePpiGuid = FV_BB_AFTER_RE_BASE_GUID;

static EFI_PEI_PPI_DESCRIPTOR gFvBbAfterMemoryReBasePpi = {
    EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
    &gFvBbAfterMemoryReBasePpiGuid,
    NULL};

EFI_GUID    ReserveBootGuardFvBbAfterMemHashKeyGuid = RESERVE_BOOT_GUARD_FV_BB_AFTER_MEM_HASH_KEY_FFS_FILE_RAW_GUID;
EFI_GUID    FvBbAfterMemInfoFfsGuid = {0x201B32CB, 0x21AD, 0x4AB3, 0xB2, 0x1D, 0xCE, 0xDD, 0x1A, 0x20, 0x53, 0xF7};
#define     FvInfoAlignment 4*1024

EFI_STATUS
BootGuardVerificationForPeiToPeiAfterMem(CONST EFI_PEI_SERVICES **PeiServices);
  
#endif

static EFI_PEI_PPI_DESCRIPTOR VerifyFvAmFailPpi[] = {
    { EFI_PEI_PPI_DESCRIPTOR_PPI, \
      &gIntelFitPkgVerifyFailGuid, \
      NULL },
    { (EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST), \
      &gIntelFitPkgVerifyFailFvAmGuid, \
      NULL }
};

struct crypto_rsa_key *BtGcrypto_import_rsa2048_public_key(const UINT8 *KeyN, size_t lenN,
                        const UINT8 *KeyE, size_t lenE);

int BtGcrypto_rsa_exptmod(const UINT8 *in, size_t inlen, UINT8 *out, size_t *outlen,
                       struct crypto_rsa_key *key, int use_private);

EFI_STATUS
EFIAPI
PeiBtGCryptLibAllocate (
  // IN EFI_PEI_FILE_HANDLE        FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );

EFI_STATUS
EFIAPI
PeiBtGCryptLibFree (
  // IN EFI_PEI_FILE_HANDLE        FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );

//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
#define EC_OBF                          BIT0                    // Output buffer full
#define EC_IBF                          BIT1                    // Input buffer full


UINT8 EcVersionRead()
{
    IoWrite8(0xA60,0x10);
    return IoRead8(0xA61);
}


UINT8 EcObFullRead2()
{
    UINT8 count = 0;

    UINT8   cEcVer, minEcVer;
    minEcVer = EC_Selfhealing_Support_Version;
    cEcVer = EcVersionRead();
    if(cEcVer < minEcVer)return 0xFF;
    
    while(count < 400) //total 40ms
    {
        if (IoRead8(0x66) & EC_OBF) {
            return IoRead8(0x62);
        }
        count++;
        MicroSecondDelay(100);  //Delay 0.1ms
    }
    return IoRead8(0x62);
}

void EcIbFree2(void)
{
    UINT8 count = 0;
         
    while(count < 400) //total 40ms
    {
        if (!(IoRead8(0x66)& EC_IBF)){
            break;
        }
        count++;
        MicroSecondDelay(100);  //Delay 0.1ms
    }
}
void WriteEcData62(UINT8 bData)
{
    UINT8   cEcVer, minEcVer;
    minEcVer = EC_Selfhealing_Support_Version;
    cEcVer = EcVersionRead();
    if(cEcVer < minEcVer)return;
    EcIbFree2();
    IoWrite8(0x62, bData); //0x62
}

void WriteEcCommand66 (IN UINT8 bCmd)
{
    UINT8   cEcVer, minEcVer;
    minEcVer = EC_Selfhealing_Support_Version;
    cEcVer = EcVersionRead();
    if(cEcVer < minEcVer)return;
    EcIbFree2();
    IoWrite8(0x66, bCmd); //0x66
    EcIbFree2();
}

//Notice EC arm WDT set[2] = 1
void NoticeEcArmWdt()
{
    UINT8 Temp = 0;

    WriteEcCommand66(0xE5);
    Temp = EcObFullRead2();

    WriteEcCommand66(0xE4);
    //Need to send 4 data, from low byte to high byte
    WriteEcData62 (Temp | BIT2);
    WriteEcData62 (0x3C);
    WriteEcData62 (0x00);
    WriteEcData62 (0x00);
    
    //EC BRAM 1C as 0, enable WDT
	IoWrite8(0xA60,0x1C);
    IoWrite8(0xA61,0x00);
}
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++
/**
    Find Guid in given Range with alignment

    @retval Addr returns a address to found location
**/
UINT32
FindGuidInRangeWithAlignment(
    UINT32      Base,
    UINT32      Length,
    EFI_GUID    *Guid,
    UINT32      Alignment
)
{
    UINT32      Addr;
    
    for(Addr = (Base + Alignment); Addr < (Base + Length); Addr += Alignment){
        if(CompareGuid( (EFI_GUID *)(Addr-sizeof(EFI_FFS_FILE_HEADER)), Guid ))
            return Addr;
    }
    return 0;
}


/**
    Fault Tolerance Publish find Hash Key in given Range with alignment

    @retval Addr returns a address to found location
**/
UINT32
FaultTolerancePublishFindHashKey(
    UINT32      Base,
    UINT32      Length,
    EFI_GUID    *Guid,
    UINT32      Alignment
)
{
    UINT32      Addr;
    
    for(Addr = (Base + Alignment); Addr < (Base + Length); Addr += Alignment){
        if(CompareGuid( (EFI_GUID *)Addr, Guid )) {
            Addr += sizeof(EFI_COMMON_SECTION_HEADER);
            Addr += sizeof(EFI_FFS_FILE_HEADER);
            return Addr;
        }
    }
    return 0;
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
    IN CONST EFI_PEI_SERVICES   **PpSv,
    IN EFI_GUID                 *Guid,
    IN OUT VOID                 **Buffer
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

#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY) && (FV_BB_VERIFY_FV_AFTER_MEMORY == 1)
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
    switch(VerifyFv){
        case VerifyFvAm:
            PeiServicesInstallPpi(&VerifyFvAmFailPpi[0]);
            break;
    }
#if defined (AMI_MODULE_PKG_VERSION) && (AMI_MODULE_PKG_VERSION < 41)
    if(FailAction == 0) {
        DEBUG((DEBUG_INFO, "[BootGuardPei.c] : AmiModulePkg Version is %d < 41, Enter Recorey is not supported. Force hang and show post code\n", AMI_MODULE_PKG_VERSION));
        FailAction = 1;
    }
#endif

//EIP598929 [USI][Lenovo-AIO][M90a2] top swap function test fail >>--
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
//Lenovo_Innovation_Selfhealing >>>
//#if defined (LenovoSelfHealing_SUPPORT) && (LenovoSelfHealing_SUPPORT == 1)
//Make FV_BB_AFTER_MEM hang at boot guard fail to make EC WDT timeout and trigger HW TopSwap GPP_B14
//        FailAction = 1; //Force FailAction = 1 for hang and show checkpoint 0x88    
//#endif
//EIP598929 [USI][Lenovo-AIO][M90a2] top swap function test fail <<--
//Lenovo_Innovation_Selfhealing <<<
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++
    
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

//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
//Lenovo_Innovation_Selfhealing >>>
            //Lenovo request to enabled EC WDT after After_MEM boot guard verify fail and hang.
			//ODM Porting EC WDT Enabled and Set WDT timer to 1 second
            //Bit[2] 1 = ARM WDT and Bit[15:8] 0x2 = WDT Timer
//EIP598929 [USI][Lenovo-AIO][M90a2] top swap function test fail >>--
//#if defined (LenovoSelfHealing_SUPPORT) && (LenovoSelfHealing_SUPPORT == 1)
//			NoticeEcArmWdt();
//#endif
//EIP598929 [USI][Lenovo-AIO][M90a2] top swap function test fail <<--
//Lenovo_Innovation_Selfhealing <<<
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++

//EIP578088 [Lenovo][USI][M90a-2] Support NIST BIOS Self-healing. >>++
//LVIF_Files_Override_EC_RoT_Start
#if defined (LenovoSelfhealingEC_RoT_SUPPORT) && (LenovoSelfhealingEC_RoT_SUPPORT == 1)
            if (CheckSupportEcModelWrapper()) {
                //Notify EC recvery the main rom
                EcRotSendCmdToEC(EcRotCommandRecovery,EC_ROT_CMD_RECOVERY,FALSE);
            } else {
#endif     
//LVIF_Files_Override_EC_RoT_End     
                //SetEcWatchDog ();
//LVIF_Files_Override_EC_RoT_Start
#if defined (LenovoSelfhealingEC_RoT_SUPPORT) && (LenovoSelfhealingEC_RoT_SUPPORT == 1)
            }
#endif
//LVIF_Files_Override_EC_RoT_End
//EIP578088 [Lenovo][USI][M90a-2] Support NIST BIOS Self-healing. <<++
            CpuDeadLoop ();
    }
}
#endif

/**    
    Swap byte reverse.

    @param Key  - pointer to the public key
    @param Size - size of key
**/
VOID SwapByteReverse(
    UINT8           *Key,
    UINTN           unKeySize
)
{
    UINTN       unIdx, unLastOfst;
    UINT8       u8TmpVal;

    for( unIdx=0, unLastOfst=unKeySize-1; unIdx < unKeySize/2; ++unIdx, --unLastOfst ) {
        u8TmpVal = Key[unIdx];
        Key[unIdx] = Key[unLastOfst];
        Key[unLastOfst] = u8TmpVal;
    }
}
#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY_METHOD) && (FV_BB_VERIFY_FV_AFTER_MEMORY_METHOD == 0)
/**    
    Verify Image hash value with signature.

    @param Pubkey - pointer to the public key
    @param unTpmPubKeySize - size of the public key
    @param messageHash - verify Image hash
    @param SignValue - pointer to the signature
    @param unSignSize - size of the signature

    @retval  EFI_SUCCESS - Set Capsule Update EFI Variable success.
**/
EFI_STATUS BIOS_Verify(
    CONST EFI_PEI_SERVICES    **PeiServices,
    UINT8                     *PubKey,
    UINTN                     unTpmPubKeySize, // should be 256 byte.
    UINT8                     *messageHash,
    UINT8                     *SignValue,
    UINTN                     unSignSize // should be 256 byte.    
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT8                   *pDecData;
    UINTN                   pDecDataSize = unSignSize;
    CRYPTO_RSA_KEY          *pRsaPubKey = NULL;
    const UINT32            expE = 0x10001;
    UINT8                   *pPubModulusKey = NULL;
    UINTN                   PubKeySize = unTpmPubKeySize;
    UINT8                   *pEncData = SignValue;
    UINTN                   unEncDataSize = unSignSize;
    
    Status = ((*PeiServices)->AllocatePool) (PeiServices, PubKeySize, (VOID*)&pPubModulusKey);
    if (EFI_ERROR(Status)) {
        DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] BIOS_Verify :: AllocatePool is fail for pPubModulusKey\n"));
        return   Status;
    }
    
    CopyMem(pPubModulusKey, PubKey, PubKeySize );

    SwapByteReverse( pPubModulusKey, PubKeySize);
    
    Status = ((*PeiServices)->AllocatePool) (PeiServices, pDecDataSize, (VOID*)&pDecData);
    if (EFI_ERROR(Status)) {
        DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] BIOS_Verify :: AllocatePool is fail for pDecData\n"));
        return   Status;
    }
    
    ResetCRmm();
    
    Status = ((*PeiServices)->AllocatePool) (PeiServices, sizeof(CRYPTO_RSA_KEY), (VOID*)&pRsaPubKey);
    if (EFI_ERROR(Status)) {
        DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] BIOS_Verify :: AllocatePool is fail for pRsaPubKey\n"));
        return   Status;
    }
    
    pRsaPubKey = BtGcrypto_import_rsa2048_public_key( pPubModulusKey, PubKeySize, (UINT8*)&expE, 3);
    Status = BtGcrypto_rsa_exptmod( (UINT8*)pEncData, unEncDataSize, pDecData, &pDecDataSize, pRsaPubKey, 0);
    
    if (EFI_ERROR(Status)) {
        goto Verify_RSASSAPKCS1v15_SHA1_end;
    }
    
    // Compare the Hash and Sign Hash
    if( 0 == CompareMem( &pDecData[unEncDataSize-SHA256_DIGEST_SIZE], messageHash, SHA256_DIGEST_SIZE) ) {
        Status = EFI_SUCCESS;
    } else {
        Status = EFI_UNSUPPORTED;
    }

    if( pDecData ) {
        FreePool(pDecData);
    }

    if( pPubModulusKey ) {
        FreePool(pPubModulusKey);
    }

Verify_RSASSAPKCS1v15_SHA1_end:
    return Status;
}
#endif
/**
    BootGuardVerificationForPeiToDxeHandoffEndOfPei at end of Pei
    handler.

    @retval PeiServices Pointer to PEI Services Table.
**/
#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY) && (FV_BB_VERIFY_FV_AFTER_MEMORY == 1)
EFI_STATUS
EFIAPI
BootGuardVerificationForPeiToPeiAfterMem(CONST EFI_PEI_SERVICES **PeiServices)
{
    EFI_STATUS                                     Status;
    EFI_BOOT_MODE                                  BootMode;
#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY_METHOD) && (FV_BB_VERIFY_FV_AFTER_MEMORY_METHOD == 0)
    UINTN                                          BootGuardHashDataSize;
    UINTN                                          FvAfterMemHashDataSize;
    UINTN                                          FvInfoHashDataSize = 0;
    VOID                                           *BootGuardSha256Context;
    VOID                                           *FvAfterMemSha256Context;
    VOID                                           *FvInfoHashSha256Context;
    UINT8                                          PubKeyHash[32];
    UINT8                                          FvAfterMemHash[32];
    UINT8                                          FvInfoHash[32];
    UINT8                                          *BootGuardOrgFvBbAfterMemHash256;
    RESERVE_FV_REGION_INFO                         *FvRegionInfo;
    RESERVE_FV_REGION_INFO_3K                      *FvRegionInfo3K;
    RESERVE_BOOT_GUARD_FV_BB_AFTER_MEM_INFO        *ReserveBootGuardFvBbAfterMemInfo;
    UINT32                                         ReBaseOffset;
    UINT32                                         DataAddress;
    UINT32                                         FvAmBase;
#endif
    BOOLEAN                                        Verification = TRUE;
    UINTN                                          FlashRegionAddress;
    UINTN                                          FlashRegionSize;
    MTRR_SETTINGS                                  MtrrSetting_Backup;
    BOOLEAN                                        MtrrModified = FALSE;
    UINT64                                         MaxLowMemoryLength;
#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY_METHOD) && (FV_BB_VERIFY_FV_AFTER_MEMORY_METHOD == 1)
    UINTN                                          BootGuardHashDataSize;
    UINTN                                          i, j;
    UINT8                                          CurrentBootGuardFvAreaHash256Val[32];    
    VOID                                           *BootGuardSha256Context;
    UINT8                                          *BootGuardOrgFvAreaHash256;
    RESERVE_BOOT_GUARD_FV_AREA_HASH_KEY_FOR_CHASM_FALLS            *ReserveBootGuardFvAreaHashKey;
	UINT8										   FvAfterMemHashKey[32];
	UINT32										   FvAfterMemSegmentBase;
    UINT32										   FvAfterMemSegmentSize;
    UINT32                                         SegmentNumber = 0;
#endif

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
        if(MtrrGetMemoryAttribute(AMI_ROM_LAYOUT_FV_BB_ADDRESS) != CacheWriteProtected) {
            MtrrModified = TRUE;
        }
        if(MtrrGetMemoryAttribute(FV_BB_AFTER_MEMORY_BASE) != CacheWriteProtected) {
            MtrrModified = TRUE;
        }
        if(MtrrModified) {
            // Backup original Mtrr Setting
            MtrrGetAllMtrrs(&MtrrSetting_Backup);
            // Cache all flash region
            FlashRegionSize = FLASH_SIZE;
            FlashRegionAddress = (UINTN) (0x100000000ULL - FLASH_SIZE);
            Status = MtrrSetMemoryAttribute (
                          FlashRegionAddress,
                          FlashRegionSize,
                          CacheWriteProtected
                          );

            MaxLowMemoryLength = READ_PCI32(SA_MC_BUS, 0, 0, R_SA_TOLUD) & B_SA_TOLUD_TOLUD_MASK;
            //
            // Set 1M - Tolud as WB.
            //
            MaxLowMemoryLength = (MaxLowMemoryLength + 0xFFFFFFF) & 0xF0000000;
            Status = MtrrSetMemoryAttribute (
                          0x100000,
                          MaxLowMemoryLength - 0x100000,
                          CacheWriteProtected
                          );
        }
#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY_METHOD) && (FV_BB_VERIFY_FV_AFTER_MEMORY_METHOD == 0)
        // Locate Hash key & Fv Info in FvBB
        Status  = LocateBootGuardHashKey(PeiServices ,&ReserveBootGuardFvBbAfterMemHashKeyGuid, (VOID**)&BootGuardOrgFvBbAfterMemHash256);

        if (EFI_ERROR( Status ) ) {
            DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] VerificationForPeiToPeiAfterMemory :: Locate Hash Key & Fv Info in FvBB fail\n"));
            VerifyFailAction(
                             PeiServices, 
                             INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION, 
                             INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FV_AFTER_MEMORY_FAILED_POSTCODE,
                             VerifyFvAm
                             );
        }
    
        ReserveBootGuardFvBbAfterMemInfo = (RESERVE_BOOT_GUARD_FV_BB_AFTER_MEM_INFO*)BootGuardOrgFvBbAfterMemHash256;

        FvAmBase = FV_BB_AFTER_MEMORY_BASE;
        // Locate Public key & Signature in Fv After Memory
        ReBaseOffset = 0;   // No Backup or Build Time Backup
        Status = (*PeiServices)->LocatePpi(
                     PeiServices,
                     &gFvBbAfterMemoryReBasePpiGuid,
                     0, NULL,
                     NULL);
        if ( !EFI_ERROR( Status ) ) {
#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY_SUPPORT_TOPSWAP) && (FV_BB_VERIFY_FV_AFTER_MEMORY_SUPPORT_TOPSWAP == 1)
            DataAddress = FindGuidInRangeWithAlignment(FV_AFTER_MEMORY_BACKUP_ADDRESS, FV_BB_AFTER_MEMORY_SIZE, &FvBbAfterMemInfoFfsGuid, FvInfoAlignment);
            FvRegionInfo = (RESERVE_FV_REGION_INFO*)DataAddress;
            if(!(FvRegionInfo->Flag && BIT0)) {
                // Run Time Backup
                ReBaseOffset = FV_BB_AFTER_MEMORY_BASE - FV_AFTER_MEMORY_BACKUP_ADDRESS;
            }
            FvAmBase = FV_AFTER_MEMORY_BACKUP_ADDRESS;
#endif
#if (defined BOOT_GUARD_BUILD_TIME_BACKUP) && (BOOT_GUARD_BUILD_TIME_BACKUP == 1)
            FvAmBase = BAK_FV_BB_AFTER_MEMORY_SEGMENT_BASE;
#endif
        }
        
        DataAddress = FindGuidInRangeWithAlignment(FvAmBase, FV_BB_AFTER_MEMORY_SIZE, &FvBbAfterMemInfoFfsGuid, FvInfoAlignment);
        FvRegionInfo = (RESERVE_FV_REGION_INFO*)DataAddress;

        if(!DataAddress){
            DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] VerificationForPeiToPeiAfterMemory :: Can NOT find the FvRegionInfo\n"));
            goto ResetMtrr;
        }

        if(FvRegionInfo->FvRegionSignature.Key.KeySize != 2048) {
            // DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] VerificationForPeiToPeiAfterMemory :: Don't support KeySize = %d\n", FvRegionInfo->FvRegionSignature.Key.KeySize));
            // goto ResetMtrr;
            FvRegionInfo3K = (RESERVE_FV_REGION_INFO_3K *)FvRegionInfo;
        }
        
        // Calculate Hash of Public Key in Fv After Memory
        BootGuardHashDataSize = Sha256GetContextSize ();
        Status = ((*PeiServices)->AllocatePool) (PeiServices, BootGuardHashDataSize, &BootGuardSha256Context);
        if ( EFI_ERROR( Status ) ) {
            DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] VerificationForPeiToPeiAfterMemory :: AllocatePool is fail for BootGuardSha256Context\n"));
            goto ResetMtrr;
        }

        Sha256Init (BootGuardSha256Context);
        Sha256Update (BootGuardSha256Context, (UINT8 *)FvRegionInfo->FvRegionSignature.Key.Modulus, FvRegionInfo->FvRegionSignature.Key.KeySize/8);
        Sha256Final (BootGuardSha256Context,  PubKeyHash);

        if(CompareMem(PubKeyHash, ReserveBootGuardFvBbAfterMemInfo->BootGuardFvRegionHashKey, 32)) {
            DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] VerificationForPeiToPeiAfterMemory :: Public Key verify failed\n"));
            VerifyFailAction(
                             PeiServices, 
                             INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION, 
                             INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FV_AFTER_MEMORY_FAILED_POSTCODE,
                             VerifyFvAm
                             );
        }
        
        // Calculate Hash of Fv After Memory
        FvAfterMemHashDataSize = Sha256GetContextSize ();
        Status = ((*PeiServices)->AllocatePool) (PeiServices, FvAfterMemHashDataSize, &FvAfterMemSha256Context);
        if ( EFI_ERROR( Status ) ) {
            DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] VerificationForPeiToPeiAfterMemory :: AllocatePool is fail for FvAfterMemSha256Context\n"));
            goto ResetMtrr;
        }

        Sha256Init (FvAfterMemSha256Context);
        Sha256Update (FvAfterMemSha256Context, (UINT8 *)FvRegionInfo->BootGuardFvAreaSegmentBase[0] - ReBaseOffset, FvRegionInfo->BootGuardFvAreaSegmentSize[0]);
        Sha256Update (FvAfterMemSha256Context, (UINT8 *)FvRegionInfo->BootGuardFvAreaSegmentBase[1] - ReBaseOffset, FvRegionInfo->BootGuardFvAreaSegmentSize[1]);            
        Sha256Final (FvAfterMemSha256Context,  FvAfterMemHash);
        
        if(CompareMem(FvAfterMemHash, FvRegionInfo->FvHash.HashBuffer, 32)) {
            DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] VerificationForPeiToPeiAfterMemory :: Hash of Fv After Memory verify failed\n"));
            VerifyFailAction(
                             PeiServices, 
                             INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION, 
                             INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FV_AFTER_MEMORY_FAILED_POSTCODE,
                             VerifyFvAm
                             );
        }

        // Calculate Hash of Fv Info (Hash of Fv After Memory) for providing signature verify (messageHash)
        FvInfoHashDataSize = Sha256GetContextSize ();
        Status = ((*PeiServices)->AllocatePool) (PeiServices, FvInfoHashDataSize, &FvInfoHashSha256Context);
        if ( EFI_ERROR( Status ) ) {
            DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] VerificationForPeiToPeiAfterMemory :: AllocatePool is fail for FvInfoHashSha256Context\n"));
            goto ResetMtrr;
        }

        Sha256Init (FvInfoHashSha256Context);
        if(FvRegionInfo->FvRegionSignature.Key.KeySize == 2048)
            Sha256Update (FvInfoHashSha256Context, (UINT8 *)FvRegionInfo, sizeof(RESERVE_FV_REGION_INFO) - sizeof(KEY_SIGNATURE_STRUCT));
        else
            Sha256Update (FvInfoHashSha256Context, (UINT8 *)FvRegionInfo, sizeof(RESERVE_FV_REGION_INFO_3K) - sizeof(KEY_SIGNATURE_STRUCT_3K));
        Sha256Final (FvInfoHashSha256Context,  FvInfoHash);
        
        // Verify Signature
        Status = BIOS_Verify(
                            PeiServices, 
                            (UINT8 *)FvRegionInfo->FvRegionSignature.Key.Modulus, 
                            FvRegionInfo->FvRegionSignature.Key.KeySize/8,
                            FvInfoHash,
                            FvRegionInfo->FvRegionSignature.Key.KeySize == 2048 ? FvRegionInfo->FvRegionSignature.Signature.Signature : FvRegionInfo3K->FvRegionSignature.Signature.Signature, 
                            FvRegionInfo->FvRegionSignature.Key.KeySize/8
                            );
        if ( EFI_ERROR( Status ) ) {
            DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] VerificationForPeiToPeiAfterMemory :: Signature Failed!!!\n"));
            VerifyFailAction(
                             PeiServices, 
                             INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION, 
                             INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FV_AFTER_MEMORY_FAILED_POSTCODE,
                             VerifyFvAm
                             );
        } else {
            DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] VerificationForPeiToPeiAfterMemory :: Verify Pass!!!\n"));
        }
#endif

#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY_METHOD) && (FV_BB_VERIFY_FV_AFTER_MEMORY_METHOD == 1)
        BootGuardHashDataSize = Sha256GetContextSize ();
        Status = ((*PeiServices)->AllocatePool) ((CONST EFI_PEI_SERVICES **)PeiServices, BootGuardHashDataSize, &BootGuardSha256Context);
        if ( EFI_ERROR( Status ) ) {
            DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] VerificationForPeiToPeiAfterMemory :: AllocatePool is fail for BootGuardSha256Context\n"));
            return   Status;
        }
        
        BootGuardOrgFvAreaHash256 = AllocateZeroPool (sizeof(RESERVE_BOOT_GUARD_FV_AREA_HASH_KEY_FOR_CHASM_FALLS));
        if (BootGuardOrgFvAreaHash256 == NULL) {
            DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] VerificationForPeiToPeiAfterMemory :: AllocateZeroPool is fail for RESERVE_BOOT_GUARD_FV_AREA_HASH_KEY_FOR_CHASM_FALLS\n"));
            return Status;
        }
        
        Status  = LocateBootGuardHashKey((CONST EFI_PEI_SERVICES **)PeiServices ,&ReserveBootGuardFvBbAfterMemHashKeyGuid, &BootGuardOrgFvAreaHash256);
        if (EFI_ERROR( Status ) ) {
            DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] VerificationForPeiToPeiAfterMemory :: Locate Hash Key in FvBB fail\n"));
            VerifyFailAction(
                             PeiServices, 
                             INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION, 
                             INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FV_AFTER_MEMORY_FAILED_POSTCODE,
                             VerifyFvAm
                             );
        }
        
        ReserveBootGuardFvAreaHashKey = (RESERVE_BOOT_GUARD_FV_AREA_HASH_KEY_FOR_CHASM_FALLS*)BootGuardOrgFvAreaHash256;
        
        if (IsTopSwapOn()) {
			SegmentNumber = 1;
			for(j = 0; j < 32; j++){
			    FvAfterMemHashKey[j] = ReserveBootGuardFvAreaHashKey->BootGuardFvAreaHashKey1[j];
			}
			FvAfterMemSegmentBase = ReserveBootGuardFvAreaHashKey->BootGuardFvAreaSegmentBase1;
			FvAfterMemSegmentSize = ReserveBootGuardFvAreaHashKey->BootGuardFvAreaSegmentSize1;
		}
        if ( (PcdGetEx8(&gIntelFitPkgTokenSpaceGuid, PcdFaultTolerancePublishOriFvFlag) == 1) || !IsTopSwapOn() ){
			SegmentNumber = 0;
            for(j = 0; j < 32; j++){
                FvAfterMemHashKey[j] = ReserveBootGuardFvAreaHashKey->BootGuardFvAreaHashKey0[j];
            }
			FvAfterMemSegmentBase = ReserveBootGuardFvAreaHashKey->BootGuardFvAreaSegmentBase0;
			FvAfterMemSegmentSize = ReserveBootGuardFvAreaHashKey->BootGuardFvAreaSegmentSize0;
		}

        // If SegmentNumber = 0, For 1.TopSwap bit close,  2.TopSwap bit and PcdFaultTolerancePublishOriFvFlag both enable. 
        if(SegmentNumber == 0){
            if (IsTopSwapOn()) {
                DEBUG ((DEBUG_INFO, "[BootGuardPei.c] TopSwap & PcdFaultTolerancePublishOriFvFlag be set, Use Segment0 \n"));
            } else {
                DEBUG ((DEBUG_INFO, "[BootGuardPei.c] TopSwap close, Use Segment0 \n"));
            }
		}
		// If SegmentNumber = 1, For TopSwap bit enable. 
		if(SegmentNumber == 1){
			DEBUG ((DEBUG_INFO, "[BootGuardPei.c] TopSwap enable, Use Segment1 \n"));
		}
		
		
        for ( i = 0; i < sizeof(FvAfterMemHashKey) - 1; i++ ) {
            DEBUG ((DEBUG_INFO, " %02x",FvAfterMemHashKey[i]));
        } 
        DEBUG ((DEBUG_INFO, " %02x\n",FvAfterMemHashKey[i]));
        
        DEBUG ((DEBUG_INFO, "\n[BootGuardPei.c] VerificationForPeiToPeiAfterMemory :: BootGuardFvAfterMemorySegmentBase= %x.\n", FvAfterMemSegmentBase));
        DEBUG ((DEBUG_INFO, "\n[BootGuardPei.c] VerificationForPeiToPeiAfterMemory :: BootGuardFvAfterMemorySegmentSize= %x.\n", FvAfterMemSegmentSize));
        
        Sha256Init (BootGuardSha256Context);
        Sha256Update (BootGuardSha256Context, (UINT8 *)FvAfterMemSegmentBase, (UINTN)FvAfterMemSegmentSize);
        Sha256Final (BootGuardSha256Context,  CurrentBootGuardFvAreaHash256Val);

        DEBUG ((DEBUG_INFO, "[BootGuardPei.c] CurrentBootGuardFvAfterMemoryHash256Val = \n"));
        for ( i = 0; i < sizeof(CurrentBootGuardFvAreaHash256Val) - 1; i++ ) {
            DEBUG ((DEBUG_INFO, " %02x",CurrentBootGuardFvAreaHash256Val[i]));
        }
        DEBUG ((DEBUG_INFO, " %02x\n",CurrentBootGuardFvAreaHash256Val[i]));
        
        if ( CompareMem(FvAfterMemHashKey, CurrentBootGuardFvAreaHash256Val, 32) ) {
            DEBUG ((DEBUG_ERROR, "[BootGuardPei.c] FvAfterMemory Verify Fail.\n"));
            VerifyFailAction(
                    (CONST EFI_PEI_SERVICES **)PeiServices, 
                    INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FAILED_FUNCTION, 
                    INTEL_BOOT_GUARD_CHAIN_OF_TRUST_VERIFY_FV_AFTER_MEMORY_FAILED_POSTCODE,
                    VerifyFvAm
            );
        } else {
            DEBUG ((DEBUG_INFO, "[BootGuardPei.c] FvAfterMemory Verify Pass.\n"));
        }
        
        
        goto ResetMtrr;
#endif
    }
    goto ResetMtrr;
ResetMtrr:
    if(MtrrModified)
        MtrrSetAllMtrrs (&MtrrSetting_Backup);

    return   Status;
}
#endif

// EFI_STATUS
// EFIAPI
// BootGuardPeiMemDetectEntryPoint (
  // IN       EFI_PEI_FILE_HANDLE  FileHandle,
  // IN CONST EFI_PEI_SERVICES     **PeiServices
  // )
// {
    // EFI_STATUS  Status = EFI_SUCCESS;
    
    // if ( IsBootGuardSupported() == FALSE ) {
        // return   Status;
    // }

    // if ( (UINT32)AsmReadMsr64 (MSR_BOOT_GUARD_SACM_INFO) == 0 ) {
        // DEBUG ((DEBUG_INFO, "[BootGuardPei.c] Boot Guard is disabled by Boot Guard Profile Configuration in the Intel Fitc\n"));
        // return   Status;
    // }
    
// #if (defined FV_BB_VERIFY_FV_AFTER_MEMORY) && (FV_BB_VERIFY_FV_AFTER_MEMORY == 1) 
    // Status = PeiServicesNotifyPpi (&BootGuardVerificationForPeiToPeiAfterMemoryNotifyDesc);
    // if ( EFI_ERROR( Status ) ) {
	    // DEBUG ((DEBUG_INFO, "[BootGuardPei.c] Register failed (BootGuardVerificationForPeiToPeiAfterMemoryNotifyDesc)\n"));
        // return   Status;
    // }    
// #endif

    // return Status;
// }

BOOLEAN
BtGFtFvBeforePublishing (
    IN CONST EFI_PEI_SERVICES  **PeiServices,
    IN OUT AMI_ROM_AREA  *Area,
    IN     UINT32        FvType
)
{
    EFI_STATUS                             Status = EFI_SUCCESS;
#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY) && (FV_BB_VERIFY_FV_AFTER_MEMORY == 1)
#if (defined AMI_CRB_INTEL_TOP_SWAP_SUPPORT) && (AMI_CRB_INTEL_TOP_SWAP_SUPPORT == 1)
    const UINTN                            FvRecoveryBase = FV_BB_AFTER_MEMORY_BASE;
    EFI_FIRMWARE_VOLUME_HEADER             *FvRecoveryHdr = (EFI_FIRMWARE_VOLUME_HEADER*)FV_BB_AFTER_MEMORY_BASE;
#endif
    EFI_GUID                               FvAfterMemoryGuid = {0x14E428FA, 0x1A12, 0x4875, {0xB6, 0x37, 0x8B, 0x3C, 0xC8, 0x7F, 0xDF, 0x07}};
    EFI_GUID                               FvAfterMemoryBackupGuid = {0x5b08a058, 0x784f, 0x4938, {0x9a, 0x49, 0x15, 0x88, 0xaa, 0x05, 0xf4, 0xb9}};
#endif

    if ( IsBootGuardSupported() == FALSE ) {
        return TRUE;
    }

    if ( (UINT32)AsmReadMsr64 (MSR_BOOT_GUARD_SACM_INFO) == 0 ) {
        DEBUG ((DEBUG_INFO, "[BootGuardPeiMemoryDetect.c] Boot Guard is disabled by Boot Guard Profile Configuration in the Intel Fitc\n"));
        return TRUE;
    }

#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY) && (FV_BB_VERIFY_FV_AFTER_MEMORY == 1)
    ///
    /// Verify FV_BB_AFTER_MEMORY
    ///
    if (CompareGuid(&FvAfterMemoryGuid, &Area->Guid) || CompareGuid(&FvAfterMemoryBackupGuid, &Area->Guid)) {
#if (defined AMI_CRB_INTEL_TOP_SWAP_SUPPORT) && (AMI_CRB_INTEL_TOP_SWAP_SUPPORT == 1)
        if (BUILD_TIME_BACKUP) {
            if (!IsTopSwapOn()) {
                goto EndOfRebasePPI;
            }
            // update address of recovery FV to its backup copy
            if (Area->Address == FvRecoveryBase) {
                (*PeiServices)->InstallPpi(PeiServices, &gFvBbAfterMemoryReBasePpi);
            }
        } else {
            if (!IsTopSwapOn() && (FvRecoveryHdr->Signature == EFI_FVH_SIGNATURE)) { //TopSwap if OFF - do nothing
                goto EndOfRebasePPI;
            }
            
            // update address of recovery FV to its backup copy
            if (Area->Address == FvRecoveryBase) {
                if (FvRecoveryHdr->Signature != EFI_FVH_SIGNATURE) {
                    (*PeiServices)->InstallPpi(PeiServices, &gFvBbAfterMemoryReBasePpi);
                }
            }
        }
EndOfRebasePPI:
#endif
#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY_METHOD) && (FV_BB_VERIFY_FV_AFTER_MEMORY_METHOD == 0)
        PeiBtGCryptLibAllocate(PeiServices);
#endif
        Status = BootGuardVerificationForPeiToPeiAfterMem(PeiServices);
#if (defined FV_BB_VERIFY_FV_AFTER_MEMORY_METHOD) && (FV_BB_VERIFY_FV_AFTER_MEMORY_METHOD == 0)
        PeiBtGCryptLibFree(PeiServices);
#endif
    }          
#endif //FV_BB_VERIFY_FV_AFTER_MEMORY
   return TRUE;
        
}

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
