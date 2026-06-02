//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**           5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093      **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file DynamicDebugSetup.c
    Updates DynamicDebug setup page dynamically

**/

#include <Token.h>
#include <Uefi.h>
#include <Uefi/UefiBaseType.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/HiiLib.h>
#include <Guid/MdeModuleHii.h>
#include <AmiDxeLib.h>

#include "DynamicDebugPrivate.h"
#include "DynamicDebugSetup.h"
#include "DynamicDebugElinks.h"

#include "PeiModuleTable.c"
#include "DxeModuleTable.c"

// DD Policy Option Structure
typedef struct {
    UINT32                      Offset;
    EFI_STRING_ID               PromptStringId;
    UINT16                      QuestionId;
    BOOLEAN                     ShowItem;
} DD_POLICY_OPTION;

#define DD_MODULE_ERROR_LEVEL_OFFSET(TableStart, Index) \
        (UINT16)(TableStart+ sizeof(FILE_GUID_PRINT_ERROR_LEVEL_TABLE)*Index+ sizeof(EFI_GUID))

#define DYNAMIC_DEBUG_NULL_GUID \
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 }

// Function Prototype
/**
  This function is called by Setup browser to perform callback

  @param This             Points to the EFI_HII_CONFIG_ACCESS_PROTOCOL.
  @param Action           Specifies the type of action taken by the browser.
  @param QuestionId       A unique value which is sent to the original exporting driver
                          so that it can identify the type of data to expect.
  @param Type             The type of value for the question.
  @param Value            A pointer to the data being sent to the original exporting driver.
  @param ActionRequest    On return, points to the action requested by the callback function.

  
  @retval EFI_SUCCESS     The callback successfully handled the action.
  @retval EFI_UNSUPPORTED The action taken by the browser is not supported.

**/
EFI_STATUS 
DynamicDebugCallback(
  IN CONST  EFI_HII_CONFIG_ACCESS_PROTOCOL      *This,
  IN        EFI_BROWSER_ACTION                  Action,
  IN        EFI_QUESTION_ID                     KeyValue,
  IN        UINT8                               Type,
  IN        EFI_IFR_TYPE_VALUE                  *Value,
  OUT       EFI_BROWSER_ACTION_REQUEST          *ActionRequest
  );

//-------------------------------------------------------------------------
// Global Variable Definitions
//-------------------------------------------------------------------------
static EFI_GUID gDynamicDebugFormSetGuid = DYNAMIC_DEBUG_FORM_SET_GUID;
static EFI_HII_HANDLE gDynamicDebugHiiHandle = NULL;

EFI_HII_CONFIG_ACCESS_PROTOCOL gCallBack = { NULL, NULL, DynamicDebugCallback };

CALLBACK_INFO gSetupCallBack[] = {
    // Last field in every structure will be filled by the Setup
    { &gDynamicDebugFormSetGuid, &gCallBack, DYNAMIC_DEBUG_FORM_SET_CLASS, 0, 0},
};

DYNAMIC_DEBUG_DATABASE  *gDynamicDebugDatabase = NULL;
UINT32                  gPeiEndQuestionId = DD_PEI_START_QUESTION_ID;
UINT32                  gDxeEndQuestionId = DD_DXE_START_QUESTION_ID;
EFI_GUID                gPeiModuleShowList[] = { DYNAMIC_DEBUG_PEI_MODULE_SHOW_LIST DYNAMIC_DEBUG_NULL_GUID };
EFI_GUID                gDxeModuleShowList[] = { DYNAMIC_DEBUG_DXE_MODULE_SHOW_LIST DYNAMIC_DEBUG_NULL_GUID };

/**
  This function compares both input Guids and returns key to use in Search algorithm

  @param Guid1      Pointer to Guid1.
  @param Guid2      Pointer to Guid2.

  @retval INT32     Returns ZERO, if both the Guids are same, else difference of first different member of EFI_GUID structure
**/
INT32
CompareFileGuid (
  IN  CONST EFI_GUID *Guid1,
  IN  CONST EFI_GUID *Guid2
  )
{
    UINT8 i;

    if (Guid1->Data1 != Guid2->Data1) return (Guid1->Data1 < Guid2->Data1) ? -1 : 1;
    if (Guid1->Data2 != Guid2->Data2) return Guid1->Data2 - Guid2->Data2;
    if (Guid1->Data3 != Guid2->Data3) return Guid1->Data3 - Guid2->Data3;

    for (i = 0; i<8; i++) {
        if (Guid1->Data4[i] != Guid2->Data4[i]) return Guid1->Data4[i] - Guid2->Data4[i];
    }
    return 0;
}

