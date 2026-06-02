//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************

/** @file LEMHddSecDynamicSetup.c
    HDD Security Setup Routines
    Use this hook to dynamically change HDD Security VFR data.

**/

#include <Token.h>
#include <AutoId.h>
#include <AmiDxeLib.h>
// Setup eModule Header
#include <Setup.h>
// For variable access
#include <Guid/GlobalVariable.h>
#include <Library/MemoryAllocationLib.h>
// For HII operations
#include <Library/HiiLib.h>
#include <Protocol/HiiString.h>
#include <Guid/MdeModuleHii.h>
#include <Library/AmiHiiUpdateLib.h>
// For HddSecurity data
#include <Protocol/PciIo.h>
#include <Protocol/BlockIo.h>
#include <HddSecurityCommon.h>
// For this Module

#include <AMIVfr.h>
#include <LEMHddSecurity.h>
#include <SetupStrDefs.h>
#include <GenericVar.h>
#include <LEMCommonDef.h>

#include <LenovoPkg\Include\PasswordOperPrivilege.h>

UINTN gHdpPrintedSataBaseKey            = LENOVO_HDP_PRINTED_SATA_DYNAMIC_00;
UINTN gHdpPrintedSataSuppressBaseKey    = LENOVO_HDP_PRINTED_SATA_DYNAMIC_SUPPRESS_00;
UINTN gHdpPrintedSataGrayOutBaseKey     = LENOVO_HDP_PRINTED_SATA_DYNAMIC_GRAYOUT_00;

UINTN gHdErsPrintedSataBaseKey            = LENOVO_HDERS_PRINTED_SATA_DYNAMIC_00;
UINTN gHdErsPrintedSataSuppressBaseKey    = LENOVO_HDERS_PRINTED_SATA_DYNAMIC_SUPPRESS_00;
UINTN gHdErsPrintedSataGrayOutBaseKey     = LENOVO_HDERS_PRINTED_SATA_DYNAMIC_GRAYOUT_00;
EFI_VARSTORE_ID     gVarstoreId = LEM_HDDSEC_SETUP_VARIABLE_ID;

static EFI_HII_STRING_PROTOCOL        *HiiString = NULL;
static CHAR8                          *SupportedLanguages = NULL;
static EFI_GUID                       gSecurityFormsetGuid = SECURITY_FORM_SET_GUID;

static EFI_HII_HANDLE                 gHiiHandle = NULL;

static EFI_GUID                       gLEMHddSecurityLoadSetupDefaultsGuid = LEM_HDD_SECURITY_LOAD_SETUP_DEFAULTS_GUID;
static EFI_EVENT                      gLEMHddSecurityLoadSetupDefaultsEvent = NULL;

//static EFI_GUID   gAmiHddSecurityProtocolGuid = AMI_HDD_SECURITY_PROTOCOL_GUID;

UINT8 *
EFIAPI
InternalHiiOpCodeHandleBuffer (
  IN VOID  *OpCodeHandle
  );

UINTN
EFIAPI
InternalHiiOpCodeHandlePosition (
  IN VOID  *OpCodeHandle
  );

UINT8 *
EFIAPI
InternalHiiAppendOpCodes (
  IN VOID  *OpCodeHandle,
  IN VOID  *RawOpCodeHandle
  );

UINT8 *
EFIAPI
InternalHiiCreateOpCodeExtended (
  IN VOID   *OpCodeHandle,
  IN VOID   *OpCodeTemplate,
  IN UINT8  OpCode,
  IN UINTN  OpCodeSize,
  IN UINTN  ExtensionSize,
  IN UINT8  Scope
  );

#if defined(HDD_SECURITY_PASSWORD_NON_CASE_SENSITIVE) && HDD_SECURITY_PASSWORD_NON_CASE_SENSITIVE
/**
    function to update the given password to non case sensitive

    @param CHAR16 *Password
    @param UINTN PwdLength

    @retval VOID

**/
static
VOID
UpdatePasswordToNonCaseSensitive(
        CHAR16 *Password,
        UINTN PwdLength
)
{
    UINTN Idx;
    for ( Idx = 0; Idx < PwdLength; Idx++ ) {
        Password[Idx] = ((Password[Idx]>=L'a')&&(Password[Idx]<=L'z'))?(Password[Idx]+L'A'-L'a'):Password[Idx];
    }
}
#endif

/**
    This function is wrapper function of pRS->GetVariable() with
    error check.

    @param CHAR16* - Variable name
    @param EFI_GUID - Variable GUID
    @param UINT32* - Variable attribute
    @param UINTN* - Variable size
    @param VOID** - pointer to variable's memory location

    @retval VOID

**/
EFI_STATUS
HddSecGetEfiVariable(
    IN CHAR16 *sName,
    IN EFI_GUID *pGuid,
    OUT UINT32 *pAttributes OPTIONAL,
    IN OUT UINTN *pDataSize,
    OUT VOID **ppData
)
{
    EFI_STATUS Status;
    if (!*ppData) *pDataSize=0;
    Status = pRS->GetVariable(sName, pGuid, pAttributes, pDataSize, *ppData);
    if (!EFI_ERROR(Status)) return Status;
    if (Status==EFI_BUFFER_TOO_SMALL)
    {
        if (*ppData) pBS->FreePool(*ppData);
        if (!(*ppData=Malloc(*pDataSize))) return EFI_OUT_OF_RESOURCES;
        Status = pRS->GetVariable(sName, pGuid, pAttributes, pDataSize, *ppData);
    }
    return Status;
}

