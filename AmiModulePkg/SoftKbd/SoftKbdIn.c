//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SoftKbdIn.c
    SoftKeyboard SimpleTextIn, SimpleTextinEx and AmiKey protocol function.

**/

//---------------------------------------------------------------------------

#include "SoftKbd.h"

//---------------------------------------------------------------------------

static UINT8 code_table[59] = { // Lower case keys
0, 0, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', 8,
9, 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', 13,
0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'','`', 
0,'\\','z','x','c','v','b','n','m',',','.','/',0,
'*', 0, ' ', 0};

static UINT8 Code_Table[59] = { // Upper case keys
0, 0, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', 8,
9, 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', 13,
0, 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~', 
0, '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0,
'*', 0, ' ',0};

static UINT8 ScancodeToEfi_table[59] = { // EFI keys (UEFI Spec 2.1, Ch.28.4, Pg.1325)
0, EfiKeyEsc, EfiKeyE1, EfiKeyE2, EfiKeyE3,EfiKeyE4, EfiKeyE5, EfiKeyE6,
EfiKeyE7, EfiKeyE8, EfiKeyE9, EfiKeyE10, EfiKeyE11, EfiKeyE12, EfiKeyBackSpace,
EfiKeyTab, EfiKeyD1, EfiKeyD2, EfiKeyD3, EfiKeyD4, EfiKeyD5, EfiKeyD6, EfiKeyD7,
EfiKeyD8, EfiKeyD9, EfiKeyD10, EfiKeyD11, EfiKeyD12, EfiKeyEnter,
EfiKeyCapsLock, EfiKeyC1, EfiKeyC2, EfiKeyC3, EfiKeyC4, EfiKeyC5, EfiKeyC6, EfiKeyC7,
EfiKeyC8, EfiKeyC9, EfiKeyC10, EfiKeyC11, EfiKeyE0,
EfiKeyLShift, EfiKeyD13, EfiKeyB1, EfiKeyB2, EfiKeyB3, EfiKeyB4, EfiKeyB5, EfiKeyB6, 
EfiKeyB7, EfiKeyB8, EfiKeyB9, EfiKeyB10, EfiKeyRshift,
0, 0, EfiKeySpaceBar, 0};

static UINT8 KeyPad_Table[] = {
    '7','8','9','-','4','5','6','+','1','2','3','0','.'
};

static UINT8 KeyPadEfiCode_Table[] = {
    EfiKeySeven, EfiKeyEight, EfiKeyNine, EfiKeyMinus,
    EfiKeyFour, EfiKeyFive, EfiKeySix, EfiKeyPlus,
    EfiKeyOne, EfiKeyTwo, EfiKeyThree,
    EfiKeyZero, EfiKeyPeriod
};

EFI_EXTKEY ScanCode_Table[] = {
        {0x3B, EFI_SCAN_F1, EfiKeyF1},
        {0x3C, EFI_SCAN_F2, EfiKeyF2},
        {0x3D, EFI_SCAN_F3, EfiKeyF3},
        {0x3E, EFI_SCAN_F4, EfiKeyF4},
        {0x3F, EFI_SCAN_F5, EfiKeyF5},
        {0x40, EFI_SCAN_F6, EfiKeyF6},
        {0x41, EFI_SCAN_F7, EfiKeyF7},
        {0x42, EFI_SCAN_F8, EfiKeyF8},
        {0x43, EFI_SCAN_F9, EfiKeyF9},
        {0x44, EFI_SCAN_F10, EfiKeyF10},
        {0x57, EFI_SCAN_F11, EfiKeyF11},
        {0x58, EFI_SCAN_F12, EfiKeyF12},
        {0x47, EFI_SCAN_HOME, EfiKeyHome},
        {0x48, EFI_SCAN_UP, EfiKeyUpArrow},
        {0x49, EFI_SCAN_PGUP, EfiKeyPgUp},
        {0x4B, EFI_SCAN_LEFT, EfiKeyLeftArrow},
        {0x4D, EFI_SCAN_RIGHT, EfiKeyRightArrow},
        {0x4F, EFI_SCAN_END, EfiKeyEnd},
        {0x50, EFI_SCAN_DN, EfiKeyDownArrow},
        {0x51, EFI_SCAN_PGDN, EfiKeyPgDn},
        {0x52, EFI_SCAN_INS, EfiKeyIns},
        {0x53, EFI_SCAN_DEL, EfiKeyDel},
        {0x01, EFI_SCAN_ESC, EfiKeyEsc},
        {0xFF, 0xFF, 0xFF}  // End of table
};

#define     KEY_POLLING_INTERVAL    500000
#ifndef KEY_STATE_EXPOSED
#define KEY_STATE_EXPOSED   0x40
#endif
//
EFI_GUID gEfiSimpleTextInExProtocolGuid = EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL_GUID;
//
typedef struct _KEY_WAITING_RECORD{
  DLINK                                         Link;
  EFI_KEY_DATA                                  Context;
  EFI_KEY_NOTIFY_FUNCTION                       Callback;
  BOOLEAN                                       CallbackStatus;
  EFI_HANDLE                                    NotifyEvent;
  EFI_KEY_DATA                                  KeyPressed;
} KEY_WAITING_RECORD;

DLIST                               mSoftKbdData;
KEY_WAITING_RECORD                  *mSoftKbdRecord;
EFI_EVENT                           SoftKeyEvent;

SOFTKEYBOARD                        gSoftKbd;
//static EFI_GUID                     gAmiMultiLangSupportGuid = AMI_MULTI_LANG_SUPPORT_PROTOCOL_GUID;
AMI_MULTI_LANG_SUPPORT_PROTOCOL     *gPs2MultiLangSupportProtocol=NULL;
#if BITLOCKER_SOFTKBD_SUPPORT
static  BOOLEAN                     SoftKbdInInstalled=FALSE;
#endif

