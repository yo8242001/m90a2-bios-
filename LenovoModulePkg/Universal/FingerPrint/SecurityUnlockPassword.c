//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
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

//******************************************************************************
// $Header:\LenovoPkg\Universal\FingerPrint\SecurityUnlockPassword.c   2017/06/09 11:00:11 $
//
// $Revision: 1 $
//
// $Date:2017/06/09 11:00:17  $
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SecurityUnlockPassword.c
//
// Description: 
//
//<AMI_FHDR_END>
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
#include <GenericVar.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Protocol\LEMErrorMessage.h>
#include <Protocol\LEMFingerPrintProtocol.h>
#include <Protocol\FingerPrintPBAProtocol.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
EFI_STATUS
NVSaveFPHDPMap(
  IN  UINT8   HddPasswordType,
  IN  UINT8   *Serial_Number_10,
  IN  UINT8   HDDPasswordID
);

EFI_STATUS
GetPBAPasswordHDPID(
  IN  UINT8   *Serial_Number_10,
  IN OUT UINT8   *HDDPasswordID
);

EFI_STATUS LinkStorageInterfacePasswordUI(
  IN     PASSWORD_POST_STATUS   PostStatus,
  IN     UINT8    PrintPort,
  IN     UINT8    UnlockwithUICount,  // count to call link UI on each hdd , 0 based.
  IN     UINT8    MaxInputCount,      // max count to call link UI on each hdd
  IN     UINT32   *BufferSize,        // size in byte of password buffer
  IN OUT UINT8    **Password,         // password buffer pointer
  IN OUT UINT8   *HashPolicy          // password is hashed once / double hashed
);

EFI_STATUS PBAPasswordUnlockPassword(
  IN  PASSWORD_POST_STATUS PostStatus,
  IN  UINT8   PrintedPortNum,
  IN  LEM_HDD_SECURITY_PROTOCOL *IDEPasswordSecurity,
  IN  UINT8   *Serial_Number_10,
  IN  UINT8   Hdd_Password_Rev_92
);
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
extern LEM_FINGER_PRINT_PROTOCOL   *gFingerPrintProtocol;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------


/**
    Procedure:   AppendFingerPrintErrorMessage
    Description:  
     
    @param[in] EFI_EVENT Event
    @param[in] VOID *Context

    @retval void

**/
VOID AppendFingerPrintErrorMessage(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_GUID                    gEfiErrorMessageProtocolGuid = EFI_ERROR_MESSAGE_PROTOCOL_GUID;
    EFI_ERROR_MESSAGE_PROTOCOL  *gEfiErrorMessageProtocol = NULL;
    SYSTEM_ERROR_MESSAGE        *ErrorMessagePoint, *Temp1, *Temp2;
    CHAR16                      *String = NULL;
    UINT16                      ErrorNumber = *(UINT16*)Context;
    
    
    if(Event) pBS->CloseEvent(Event);
    Status = pBS->LocateProtocol(&gEfiErrorMessageProtocolGuid, NULL, (VOID **)&gEfiErrorMessageProtocol);
    if(EFI_ERROR(Status)) return;
    
    ErrorMessagePoint = gEfiErrorMessageProtocol->ErrorMessageHeader;
    while(1) {
        Temp1 = ErrorMessagePoint->NextError;
        if(Temp1->ErrorNumber == 0xffff) break;    //ErrorMessageEndPoint
        ErrorMessagePoint = Temp1;
    }
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(SYSTEM_ERROR_MESSAGE), &Temp2);
    if(EFI_ERROR(Status)) return;
    
    Status = pBS->AllocatePool( EfiBootServicesData, (UINTN)100, (VOID**)&String );
    if(EFI_ERROR(Status)) return;
    
    Temp2->ErrorNumber = ErrorNumber;
    switch(Temp2->ErrorNumber){
        case 0x7700:
            Swprintf(String, L"FP PBA Maximum can Store 3 HDD Password");
            Temp2->ErrorString = String;
            break;
            
        default:
            break;
    }
    Temp2->ErrorLevel = MinorLevel;
    Temp2->DisplayMessage = TRUE;
    Temp2->InfiniteLoop = FALSE;
    Temp2->BeepAndDelay = FALSE;
    Temp2->NextError = Temp1;
    
    ErrorMessagePoint->NextError = Temp2;
    
    return;
}


/**
    Procedure:   FingerPrintErrorMessage
    Description:  
     
    @param[in] UINT16 ErrorNumber

    @retval void

**/
void
FingerPrintErrorMessage(
  IN UINT16 ErrorNumber
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_GUID                    gEfiErrorMessageProtocolGuid = EFI_ERROR_MESSAGE_PROTOCOL_GUID;
    EFI_ERROR_MESSAGE_PROTOCOL  *gEfiErrorMessageProtocol = NULL;
    EFI_EVENT                   Event;
    VOID                        *Registration;
    static UINT16               gErrorNumber;
    
    
    gErrorNumber = ErrorNumber;
    
    Status = pBS->LocateProtocol(&gEfiErrorMessageProtocolGuid, NULL, (VOID **)&gEfiErrorMessageProtocol);
    if(!EFI_ERROR(Status)) AppendFingerPrintErrorMessage(NULL, (void*)&gErrorNumber);
    else RegisterProtocolCallback(
        &gEfiErrorMessageProtocolGuid, AppendFingerPrintErrorMessage,
        (void*)&gErrorNumber, &Event, &Registration
    );
    
    return;
}