/**
  This function searches file Guid in the table provided and returns TRUE if Guid is found in the table, else FALSE

  @param FileGuidPrintErrorLevelTable   Pointer to File Guid PrintErrorLevel Table.
  @param NumberofTableEntries           Number of entries in FileGuidPrintErrorLevelTable
  @param Guid                           File Guid to be searched in the table provided
  @param TableIndex                     If Guid is found in the table, TableIndex will be updated with Index of the matching table entry.

  @retval BOOLEAN                       Returns TRUE if Guid is found in table, else FALSE
**/
BOOLEAN
ShowThisModule (
  IN CONST  FILE_GUID_PRINT_ERROR_LEVEL_TABLE   *FileGuidPrintErrorLevelTable, 
  IN        UINT32                              NumberofTableEntries, 
  IN CONST  EFI_GUID                            *Guid,
  IN        UINT32                              *TableIndex
  )
{
    INT32 Low = 0;
    INT32 High = (INT32)(NumberofTableEntries-1);

    while(Low<=High){
        INT32 i;
        INT32 CompareResult;

        i = (Low+High)/2;
        CompareResult = CompareFileGuid(&(FileGuidPrintErrorLevelTable[i].Guid),Guid);
        if ( CompareResult < 0 ) Low = i+1;
        else if ( CompareResult > 0 ) High = i-1;
        else {
            *TableIndex = i;
            return TRUE;
        }
    }
    return FALSE;
}

/**
  This function searches each file Guid from FileGuidPrintErrorLevelTable provided in 
  User module show list and updates DbPolicyOption ShowItem to TRUE if the Guid is found in User list.

  @param ModuleShowList                 Array of User Module show list
  @param ModuleShowListEntries          Number of entries in ModuleShowList
  @param FileGuidPrintErrorLevelTable   Pointer to File Guid PrintErrorLevel Table.
  @param NumberofTableEntries           Number of entries in FileGuidPrintErrorLevelTable
  @param DdPolicyOptionData             Pointer to DbPolicyOption that contains Policy option for all the entries in FileGuidPrintErrorLevelTable
**/
VOID
UpdateModuleShowItemFromList (
  IN  CONST EFI_GUID                                ModuleShowList[],
  IN        UINT32                                  ModuleShowListEntries,
  IN  CONST FILE_GUID_PRINT_ERROR_LEVEL_TABLE       *FileGuidPrintErrorLevelTable, 
  IN        UINT32                                  NumberofTableEntries,
  IN        DD_POLICY_OPTION                        *DdPolicyOptionData
  )
{
    DD_POLICY_OPTION        *DdPolicyOption = NULL;
    UINT32                  TableSize;
    UINT32                  Index;
    UINT32                  FileGuidIndex;
    BOOLEAN                 ShowThis;

    DEBUG ((DEBUG_INFO,"%a Entered..\n", __FUNCTION__));

    // No need to process last default entry
    TableSize = ModuleShowListEntries-1;

    // Search the ModuleShow List table and update ShowItem field if module is found in User list
    for (Index = 0; Index < TableSize; Index++) {
        ShowThis = ShowThisModule(FileGuidPrintErrorLevelTable, NumberofTableEntries, &ModuleShowList[Index], &FileGuidIndex);
        // Show this module
        if (ShowThis) {
            DdPolicyOption = DdPolicyOptionData+FileGuidIndex;
            DdPolicyOption->ShowItem = TRUE;
        }
    }

    DEBUG ((DEBUG_INFO,"%a Exiting..\n", __FUNCTION__));

    return;
}

