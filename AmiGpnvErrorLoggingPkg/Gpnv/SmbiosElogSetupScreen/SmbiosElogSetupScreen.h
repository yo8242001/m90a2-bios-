//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************



/** @file SmbiosElogSetupScreen.h
    SmbiosElogSetupScreen Header file - function declarations, structures,
    constants

**/

#ifndef _SMBIOS_ELOG_SETUP_SCREEN_H_
#define _SMBIOS_ELOG_SETUP_SCREEN_H_

//---------------------------------------------------------------------------

#include "StatusCodes.h"

#include <Setup.h>
#include "EventLogsSetupPageStrTokens.h"
#include "Token.h"
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/HiiLib.h>
#include <Library/UefiLib.h>
#include <EventLogsAutoId.h>


#include <UefiHii.h>
#include <Protocol/HiiConfigAccess.h>
#include <Protocol/HiiString.h>
#include <Protocol/HiiDatabase.h>

#include <Protocol/SmbiosElogSupport.h>
#include <Protocol/GpnvRedirProtocol.h>
#include <Protocol/EventLogsSetupProtocols.h>
#include <Protocol/AmiSmbios.h>

//---------------------------------------------------------------------------

// Global declarations

#define BLANK L"                    "
#define ERROR_COLUMN_WIDTH          11
#define ERROR_CODE_COLUMN           19
#define ERROR_SEVERITY_COLUMN       31

#define MAX_ERRORS                  500
#define STRING_BUFFER_LENGTH        4000
#define MAX_TOKENS_TO_SAVE          0x9ff

/** @internal
    Efi error setup screen token lookup structure.
*/

typedef struct _EFI_ERROR_SETUP_SCREEN_TOKEN_LOOKUP {
    BOOLEAN                       IsDetail;
    STRING_REF                    Token;
    EFI_GPNV_ERROR_EVENT          Event;
    EFI_STATUS_CODE_TYPE          CodeType;
    EFI_STATUS_CODE_VALUE         Value;
} EFI_ERROR_SETUP_SCREEN_TOKEN_LOOKUP;

/** @internal
    Efi error setup screen instance structure.
*/

typedef struct _EFI_ERROR_MANAGER_INSTANCE {
    EFI_HII_HANDLE                        HiiHandle;
    EFI_HII_STRING_PROTOCOL               *HiiString;
    EFI_HII_DATABASE_PROTOCOL             *HiiDatabase;
    VOID                                  *SetupScreenBuffer;
    EFI_ERROR_SETUP_SCREEN_TOKEN_LOOKUP   SavedTokens[MAX_TOKENS_TO_SAVE];
    UINT32                                TokenCount;
} EFI_ERROR_SETUP_SCREEN_INSTANCE;

/** @internal
    Status code lookup table structure.
*/

typedef struct {
    UINT32                  Value;
    STRING_REF              Token;
} STATUS_CODE_LOOKUP_TABLE;

/** @internal
    Operation lookup table structure.
*/

typedef struct {
    UINT32                  Value;
    BOOLEAN                 IsCustomToken;
    STRING_REF              Token;
} OPERATION_LOOKUP_TABLE;

/**
    Entry point of the error screen setup driver.

    @param ImageHandle - Handle of binary image.
    @param SystemTable - System table pointer.

    @return EFI_STATUS
    @retval EFI_SUCCESS - Driver initialized successfully
    @retval EFI_LOAD_ERROR - Failed to Initialize or has been loaded
    @retval EFI_OUT_OF_RESOURCES - Could not allocate needed resources

**/

EFI_STATUS
EFIAPI
InstallErrorSetupScreen (
  IN EFI_HANDLE           ImageHandle,
  IN EFI_SYSTEM_TABLE     *SystemTable
);

/**
    Reads all error data from Generic Elog with Smbios type and
    updates the form set if necessary.

    @param VOID

    @return EFI_STATUS
    @retval EFI_SUCCESS

**/

EFI_STATUS
UpdateFormSetWithDataHub ( VOID );

