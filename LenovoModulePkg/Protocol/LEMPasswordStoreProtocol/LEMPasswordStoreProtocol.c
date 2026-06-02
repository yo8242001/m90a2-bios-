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
#include "Efi.h"
#include "token.h"
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\DxeSmmReadyToLock.h>
#include <Protocol\SmmCommunication.h>
#include <LEMCommonDef.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include "LEMPasswordStoreLcl.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

EFI_STATUS 
ReadHddPasswordByPrintPort(
  IN     LEM_PASSWORD_TYPE PasswordType,
  IN     UINT8             PrintedPortNum,
  IN     UINT8             HdpMasterOrUser,  
  IN OUT UINT32            *BufferSize,      // buffer size in byte
  IN OUT UINT8             *HashedBuffer     // buffer pointer
);

EFI_STATUS 
ReadPreviousStoragePassword(
  IN OUT UINT32 *BufferSize,        // size in byte of password buffer
  IN OUT UINT8  **HashedBuffer,         // password buffer pointer
  IN OUT UINT8  *MasterOrUser
);

EFI_STATUS 
SaveHddPasswordByPrintPort(
  IN     LEM_PASSWORD_TYPE PasswordType,
  IN     UINT8             PrintedPortNum,
  IN     UINT8             HdpMasterOrUser,
  IN     UINT32            BufferSize,
  IN     UINT8             SystemHDPType,
  IN OUT UINT8             *HashedBuffer
);

EFI_STATUS ReadSystemPOP(
  IN OUT UINT32 *BufferSize,
  IN OUT UINT8  *HashedBuffer
);

EFI_STATUS SaveSystemPOP(
  IN     UINT32 BufferSize,
  IN     UINT8  *HashedBuffer
);

EFI_STATUS ReadSystemPAP(
  IN OUT UINT32 *BufferSize,
  IN OUT UINT8  *HashedBuffer
);

EFI_STATUS SaveSystemPAP(
  IN     UINT32 BufferSize,
  IN     UINT8  *HashedBuffer
);

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

DLIST LemPswListStruct;
DLIST *gLemPswList = &LemPswListStruct;

LEM_PASSWORD_STORE_PROTOCOL  gPasswordStoreProtocol =
{
    ReadHddPasswordByPrintPort,
    ReadPreviousStoragePassword,
    SaveHddPasswordByPrintPort,
    ReadSystemPOP,
    SaveSystemPOP,
    ReadSystemPAP,
    SaveSystemPAP,
    LenovoPasswordStoreGetVariable,
    LenovoPasswordStoreSetVariable
};

EFI_SMM_COMMUNICATION_PROTOCOL  *gSmmCommunication = NULL;
EFI_GUID gEfiSmmCommunicationProtocolGuid = EFI_SMM_COMMUNICATION_PROTOCOL_GUID;
VOID                            *CommunicateBuffer = NULL;
EFI_SMM_COMMUNICATE_HEADER      *SmmCommunicateHeader = NULL;
PASSWORD_SMM_COMMUNICATE_DATA   *PasswordSmmCommunicateData = NULL;
HDP_STORE_STRUCT                *SmmHdpStoreStruct = NULL;
#define BDS_CONNECT_DRIVERS_PROTOCOL_GUID \
    { 0x3aa83745, 0x9454, 0x4f7a, { 0xa7, 0xc0, 0x90, 0xdb, 0xd0, 0x2f, 0xab, 0x8e } }

EFI_GUID BdsConnectDriversProtocolGuid = BDS_CONNECT_DRIVERS_PROTOCOL_GUID;

#define SMM_PASSWORD_COMMUNICATE_SIZE (OFFSET_OF(EFI_SMM_COMMUNICATE_HEADER, Data) + sizeof(PASSWORD_SMM_COMMUNICATE_DATA))

//------------------------------------------------------------------------------
typedef struct _PREVIOUS_PASSWORD_STRUCT{
   UINT8    MasterOrUser;
   UINT32   PasswordSize;
   UINT8    Password[MaxSmmUserMasterHdpBuffSize];
}PREVIOUS_PASSWORD_STRUCT;