/**
    return the String based on StringId

    @param HiiHandle
    @param StringId

    @retval EFI_STRING

**/
EFI_STRING
HddSecHiiGetString (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  EFI_STRING_ID   StringId
)
{
    EFI_STRING String = NULL;
    UINTN StringSize = 0;
    EFI_STATUS Status;
    CHAR8* PlatformLang = NULL;
    UINTN Size = 0;

    if(HiiString == NULL) {
        Status = pBS->LocateProtocol(&gEfiHiiStringProtocolGuid, NULL, (VOID **) &HiiString);
        if(EFI_ERROR(Status))
            return NULL;
    }

    //language not provided - try platform language
    Status = HddSecGetEfiVariable(L"PlatformLang", &gEfiGlobalVariableGuid, NULL, &Size, &PlatformLang);
    if(!EFI_ERROR(Status)) {
        Status = HiiString->GetString(HiiString, PlatformLang, HiiHandle, StringId, String, &StringSize, NULL);
        if(Status == EFI_BUFFER_TOO_SMALL) {
            Status = pBS->AllocatePool(EfiBootServicesData, StringSize, (VOID**)&String);
            if(!EFI_ERROR(Status))
                Status = HiiString->GetString(HiiString, PlatformLang, HiiHandle, StringId, String, &StringSize, NULL);
        }
        pBS->FreePool(PlatformLang);
    }
    return (EFI_ERROR(Status)) ? NULL : String;
}

/**
    Add/Set the String to HII Database using HiiString Protocol

    @param HiiHandle
    @param String
    @param StringId

    @retval VOID

**/
EFI_STRING_ID
HddSecHiiAddStringInternal (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  CHAR16 *        String,
    IN  EFI_STRING_ID   StringId
)
{
    EFI_STATUS      Status;
    CHAR8*          Languages = NULL;
    UINTN           LangSize = 0;
    CHAR8*          CurrentLanguage;
    BOOLEAN         LastLanguage = FALSE;

    if(HiiString == NULL) {
        Status = pBS->LocateProtocol(&gEfiHiiStringProtocolGuid, NULL, (VOID **) &HiiString);
        if(EFI_ERROR(Status)) {
            return 0;
        }
    }

    if(SupportedLanguages == NULL) {
        Status = HiiString->GetLanguages(HiiString, HiiHandle, Languages, &LangSize);
        if(Status == EFI_BUFFER_TOO_SMALL) {
            Status = pBS->AllocatePool(EfiBootServicesData, LangSize, (VOID**)&Languages);
            if(EFI_ERROR(Status)) {
                //
                //not enough resources to allocate string
                //
                return 0;
            }
            Status = HiiString->GetLanguages(HiiString, HiiHandle, Languages, &LangSize);
        }
        SupportedLanguages=Languages;
    } else {
        Languages=SupportedLanguages;
    }

    while(!LastLanguage) {
        //
        //point CurrentLanguage to start of new language
        //
        CurrentLanguage = Languages;
        while(*Languages != ';' && *Languages != 0)
            Languages++;

        //
        //Last language in language list
        //
        if(*Languages == 0) {
            LastLanguage = TRUE;
            if(StringId == 0) {
                Status = HiiString->NewString(HiiString, HiiHandle, &StringId, CurrentLanguage, NULL, String, NULL);
            } else {
                Status = HiiString->SetString(HiiString, HiiHandle, StringId, CurrentLanguage, String, NULL);
            }
            if(EFI_ERROR(Status)) {
                return 0;
            }
        } else {
            //
            //put null-terminator
            //
            *Languages = 0;
            if(StringId == 0) {
                Status = HiiString->NewString(HiiString, HiiHandle, &StringId, CurrentLanguage, NULL, String, NULL);
            } else {
                Status = HiiString->SetString(HiiString, HiiHandle, StringId, CurrentLanguage, String, NULL);
            }
            *Languages = ';';       //restore original character
            Languages++;
            if(EFI_ERROR(Status)) {
                return 0;
            }
        }
    }
    return StringId;
}

/**
    Add the String to HII Database using HiiString Protocol

    @param HiiHandle
    @param String

    @retval VOID

**/
EFI_STRING_ID
HddSecHiiAddString (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  CHAR16 *        String
)
{
    return HddSecHiiAddStringInternal(HiiHandle, String, 0);
}

