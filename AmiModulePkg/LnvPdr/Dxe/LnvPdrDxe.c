#include "LnvPdrDxe.h"

EFI_MM_COMMUNICATION_PROTOCOL   *gMmCommunication;
EFI_MM_COMMUNICATE_HEADER       *gCommunicateHeader;
UPDATE_LNV_PDR_INTERFACE        *gUpdLnvPdrInterface;
VOID                            *gVerifyBuffer;

CRITICAL_SECTION                gLnvPdrCs;

BOOLEAN
LnvPdrVarIsSet(
    IN  VOID
)
{
    EFI_STATUS  Status;
    CHAR16      *VarName;
    EFI_GUID    *VarGuid;
    UINTN       VarSize;
    UINT8       VarData;

    VarName = gLnvPdrVarName;
    VarGuid = &gLnvPdrVarGuid;
    VarSize = sizeof(VarData);
    VarData = 0;
    Status = gRT->GetVariable(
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

VOID
PrepareMmCommunication(
    IN  VOID
)
{
    EFI_STATUS  Status;

    //Locate EFI_MM_COMMUNICATION_PROTOCOL
    gMmCommunication = NULL;
    Status = gBS->LocateProtocol(
                    &gEfiMmCommunicationProtocolGuid,
                    NULL,
                    &gMmCommunication );
    if( EFI_ERROR(Status) )
        DEBUG((DEBUG_INFO, "LnvPdr locate MmCommunication fail\n"));
}

EFI_STATUS
PrepareLnvPdrBuffer(
    IN  VOID
)
{
    UINTN   BufferSize;
    VOID    *Buffer;

    //Prepare memory for EFI_MM_COMMUNICATION_PROTOCOL
    gCommunicateHeader = NULL;
    gUpdLnvPdrInterface = NULL;

    BufferSize = UPDATE_LNV_PDR_COMMUNICATE_SIZE;
    Buffer = NULL;
    Buffer = AllocateRuntimeZeroPool( BufferSize );
    if( Buffer == NULL )
        return EFI_BUFFER_TOO_SMALL;

    gCommunicateHeader = Buffer;
    gUpdLnvPdrInterface = (UPDATE_LNV_PDR_INTERFACE*)gCommunicateHeader->Data;

    //Prepare communicate header
    CopyGuid( &gCommunicateHeader->HeaderGuid, &gUpdateLnvPdrGuid );
    gCommunicateHeader->MessageLength = sizeof(UPDATE_LNV_PDR_INTERFACE);

    //Allocate buffer for verify buffer
    gVerifyBuffer = NULL;

    BufferSize = UPD_LNV_VERIFY_BUFFER_SIZE;
    Buffer = NULL;
    Buffer = AllocateRuntimeZeroPool( BufferSize );
    if( Buffer == NULL )
    {
        FreePool( gCommunicateHeader );
        gCommunicateHeader = NULL;
        gUpdLnvPdrInterface = NULL;
        return EFI_BUFFER_TOO_SMALL;
    }

    gVerifyBuffer = Buffer;

    return EFI_SUCCESS;
}

EFI_STATUS
GenerateUpdateLnvPdrSmi(
    IN  VOID
)
{
    EFI_STATUS  Status;
    UINTN       MmCommunicateSize;

    if( (gMmCommunication == NULL) || (gCommunicateHeader == NULL) )
        return EFI_UNSUPPORTED;

    if( EFI_ERROR(BeginCriticalSection( gLnvPdrCs )) ) 
        return EFI_DEVICE_ERROR;

    MmCommunicateSize = UPDATE_LNV_PDR_COMMUNICATE_SIZE;

    Status = gMmCommunication->Communicate(
                                gMmCommunication,
                                (VOID*)gCommunicateHeader,
                                &MmCommunicateSize );

    EndCriticalSection( gLnvPdrCs );

    return Status;
}

EFI_STATUS
SendUpdateLnvPdrSmi(
    IN  UINT8   Operation,
    IN  UINT32  Offset,
    IN  UINT32  Size,
    IN  VOID    *Buffer
)
{
    EFI_STATUS  Status;

    if( gUpdLnvPdrInterface == NULL )
        return EFI_UNSUPPORTED;

    Status = EFI_NO_RESPONSE;

    ZeroMem( gUpdLnvPdrInterface, sizeof(UPDATE_LNV_PDR_INTERFACE) );
    gUpdLnvPdrInterface->Signature = UPDATE_LNV_PDR_SIGNATURE;
    gUpdLnvPdrInterface->Status = EFI_NO_RESPONSE;
    gUpdLnvPdrInterface->Operation = Operation;
    gUpdLnvPdrInterface->Offset = Offset;
    gUpdLnvPdrInterface->Size = Size;
    gUpdLnvPdrInterface->Buffer = Buffer;

    GenerateUpdateLnvPdrSmi();

    Status = gUpdLnvPdrInterface->Status;
    ZeroMem( gUpdLnvPdrInterface, sizeof(UPDATE_LNV_PDR_INTERFACE) );

    return Status;
}

EFI_STATUS
EFIAPI
UpdateLnvPdrBlockRoutine(
    IN  UINT32  Offset,
    IN  UINT32  Size,
    IN  VOID    *Buffer
)
{
    EFI_STATUS  Status;

    if( Size < UPD_LNV_VERIFY_BUFFER_SIZE )
        return EFI_BUFFER_TOO_SMALL;

    Status = SendUpdateLnvPdrSmi( UpdateLnvPdrRead, Offset, Size, gVerifyBuffer );
    if( EFI_ERROR(Status) )
        return EFI_DEVICE_ERROR;

    if( CompareMem( Buffer, gVerifyBuffer, Size ) == 0x00 )
        return EFI_SUCCESS;

    Status = SendUpdateLnvPdrSmi( UpdateLnvPdrErase, Offset, Size, NULL );
    if( EFI_ERROR(Status) )
        return EFI_DEVICE_ERROR;

    Status = SendUpdateLnvPdrSmi( UpdateLnvPdrWrite, Offset, Size, Buffer );
    if( EFI_ERROR(Status) )
        return EFI_DEVICE_ERROR;

    Status = SendUpdateLnvPdrSmi( UpdateLnvPdrRead, Offset, Size, gVerifyBuffer );
    if( !EFI_ERROR(Status) )
    {
        if( CompareMem( Buffer, gVerifyBuffer, Size ) == 0x00 )
            return EFI_SUCCESS;
        else
            return EFI_DEVICE_ERROR;
    }

    return EFI_SUCCESS;
}

VOID
InstallUpdateLnvPdrProtocol(
    IN  EFI_HANDLE  ImageHandle
)
{
    UPDATE_LNV_PDR_PROTOCOL   *UpdateLnvPdr;

    UpdateLnvPdr = (UPDATE_LNV_PDR_PROTOCOL*)AllocatePool( sizeof(UPDATE_LNV_PDR_PROTOCOL) );
    if( UpdateLnvPdr != NULL )
    {
        UpdateLnvPdr->UpdateLnvPdrBlock = UpdateLnvPdrBlockRoutine;
        gBS->InstallProtocolInterface(
                &ImageHandle,
                &gUpdateLnvPdrGuid,
                EFI_NATIVE_INTERFACE,
                UpdateLnvPdr );
    }
}

EFI_STATUS
EFIAPI
LnvPdrDxeEntry(
    IN  EFI_HANDLE          ImageHandle,
    IN  EFI_SYSTEM_TABLE    *SystemTable
)
{
    if( LnvPdrVarIsSet() == FALSE )
        return EFI_UNSUPPORTED;

    CreateCriticalSection( &gLnvPdrCs );

    PrepareMmCommunication();

    PrepareLnvPdrBuffer();

    InstallUpdateLnvPdrProtocol( ImageHandle );

    return EFI_SUCCESS;
}