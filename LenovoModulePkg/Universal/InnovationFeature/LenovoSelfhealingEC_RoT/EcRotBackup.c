//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************


//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <AmiDxeLib.h>
#include <Token.h>
#include <Library\AmiFlashLib.h>
#include <Library\BaseMemoryLib.h>
#include <Library\MemoryAllocationLib.h>
#include "EcRotBackup.h"
#include <Protocol\AMIPostMgr.h>
#include <Library/DebugLib.h>
#include <Library/EcrotCmdLib.h>
#include <Library/AmiFlashLib.h>
#include <Library/EcrotMeResiliencyLib.h>
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. >> +
#include <Setup.h>
#include <GenericVar.h>
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. << +
#include <Protocol/GraphicsOutput.h>		//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update +
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern UINT8 *RecoveryBuffer;
extern UINT32 RecoveryBufferSize;
extern EFI_BOOT_SERVICES        *gBS;		//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update +
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static EFI_GUID                     gAmiPostManagerProtocolGuid = AMI_POST_MANAGER_PROTOCOL_GUID;
static AMI_POST_MANAGER_PROTOCOL    *gAmiPostMgr = NULL;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
  Check if EC is in unlocked mode.
  In the locked mode, all commands of Module 0x11 are disabled.
  
  @retval TRUE  In unlocked mode
  @retval FALSE In locked mode
**/
BOOLEAN
CheckEcLockStatus() 
{
    UINT8       LockStatus = 0;
    UINT8       ErrorCode = 0;
    
    ErrorCode = EcRotSendCmdToEC(EcRotCommandLock,LockStatus,FALSE);
    LVIF_DEBUG((DEBUG_INFO,"  CheckEcLockStatus() ErrorCode:%x\n",ErrorCode));
    if(ErrorCode == EC_ROT_CMD_NO_ERROR)
        return TRUE;
    else 
        return FALSE;
}

/**
  Get svn number form SPI_BAK by target.
  
  @param Target         Only support EcRotOnlyIbbRegion,EcRotIbbAndOibbRegion,EcRotNvRsvRegion
  @param Result         If *Result == 0xEEEE, the region is valid, else *Result is svn number.
  
  @retval EFI_SUCCESS   Get svn success.
**/
EFI_STATUS
GetSpiBackSvnByTarget(
    TARGET_REGION   Target,
    UINT16          *Result
)
{
    UINT8               EcReturn = 0xFF;
    UINT16              SvnSpiBack = 0xFFFF;
    
    if (Result == NULL)
        return EFI_INVALID_PARAMETER;
    
    switch (Target) {
    case EcRotMeRegion:
    case EcRotBiosRegion:
        return EFI_INVALID_PARAMETER;
        break;
    default:
        break;
    }
    EcReturn = SendEcBackupFlashCmd(ECROT_OPERATION_VERIFY,0x0,2,Target,(UINT8 *)&SvnSpiBack);
    if(EcReturn == EC_ROT_CMD_NO_ERROR) {
        *Result = SvnSpiBack;
        return EFI_SUCCESS;
    } else {
        return EFI_UNSUPPORTED;
    }
}
/**
  Check bios svn is bigger ec svn.
  
  @retval TRUE It's OK
  @retval FALSE  
**/
BOOLEAN CheckSvnValid()
{
    EFI_STATUS          Status;
    UINT16              SvnSpiBack = 0xFFFF;
    EC_ROT_ROM_LAYOUT   LayoutInfoSpiMain;

    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] CheckSvnValid() Start\n"));
    
    // Get SPI_MAIN svn
    if(!AmiFlashRead((UINT8 *)NV_RSV_BASE, &LayoutInfoSpiMain, sizeof(EC_ROT_ROM_LAYOUT)) ||
       LayoutInfoSpiMain.Signature != ECROT_IBB_SIGNATURE
    ) {
        return FALSE;
    }
    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] CheckSvnValid() H1\n"));
    
    // Get SPI_BAK svn and compare two svn.
    Status = GetSpiBackSvnByTarget(EcRotNvRsvRegion,&SvnSpiBack);
    if(!EFI_ERROR(Status) &&
       SvnSpiBack != ECROT_VERIFY_RESULT_INVALID &&
       LayoutInfoSpiMain.Svn > SvnSpiBack)
    {
        LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] CheckSvnValid() True End\n"));
        return TRUE;
    } else {
        LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] CheckSvnValid() False End\n"));
        return FALSE;
    }
}