/**
    Set the String to HII Database using HiiString Protocol

    @param HiiHandle
    @param String
    @param StringId

    @retval VOID

**/
EFI_STRING_ID
HddSecHiiSetString (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  CHAR16 *        String,
    IN  EFI_STRING_ID   StringId
)
{
    return HddSecHiiAddStringInternal(HiiHandle, String, StringId);
}


/**
  Create EFI_IFR_PASSWORD_OP opcode.

  If OpCodeHandle is NULL, then ASSERT().
  If any reserved bits are set in QuestionFlags, then ASSERT().

  @param[in]  OpCodeHandle          Handle to the buffer of opcodes.
  @param[in]  QuestionId            Question ID
  @param[in]  VarStoreId            Storage ID
  @param[in]  VarOffset             Offset in Storage or String ID of the name (VarName)
                                    for this name/value pair.
  @param[in]  Prompt                String ID for Prompt
  @param[in]  Help                  String ID for Help
  @param[in]  QuestionFlags         Flags in Question Header
  @param[in]  PasswordFlag          Flags for password opcode
  @param[in]  MinSize               String minimum length
  @param[in]  MaxSize               String maximum length
  @param[in]  DefaultsOpCodeHandle  Handle for a buffer of DEFAULT opcodes.  This
                                    is an optional parameter that may be NULL.

  @retval NULL   There is not enough space left in Buffer to add the opcode.
  @retval Other  A pointer to the created opcode.

**/
static
UINT8 *
EFIAPI
HiiCreatePasswordOpCode (
  IN VOID             *OpCodeHandle,
  IN EFI_QUESTION_ID  QuestionId,
  IN EFI_VARSTORE_ID  VarStoreId,
  IN UINT16           VarOffset,
  IN EFI_STRING_ID    Prompt,
  IN EFI_STRING_ID    Help,
  IN UINT8            QuestionFlags,
  //IN UINT8            PasswordFlag,
  IN UINT8            MinSize,
  IN UINT8            MaxSize,
  IN VOID             *DefaultsOpCodeHandle  OPTIONAL
  )
{
  EFI_IFR_PASSWORD  OpCode;
  UINTN           Position;

  ASSERT ((QuestionFlags & (~(EFI_IFR_FLAG_READ_ONLY | EFI_IFR_FLAG_CALLBACK | EFI_IFR_FLAG_RESET_REQUIRED))) == 0);

  pBS->SetMem (&OpCode, sizeof (OpCode), 0);
  OpCode.Question.Header.Prompt          = Prompt;
  OpCode.Question.Header.Help            = Help;
  OpCode.Question.QuestionId             = QuestionId;
  OpCode.Question.VarStoreId             = VarStoreId;
  OpCode.Question.VarStoreInfo.VarOffset = VarOffset;
  OpCode.Question.Flags                  = QuestionFlags;
  OpCode.MinSize                         = MinSize;
  OpCode.MaxSize                         = MaxSize;
  //OpCode.Flags                           = PasswordFlag;

  if (DefaultsOpCodeHandle == NULL) {
    return InternalHiiCreateOpCodeExtended (OpCodeHandle, &OpCode, EFI_IFR_PASSWORD_OP, sizeof (OpCode), 0, 0);
  }

  Position = InternalHiiOpCodeHandlePosition (OpCodeHandle);
  InternalHiiCreateOpCodeExtended (OpCodeHandle, &OpCode, EFI_IFR_PASSWORD_OP, sizeof (OpCode), 0, 1);
  InternalHiiAppendOpCodes (OpCodeHandle, DefaultsOpCodeHandle);
  HiiCreateEndOpCode (OpCodeHandle);
  return InternalHiiOpCodeHandleBuffer (OpCodeHandle) + Position;
}

/**
  Create EFI_IFR_SUPPRESS_IF_OP/EFI_IFR_GRAY_OUT_IF_OP opcode with
  TRUE/FALSE condition.

  If OpCodeHandle is NULL, then ASSERT().

  @param[in]  OpCodeHandle          Handle to the buffer of opcodes.
  @param[in]  Value                 Condition value - TRUE/FALSE
  @param[in]  Suppress              1: EFI_IFR_SUPPRESS_IF_OP, 0: EFI_IFR_GRAY_OUT_IF_OP

  @retval NULL   There is not enough space left in Buffer to add the opcode.
  @retval Other  A pointer to the created opcode.

**/
static
UINT8 *
EFIAPI
AmiHiiCreateSuppresGrayVal(
  IN VOID               *OpCodeHandle,
  BOOLEAN               Value,
  BOOLEAN               Suppress    //if TRUE Suppress; False Gray out.
  )
{
    EFI_IFR_OP_HEADER   *Condition;
    EFI_IFR_OP_HEADER   *Header;
    UINT8               *Buffer=NULL;
    UINTN               sz;
//-------------------------------------
    //Allocate buffer for SUPPRESS_IF/GRAY_OUT_IF opcode + EFI_IFR_EQ_ID_VAL for suppress;
    sz=sizeof(EFI_IFR_OP_HEADER)+sizeof(EFI_IFR_OP_HEADER);
    Buffer=AllocateZeroPool(sz);
    if(Buffer==NULL) {
        ASSERT_EFI_ERROR(EFI_OUT_OF_RESOURCES);
        return Buffer;
    }

    //Init Pointers;
    Header=(EFI_IFR_OP_HEADER*)Buffer;
    Condition=(EFI_IFR_OP_HEADER*)(Header+1);

    //Update OpCodes...
    //EFI_IFR_SUPPRESS_IF_OP/EFI_IFR_GRAY_OUT_IF_OP first;
    if(Suppress) Header->OpCode=EFI_IFR_SUPPRESS_IF_OP;
    else Header->OpCode=EFI_IFR_GRAY_OUT_IF_OP;
    Header->Length=sizeof(EFI_IFR_OP_HEADER);
    Header->Scope=1;

    //then goes conditions.
    //First update OpCode Header
    if(Value) Condition->OpCode=EFI_IFR_TRUE_OP;
    else Condition->OpCode=EFI_IFR_FALSE_OP;
    Condition->Scope=0;
    Condition->Length=sizeof(EFI_IFR_OP_HEADER);

    //Here we go...
    return HiiCreateRawOpCodes(OpCodeHandle,Buffer,sz);
}

