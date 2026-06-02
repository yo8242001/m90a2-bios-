//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\DxeSmmReadyToLock.h>
#include <Protocol\SmmCommunication.h>
#include <LEMCommonDef.h>
#include <Library\HobLib.h>
#include <LEMPostFlagHob.h>
#include <Protocol\LEMPostFlagProtocol.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
LEM_POSTFLAG   *PostFlagBuffer = NULL;
LEM_POST_FLAG_PROTOCOL   *gLemPostFlagProtocol = NULL;

EFI_SMM_COMMUNICATION_PROTOCOL  *gSmmCommunication = NULL;
VOID                            *CommunicateBuffer = NULL;
EFI_SMM_COMMUNICATE_HEADER      *SmmCommunicateHeader = NULL;
POST_FLAG_SMM_COMMUNICATE_DATA  *PostFlagSmmCommunicateData = NULL;

EFI_GUID gEfiSmmCommunicationProtocolGuid = EFI_SMM_COMMUNICATION_PROTOCOL_GUID;

#define SMM_POST_FLAG_COMMUNICATE_SIZE (OFFSET_OF(EFI_SMM_COMMUNICATE_HEADER, Data) + sizeof(POST_FLAG_SMM_COMMUNICATE_DATA))
#define BDS_CONNECT_DRIVERS_PROTOCOL_GUID \
    { 0x3aa83745, 0x9454, 0x4f7a, { 0xa7, 0xc0, 0x90, 0xdb, 0xd0, 0x2f, 0xab, 0x8e } }

EFI_GUID BdsConnectDriversProtocolGuid = BDS_CONNECT_DRIVERS_PROTOCOL_GUID;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    AllocateZeroPool
    
    @param UINTN  Size
    
    @retval VOID*
    
**/
static 
VOID* AllocateZeroPool(
  IN UINTN  Size
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    VOID                        *Buffer = NULL;
  
    Status = pBS->AllocatePool(EfiBootServicesData, Size, &Buffer);
    if(EFI_ERROR(Status)) return NULL;
    
    MemSet(Buffer, Size, 0x00);
    return Buffer; 
}

/**
    ClearAndFreePool
    
    @param VOID   *Buffer,
    @param UINTN  Size
    
    @retval VOID
    
**/
static 
VOID ClearAndFreePool(
  IN VOID   *Buffer,
  IN UINTN  Size
)
{
    MemSet(Buffer, Size, 0x00);
    pBS->FreePool(Buffer);
}

/**
    LemSmmPostFlagInterface
    
    @param UINT8  FunctionNumber
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LemSmmPostFlagInterface(
  IN     UINT8  FunctionNumber
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       CommunicateBufferSize = SMM_POST_FLAG_COMMUNICATE_SIZE;
    
    
    SmmCommunicateHeader->MessageLength  = sizeof(POST_FLAG_SMM_COMMUNICATE_DATA);
    pBS->CopyMem(&SmmCommunicateHeader->HeaderGuid, &gEfiLEMPostFlagSmmCommunicationGuid, sizeof(EFI_GUID));
    
    PostFlagSmmCommunicateData->Signature = '$FLG';
    PostFlagSmmCommunicateData->FunctionNumber = FunctionNumber;
    
    Status = gSmmCommunication->Communicate(gSmmCommunication, CommunicateBuffer, &CommunicateBufferSize);
    Status = PostFlagSmmCommunicateData->Function_Status;
//    LEM_DEBUG (( DEBUG_INFO, "[LEM] LemSmmPostFlagInterface Communicate %r \n",Status));
    
    return Status;
}

/**
    ReadPostFlag
    
    @param UINTN     Name,
    @param UINTN     Length,
    @param void      *OutPutData
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadPostFlag(
  IN      UINTN     Name,
  IN      UINTN     Length,
  IN OUT  void      *OutPutData
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       Index;
    UINT8                       *DataBuffer = NULL;
    
    if((OutPutData == NULL) || (Length == 0)) return EFI_INVALID_PARAMETER;
    if(PostFlagBuffer == NULL) return EFI_NOT_FOUND;
    
    //Get the offset  of var name;
    Index = (UINTN)Name;
    
    if(Index > sizeof(LEM_POSTFLAG)) return EFI_NOT_FOUND;
    
    if(gSmmCommunication){
        Status = LemSmmPostFlagInterface(READ_POST_FALG_SUB_FUN);
        pBS->CopyMem((void *)PostFlagBuffer, (void *)&PostFlagSmmCommunicateData->PostFlagData, sizeof(LEM_POSTFLAG));
    }
    DataBuffer = (UINT8 *)PostFlagBuffer;
    DataBuffer += Index;
    
    //Copy the data to output buffer;
    MemCpy((UINT8*)OutPutData, (UINT8*)DataBuffer, Length);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  ReadPostFlag data is %x \n",*(UINT8*)OutPutData));
    
    return EFI_SUCCESS;
}

/**
    WritePostFlag
        This function will write a postflag to buffer.
    
    @param UINTN     Name,
    @param UINTN     Length,
    @param void      *InputData
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
WritePostFlag(
  IN  UINTN     Name,
  IN  UINTN     Length,
  IN  void      *InputData
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       Index;
    UINT8                       *DataBuffer = NULL;
    
    if((InputData == NULL) || (Length == 0)) return EFI_INVALID_PARAMETER;
    if(PostFlagBuffer == NULL) return EFI_NOT_FOUND;
    
    //get the offset
    Index = (UINTN)Name;
    
    if(Index > sizeof(LEM_POSTFLAG)) return EFI_NOT_FOUND;
    
    DataBuffer = (UINT8 *)PostFlagBuffer;
    DataBuffer += Index;
    
    //Write data 
    MemCpy((UINT8*)DataBuffer, (UINT8*)InputData, Length);
    if(gSmmCommunication){
        pBS->CopyMem((void *)&PostFlagSmmCommunicateData->PostFlagData, (void *)PostFlagBuffer, sizeof(LEM_POSTFLAG));
        Status = LemSmmPostFlagInterface(WRITE_POST_FLAG_SUB_FUN);
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  WritePostFlag data is %x \n",*(UINT8*)DataBuffer));
    
    return EFI_SUCCESS;
}

/**
    StorePostFlagToSmm
    
    @param EFI_EVENT    Event,
    @param VOID         *Context
    
    @retval VOID
    
**/
VOID StorePostFlagToSmm(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    Status = pBS->LocateProtocol(&gEfiSmmCommunicationProtocolGuid, NULL, (VOID **)&gSmmCommunication);
    LEM_DEBUG (( DEBUG_INFO, "[LEM] StorePostFlagToSmm LocateProtocol gSmmCommunication %r \n",Status));
    if(EFI_ERROR(Status)){
        gSmmCommunication = NULL;
        return;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SYNC_POST_FLAG_DXE_TO_SMM_SUB_FUN \n"));
    pBS->CopyMem((void *)&PostFlagSmmCommunicateData->PostFlagData, (void *)PostFlagBuffer, sizeof(LEM_POSTFLAG));
    LemSmmPostFlagInterface(WRITE_POST_FLAG_SUB_FUN);
    
    return;
}

/**
    RegisterProtocolNotify
    
    @param EFI_GUID pProtocol
    
    @retval VOID
    
**/
void
RegisterProtocolNotify(
    EFI_GUID pProtocol)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_EVENT                   Event;
    VOID                        *Registration;
    
    Status = RegisterProtocolCallback(
            &pProtocol,
            StorePostFlagToSmm,
            NULL, &Event, &Registration
    );
    
    return;
}