/**
  Check if you want to backup BIOS FW to SPI_BAK.
  
  @retval TRUE  Update.
  @retval FALSE Don't Update.
**/
BOOLEAN CheckSpiBackNeedUpdate()
{
    EFI_STATUS          Status;
    UINT16              Svn;
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. >> +
    UINTN               VariableSize = sizeof(BOOLEAN);
    BOOLEAN             RollBackEnabled = TRUE;

    Status = pRS->GetVariable( 
                        L"EcrotCapsuleBufferInfo",
                        &gAmiGlobalVariableGuid,
                        NULL,
                        &VariableSize,
                        &RollBackEnabled
                        );
    if(!EFI_ERROR(Status) && RollBackEnabled == FALSE) {
        return TRUE;
    }
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. << +    
    if (CheckEcLockStatus()) {
        Status = GetSpiBackSvnByTarget(EcRotNvRsvRegion,&Svn);
        if((!EFI_ERROR(Status) && Svn == ECROT_VERIFY_RESULT_INVALID) || CheckSvnValid()) {
            return TRUE;
        }
    }
    return FALSE;
}


/**
  Analyze the ROM and save the content and information to be sent into the AnalyzedRom.
  
  @param RegionInfo Pointer to ROM info
  
  @retval EFI_SUCCESS  Success
  @retval EFI_OUT_OF_RESOURCES 
**/
EFI_STATUS TransferRomToSpibackRegion (
    IN ECROT_BACKUPED_ROM_INFO      *RegionInfo
)
{
    UINT8                           EcReturn;
    UINT8                           *pCurrent = NULL;
    UINT32                          CurrentCount;
    UINT32                          SendTotalCount = 0;
    TARGET_REGION                   RegionTarget[3] = {EcRotOnlyIbbRegion,EcRotIbbAndOibbRegion,EcRotNvRsvRegion};
    UINT32                          RegionOffset = 0;
    UINT8                           RegionIndex = 0;
    UINT16                          VerifyResult = 0xFFFF;
    UINT32                          *EraseBlock = NULL;
    UINT32                          EraseOffset = 0;
    
    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] TransferRom Start\n"));
    
    LVIF_DEBUG((DEBUG_INFO,"      S1:\n"));
    //
    // Step1: Send the start command to notify EC.
    //
    EcReturn = SendEcBackupFlashCmd(ECROT_OPERATION_START,0,0,0,NULL);
    if(EcReturn != EC_ROT_CMD_NO_ERROR) {
        LVIF_DEBUG((DEBUG_INFO,"      EcReturn:%x\n",EcReturn));
        return EFI_NOT_READY;
    }
    LVIF_DEBUG((DEBUG_INFO,"      S2:\n"));
    //
    // Step2: Erase IBB+OIBB NVRSV
    //
	//EIP593907 [Lenovo][USI][M90a-2] EC Rot - BIOS Backup update 512 bytes data interface >>*
    SendTotalCount = EcRotInitEraseProcess(0x1000000 - 0x1000, NULL);
    EraseBlock = AllocateZeroPool(SendTotalCount*sizeof(UINT32));
    EcRotInitEraseProcess(0x1000000 - 0x1000, EraseBlock);
    ProcessBarForOption(AMI_PROGRESS_BOX_INIT, ECROT_FUNCTION_BACKUP_BIOS, ECROT_OPERATION_ERASE, SendTotalCount, 0, gAmiPostMgr);
    LVIF_DEBUG((DEBUG_INFO,"        T1:\n"));
    for (CurrentCount=0; CurrentCount<SendTotalCount ; CurrentCount++) {
#if defined ECROT_USED_WINDOWS && ECROT_USED_WINDOWS == 1
        EcReturn = SendEcBackupFlashCmd( ECROT_OPERATION_ERASE,
                                    EraseOffset,
                                    EraseBlock[CurrentCount] >> 12,
                                    EcRotBiosRegion,
                                    NULL
                                    );
#endif
#if defined ECROT_USED_WINDOWS && ECROT_USED_WINDOWS == 2
        EcReturn = SendEcBackupFlashCmd( ECROT_OPERATION_ERASE,
                                    EraseOffset,
                                    EraseBlock[CurrentCount] >> 16,
                                    EcRotBiosRegion,
                                    NULL
                                    );
#endif
        if(EcReturn != EC_ROT_CMD_NO_ERROR){
            LVIF_DEBUG((DEBUG_INFO,"      EcReturn:%x\n",EcReturn));
            return EFI_UNSUPPORTED;
        }
        EraseOffset += EraseBlock[CurrentCount];
        ProcessBarForOption(AMI_PROGRESS_BOX_UPDATE, ECROT_FUNCTION_BACKUP_BIOS, ECROT_OPERATION_ERASE, SendTotalCount, CurrentCount, gAmiPostMgr);
    }
    ProcessBarForOption(AMI_PROGRESS_BOX_CLOSE, ECROT_FUNCTION_BACKUP_BIOS, ECROT_OPERATION_ERASE, 0, 0, gAmiPostMgr);
    if(EraseBlock)
        FreePool(EraseBlock);
    LVIF_DEBUG((DEBUG_INFO,"      S3:\n"));
	//EIP593907 [Lenovo][USI][M90a-2] EC Rot - BIOS Backup update 512 bytes data interface <<*
    //
    //  Step3: Backup NVRSV
    //
    SendTotalCount =  NV_RSV_SIZE / MAX_EACH_SEND_DATA_SIZE;
    ProcessBarForOption(AMI_PROGRESS_BOX_INIT, ECROT_FUNCTION_BACKUP_BIOS, ECROT_OPERATION_PROGRAM_VERIFY, SendTotalCount, 0, gAmiPostMgr);
    RegionIndex = 0;
    pCurrent = RegionInfo[RegionIndex].PointerBuffer;
    // Transfer Rom data to EC.
    for (CurrentCount=0; CurrentCount<SendTotalCount ; CurrentCount++) {
        EcReturn = SendEcBackupFlashCmd (
                ECROT_OPERATION_PROGRAM_VERIFY,
                (UINT32)(pCurrent - RegionInfo[RegionIndex].PointerBuffer),
                MAX_EACH_SEND_DATA_SIZE,
                RegionInfo[RegionIndex].TargetRegion,
                pCurrent
                );
        if (EcReturn != EC_ROT_CMD_NO_ERROR) {
            LVIF_DEBUG((DEBUG_INFO,"      EcReturn:%x\n",EcReturn));
            return EFI_UNSUPPORTED;
        }
        ProcessBarForOption(AMI_PROGRESS_BOX_UPDATE, ECROT_FUNCTION_BACKUP_BIOS, ECROT_OPERATION_PROGRAM_VERIFY, SendTotalCount, CurrentCount, gAmiPostMgr);
        pCurrent += MAX_EACH_SEND_DATA_SIZE;
    }
    ProcessBarForOption(AMI_PROGRESS_BOX_CLOSE, ECROT_FUNCTION_BACKUP_BIOS, ECROT_OPERATION_PROGRAM_VERIFY, 0, 0, gAmiPostMgr);
    LVIF_DEBUG((DEBUG_INFO,"      S4:\n"));
    // Step4: Send the end command to notify EC.
    EcReturn = SendEcBackupFlashCmd(ECROT_OPERATION_END,0,0,0,NULL);
    if(EcReturn != EC_ROT_CMD_NO_ERROR) {
        LVIF_DEBUG((DEBUG_INFO,"      EcReturn:%x\n",EcReturn));
        return EFI_UNSUPPORTED;
    }
    LVIF_DEBUG((DEBUG_INFO,"      S5:\n"));
    // Step5: Re-Start
    for(;;) {
        EcReturn = SendEcBackupFlashCmd(ECROT_OPERATION_START,0,0,0,NULL);
        CurrentCount = 0;
        while(CurrentCount < 0x10000) {
            CurrentCount++;
        }
        if(EcReturn == EC_ROT_CMD_NO_ERROR)
            break;
    }
    LVIF_DEBUG((DEBUG_INFO,"      S6:\n"));
    //
    //  Step6: Backup IBB+OIBB
    //
    SendTotalCount = WBIO_REGION_BLOCKS * 0x1000 / MAX_EACH_SEND_DATA_SIZE;
    ProcessBarForOption(AMI_PROGRESS_BOX_INIT, ECROT_FUNCTION_BACKUP_BIOS, ECROT_OPERATION_PROGRAM_VERIFY, SendTotalCount, 0, gAmiPostMgr);
    RegionIndex = 1;
    pCurrent = RegionInfo[RegionIndex].PointerBuffer;
    // Transfer Rom data to EC.
    for (CurrentCount=0; CurrentCount<SendTotalCount ; CurrentCount++) {
        EcReturn = SendEcBackupFlashCmd (
                ECROT_OPERATION_PROGRAM_VERIFY,
                (UINT32)(pCurrent - RegionInfo[RegionIndex].PointerBuffer),
                MAX_EACH_SEND_DATA_SIZE,
                RegionInfo[RegionIndex].TargetRegion,
                pCurrent
                );
        if(EcReturn != EC_ROT_CMD_NO_ERROR) {
            LVIF_DEBUG((DEBUG_INFO,"      EcReturn:%x\n",EcReturn));
            LVIF_DEBUG((DEBUG_INFO,"      CurrentCount:%x\n",CurrentCount));
            LVIF_DEBUG((DEBUG_INFO,"      SendTotalCount:%x\n",SendTotalCount));
            LVIF_DEBUG((DEBUG_INFO,"      Offset:%x\n",(UINT32)(pCurrent - RegionInfo[RegionIndex].PointerBuffer)));
            return EFI_UNSUPPORTED;
        }
        ProcessBarForOption(AMI_PROGRESS_BOX_UPDATE, ECROT_FUNCTION_BACKUP_BIOS, ECROT_OPERATION_PROGRAM_VERIFY, SendTotalCount, CurrentCount, gAmiPostMgr);
        pCurrent += MAX_EACH_SEND_DATA_SIZE;
    }
    ProcessBarForOption(AMI_PROGRESS_BOX_CLOSE, ECROT_FUNCTION_BACKUP_BIOS, ECROT_OPERATION_PROGRAM_VERIFY, 0, 0, gAmiPostMgr);
    LVIF_DEBUG((DEBUG_INFO,"      S7:\n"));
    // Step7: Send the end command to notify EC.
    EcReturn = SendEcBackupFlashCmd(ECROT_OPERATION_END,0,0,0,NULL);
    LVIF_DEBUG((DEBUG_INFO,"      S8:\n"));
    // Step8: Verify IBB, WBIO, NV_RSV
    SendTotalCount =  3;
    ProcessBarForOption(AMI_PROGRESS_BOX_INIT, ECROT_FUNCTION_BACKUP_BIOS, ECROT_OPERATION_VERIFY, SendTotalCount, 0, gAmiPostMgr);
    // Transfer Rom data to EC.
    for (CurrentCount=0; CurrentCount<SendTotalCount ; CurrentCount++) {
        EcReturn = SendEcBackupFlashCmd (
                ECROT_OPERATION_VERIFY,
                0,
                2,
                RegionTarget[CurrentCount],
                (UINT8 *)&VerifyResult
                );
        if (EcReturn != EC_ROT_CMD_NO_ERROR || VerifyResult == ECROT_VERIFY_RESULT_INVALID) {
            LVIF_DEBUG((DEBUG_INFO,"      CurrentCount:%x EcReturn:%x VerifyResult:%x\n",CurrentCount,EcReturn,VerifyResult));
            EcReturn = SendEcBackupFlashCmd(ECROT_OPERATION_START,0,0,0,NULL);
        }
        ProcessBarForOption(AMI_PROGRESS_BOX_UPDATE, ECROT_FUNCTION_BACKUP_BIOS, ECROT_OPERATION_VERIFY, SendTotalCount, CurrentCount, gAmiPostMgr);
    }
    ProcessBarForOption(AMI_PROGRESS_BOX_CLOSE, ECROT_FUNCTION_BACKUP_BIOS, ECROT_OPERATION_VERIFY, 0, 0, gAmiPostMgr);
    LVIF_DEBUG((DEBUG_INFO,"      S9:\n"));
    CurrentCount = 0;
    while(CurrentCount < 0x8FFFFF) {
        CurrentCount++;
    }
    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] TransferRom End\n"));
    return EFI_SUCCESS;
}