/**
    This function will dynamically add VFR contents to HDD security BIOS setup page
    using HII library functions.

    @param VOID

    @retval VOID

**/
VOID
HardDiskPasswordDynamicInitPrintedSataContents(
        VOID
)
{
    VOID                    *StartOpCodeHandle;
    VOID                    *EndOpCodeHandle;
    VOID                    *YesNoOneOfOptionOpCodeHandle;
    EFI_IFR_GUID_LABEL      *StartLabel;
    EFI_IFR_GUID_LABEL      *EndLabel;
    UINTN                   HddIndex;
    CHAR16                  *HddName = L"SATA Drive Number Not Defined";
    EFI_STRING_ID           LEM_PRINTED_SATA;
    
    StartOpCodeHandle = HiiAllocateOpCodeHandle ();
    EndOpCodeHandle = HiiAllocateOpCodeHandle ();
    YesNoOneOfOptionOpCodeHandle = HiiAllocateOpCodeHandle ();
    
    // Create Hii Extended Label OpCode as the start and end opcode
    StartLabel = (EFI_IFR_GUID_LABEL *) HiiCreateGuidOpCode (
            StartOpCodeHandle, &gEfiIfrTianoGuid, NULL, sizeof (EFI_IFR_GUID_LABEL));
    StartLabel->ExtendOpCode = EFI_IFR_EXTEND_OP_LABEL;
    
    EndLabel = (EFI_IFR_GUID_LABEL *) HiiCreateGuidOpCode (
            EndOpCodeHandle, &gEfiIfrTianoGuid, NULL, sizeof (EFI_IFR_GUID_LABEL));
    EndLabel->ExtendOpCode = EFI_IFR_EXTEND_OP_LABEL;
    
    StartLabel->Number = LENOVO_HDP_PRINTED_SATA_DYNAMIC_ITEM_START;
    EndLabel->Number = LENOVO_HDP_PRINTED_SATA_DYNAMIC_ITEM_END;
    
    for(HddIndex = 0; HddIndex < SETUP_MAX_HDD_NUMBER; HddIndex++) {
        
        switch(HddIndex){
            case 0:
                LEM_PRINTED_SATA = STR_HDDSEC_SATA_PORT0;
                break;
                
            case 1:
                LEM_PRINTED_SATA = STR_HDDSEC_SATA_PORT1;
                break;
                
            case 2:
                LEM_PRINTED_SATA = STR_HDDSEC_SATA_PORT2;
                break;
                
            case 3:
                LEM_PRINTED_SATA = STR_HDDSEC_SATA_PORT3;
                break;
                
            case 4:
                LEM_PRINTED_SATA = STR_HDDSEC_SATA_PORT4;
                break;
                
            case 5:
                LEM_PRINTED_SATA = STR_HDDSEC_SATA_PORT5;
                break;
                
            case 6:
                LEM_PRINTED_SATA = STR_HDDSEC_SATA_PORT6;
                break;
                
            case 7:
                LEM_PRINTED_SATA = STR_HDDSEC_SATA_PORT7;
                break;
                
            case 8:
                LEM_PRINTED_SATA = STR_HDDSEC_SATA_PORT8;
                break;
                
            case 9:
                LEM_PRINTED_SATA = STR_HDDSEC_SATA_PORT9;
                break;
                
            case 10:
                LEM_PRINTED_SATA = STR_HDDSEC_SATA_PORT10;
                break;
                
            case 11:
                LEM_PRINTED_SATA = STR_HDDSEC_SATA_PORT11;
                break;
                
            case 12:
                LEM_PRINTED_SATA = STR_HDDSEC_SATA_PORT12;
                break;
                
            //
            //Add More Here
            //
            default:
                LEM_PRINTED_SATA = HddSecHiiAddString(gHiiHandle, HddName);
                break;
        }
        
        // Suppress by default
        AmiHiiCreateSuppresGrayVal(StartOpCodeHandle, TRUE, TRUE);
        //Now create OneOf OpCode...
        HiiCreateOneOfOpCode (
            StartOpCodeHandle,
            (EFI_QUESTION_ID)(gHdpPrintedSataSuppressBaseKey + HddIndex),
            gVarstoreId,
            (UINT16)EFI_FIELD_OFFSET(LEM_HDDSEC_SETUP, HdpPrintedSataSuppress[HddIndex]),
            STRING_TOKEN(STR_EMPTY),
            STRING_TOKEN(STR_EMPTY),
            0,
            EFI_IFR_NUMERIC_SIZE_1,
            YesNoOneOfOptionOpCodeHandle,
            NULL
        );
        //close scope
        AmiHiiTerminateScope(StartOpCodeHandle);
        
        // Suppress by default
        AmiHiiCreateSuppresGrayVal(StartOpCodeHandle, TRUE, TRUE);
        //Now create OneOf OpCode...
        HiiCreateOneOfOpCode (
            StartOpCodeHandle,
            (EFI_QUESTION_ID)(gHdpPrintedSataGrayOutBaseKey + HddIndex),
            gVarstoreId,
            (UINT16)EFI_FIELD_OFFSET(LEM_HDDSEC_SETUP, HdpPrintedSataGaryOut[HddIndex]),
            STRING_TOKEN(STR_EMPTY),
            STRING_TOKEN(STR_EMPTY),
            0,
            EFI_IFR_NUMERIC_SIZE_1,
            YesNoOneOfOptionOpCodeHandle,
            NULL
        );
        //close scope
        AmiHiiTerminateScope(StartOpCodeHandle);
        
        AmiHiiCreateSuppresGrayIdVal(StartOpCodeHandle, (EFI_QUESTION_ID)(gHdpPrintedSataSuppressBaseKey + HddIndex), 1, TRUE);
        AmiHiiCreateSuppresGrayIdVal(StartOpCodeHandle, (EFI_QUESTION_ID)(gHdpPrintedSataGrayOutBaseKey + HddIndex), 1, FALSE);
        HiiCreatePasswordOpCode(
            StartOpCodeHandle,
            (EFI_QUESTION_ID)(gHdpPrintedSataBaseKey + HddIndex),
            gVarstoreId,
            (UINT16)EFI_FIELD_OFFSET(LEM_HDDSEC_SETUP, SetupItem[0]),
            STRING_TOKEN(LEM_PRINTED_SATA),
            STRING_TOKEN(STR_HARD_DISK_PASSWORD_HELP),
            EFI_IFR_FLAG_CALLBACK | EFI_IFR_FLAG_RESET_REQUIRED,
            0,
            HDD_SETUP_PASSWORD_LENGTH,
            NULL
        );
        //close scope
        AmiHiiTerminateScope(StartOpCodeHandle);
        AmiHiiTerminateScope(StartOpCodeHandle);
    }
    
    //We are done!!
    HiiUpdateForm (
      gHiiHandle,
      &gSecurityFormsetGuid,
      HDD_SEC_CONFIG_FORM_ID,
      StartOpCodeHandle,
      EndOpCodeHandle
    );
    
    if (StartOpCodeHandle != NULL)
    {
        HiiFreeOpCodeHandle (StartOpCodeHandle);
        HiiFreeOpCodeHandle (EndOpCodeHandle);
        HiiFreeOpCodeHandle (YesNoOneOfOptionOpCodeHandle);
    }
    
    return;
}

