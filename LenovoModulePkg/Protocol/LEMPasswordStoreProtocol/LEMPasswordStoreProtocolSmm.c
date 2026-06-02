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
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <LEMCommonDef.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <GenericVar.h>
#include <SysMgmtPsw.h>
#include "LEMPasswordStoreLcl.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
DLIST LemPswSmmListStruct;
DLIST *gLemPswSmmList = &LemPswSmmListStruct;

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
    MemSet( Buffer, Size, 0x00);
    pSmst->SmmFreePool(Buffer);
}

/**
    SmmReadHddPasswordType
        Protocol interface to get SystemHDPType by PrintedPortNum.
    
    @param LEM_PASSWORD_TYPE  PasswordType,
    @param UINT8  PrintedPortNum,
    @param UINT8  *SystemHDPType
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmmReadHddPasswordType(
  IN     LEM_PASSWORD_TYPE  PasswordType,
  IN     UINT8  PrintedPortNum,
  IN OUT UINT8  *SystemHDPType
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    DLINK                       *Dlink;
    PASSWORD_DLINK              *PasswordLink;
    HDP_STORE_STRUCT            *SmmHdpStruct;
    
    for(Dlink = gLemPswSmmList->pHead; Dlink != NULL; Dlink = Dlink->pNext)
    {
        PasswordLink = OUTTER(Dlink, Link, PASSWORD_DLINK);
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]  PasswordType = %x \n" , PasswordType)); //EIP577869+
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]  PasswordLink->PasswordType = %x \n" , PasswordLink->PasswordType)); //EIP577869+
        if(PasswordLink->PasswordType == PasswordType)
        {
            if(PasswordLink->Data)
            {
                
                SmmHdpStruct = (HDP_STORE_STRUCT *)PasswordLink->Data;
                LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]  SmmHdpStruct->PrintPort = %x , PrintedPortNum =%x \n" , SmmHdpStruct->PrintPort , PrintedPortNum)); //EIP577869+
                if(SmmHdpStruct->PrintPort == PrintedPortNum)
                {
                    *SystemHDPType = SmmHdpStruct->SystemHDPType;
                    return EFI_SUCCESS;
                }
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    SmmReadHddPasswordByPrintPort
        Protocol interface to get hdp by printed port.
    
    @param LEM_PASSWORD_TYPE  PasswordType,
    @param UINT8  PrintedPortNum,
    @param UINT8  HdpMasterOrUser,
    @param UINT32 *BufferSize,
    @param UINT8  *HashedBuffer
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmmReadHddPasswordByPrintPort(
  IN     LEM_PASSWORD_TYPE  PasswordType,
  IN     UINT8  PrintedPortNum,
  IN     UINT8  HdpMasterOrUser,
  IN OUT UINT32 *BufferSize,
  IN OUT UINT8  *HashedBuffer
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    DLINK                       *Dlink;
    PASSWORD_DLINK              *PasswordLink;
    HDP_STORE_STRUCT            *SmmHdpStruct;
    
    if(BufferSize == NULL ) return EFI_INVALID_PARAMETER;
    if(*BufferSize != 0 && HashedBuffer == NULL) return EFI_INVALID_PARAMETER;
    if(HdpMasterOrUser != USER_HDP && HdpMasterOrUser != MASTER_HDP && HdpMasterOrUser != USER_NVME_HDP && HdpMasterOrUser != ADMIN_NVME_HDP) return EFI_INVALID_PARAMETER; //EIP577869+
    
    for(Dlink = gLemPswSmmList->pHead; Dlink != NULL; Dlink = Dlink->pNext)
    {
        PasswordLink = OUTTER(Dlink, Link, PASSWORD_DLINK);
        if(PasswordLink->PasswordType == PasswordType)
        {
            if(PasswordLink->Data)
            {
                SmmHdpStruct = (HDP_STORE_STRUCT *)PasswordLink->Data;
                if(SmmHdpStruct->PrintPort == PrintedPortNum)
                {
                    if(HdpMasterOrUser == USER_HDP)
                    {
                        if(SmmHdpStruct->UserHdpSize == 0) continue;
                        if(*BufferSize < SmmHdpStruct->UserHdpSize)
                        {
                            *BufferSize = SmmHdpStruct->UserHdpSize;
                            return EFI_BUFFER_TOO_SMALL;
                        }
                        
                        *BufferSize = SmmHdpStruct->UserHdpSize;
                        MemCpy(HashedBuffer, SmmHdpStruct->UserHdp, SmmHdpStruct->UserHdpSize);
                        return EFI_SUCCESS;
                    }
                    
                    if(HdpMasterOrUser == MASTER_HDP)
                    {
                        if(SmmHdpStruct->MasterHdpSize == 0) continue;
                        if(*BufferSize < SmmHdpStruct->MasterHdpSize)
                        {
                            *BufferSize = SmmHdpStruct->MasterHdpSize;
                            return EFI_BUFFER_TOO_SMALL;
                        }
                        
                        *BufferSize = SmmHdpStruct->MasterHdpSize;
                        MemCpy(HashedBuffer, SmmHdpStruct->MasterHdp, SmmHdpStruct->MasterHdpSize);
                        return EFI_SUCCESS;
                    }

//EIP577869 update OpalPasswordSupport minimum patch >>+                    
                    if(HdpMasterOrUser == USER_NVME_HDP)
                    {
                        if(SmmHdpStruct->UserNVMeHdpSize == 0) continue;
                        if(*BufferSize < SmmHdpStruct->UserNVMeHdpSize)
                        {
                            *BufferSize = SmmHdpStruct->UserNVMeHdpSize;
                            return EFI_BUFFER_TOO_SMALL;
                        }
                        
                        *BufferSize = SmmHdpStruct->UserNVMeHdpSize;
                        MemCpy(HashedBuffer, SmmHdpStruct->UserNVMeHdp, SmmHdpStruct->UserNVMeHdpSize);
                        return EFI_SUCCESS;
                    }
                    
                    if(HdpMasterOrUser == ADMIN_NVME_HDP)
                    {
                        if(SmmHdpStruct->AdminNVMeHdpSize == 0) continue;
                        if(*BufferSize < SmmHdpStruct->AdminNVMeHdpSize)
                        {
                            *BufferSize = SmmHdpStruct->AdminNVMeHdpSize;
                            return EFI_BUFFER_TOO_SMALL;
                        }
                        
                        *BufferSize = SmmHdpStruct->AdminNVMeHdpSize;
                        MemCpy(HashedBuffer, SmmHdpStruct->AdminNVMeHdp, SmmHdpStruct->AdminNVMeHdpSize);
                        return EFI_SUCCESS;
                    }
//EIP577869 update OpalPasswordSupport minimum patch <<+					
                }
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    SmmReadHdpByPrintPort
        Protocol interface to get hdp by printed port.
    
    @param LEM_PASSWORD_TYPE  PasswordType,
    @param UINT8  HdpMasterOrUser,
    @param HDP_STORE_STRUCT *HdpStruct
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SmmReadHdpByPrintPort(
    IN     LEM_PASSWORD_TYPE  PasswordType,
    IN     UINT8  HdpMasterOrUser,
    IN OUT HDP_STORE_STRUCT *HdpStruct
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    if(HdpMasterOrUser == USER_HDP)
        Status = SmmReadHddPasswordByPrintPort(PasswordType, HdpStruct->PrintPort, USER_HDP, &HdpStruct->UserHdpSize, HdpStruct->UserHdp);
    
    if(HdpMasterOrUser == MASTER_HDP)
        Status = SmmReadHddPasswordByPrintPort(PasswordType, HdpStruct->PrintPort, MASTER_HDP, &HdpStruct->MasterHdpSize, HdpStruct->MasterHdp);

//EIP577869 update OpalPasswordSupport minimum patch >>+
    if(HdpMasterOrUser == USER_NVME_HDP)
        Status = SmmReadHddPasswordByPrintPort(PasswordType, HdpStruct->PrintPort, USER_NVME_HDP, &HdpStruct->UserNVMeHdpSize, HdpStruct->UserNVMeHdp);
    
    if(HdpMasterOrUser == ADMIN_NVME_HDP)
        Status = SmmReadHddPasswordByPrintPort(PasswordType, HdpStruct->PrintPort, ADMIN_NVME_HDP, &HdpStruct->AdminNVMeHdpSize, HdpStruct->AdminNVMeHdp);
//EIP577869 update OpalPasswordSupport minimum patch <<+
    
    return Status;
}

/**
    SmmSaveHdpByPrintPort
    
    @param LEM_PASSWORD_TYPE  PasswordType,
    @param UINT8  HdpMasterOrUser,
    @param HDP_STORE_STRUCT *HdpStruct
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SmmSaveHdpByPrintPort(
    IN     LEM_PASSWORD_TYPE  PasswordType,
    IN     UINT8  HdpMasterOrUser,
    IN OUT HDP_STORE_STRUCT *HdpStruct
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    DLINK                       *Dlink;
    PASSWORD_DLINK              *PswDlink;
    HDP_STORE_STRUCT            *SmmHdpStruct;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SmmSaveHdpByPrintPort entry \n"));
    for(Dlink = gLemPswSmmList->pHead; Dlink != NULL; Dlink = Dlink->pNext)
    {
        PswDlink = OUTTER(Dlink, Link, PASSWORD_DLINK);
        if(PswDlink->PasswordType == PasswordType)
        {
            if(PswDlink->Data)
            {
                SmmHdpStruct = (HDP_STORE_STRUCT *)PswDlink->Data;
                LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SmmHdpStruct->PrintPort = %x , HdpStruct->PrintPort = %x \n" ,SmmHdpStruct->PrintPort,HdpStruct->PrintPort )); //EIP577869+
                if(SmmHdpStruct->PrintPort == HdpStruct->PrintPort)
                {
                    SmmHdpStruct->SystemHDPType = HdpStruct->SystemHDPType;
                    if(HdpMasterOrUser == USER_HDP)
                    {
                        SmmHdpStruct->UserHdpSize = HdpStruct->UserHdpSize;
                        MemCpy(SmmHdpStruct->UserHdp, HdpStruct->UserHdp, SmmHdpStruct->UserHdpSize);
                        
                        return EFI_SUCCESS;
                    }
                    
                    if(HdpMasterOrUser == MASTER_HDP)
                    {
                        SmmHdpStruct->MasterHdpSize = HdpStruct->MasterHdpSize;
                        MemCpy(SmmHdpStruct->MasterHdp, HdpStruct->MasterHdp, SmmHdpStruct->MasterHdpSize);
                        
                        return EFI_SUCCESS;
                    }

//EIP577869 update OpalPasswordSupport minimum patch >>+                    
                    if(HdpMasterOrUser == USER_NVME_HDP)
                    {
                        SmmHdpStruct->UserNVMeHdpSize = HdpStruct->UserNVMeHdpSize;
                        MemCpy(SmmHdpStruct->UserNVMeHdp, HdpStruct->UserNVMeHdp, SmmHdpStruct->UserNVMeHdpSize);
                        
                        return EFI_SUCCESS;
                    }
                    
                    if(HdpMasterOrUser == ADMIN_NVME_HDP)
                    {
                        SmmHdpStruct->AdminNVMeHdpSize = HdpStruct->AdminNVMeHdpSize;
                        MemCpy(SmmHdpStruct->AdminNVMeHdp, HdpStruct->AdminNVMeHdp, SmmHdpStruct->AdminNVMeHdpSize);
                        
                        return EFI_SUCCESS;
                    }
//EIP577869 update OpalPasswordSupport minimum patch <<+					
                }
            }
        }
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] PswDlink->PasswordType = %x \n" ,PasswordType)); //EIP577869+
    PswDlink = AllocateZeroPool(sizeof(PASSWORD_DLINK));
    PswDlink->PasswordType = PasswordType;
    PswDlink->Data = AllocateZeroPool(sizeof(HDP_STORE_STRUCT));
    SmmHdpStruct = (HDP_STORE_STRUCT *)PswDlink->Data;
    
    SmmHdpStruct->PrintPort = HdpStruct->PrintPort;
    SmmHdpStruct->SystemHDPType = HdpStruct->SystemHDPType;
    
    if(HdpMasterOrUser == USER_HDP)
    {
        SmmHdpStruct->UserHdpSize = HdpStruct->UserHdpSize;
        MemCpy(SmmHdpStruct->UserHdp, HdpStruct->UserHdp, SmmHdpStruct->UserHdpSize); 
    }
    
    if(HdpMasterOrUser == MASTER_HDP)
    {
        SmmHdpStruct->MasterHdpSize = HdpStruct->MasterHdpSize;
        MemCpy(SmmHdpStruct->MasterHdp, HdpStruct->MasterHdp, SmmHdpStruct->MasterHdpSize);
    }
    
//EIP577869 update OpalPasswordSupport minimum patch >>+
    if(HdpMasterOrUser == USER_NVME_HDP)
    {
        SmmHdpStruct->UserNVMeHdpSize = HdpStruct->UserNVMeHdpSize;
        MemCpy(SmmHdpStruct->UserNVMeHdp, HdpStruct->UserNVMeHdp, SmmHdpStruct->UserNVMeHdpSize); 
    }
    
    if(HdpMasterOrUser == ADMIN_NVME_HDP)
    {
        SmmHdpStruct->AdminNVMeHdpSize = HdpStruct->AdminNVMeHdpSize;
        MemCpy(SmmHdpStruct->AdminNVMeHdp, HdpStruct->AdminNVMeHdp, SmmHdpStruct->AdminNVMeHdpSize);
    }
//EIP577869 update OpalPasswordSupport minimum patch <<+
    
    DListAdd(gLemPswSmmList, &PswDlink->Link);
    
    return EFI_SUCCESS;
}

/**
    PswSmmCommunicationHandler
        Copy the Password to smmram for smm protocol use.
    
    @param EFI_HANDLE DispatchHandle,
    @param VOID *Context,
    @param VOID *CommBuffer,
    @param UINTN *CommBufferSize
    
    @retval EFI_STATUS
    
**/
EFI_STATUS EFIAPI PswSmmCommunicationHandler(
    IN EFI_HANDLE DispatchHandle,
    IN CONST VOID *Context,
    IN OUT VOID *CommBuffer,
    IN OUT UINTN *CommBufferSize
){
    EFI_STATUS                  Status = EFI_SUCCESS;
    PASSWORD_SMM_COMMUNICATE_DATA    *PasswordSmmCommunicateData = (PASSWORD_SMM_COMMUNICATE_DATA *)CommBuffer;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] PswSmmCommunicationHandler entry \n"));
    
    if(PasswordSmmCommunicateData->Signature != '$PSW') return EFI_UNSUPPORTED;
    
    switch (PasswordSmmCommunicateData->FunctionNumber)
    {
        case READ_HDP_BY_PRINTPORT_SUB_FUN:
            Status = SmmReadHdpByPrintPort(PasswordSmmCommunicateData->PasswordType, PasswordSmmCommunicateData->HdpMasterOrUser, (HDP_STORE_STRUCT *)&PasswordSmmCommunicateData->HdpStoreStruct);
            break;
        case SAVE_HDP_BY_PRINTPORT_SUB_FUN:
            Status = SmmSaveHdpByPrintPort(PasswordSmmCommunicateData->PasswordType, PasswordSmmCommunicateData->HdpMasterOrUser, (HDP_STORE_STRUCT *)&PasswordSmmCommunicateData->HdpStoreStruct);
            break;
            
        case READ_POP_SUB_FUN:
        case SAVE_POP_SUB_FUN:
        case READ_PAP_SUB_FUN:
        case SAVE_PAP_SUB_FUN:
        default:
            Status = EFI_INVALID_PARAMETER;
            break;
    }
    
    PasswordSmmCommunicateData->Function_Status = Status;
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] PswSmmCommunicationHandler = %r\n",Status));
    return Status;
}