/**
  Analyze the ROM and save the content and information to be sent into the AnalyzedRom.
  
  @param SourceRom Pointer to ROM data
  @param AnalyzedRom Pointer to ROM data
  
  @retval EFI_SUCCESS           Success
  @retval EFI_OUT_OF_RESOURCES  The memory pool not enough
  @retval EFI_NOT_FOUND         Can not find WBIO region
**/
EFI_STATUS  AnalyzeRom (
    IN  UINT8                       *SourceRom,
    OUT ECROT_BACKUPED_ROM_INFO     **AnalyzedRom
    )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT8                       *pCurrent = SourceRom;
    ECROT_BACKUPED_ROM_INFO     *RegionInfo = NULL;
    UINT32                      RegionCount = 0;
    UINT32                      i = 0;
    
    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] AnalyzeRom Start\n"));
    if(SourceRom == NULL || AnalyzedRom == NULL)
        return EFI_INVALID_PARAMETER;

    //NV_RSV Region info
    pCurrent += NV_RSV_OFFSET;
    if(((EC_ROT_ROM_LAYOUT *)pCurrent)->Signature != ECROT_IBB_SIGNATURE)
        return EFI_NOT_FOUND;
    
    RegionInfo = AllocateZeroPool(sizeof(ECROT_BACKUPED_ROM_INFO));
    if(RegionInfo == NULL)
        return EFI_OUT_OF_RESOURCES;
    
    RegionInfo->RomSize = NV_RSV_SIZE;
    RegionInfo->TargetRegion = EcRotNvRsvRegion;
    RegionInfo->PointerBuffer = pCurrent;
    RegionCount++;
    //IBB+OIBB Region Info
    RegionInfo = ReallocatePool(
                        sizeof(ECROT_BACKUPED_ROM_INFO) * RegionCount,
                        sizeof(ECROT_BACKUPED_ROM_INFO) * (RegionCount + 1),
                        RegionInfo
                        );
    if(RegionInfo == NULL) {
        FreePool(RegionInfo);
        return EFI_OUT_OF_RESOURCES;
    }
    pCurrent = SourceRom + NV_RSV_OFFSET + NV_RSV_WBIO_INFO_OFFSET;
    if (((EC_ROT_ROM_LAYOUT *)pCurrent)->Signature != ECROT_WBB_SIGNATURE) {
        FreePool(RegionInfo);
        return EFI_NOT_FOUND;
    }
    RegionInfo[RegionCount].RomSize = ((((EC_ROT_ROM_LAYOUT *)pCurrent)->Size) << 12);
    RegionInfo[RegionCount].TargetRegion = EcRotIbbAndOibbRegion;
    RegionInfo[RegionCount].PointerBuffer = SourceRom + ((EC_ROT_ROM_LAYOUT *)pCurrent)->RomOffset;
    RegionCount++;
    
    *AnalyzedRom = RegionInfo;
    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] AnalyzeRom End\n"));
    return EFI_SUCCESS;
}