/**
    This function will dynamically add VFR contents to HDD security BIOS setup page
    using HII library functions.

    @param VOID

    @retval VOID

**/
VOID
HardDiskEraseDynamicInitPrintedSataContents(
        VOID
)
{
    VOID                    *StartOpCodeHandle;
    VOID                    *EndOpCodeHandle;
    VOID                    *YesNoOneOfOptionOpCodeHandle;
    EFI_IFR_GUID_LABEL      *StartLabel;
    EFI_IFR_GUID_LABEL      *EndLabel;
    UINTN                   HddIndex;
    CHAR16                  *HddName = L"SATA Drive Number Not Defined";
    EFI_STRING_ID           LEM_PRINTED_SATA;
    
    StartOpCodeHandle = HiiAllocateOpCodeHandle ();
    EndOpCodeHandle = HiiAllocateOpCodeHandle ();
    YesNoOneOfOptionOpCodeHandle = HiiAllocateOpCodeHandle ();
    
    // Create Hii Extended Label OpCode as the start and end opcode
    StartLabel = (EFI_IFR_GUID_LABEL *) HiiCreateGuidOpCode (
            StartOpCodeHandle, &gEfiIfrTianoGuid, NULL, sizeof (EFI_IFR_GUID_LABEL));
    StartLabel->ExtendOpCode = EFI_IFR_EXTEND_OP_LABEL;
    
    EndLabel = (EFI_IFR_GUID_LABEL *) HiiCreateGuidOpCode (
            EndOpCodeHandle, &gEfiIfrTianoGuid, NULL, sizeof (EFI_IFR_GUID_LABEL));
    EndLabel->ExtendOpCode = EFI_IFR_EXTEND_OP_LABEL;
    
    StartLabel->Number = LENOVO_HDERS_PRINTED_SATA_DYNAMIC_ITEM_START;
    EndLabel->Number = LENOVO_HDERS_PRINTED_SATA_DYNAMIC_ITEM_END;
    
    for(HddIndex = 0; HddIndex < SETUP_MAX_HDD_NUMBER; HddIndex++) {
        
        switch(HddIndex){
            case 0:
                LEM_PRINTED_SATA = STR_HDP0_ERASE_UNIT;
                break;
            case 1:
                LEM_PRINTED_SATA = STR_HDP1_ERASE_UNIT;
                break;
            case 2:
                LEM_PRINTED_SATA = STR_HDP2_ERASE_UNIT;
                break;
            case 3:
                LEM_PRINTED_SATA = STR_HDP3_ERASE_UNIT;
                break;
            case 4:
                LEM_PRINTED_SATA = STR_HDP4_ERASE_UNIT;
                break;
            case 5:
                LEM_PRINTED_SATA = STR_HDP5_ERASE_UNIT;
                break;
            case 6:
                LEM_PRINTED_SATA = STR_HDP6_ERASE_UNIT;
                break;
            case 7:
                LEM_PRINTED_SATA = STR_HDP7_ERASE_UNIT;
                break;
            case 8:
                LEM_PRINTED_SATA = STR_HDP8_ERASE_UNIT;
                break;
            case 9:
                LEM_PRINTED_SATA = STR_HDP9_ERASE_UNIT;
                break;
            //
            //Add More Here
            //
            default:
                LEM_PRINTED_SATA = HddSecHiiAddString(gHiiHandle, HddName);
                break;
        }
        
        // Suppress by default
        AmiHiiCreateSuppresGrayVal(StartOpCodeHandle, TRUE, TRUE);
        //Now create OneOf OpCode...
        HiiCreateOneOfOpCode (
            StartOpCodeHandle,
            (EFI_QUESTION_ID)(gHdErsPrintedSataSuppressBaseKey + HddIndex),
            gVarstoreId,
            (UINT16)EFI_FIELD_OFFSET(LEM_HDDSEC_SETUP, HdErsPrintedSataSuppress[HddIndex]),
            STRING_TOKEN(STR_EMPTY),
            STRING_TOKEN(STR_EMPTY),
            0,
            EFI_IFR_NUMERIC_SIZE_1,
            YesNoOneOfOptionOpCodeHandle,
            NULL
        );
        //close scope
        AmiHiiTerminateScope(StartOpCodeHandle);
        
        // Suppress by default
        AmiHiiCreateSuppresGrayVal(StartOpCodeHandle, TRUE, TRUE);
        //Now create OneOf OpCode...
        HiiCreateOneOfOpCode (
            StartOpCodeHandle,
            (EFI_QUESTION_ID)(gHdErsPrintedSataGrayOutBaseKey + HddIndex),
            gVarstoreId,
            (UINT16)EFI_FIELD_OFFSET(LEM_HDDSEC_SETUP, HdErsPrintedSataGaryOut[HddIndex]),
            STRING_TOKEN(STR_EMPTY),
            STRING_TOKEN(STR_EMPTY),
            0,
            EFI_IFR_NUMERIC_SIZE_1,
            YesNoOneOfOptionOpCodeHandle,
            NULL
        );
        //close scope
        AmiHiiTerminateScope(StartOpCodeHandle);
        
        AmiHiiCreateSuppresGrayIdVal(StartOpCodeHandle, (EFI_QUESTION_ID)(gHdErsPrintedSataSuppressBaseKey + HddIndex), 1, TRUE);
        AmiHiiCreateSuppresGrayIdVal(StartOpCodeHandle, (EFI_QUESTION_ID)(gHdErsPrintedSataGrayOutBaseKey + HddIndex), 1, FALSE);
        HiiCreatePasswordOpCode(
            StartOpCodeHandle,
            (EFI_QUESTION_ID)(gHdErsPrintedSataBaseKey + HddIndex),
            gVarstoreId,
            (UINT16)EFI_FIELD_OFFSET(LEM_HDDSEC_SETUP, SetupItem[0]),
            STRING_TOKEN(LEM_PRINTED_SATA),
            STRING_TOKEN(STR_HDP_ERASE_UNIT_HELP),
            EFI_IFR_FLAG_CALLBACK | EFI_IFR_FLAG_RESET_REQUIRED,
            0,
            HDD_SETUP_PASSWORD_LENGTH,
            NULL
        );
        //close scope
        AmiHiiTerminateScope(StartOpCodeHandle);
        AmiHiiTerminateScope(StartOpCodeHandle);
    }
    
    //We are done!!
    HiiUpdateForm (
      gHiiHandle,
      &gSecurityFormsetGuid,
      HDP_ERASE_UNIT_FORM_ID,
      StartOpCodeHandle,
      EndOpCodeHandle
    );
    
    if (StartOpCodeHandle != NULL)
    {
        HiiFreeOpCodeHandle (StartOpCodeHandle);
        HiiFreeOpCodeHandle (EndOpCodeHandle);
        HiiFreeOpCodeHandle (YesNoOneOfOptionOpCodeHandle);
    }
    
    return;
}

