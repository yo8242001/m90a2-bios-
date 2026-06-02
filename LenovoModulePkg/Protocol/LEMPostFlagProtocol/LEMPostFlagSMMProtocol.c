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
#include <Library\HobLib.h>
#include <LEMPostFlagHob.h>
#include <LEMCommonDef.h>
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
LEM_POSTFLAG   *PostFlagSmmBuffer = NULL;
LEM_POST_FLAG_PROTOCOL   *gLemPostFlagSmmProtocol = NULL;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    AllocateZeroPool
        Allocate pool and set data to all 0x00
    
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
    
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, Size, &Buffer);
    if(EFI_ERROR(Status)) return NULL;
    
    MemSet(Buffer, Size, 0x00);
    return Buffer; 
}

/**
    ClearAndFreePool
        Clear and free pool
    
    @param UINTN  Size
    
    @retval VOID
    
**/
static 
VOID ClearAndFreePool(
  IN VOID   *Buffer,
  IN UINTN  Size
)
{
    MemSet( Buffer, Size, 0x00);
    pSmst->SmmFreePool(Buffer);
}

/**
    SmmReadPostFlag
        This function will output a postflag.
    
    @param UINTN    Name,
    @param UINTN    Length,
    @param void     *OutPutData
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SmmReadPostFlag(
  IN       UINTN    Name,
  IN       UINTN    Length,
  IN  OUT  void     *OutPutData
)
{
    UINTN                   Index;
    UINT8                   *DataBuffer = NULL;
    
    if((OutPutData == NULL) || (Length == 0)) return EFI_INVALID_PARAMETER;
    if(PostFlagSmmBuffer == NULL) return EFI_NOT_FOUND;
    
    //Get the offset  of var name;
    Index = (UINTN)Name;
    
    if(Index > sizeof(LEM_POSTFLAG)) return EFI_NOT_FOUND;
    
    DataBuffer = (UINT8 *)PostFlagSmmBuffer;
    DataBuffer += Index;
    
    //Copy the data to output buffer;
    MemCpy((UINT8*)OutPutData, (UINT8*)DataBuffer, Length);
    
    return EFI_SUCCESS;
}

/**
    SmmWritePostFlag
        This function will write a postflag to buffer.
    
    @param UINTN   Name,
    @param UINTN    Length,
    @param void     *InputData
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SmmWritePostFlag(
  IN    UINTN   Name,
  IN    UINTN   Length,
  IN    void    *InputData 
)
{
    UINTN                   Index;
    UINT8                   *DataBuffer =NULL;
    
    if((InputData == NULL) || (Length == 0)) return EFI_INVALID_PARAMETER;
    if(PostFlagSmmBuffer == NULL) return EFI_NOT_FOUND;
    
    //get the offset
    Index = (UINTN)Name;
    
    if(Index > sizeof(LEM_POSTFLAG)) return EFI_NOT_FOUND;
    
    DataBuffer = (UINT8 *)PostFlagSmmBuffer;
    DataBuffer += Index;
    
    //Write data 
    MemCpy((UINT8*)DataBuffer, (UINT8*)InputData, Length);
    
    return EFI_SUCCESS;
}

/**
    SmmCommunicateReadPostFlag
        This function will output a postflag.
    
    @param LEM_POSTFLAG *CommunicatePostFlag
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SmmCommunicateReadPostFlag(
  IN OUT LEM_POSTFLAG *CommunicatePostFlag
)
{
    if(PostFlagSmmBuffer == NULL) return EFI_NOT_FOUND;
    
    MemCpy((UINT8*)CommunicatePostFlag, (UINT8*)PostFlagSmmBuffer, sizeof(LEM_POSTFLAG));
    
    return EFI_SUCCESS;
}

/**
    SmmCommunicateWritePostFlag
        This function will write a postflag to buffer.
    
    @param LEM_POSTFLAG *CommunicatePostFlag
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SmmCommunicateWritePostFlag(
  IN OUT LEM_POSTFLAG *CommunicatePostFlag
)
{
    if(PostFlagSmmBuffer == NULL) return EFI_NOT_FOUND;
    
    MemCpy((UINT8*)PostFlagSmmBuffer, (UINT8*)CommunicatePostFlag, sizeof(LEM_POSTFLAG));
    
    return EFI_SUCCESS;
}

/**
    PostFlagSmmCommunicationHandler
        Post Flag Smm Communication 
    
    @param EFI_HANDLE DispatchHandle,
    @param VOID *Context,
    @param VOID *CommBuffer,
    @param UINTN *CommBufferSize
    
    @retval EFI_STATUS
    
**/
EFI_STATUS EFIAPI PostFlagSmmCommunicationHandler(
    IN EFI_HANDLE DispatchHandle,
    IN CONST VOID *Context,
    IN OUT VOID *CommBuffer,
    IN OUT UINTN *CommBufferSize
){
    EFI_STATUS                  Status = EFI_SUCCESS;
    POST_FLAG_SMM_COMMUNICATE_DATA    *PostFlagSmmCommunicateData = (POST_FLAG_SMM_COMMUNICATE_DATA *)CommBuffer;
    
    
//    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] PostFlagSmmCommunicationHandler \n"));
    
    if(PostFlagSmmCommunicateData->Signature != '$FLG') return EFI_UNSUPPORTED;
    
    switch (PostFlagSmmCommunicateData->FunctionNumber)
    {
        case READ_POST_FALG_SUB_FUN:
//            LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] READ_POST_FALG_SUB_FUN \n"));
            Status = SmmCommunicateReadPostFlag((LEM_POSTFLAG *)&PostFlagSmmCommunicateData->PostFlagData);
            break;
            
        case WRITE_POST_FLAG_SUB_FUN:
//            LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] WRITE_POST_FLAG_SUB_FUN \n"));
            Status = SmmCommunicateWritePostFlag((LEM_POSTFLAG *)&PostFlagSmmCommunicateData->PostFlagData);
            break;
            
        default:
            Status = EFI_INVALID_PARAMETER;
            break;
    }
    
    PostFlagSmmCommunicateData->Function_Status = Status;
//    LEM_DEBUG (( DEBUG_INFO, "[LEM] PostFlagSmmCommunicationHandler %r \n",Status));
    
    return Status;
}