/**
  This function 
  1) Creates Policy Options for all the module entries in FileGuidPrintErrorLevelTable
  2) Creates IFR Labels for All module and user module list Hii forms
  3) Create Opcodes for all Policy Options and update All module and user module Hii forms

  @param FileGuidPrintErrorLevelTable   Pointer to File Guid PrintErrorLevel Table.
  @param NumberofTableEntries           Number of entries in FileGuidPrintErrorLevelTable
  @param FileNameGuidTable              Pointer File Name Guid Table.
  @param TableOffset                    Offset of Table in Dynamic Debug database
  @param QuestionId                     On input contains base Question Id to be used and on output contains end Question Id
  @param AllModuleFormId                FormId for AllModule form
  @param AllModuleLabelStartNumber      Start label number for AllModule form
  @param AllModuleLabelEndNumber        End label number for AllModule form
  @param UserModuleFormId               FormId for UserModule form
  @param UserModuleLabelStartNumber     Start label number for UserModule form
  @param UserModuleLabelEndNumber       End label number for UserModule form
  @param ModuleShowList                 Array of User Module show list
  @param ModuleShowListEntries          Number of entries in ModuleShowList

  @retval EFI_STATUS                    Returns Success if all the functionality is successful, else error.
**/
EFI_STATUS
CreateModuleOpcodesUpdateForm (
  IN  CONST FILE_GUID_PRINT_ERROR_LEVEL_TABLE       *FileGuidPrintErrorLevelTable, 
  IN        UINT32                                  NumberofTableEntries,
  IN  CONST FILE_GUID_NAME_TABLE                    *FileNameGuidTable,
  IN        UINT32                                  TableOffset, 
  IN        UINT32                                  *QuestionId,
  IN        EFI_FORM_ID                             AllModuleFormId,
  IN        UINT16                                  AllModuleLabelStartNumber,
  IN        UINT16                                  AllModuleLabelEndNumber,
  IN        EFI_FORM_ID                             UserModuleFormId,
  IN        UINT16                                  UserModuleLabelStartNumber,
  IN        UINT16                                  UserModuleLabelEndNumber,
  IN        EFI_GUID                                ModuleShowList[],
  IN        UINT32                                  ModuleShowListEntries
  )
{
    DD_POLICY_OPTION            *DdPolicyOptionData = NULL;
    DD_POLICY_OPTION            *DdPolicyOption = NULL;
    CHAR16                      *UnicodeString = NULL;
    UINTN                       StrSize = 0x250;
    UINT32                      Index;

    VOID                        *AllModuleStartOpCodeHandle;
    VOID                        *AllModuleEndOpCodeHandle;
    EFI_IFR_GUID_LABEL          *AllModuleStartLabel;
    EFI_IFR_GUID_LABEL          *AllModuleEndLabel;

    VOID                        *UserModuleStartOpCodeHandle;
    VOID                        *UserModuleEndOpCodeHandle;
    EFI_IFR_GUID_LABEL          *UserModuleStartLabel;
    EFI_IFR_GUID_LABEL          *UserModuleEndLabel;

    DEBUG ((DEBUG_INFO,"%a Entered..\n", __FUNCTION__));

    // Allocate Start and End Opcode handle
    AllModuleStartOpCodeHandle = HiiAllocateOpCodeHandle ();
    AllModuleEndOpCodeHandle = HiiAllocateOpCodeHandle ();
    UserModuleStartOpCodeHandle = HiiAllocateOpCodeHandle ();
    UserModuleEndOpCodeHandle = HiiAllocateOpCodeHandle ();

    // Validate the create handles
    if( (AllModuleStartOpCodeHandle == NULL) || (AllModuleEndOpCodeHandle == NULL) ||\
            (UserModuleStartOpCodeHandle == NULL) || (UserModuleEndOpCodeHandle == NULL) ) {
        return EFI_OUT_OF_RESOURCES;
    }

    // Create Hii Extended Label OpCode as the start and end opcode
    AllModuleStartLabel = (EFI_IFR_GUID_LABEL *) HiiCreateGuidOpCode (
            AllModuleStartOpCodeHandle, &gEfiIfrTianoGuid, NULL, sizeof (EFI_IFR_GUID_LABEL));

    AllModuleEndLabel = (EFI_IFR_GUID_LABEL *) HiiCreateGuidOpCode (
            AllModuleEndOpCodeHandle, &gEfiIfrTianoGuid, NULL, sizeof (EFI_IFR_GUID_LABEL));

    UserModuleStartLabel = (EFI_IFR_GUID_LABEL *) HiiCreateGuidOpCode (
            UserModuleStartOpCodeHandle, &gEfiIfrTianoGuid, NULL, sizeof (EFI_IFR_GUID_LABEL));

    UserModuleEndLabel = (EFI_IFR_GUID_LABEL *) HiiCreateGuidOpCode (
            UserModuleEndOpCodeHandle, &gEfiIfrTianoGuid, NULL, sizeof (EFI_IFR_GUID_LABEL));

    if( (AllModuleStartLabel == NULL) || (AllModuleEndLabel == NULL) ||\
            (UserModuleStartLabel == NULL) || (UserModuleEndLabel == NULL) ) {
        return EFI_OUT_OF_RESOURCES;
    }

    // Fill Extend opcodes and number for labels
    AllModuleStartLabel->ExtendOpCode = EFI_IFR_EXTEND_OP_LABEL;
    AllModuleEndLabel->ExtendOpCode = EFI_IFR_EXTEND_OP_LABEL;
    AllModuleStartLabel->Number = AllModuleLabelStartNumber;
    AllModuleEndLabel->Number = AllModuleLabelEndNumber;

    UserModuleStartLabel->ExtendOpCode = EFI_IFR_EXTEND_OP_LABEL;
    UserModuleEndLabel->ExtendOpCode = EFI_IFR_EXTEND_OP_LABEL;
    UserModuleStartLabel->Number = UserModuleLabelStartNumber;
    UserModuleEndLabel->Number = UserModuleLabelEndNumber;

    // Allocate memory for UnicodeString
    UnicodeString = AllocateZeroPool (StrSize);
    if (UnicodeString == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    // Allocate memory for Policy options data
    DdPolicyOptionData = (DD_POLICY_OPTION*)AllocateZeroPool (NumberofTableEntries*sizeof(DD_POLICY_OPTION));
    if (DdPolicyOptionData == NULL) {
        FreePool(UnicodeString);
        return EFI_OUT_OF_RESOURCES;
    }

    // Create Policy Options data for all the modules
    Index = 0;
    while(Index<NumberofTableEntries){

        // Fill Policy option for each module
        DdPolicyOption = DdPolicyOptionData+Index;
        DdPolicyOption->Offset = DD_MODULE_ERROR_LEVEL_OFFSET(TableOffset, Index);
        DdPolicyOption->QuestionId = (*QuestionId)++;

        // User selection will be processed to update the List so set ShowItem to FALSE
        DdPolicyOption->ShowItem = FALSE;

        // Convert ASCII string to Unicode string
        AsciiStrToUnicodeStrS(FileNameGuidTable[Index].Name, UnicodeString, StrSize);
        DdPolicyOption->PromptStringId = HiiSetString(gDynamicDebugHiiHandle, 0, UnicodeString, NULL );

        // Go to Next module
        Index++;
    }

    // Free Unicode String allocation
    FreePool(UnicodeString);

    // Call UpdateModuleShowItem function to process user List
    UpdateModuleShowItemFromList (
        ModuleShowList,
        ModuleShowListEntries,
        FileGuidPrintErrorLevelTable,
        NumberofTableEntries,
        DdPolicyOptionData );

    // Create Numeric Opcode for the modules
    Index = 0;
    while(Index<NumberofTableEntries){

        // Create Numeric Opcode for each module
        DdPolicyOption = DdPolicyOptionData+Index;

        // Create Opcode for all Items in All case
        HiiCreateNumericOpCode (
            AllModuleStartOpCodeHandle,                             //*OpCodeHandle
            DdPolicyOption->QuestionId,                             //QuestionId
            DYNAMIC_DEBUG_VARSTORE_ID,                              //VarStore ID
            DdPolicyOption->Offset,                                 //Offset
            DdPolicyOption->PromptStringId,                         //Prompt
            STRING_TOKEN(STR_DD_PRINT_ERROR_LEVEL_HELP),            //Help 
            EFI_IFR_FLAG_INTERACTIVE | EFI_IFR_FLAG_RESET_REQUIRED, //QuestionFlags
            EFI_IFR_NUMERIC_SIZE_4 | EFI_IFR_DISPLAY_UINT_HEX,      //NumericFlags,
            MIN_ERROR_LEVEL_VALUE,                                  //Minimum,
            LOAD_DEFAULT_IDENTIFICATION_VALUE,                      //Maximum,
            1,                                                      //Step,
            NULL                                                    //*DefaultsOpCodeHandle  OPTIONAL
          );

        // Create Opcode only if ShowItem is TRUE for User case
        if (DdPolicyOption->ShowItem) {
            HiiCreateNumericOpCode (
                UserModuleStartOpCodeHandle,                            //*OpCodeHandle
                DdPolicyOption->QuestionId,                             //QuestionId
                DYNAMIC_DEBUG_VARSTORE_ID,                              //VarStore ID
                DdPolicyOption->Offset,                                 //Offset
                DdPolicyOption->PromptStringId,                         //Prompt
                STRING_TOKEN(STR_DD_PRINT_ERROR_LEVEL_HELP),            //Help 
                EFI_IFR_FLAG_INTERACTIVE | EFI_IFR_FLAG_RESET_REQUIRED, //QuestionFlags
                EFI_IFR_NUMERIC_SIZE_4 | EFI_IFR_DISPLAY_UINT_HEX,      //NumericFlags,
                MIN_ERROR_LEVEL_VALUE,                                  //Minimum,
                LOAD_DEFAULT_IDENTIFICATION_VALUE,                      //Maximum,
                1,                                                      //Step,
                NULL                                                    //*DefaultsOpCodeHandle  OPTIONAL
              );
        }

        // Increase the Index
        Index++;
    }

    // Update All Module Hii form
    HiiUpdateForm (
        gDynamicDebugHiiHandle,
        &gDynamicDebugFormSetGuid,
        AllModuleFormId,
        AllModuleStartOpCodeHandle,
        AllModuleEndOpCodeHandle
        );

    // Update User Module Hii form
    HiiUpdateForm (
        gDynamicDebugHiiHandle,
        &gDynamicDebugFormSetGuid,
        UserModuleFormId,
        UserModuleStartOpCodeHandle,
        UserModuleEndOpCodeHandle
        );

    // Free Opcode handle allocations
    if (AllModuleStartOpCodeHandle != NULL) {
        HiiFreeOpCodeHandle (AllModuleStartOpCodeHandle);
        HiiFreeOpCodeHandle (AllModuleEndOpCodeHandle);

        HiiFreeOpCodeHandle (UserModuleStartOpCodeHandle);
        HiiFreeOpCodeHandle (UserModuleEndOpCodeHandle);
    }

    // Free Policy Options data allocation
    FreePool(DdPolicyOptionData);

    DEBUG ((DEBUG_INFO,"%a Exiting..\n", __FUNCTION__));

    return EFI_SUCCESS;
}

/**
  This function will dynamically add VFR contents to DynamicDebug BIOS setup page

  @param  Event    Event whose notification function is being invoked.
  @param  Context  pointer to the notification function's context.
**/
VOID
DynamicDebugInitDynamicMainFormContents(
  IN  EFI_EVENT     Event,
  IN  VOID          *Context
)
{
    DEBUG ((DEBUG_INFO,"%a Entered..\n", __FUNCTION__));

    // Get Dynamic Debug User Configuration
    gDynamicDebugDatabase = GetDynamicDebugUserConfig();
    if (gDynamicDebugDatabase == NULL) {
        return;
    }

    // Create Module Opcodes for PEI modules and Update form
    CreateModuleOpcodesUpdateForm (
        DYNAMIC_DEBUG_PEI_TABLE(gDynamicDebugDatabase, FILE_GUID_PRINT_ERROR_LEVEL_TABLE),
        DYNAMIC_DEBUG_PEI_TABLE_ENTRIES(gDynamicDebugDatabase),
        (FILE_GUID_NAME_TABLE*)BuildToolGeneratedPeiModuleTable,
        gDynamicDebugDatabase->PeiTableOffset,
        &gPeiEndQuestionId,
        DD_CONFIG_PEI_ALL_FORM_ID,
        DD_CONFIG_PEI_ALL_FORM_LABEL_START,
        DD_CONFIG_PEI_ALL_FORM_LABEL_END,
        DD_CONFIG_PEI_USER_FORM_ID,
        DD_CONFIG_PEI_USER_FORM_LABEL_START,
        DD_CONFIG_PEI_USER_FORM_LABEL_END,
        gPeiModuleShowList,
        sizeof(gPeiModuleShowList)/sizeof(EFI_GUID));

    // Create Module Opcodes for DXE modules and Update form
    CreateModuleOpcodesUpdateForm (
        DYNAMIC_DEBUG_DXE_TABLE(gDynamicDebugDatabase, FILE_GUID_PRINT_ERROR_LEVEL_TABLE),
        DYNAMIC_DEBUG_DXE_TABLE_ENTRIES(gDynamicDebugDatabase),
        (FILE_GUID_NAME_TABLE*)BuildToolGeneratedDxeModuleTable,
        gDynamicDebugDatabase->DxeTableOffset,
        &gDxeEndQuestionId,
        DD_CONFIG_DXE_ALL_FORM_ID,
        DD_CONFIG_DXE_ALL_FORM_LABEL_START,
        DD_CONFIG_DXE_ALL_FORM_LABEL_END,
        DD_CONFIG_DXE_USER_FORM_ID,
        DD_CONFIG_DXE_USER_FORM_LABEL_START,
        DD_CONFIG_DXE_USER_FORM_LABEL_END,
        gDxeModuleShowList,
        sizeof(gDxeModuleShowList)/sizeof(EFI_GUID));

    DEBUG ((DEBUG_INFO,"%a Exiting..\n", __FUNCTION__));

    return;
}


/**
  This function is called by Setup browser to perform callback

  @param This             Points to the EFI_HII_CONFIG_ACCESS_PROTOCOL.
  @param Action           Specifies the type of action taken by the browser.
  @param QuestionId       A unique value which is sent to the original exporting driver
                          so that it can identify the type of data to expect.
  @param Type             The type of value for the question.
  @param Value            A pointer to the data being sent to the original exporting driver.
  @param ActionRequest    On return, points to the action requested by the callback function.

  
  @retval EFI_SUCCESS     The callback successfully handled the action.
  @retval EFI_UNSUPPORTED The action taken by the browser is not supported.
**/
EFI_STATUS 
DynamicDebugCallback(
  IN CONST  EFI_HII_CONFIG_ACCESS_PROTOCOL      *This,
  IN        EFI_BROWSER_ACTION                  Action,
  IN        EFI_QUESTION_ID                     KeyValue,
  IN        UINT8                               Type,
  IN        EFI_IFR_TYPE_VALUE                  *Value,
  OUT       EFI_BROWSER_ACTION_REQUEST          *ActionRequest
  )
{
    EFI_STATUS  Status = EFI_UNSUPPORTED;

    // Validate Key Value
    if ( ((KeyValue >= DD_PEI_START_QUESTION_ID) && (KeyValue <= gPeiEndQuestionId)) || \
            ((KeyValue >= DD_DXE_START_QUESTION_ID) && (KeyValue <= gDxeEndQuestionId))) {
        // Handle Load Defaults and Action changing 
        switch (Action) {
            case EFI_BROWSER_ACTION_CHANGING:
                if ( (Value->u32 >=MIN_ERROR_LEVEL_VALUE) && (Value->u32 <=MAX_ERROR_LEVEL_VALUE)) {
                    Status = EFI_SUCCESS;
                } else {
                    Status = EFI_INVALID_PARAMETER;
                }
                break;

            case EFI_BROWSER_ACTION_DEFAULT_STANDARD:
            case EFI_BROWSER_ACTION_DEFAULT_MANUFACTURING:
                Value->u32 = LOAD_DEFAULT_IDENTIFICATION_VALUE;
                Status = EFI_SUCCESS;
                break;
        } // switch
    } //if

    return Status;
}


/** 
  This function is the entry point. Registers callback on TSE event to update IFR data.

  @param  ImageHandle     The image handle.
  @param  SystemTable     The system table.

  @retval  EFI_SUCEESS    Setup page is loaded successfully.
  @return  Error          Return error status
**/
EFI_STATUS
EFIAPI
DynamicDebugSetupEntryPoint (
  IN  EFI_HANDLE        ImageHandle,
  IN  EFI_SYSTEM_TABLE  *SystemTable
  )
{
    EFI_STATUS      Status;
    VOID            *SetupRegistration;
    EFI_EVENT       SetupEnterEvent;

    InitAmiLib(ImageHandle, SystemTable);

    DEBUG ((DEBUG_INFO,"%a Entered..\n", __FUNCTION__));

    // Load setup page and update strings
    Status = LoadResources(ImageHandle, sizeof(gSetupCallBack) / sizeof(CALLBACK_INFO), gSetupCallBack, NULL);
    if (!EFI_ERROR(Status)) {
        RegisterProtocolCallback(
        &gAmiTseSetupEnterGuid, DynamicDebugInitDynamicMainFormContents,
        NULL, &SetupEnterEvent, &SetupRegistration
        );
    
        gDynamicDebugHiiHandle = gSetupCallBack[0].HiiHandle;
    }    

    DEBUG ((DEBUG_INFO,"%a Exiting..\n", __FUNCTION__));

    return Status;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**           5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093      **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
