//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file KeyboardLayoutsCallback.c
    Loads the currently installed Keyboard Layouts, and sets
    the setup strings to their description. In addition, the
    presence array is filled out so that unnecessary options
    are not shown in setup.
**/

#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Protocol/HiiDatabase.h>
#include <Protocol/HiiConfigAccess.h>
#include <Library/HiiLib.h>
#include <Library/AmiSetupLibrary.h>
#include <AutoId.h>
#include <Token.h>
#include <Setup.h>
#include <AmiDxeLib.h>


#if 0
// Not defined in the EDKII, but referenced in the UEFI 2.3.x specification
typedef struct {
//    CHAR16 Language[3];
    CHAR16 Space;
//    CHAR16 *DescriptionString;
} EFI_DESCRIPTION_STRING;

/**
 * Structure defined in the UEFI Specification but not defined in the EDKII files.
 * This structure is
 */
typedef struct {
  UINT16                  DescriptionCount;     //< The number of description strings
  EFI_DESCRIPTION_STRING  DescriptionString[1]; //< An array of language-specific description strings (null seperated)
} EFI_DESCRIPTION_STRING_BUNDLE;
#endif

// The block below is intended to include the international character glyphs into the BIOS
//  by creating a refernce to each string so that StrGather will see that the string is referenced
//  and include the Glyphs for the strings
#if 0
STRING_TOKEN(STR_ENGLISH_CHARS)
STRING_TOKEN(STR_DANISH_CHARS)
STRING_TOKEN(STR_GERMAN_CHARS)
STRING_TOKEN(STR_SPANISH_CHARS)
STRING_TOKEN(STR_FINNISH_CHARS)
STRING_TOKEN(STR_FRENCH_CHARS)
STRING_TOKEN(STR_ITALIAN_CHARS)
STRING_TOKEN(STR_DUTCH_CHARS)
STRING_TOKEN(STR_BRAZILIAN_CHARS)
STRING_TOKEN(STR_RUSSIAN_CHARS)
STRING_TOKEN(STR_SWEDISH_CHARS)
STRING_TOKEN(STR_NORWEGIAN_CHARS)
STRING_TOKEN(STR_JAPANESE_CHARS)
#endif

/// List of string token references to the keyboard layouts strings. These string tokens will be filled with the human readable name of a keyboard layout, as retrieved from the HiiDatabase.
static EFI_STRING_ID KeyboardLayoutDescriptionToken[] =
{
    STRING_TOKEN(STR_KEYBOARD_0),
    STRING_TOKEN(STR_KEYBOARD_1),
    STRING_TOKEN(STR_KEYBOARD_2),
    STRING_TOKEN(STR_KEYBOARD_3),
    STRING_TOKEN(STR_KEYBOARD_4),
    STRING_TOKEN(STR_KEYBOARD_5),
    STRING_TOKEN(STR_KEYBOARD_6),
    STRING_TOKEN(STR_KEYBOARD_7),
    STRING_TOKEN(STR_KEYBOARD_8),
    STRING_TOKEN(STR_KEYBOARD_9),
    STRING_TOKEN(STR_KEYBOARD_10),
    STRING_TOKEN(STR_KEYBOARD_11),
    STRING_TOKEN(STR_KEYBOARD_12),
    STRING_TOKEN(STR_KEYBOARD_13),
    STRING_TOKEN(STR_KEYBOARD_14),
    STRING_TOKEN(STR_KEYBOARD_15),
    STRING_TOKEN(STR_KEYBOARD_16),
    STRING_TOKEN(STR_KEYBOARD_17),
    STRING_TOKEN(STR_KEYBOARD_18),
    STRING_TOKEN(STR_KEYBOARD_19)
};

static EFI_GUID *mKeyboardLayoutGuidBuffer = NULL;

/**
 This function parses the Descriptor String Bundle and pulishes the strings to 
 the Setup Hii String Database
 
 This function uses the Descriptor Bundle to detemine the varied languages and 
 strings associated with each language.  It then publishes the associated string 
 for each defined language to the appropriate setup string in Setup's HiiDatabase
 
 @param HiiHandle pointer to the HiiHandle which is being populated
 @param DescriptorStringBundle A pointer to list of Strings that define a language and descriptor for this keyboard layout
 @param Index An index into an array of Setup String tokens that defines the current String being updated for the current keyboard layout
 
 @return VOID
 */