/**
    Function called from the Error Screen Callback.  Will compare key and call
    appropriate function.

    @param This - Pointer to the instance of ConfigAccess Protocol
    @param Action - Action, that setup browser is performing
    @param KeyValue - A unique value which identifies control that caused 
                      callback.
    @param Type - Value type of setup control data
    @param Value - Pointer to setup control data
    @param ActionRequest - Pointer where to store requested action

    @return EFI_STATUS
    @retval EFI_SUCCESS

**/

EFI_STATUS
EFIAPI
ErrorScreenCallbackRoutine (
    IN CONST EFI_HII_CONFIG_ACCESS_PROTOCOL *This,
    IN EFI_BROWSER_ACTION Action,
    IN EFI_QUESTION_ID KeyValue,
    IN UINT8 Type,
    IN EFI_IFR_TYPE_VALUE *Value,
    OUT EFI_BROWSER_ACTION_REQUEST *ActionRequest
);

/**
    Search the input table for a matching value and return the token associated
    with that value.  Well formed tables will have the last value == 0 and will
    return a default token.

    @param Table - Pointer to first entry in an array of table entries.
    @param Value - Value to look up.
    @param Token - Token returned.

    @return EFI_STATUS 
    @retval EFI_SUCCESS - The function always returns success.

**/

EFI_STATUS
StatusCodeMatchString (
  IN  STATUS_CODE_LOOKUP_TABLE  *Table,
  IN  UINT32                    Value,
  OUT STRING_REF                *Token
);

/**
    Search the operation table for a matching value and return the token 
    and associated data. Well formed tables has the last value == 0 and 
    returns a default token. If token is not found in the table created for 
    EFI error codes, then search is done in OEM defined lookup table for 
    Error operations, only when OemSmbiosErrorLogging token is turned on.

    @param Value - Value to look up.
    @param IsCustom - Boolean to indicate if operation token is created 
                      specifically for the error.
    @param OperationToken - Operation Token returned.

    @return EFI_STATUS
    @retval EFI_SUCCESS - The function always returns success.

**/

EFI_STATUS
StatusCodeMatchOperation (
  IN  UINT32              Value,
  OUT STRING_REF          *OperationToken
);

/**
    Builds error detail to be displayed in Error Manager page.

    @param EventPtr - Pointer to Smbios Event Header.
    @param ExtendedData - This is the extended data for the event. 
    @param CodeType - EFI Status Code Type.
    @param Value - EFI Status Code Value.
    @param Token - Returned token representing the error description message.

    @return EFI_STATUS
    @retval EFI_SUCCESS - The function completed successfully.

**/

EFI_STATUS
BuildErrorDetails (
  IN EFI_GPNV_ERROR_EVENT        *EventPtr,
  IN UINT8                       *ExtendedData,
  IN EFI_STATUS_CODE_TYPE        CodeType,
  IN EFI_STATUS_CODE_VALUE       Value,
  OUT STRING_REF                 *Token
);

/**
    Builds error description to be displayed in the help field of Error
    Setup Screen page.

    @param EventPtr - Pointer to Smbios Event Header.
    @param ExtendedData - This is the extended data for the event. 
    @param CodeType - EFI Status Code Type.
    @param Value - EFI Status Code Value.
    @param Token - Returned token representing the error description message.

    @return EFI_STATUS
    @retval EFI_SUCCESS - The function completed successfully.
    @retval EFI_NOT_FOUND - Should not be viewed as an error.

**/

EFI_STATUS
BuildErrorDescription (
  IN EFI_GPNV_ERROR_EVENT        *EventPtr,
  IN UINT8                       *ExtendedData,
  IN EFI_STATUS_CODE_TYPE        CodeType,
  IN EFI_STATUS_CODE_VALUE       Value,
  OUT STRING_REF                 *Token
);


EFI_STRING 
GpnvHiiGetString( 
   IN  EFI_HII_HANDLE             HiiHandle,
   IN  EFI_STRING_ID              StringId, 
   IN  CHAR8                      *Language
);
#endif