/**
    PAPPOPCheckInstalled
    
    @param 
    
    @retval UINT32
    
**/
UINT32
PAPPOPCheckInstalled(
){
    EFI_STATUS                  Status = EFI_SUCCESS;
    CHAR16                      ZeroPassword[SETUP_PASSWORD_LENGTH];
    AMITSESETUP                 AMITSESetupVar;
    UINTN                       VarSize = 0;
    UINT32                      PAPPOPInstalled = 0;
    
    
    MemSet( (VOID*)ZeroPassword , sizeof(ZeroPassword), 0x00);
    
    VarSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable( L"AMITSESetup", &gAmiTseSetupVarGuid, NULL, &VarSize, &AMITSESetupVar);
    if(!EFI_ERROR(Status)){
        if(MemCmp( (VOID*)AMITSESetupVar.AdminPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )){
            PAPPOPInstalled |= LEM_ADMINISTRATOR_PASSWORD;
        }
        
        if(MemCmp( (VOID*)AMITSESetupVar.UserPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )){
            PAPPOPInstalled |= LEM_POWER_ON_PASSWORD;
        }
    }
    
    return PAPPOPInstalled;
}

/**
    UpdateCustomPasswordModeRetryCount
    
    @param LEM_PASSWORD_SMM_READ_PROTOCOL *LenovoPswSmmReadProtocol
    
    @retval VOID
    
**/
VOID
UpdateCustomPasswordModeRetryCount(
    IN LEM_PASSWORD_SMM_READ_PROTOCOL *LenovoPswSmmReadProtocol
){
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       VarSize = 0;
    SETUP_DATA                  SetupData;
    EFI_GUID                    gSetupGuid = SETUP_GUID;
    //Custom password mode enabled: Default value is Unlimited.
    UINT64                      MaximumRetryCount = ~1;
    UINT32                      PAPPOPInstalled = 0;
    
    
    PAPPOPInstalled = PAPPOPCheckInstalled();
    
    VarSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable (L"Setup", &gSetupGuid, NULL, &VarSize, &SetupData);
    if(!EFI_ERROR(Status)){
        if(SetupData.CustomPasswordMode){
            switch(SetupData.MaxPasswordRetry){
            case 1:
            case 3:
                MaximumRetryCount = SetupData.MaxPasswordRetry;
                break;
                
            case 0:
                MaximumRetryCount = 100;
                break;
                
            case 2:
                MaximumRetryCount = ~1;
                break;
                
            default:
                break;
            }
            
            if(PAPPOPInstalled & LEM_ADMINISTRATOR_PASSWORD){
                LenovoPswSmmReadProtocol->PAPMaximumRetryCount = MaximumRetryCount;
            }else if(PAPPOPInstalled & LEM_POWER_ON_PASSWORD){
                LenovoPswSmmReadProtocol->POPMaximumRetryCount = MaximumRetryCount;
            }
            if ( SysMgmtPswPresent() )
                LenovoPswSmmReadProtocol->SysMgmtPswMaximumRetryCount = MaximumRetryCount ;
        }
    }
}

