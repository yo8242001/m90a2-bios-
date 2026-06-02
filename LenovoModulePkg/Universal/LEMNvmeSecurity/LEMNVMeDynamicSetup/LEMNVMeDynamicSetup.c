//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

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
#include <Protocol\AmiHddSecurity.h>

#include <AMIVfr.h>
#include <LEMHddSecurity.h>
#include <SetupStrDefs.h>
#include <LenovoModulePkg/Universal/LEMNvmeSecurity/LEMNVMeDynamicSetup/LEMNVMeDynamicSetup.h>

#include <Protocol\CollectBootInfoProtocol.h>
#include <CollectBootInfo.h>

#include <LenovoPkg\Include\Protocol\LEMSataPortOverrideProtocol.h>
#include <LenovoPkg\Include\Protocol\LEMDiskRelatedProtocol.h>
#include <AmiTsePkg\Include\AMIVfr.h>
#include <AmiModulePkg\Include\Library\AmiHiiUpdateLib.h>
#include <LenovoPkg\Include\GenericVar.h>
#include <LenovoModulePkg\Universal\LEMNvmeSecurity\NVMePasswordCheck\NVMePasswordCheck.h>
#include <LenovoModulePkg\Universal\LEMNvmeSecurity\NvmeSecuritySetup\NvmeSecuritySetup.h>

#include <LenovoPkg\Include\PasswordOperPrivilege.h>

UINTN gNvmeBaseKey            = LENOVO_NVME_DYNAMIC_00;
UINTN gNvmeSuppressBaseKey    = LENOVO_NVME_DYNAMIC_SUPPRESS_00;
UINTN gNvmeGrayOutBaseKey     = LENOVO_NVME_DYNAMIC_GRAYOUT_00;

UINTN gNVMeEraseBaseKey            = LENOVO_NVME_ERASE_DYNAMIC_00;
UINTN gNVMeEraseSuppressBaseKey    = LENOVO_NVME_ERASE_DYNAMIC_SUPPRESS_00;
UINTN gNVMeEraseGrayOutBaseKey     = LENOVO_NVME_ERASE_DYNAMIC_GRAYOUT_00;
static EFI_VARSTORE_ID     gVarstoreId 	  = LEM_NVMESEC_SETUP_VARIABLE_ID;

static EFI_HII_STRING_PROTOCOL        *HiiString = NULL;
static CHAR8                          *SupportedLanguages = NULL;
static EFI_GUID                       gSecurityFormsetGuid = SECURITY_FORM_SET_GUID;
extern EFI_GUID			      		  gLEMNvmeSecurityConfigVariableGuid = LEM_NVME_SECURITY_CONFIG_VAR_GUID;
static EFI_HII_HANDLE                 gHiiHandle = NULL;
#define LEMNvmeDynamicSetup    	      L"LEMNvmeSecSetup"

static EFI_GUID                       gLEMHddSecurityLoadSetupDefaultsGuid = LEM_HDD_SECURITY_LOAD_SETUP_DEFAULTS_GUID;
static EFI_EVENT                      gLEMHddSecurityLoadSetupDefaultsEvent = NULL;

static LEM_SATA_PORT_OVERRIDE2_PROTOCOL     *sLEMSataPortOverride2Protocol = NULL;
static LEM_DISK_RELATED2_PROTOCOL       *sLEMDiskRelated2Portocol = NULL;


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