/**@internal
    Installs SimpleText, SimpleTextinEx and AMIKeycode protocol for
    SoftKeyboard. 

    @param ImageHandle 
    @param SystemTable 

    @retval EFI_SUCCESS  SimpleText, SimpleTextinEx and AMIKeycode protocols
                         are installed for SoftKeyboard.
    @endinternal
**/
EFI_STATUS	
InstallSimpleTextIn (
    IN VOID                 *SoftKbdPrivate,
    IN EFI_SYSTEM_TABLE     *SystemTable )
{

    SOFTKEYBOARD* SoftKbd = &gSoftKbd;
    EFI_STATUS Status;
#if BITLOCKER_SOFTKBD_SUPPORT
    if(SoftKbdInInstalled) {
        return EFI_SUCCESS;
    }

    SoftKbdInInstalled=TRUE;
#endif    
    SoftKbd->SoftKbdPrivate=SoftKbdPrivate;
    //
    // Initialize SOFTKEYBOARD interface functions
    //
    (SoftKbd->iSimpleIn).Reset = SoftKbdReset;
    (SoftKbd->iSimpleIn).ReadKeyStroke = SoftKbdReadKey;

    (SoftKbd->iSimpleInEx).Reset = SoftKbdResetEx;
    (SoftKbd->iSimpleInEx).ReadKeyStrokeEx = SoftKbdReadKeyEx;
    (SoftKbd->iSimpleInEx).SetState = SetState;
    (SoftKbd->iSimpleInEx).RegisterKeyNotify = RegisterKeyNotify;
    (SoftKbd->iSimpleInEx).UnregisterKeyNotify = UnRegisterKeyNotify;

    (SoftKbd->iKeycodeInEx).Reset = SoftKbdResetEx;
    (SoftKbd->iKeycodeInEx).ReadEfikey = SoftKbdReadEfiKeyEx;
    (SoftKbd->iKeycodeInEx).SetState = SetState;
    (SoftKbd->iKeycodeInEx).RegisterKeyNotify = RegisterKeyNotify;
    (SoftKbd->iKeycodeInEx).UnregisterKeyNotify = UnRegisterKeyNotify;

    SoftKbd->SoftKbdKeyData.KeyState.KeyToggleState |= TOGGLE_STATE_VALID;
    SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState = SHIFT_STATE_VALID;

    pBS->CreateEvent(
        EVT_NOTIFY_WAIT,
        TPL_NOTIFY, 
        OnWaitingOnSoftKey,
        SoftKbd,
        &SoftKbd->iSimpleIn.WaitForKey);

    pBS->CreateEvent(
        EVT_NOTIFY_WAIT,
        TPL_NOTIFY, 
        OnWaitingOnSoftKey,
        SoftKbd,
        &SoftKbd->iSimpleInEx.WaitForKeyEx);

    pBS->CreateEvent(
        EVT_NOTIFY_WAIT,
        TPL_NOTIFY, 
        OnWaitingOnSoftKey,
        SoftKbd,
        &SoftKbd->iKeycodeInEx.WaitForKeyEx);

    DListInit(&mSoftKbdData);

    //
    // Install protocol interfaces for the SOFTKEYBOARD device.
    //
    SoftKbd->SoftKeyHandle=NULL;

    Status = pBS->InstallMultipleProtocolInterfaces (
        &SoftKbd->SoftKeyHandle,
        &gEfiSimpleTextInProtocolGuid, &SoftKbd->iSimpleIn,
        &gEfiSimpleTextInExProtocolGuid, &SoftKbd->iSimpleInEx,
        &gAmiEfiKeycodeProtocolGuid, &SoftKbd->iKeycodeInEx,
        NULL
    );

    if (EFI_ERROR(Status)) {
        pBS->CloseEvent(SoftKbd->iSimpleIn.WaitForKey);
        pBS->CloseEvent(SoftKbd->iSimpleInEx.WaitForKeyEx);
        pBS->CloseEvent(SoftKbd->iKeycodeInEx.WaitForKeyEx);
    }

    if (!(EFI_ERROR(Status))) {
        //
        // Notify other drivers that SimpletextIn installed.
        //
        pBS->ConnectController(SoftKbd->SoftKeyHandle,NULL,NULL,TRUE);	

        //
        // Initialize SOFTKEYBOARD device
        //
        InitSoftKbdBuffer();
    }

    return Status;
}

/**@internal
    UnInstall the SimpleTextin, SimpleTextinEx and AmiKeycode
    Protocol for the SoftKeyboard.

    @param      Event
    @param      Context

    @retval EFI_STATUS status of the operation
      
   @endinternal
**/

VOID UnInstallSimpleTextIn(
    IN EFI_EVENT Event, 
    IN VOID *Context )
{
    SOFTKEYBOARD* SoftKbd = &gSoftKbd;
    EFI_STATUS Status;

    //
    // Notify other drivers that SimpletextIn Uninstalled.
    //
    pBS->DisconnectController(SoftKbd->SoftKeyHandle,NULL,NULL);	

    //
    // Uninstall protocol interfaces from the SOFTKEYBOARD device.
    //
    Status = pBS->UninstallMultipleProtocolInterfaces (
        SoftKbd->SoftKeyHandle,
        &gEfiSimpleTextInProtocolGuid, &SoftKbd->iSimpleIn,
        &gEfiSimpleTextInExProtocolGuid, &SoftKbd->iSimpleInEx,
        &gAmiEfiKeycodeProtocolGuid, &SoftKbd->iKeycodeInEx,
        NULL
    );

    if (EFI_ERROR(Status)) {
        return ;
    }

    //
    // Kill wait event
    //
    pBS->CloseEvent(SoftKbd->iSimpleIn.WaitForKey);
    pBS->CloseEvent(SoftKbd->iSimpleInEx.WaitForKeyEx);
    pBS->CloseEvent(SoftKbd->iKeycodeInEx.WaitForKeyEx);

    if(SoftKbd->KeyBufStart != NULL) {
        pBS->FreePool(SoftKbd->KeyBufStart);
        SoftKbd->KeyBufStart = NULL;
    }
    return ;  
}


/**@internal
    Initialize SoftKeyboard Data buffer

    @param 

    @retval EFI_SUCCESS  SoftKeyboard Data buffers are initialized
    @endinternal
**/

EFI_STATUS
InitSoftKbdBuffer()
{
    SOFTKEYBOARD* SoftKbd = &gSoftKbd;

    //
    // Allocate the Buffer for SoftKeyboard Data
    // 
    SoftKbd->KeyBufStart = MallocZ(BUFFER_SIZE * sizeof (AMI_EFI_KEY_DATA));
    if(!SoftKbd->KeyBufStart) return EFI_OUT_OF_RESOURCES;
    SoftKbd->KeyBufHead = SoftKbd->KeyBufStart;
    SoftKbd->KeyBufTail = SoftKbd->KeyBufStart;
    SoftKbd->KeyBufEnd = SoftKbd->KeyBufStart + BUFFER_SIZE;

    return EFI_SUCCESS;
}