PREVIOUS_PASSWORD_STRUCT    *PreviousPassword = NULL;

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
VOID*
AllocateZeroPool(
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
        Clear and free pool
    
    @param VOID   *Buffer,
    @param UINTN  Size
    
    @retval VOID
    
**/
static 
VOID
ClearAndFreePool(
    IN VOID  *Buffer,
    IN UINTN Size
)
{
    MemSet(Buffer, Size, 0x00);
    pBS->FreePool(Buffer);  
}

/**
    LemSmmPasswordInterface
    
    @param UINT8  FunctionNumber,
    @param LEM_PASSWORD_TYPE  PasswordType,
    @param UINT8  HdpMasterOrUser
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LemSmmPasswordInterface(
  IN     UINT8             FunctionNumber,
  IN     LEM_PASSWORD_TYPE PasswordType,
  IN     UINT8             HdpMasterOrUser
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       CommunicateBufferSize = SMM_PASSWORD_COMMUNICATE_SIZE;
    
    
    SmmCommunicateHeader->MessageLength  = sizeof(PASSWORD_SMM_COMMUNICATE_DATA);
    pBS->CopyMem(&SmmCommunicateHeader->HeaderGuid, &gLemPasswordSmmCommunicationGuid, sizeof(EFI_GUID));
    
    PasswordSmmCommunicateData->Signature = '$PSW';
    PasswordSmmCommunicateData->FunctionNumber = FunctionNumber;
    PasswordSmmCommunicateData->PasswordType = PasswordType;
    PasswordSmmCommunicateData->HdpMasterOrUser = HdpMasterOrUser;
    
    Status = gSmmCommunication->Communicate(gSmmCommunication, CommunicateBuffer, &CommunicateBufferSize);
    Status = PasswordSmmCommunicateData->Function_Status;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] LemSmmPasswordInterface Communicate = %r \n",Status));
    return Status;
}

/**
    ReadHddPasswordByPrintPort
    
    @param LEM_PASSWORD_TYPE  PasswordType,
    @param UINT8  PrintedPortNum,
    @param UINT8  HdpMasterOrUser,  
    @param UINT32 *BufferSize,      // buffer size in byte
    @param UINT8  *HashedBuffer     // buffer pointer
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
ReadHddPasswordByPrintPort(
  IN     LEM_PASSWORD_TYPE  PasswordType,
  IN     UINT8              PrintedPortNum,
  IN     UINT8              HdpMasterOrUser,  
  IN OUT UINT32             *BufferSize,      // buffer size in byte
  IN OUT UINT8              *HashedBuffer     // buffer pointer
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    DLINK                       *Dlink;
    PASSWORD_DLINK              *PswDlink;
    HDP_STORE_STRUCT            *HdpStruct;
    
    if(BufferSize == NULL ) return EFI_INVALID_PARAMETER;
    if(*BufferSize != 0 && HashedBuffer == NULL) return EFI_INVALID_PARAMETER;
    if(PasswordType != LEM_ATA_HARDDISK_PASSWORD && PasswordType != LEM_NVME_HARDDISK_PASSWORD) return EFI_INVALID_PARAMETER;
//EIP577869 update OpalPasswordSupport minimum patch >>+	
    if(HdpMasterOrUser != USER_HDP && HdpMasterOrUser != MASTER_HDP && HdpMasterOrUser != USER_NVME_HDP && HdpMasterOrUser != ADMIN_NVME_HDP) return EFI_INVALID_PARAMETER;
//EIP577869 update OpalPasswordSupport minimum patch <<+
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] ReadHddPasswordByPrintPort entry \n"));
    
    if(gSmmCommunication){
        SmmHdpStoreStruct->PrintPort = PrintedPortNum;
        
        Status = LemSmmPasswordInterface(READ_HDP_BY_PRINTPORT_SUB_FUN, PasswordType, HdpMasterOrUser);
        
        if(HdpMasterOrUser == USER_HDP){
            if( *BufferSize < SmmHdpStoreStruct->UserHdpSize)
            {
                *BufferSize = SmmHdpStoreStruct->UserHdpSize;
                return EFI_BUFFER_TOO_SMALL;
            }
            *BufferSize =  SmmHdpStoreStruct->UserHdpSize;
            MemCpy(HashedBuffer, SmmHdpStoreStruct->UserHdp, SmmHdpStoreStruct->UserHdpSize);
        }
        
        if(HdpMasterOrUser == MASTER_HDP){
            if( *BufferSize < SmmHdpStoreStruct->MasterHdpSize)
            {
                *BufferSize = SmmHdpStoreStruct->MasterHdpSize;
                return EFI_BUFFER_TOO_SMALL;
            }
            *BufferSize =  SmmHdpStoreStruct->MasterHdpSize;
            MemCpy(HashedBuffer, SmmHdpStoreStruct->MasterHdp, SmmHdpStoreStruct->MasterHdpSize);
        }

//EIP577869 update OpalPasswordSupport minimum patch >>+        
        if(HdpMasterOrUser == USER_NVME_HDP){
            if( *BufferSize < SmmHdpStoreStruct->UserNVMeHdpSize)
            {
                *BufferSize = SmmHdpStoreStruct->UserNVMeHdpSize;
                return EFI_BUFFER_TOO_SMALL;
            }
            *BufferSize =  SmmHdpStoreStruct->UserNVMeHdpSize;
            MemCpy(HashedBuffer, SmmHdpStoreStruct->UserNVMeHdp, SmmHdpStoreStruct->UserNVMeHdpSize);
        }
        
        if(HdpMasterOrUser == ADMIN_NVME_HDP){
            if( *BufferSize < SmmHdpStoreStruct->AdminNVMeHdpSize)
            {
                *BufferSize = SmmHdpStoreStruct->AdminNVMeHdpSize;
                return EFI_BUFFER_TOO_SMALL;
            }
            *BufferSize =  SmmHdpStoreStruct->AdminNVMeHdpSize;
            MemCpy(HashedBuffer, SmmHdpStoreStruct->AdminNVMeHdp, SmmHdpStoreStruct->AdminNVMeHdpSize);
        }
//EIP577869 update OpalPasswordSupport minimum patch <<+
        
        return Status;
    }
    
    for(Dlink = gLemPswList->pHead; Dlink != NULL; Dlink = Dlink->pNext)
    {
        PswDlink = OUTTER(Dlink, Link, PASSWORD_DLINK);
        if(PswDlink->PasswordType == PasswordType)
        {
            if(PswDlink->Data)
            {
                HdpStruct = (HDP_STORE_STRUCT *)PswDlink->Data;
                if(HdpStruct->PrintPort == PrintedPortNum)
                {
                    if(HdpMasterOrUser == USER_HDP)
                    {
                        if(HdpStruct->UserHdpSize == 0) continue;
                        if( *BufferSize < HdpStruct->UserHdpSize)
                        {
                            *BufferSize = HdpStruct->UserHdpSize;
                            return EFI_BUFFER_TOO_SMALL;
                        }
                        
                        MemCpy(HashedBuffer, HdpStruct->UserHdp, HdpStruct->UserHdpSize);
                        *BufferSize = HdpStruct->UserHdpSize;
                        return EFI_SUCCESS;
                    }
                    
                    if(HdpMasterOrUser == MASTER_HDP)
                    {
                        if(HdpStruct->MasterHdpSize == 0) continue;
                        if( *BufferSize < HdpStruct->MasterHdpSize)
                        {
                            *BufferSize = HdpStruct->MasterHdpSize;
                            return EFI_BUFFER_TOO_SMALL;
                        }
                        
                        MemCpy(HashedBuffer, HdpStruct->MasterHdp, HdpStruct->MasterHdpSize);
                        *BufferSize =  HdpStruct->MasterHdpSize;  
                        return EFI_SUCCESS;
                    }

//EIP577869 update OpalPasswordSupport minimum patch>>+                    
                    if(HdpMasterOrUser == USER_NVME_HDP)
                    {
                        if(HdpStruct->UserNVMeHdpSize == 0) continue;
                        if( *BufferSize < HdpStruct->UserNVMeHdpSize)
                        {
                            *BufferSize = HdpStruct->UserNVMeHdpSize;
                            return EFI_BUFFER_TOO_SMALL;
                        }
                        
                        MemCpy(HashedBuffer, HdpStruct->UserNVMeHdp, HdpStruct->UserNVMeHdpSize);
                        *BufferSize = HdpStruct->UserNVMeHdpSize;
                        return EFI_SUCCESS;
                    }
                    
                    if(HdpMasterOrUser == ADMIN_NVME_HDP)
                    {
                        if(HdpStruct->AdminNVMeHdpSize == 0) continue;
                        if( *BufferSize < HdpStruct->AdminNVMeHdpSize)
                        {
                            *BufferSize = HdpStruct->AdminNVMeHdpSize;
                            return EFI_BUFFER_TOO_SMALL;
                        }
                        
                        MemCpy(HashedBuffer, HdpStruct->AdminNVMeHdp, HdpStruct->AdminNVMeHdpSize);
                        *BufferSize =  HdpStruct->AdminNVMeHdpSize;  
                        return EFI_SUCCESS;
                    }
//EIP577869 update OpalPasswordSupport minimum patch<<+				
                }
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    ReadPreviousStoragePassword
    
    @param LEM_PASSWORD_TYPE  PasswordType,
    @param UINT32  *BufferSize,        // size in byte of password buffer
    @param UINT8   **HashedBuffer,         // password buffer pointer
    @param UINT8   *MasterOrUser
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
ReadPreviousStoragePassword(
  IN OUT UINT32 *BufferSize,        // size in byte of password buffer
  IN OUT UINT8  **HashedBuffer,         // password buffer pointer
  IN OUT UINT8  *MasterOrUser
)
{
    if(PreviousPassword == NULL) return EFI_NOT_FOUND;
    
    
    *BufferSize = PreviousPassword->PasswordSize;
    *MasterOrUser = PreviousPassword->MasterOrUser;
    *HashedBuffer = PreviousPassword->Password;
    
    return EFI_SUCCESS;
}

/**
    SaveToPreviousPasswordBuffer
    
    @param UINT32  *BufferSize,        // size in byte of password buffer
    @param UINT8   **HashedBuffer,     // password buffer pointer
    @param UINT8   MasterOrUser
    
    @retval VOID
    
**/
VOID
SaveToPreviousPasswordBuffer(
  IN UINT32 BufferSize,        // size in byte of password buffer
  IN UINT8  *HashedBuffer,     // password buffer pointer
  IN UINT8  MasterOrUser
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    if(PreviousPassword == NULL){
        Status = pBS->AllocatePool(EfiBootServicesCode, sizeof(PREVIOUS_PASSWORD_STRUCT), &PreviousPassword);
        if(EFI_ERROR(Status)) return;
        pBS->SetMem(PreviousPassword, sizeof(PREVIOUS_PASSWORD_STRUCT), 0);
    }
    
    PreviousPassword->MasterOrUser = MasterOrUser;
    PreviousPassword->PasswordSize = BufferSize;
    
    pBS->SetMem(PreviousPassword->Password, MaxSmmUserMasterHdpBuffSize, 0);
    pBS->CopyMem(PreviousPassword->Password, HashedBuffer, BufferSize);
    
    return;
}

/**
    SaveHddPasswordByPrintPort
        here the single hashed password will be stored.
    
    @param LEM_PASSWORD_TYPE  PasswordType,
    @param UINT8  PrintedPortNum,
    @param UINT8  HdpMasterOrUser,
    @param UINT32 BufferSize,
    @param UINT8  SystemHDPType,
    @param UINT8  *HashedBuffer
    
    @retval VOID
    
**/
EFI_STATUS 
SaveHddPasswordByPrintPort(
    IN     LEM_PASSWORD_TYPE PasswordType,
    IN     UINT8             PrintedPortNum,
    IN     UINT8             HdpMasterOrUser,
    IN     UINT32            BufferSize,
    IN     UINT8             SystemHDPType,
    IN     UINT8             *HashedBuffer
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    DLINK                       *Dlink;
    PASSWORD_DLINK              *PswDlink;
    HDP_STORE_STRUCT            *HdpStruct;
    
    if(BufferSize == 0 || HashedBuffer == NULL) return EFI_INVALID_PARAMETER;
    if(PasswordType != LEM_ATA_HARDDISK_PASSWORD && PasswordType != LEM_NVME_HARDDISK_PASSWORD) return EFI_INVALID_PARAMETER;
//EIP577869 update OpalPasswordSupport minimum patch>>+
    if(HdpMasterOrUser != USER_HDP && HdpMasterOrUser != MASTER_HDP && HdpMasterOrUser != USER_NVME_HDP && HdpMasterOrUser != ADMIN_NVME_HDP) return EFI_INVALID_PARAMETER;
//EIP577869 update OpalPasswordSupport minimum patch<<+
    
    if(BufferSize > MaxSmmUserMasterHdpBuffSize){
        ASSERT_EFI_ERROR(EFI_BUFFER_TOO_SMALL);
    }
    
    SaveToPreviousPasswordBuffer(BufferSize, HashedBuffer, HdpMasterOrUser);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SaveHddPasswordByPrintPort entry \n"));
    if(gSmmCommunication){
        SmmHdpStoreStruct->PrintPort = PrintedPortNum;
        SmmHdpStoreStruct->SystemHDPType = SystemHDPType;
        
        if(HdpMasterOrUser == USER_HDP)
        {
            SmmHdpStoreStruct->UserHdpSize = BufferSize;
            MemCpy(SmmHdpStoreStruct->UserHdp, HashedBuffer, SmmHdpStoreStruct->UserHdpSize);
        }
        
        if(HdpMasterOrUser == MASTER_HDP)
        {
            SmmHdpStoreStruct->MasterHdpSize = BufferSize;
            MemCpy(SmmHdpStoreStruct->MasterHdp, HashedBuffer, SmmHdpStoreStruct->MasterHdpSize);
        }
        
//EIP577869 update OpalPasswordSupport minimum patch>>+	
        if(HdpMasterOrUser == USER_NVME_HDP)
        {
            SmmHdpStoreStruct->UserNVMeHdpSize = BufferSize;
            MemCpy(SmmHdpStoreStruct->UserNVMeHdp, HashedBuffer, SmmHdpStoreStruct->UserNVMeHdpSize);
        }
        
        if(HdpMasterOrUser == ADMIN_NVME_HDP)
        {
            SmmHdpStoreStruct->AdminNVMeHdpSize = BufferSize;
            MemCpy(SmmHdpStoreStruct->AdminNVMeHdp, HashedBuffer, SmmHdpStoreStruct->AdminNVMeHdpSize);
        }
//EIP577869 update OpalPasswordSupport minimum patch<<+
        
        Status = LemSmmPasswordInterface(SAVE_HDP_BY_PRINTPORT_SUB_FUN, PasswordType, HdpMasterOrUser);
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SaveHddPasswordByPrintPort LemSmmPasswordInterface Status = %r \n" , Status)); //EIP577869+
        return Status;
    }
    
    for(Dlink = gLemPswList->pHead; Dlink != NULL; Dlink = Dlink->pNext)
    {
        PswDlink = OUTTER(Dlink, Link, PASSWORD_DLINK);
        if(PswDlink->PasswordType == PasswordType)
        {
            if(PswDlink->Data)
            {
                HdpStruct = (HDP_STORE_STRUCT *)PswDlink->Data;
                if(HdpStruct->PrintPort == PrintedPortNum)
                {
                    HdpStruct->SystemHDPType = SystemHDPType;
                    if(HdpMasterOrUser == USER_HDP)
                    {
                        HdpStruct->UserHdpSize = BufferSize;
                        MemCpy(HdpStruct->UserHdp, HashedBuffer, HdpStruct->UserHdpSize);
                        
                        return EFI_SUCCESS;
                    }
                    
                    if(HdpMasterOrUser == MASTER_HDP)
                    {
                        HdpStruct->MasterHdpSize = BufferSize;
                        MemCpy(HdpStruct->MasterHdp, HashedBuffer, HdpStruct->MasterHdpSize);
                        
                        return EFI_SUCCESS;
                    }
                    
//EIP577869 update OpalPasswordSupport minimum patch>>+	
                    if(HdpMasterOrUser == USER_NVME_HDP)
                    {
                        HdpStruct->UserNVMeHdpSize = BufferSize;
                        MemCpy(HdpStruct->UserNVMeHdp, HashedBuffer, HdpStruct->UserNVMeHdpSize);
                        
                        return EFI_SUCCESS;
                    }
                    
                    if(HdpMasterOrUser == ADMIN_NVME_HDP)
                    {
                        HdpStruct->AdminNVMeHdpSize = BufferSize;
                        MemCpy(HdpStruct->AdminNVMeHdp, HashedBuffer, HdpStruct->AdminNVMeHdpSize);
                        
                        return EFI_SUCCESS;
                    }
//EIP577869 update OpalPasswordSupport minimum patch<<+						
                }
            }
        }
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] PswDlink->PasswordType = %x \n" ,PasswordType)); //EIP577869+
    PswDlink = AllocateZeroPool(sizeof(PASSWORD_DLINK));
    PswDlink->PasswordType = PasswordType;
    PswDlink->Data = AllocateZeroPool(sizeof(HDP_STORE_STRUCT));
    HdpStruct = (HDP_STORE_STRUCT *)PswDlink->Data;
    
    HdpStruct->PrintPort = PrintedPortNum;
    HdpStruct->SystemHDPType = SystemHDPType;
    
    if(HdpMasterOrUser == USER_HDP)
    {
        HdpStruct->UserHdpSize = BufferSize;
        MemCpy(HdpStruct->UserHdp, HashedBuffer, HdpStruct->UserHdpSize); 
    }
    
    if(HdpMasterOrUser == MASTER_HDP)
    {
        HdpStruct->MasterHdpSize = BufferSize;
        MemCpy(HdpStruct->MasterHdp, HashedBuffer, HdpStruct->MasterHdpSize);
    }

//EIP577869 update OpalPasswordSupport minimum patch>>+
    if(HdpMasterOrUser == USER_NVME_HDP)
    {
        HdpStruct->UserNVMeHdpSize = BufferSize;
        MemCpy(HdpStruct->UserNVMeHdp, HashedBuffer, HdpStruct->UserNVMeHdpSize); 
    }
    
    if(HdpMasterOrUser == ADMIN_NVME_HDP)
    {
        HdpStruct->AdminNVMeHdpSize = BufferSize;
        MemCpy(HdpStruct->AdminNVMeHdp, HashedBuffer, HdpStruct->AdminNVMeHdpSize);
    }
//EIP577869 update OpalPasswordSupport minimum patch<<+
    
    DListAdd(gLemPswList, &PswDlink->Link);
    
    return EFI_SUCCESS;
}

/**
    ReadSystemPAPPOP
    
    @param LEM_PASSWORD_TYPE  PasswordType,
    @param UINT32  *BufferSize,
    @param UINT8  *HashedBuffer
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadSystemPAPPOP(
    IN LEM_PASSWORD_TYPE PasswordType,
    IN OUT UINT32        *BufferSize,
    IN OUT UINT8         *HashedBuffer
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    DLINK                       *Dlink;
    PASSWORD_DLINK              *PswDlink;
    PAP_POP_STORE_STRUCT        *PapPopStruct;
    
    if(PasswordType != LEM_ADMINISTRATOR_PASSWORD && PasswordType != LEM_POWER_ON_PASSWORD) return EFI_INVALID_PARAMETER;
    if(BufferSize == NULL ) return EFI_INVALID_PARAMETER;
    if(*BufferSize != 0 && HashedBuffer == NULL) return EFI_INVALID_PARAMETER;
    
    for(Dlink = gLemPswList->pHead; Dlink != NULL; Dlink = Dlink->pNext)
    {
        PswDlink = OUTTER(Dlink, Link, PASSWORD_DLINK);
        if(PswDlink->PasswordType == PasswordType)
        {
            if(PswDlink->Data)
            {
                PapPopStruct = (PAP_POP_STORE_STRUCT *)PswDlink->Data;
                
                if((PapPopStruct->PasswordSize) && (PapPopStruct->Password != NULL))
                {
                    if(*BufferSize < PapPopStruct->PasswordSize)
                    {
                        *BufferSize = PapPopStruct->PasswordSize;
                        return EFI_BUFFER_TOO_SMALL;
                    }
                    
                    MemCpy(HashedBuffer, PapPopStruct->Password, PapPopStruct->PasswordSize);
                    *BufferSize = PapPopStruct->PasswordSize;
                    return EFI_SUCCESS;
                }
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    ReadSystemPAP
    
    @param UINT32  *BufferSize,
    @param UINT8   *HashedBuffer
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadSystemPAP(
    IN OUT UINT32 *BufferSize,
    IN OUT UINT8  *HashedBuffer
)
{
    return ReadSystemPAPPOP(LEM_ADMINISTRATOR_PASSWORD, BufferSize, HashedBuffer);
}

/**
    ReadSystemPOP
    
    @param UINT32  *BufferSize,
    @param UINT8   *HashedBuffer
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadSystemPOP(
  IN OUT UINT32 *BufferSize,
  IN OUT UINT8  *HashedBuffer
)
{
    return ReadSystemPAPPOP(LEM_POWER_ON_PASSWORD, BufferSize, HashedBuffer);
}

/**
    SaveSystemPAPPOP
    
    @param LEM_PASSWORD_TYPE  PasswordType,
    @param UINT32  *BufferSize,
    @param UINT8   *HashedBuffer
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SaveSystemPAPPOP(
  IN     LEM_PASSWORD_TYPE PasswordType,
  IN     UINT32            BufferSize,
  IN     UINT8             *HashedBuffer
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    DLINK                       *Dlink;
    PASSWORD_DLINK              *PswDlink;
    PAP_POP_STORE_STRUCT        *PapPopStruct;
    
    if(PasswordType != LEM_ADMINISTRATOR_PASSWORD && PasswordType != LEM_POWER_ON_PASSWORD) return EFI_INVALID_PARAMETER;
    if(BufferSize == 0 || HashedBuffer == NULL) return EFI_INVALID_PARAMETER;
    
    for(Dlink = gLemPswList->pHead; Dlink != NULL; Dlink = Dlink->pNext)
    {
        PswDlink = OUTTER(Dlink, Link, PASSWORD_DLINK);
        if(PswDlink->PasswordType == PasswordType)
        {
            if(PswDlink->Data)
            {
                PapPopStruct = (PAP_POP_STORE_STRUCT *)PswDlink->Data;
                if(PapPopStruct->Password) ClearAndFreePool(PapPopStruct->Password, PapPopStruct->PasswordSize);
                
                PapPopStruct->PasswordSize = BufferSize;
                PapPopStruct->Password = (UINT8 *)AllocateZeroPool(PapPopStruct->PasswordSize);
                MemCpy(PapPopStruct->Password, HashedBuffer, PapPopStruct->PasswordSize);
                
                return EFI_SUCCESS;
            }
        }
    }
    
    PswDlink = AllocateZeroPool(sizeof(PASSWORD_DLINK));
    PswDlink->PasswordType = PasswordType;
    PswDlink->Data = AllocateZeroPool(sizeof(PAP_POP_STORE_STRUCT));
    PapPopStruct = (PAP_POP_STORE_STRUCT *)PswDlink->Data;
    
    PapPopStruct->PasswordSize = BufferSize;
    PapPopStruct->Password = (UINT8 *)AllocateZeroPool(PapPopStruct->PasswordSize);
    MemCpy(PapPopStruct->Password, HashedBuffer, PapPopStruct->PasswordSize);
    
    DListAdd(gLemPswList, &PswDlink->Link);
    
    return EFI_SUCCESS;
}

/**
    SaveSystemPAP
    
    @param UINT32  *BufferSize,
    @param UINT8   *HashedBuffer
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SaveSystemPAP(
    IN     UINT32 BufferSize,
    IN     UINT8  *HashedBuffer
)
{
    return SaveSystemPAPPOP(LEM_ADMINISTRATOR_PASSWORD, BufferSize, HashedBuffer);
}

/**
    SaveSystemPOP
    
    @param UINT32  *BufferSize,
    @param UINT8   *HashedBuffer
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SaveSystemPOP(
    IN     UINT32 BufferSize,
    IN     UINT8  *HashedBuffer
)
{
    return SaveSystemPAPPOP(LEM_POWER_ON_PASSWORD, BufferSize, HashedBuffer);
}

/**
    StorePasswordToSmm
    
    @param EFI_EVENT    Event,
    @param VOID         *Context
    
    @retval EFI_STATUS
    
**/
VOID StorePasswordToSmm(
    IN EFI_EVENT Event,
    IN VOID      *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    DLINK                       *Dlink;
    PASSWORD_DLINK              *PswDlink;
    HDP_STORE_STRUCT            *HdpStruct;
    
    
    Status = pBS->LocateProtocol(&gEfiSmmCommunicationProtocolGuid, NULL, (VOID **)&gSmmCommunication);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] StorePasswordToSmm LocateProtocol gSmmCommunication = %r \n",Status));
    if(EFI_ERROR(Status)){
        gSmmCommunication = NULL;
        return;
    }
    
    for(Dlink = gLemPswList->pHead; Dlink != NULL; Dlink = Dlink->pNext)
    {
        PswDlink = OUTTER(Dlink, Link, PASSWORD_DLINK);
        if(PswDlink->PasswordType == LEM_ATA_HARDDISK_PASSWORD || PswDlink->PasswordType == LEM_NVME_HARDDISK_PASSWORD)
        {
            if(PswDlink->Data)
            {
                HdpStruct = (HDP_STORE_STRUCT *)PswDlink->Data;
                
                if(HdpStruct->UserHdpSize){
                    MemCpy((void *)SmmHdpStoreStruct, (void *)HdpStruct, sizeof(HDP_STORE_STRUCT));
                    LemSmmPasswordInterface(SAVE_HDP_BY_PRINTPORT_SUB_FUN, PswDlink->PasswordType, USER_HDP);
                }
                if(HdpStruct->MasterHdpSize){
                    MemCpy((void *)SmmHdpStoreStruct, (void *)HdpStruct, sizeof(HDP_STORE_STRUCT));
                    LemSmmPasswordInterface(SAVE_HDP_BY_PRINTPORT_SUB_FUN, PswDlink->PasswordType, MASTER_HDP);
                }

//EIP577869 update OpalPasswordSupport minimum patch>>+
                if(HdpStruct->UserNVMeHdpSize){
                    MemCpy((void *)SmmHdpStoreStruct, (void *)HdpStruct, sizeof(HDP_STORE_STRUCT));
                    LemSmmPasswordInterface(SAVE_HDP_BY_PRINTPORT_SUB_FUN, PswDlink->PasswordType, USER_NVME_HDP);
                }
                if(HdpStruct->AdminNVMeHdpSize){
                    MemCpy((void *)SmmHdpStoreStruct, (void *)HdpStruct, sizeof(HDP_STORE_STRUCT));
                    LemSmmPasswordInterface(SAVE_HDP_BY_PRINTPORT_SUB_FUN, PswDlink->PasswordType, ADMIN_NVME_HDP);
                }
//EIP577869 update OpalPasswordSupport minimum patch<<+
            }
        }
    }
    
    return;
}

