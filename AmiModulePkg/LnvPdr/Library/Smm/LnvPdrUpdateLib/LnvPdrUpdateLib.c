#include "LnvPdrUpdateLibInc.h"

EFI_STATUS
LnvPdrUpdateRoutine(
    IN  UINT32  FlashOffset,
    IN  UINT64  BufferAddr,
    IN  UINT32  BufferSize
)
{
    EFI_STATUS  Status;
    VOID        *ValidateBuffer;

    AmiFlashDeviceWriteEnable();

    Status = FlashRegionOperation(
                FlashRegionPlatformData,
                FlashRegionErase,
                FlashOffset,
                BufferSize,
                (UINT8*)BufferAddr );
    if( EFI_ERROR(Status) )
        return EFI_DEVICE_ERROR;

    Status = FlashRegionOperation(
                FlashRegionPlatformData,
                FlashRegionWrite,
                FlashOffset,
                BufferSize,
                (UINT8*)BufferAddr );
    if( EFI_ERROR(Status) )
        return EFI_DEVICE_ERROR;

    ValidateBuffer = NULL;
    ValidateBuffer = AllocatePool( (UINTN)BufferSize );
    if( ValidateBuffer == NULL )
        return EFI_OUT_OF_RESOURCES;

    Status = FlashRegionOperation(
                FlashRegionPlatformData,
                FlashRegionRead,
                FlashOffset,
                BufferSize,
                (UINT8*)ValidateBuffer );
    if( EFI_ERROR(Status) )
    {
        FreePool( ValidateBuffer );
        return EFI_DEVICE_ERROR;
    }

    AmiFlashDeviceWriteDisable();

    if( CompareMem( (VOID*)BufferAddr, ValidateBuffer, (UINTN)BufferSize ) == 0x00 )
    {
        FreePool( ValidateBuffer );
        return EFI_SUCCESS;
    }
    else
    {
        FreePool( ValidateBuffer );
        return EFI_DEVICE_ERROR;
    }

    return EFI_SUCCESS;
}

EFI_STATUS
LnvPdrFlagRoutine(
    IN  UINT8   UpdateMode
)
{
    EFI_STATUS                  Status;
    EFI_SMM_VARIABLE_PROTOCOL   *SmmVariable;
    CHAR16                      *VarName;
    EFI_GUID                    *VarGuid;
    UINT32                      VarAttr;
    UINTN                       VarSize;
    UINT8                       VarData;

    Status = gSmst->SmmLocateProtocol(
                    &gEfiSmmVariableProtocolGuid,
                    NULL,
                    (VOID**)&SmmVariable );
    if( EFI_ERROR(Status) )
        return EFI_NOT_FOUND;

    VarName = gLnvPdrVarName;
    VarGuid = &gLnvPdrVarGuid;
    VarSize = 0;
    VarData = 0;
    Status = SmmVariable->SmmGetVariable(
                            VarName,
                            VarGuid,
                            &VarAttr,
                            &VarSize,
                            (VOID*)&VarData );
    if( Status == EFI_BUFFER_TOO_SMALL )
    {
        VarAttr = 0;
        VarSize = 0;
        Status = SmmVariable->SmmSetVariable(
                        VarName,
                        VarGuid,
                        VarAttr,
                        VarSize,
                        NULL );
        if( EFI_ERROR(Status) )
            DEBUG((DEBUG_INFO, "Clear LvnPdrVar fail\n"));
    }

    VarName = gLnvPdrVarName;
    VarGuid = &gLnvPdrVarGuid;
    VarAttr = (EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS);
    VarSize = sizeof(VarData);
    VarData = UpdateMode;
    Status = SmmVariable->SmmSetVariable(
                            VarName,
                            VarGuid,
                            VarAttr,
                            VarSize,
                            (VOID*)&VarData );
    if( EFI_ERROR(Status) )
        DEBUG((DEBUG_INFO, "Set LvnPdrVar fail\n"));

    return EFI_SUCCESS;
}