/**
    Resets the input device hardware. This routine is a part 
    of SimpleTextIn protocol implementation. 

    @param *This - A pointer to the EFI_SIMPLE_TEXT_INPUT_PROTOCOL instance.
    @param ExtendedVerification - Indicates that the driver may 
        perform a more exhaustive verification operation of the 
        device during reset.

    @retval EFI_SUCCESS     The device was reset.
    @retval EFI_DEVICE_ERROR The device is not functioning correctly 
                            and could not be reset.

      
**/

EFI_STATUS 
EFIAPI
SoftKbdReset ( 
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL  *This,  
    BOOLEAN                         ExtendedVerification )
{
    SOFTKEYBOARD* SoftKbd = &gSoftKbd;

    // 
    // Initialize SoftKeyboard Data buffer
    // 
    SoftKbd->KeyBufHead = SoftKbd->KeyBufStart;
    SoftKbd->KeyBufTail = SoftKbd->KeyBufStart;

    if(SoftKbd->KeyBufStart != NULL ) {
        pBS->SetMem(SoftKbd->KeyBufStart, BUFFER_SIZE * sizeof (AMI_EFI_KEY_DATA), 0);
    }
    return EFI_SUCCESS;

}

/**
    Resets the input device hardware. This routine is a part 
    of SimpleTextInEx protocol implementation. 

    @param *This - A pointer to the EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL instance.
    @param ExtendedVerification - Indicates that the driver may 
                 perform a more exhaustive verification operation of the 
                 device during reset.

    @retval EFI_SUCCESS The device was reset.
    @retval EFI_DEVICE_ERROR The device is not functioning correctly 
                             and could not be reset.

      
**/
EFI_STATUS 
EFIAPI
SoftKbdResetEx( 
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL  *This,  
    BOOLEAN ExtendedVerification )
{
    return SoftKbdReset(0, ExtendedVerification);
}


/**
    Reads the next keystroke from the input device. This 
    routine is a part of SimpleTextIn protocol 
    implementation. 

    @param This   - A pointer to the EFI_SIMPLE_TEXT_INPUT_PROTOCOL instance.
    @param InputKey -  A pointer to a buffer that is to be filled in with the 
                      keystroke information for the key that was pressed.

    @retval EFI_SUCCESS      The keystroke information was returned.
    @retval EFI_NOT_READY    There was no keystroke data available.
    @retval EFI_DEVICE_ERROR The keystroke information was not 
                             returned due to hardware errors.


**/

EFI_STATUS 
EFIAPI
SoftKbdReadKey (
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL  *This,
    EFI_INPUT_KEY                   *InputKey )
{
    SOFTKEYBOARD* SoftKbd = &gSoftKbd;

    return GetKeyFromBuffer (SoftKbd, (VOID*)InputKey, sizeof(EFI_INPUT_KEY));

}

/**
    Reads the next keystroke from the input device. This 
    routine is a part of SimpleTextInEx protocol 
    implementation. 

    @param *This - A pointer to the EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL instance.

    @retval*key -  A pointer to a buffer that is filled in with the
                   keystroke state data for the key that was pressed.
                   
    @retval EFI_SUCCESS      The keystroke information was returned.
    @retval EFI_NOT_READY    There was no keystroke data available.
    @retval EFI_DEVICE_ERROR The keystroke information was not 
                             returned due to hardware errors.
    

**/

EFI_STATUS
EFIAPI
SoftKbdReadKeyEx (
    IN EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *This,
    OUT EFI_KEY_DATA *KeyData )
{
    SOFTKEYBOARD *SoftKbd = &gSoftKbd;
    EFI_STATUS Status;

    Status = GetKeyFromBuffer (SoftKbd, (VOID*)KeyData, sizeof(EFI_KEY_DATA));
    if (EFI_ERROR(Status)) {
        pBS->SetMem(KeyData, sizeof (EFI_KEY_DATA), 0);
        //
        // Check the partial Key. If found return Success with NULL data 
        // in EFI_INPUT_KEY.
        //
        Status=SoftKbdCheckPartialKey(SoftKbd, (EFI_KEY_DATA*)KeyData);
        return Status;
    }
    return Status;
}

/**
    Reads the next keystroke from the input device. This 
    routine is a part of AmiKeyCode protocol 
    implementation. 

    @param *This - A pointer to the AMI_EFIKEYCODE_PROTOCOL instance.

    @param *key -  A pointer to a buffer that is filled in with the
                    keystroke state data for the key that was pressed.

**/

EFI_STATUS 
EFIAPI
SoftKbdReadEfiKeyEx (
    IN AMI_EFIKEYCODE_PROTOCOL *This,
    OUT AMI_EFI_KEY_DATA *KeyData )
{
    SOFTKEYBOARD *SoftKbd = &gSoftKbd;
    EFI_STATUS Status;

    Status = GetKeyFromBuffer (SoftKbd, (VOID*)KeyData, sizeof(AMI_EFI_KEY_DATA));
    if (EFI_ERROR(Status)) {
        pBS->SetMem(KeyData, sizeof (EFI_KEY_DATA), 0);
        //
        // Check the partial Key. If found return Success with NULL data 
        // in EFI_INPUT_KEY.
        //
        Status=SoftKbdCheckPartialKey(SoftKbd, (EFI_KEY_DATA*)KeyData);
        return Status;
    }
    return Status;
}

/**@internal
    Returns TRUE if the given make code belongs to the
    alphabetical symbol, otherwise returns FALSE.

    @param UINT8 data - The character to test

    @retval True Input character is an alphabet
    @endinternal
**/

BOOLEAN
IsLetter (
    UINT8   data )
{
    if ((data >= 0x10 && data <= 0x19) ||   // Q...P
        (data >= 0x1E && data <= 0x26) ||   // A...L
        (data >= 0x2C && data <= 0x32)) {   // Z...M
        return TRUE;
    }
    return FALSE;
}