/**
    Notification function for "Load Default" action in BIOS setup. This function
    will re-initialize the HDD security setup data.

    @param EFI_EVENT Event - Event to signal
    @param VOID* Context - Event specific context

    @retval VOID

**/
VOID
UpdateHdpDynamicSetupGaryOutSuppressVar (
        IN EFI_EVENT Event,
        IN VOID *Context
)
{
    EFI_STATUS                    Status = EFI_SUCCESS;
    LEM_HDDSEC_SETUP              gLemHddSecSetup;
    LEM_HDD_SECURITY_CONFIG_ALL   DynamicSetupLemHddSecurityConfig;
    UINTN                         VarSize = 0;
    UINTN                         HddIndex;
    //SYSTEM_ACCESS                   SystemAccessVar;
    //EFI_GUID                        gSysAccessGuid = SYSTEM_ACCESS_GUID;
    PASS_OPERATION_PRIVILEGE      PswOperPrivilege ;
    EFI_GUID                      PassOperPrivilegeGuid = PASS_OPER_PRIVILEGE_GUID ;
    ESCKEYPRESS_FLAG              StoreEscKeyFlag;

    VarSize = sizeof(PASS_OPERATION_PRIVILEGE);
    Status = pRS->GetVariable ( L"PassOperPrivilege" ,
            &PassOperPrivilegeGuid ,
            NULL ,
            &VarSize ,
            &PswOperPrivilege ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] GetVariable PassOperPrivilege = %r \n",Status));
    if(EFI_ERROR(Status)) 
    {
        PswOperPrivilege.ChgGeneralSettings = 0;  //assume user access
    }
    
    VarSize = sizeof(ESCKEYPRESS_FLAG);
    Status = pRS->GetVariable( 
            SetupPwdEscKeyPressedVarName, 
            &gLenovoGlobalVariableGuid, 
            NULL, 
            &VarSize, 
            &StoreEscKeyFlag);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] GetVariable StoreEscKeyFlag = %r \n",Status));
    if(EFI_ERROR(Status)) 
    {
        StoreEscKeyFlag.ESCKeyPressFlag = 0; //assume ESC Key not Pressed
    }
    
    VarSize = sizeof(LEM_HDDSEC_SETUP);
    MemSet((void*)&gLemHddSecSetup, sizeof(LEM_HDDSEC_SETUP), 0x00 );   //Init
    Status = pRS->GetVariable( LEMPrintedSataDynamicSetup,
            &gLEMHddSecurityConfigVariableGuid,
            NULL,
            &VarSize,
            &gLemHddSecSetup
            );
    
    VarSize = sizeof(LEM_HDD_SECURITY_CONFIG_ALL);
    Status = pRS->GetVariable( LEMHddSecurityConfigVarName,
            &gLEMHddSecurityConfigVariableGuid,
            NULL,
            &VarSize,
            &DynamicSetupLemHddSecurityConfig
            );
    if(!EFI_ERROR(Status)){
        for(HddIndex = 0; HddIndex < SETUP_MAX_HDD_NUMBER; HddIndex++) {
            //Hard Disk Password
            //
            // 1. if not Present , hiden item
            // 2. if Esc key pressed when enter Setup, grayout item
            // 3. if not Enable and Access right is USER , grayout item.
            //  
            //suppressif  ideqval LEM_HDD_SECURITY_CONFIG_ALL.Present[0] == 0    OR
            //ideqval LEM_HDD_SECURITY_CONFIG_ALL.Supported[0] == 0;
            //grayoutif   ideqval LEM_HDD_SECURITY_CONFIG_ALL.Enabled[0] == 0x00 AND 
            //ideqval SYSTEM_ACCESS.Access == SYSTEM_PASSWORD_USER;
            if(DynamicSetupLemHddSecurityConfig.Present[HddIndex] == 0 ||
                DynamicSetupLemHddSecurityConfig.Supported[HddIndex] == 0)
                gLemHddSecSetup.HdpPrintedSataSuppress[HddIndex] = 1;
//EIP585569 [USI][Lenovo-AIO][M90a-2] In limit Setup Menu, UHDP can't changed. >>
//            if(PswOperPrivilege.ChgGeneralSettings == 0 || StoreEscKeyFlag.ESCKeyPressFlag == 0x1)
            if((DynamicSetupLemHddSecurityConfig.Enabled[HddIndex] == 0 && PswOperPrivilege.ChgGeneralSettings == 0) || StoreEscKeyFlag.ESCKeyPressFlag == 0x1)
//EIP585569 [USI][Lenovo-AIO][M90a-2] In limit Setup Menu, UHDP can't changed. <<
                gLemHddSecSetup.HdpPrintedSataGaryOut[HddIndex] = 1;
            
            //Hard Disk Erase
            //
            //suppressif ideqval LEM_HDD_SECURITY_CONFIG_ALL.Present[1] == 0 ;
            //grayoutif  ideqval LEM_HDD_SECURITY_CONFIG_ALL.Frozen[1] == 1 OR 
            //ideqval LEM_HDD_SECURITY_CONFIG_ALL.Enabled[1] == 0x0 OR
            //ideqval LEM_HDD_SECURITY_CONFIG_ALL.Supported[1] == 0x0;
            if(DynamicSetupLemHddSecurityConfig.Present[HddIndex] == 0)
                gLemHddSecSetup.HdErsPrintedSataSuppress[HddIndex] = 1;
            
            if(DynamicSetupLemHddSecurityConfig.Frozen[HddIndex] == 1 ||
                DynamicSetupLemHddSecurityConfig.Enabled[HddIndex] == 0 ||
                DynamicSetupLemHddSecurityConfig.Supported[HddIndex] == 0)
                gLemHddSecSetup.HdErsPrintedSataGaryOut[HddIndex] = 1;
        }
    }else{
        //Variable Not found, always hidden
        for(HddIndex = 0; HddIndex < SETUP_MAX_HDD_NUMBER; HddIndex++) {
            gLemHddSecSetup.HdpPrintedSataSuppress[HddIndex] = 1;
            gLemHddSecSetup.HdpPrintedSataGaryOut[HddIndex] = 1;
            gLemHddSecSetup.HdErsPrintedSataSuppress[HddIndex] = 1;
            gLemHddSecSetup.HdErsPrintedSataGaryOut[HddIndex] = 1;
        }
    }
    
    VarSize = sizeof(LEM_HDDSEC_SETUP);
    Status = pRS->SetVariable( LEMPrintedSataDynamicSetup,
            &gLEMHddSecurityConfigVariableGuid,
            EFI_VARIABLE_BOOTSERVICE_ACCESS,
            VarSize,
            &gLemHddSecSetup
            );
    
    Status = HiiLibSetBrowserData( VarSize,
            &gLemHddSecSetup,
            &gLEMHddSecurityConfigVariableGuid,
            LEMPrintedSataDynamicSetup);
    
    return;
}