/**
    Procedure:   SaveLNVHddPasswordToNvram
    Description:  Save Hdd Password To Nvram at POST
     
    @param[in] UINT8                    HddPasswordType
    @param[in] UINT8                    *Serial_Number_10
    @param[in] UINT32                   BufferSize
    @param[in] UINT8                    *HashedBuffer
    @retval void

**/
void
SaveLNVHddPasswordToNvram(
        IN UINT8                    HddPasswordType,
        IN UINT8                    *Serial_Number_10,
        IN UINT32                   BufferSize,
        IN UINT8                    *HashedBuffer
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_HDP_BACKUP_TO_NVRAM_PROTOCOL    *LemHdpBackupToNvramProtocol = NULL;
    
    Status = pBS->LocateProtocol(&gLemHdpBackupToNvramProtocolGuid, NULL, &LemHdpBackupToNvramProtocol);
    if(EFI_ERROR(Status)) return;
    
    Status = LemHdpBackupToNvramProtocol->SaveHdpToNvram(Serial_Number_10, HddPasswordType, (UINT8)BufferSize, HashedBuffer);
    return;
}

#if defined POSTF2HotKeyAndCorrectPassClear0199 && POSTF2HotKeyAndCorrectPassClear0199

/**
    Procedure:   LEMClearPostError0199Function
    Description:  Lenovo Desktop POST Error Specification 
                  When this error occurs (0199) ,if user choses "F2 to resume" and inputs the correct
                  password in the POST ,then this error should be cleared at next boot
    
     
    @param void

    @retval void

**/
static
void
LEMClearPostError0199Function(
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_GUID    LenovoClearPost0199ErrorGuid = LENOVO_POSTF2HOTKEY_AND_CORRECTPASS_CLEAR0199ERROR_GUID;
    LENOVO_POST_F2HOTKEY_CORRECTPASS_CLEAR0199ERROR_PROTOCOL    *mLemPostF2AndCorrectPassClear0199 = NULL;
    
    Status = pBS->LocateProtocol(&LenovoClearPost0199ErrorGuid, NULL, &mLemPostF2AndCorrectPassClear0199);
    if(EFI_ERROR(Status)) return;

    mLemPostF2AndCorrectPassClear0199->LEMCorrectPasswordInput();
    mLemPostF2AndCorrectPassClear0199->LEMClearPostError0199();

    return;
}
#endif


