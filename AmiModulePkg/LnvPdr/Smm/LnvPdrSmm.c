#include "LnvPdrSmmInc.h"

static BOOLEAN              gBiosGuardEnable;
static UINTN                gPdrBaseOffset;

BOOLEAN
LnvPdrVarIsSet(
    IN  VOID
)
{
    EFI_STATUS                  Status;
    EFI_SMM_VARIABLE_PROTOCOL   *SmmVariable;
    CHAR16                      *VarName;
    EFI_GUID                    *VarGuid;
    UINTN                       VarSize;
    UINT8                       VarData;

    Status = gSmst->SmmLocateProtocol(
                        &gEfiSmmVariableProtocolGuid,
                        NULL,
                        (VOID**)&SmmVariable );
    if( EFI_ERROR(Status) )
        return FALSE;

    VarName = gLnvPdrVarName;
    VarGuid = &gLnvPdrVarGuid;
    VarSize = sizeof(VarData);
    VarData = 0;
    Status = SmmVariable->SmmGetVariable(
                            VarName,
                            VarGuid,
                            NULL,
                            &VarSize,
                            (VOID*)&VarData );
    if( EFI_ERROR(Status) )
        return FALSE;

    if( VarData == LnvPdrUpdateCapsule )
        return TRUE;

    return FALSE;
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
ReadLnvPdr(
    IN      UINT32  Offset,
    IN      UINT32  Size,
    IN  OUT VOID    *Buffer
)
{
    EFI_STATUS  Status;

    Status = FlashRegionOperation(
                FlashRegionPlatformData,
                FlashRegionRead,
                Offset,
                Size,
                (UINT8*)Buffer );
    if( EFI_ERROR(Status) )
        return EFI_DEVICE_ERROR;

    return EFI_SUCCESS;
}

EFI_STATUS
EraseLnvPdr(
    IN  UINT32  Offset,
    IN  UINT32  Size
)
{
    EFI_STATUS  Status;

    AmiFlashDeviceWriteEnable();

    Status = FlashRegionOperation(
                FlashRegionPlatformData,
                FlashRegionErase,
                Offset,
                Size,
                NULL );

    AmiFlashDeviceWriteDisable();

    if( EFI_ERROR(Status) )
        return EFI_DEVICE_ERROR;

    return EFI_SUCCESS;
}

EFI_STATUS
WriteLnvPdr(
    IN  UINT32  Offset,
    IN  UINT32  Size,
    IN  VOID    *Buffer
)
{
    EFI_STATUS  Status;

    AmiFlashDeviceWriteEnable();

    Status = FlashRegionOperation(
                FlashRegionPlatformData,
                FlashRegionWrite,
                Offset,
                Size,
                (UINT8*)Buffer );
    if( EFI_ERROR(Status) )
    {
        AmiFlashDeviceWriteDisable();
        return EFI_DEVICE_ERROR;
    }

    AmiFlashDeviceWriteDisable();

    return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
UpdateLnvPdrHandler(
    IN      EFI_HANDLE  DispatchHandle,
    IN      CONST VOID  *Context        OPTIONAL,
    IN  OUT VOID        *CommBuffer     OPTIONAL,
    IN  OUT UINTN       *CommBufferSize OPTIONAL
)
{
    EFI_STATUS                  Status;
    UPDATE_LNV_PDR_INTERFACE    *UpdLnvPdrInterface;

    if( CommBuffer == NULL )
        return EFI_SUCCESS;

    Status = AmiValidateMemoryBuffer(
                CommBuffer,
                sizeof(UPDATE_LNV_PDR_INTERFACE) );
    if( EFI_ERROR(Status) )
        return EFI_SUCCESS;

    UpdLnvPdrInterface = (UPDATE_LNV_PDR_INTERFACE*)CommBuffer;

    if( UpdLnvPdrInterface->Signature != UPDATE_LNV_PDR_SIGNATURE )
        return EFI_SUCCESS;


    if( UpdLnvPdrInterface->Buffer != NULL )
    {
        Status = AmiValidateMemoryBuffer(
                    UpdLnvPdrInterface->Buffer,
                    UpdLnvPdrInterface->Size );
        if( EFI_ERROR(Status) )
            return EFI_SUCCESS;
    }

    switch( UpdLnvPdrInterface->Operation )
    {
        case UpdateLnvPdrRead:
        {
            Status = ReadLnvPdr(
                        UpdLnvPdrInterface->Offset,
                        UpdLnvPdrInterface->Size,
                        UpdLnvPdrInterface->Buffer );
        }
        break;

        case UpdateLnvPdrErase:
        {
            Status = EraseLnvPdr( UpdLnvPdrInterface->Offset, UpdLnvPdrInterface->Size );
        }
        break;

        case UpdateLnvPdrWrite:
        {
            Status = WriteLnvPdr(
                        UpdLnvPdrInterface->Offset,
                        UpdLnvPdrInterface->Size,
                        UpdLnvPdrInterface->Buffer );
        }
        break;

        default:
            Status = EFI_UNSUPPORTED;
        break;
    }

    UpdLnvPdrInterface->Status = Status;
    UpdLnvPdrInterface->Signature = ~UPDATE_LNV_PDR_SIGNATURE;

    return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
LnvPdrSmmEntry(
    IN  EFI_HANDLE          ImageHandle,
    IN  EFI_SYSTEM_TABLE    *SystemTable
)
{
    EFI_STATUS  Status;
    EFI_HANDLE  Handle;

    if( LnvPdrVarIsSet() == FALSE )
        return EFI_UNSUPPORTED;

    gBiosGuardEnable = DetectBiosGuard();

    Handle = NULL;
    Status = gSmst->SmiHandlerRegister(
                        UpdateLnvPdrHandler,
                        &gUpdateLnvPdrGuid,
                        &Handle );
    if( EFI_ERROR(Status) )
    {
        DEBUG((DEBUG_INFO, "Register UpdateLnvPdrHandler fail\n"));
        return EFI_SUCCESS;
    }

    return EFI_SUCCESS;
}