static EFI_STATUS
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
static EFI_STRING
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
static EFI_STRING_ID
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
static EFI_STRING_ID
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
static EFI_STRING_ID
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
VOID NvmePasswordDynamicInitContents(
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    VOID                    *StartOpCodeHandle;
    VOID                    *EndOpCodeHandle;
    VOID                    *YesNoOneOfOptionOpCodeHandle;
    EFI_IFR_GUID_LABEL      *StartLabel;
    EFI_IFR_GUID_LABEL      *EndLabel;
    CHAR16                  *NvmeName = L"NVME Drive Number Not Defined";
    EFI_STRING_ID           LEM_PRINTED_NVME;
    UINT8                   i = 0, MaxNvmeNum = 0;
    LSPO_PCIE_SLOT_NVME     *PcieNvme = NULL;
    UINT8                   Slot = 0;
    
    
    StartOpCodeHandle = HiiAllocateOpCodeHandle ();
    EndOpCodeHandle = HiiAllocateOpCodeHandle ();
    YesNoOneOfOptionOpCodeHandle = HiiAllocateOpCodeHandle ();
    
    // Create Hii Extended Label OpCode as the start and end opcode
    StartLabel = (EFI_IFR_GUID_LABEL *) HiiCreateGuidOpCode (StartOpCodeHandle, 
    		&gEfiIfrTianoGuid, 
    		NULL, 
    		sizeof (EFI_IFR_GUID_LABEL)
    		);
    StartLabel->ExtendOpCode = EFI_IFR_EXTEND_OP_LABEL;
    
    EndLabel = (EFI_IFR_GUID_LABEL *) HiiCreateGuidOpCode (EndOpCodeHandle, 
    		&gEfiIfrTianoGuid, 
    		NULL, 
    		sizeof (EFI_IFR_GUID_LABEL)
    		);
    EndLabel->ExtendOpCode = EFI_IFR_EXTEND_OP_LABEL;
    
    StartLabel->Number = LENOVO_NVME_DYNAMIC_ITEM_START;
    EndLabel->Number = LENOVO_NVME_DYNAMIC_ITEM_END;
    
    Status = sLEMSataPortOverride2Protocol->ReadMaxNvmeNum(sLEMSataPortOverride2Protocol, &MaxNvmeNum);
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] NvmePasswordDynamicInitContents ReadMaxNvmeNum %r,MaxNvmeNum %x \n",Status,MaxNvmeNum));
    if(!EFI_ERROR(Status)){
        for(i=0; i<MaxNvmeNum && i<MAX_SUPPORTED_NVME_NUMBER; i++){
            
            Status = sLEMSataPortOverride2Protocol->ReadNvme(sLEMSataPortOverride2Protocol, i, &PcieNvme);
            LEM_DEBUG (( DEBUG_INFO, "[LSPO] ReadNvme %r \n",Status));
            if(EFI_ERROR(Status)) continue;
            
            Slot = PcieNvme->LspoPcieSlot->Slot;
            LEM_DEBUG (( DEBUG_INFO, "[LSPO] Slot %x \n",Slot));
            switch(Slot){
                case 0:
                    LEM_PRINTED_NVME = STR_HDDSEC_NVME_PORT0;
                    break;
                    
                case 1:
                    LEM_PRINTED_NVME = STR_HDDSEC_NVME_PORT1;
                    break;
                    
                case 2:
                    LEM_PRINTED_NVME = STR_HDDSEC_NVME_PORT2;
                    break;
                    
                case 3:
                    LEM_PRINTED_NVME = STR_HDDSEC_NVME_PORT3;
                    break;
                    
                case 4:
                    LEM_PRINTED_NVME = STR_HDDSEC_NVME_PORT4;
                    break;
                    
                case 5:
                    LEM_PRINTED_NVME = STR_HDDSEC_NVME_PORT5;
                    break;
                    
                case 6:
                    LEM_PRINTED_NVME = STR_HDDSEC_NVME_PORT6;
                    break;
                    
                //
                //Add More Here
                //
                default:
                    LEM_PRINTED_NVME = HddSecHiiAddString(gHiiHandle, NvmeName);
                    break;
            }
            
            // Suppress by default
            AmiHiiCreateSuppresGrayVal(StartOpCodeHandle, TRUE, TRUE);
            //Now create OneOf OpCode...
            HiiCreateOneOfOpCode (
                StartOpCodeHandle,
                (EFI_QUESTION_ID)(gNvmeSuppressBaseKey + i),
                gVarstoreId,
                (UINT16)EFI_FIELD_OFFSET(LEM_NVMESEC_SETUP, NvmeSlotSuppress[i]),
                STRING_TOKEN(STR_EMPTY),
                STRING_TOKEN(STR_EMPTY),
                0,
                EFI_IFR_NUMERIC_SIZE_1,
                YesNoOneOfOptionOpCodeHandle,
                NULL
            );
            //close scope
            AmiHiiTerminateScope(StartOpCodeHandle);
            
            //Suppress by default
            AmiHiiCreateSuppresGrayVal(StartOpCodeHandle, TRUE, TRUE);
            //Now create One Of OpCode...
            HiiCreateOneOfOpCode (
                StartOpCodeHandle,
                (EFI_QUESTION_ID)(gNvmeGrayOutBaseKey + i),
                gVarstoreId,
                (UINT16)EFI_FIELD_OFFSET(LEM_NVMESEC_SETUP, NvmeSlotGrayOut[i]),
                STRING_TOKEN(STR_EMPTY),
                STRING_TOKEN(STR_EMPTY),
                0,
                EFI_IFR_NUMERIC_SIZE_1,
                YesNoOneOfOptionOpCodeHandle,
                NULL
            );
            //close scope
            AmiHiiTerminateScope(StartOpCodeHandle);
            
            AmiHiiCreateSuppresGrayIdVal(StartOpCodeHandle, (EFI_QUESTION_ID)(gNvmeSuppressBaseKey + i), 1, TRUE);
            AmiHiiCreateSuppresGrayIdVal(StartOpCodeHandle, (EFI_QUESTION_ID)(gNvmeGrayOutBaseKey + i), 1, FALSE);
            HiiCreatePasswordOpCode(
                StartOpCodeHandle,
                (EFI_QUESTION_ID)(gNvmeBaseKey + i),
                gVarstoreId,
                (UINT16)EFI_FIELD_OFFSET(LEM_NVMESEC_SETUP, SetupItem[0]),
                STRING_TOKEN(LEM_PRINTED_NVME),
                STRING_TOKEN(STR_NVME_PASSWORD_HELP),
                EFI_IFR_FLAG_CALLBACK | EFI_IFR_FLAG_RESET_REQUIRED,
                0,
                HDD_SETUP_PASSWORD_LENGTH,
                NULL
            );
            //close scope
            AmiHiiTerminateScope(StartOpCodeHandle);
            AmiHiiTerminateScope(StartOpCodeHandle);
        }
    }
    
    //We are done!!
    HiiUpdateForm (
      gHiiHandle,
      &gSecurityFormsetGuid,
//NVME_SEC_CONFIG_FORM_ID,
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
NVMeEraseDynamicSetupInit(
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    VOID                    *StartOpCodeHandle;
    VOID                    *EndOpCodeHandle;
    VOID                    *YesNoOneOfOptionOpCodeHandle;
    EFI_IFR_GUID_LABEL      *StartLabel;
    EFI_IFR_GUID_LABEL      *EndLabel;
    CHAR16                  *HddName = L"NVMe Slot Number Has Not Been Defined";
    EFI_STRING_ID           LEM_PRINTED_SATA;
    UINT8                   i = 0, MaxNvmeNum = 0;
    LSPO_PCIE_SLOT_NVME     *PcieNvme = NULL;
    UINT8                   Slot = 0;
    
    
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
    
    StartLabel->Number 	= LENOVO_NVME_ERASE_DYNAMIC_ITEM_START;
    EndLabel->Number 	= LENOVO_NVME_ERASE_DYNAMIC_ITEM_END;
    
    //follow LEMSataPortOverrideSetting.h sequence
    Status = sLEMSataPortOverride2Protocol->ReadMaxNvmeNum(sLEMSataPortOverride2Protocol, &MaxNvmeNum);
    if(!EFI_ERROR(Status)){
        for(i=0; i<MaxNvmeNum && i<MAX_SUPPORTED_NVME_NUMBER; i++){
            
            Status = sLEMSataPortOverride2Protocol->ReadNvme(sLEMSataPortOverride2Protocol, i, &PcieNvme);
            if(EFI_ERROR(Status)) continue;
            
            Slot = PcieNvme->LspoPcieSlot->Slot;
            switch(Slot){
                case 0:
                    LEM_PRINTED_SATA = STR_NVME0_ERASE;
                    break;
                    
                case 1:
                    LEM_PRINTED_SATA = STR_NVME1_ERASE;
                    break;
                    
                case 2:
                    LEM_PRINTED_SATA = STR_NVME2_ERASE;
                    break;
                    
                case 3:
                    LEM_PRINTED_SATA = STR_NVME3_ERASE;
                    break;
                    
                case 4:
                    LEM_PRINTED_SATA = STR_NVME4_ERASE;
                    break;
                    
                case 5:
                    LEM_PRINTED_SATA = STR_NVME5_ERASE;
                    break;
                    
                case 6:
                    LEM_PRINTED_SATA = STR_NVME6_ERASE;
                    break;
                    
                case 7:
                    LEM_PRINTED_SATA = STR_NVME7_ERASE;
                    break;
                    
                case 8:
                    LEM_PRINTED_SATA = STR_NVME8_ERASE;
                    break;
                    
                case 9:
                    LEM_PRINTED_SATA = STR_NVME9_ERASE;
                    break;
                    
                case 10:
                    LEM_PRINTED_SATA = STR_NVME10_ERASE;
                    break;
                    
                case 11:
                    LEM_PRINTED_SATA = STR_NVME11_ERASE;
                    break;
                
                case 12:
                    LEM_PRINTED_SATA = STR_NVME12_ERASE;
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
                (EFI_QUESTION_ID)(gNVMeEraseSuppressBaseKey + i),
                gVarstoreId,
                (UINT16)EFI_FIELD_OFFSET(LEM_NVMESEC_SETUP, NVMeEraseSuppress[i]),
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
                (EFI_QUESTION_ID)(gNVMeEraseGrayOutBaseKey + i),
                gVarstoreId,
                (UINT16)EFI_FIELD_OFFSET(LEM_NVMESEC_SETUP, NVMeEraseGaryOut[i]),
                STRING_TOKEN(STR_EMPTY),
                STRING_TOKEN(STR_EMPTY),
                0,
                EFI_IFR_NUMERIC_SIZE_1,
                YesNoOneOfOptionOpCodeHandle,
                NULL
            );
            //close scope
            AmiHiiTerminateScope(StartOpCodeHandle);
            
            AmiHiiCreateSuppresGrayIdVal(StartOpCodeHandle, (EFI_QUESTION_ID)(gNVMeEraseSuppressBaseKey + i), 1, TRUE);
            AmiHiiCreateSuppresGrayIdVal(StartOpCodeHandle, (EFI_QUESTION_ID)(gNVMeEraseGrayOutBaseKey + i), 1, FALSE);
            HiiCreatePasswordOpCode(
                StartOpCodeHandle,
                (EFI_QUESTION_ID)(gNVMeEraseBaseKey + i),
                gVarstoreId,
                (UINT16)EFI_FIELD_OFFSET(LEM_NVMESEC_SETUP, SetupItem[0]),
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
    }
    
    //We are done!!
    HiiUpdateForm (
      gHiiHandle,
      &gSecurityFormsetGuid,
//NVME_ERASE_FORM_ID,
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
UpdateLEMNVMeHdpDynamicSetupGaryOutSuppressVar (
        IN EFI_EVENT Event,
        IN VOID *Context
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    LEM_NVMESEC_SETUP               gLemNvmeSecSetup;
    UINTN                           VarSize = 0;
    //SYSTEM_ACCESS                   SystemAccessVar;
    //EFI_GUID                        gSysAccessGuid = SYSTEM_ACCESS_GUID;
    UINTN                           Size = 0;
    UINT8                           MaxNvmeNum = 0;
    UINT8                           i = 0;
    LEM_HDD_SECURITY_PROTOCOL       *SecurityProtocol = NULL;
    AMI_HDD_SECURITY_FLAGS          SecurityStatus = 0;
    PASS_OPERATION_PRIVILEGE        PswOperPrivilege ;
    EFI_GUID                        PassOperPrivilegeGuid = PASS_OPER_PRIVILEGE_GUID ;
    ESCKEYPRESS_FLAG                StoreEscKeyFlag;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LSPO] UpdateLEMNVMeHdpDynamicSetupGaryOutSuppressVar \n"));
    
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
        
    VarSize = sizeof(LEM_NVMESEC_SETUP);
    MemSet((void*)&gLemNvmeSecSetup, sizeof(LEM_NVMESEC_SETUP), 1);   //Suppress & GrayOut as default
    
    Status = pRS->GetVariable( LEMNvmeDynamicSetup,
            &gLEMNvmeSecurityConfigVariableGuid,
            NULL,
            &VarSize,
            &gLemNvmeSecSetup
            );
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] GetVariable LEMNvmeDynamicSetup = %r \n",Status));
    
    
    
    Status = sLEMSataPortOverride2Protocol->ReadMaxNvmeNum(sLEMSataPortOverride2Protocol, &MaxNvmeNum);
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] ReadMaxNvmeNum %r MaxNvmeNum %x \n",Status,MaxNvmeNum));
    if(!EFI_ERROR(Status)){
        for(i = 0; i<MaxNvmeNum && i<MAX_SUPPORTED_NVME_NUMBER; i++){
            
            Status = sLEMDiskRelated2Portocol->GetNvmeSecurityProtocol(i, &SecurityProtocol);
            LEM_DEBUG (( DEBUG_INFO, "[LSPO] GetNvmeSecurityProtocol %r \n",Status));
            if(EFI_ERROR(Status)) continue;
            Status = SecurityProtocol->ReturnSecurityStatus(SecurityProtocol, &SecurityStatus);
            LEM_DEBUG (( DEBUG_INFO, "[LSPO] ReturnSecurityStatus %r SecurityStatus %x \n",Status,SecurityStatus));
            if(EFI_ERROR(Status)) continue;
            
            gLemNvmeSecSetup.SetupItem[i] = 0;
            
            if(SecurityStatus & SECURITY_STATUS_SUPPORTED){
                gLemNvmeSecSetup.NvmeSlotSuppress[i] = 0;   //not Suppress
            }
            //SystemAccess Variable can't fill the SMP Situation's need
//EIP585569 [USI][Lenovo-AIO][M90a-2] In limit Setup Menu, UHDP can't changed. >>
//            if(PswOperPrivilege.ChgGeneralSettings == 1 && StoreEscKeyFlag.ESCKeyPressFlag != 0x1){
//            if((!((!(SecurityStatus & SECURITY_STATUS_ENABLED)) && PswOperPrivilege.ChgGeneralSettings == 0 )) && StoreEscKeyFlag.ESCKeyPressFlag != 0x1){
              if(StoreEscKeyFlag.ESCKeyPressFlag != 0x1){
//EIP585569 [USI][Lenovo-AIO][M90a-2] In limit Setup Menu, UHDP can't changed. <<
                gLemNvmeSecSetup.NvmeSlotGrayOut[i] = 0;    //not GrayOut
            }
            
            if((SecurityStatus & SECURITY_STATUS_SUPPORTED)){
                gLemNvmeSecSetup.NVMeEraseSuppress[i] = 0;  //not Suppress
            }
            if(!((SecurityStatus & SECURITY_STATUS_FROZEN) || (!(SecurityStatus & SECURITY_STATUS_ENABLED)) || (!(SecurityStatus & SECURITY_STATUS_SUPPORTED)))){
                gLemNvmeSecSetup.NVMeEraseGaryOut[i] = 0;   //not GrayOut
            }
        }
    }
    
    for(i = 0; i < MAX_SUPPORTED_NVME_NUMBER; i++){
        LEM_DEBUG (( DEBUG_INFO, "[LSPO] %x, NvmeSlotSuppress %x, NvmeSlotGrayOut %x, NVMeEraseSuppress %x, NVMeEraseGaryOut %x \n",i,
                gLemNvmeSecSetup.NvmeSlotSuppress[i],
                gLemNvmeSecSetup.NvmeSlotGrayOut[i],
                gLemNvmeSecSetup.NVMeEraseSuppress[i],
                gLemNvmeSecSetup.NVMeEraseGaryOut[i]));
    }
    
    VarSize = sizeof(LEM_NVMESEC_SETUP);
    Status = pRS->SetVariable( LEMNvmeDynamicSetup,
            &gLEMNvmeSecurityConfigVariableGuid,
            EFI_VARIABLE_BOOTSERVICE_ACCESS,
            VarSize,
            &gLemNvmeSecSetup
            );
    
    HiiLibSetBrowserData( VarSize,
            &gLemNvmeSecSetup,
            &gLEMNvmeSecurityConfigVariableGuid,
            LEMNvmeDynamicSetup);
    
    return;
}

/**
    This function initializes the NVMe Security IFR contents.

    @param EFI_EVENT Event - Event to signal
    @param VOID* Context - Event specific context

    @retval VOID

**/

VOID
InitNvmeSecurityDynamicIfrContents (IN EFI_EVENT Event,IN VOID *Context)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       Size = 0;
    UINT8                       MaxPcieNvmeNum = 0;
    
    
    if(sLEMSataPortOverride2Protocol == NULL){
        Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &sLEMSataPortOverride2Protocol);
        if(EFI_ERROR(Status)) return;
    }
    if(sLEMDiskRelated2Portocol == NULL){
        Status = pBS->LocateProtocol(&gEfiLEMDiskRelated2ProtocolGuid, NULL, &sLEMDiskRelated2Portocol);
        if(EFI_ERROR(Status)) return;
    }
    
    Status = sLEMSataPortOverride2Protocol->ReadMaxNvmeNum(sLEMSataPortOverride2Protocol, &MaxPcieNvmeNum);
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] InitNvmeSecurityDynamicIfrContents entry MaxPcieNvmeNum %x \n",MaxPcieNvmeNum));
    if(EFI_ERROR(Status)) return;
    
    //no pcie nvme device present
    if(MaxPcieNvmeNum == 0) return;
    