/**
    RegisterProtocolNotify
    
    @param EFI_GUID pProtocol
    
    @retval void
    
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
            StorePasswordToSmm,
            NULL, &Event, &Registration
    );
    
    return;
}

/**
    LEMPasswordStoreProtocolEntry
    
    @param EFI_HANDLE       ImageHandle,
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS LEMPasswordStoreProtocolEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{    
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  Handle = NULL;
    UINTN                       CommunicateBufferSize = 0;
    
    InitAmiLib(ImageHandle, SystemTable);
    
    DListInit(gLemPswList);
    
    Status = pBS->InstallProtocolInterface (
                    &Handle,
                    &gLemPasswordStoreProtocolGuid, 
                    EFI_NATIVE_INTERFACE,
                    &gPasswordStoreProtocol
                    );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]LEMPasswordStoreProtocolEntry = %r \n",Status));
    
    CommunicateBufferSize = SMM_PASSWORD_COMMUNICATE_SIZE;
    CommunicateBuffer = NULL;
    Status = pBS->AllocatePool(
                    EfiRuntimeServicesData,
                    CommunicateBufferSize,
                    &CommunicateBuffer );
    MemSet( CommunicateBuffer, CommunicateBufferSize, 0 );
    SmmCommunicateHeader = (EFI_SMM_COMMUNICATE_HEADER *)CommunicateBuffer;
    PasswordSmmCommunicateData = (PASSWORD_SMM_COMMUNICATE_DATA *)SmmCommunicateHeader->Data;
    SmmHdpStoreStruct = (HDP_STORE_STRUCT *)&PasswordSmmCommunicateData->HdpStoreStruct;
    
    RegisterProtocolNotify(BdsConnectDriversProtocolGuid);
    
    RegisterPasswordUpdateProtocolNotify();
    
    return Status;
}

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

