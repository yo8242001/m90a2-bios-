#include "LnvPdrReFlashLibInc.h"

static BOOLEAN  gUpdateLnvPdr;

VOID
LnvPdrOemBeforeHook(
    IN  VOID
)
{
    EFI_STATUS  Status;
    CHAR16      *VarName;
    EFI_GUID    *VarGuid;
    UINT32      VarAttr;
    UINTN       VarSize;
    UINT8       VarData;

    //Initialize flag
    gUpdateLnvPdr = FALSE;

    //Get LnvPdrVar to check
    VarName = gLnvPdrVarName;
    VarGuid = &gLnvPdrVarGuid;
    VarAttr = 0;
    VarSize = sizeof(VarData);
    VarData = 0;
    Status = gRT->GetVariable(
                    VarName,
                    VarGuid,
                    &VarAttr,
                    &VarSize,
                    (VOID*)&VarData );
    if( EFI_ERROR(Status) )
        return;

    if( (VarData == LnvPdrUpdateCapsule) ||
        (VarData == LnvPdrUpdateRecovery) )
        gUpdateLnvPdr = TRUE;

    //Delete LnvPdrVar
    VarAttr = 0;
    VarSize = 0;
    VarData = 0;
    Status = gRT->SetVariable(
                    VarName,
                    VarGuid,
                    VarAttr,
                    VarSize,
                    NULL );
    if( EFI_ERROR(Status) )
        DEBUG((DEBUG_INFO, "Clear LvnPdrVar fail\n"));
}

#if defined (BiosGuard_SUPPORT) && (BiosGuard_SUPPORT == 1)
BOOLEAN
DetectBiosGuard(
    IN  VOID
)
{
    return AmiGetBiosGuard();
}
#endif

EFI_STATUS
GetLnvPdrBuffer(
    IN  BOOLEAN BiosGuardEnable,
    IN  VOID    **ImageBuffer,
    IN  UINTN   *ImageLength
)
{
    RECOVERY_IMAGE_HOB  *RecoveryHob;

    if( BiosGuardEnable == TRUE )
    {
#if defined (BIOS_GUARD_RECOVERY_SUPPORT) && (BIOS_GUARD_RECOVERY_SUPPORT == 1)
        EFI_GUID    BiosGuardHobGuid = AMI_BIOSGUARD_RECOVERY_IMAGE_HOB_GUID;

        RecoveryHob = (RECOVERY_IMAGE_HOB*)GetFirstGuidHob( &BiosGuardHobGuid );
#else
        RecoveryHob = NULL;
#endif
    }
    else
    {
        RecoveryHob = (RECOVERY_IMAGE_HOB*)GetFirstGuidHob( &gAmiRecoveryImageHobGuid );
    }

    if( RecoveryHob == NULL )
        return EFI_NOT_FOUND;

    *ImageBuffer = (VOID*)(UINTN)RecoveryHob->Address;
    *ImageLength = (UINTN)RecoveryHob->ImageSize;

    return EFI_SUCCESS;
}

VOID
DrawProgressWindow(
    IN  AMI_POST_MANAGER_PROTOCOL   *AmiPostManager,
    IN  UINT8                       ProgressState,
    IN  UINT32                      Percentage,
    OUT VOID                        **BoxHandle,
    OUT AMI_POST_MGR_KEY            *Key
)
{
    EFI_STATUS  Status;

    if( AmiPostManager == NULL )
        return;

    switch( ProgressState )
    {
        case AMI_PROGRESS_BOX_INIT:
        {
            Status = AmiPostManager->DisplayProgress(
                                        ProgressState,
                                        L"LnvPdr",
                                        L"Updating PDR",
                                        NULL,
                                        Percentage,
                                        BoxHandle,
                                        Key );
        }
        break;

        case AMI_PROGRESS_BOX_UPDATE:
        {
            Status = AmiPostManager->DisplayProgress(
                                        ProgressState,
                                        L"LnvPdr",
                                        L"Updating PDR",
                                        NULL,
                                        Percentage,
                                        BoxHandle,
                                        Key );
        }
        break;

        case AMI_PROGRESS_BOX_CLOSE:
        {
            Status = AmiPostManager->DisplayProgress(
                                        ProgressState,
                                        L"LnvPdr",
                                        NULL,
                                        NULL,
                                        Percentage,
                                        BoxHandle,
                                        Key );
        }
        break;
    }

    return;
}