#if defined NvmeSecuritySetup_SUPPORT && NvmeSecuritySetup_SUPPORT
    NvmePasswordDynamicInitContents();
#endif

#if defined NVMeErase_SUPPORT && NVMeErase_SUPPORT
    NVMeEraseDynamicSetupInit();
#endif
    
    if(gLEMHddSecurityLoadSetupDefaultsEvent == NULL) {
        Status = pBS->CreateEventEx(
                       EVT_NOTIFY_SIGNAL,
                       TPL_CALLBACK,
                       UpdateLEMNVMeHdpDynamicSetupGaryOutSuppressVar,
                       NULL,
                       &gLEMHddSecurityLoadSetupDefaultsGuid,
                       &gLEMHddSecurityLoadSetupDefaultsEvent);
        ASSERT_EFI_ERROR(Status);
    }
    
    return;
}

/**
    This function initializes the NVMe Security HiiHandle and register protocol 
    callback to initialize IFR contents during setup entry.

    @param  HiiHandle   Handle to HII database
    @param  Class       Indicates the setup class

    @retval VOID

**/
VOID
NvmeDynamicInitContents(EFI_HII_HANDLE  HiiHandle,UINT16 Class)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    static VOID                 *SetupRegistration;
    static EFI_GUID             SetupEnterGuid = { 0x71202EEE, 0x5F53, 0x40d9, 0xAB, 0x3D, 0x9E, 0x0C, 0x26, 0xD9, 0x66, 0x57 };//AMITSE_SETUP_ENTER_GUID
    static EFI_EVENT            SetupEnterEvent;
    void                        *Interface = NULL;
    
    
    gHiiHandle = HiiHandle;
    
    Status = pBS->LocateProtocol (&SetupEnterGuid, NULL, &Interface);
    if (!EFI_ERROR(Status)) {
        InitNvmeSecurityDynamicIfrContents(NULL, NULL);
    }else{
	    // Register call back on TSE event to update IFR data
	    RegisterProtocolCallback(
			    &SetupEnterGuid, 
			    InitNvmeSecurityDynamicIfrContents,
			    NULL, 
			    &SetupEnterEvent, 
			    &SetupRegistration
	    		);
    }
    return;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