/**
    Procedure:   FPSecurityUnlockPassword
    Description:  
    
    @param[in] PASSWORD_POST_STATUS PostStatus
    @param[in] UINT8   PrintedPortNum
    @param[in] UINT8   HashPolicy
    @param[in] LEM_HDD_SECURITY_PROTOCOL *IDEPasswordSecurity
    @param[in] UINT8   *Serial_Number_10
    @param[in] UINT8   *Password
    @param[in] UINT32  PasswordSize
    @param[in] UINT8   Hdd_Password_Rev_92
    @param[in] UINT8   HddPasswordType

    @retval EFI_STATUS

**/
EFI_STATUS 
FPSecurityUnlockPassword(
  IN  PASSWORD_POST_STATUS PostStatus,
  IN  UINT8   PrintedPortNum,
  IN  UINT8   HashPolicy,
  IN  LEM_HDD_SECURITY_PROTOCOL *IDEPasswordSecurity,
  IN  UINT8   *Serial_Number_10,
  IN  UINT8   *Password,
  IN  UINT32  PasswordSize,
  IN  UINT8   Hdd_Password_Rev_92,
  IN  UINT8   HddPasswordType
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT16                      Control = 0x0000;
    UINT8                       HddPassword[LEM_PASSWORD_LENGTH];
    UINT8                       Buffer[32];
    LEM_PASSWORD_TYPE           PasswordType = LEM_INVALID_PASSWORD_TYPE;
    EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL     *PasswordEncodeProtocol = NULL;
    LEM_PASSWORD_STORE_PROTOCOL   *LemPasswordStoreProtocol = NULL;
    
    
    if(IDEPasswordSecurity == NULL) return EFI_INVALID_PARAMETER;
    if(Serial_Number_10 == NULL) return EFI_INVALID_PARAMETER;
    if(Password == NULL) return EFI_INVALID_PARAMETER;
    if(PasswordSize == 0) return EFI_INVALID_PARAMETER;
    if(!(HddPasswordType == USER_HDP || HddPasswordType == MASTER_HDP)) return EFI_INVALID_PARAMETER;
    
    Status = pBS->LocateProtocol(&gEfiLenovoPasswordEncodeProtocolGuid, NULL, (VOID **)&PasswordEncodeProtocol); 
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol(&gLemPasswordStoreProtocolGuid, NULL, (VOID **)&LemPasswordStoreProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    if(HddPasswordType == USER_HDP){
        Control = 0x0000;
    }else if(HddPasswordType == MASTER_HDP){
        Control = 0x0001;
    }
    
    MemSet(Buffer, sizeof(Buffer), 0x00);
    MemCpy(Buffer, (VOID*)Password, PasswordSize);
    if(HashPolicy == PASSWORD_SINGLE_HASHED)
    {
        MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
        Status = PasswordEncodeProtocol->EfiLenovoHdpEncode(
                Password,
                VALID_HASH_RESULT_LENGTH,
                Serial_Number_10,
                HddPassword,
                LEM_PASSWORD_LENGTH
                );
        MemSet(Buffer, sizeof(Buffer), 0x00);
        MemCpy(Buffer, (VOID*)HddPassword, LEM_PASSWORD_LENGTH);
    }
    
    Status = IDEPasswordSecurity->SecurityUnlockPassword(
                                    (LEM_HDD_IDE_SECURITY_PROTOCOL *)IDEPasswordSecurity,
                                    Control,
                                    Buffer
                                );
    if(!EFI_ERROR(Status))
    {
        if(PostStatus == PASSWORD_POST_STATUS_POST_HDP) PasswordType = LEM_ATA_HARDDISK_PASSWORD;
        if(PostStatus == PASSWORD_POST_STATUS_POST_NVMEP) PasswordType = LEM_NVME_HARDDISK_PASSWORD;
        
        LemPasswordStoreProtocol->SaveHddPasswordByPrintPort(
                                    PasswordType, PrintedPortNum, HddPasswordType,
                                    PasswordSize, Hdd_Password_Rev_92, Password);
        SaveLNVHddPasswordToNvram(HddPasswordType, Serial_Number_10, PasswordSize, Password);
#if defined POSTF2HotKeyAndCorrectPassClear0199 && POSTF2HotKeyAndCorrectPassClear0199
        LEMClearPostError0199Function();
#endif
    }
    
    return Status;
}


/**
    Procedure:   FingerPrintSecurityUnlockStorage
    Description:  
     
    @param[in] PASSWORD_POST_STATUS PostStatus
    @param[in] UINT8   PrintedPortNum
    @param[in] LEM_HDD_SECURITY_PROTOCOL *IDEPasswordSecurity
    @param[in] UINT8   *Serial_Number_10
    @param[in] UINT8   Hdd_Password_Rev_92
    
    @retval EFI_STATUS

**/
EFI_STATUS 
FingerPrintSecurityUnlockStorage(
  IN  PASSWORD_POST_STATUS PostStatus,
  IN  UINT8   PrintedPortNum,
  IN  LEM_HDD_SECURITY_PROTOCOL *IDEPasswordSecurity,
  IN  UINT8   *Serial_Number_10,
  IN  UINT8   Hdd_Password_Rev_92
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      LinkUIPswSize = 0;
    UINT8                       *LinkUIPassword = NULL;
    UINT8                       HashPolicy = PASSWORD_SINGLE_HASHED;
    UINT8                       HddPasswordType = USER_HDP;
    UINT8                       HDDPasswordID = 0xff;
    
    
    if(!(PostStatus == PASSWORD_POST_STATUS_POST_HDP || PostStatus == PASSWORD_POST_STATUS_POST_NVMEP)) return EFI_INVALID_PARAMETER;
    
    Status = PBAPasswordUnlockPassword(PostStatus, PrintedPortNum, IDEPasswordSecurity, Serial_Number_10, Hdd_Password_Rev_92);
    if(!EFI_ERROR(Status)){
        
        return Status;
    }
    
    Status = LinkStorageInterfacePasswordUI(PostStatus, PrintedPortNum, 0, 3,
                                        &LinkUIPswSize, &LinkUIPassword, &HashPolicy);
    if(!EFI_ERROR(Status)){
        Status = FPSecurityUnlockPassword(PostStatus, PrintedPortNum, HashPolicy,
                    IDEPasswordSecurity, Serial_Number_10, LinkUIPassword,
                    LinkUIPswSize, Hdd_Password_Rev_92, HddPasswordType);
        if(!EFI_ERROR(Status)){
            Status = GetPBAPasswordHDPID(Serial_Number_10, &HDDPasswordID);
            if(!EFI_ERROR(Status)){
                NVSaveFPHDPMap(HddPasswordType, Serial_Number_10, HDDPasswordID);
                Status = gFingerPrintProtocol->SavePasswordToFingerPrint(HDDPasswordID, LEM_PASSWORD_LENGTH, LinkUIPassword);
            }else{
                //OUT OF PBA HDD PASSWORD COUNT !!!
                FingerPrintErrorMessage(0x7700);
            }
        }
    }
    
    return Status;
}
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