/**
    InSmmFunction
    
    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
InSmmFunction(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  Handle = NULL;
    EFI_HANDLE                  PostFlagSmiHandle = NULL;
    POST_FLAG_HOB               *GuidHob = NULL;
    LEM_POSTFLAG                *PostFlagHob = NULL;
    
    InitAmiSmmLib( ImageHandle, SystemTable );
    
    PostFlagSmmBuffer = AllocateZeroPool(sizeof(LEM_POSTFLAG));
    if(PostFlagSmmBuffer == NULL) return EFI_BUFFER_TOO_SMALL;
    MemSet(PostFlagSmmBuffer, sizeof(LEM_POSTFLAG), POST_FLAG_DEFAULT_VALUE);    //initialize the default value
    
    GuidHob = GetFirstGuidHob (&gEfiLemPostFlagHobGuid);
    if (GuidHob != NULL)
        PostFlagHob = GET_GUID_HOB_DATA(GuidHob);
    if(PostFlagHob != NULL)  //If we support pei post flag, then copy to SMM
        MemCpy(PostFlagSmmBuffer, PostFlagHob, sizeof(LEM_POSTFLAG));    //initialize the default value
    
    gLemPostFlagSmmProtocol = AllocateZeroPool(sizeof(LEM_POST_FLAG_PROTOCOL));
    if(gLemPostFlagSmmProtocol == NULL) return EFI_BUFFER_TOO_SMALL;
    gLemPostFlagSmmProtocol->Signature = 0x55AA;
    gLemPostFlagSmmProtocol->ReadPostFlag = SmmReadPostFlag;
    gLemPostFlagSmmProtocol->WritePostFlag = SmmWritePostFlag;
    
    // install AssetId protocol to SMM  
    Status = pSmst->SmmInstallProtocolInterface (
	                    &Handle,
	                    &gEfiLEMPostFlagSmmProtocolGuid,
	                    EFI_NATIVE_INTERFACE,
	                    gLemPostFlagSmmProtocol
	                    );
    
    Status = pSmst->SmiHandlerRegister(PostFlagSmmCommunicationHandler, &gEfiLEMPostFlagSmmCommunicationGuid, &PostFlagSmiHandle);
    
    return Status;
}

/**
    LEMPostFlagSMMProtocolEntry
    
    @param EFI_HANDLE       ImageHandle,
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMPostFlagSMMProtocolEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    InitAmiLib(ImageHandle, SystemTable);
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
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