/**
    Set certain state for the input device.

    @param This - A pointer to the EFI_SIMPLE_TEXT_INPUT_PROTOCOL_EX instance.
    @param KeyToggleState - Pointer to the EFI_KEY_TOGGLE_STATE to
                            set the state for the input device.

    @retval EFI_INVALID_PARAMETER   KeyToggleState is NULL
    @retval EFI_SUCCESS     The device state was set appropriately.
    @retval EFI_UNSUPPORTED The device does not support the ability to have its state set or the
                            requested state change was not supported.
**/
EFI_STATUS
EFIAPI
SetState (
    IN EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *This,
    IN EFI_KEY_TOGGLE_STATE *KeyToggleState )
{
    SOFTKEYBOARD *SoftKbd = &gSoftKbd;
    EFI_KEY_TOGGLE_STATE    TempKeyToggaleState=SoftKbd->SoftKbdKeyData.KeyState.KeyToggleState;


    if(KeyToggleState == NULL ) {
        return EFI_INVALID_PARAMETER;
    }

    
    if (!(*KeyToggleState & TOGGLE_STATE_VALID) ||
        ((*KeyToggleState & (~(TOGGLE_STATE_VALID | KEY_STATE_EXPOSED | 
                            SCROLL_LOCK_ACTIVE | NUM_LOCK_ACTIVE | CAPS_LOCK_ACTIVE)))) ) {
        return EFI_UNSUPPORTED;
    }

    SoftKbd->SoftKbdKeyData.KeyState.KeyToggleState &= ~(SCROLL_LOCK_ACTIVE | NUM_LOCK_ACTIVE | CAPS_LOCK_ACTIVE);
    
    if (*KeyToggleState & SCROLL_LOCK_ACTIVE) SoftKbd->SoftKbdKeyData.KeyState.KeyToggleState |= SCROLL_LOCK_ACTIVE;
    if (*KeyToggleState & NUM_LOCK_ACTIVE) SoftKbd->SoftKbdKeyData.KeyState.KeyToggleState |= NUM_LOCK_ACTIVE;
    if (*KeyToggleState & CAPS_LOCK_ACTIVE) SoftKbd->SoftKbdKeyData.KeyState.KeyToggleState |= CAPS_LOCK_ACTIVE;

    if(SoftKbd->SoftKbdKeyData.KeyState.KeyToggleState & CAPS_LOCK_ACTIVE && 
        (!(TempKeyToggaleState & CAPS_LOCK_ACTIVE))) {

        //
        // Handle the Caps Key ON
        //
        CapsLockKeyActivated(SoftKbd);	
    }

    if(!(SoftKbd->SoftKbdKeyData.KeyState.KeyToggleState & CAPS_LOCK_ACTIVE) && 
        (TempKeyToggaleState & CAPS_LOCK_ACTIVE)) {

        //
        // Handle the Caps Key OFF
        //
        DeActivateCapsLockKey(SoftKbd);	
    }

    return EFI_SUCCESS;
}


/**
    SoftkbdKeyNotifyCallback function is called when registered key is pressed 

    @param    Event   - Event that caused this function to be called
              Context - Context of the event

    @retval   VOID
**/

VOID 
EFIAPI 
SoftkbdKeyNotifyCallback (
    EFI_EVENT   Event,
    VOID        *Context
)
{
    KEY_WAITING_RECORD *SoftkbdKeyRecord = (KEY_WAITING_RECORD*)Context;

    SoftkbdKeyRecord->Callback(&SoftkbdKeyRecord->KeyPressed);
	
    SoftkbdKeyRecord->CallbackStatus = FALSE;

}

/**
    Register a notification function for a particular
    keystroke for the input device.

    @param This - A pointer to the EFI_SIMPLE_TEXT_INPUT_PROTOCOL_EX instance.
    @param KeyData - Key value
    @param KeyNotificationFunction- Pointer to the Notification Function
    @param NotificationHandle - Handle to be unregistered

    @retval  EFI_SUCCESS          The device state was set appropriately.
    @retval  EFI_OUT_OF_RESOURCES Unable to allocate necessary data structures.
**/
EFI_STATUS
EFIAPI
RegisterKeyNotify(
    IN EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *This,
    IN EFI_KEY_DATA *KeyData,
    IN EFI_KEY_NOTIFY_FUNCTION KeyNotificationFunction,
    OUT EFI_HANDLE *NotifyHandle )
{
    EFI_STATUS                  Status;

    if(KeyData == NULL || KeyNotificationFunction == NULL || NotifyHandle == NULL ) {
        return EFI_INVALID_PARAMETER;
    }

    //
    // Create database record and add to database
    //
    Status = pBS->AllocatePool (
                      EfiRuntimeServicesData,
                      sizeof (KEY_WAITING_RECORD),
                      (VOID**)&mSoftKbdRecord
                      );

    if(EFI_ERROR(Status)) {
        return Status;
    }

    //
    // Gather information about the registration request
    //

    mSoftKbdRecord->Context   = *KeyData;
    mSoftKbdRecord->Callback  = KeyNotificationFunction;
    mSoftKbdRecord->CallbackStatus = FALSE;

    Status =pBS->CreateEvent(EFI_EVENT_NOTIFY_SIGNAL, TPL_CALLBACK,
                  SoftkbdKeyNotifyCallback, mSoftKbdRecord, &mSoftKbdRecord->NotifyEvent);
    ASSERT_EFI_ERROR(Status);
    if (EFI_ERROR(Status)) {
        pBS->FreePool(mSoftKbdRecord);
        return Status;
    }
    
    DListAdd (&mSoftKbdData, &(mSoftKbdRecord->Link));

    //
    // Child's handle will be the address linked list link in the record
    //
    *NotifyHandle = (EFI_HANDLE) (&mSoftKbdRecord->Link);

    if(mSoftKbdData.Size == 1) {
        pBS->SetTimer(SoftKeyEvent,
                        TimerPeriodic,
                        KEY_POLLING_INTERVAL);
    }
    return EFI_SUCCESS;
}