/**
    InSmmFunction
    
    @param EFI_HANDLE       ImageHandle,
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
    EFI_HANDLE                  gHandle = NULL;
    EFI_HANDLE                  PswSmiHandle = NULL;
    LEM_PASSWORD_SMM_READ_PROTOCOL *LenovoPswSmmReadProtocol = NULL;
    
    InitAmiSmmLib( ImageHandle, SystemTable );
    
    DListInit(gLemPswSmmList);
    
    RegisterPasswordUpdateProtocolNotify();
    
    LenovoPswSmmReadProtocol = AllocateZeroPool(sizeof(LEM_PASSWORD_SMM_READ_PROTOCOL));
    if(LenovoPswSmmReadProtocol == NULL) return EFI_BUFFER_TOO_SMALL;
    
    LenovoPswSmmReadProtocol->SmmReadHddPasswordByPrintPort = SmmReadHddPasswordByPrintPort;
    LenovoPswSmmReadProtocol->SmmReadHddPasswordType = SmmReadHddPasswordType;
    LenovoPswSmmReadProtocol->PAPPOPCheckInstalled = PAPPOPCheckInstalled;
    LenovoPswSmmReadProtocol->PAPMaximumRetryCount = MAX_PAP_POP_RETRY_COUNT;
    LenovoPswSmmReadProtocol->POPMaximumRetryCount = MAX_PAP_POP_RETRY_COUNT;
    LenovoPswSmmReadProtocol->SysMgmtPswMaximumRetryCount =
            MAX_PAP_POP_RETRY_COUNT ; // the retried count about the system management password is
                                      // equal to the PAP and POP.
    
    UpdateCustomPasswordModeRetryCount(LenovoPswSmmReadProtocol);
    
    Status = pSmst->SmmInstallProtocolInterface(
                    &gHandle,
                    &gLemPasswordSmmStoreProtocolGuid, 
                    EFI_NATIVE_INTERFACE,
                    LenovoPswSmmReadProtocol
                 );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] LEMPasswordStoreProtocolSmm InSmmFunction = %r \n",Status));
    
    Status = pSmst->SmiHandlerRegister(PswSmmCommunicationHandler, &gLemPasswordSmmCommunicationGuid, &PswSmiHandle);
    
    return Status;
}

/**
    LEMPasswordStoreProtocolSmmEntryPoint
    
    @param EFI_HANDLE       ImageHandle,
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMPasswordStoreProtocolSmmEntryPoint(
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