VOID InstallDescriptorString(
            EFI_HII_HANDLE HiiHandle, 
            EFI_DESCRIPTION_STRING_BUNDLE *DescriptorStringBundle, 
            UINTN Index)
{
    UINTN Idx;
    UINTN NumStrings;
    CHAR8 Language[20];
    CHAR16 String[40];
    CHAR16 *StrPtr;
    CHAR8 *LangPtr;
    CHAR16 *CurrentPosition;
    

    // get count of strings  and loop through them
    NumStrings = DescriptorStringBundle->DescriptionCount;
    
    CurrentPosition = (CHAR16*)(&DescriptorStringBundle->DescriptionString);
    for (Idx = 0; Idx < NumStrings; Idx++)
    {
        // parse the strings to get the language string and the Descriptor String
        LangPtr = Language;
        // Get the language as an ASCII string
        while ((*CurrentPosition) != L';')
        {
            *LangPtr = (CHAR8) *CurrentPosition;
            LangPtr++;
            CurrentPosition++;
        }
        *LangPtr = 0;
        
        // Now get the descriptor String
        // Skip over the ';' and space.  This now points to the NULL Terminated Descriptor String
        //  for this Language.  Publish it and then advance the pointer to the next language
        CurrentPosition += 2;
        StrPtr = String;
        while (*CurrentPosition != 0)
        {
            *StrPtr = *CurrentPosition;
            CurrentPosition++;
            StrPtr++;
        }
        
        // Go to the next character past the NULL that marks the end of the current Descriptor String
        // in the bundle.
        *StrPtr = *CurrentPosition;
        CurrentPosition++;

        HiiSetString(HiiHandle, KeyboardLayoutDescriptionToken[Index], String, Language);
        
    }
}


/**
    Loads the keyboard layouts from the HII Database and sets
    the setup strings to the layout's description.

    @param HiiHandle pointer to the HiiHandle which is being populated
    @param Class the class of the setup page which is being populated

    @retval EFI_SUCCSES Completed the initialzation of the strings.
**/
static EFI_STATUS InitKeyboardStrings(EFI_HII_HANDLE HiiHandle)
{
    EFI_STATUS Status;
    EFI_GUID HiiDatabaseGuid = EFI_HII_DATABASE_PROTOCOL_GUID;
    EFI_HII_DATABASE_PROTOCOL *HiiDatabase = NULL;
    UINT16 KeyboardBufferLength = sizeof(EFI_HII_KEYBOARD_LAYOUT);
    UINT16 KeyboardLength = sizeof(EFI_HII_KEYBOARD_LAYOUT);
    EFI_HII_KEYBOARD_LAYOUT *Keyboard = NULL;
    UINT16 LayoutGuidBufferLength = sizeof(EFI_GUID);
    UINTN numGuids = 0;
    UINTN i = 0;
    BOOLEAN mKeyboardsPresent[MAX_KEYBOARD_LAYOUTS];
    EFI_GUID SetupGuid = SETUP_GUID;
    UINT32 Attributes = EFI_VARIABLE_NON_VOLATILE |
                        EFI_VARIABLE_BOOTSERVICE_ACCESS |
                        EFI_VARIABLE_RUNTIME_ACCESS;

    // No keyboard layouts are present in the system by default
    gBS->SetMem(mKeyboardsPresent, sizeof(BOOLEAN)*MAX_KEYBOARD_LAYOUTS, 0);

    Status = gBS->LocateProtocol(&HiiDatabaseGuid, NULL, (VOID**)&HiiDatabase);
    if (!EFI_ERROR(Status))
    {
        // Allocate some space for some GUIDs
        Status = gBS->AllocatePool(EfiBootServicesData, LayoutGuidBufferLength, (VOID**)&mKeyboardLayoutGuidBuffer);
        if (!EFI_ERROR(Status)) {
            Status = HiiDatabase->FindKeyboardLayouts(HiiDatabase, &LayoutGuidBufferLength, mKeyboardLayoutGuidBuffer);
            if (Status == EFI_BUFFER_TOO_SMALL)
            {
                // We need space for more GUIDs, reallocate the buffer and try again
                gBS->FreePool(mKeyboardLayoutGuidBuffer);
                Status = gBS->AllocatePool(EfiBootServicesData, LayoutGuidBufferLength, (VOID**)&mKeyboardLayoutGuidBuffer);
                if (!EFI_ERROR(Status))
                    Status = HiiDatabase->FindKeyboardLayouts(HiiDatabase, &LayoutGuidBufferLength, mKeyboardLayoutGuidBuffer);
                else
                    return EFI_SUCCESS;
            }
            if (!EFI_ERROR(Status))
            {
                // Got a list of EFI_HII_KEYBOARD_LAYOUT GUIDs
                numGuids = LayoutGuidBufferLength/sizeof(EFI_GUID);
                // Allocate some space for the EFI_HII_KEYBOARD_LAYOUT
                Status = gBS->AllocatePool(EfiBootServicesData, KeyboardBufferLength, (VOID**)&Keyboard);
                if (!EFI_ERROR(Status))
                {
                    EFI_DESCRIPTION_STRING_BUNDLE *DescriptionStringBundle;

                    for (i = 0; i < numGuids && i < MAX_KEYBOARD_LAYOUTS; i++)
                    {
                        KeyboardLength = KeyboardBufferLength;      // reset the length to the length of the buffer
                        DescriptionStringBundle = NULL;
                        Status = HiiDatabase->GetKeyboardLayout(HiiDatabase, &(mKeyboardLayoutGuidBuffer[i]), &KeyboardLength, Keyboard);
                        if (Status == EFI_BUFFER_TOO_SMALL)
                        {
                            // This layout needs more space, reallocate the buffer and try again.
                            gBS->FreePool(Keyboard);
                            KeyboardBufferLength = KeyboardLength;  // save the size of the buffer that is needed
                            Status = gBS->AllocatePool(EfiBootServicesData, KeyboardBufferLength, (VOID**)&Keyboard);
                            if (!EFI_ERROR(Status))
                                Status = HiiDatabase->GetKeyboardLayout(HiiDatabase, &(mKeyboardLayoutGuidBuffer[i]), &KeyboardLength, Keyboard);
                            else
                                return EFI_SUCCESS;
                        }
                        if (!EFI_ERROR(Status))
                        {
                            // Successfully retrieved an EFI_HII_KEYBOARD_LAYOUT
                            mKeyboardsPresent[i] = TRUE;
                            DescriptionStringBundle = (EFI_DESCRIPTION_STRING_BUNDLE*)((UINT8*)Keyboard + Keyboard->LayoutDescriptorStringOffset);
                            if (DescriptionStringBundle != NULL)
                            {
                                // install all string descriptors for this Layout.
                                InstallDescriptorString(HiiHandle, DescriptionStringBundle, i);
                            }
                        }
                    }
                    gBS->FreePool(Keyboard);
                }
                // Save the keyboard layout presence array
                Status = gRT->SetVariable(L"KeyboardsPresent", &SetupGuid, Attributes, sizeof(mKeyboardsPresent), &mKeyboardsPresent);
                if(EFI_ERROR(Status))
                    DEBUG((-1, "Could not set the KeyboardsPresent NVRAM variable: %r\n", Status));
            }
        }
    }
    return EFI_SUCCESS;
}