/**
    Removes the notification which was previously
    registered by SoftKbdRegisterKeyNotify.

    @param This - A pointer to the EFI_SIMPLE_TEXT_INPUT_PROTOCOL_EX instance.
    @param NotificationHandle - Handle to be unregistered

    @retval EFI_SUCCESS           The device state was set appropriately.
    @retval EFI_INVALID_PARAMETER The NotificationHandle is invalid.
**/
EFI_STATUS
EFIAPI
UnRegisterKeyNotify (
    IN EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *This,
    IN EFI_HANDLE NotificationHandle )
{
	DLINK               *ListPtr = NULL;
    KEY_WAITING_RECORD  *SoftKbdKeyIn = NULL;

    if(NotificationHandle == NULL ) {
        return EFI_INVALID_PARAMETER;
    }

    ListPtr = mSoftKbdData.pHead;
    while ( ListPtr != NULL)
    {
        SoftKbdKeyIn = OUTTER(ListPtr, Link, KEY_WAITING_RECORD);
        if ( (&SoftKbdKeyIn->Link) == NotificationHandle)
        {
            DListDelete(&mSoftKbdData, ListPtr);
            pBS->CloseEvent(SoftKbdKeyIn->NotifyEvent);
            pBS->FreePool(SoftKbdKeyIn);
            return EFI_SUCCESS;
        }

        ListPtr = ListPtr->pNext;
    }

    if(mSoftKbdData.Size == 0) {
        pBS->SetTimer(SoftKeyEvent,
                        TimerCancel,
                        0);
    }

    return EFI_INVALID_PARAMETER;

}

/**@internal
    Callback for the EFI_SIMPLE_TEXT_INPUT_PROTOCOL.WaitForKey
    event;
    checks whether the new key is available and if so - 
    signals the event.

    @param Event - Event to signal
    @param Context - Event specific context (pointer to SoftKbd device)

    @retval VOID.
   @endinternal

**/

VOID
EFIAPI
OnWaitingOnSoftKey (
    EFI_EVENT   Event, 
    VOID        *Context )
{
    SOFTKEYBOARD *SoftKbd = &gSoftKbd;

    //
    // Signal event when the buffer is not empty
    //
    if (SoftKbd->KeyBufHead != SoftKbd->KeyBufTail) {
        pBS->SignalEvent(Event);
    }
}

/**@internal
    Check for Record is present or Not

    @param *Ps2KeyIn   Pointer to KEY_WAITING_RECORD structure

    @retval FALSE If Record is deleted from list
    @retval TRUE If Record is present in List
   @endinternal
**/
BOOLEAN
ValidateKeyRecord (
    IN KEY_WAITING_RECORD    *SoftKbdKeyIn )
{
    KEY_WAITING_RECORD *TempRecord = OUTTER(mSoftKbdData.pHead, Link, KEY_WAITING_RECORD);

    while ( TempRecord != NULL) {
        if(TempRecord == SoftKbdKeyIn) {
            return TRUE;
        }  
        // go to the next element in the list
        TempRecord = OUTTER(TempRecord->Link.pNext, Link, KEY_WAITING_RECORD);
    }

    return FALSE;
}


