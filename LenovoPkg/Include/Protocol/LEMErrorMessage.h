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
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

#ifndef  _LEM_ERROR_MESSAGE_H
#define  _LEM_ERROR_MESSAGE_H

#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <GenericVar.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------

#ifndef	Lenovo_SUPPORT
#define	Lenovo_SUPPORT 1
#endif

#define SETUP_GUID { 0xEC87D643, 0xEBA4, 0x4BB5, 0xA1, 0xE5, 0x3F, 0x3E, 0x36, 0xB2, 0x0D, 0xA9 }

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
#define EFI_ERROR_MESSAGE_PROTOCOL_GUID \
    {0xfe064c6c, 0x5394, 0x4971, 0xaa, 0xa0, 0x8, 0xa4, 0x97, 0x6e, 0x18, 0xfd}

#define LENOVO_POSTF2HOTKEY_AND_CORRECTPASS_CLEAR0199ERROR_GUID \
{ 0x82373ad6, 0x4d4e, 0x4b10, 0xa9, 0x31, 0x49, 0x6a, 0x61, 0x3c, 0x93, 0x42}

#define EFI_ERROR_STRING_TABLE_PROTOCOL_GUID \
    {0x91e8b986, 0xffca, 0x4b66, 0xb2, 0x4b, 0xbc, 0x28, 0x7c, 0x4d, 0xd8, 0x72}

#pragma pack(1)

//Fatal: When this level of error occurs, the booting process stopped. User could only
// press key 'F1' to enter BIOS Setup to clear this error. The design that press 'F2' to
// bypass thie error or boot following error boot sequence without key pressed is not
// allowed. For this level of error, only the help message 'Press F1 to enter Setup'
// should be displayed.

//Serious: When this level of error occurs, the booting process stopped. User could
// either press key 'F1' to enter BIOS Setup. or press key 'F2' to bypass this error and
// boot following Primary Boot Sequence. The booting process won't go on until user
// press key for a selection. For this level of error, the help message 'Press F1 to enter
// Setup, F1 to resume' should be displayed at the bottom of the screen.

//Minor: When this level of error occurs, user could either press key 'F1' to enter
// BIOS Setup, or press key 'F2' to bypass this error and boot following Primary Boot
// Sequcnce. If no key is pressed for a selection, the system will boot following Error
// Boot Sequence after 3 seconds. A booting indication 'Error Boot Sequence will be
// taken if no selection is made.' should be displayed at the end of all POST Error
// Message. For this level of error, the help message 'Press F1 to enter Setup, F2 to
// resume' should be displayed at the bottom of the screen.

//Note: No matter which level of POST Error occurs, the system will always boot
// following Manufacturing Boot Sequence if either Machine Type or Serial Number is
// 'INVALID', and the booting process should never be stopped. A booting indication
// 'Manufacturing Boot Sequence will be taken if no selection is made.' should be
// displayed at the end of all POST Error Messages.

typedef enum {
    FatalLevel = 1,
    SeriousLevel,
    MinorLevel,
    PostErrorMaxLevel = 0xff
}POST_ERROR_LEVEL;

typedef struct {
    UINT8   FataErrorCount;
    UINT8   SeriousErrorCount;
    UINT8   MinorErrorCount;
} POST_ERROR_COUNT;

typedef struct{
    UINT16              ErrorNumber;
    STRING_REF          ErrorStringToken;
    POST_ERROR_LEVEL    ErrorLevel;
    BOOLEAN             DisplayMessage;
    BOOLEAN             InfiniteLoop;
    BOOLEAN             ErrorOccured;
    BOOLEAN             ErrorPresence;
    //beep 4 times and each beep¡¯s duration is 1s
    //display this error message on screen over 5s
    BOOLEAN             BeepAndDelay;
} ERROR_STRING_TABLE;

typedef struct _EFI_ERROR_MESSAGE_PROTOCOL EFI_ERROR_MESSAGE_PROTOCOL;
typedef struct _LENOVO_POST_F2HOTKEY_CORRECTPASS_CLEAR0199ERROR_PROTOCOL LENOVO_POST_F2HOTKEY_CORRECTPASS_CLEAR0199ERROR_PROTOCOL;
typedef struct _LENOVO_ERROR_STRING_TABLE_PROTOCOL LENOVO_ERROR_STRING_TABLE_PROTOCOL;

typedef struct {
    UINT16              ErrorNumber;
    CHAR16              *ErrorString;
    POST_ERROR_LEVEL    ErrorLevel;
    BOOLEAN             DisplayMessage;
    BOOLEAN             InfiniteLoop;
    BOOLEAN             BeepAndDelay;
    VOID                *NextError;
} SYSTEM_ERROR_MESSAGE;

struct _EFI_ERROR_MESSAGE_PROTOCOL {
    SYSTEM_ERROR_MESSAGE            *ErrorMessageHeader;
};

/**
Lenovo Desktop POST Error Specification.docx
0199 - System Security - Security password retry count
exceeded on last boot

When this error occurs, if user choses "F2 to resume" and inputs the correct
password in the POST, then this error should be cleared at next boot.
 **/