/**
    Callback that is executed when the keyboard layout setup question
    is changed inside of setup

    @param CallbackValues

    @retval EFI_SUCCESS The keyboard layout was changed, or this is not a EFI_BROWSER_ACTION_CHANGED or EFI_BROWSER_ACTION_FORM_CLOSE callback.
    @retval EFI_NOT_FOUND The HiiDatabase protocol was not found
    @retval EFI_NOT_FOUND The KeyboardLayout attempting to be set was not found in the HiiDatabase
**/
static EFI_STATUS KeyBoardSetupQuestionChangedCallback(AMI_HII_CALLBACK_PARAMETERS *CallbackValues)
{
    EFI_STATUS Status = EFI_SUCCESS;
    EFI_HII_DATABASE_PROTOCOL *HiiDatabase = NULL;
    EFI_GUID HiiDatabaseGuid = EFI_HII_DATABASE_PROTOCOL_GUID;
    SETUP_DATA SetupData;
    EFI_GUID SetupGuid = SETUP_GUID;
    UINTN BufferSize = sizeof(SETUP_DATA);
    BOOLEAN RequestStatus = TRUE;

    if(CallbackValues->Action == EFI_BROWSER_ACTION_CHANGED ||
       CallbackValues->Action == EFI_BROWSER_ACTION_FORM_CLOSE )
    {
        Status = gBS->LocateProtocol(&HiiDatabaseGuid, NULL, (VOID**)&HiiDatabase);
        if (!EFI_ERROR(Status))
        {
            RequestStatus = HiiGetBrowserData(&SetupGuid, L"Setup", BufferSize, (UINT8*)&SetupData);
            if (RequestStatus == TRUE)
            {
                Status = HiiDatabase->SetKeyboardLayout(HiiDatabase, &(mKeyboardLayoutGuidBuffer[SetupData.KeyboardSelection]));
                ASSERT_EFI_ERROR(Status);
            }
        }
    }
    return Status;
}

/**
 * Initialization function executed from the Setup eModule. This function is only used to register the StringInitialization
 * and the Callback on changing of the setup question.
**/
VOID KeyboardCallbackInitializers(VOID)
{
    EFI_STATUS Status;
    Status = AmiSetupRegisterStringInitializer(InitKeyboardStrings);
    if(EFI_ERROR(Status))
        DEBUG((-1, "Error Registering KeyboardLayout string initializer\n"));

    Status = AmiSetupRegisterCallbackHandler(NOTIFY_KEYBOARD_CHANGE_KEY, KeyBoardSetupQuestionChangedCallback);
    if(EFI_ERROR(Status))
        DEBUG((-1, "Error Registering KeyboardLayout Callback\n"));
}