EFI_STATUS
UpdateLnvPdr(
    IN  VOID                        *ImageBuffer,
    IN  UINTN                       ImageLength,
    IN  AMI_POST_MANAGER_PROTOCOL   *AmiPostManager
)
{
    EFI_STATUS              Status;
    UPDATE_LNV_PDR_PROTOCOL *UpdLnvPdr;
    VOID                    *BoxHandle;
    AMI_POST_MGR_KEY        Key;
    UINT32                  TotalUpdateSize;
    UINT32                  UpdateBlockSize;
    UINT32                  UpdateBlocks;
    UINT32                  ProcessedBlocks;
    UINT32                  Percentage;
    UINT32                  PercentageDone;
    UINT32                  UpdateOffset;
    VOID                    *UpdateBuffer;

    Status = gBS->LocateProtocol(
                    &gUpdateLnvPdrGuid,
                    NULL,
                    (VOID**)&UpdLnvPdr );
    if( EFI_ERROR(Status) )
        return EFI_DEVICE_ERROR;

    TotalUpdateSize = (UINT32)ImageLength;
    UpdateBlockSize = UPD_LNV_VERIFY_BUFFER_SIZE;
    UpdateBlocks = TotalUpdateSize / UpdateBlockSize;
    ProcessedBlocks = 0;
    Percentage = 0;
    PercentageDone = 0;

    DrawProgressWindow( AmiPostManager, AMI_PROGRESS_BOX_INIT, 0, &BoxHandle, &Key );

    for( UpdateOffset = 0; UpdateOffset < TotalUpdateSize; UpdateOffset += UpdateBlockSize )
    {
        UpdateBuffer = (VOID*)((UINTN)ImageBuffer + UpdateOffset);
        Status = UpdLnvPdr->UpdateLnvPdrBlock(
                                UpdateOffset,
                                UpdateBlockSize,
                                UpdateBuffer );
        if( !EFI_ERROR(Status) )
        {
            ProcessedBlocks++;
            Percentage = ((ProcessedBlocks * 100) / UpdateBlocks);
            if( Percentage > PercentageDone )
            {
                DrawProgressWindow(
                    AmiPostManager,
                    AMI_PROGRESS_BOX_UPDATE,
                    Percentage,
                    &BoxHandle,
                    &Key );
                PercentageDone = Percentage;
            }
        }
        else
        {
            DrawProgressWindow(
                AmiPostManager,
                AMI_PROGRESS_BOX_CLOSE,
                Percentage,
                &BoxHandle,
                &Key );
            return EFI_DEVICE_ERROR;
        }
    }

    DrawProgressWindow( AmiPostManager, AMI_PROGRESS_BOX_CLOSE, 0, &BoxHandle, &Key );

    return EFI_SUCCESS;
}

VOID
LnvPdrOemAfterHook(
    IN  VOID
)
{
    EFI_STATUS                  Status;
    AMI_POST_MANAGER_PROTOCOL   *AmiPostMgr;
    BOOLEAN                     BiosGuardEnable;
    VOID                        *LnvPdrImageBuffer;
    UINTN                       LnvPdrImageLength;

    if( gUpdateLnvPdr == FALSE )
        return;

    Status = gBS->LocateProtocol(
                    &gAmiPostManagerProtocolGuid,
                    NULL,
                    (VOID**)&AmiPostMgr );
    if( EFI_ERROR(Status) )
        AmiPostMgr = NULL;
#if defined (BiosGuard_SUPPORT) && (BiosGuard_SUPPORT == 1)
    BiosGuardEnable = DetectBiosGuard();
#else
    BiosGuardEnable = FALSE;
#endif
    Status = GetLnvPdrBuffer( BiosGuardEnable, &LnvPdrImageBuffer, &LnvPdrImageLength );
    if( EFI_ERROR(Status) )
        return;

    UpdateLnvPdr( LnvPdrImageBuffer, LnvPdrImageLength, AmiPostMgr );
}