/**@internal
    Call the notification function based on the key pressed

    @param Key - Key pressed

    @retval EFI_SUCCESS
    @endinternal
**/
EFI_STATUS
SoftCheckKeyNotify(
    IN AMI_EFI_KEY_DATA    *Key )
{
    SOFTKEYBOARD        *SoftKbd = &gSoftKbd;
    KEY_WAITING_RECORD *SoftKbdKeyIn = OUTTER(mSoftKbdData.pHead, Link, KEY_WAITING_RECORD);
    BOOLEAN     KeyScanCodeMatch;
    BOOLEAN     KeyUniCodeMatch;
    BOOLEAN     ShiftKeyMatch;
    BOOLEAN     CtrlKeyMatch;
    BOOLEAN     AltKeyMatch;
#if BITLOCKER_SOFTKBD_SUPPORT   
    BOOLEAN     LogoKeyMatch;
#endif
//    BOOLEAN     MenuKeyMatch=FALSE;
//    BOOLEAN     SysRqKeyMatch=FALSE;
    BOOLEAN     KeyShiftCodeMatch;
    BOOLEAN     KeyToggleKeyMatch;

    // if the list is empty return the status that was passed in
    if (SoftKbdKeyIn == NULL)
        return EFI_SUCCESS;

    // check for a handle that was already identified
    while ( SoftKbdKeyIn != NULL)
    {
        KeyScanCodeMatch=FALSE;
        KeyUniCodeMatch=FALSE;
        ShiftKeyMatch=FALSE;
        CtrlKeyMatch=FALSE;
        AltKeyMatch=FALSE;
#if BITLOCKER_SOFTKBD_SUPPORT   
        LogoKeyMatch=FALSE;
#endif
//        MenuKeyMatch=FALSE;
//        SysRqKeyMatch=FALSE;
        KeyToggleKeyMatch=FALSE;

        //
        // Check the Scan Code if the Scan code is not 0
        //
        if (SoftKbdKeyIn->Context.Key.ScanCode != 0) {
            if( SoftKbdKeyIn->Context.Key.ScanCode == Key->Key.ScanCode) {
                KeyScanCodeMatch=TRUE;
            }
        } else {
            KeyScanCodeMatch=TRUE;
        }

        //
        // Check the Unicode Code Matching
        //

        if(SoftKbdKeyIn->Context.Key.UnicodeChar == Key->Key.UnicodeChar) {
            KeyUniCodeMatch=TRUE;
        }

        if(SoftKbdKeyIn->Context.KeyState.KeyShiftState & SHIFT_STATE_VALID){

            //
            // Check the ShiftKey Matching. Left Shift Key is matched with
            // Left or Right Shift Key. Same for Right Shift Key
            //
            if (SoftKbdKeyIn->Context.KeyState.KeyShiftState & (RIGHT_SHIFT_PRESSED | LEFT_SHIFT_PRESSED)) {
                if(SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & (RIGHT_SHIFT_PRESSED | LEFT_SHIFT_PRESSED)) {
                    ShiftKeyMatch=TRUE;
                }
            } else {
                ShiftKeyMatch=TRUE;
            }

            //
            // Check the Ctrl Matching. Left Ctrl Key is matched with
            // Left or Right Ctrl Key. Same for Right Ctrl Key
            //
            if (SoftKbdKeyIn->Context.KeyState.KeyShiftState & (RIGHT_CONTROL_PRESSED | LEFT_CONTROL_PRESSED)) {
                if(SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & (RIGHT_CONTROL_PRESSED | LEFT_CONTROL_PRESSED)) {
                    CtrlKeyMatch=TRUE;
                }
            } else {
                CtrlKeyMatch=TRUE;
            }

            //
            // Check the Alt Matching. Left Alt Key is matched with
            // Left or Right Alt Key. Same for Right Alt Key
            //
            if (SoftKbdKeyIn->Context.KeyState.KeyShiftState & (RIGHT_ALT_PRESSED | LEFT_ALT_PRESSED)) {
                if(SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & (RIGHT_ALT_PRESSED | LEFT_ALT_PRESSED)) {
                    AltKeyMatch=TRUE;
                }
            } else {
                AltKeyMatch=TRUE;
            }

          //
            // Check the Logo Matching. Left Logo Key is matched with
            // Left or Right Logo Key. Same for Right Logo Key
            //
#if BITLOCKER_SOFTKBD_SUPPORT   
            if (SoftKbdKeyIn->Context.KeyState.KeyShiftState & (RIGHT_LOGO_PRESSED | LEFT_LOGO_PRESSED)) {
                if(SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & (RIGHT_LOGO_PRESSED | LEFT_LOGO_PRESSED)) {
                    LogoKeyMatch=TRUE;
                }
            } else {
                LogoKeyMatch=TRUE;
            }
#endif
/*  
            //
            // Check the Menu Key Matching
            //
            if (SoftKbdKeyIn->Context.KeyState.KeyShiftState & MENU_KEY_PRESSED) {
                if(SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & MENU_KEY_PRESSED) {
                    MenuKeyMatch=TRUE;
                }
            } else {
                MenuKeyMatch=TRUE;
            }

            //
            // Check the SysRq Key Matching
            //
            if (SoftKbdKeyIn->Context.KeyState.KeyShiftState & SYS_REQ_PRESSED) {
                if(SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & SYS_REQ_PRESSED) {
                    SysRqKeyMatch=TRUE;
                }
            } else {
                SysRqKeyMatch=TRUE;
            }*/

            KeyShiftCodeMatch=ShiftKeyMatch & CtrlKeyMatch & AltKeyMatch 
#if BITLOCKER_SOFTKBD_SUPPORT   
            & LogoKeyMatch
#endif
            ;
//                                 & MenuKeyMatch & SysRqKeyMatch;
        }else {
            KeyShiftCodeMatch=TRUE;
        }
        
        //
        // Check the Key Toggle State
        //
        if(SoftKbdKeyIn->Context.KeyState.KeyToggleState & TOGGLE_STATE_VALID){
            if(SoftKbdKeyIn->Context.KeyState.KeyToggleState == SoftKbd->SoftKbdKeyData.KeyState.KeyToggleState) {
                KeyToggleKeyMatch=TRUE;
            }
        } else {
            KeyToggleKeyMatch=TRUE;
        }

        //
        // If everything matched, call the callback function.
        //
        if(KeyScanCodeMatch && KeyUniCodeMatch && KeyShiftCodeMatch && KeyToggleKeyMatch && (!SoftKbdKeyIn->CallbackStatus) ) {

            //Call the notification function
            SoftKbdKeyIn->CallbackStatus=TRUE;
			// Update the event context for RegisterKeyNotify with the current key pressed data
            pBS->CopyMem(&SoftKbdKeyIn->KeyPressed, Key, sizeof(SoftKbdKeyIn->KeyPressed));
            pBS->SignalEvent(SoftKbdKeyIn->NotifyEvent);

            if(ValidateKeyRecord(SoftKbdKeyIn)) {

                // go to the next element in the list
                SoftKbdKeyIn = OUTTER(SoftKbdKeyIn->Link.pNext, Link, KEY_WAITING_RECORD);
            } else {

                // Record deleted. So go to the first element in the list
                SoftKbdKeyIn = OUTTER(mSoftKbdData.pHead, Link, KEY_WAITING_RECORD);
            }
            continue;
        }
        // go to the next element in the list
        SoftKbdKeyIn = OUTTER(SoftKbdKeyIn->Link.pNext, Link, KEY_WAITING_RECORD);
    }



    // if it is a new handle return the status pass in
    return EFI_SUCCESS;

}

/**@internal
    Processes the key and puts it into buffer if not a 
    partial key

    @param SoftKbd    Pointer to SOFTKEYBOARD structure,
    @param ScanCode   scancode for the corresponding key

    @retval VOID
    @endinternal
**/

EFI_STATUS
SoftKbdProcessScanCode (
    IN SOFTKEYBOARD *SoftKbd,
    IN UINT8         ScanCode )
{
    EFI_KEY_DATA    DummyKey;
    
    //
    // Process the scan code and find the corresponding unicode and insert if
    // it is not a partial key
    //
    BOOLEAN IsKeyInBuffer = FindScanCodeAndUnicode(SoftKbd,ScanCode);
    if(!IsKeyInBuffer) {
        if (SoftKbd->SoftKbdKeyData.Key.ScanCode == 0 && SoftKbd->SoftKbdKeyData.Key.UnicodeChar == 0) {
            //
            // If the Key ShiftState has valid key, report as Partial Key
            //
            if ((SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & ~SHIFT_STATE_VALID) != 0) {

                pBS->CopyMem(&DummyKey, &SoftKbd->SoftKbdKeyData, sizeof(EFI_KEY_DATA)); 
                DummyKey.KeyState.KeyToggleState |= KEY_STATE_EXPOSED;
                SoftCheckKeyNotify((AMI_EFI_KEY_DATA*)&DummyKey);
            }
        }
    }
    return EFI_SUCCESS;

}
/**@internal
    Inserts a key to buffer

    @param SoftKbd   Pointer to SOFTKEYBOARD structure
    @param Key       Key to be inserted into buffer

    @retval EFI_SUCCESS Key inserted
    @retval EFI_WARN_BUFFER_TOO_SMALL buffer is too small
   @endinternal
**/