/**
  Backup BIOS to EC main process
  
  @param VOID
  
  @retval EFI_SUCCESS 
  @retval EFI_NOT_FOUND
**/
EFI_STATUS TransferRomToBackupProcess ()
{
    ECROT_BACKUPED_ROM_INFO     *AnalyzedRom = NULL;
    EFI_STATUS                  Status;
    
    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] TransferRomToBackupProcess Start\n"));
    //Get Bios Firmware from RecoveryBuffer
    if(RecoveryBuffer == NULL)
        return EFI_NOT_FOUND;
    LVIF_DEBUG((DEBUG_INFO,"    B1\n"));
    //Analyze Rom
    Status = AnalyzeRom(RecoveryBuffer, &AnalyzedRom);
    if (EFI_ERROR(Status)) {
        LVIF_DEBUG((DEBUG_INFO,"    AnalyzeRom() Satus:%r\n",Status));
        return Status;
    }
    LVIF_DEBUG((DEBUG_INFO,"    B2\n"));
    //Transfer Rom data to EC
    return TransferRomToSpibackRegion(AnalyzedRom);
}

/**
  Backup BIOS firmware to EC main process
  
  @param VOID
  
  @retval EFI_SUCCESS 
  @retval EFI_NOT_FOUND
**/
VOID EcRotBakupBiosAfterReflashHook ()
{
    EFI_STATUS          Status;
    EFI_BOOT_MODE       BootMode;
    
    LVIF_DEBUG((DEBUG_INFO,"\n[LVIF-EC_ROT] EcRotBakupBiosAfterReflashHook Start\n"));
    //Get Boot Mode, if boot mode is not in flash update or recovery mode ,it will return.
    BootMode = GetBootMode();
	//EIP589790 [USI][Lenovo-AIO][M90a-2] bootblock recovery fail >>*
    //if(!(BootMode == BOOT_ON_FLASH_UPDATE || BootMode == BOOT_IN_RECOVERY_MODE))
    if(!(BootMode == BOOT_ON_FLASH_UPDATE))
        return;
	//EIP589790 [USI][Lenovo-AIO][M90a-2] bootblock recovery fail <<*
    LVIF_DEBUG((DEBUG_INFO,"  A1\n"));
    Status = gBS->LocateProtocol( &gAmiPostManagerProtocolGuid, NULL, &gAmiPostMgr );	//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update +
    if( EFI_ERROR(Status) ) gAmiPostMgr = NULL;
    
    // Check if EC supports EC ROT function
    if(!CheckSupportEcModelWrapper())
        return;
    LVIF_DEBUG((DEBUG_INFO,"  A2\n"));
    //Compare the SVN stored in EC and Bios. If the conditions are met, execute the Backup Bios to EC process.
    if(CheckSpiBackNeedUpdate()) {
        TransferRomToBackupProcess();
    }
    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] EcRotBakupBiosAfterReflashHook End\n"));
    return;
}
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. >> +
/**
  
  
  @param VOID
  
  @retval EFI_SUCCESS 
  @retval EFI_NOT_FOUND
**/
VOID
SaveRollBackupValueBeforeFlash()
{
    EFI_STATUS          Status;
    BOOLEAN             RollBackEnabled = TRUE;
    SETUP_DATA          SetupData;
    EFI_GUID            SetupGuid = SETUP_GUID;
    UINTN               VariableSize = sizeof(SETUP_DATA);
    
    Status = pRS->GetVariable( 
                        L"Setup",
                        &SetupGuid,
                        NULL,
                        &VariableSize,
                        &SetupData
                        );
    if(!EFI_ERROR(Status)) {
        RollBackEnabled = SetupData.SecureRollBackPrevention;
    }

    Status = pRS->SetVariable(
                    L"EcrotCapsuleBufferInfo",
                    &gAmiGlobalVariableGuid,
                    EFI_VARIABLE_BOOTSERVICE_ACCESS,
                    sizeof(BOOLEAN),
                    &RollBackEnabled
                    );
}

/**
  Backup ME firmware to EC
  
  @param VOID
  
  @retval EFI_SUCCESS 
  @retval EFI_NOT_FOUND
**/
EFI_STATUS BackupMeFwToECWrapper()
{
    return BackupMeFwToEC();
}