typedef EFI_STATUS (*LENOVO_CLEAR_POST_ERROR_0199)();
typedef EFI_STATUS (*LENOVO_POST_F2_HOTKEY_PRESSED)();
typedef EFI_STATUS (*LENOVO_CORRECT_PASSWORD_INPUT)();

struct _LENOVO_POST_F2HOTKEY_CORRECTPASS_CLEAR0199ERROR_PROTOCOL {
    LENOVO_CLEAR_POST_ERROR_0199                LEMClearPostError0199;
    LENOVO_POST_F2_HOTKEY_PRESSED               LEMPostF2HotKeyPressed;
    LENOVO_CORRECT_PASSWORD_INPUT               LEMCorrectPasswordInput;
};

typedef VOID (*LEM_GET_SET_ERRORLEVEL_FROM_TABLE)(
        IN UINT16 ErrorNumber,
        IN BOOLEAN GetOrSet,                //TRUE for Get  ;FALSE for Set
        IN OUT POST_ERROR_LEVEL *ErrorLevel
    );

typedef VOID (*LEM_GET_SET_ERRORPRESENCE_FROM_TABLE)(
        IN UINT16 ErrorNumber,
        IN BOOLEAN GetOrSet,                //TRUE for Get  ;FALSE for Set
        IN OUT BOOLEAN *TrueOrFalse
    );

//ERROR_STRING_TABLE mErrorStringTable[]
struct _LENOVO_ERROR_STRING_TABLE_PROTOCOL {
    LEM_GET_SET_ERRORLEVEL_FROM_TABLE             GetSetErrorLevelInErrorTable;
    LEM_GET_SET_ERRORPRESENCE_FROM_TABLE          GetSetErrorPresenceInErrorTable;
};
#pragma pack()

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_POST_ERROR_MESSAGE) (
);

VOID
GetSetMatchedErrorLevelFromTable(
    IN UINT16 ErrorNumber,
    IN BOOLEAN GetOrSet,
    IN OUT POST_ERROR_LEVEL *ErrorLevel
);

VOID
GetSetMatchedErrorPresenceFromTable(
    IN UINT16 ErrorNumber,
    IN BOOLEAN GetOrSet,
    IN OUT BOOLEAN *TrueOrFalse
);

//External Function ....
VOID AddErrorMessageToList(UINT16 StringNumber, POST_ERROR_LEVEL ErrorLevel, CHAR16  *ErrorString);
//VOID CheckCPUMicrocodeError(IN UINT16 ErrorNumber);
//VOID CheckMachineTypeAndSerialNumber(IN UINT16 ErrorNumber);
//VOID CheckKBDiskError(IN UINT16 ErrorNumber);
//VOID CheckCpuFanFail(IN UINT16 ErrorNumber);
//VOID CheckSystemFanfail(IN UINT16 ErrorNumber);
//VOID CheckSystemFan2fail(IN UINT16 ErrorNumber);
//VOID CheckPowerFanfail(IN UINT16 ErrorNumber);
//VOID CheckMemoryConfigurationChanged(IN UINT16 ErrorNumber);
//VOID CheckBootOptionError(IN UINT16 ErrorNumber);
//VOID CheckATAConfigChangeError(IN UINT16 ErrorNumber);
//VOID CheckChassisIntrusionDetect(IN UINT16 ErrorNumber);
//VOID CheckSecurityPasswordError(IN UINT16 ErrorNumber);
//VOID CheckUnauthorBIOSUpdatedError(IN UINT16 ErrorNumber);
//VOID CheckUnauthorSecDataChangedError(IN UINT16 ErrorNumber);
//VOID CheckSetupDataChecksumError(IN UINT16 ErrorNumber);

//VOID CheckPostStuckKeyError(IN UINT16 ErrorNumber); 
VOID CheckFingerPrintError(IN UINT16 ErrorNumber);
VOID CheckAssetIdStatusError(IN UINT16 ErrorNumber);
VOID CheckInvalidSecurityBlockError(IN UINT16 ErrorNumber);
VOID CheckInvalidMailBoxError(IN UINT16 ErrorNumber);

//LEM_D2010111_TPM >>
//Add TPM Error Function >>>>
#if ((TCG_SUPPORT || LEN_TCG_SUPPORT) && Lenovo_SUPPORT) 
//VOID checkTPMPostErr(IN UINT16 ErrorNumber);
//VOID checkTPMPresent(IN UINT16 ErrorNumber);
#endif
//LEM_D2010111_TPM <<

//VOID CheckWLNFail(IN UINT16 ErrorNumber);

//Add Event Log Function >>>>
//#if (ErrorLogSubFunction_SUPPORT && Lenovo_SUPPORT) 
VOID AddOtherErrorLogs(IN UINT16 ErrorNumber);
VOID LenovoELogStatusCodeReportWorker (IN UINT8 ErrorNumber);
//#endif
//<<<< Add Event Log Function

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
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