EFI_STATUS
InsertKeyToBuffer (
    IN SOFTKEYBOARD *SoftKbd,
    IN AMI_EFI_KEY_DATA    *Key )
{
    AMI_EFI_KEY_DATA    *Temp = SoftKbd->KeyBufTail;
    
    //
    // Check is any function has to be notified for Key
    //
    SoftCheckKeyNotify(Key);

    //
    // Check if space available by trying to add data in tail of
    // the buffer
    //
    if (SoftKbd->KeyBufTail != SoftKbd->KeyBufHead) {   
        Temp++;
        if (Temp > SoftKbd->KeyBufEnd) Temp = SoftKbd->KeyBufStart;
        //
        // If buffer full return warning 
        // 
        if (SoftKbd->KeyBufHead == Temp) return EFI_WARN_BUFFER_TOO_SMALL; 
    }

    //
    // Insert the Key and update the Tail pointer
    //
    *SoftKbd->KeyBufTail = *Key;
    SoftKbd->KeyBufTail++;

    //
    // Check if tail has crossed End if so make it point to Start because 
    // it is circular buffer
    //
    if (SoftKbd->KeyBufTail >= SoftKbd->KeyBufEnd) SoftKbd->KeyBufTail = SoftKbd->KeyBufStart;

    return EFI_SUCCESS;

}

/**@internal
    Gets the next key from the circular buffer

    @param SOFTKEYBOARD *SoftKbd - A pointer to the KEYBOARD device.
    @param *Key
    @param  KeySize

    @retval EFI_SUCCESS   key.ScanCode and key.UnicodeChar updated
    @retval EFI_NOT_READY no key in buffer
   @endinternal
**/

EFI_STATUS
GetKeyFromBuffer (
    IN SOFTKEYBOARD *SoftKbd,
    VOID        *Key,
    UINT8       KeySize )
{
    AMI_EFI_KEY_DATA    TempKey;
#if BITLOCKER_SOFTKBD_SUPPORT    
    ActivateSoftKbdForBitLocker (SoftKbd->SoftKbdPrivate); 
#endif
    // 
    // If buffer is empty return
    //
    if (SoftKbd->KeyBufHead == SoftKbd->KeyBufTail) return EFI_NOT_READY;

    //
    // Copy the data from head of the buffer 
    //
    pBS->CopyMem(&TempKey, SoftKbd->KeyBufHead, sizeof(AMI_EFI_KEY_DATA));
   
    TempKey.EfiKeyIsValid = 1;
    TempKey.PS2ScanCodeIsValid = 1;

    ProcessMultiLanguage(&TempKey);
    
    //
    // For keys with unicode is not zero then shift key press have to be cleared
    //  
    if (TempKey.Key.UnicodeChar != 0) {
        TempKey.KeyState.KeyShiftState &= ~(RIGHT_SHIFT_PRESSED | LEFT_SHIFT_PRESSED);
    }
    CheckShiftState(SoftKbd);
    pBS->CopyMem(Key, &TempKey, KeySize); 
   
    //
    // Update buffer's Head and check if it has crossed END if so make head point to Start 
    // because it is a circular buffer
    //
    SoftKbd->KeyBufHead++;
    if (SoftKbd->KeyBufHead >= SoftKbd->KeyBufEnd) SoftKbd->KeyBufHead = SoftKbd->KeyBufStart;  

    return EFI_SUCCESS;

}
/**@internal
    Checks for the presence of partial key

    @param SoftKbd 
        EFI_KEY_DATA    *Key

    @retval EFI_NOT_READY When its not a partial key
    @retval EFI_SUCCESS When partial key found 
   @endinternal
**/

EFI_STATUS
SoftKbdCheckPartialKey (
    IN SOFTKEYBOARD *SoftKbd,
    EFI_KEY_DATA    *Key )
{

    if (SoftKbd->SoftKbdKeyData.Key.ScanCode == 0 && SoftKbd->SoftKbdKeyData.Key.UnicodeChar == 0) {
        //
        // If the Key ShiftState has valid key, report as Partial Key
        //
        if ((SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & ~SHIFT_STATE_VALID) != 0) {

            pBS->CopyMem(Key, &SoftKbd->SoftKbdKeyData, sizeof(EFI_KEY_DATA)); 
            Key->KeyState.KeyToggleState |= KEY_STATE_EXPOSED;
            return EFI_SUCCESS;
        }
    }

     return EFI_NOT_READY;    
}
/**@internal
    Deactivates the shift state if set 

    @param SoftKbd  Pointer to SOFTKEYBOARD structure

    @retval EFI_SUCCESS 

    @note  This function is called after a valid key press
   @endinternal
**/
EFI_STATUS
CheckShiftState ( 
    IN SOFTKEYBOARD *SoftKbd )
{
    // 
    // If Shift state is active then deactivate the key
    //
    if(SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & (RIGHT_SHIFT_PRESSED | LEFT_SHIFT_PRESSED)) {
        DeActivateShiftKey(SoftKbd);
    } 

    // 
    // If Ctrl key is Pressed then deactivate the key
    //
    if(SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & RIGHT_CONTROL_PRESSED ) {
        DeActivateCtrlKey(SoftKbd);
    } 

    // 
    // If Alt key is Pressed then deactivate the key
    //
    if(SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & RIGHT_ALT_PRESSED ) {
        DeActivateAltKey(SoftKbd);
    }
    
    //
    // If LOGO key is pressed then deactivate the Key
    //
 #if BITLOCKER_SOFTKBD_SUPPORT      
    if(SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & LEFT_LOGO_PRESSED ) {
        DeActivateWindowsLogoKey(SoftKbd);
       }
#endif
    return EFI_SUCCESS;
}
/**@internal
    Processes the key and puts it into buffer if not a 
    partial key

    @param SoftKbd  Pointer to SOFTKEYBOARD structure
    @param ScanCode

    @retval True  The key is inserted into buffer  
    @retval FALSE The key is not inserted into buffer
    @endinternal
**/