/**
    LEMPostFlagProtocolEntry
    
    @param EFI_HANDLE       ImageHandle,
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMPostFlagProtocolEntry(
  IN EFI_HANDLE       ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  Handle = NULL;
    POST_FLAG_HOB               *GuidHob = NULL;
    LEM_POSTFLAG                *PostFlagHob = NULL;
    UINTN                       BufferSize;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    GuidHob = GetFirstGuidHob (&gEfiLemPostFlagHobGuid);
    if (GuidHob != NULL)
        PostFlagHob = GET_GUID_HOB_DATA(GuidHob);
    
    //IF hob is present ,we will use pass hob to dxe.
    PostFlagBuffer = AllocateZeroPool(sizeof(LEM_POSTFLAG));
    if(PostFlagBuffer == NULL) return EFI_BUFFER_TOO_SMALL;
    MemSet(PostFlagBuffer, sizeof(LEM_POSTFLAG), POST_FLAG_DEFAULT_VALUE);    //initialize the default value
    
    if(PostFlagHob != NULL)  //If we support pei post flag, then copy to dxe
        MemCpy(PostFlagBuffer, PostFlagHob, sizeof(LEM_POSTFLAG));    //initialize the default value
    
    gLemPostFlagProtocol = AllocateZeroPool(sizeof(LEM_POST_FLAG_PROTOCOL));
    if(gLemPostFlagProtocol == NULL) return EFI_BUFFER_TOO_SMALL;
    gLemPostFlagProtocol->Signature = 0x55AA;
    gLemPostFlagProtocol->ReadPostFlag = ReadPostFlag;
    gLemPostFlagProtocol->WritePostFlag = WritePostFlag;
    
    // install AssetId protocol
    Status = pBS->InstallProtocolInterface (
	                    &Handle,
	                    &gEfiLEMPostFlagProtocolGuid, 
	                    EFI_NATIVE_INTERFACE,
	                    gLemPostFlagProtocol
                    );
    LEM_DEBUG (( DEBUG_INFO, "[LEM] LEMPostFlagProtocolEntry Install LEMPostFlagProtocol %r \n",Status));
    
    BufferSize = SMM_POST_FLAG_COMMUNICATE_SIZE;
    CommunicateBuffer = NULL;
    Status = pBS->AllocatePool(
                    EfiRuntimeServicesData,
                    BufferSize,
                    &CommunicateBuffer );
    MemSet( CommunicateBuffer, BufferSize, 0 );
    SmmCommunicateHeader = (EFI_SMM_COMMUNICATE_HEADER *)CommunicateBuffer;
    PostFlagSmmCommunicateData = (POST_FLAG_SMM_COMMUNICATE_DATA *)SmmCommunicateHeader->Data;
    
    RegisterProtocolNotify(BdsConnectDriversProtocolGuid);
    
    return Status;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
