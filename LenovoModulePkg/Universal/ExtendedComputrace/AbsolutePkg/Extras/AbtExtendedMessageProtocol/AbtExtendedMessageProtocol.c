/** @file
Example OEM Custom Commands Driver.

Copyright (c) 2018-2019 Absolute Software Corporation. All rights reserved.
Reproduction or transmission in whole or in part, in any form or by any means,
electronic, mechanical or otherwise, is prohibited without the prior written
consent of the copyright owner.
**/

#include <Token.h>
#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiLib.h>
#include <Library/UefiDriverEntryPoint.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/PrintLib.h>
#include <Protocol/AbtExtendedMessage.h>
#include <AmiLib.h>
#include <GenericVar.h>
#include <Setup.h>
#include <AbtTypes.h>


EFI_HANDLE      mExtendedMessageHandle = NULL;

ABT_EXTENDED_MESSAGE_PROTOCOL *LenovoExtendedMessageProtocol;

EFI_GUID LenovoExtendedMessageGuid =
{ 0x1764daf5, 0x6a8e, 0x4b2f, { 0x97, 0x81, 0x1e, 0x1d, 0x16, 0x81, 0xc8, 0x34 } };

#define LENOVO_EXT_MSG_STATUS_1_SIZE 64
#define LENOVO_EXT_MSG_STATUS_2_SIZE 76

#define LENOVO_EXT_MSG_1_SIZE 72
#define LENOVO_EXT_MSG_2_SIZE 76

#pragma pack (1)

typedef struct _LENOVO_EXT_MSG_STATUS {
  UINT16 Version;
  UINT16 LanguageId;
  UINT8  CodeSet;
  UINT8  SupportChars[16];
  UINT8  ClientSalt[32];
  UINT8  LastUpdateTime[7];
  UINT8  Respond;
  UINT8  SystemSVPStatus;
  UINT16 MinLength;
  UINT16 MaxLength;
  UINT8  PasswordPolicy;
  UINT8  CurrentPasswordHash[8];
  UINT8  Reserved;
} LENOVO_EXT_MSG_STATUS;

typedef struct _LENOVO_EXT_MSG {
  UINT16 Version;
  UINT16 LanguageId;
  UINT8  CodeSet;
  UINT8  RequestType;
  UINT8  CurrentSVPHash[32];
  UINT8  NewSVPHash[32];
  UINT16 MinLength;
  UINT16 MaxLength;
  UINT8  PasswordPolicy;
  UINT8  Reserved;
} LENOVO_EXT_MSG;

typedef struct _LENOVO_DATA {
  UINT8  ClientSalt[32];
  UINT8  SVPHash[32];
  UINT8  LastUpdateTime[7];
  UINT8  Respond;
  UINT8  SystemSVPStatus;
  UINT8  Flags;
} LENOVO_DATA;

#pragma pack ()