BOOLEAN
FindScanCodeAndUnicode (
    IN SOFTKEYBOARD *SoftKbd,
    IN UINT8         ScanCode )
{
    EFI_EXTKEY          *extkey = NULL;
    BOOLEAN     bUpperCase, bShifted;

    SoftKbd->SoftKbdKeyData.Key.ScanCode = 0;
    SoftKbd->SoftKbdKeyData.Key.UnicodeChar = 0;
    SoftKbd->SoftKbdKeyData.PS2ScanCode = ScanCode;

    //
    // Handle ESC key and various Shift states
    //
    switch(ScanCode) {
        case 0x1:
                SoftKbd->SoftKbdKeyData.Key.ScanCode = EFI_SCAN_ESC;     
                SoftKbd->SoftKbdKeyData.EfiKey = EfiKeyEsc;
                InsertKeyToBuffer(SoftKbd,&SoftKbd->SoftKbdKeyData);
                return TRUE;
        case 0x38:
                SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState ^= RIGHT_ALT_PRESSED;
                if(SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & RIGHT_ALT_PRESSED) {
                    AltKeyActivated(SoftKbd);
                }
                else {
                    DeActivateAltKey(SoftKbd);
                }
                return FALSE;
        case 0xB8:
                SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState &= ~RIGHT_ALT_PRESSED;
                return FALSE;
        case 0x1D:
                SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState ^= RIGHT_CONTROL_PRESSED;
                if(SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & RIGHT_CONTROL_PRESSED) {
                    CtrlKeyActivated(SoftKbd);
                }
                else {
                    DeActivateCtrlKey(SoftKbd);
                }
                return FALSE;
        case 0x9D:
                SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState &= ~RIGHT_CONTROL_PRESSED;
                return FALSE;
        case 0x2A: 
        		SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState ^= LEFT_SHIFT_PRESSED;
        			if(SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & LEFT_SHIFT_PRESSED) {
        				ShiftKeyActivated(SoftKbd);
        			}
        			else {
        				DeActivateShiftKey(SoftKbd);
        			}	
                return FALSE;
        case 0xAA: 
                SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState &= ~LEFT_SHIFT_PRESSED;
                return FALSE;   
        case 0x3a:
                SoftKbd->SoftKbdKeyData.KeyState.KeyToggleState ^= CAPS_LOCK_ACTIVE;
                if(SoftKbd->SoftKbdKeyData.KeyState.KeyToggleState & CAPS_LOCK_ACTIVE) {
                    //
                    // Handle the Caps Key ON
                    //
                    CapsLockKeyActivated(SoftKbd);	
                } else {
                    //
                    //Handle the Caps Key OFF
                    //
                    DeActivateCapsLockKey(SoftKbd);
                } 
                SoftKbd->SoftKbdKeyData.EfiKey = EfiKeyCapsLock; 
                InsertKeyToBuffer(SoftKbd,&SoftKbd->SoftKbdKeyData);
                break;
#if BITLOCKER_SOFTKBD_SUPPORT   
        case 0x5B:
                 SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState ^= LEFT_LOGO_PRESSED;
                 SoftKbd->SoftKbdKeyData.EfiKey = EfiKeyA0;
                 if(SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & LEFT_LOGO_PRESSED) {
                   ActivateWindowsLogoKey(SoftKbd);
                 }else {
                   DeActivateWindowsLogoKey(SoftKbd);
                 }
                return FALSE;           // Since it is partial key
        case 0xDB:                      // Break code of Windows Key
                 SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState &= ~LEFT_LOGO_PRESSED;
                 return FALSE;
#endif
        default:
                break;
    }

    //
    // Process Letters and other keys 
    //
    if (ScanCode < 0x3A) {
        bShifted = SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & (RIGHT_SHIFT_PRESSED | LEFT_SHIFT_PRESSED);
        if (IsLetter(ScanCode)) {   // for not-a-letter Caps-Lock must not work
            bUpperCase = (SoftKbd->SoftKbdKeyData.KeyState.KeyToggleState & CAPS_LOCK_ACTIVE)? !bShifted: bShifted;
        } else {
            bUpperCase = bShifted;
        }
        if (bUpperCase) {
            SoftKbd->SoftKbdKeyData.Key.UnicodeChar = Code_Table[ScanCode];    // UPPER CASE TABLE
        } else {
            SoftKbd->SoftKbdKeyData.Key.UnicodeChar = code_table[ScanCode];    // lower case table
        }
        SoftKbd->SoftKbdKeyData.EfiKey = ScancodeToEfi_table[ScanCode]; 
        InsertKeyToBuffer(SoftKbd,&SoftKbd->SoftKbdKeyData);
        return TRUE;
    }
    //
    // Process keypad keys when shift state is on and also Process:  -, + on keypad
    //
    if ((ScanCode > 0x46) && (ScanCode < 0x54)) {
        if ((SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & (RIGHT_SHIFT_PRESSED | LEFT_SHIFT_PRESSED)) ||
            ScanCode == 0x4a || ScanCode ==0x4e) {
                SoftKbd->SoftKbdKeyData.Key.UnicodeChar = KeyPad_Table[ScanCode-0x47];
                SoftKbd->SoftKbdKeyData.EfiKey = KeyPadEfiCode_Table[ScanCode-0x47];
                InsertKeyToBuffer(SoftKbd,&SoftKbd->SoftKbdKeyData);
                return TRUE;
        }
    }

    //
    // Process F-Keys
    //
    for (extkey = ScanCode_Table; extkey->makecode != 0xFF; extkey++) {
        if (ScanCode == extkey->makecode) {
            SoftKbd->SoftKbdKeyData.EfiKey = extkey->efi_key;
            SoftKbd->SoftKbdKeyData.Key.ScanCode = extkey->efi_scancode;
            InsertKeyToBuffer(SoftKbd,&SoftKbd->SoftKbdKeyData);
            return TRUE;
        }
    }

    return TRUE;
}

/**@internal
    It maps the current key to a Unicode character from
    the keyboard layout

    @param KeyData - Pointer to the AMI_EFI_KEY_DATA .

    @retval VOID
   @endinternal
**/
EFI_STATUS 
ProcessMultiLanguage (
    IN OUT  AMI_EFI_KEY_DATA                *KeyData )
{
    EFI_STATUS Status;

    if(gPs2MultiLangSupportProtocol == NULL) {
        Status= pBS->LocateProtocol (
                  &gAmiMultiLangSupportProtocolGuid,
                  NULL,
                  (VOID**)&gPs2MultiLangSupportProtocol
                  );
        if(EFI_ERROR(Status)) {
            return EFI_NOT_FOUND;
        }
    }    
    Status = gPs2MultiLangSupportProtocol->KeyboardLayoutMap(gPs2MultiLangSupportProtocol,KeyData);

    return Status;
}
//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