/**
    This function initializes the HDD Security IFR contents.

    @param EFI_EVENT Event - Event to signal
    @param VOID* Context - Event specific context

    @retval VOID

**/

VOID
InitHddSecurityDynamicIfrContents (
        IN EFI_EVENT Event,
        IN VOID *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;

#if defined HDD_SECURITY_SETUP_SUPPORT && HDD_SECURITY_SETUP_SUPPORT
    HardDiskPasswordDynamicInitPrintedSataContents();
#endif
    
#if defined HdpEraseUnit_SUPPORT && HdpEraseUnit_SUPPORT
    HardDiskEraseDynamicInitPrintedSataContents();
#endif
    
    if(gLEMHddSecurityLoadSetupDefaultsEvent == NULL) {
        Status = pBS->CreateEventEx(
                       EVT_NOTIFY_SIGNAL,
                       TPL_CALLBACK,
                       UpdateHdpDynamicSetupGaryOutSuppressVar,
                       NULL,
                       &gLEMHddSecurityLoadSetupDefaultsGuid,
                       &gLEMHddSecurityLoadSetupDefaultsEvent);
        ASSERT_EFI_ERROR(Status);
    }
    
    return;
}

/**
    This function initializes the HDD Security HiiHandle and register protocol 
    callback to initialize IFR contents during setup entry.

    @param  HiiHandle   Handle to HII database
    @param  Class       Indicates the setup class

    @retval VOID

**/
VOID
HardDiskDynamicInitContents(
    EFI_HII_HANDLE  HiiHandle,
    UINT16          Class
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    static VOID                 *SetupRegistration;
    static EFI_GUID             SetupEnterGuid = AMITSE_SETUP_ENTER_GUID;
    static EFI_EVENT            SetupEnterEvent;
    void                        *Interface = NULL;
    
    gHiiHandle = HiiHandle;
    
    Status = pBS->LocateProtocol (&SetupEnterGuid, NULL, &Interface);
    if (!EFI_ERROR(Status)) {
        InitHddSecurityDynamicIfrContents(NULL, NULL);
    }else{
        // Register callback on TSE event to update IFR data
        RegisterProtocolCallback(
            &SetupEnterGuid, InitHddSecurityDynamicIfrContents,
            NULL, &SetupEnterEvent, &SetupRegistration
        );
    }
    
    return;
}

//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************