UINT8 SupportAsciiChars[] = {
  0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

UINT8 SupportScanChars[] = {
  0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0xFF, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x7F, 0xFF, 0xFF, 0xE0
};

LENOVO_EXT_MSG_STATUS   ExtMsgStatus;
LENOVO_DATA             Data;

VOID
PrintHex (
  UINT8 *bytes,
  UINT32 size
  )
{
  UINT32 x;
  for (x = 0; x < size; x++) {
    if ((x % 16) == 0 && x != 0) {
      DEBUG((DEBUG_INFO, "\n"));
    }
    DEBUG((DEBUG_INFO, "%02x ", bytes[x]));
  }
  DEBUG((DEBUG_INFO, "\n"));
}

/** Function to handle Extended Messages.

@param [in]  This             Pointer to Extended Message Protocol.
@param [in]  MessageDataSize  Size of Message Data buffer.
@param [in]  MessageData      Pointer to Message Data buffer.
**/
EFI_STATUS
EFIAPI
LenovoExtendedMessageHandler (
  IN CONST ABT_EXTENDED_MESSAGE_PROTOCOL       *This,
  IN       UINT32                              MessageDataSize,
  IN       VOID                                *MessageData,
  IN       UINT32                              MessageType
)
{

   EFI_STATUS              Status;
   UINT8                   *Buffer;
   LENOVO_EXT_MSG          *ExtMsg;
   EFI_TIME                Time;
   UINTN                   VariableSize;
   AMITSESETUP             AMITSESetupVar;
   UINT32                  Attributes = 0;
   ABT_STATUS_VARIABLE     AbtStatus;
   UINTN                   Size;
   
  Buffer = (UINT8*)MessageData;
  ExtMsg = (LENOVO_EXT_MSG *)Buffer;
  DEBUG((DEBUG_ERROR, "%a called\n", __FUNCTION__));
  DEBUG((DEBUG_ERROR, "Extended Message Protocol Guid: %g\n", &This->ExtendedMessageGuid));
  DEBUG((DEBUG_ERROR, "MessageType: %d\n", MessageType));
  DEBUG((DEBUG_ERROR, "MessageDataSize: %d\n", MessageDataSize));
  DEBUG((DEBUG_ERROR, "MessageData:\n"));
    if (MessageData == NULL) {
    DEBUG((DEBUG_ERROR, "NULL\n"));
  }
   else {
     PrintHex(Buffer, MessageDataSize);
  }

  Size = sizeof(ABT_STATUS_VARIABLE);
  Status = gRT->GetVariable(
    L"AbtStatus",
    &gAbtVendorGuid,
    NULL,
    &Size,
    &AbtStatus);
  if (EFI_ERROR(Status)) {
    DEBUG((DEBUG_ERROR, "GetVariable AbtStatus returned %r\n", Status));
    return EFI_SUCCESS;
  }

  DEBUG((DEBUG_ERROR, "AbtStatus.Flags 0x%x\n", AbtStatus.Flags));
  DEBUG((DEBUG_ERROR, "AbtStatus.ServerId 0x%x\n", AbtStatus.ServerId));

  // If ServerId is set to factory value then clear internal data store.
  if (AbtStatus.ServerId == 0xffffffff) {
    DEBUG((DEBUG_ERROR, "Persistence is set to Factory values\n"));
    // Re-initialize the Lenovo RSVP Emulator Data storage.
    ZeroMem(&Data, sizeof(LENOVO_DATA));
    Data.Flags = 0x1;
    goto SaveState;
  }

  // Persistence is deactivated (but was activated in the past because
  // ServerId is not set to 0xffffffff).
  if ((AbtStatus.Flags & ABT_STATUS_VARIABLE_FLAGS_ACTIVATED) == 0x00) {
    DEBUG((DEBUG_ERROR, "Persistence Deactivated\n"));

    // Clear bit 2 (0x04) Resettable bit.  If Persistence is deactivated
    // Resettable bit must be cleared so admin password cannot be reset without
    // current admin password.
    Data.SystemSVPStatus = Data.SystemSVPStatus & 0xfb;

    goto SaveState;
  }
/*
  // If MessageData NULL then command type should not be Custom.
  if (MessageData == NULL) {
    if (MessageType == ABT_EXTENDED_COMMON_TYPE_ACK_STATUS) {
      // Stop sending ExtMsgStatus.
      Data.Flags = 0x0;
      goto PublishExtMsgStatus;
    }
    else if (MessageType == ABT_EXTENDED_COMMON_TYPE_GET_STATUS) {
      // Start sending ExtMsgStatus.
      Data.Flags = 0x1;
      goto PublishExtMsgStatus;
    }
    else if (MessageType == ABT_EXTENDED_COMMON_TYPE_IDLE) {
      goto PublishExtMsgStatus;
    }
    else {
      DEBUG((DEBUG_ERROR, "ERROR: MessageData is NULL and MessageType is %d\n", MessageType));
      goto PublishExtMsgStatus;
    }
  }
  else {
    if (MessageType != ABT_EXTENDED_COMMON_TYPE_CUSTOM) {
      DEBUG((DEBUG_ERROR, "ERROR: MessageData is NOT NULL and MessageType is NOT OEM CUSTOM\n"));
      goto PublishExtMsgStatus;
    }
  }
*/
  DEBUG((DEBUG_ERROR, "Persistence Activated and Extended Message Present\n"));

  if(ExtMsg->CodeSet!=0x02){//Code Set should be 0x02, Otherwise won't be setting up SVP
      Data.Respond = 0x04;
      ExtMsgStatus.Respond = Data.Respond;
      goto SaveState;
  }

  VariableSize = sizeof(AMITSESETUP);
  Status = gRT->GetVariable (L"AMITSESetup",
                             &gAmiTseSetupVarGuid,
                             &Attributes,
                             &VariableSize,
                             &AMITSESetupVar);
  
  
  switch (ExtMsg->RequestType & 0x07) {
     case 0x01://set svp
         LEM_ABT_DEBUG((DEBUG_ERROR, "Set SVP\n"));
       if ((Data.SystemSVPStatus & 0x01) == 0x01) {
         LEM_ABT_DEBUG((DEBUG_ERROR, "SVP is already set\n"));
         Data.Respond = 0x08;
         break;
       }

       CopyMem(Data.SVPHash, ExtMsg->NewSVPHash, sizeof(Data.SVPHash));
       //set
       MemCpy(AMITSESetupVar.AdminPassword, ExtMsg->NewSVPHash,LEM_PASSWORD_LENGTH);
       Status = gRT->SetVariable(L"AMITSESetup",
                                   &gAmiTseSetupVarGuid,
                                   Attributes,
                                   VariableSize,
                                   &AMITSESetupVar);
       //set

       gRT->GetTime(&Time, NULL);
       // Last Updated Time (year - 2 bytes, month - 1 byte, day - 1 byte, hour - 1 byte, minute - 1 byte, second - 1 byte)
       Data.LastUpdateTime[0] = (UINT8)(Time.Year & 0x00ff);
       Data.LastUpdateTime[1] = (UINT8)((Time.Year >> 8) & 0x00ff);
       Data.LastUpdateTime[2] = Time.Month;
       Data.LastUpdateTime[3] = Time.Day;
       Data.LastUpdateTime[4] = Time.Hour;
       Data.LastUpdateTime[5] = Time.Minute;
       Data.LastUpdateTime[6] = Time.Second;

       Data.Respond = 0x02;
       Data.SystemSVPStatus = 0x03;
       if (ExtMsg->RequestType & 0x08) {
         Data.SystemSVPStatus = Data.SystemSVPStatus | 0x04;
       }
       else {
         Data.SystemSVPStatus = Data.SystemSVPStatus & 0xfb;
       }
       break;

     case 0x02:
         LEM_ABT_DEBUG((DEBUG_ERROR, "Change SVP\n"));
       if ((Data.SystemSVPStatus & 0x01) == 0x00) {
         LEM_ABT_DEBUG((DEBUG_ERROR, "SVP is NOT set\n"));
         Data.Respond = 0x08;
         break;
       }
       if (CompareMem(AMITSESetupVar.AdminPassword, ExtMsg->CurrentSVPHash, 32) != 0) {
         if (Data.SystemSVPStatus & 0x04) {
           if ((ExtMsg->RequestType & 0x10) == 0x00) {
             LEM_ABT_DEBUG((DEBUG_ERROR, "Current passwords do not match\n"));
             Data.Respond = 0x04;
             break;
           }
         }
         else {
             LEM_ABT_DEBUG((DEBUG_ERROR, "Current passwords do not match\n"));
           Data.Respond = 0x04;
           break;
         }
       }

       CopyMem(Data.SVPHash, ExtMsg->NewSVPHash, sizeof(Data.SVPHash));
       //change
       MemCpy(AMITSESetupVar.AdminPassword, ExtMsg->NewSVPHash,LEM_PASSWORD_LENGTH);
       Status = gRT->SetVariable(L"AMITSESetup",
                                   &gAmiTseSetupVarGuid,
                                   Attributes,
                                   VariableSize,
                                   &AMITSESetupVar);
       //change
       gRT->GetTime(&Time, NULL);
       // Last Updated Time (year - 2 bytes, month - 1 byte, day - 1 byte, hour - 1 byte, minute - 1 byte, second - 1 byte)
       Data.LastUpdateTime[0] = (UINT8)(Time.Year & 0x00ff);
       Data.LastUpdateTime[1] = (UINT8)((Time.Year >> 8) & 0x00ff);
       Data.LastUpdateTime[2] = Time.Month;
       Data.LastUpdateTime[3] = Time.Day;
       Data.LastUpdateTime[4] = Time.Hour;
       Data.LastUpdateTime[5] = Time.Minute;
       Data.LastUpdateTime[6] = Time.Second;

       Data.Respond = 0x02;
       Data.SystemSVPStatus = 0x03;
       if (ExtMsg->RequestType & 0x08) {
         Data.SystemSVPStatus = Data.SystemSVPStatus | 0x04;
       }
       else {
         Data.SystemSVPStatus = Data.SystemSVPStatus & 0xfb;
       }
       break;

     case 0x04:
         LEM_ABT_DEBUG((DEBUG_ERROR, "Clear SVP\n"));
       if ((Data.SystemSVPStatus & 0x01) == 0x00) {
           LEM_ABT_DEBUG((DEBUG_ERROR, "SVP is NOT set\n"));
         Data.Respond = 0x08;
         break;
       }
       if (CompareMem(AMITSESetupVar.AdminPassword, ExtMsg->CurrentSVPHash, 32) != 0) {
         if (Data.SystemSVPStatus & 0x04) {
           if ((ExtMsg->RequestType & 0x10) == 0x00) {
             LEM_ABT_DEBUG((DEBUG_ERROR, "Current passwords do not match\n"));
             Data.Respond = 0x04;
             break;
           }
         }
         else {
             LEM_ABT_DEBUG((DEBUG_ERROR, "Current passwords do not match\n"));
           Data.Respond = 0x04;
           break;
         }
       }

       ZeroMem(Data.SVPHash, sizeof(Data.SVPHash));
       //clear
       ZeroMem(AMITSESetupVar.AdminPassword, LEM_PASSWORD_LENGTH);
       Status = gRT->SetVariable(L"AMITSESetup",
                                   &gAmiTseSetupVarGuid,
                                   Attributes,
                                   VariableSize,
                                   &AMITSESetupVar);
       //clear
       gRT->GetTime(&Time, NULL);
       // Last Updated Time (year - 2 bytes, month - 1 byte, day - 1 byte, hour - 1 byte, minute - 1 byte, second - 1 byte)
       Data.LastUpdateTime[0] = (UINT8)(Time.Year & 0x00ff);
       Data.LastUpdateTime[1] = (UINT8)((Time.Year >> 8) & 0x00ff);
       Data.LastUpdateTime[2] = Time.Month;
       Data.LastUpdateTime[3] = Time.Day;
       Data.LastUpdateTime[4] = Time.Hour;
       Data.LastUpdateTime[5] = Time.Minute;
       Data.LastUpdateTime[6] = Time.Second;

       Data.Respond = 0x00;
       Data.SystemSVPStatus = 0x00;
       if (ExtMsg->RequestType & 0x08) {
         Data.SystemSVPStatus = Data.SystemSVPStatus | 0x04;
       }
       else {
         Data.SystemSVPStatus = Data.SystemSVPStatus & 0xfb;
       }
       break;
   }

  CopyMem(ExtMsgStatus.LastUpdateTime, Data.LastUpdateTime, sizeof(Data.LastUpdateTime));
  CopyMem(ExtMsgStatus.CurrentPasswordHash, Data.SVPHash, sizeof(ExtMsgStatus.CurrentPasswordHash));
  ExtMsgStatus.Respond = Data.Respond;
  ExtMsgStatus.SystemSVPStatus = Data.SystemSVPStatus;
/*
PublishExtMsgStatus:

  if (Data.Flags == 0x1) {
    DEBUG((DEBUG_ERROR, "Publish ExtMsgStatus\n"));
    if (ExtMsgStatus.Version == 0x0200) {
      LenovoExtendedMessageProtocol->ExtendedMessageStatus.DataSize = (UINT32)LENOVO_EXT_MSG_STATUS_2_SIZE;
    }
    else {
      LenovoExtendedMessageProtocol->ExtendedMessageStatus.DataSize = (UINT32)LENOVO_EXT_MSG_STATUS_1_SIZE;
    }
    LenovoExtendedMessageProtocol->ExtendedMessageStatus.Data = (UINT8 *)&ExtMsgStatus;
  }
*/
SaveState:

  Status = gRT->SetVariable(
    L"RSVPdata",
    &LenovoExtendedMessageGuid,
    EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
    sizeof(LENOVO_DATA),
    &Data);
  DEBUG((DEBUG_ERROR, "SetVariable(RSVPdata) return %r\n", Status));

   return EFI_SUCCESS;
}

/** This function is the entry point of this driver.

@param[in] ImageHandle    The firmware allocated handle for the EFI image.
@param[in] SystemTable    A pointer to the EFI System Table.

@retval EFI_SUCCESS       The entry point is executed successfully.
@retval other             Some error occurs when executing this entry point.
**/
EFI_STATUS
EFIAPI
EntryPoint (
  IN EFI_HANDLE         ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
    EFI_STATUS                      Status;
    UINT8                           x;
    UINT8                           version = 2;
    UINTN                           Size;
    UINTN                           VariableSize = sizeof(LEM_RANDOM_NUMBER); 
    UINT8                           LmRandomNumber[32];
    EFI_GUID                        gLEMAbtVendorGuid = ABT_VENDOR_GUID;
    ABT_STATE_VARIABLE              AbtStateVariable; 
    UINTN                           AbtStateVariableSize = sizeof(ABT_STATE_VARIABLE)*2;
    AMITSESETUP                     AMITSESetupVar;
    UINTN                           PWVariableSize = sizeof(LEM_RANDOM_NUMBER); 
    CHAR16                          ZeroPassword[SETUP_PASSWORD_LENGTH];
    SETUP_DATA                      SetupData;
    EFI_GUID                        SetupGuid  = SETUP_GUID;
    UINTN                           SetupVariableSize = sizeof(SETUP_DATA); 
  LEM_ABT_DEBUG (( DEBUG_VERBOSE , "[LEM][ABT] AbtExtendedMessageProtocol entry \n" )) ;
  LEM_ABT_DEBUG((DEBUG_ERROR, "%a called in %a\n", __FUNCTION__, __FILE__));

   Size = 1;
  // Read UEFI variable to switch from v1.0 to v2.0 - default is v2
   Status = gRT->GetVariable(
    L"RSVPversion",
    &LenovoExtendedMessageGuid,
    NULL,
    &Size,
    &version);
  DEBUG((DEBUG_ERROR, "GetVariable(RSVPversion) return %r\n", Status));
  if (Status != EFI_SUCCESS){
    version = 2;
    Status = gRT->SetVariable(
      L"RSVPversion",
      &LenovoExtendedMessageGuid,
      EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
      1,
      &version);
    DEBUG((DEBUG_ERROR, "SetVariable(RSVPversion) return %r\n", Status));
  }

  DEBUG((DEBUG_ERROR, "Lenovo RSVP spec version %d\n", version));

  Size = sizeof(LENOVO_DATA);
  // Read UEFI variable to switch from v1.0 to v2.0 - default is v2
  Status = gRT->GetVariable(
    L"RSVPdata",
    &LenovoExtendedMessageGuid,
    NULL,
    &Size,
    &Data);
  DEBUG((DEBUG_ERROR, "GetVariable(RSVPdata) return %r\n", Status));
  if (Status != EFI_SUCCESS)
    ZeroMem(&Data, sizeof(LENOVO_DATA));
    
    //Set RandomNumber
    MemSet(LmRandomNumber, 32, 0);
    Status = gRT->GetVariable(RandomNumberVarName,
                     &gLenovoGlobalSmiFlashSaveVarGuid,
                     NULL,
                     &VariableSize,
                     LmRandomNumber
                     );
    LEM_ABT_DEBUG((DEBUG_ERROR, "[LEM][ABT] LmRandomNumber Status %r\n", Status));
    if (!EFI_ERROR(Status)){ //Set LmRandomNumber same Abt RandomNumber
        for (x = 0; x < sizeof(Data.ClientSalt); x++)  
        Data.ClientSalt[x]=LmRandomNumber[x];
        LEM_ABT_DEBUG((DEBUG_ERROR, "[LEM][ABT] LmRandomNumber[0]  %X\n", LmRandomNumber[0]));
    }
   
    
/*
    for (x = 0; x < sizeof(Data.ClientSalt); x++) {
      Data.ClientSalt[x] = 0xff;
    }
*/

//check SVP status>>
  PWVariableSize = sizeof(AMITSESETUP);
  MemSet( (VOID*)ZeroPassword , sizeof(ZeroPassword), 0x00);
  Status = gRT->GetVariable (L"AMITSESetup",
                             &gAmiTseSetupVarGuid,
                             NULL,
                             &PWVariableSize,
                             &AMITSESetupVar);
  if(!EFI_ERROR (Status))
   {
      LEM_ABT_DEBUG (( DEBUG_ERROR , "  Get AMITSESetup Variable  %r \n",Status )) ;
  if(!MemCmp( (VOID *)AMITSESetupVar.AdminPassword, (VOID *)ZeroPassword, sizeof(ZeroPassword) )){//if no SVP
     Data.SystemSVPStatus=Data.SystemSVPStatus&0xfe; //not have Svp,clear Existence bit
  }
  else
      Data.SystemSVPStatus=Data.SystemSVPStatus|0x01;
   }
//check SVP status<<
  

  
//check Computrace2.0 Status>>
  Status = gRT->GetVariable(L"AbtState", 
                            &gLEMAbtVendorGuid, 
                            NULL,
                            &AbtStateVariableSize, 
                            &AbtStateVariable);
   LEM_ABT_DEBUG (( DEBUG_ERROR , "  GetVariable AbtStatus %r \n",Status )) ;

  if(!EFI_ERROR (Status)){
  LEM_ABT_DEBUG (( DEBUG_ERROR , "  GetVariable AbtState %x \n", AbtStateVariable.Flags )) ;
  if(!(AbtStateVariable.Flags&BIT0)){//if Computrace2.0 deactivate,clear Resettable
  Data.SystemSVPStatus=Data.SystemSVPStatus&0xfb; // clear Resettable
 }
}
//check Computrace2.0 Status<<
  
    Status = gRT->SetVariable(L"RSVPdata",
                              &LenovoExtendedMessageGuid,
                              EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                              sizeof(LENOVO_DATA),
                              &Data);
    DEBUG((DEBUG_ERROR, "SetVariable(RSVPdata) return %r\n", Status));

  ZeroMem(&ExtMsgStatus, sizeof(ExtMsgStatus));
//Set Strong Password mode>>
    ExtMsgStatus.PasswordPolicy=0x0;
    Status = gRT->GetVariable(
                          L"Setup",
                          &SetupGuid,
                          NULL,
                          &SetupVariableSize,
                          &SetupData
                          );
    LEM_ABT_DEBUG (( DEBUG_ERROR , "  GetSetup RETURN %r \n",Status )) ;
    if(!EFI_ERROR (Status)){
        ExtMsgStatus.PasswordPolicy = SetupData.SetStrongPassword;
        LEM_ABT_DEBUG (( DEBUG_ERROR , "  SetupData.SetStrongPassword %X \n",SetupData.SetStrongPassword)) ;
    }
    else ExtMsgStatus.PasswordPolicy = 0x0;
//Set Strong Password mode<<
  
  
  
  LenovoExtendedMessageProtocol = (ABT_EXTENDED_MESSAGE_PROTOCOL *)AllocatePool(sizeof(ABT_EXTENDED_MESSAGE_PROTOCOL));

  CopyMem(&LenovoExtendedMessageProtocol->ExtendedMessageGuid, &LenovoExtendedMessageGuid, sizeof(EFI_GUID));
  LenovoExtendedMessageProtocol->ExtendedMessageHandler = &LenovoExtendedMessageHandler;

  switch (version){
    case 2:
      LenovoExtendedMessageProtocol->ExtendedMessageStatus.DataSize = (UINT32)LENOVO_EXT_MSG_STATUS_2_SIZE;
      ExtMsgStatus.Version = 0x0200;
      ExtMsgStatus.LanguageId = 0x0409;
      ExtMsgStatus.CodeSet = 0x02;
      CopyMem(ExtMsgStatus.SupportChars, SupportAsciiChars, sizeof(SupportAsciiChars));
      CopyMem(ExtMsgStatus.ClientSalt, Data.ClientSalt, sizeof(Data.ClientSalt));
      CopyMem(ExtMsgStatus.LastUpdateTime, Data.LastUpdateTime, sizeof(Data.LastUpdateTime));
      ExtMsgStatus.Respond = Data.Respond;
      ExtMsgStatus.SystemSVPStatus = Data.SystemSVPStatus;
      ExtMsgStatus.MinLength = 1;
      ExtMsgStatus.MaxLength = 128;
      //ExtMsgStatus.PasswordPolicy = 0x0;
      CopyMem(ExtMsgStatus.CurrentPasswordHash, Data.SVPHash, sizeof(ExtMsgStatus.CurrentPasswordHash));
      break;
    default:
      LenovoExtendedMessageProtocol->ExtendedMessageStatus.DataSize = (UINT32)LENOVO_EXT_MSG_STATUS_1_SIZE;
      ExtMsgStatus.Version = 0x0100;
      ExtMsgStatus.LanguageId = 0x0409;
      ExtMsgStatus.CodeSet = 0x01;
      CopyMem(ExtMsgStatus.SupportChars, SupportScanChars, sizeof(SupportScanChars));
      CopyMem(ExtMsgStatus.ClientSalt, Data.ClientSalt, sizeof(Data.ClientSalt));
      CopyMem(ExtMsgStatus.LastUpdateTime, Data.LastUpdateTime, sizeof(Data.LastUpdateTime));
      ExtMsgStatus.Respond = Data.Respond;
      ExtMsgStatus.SystemSVPStatus = Data.SystemSVPStatus;
      break;
  }
  LenovoExtendedMessageProtocol->ExtendedMessageStatus.Data = (UINT8 *) &ExtMsgStatus;
  LenovoExtendedMessageProtocol->Signature = ABT_SIGNATURE;

  DEBUG((DEBUG_ERROR, "Install ExtendedMessageProtocol\n"));
  Status = gBS->InstallMultipleProtocolInterfaces(
    &mExtendedMessageHandle,
    &gAbtExtendedMessageProtocolGuid,
    LenovoExtendedMessageProtocol,
    NULL);
  if (EFI_ERROR(Status)) {
    DEBUG((DEBUG_ERROR, "InstallMultipleProtocolInterfaces return %r\n", Status));
  }

  return EFI_SUCCESS;
}
