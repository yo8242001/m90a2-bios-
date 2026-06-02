//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:        TerminalCSOut.c
//
// Description:	This Files Contain the implementation of ConOut replacement
//              protocol TerminalCSOutProtocol
//
//
//<AMI_FHDR_END>
//**********************************************************************

#include "TerminalCSOut.h"

EFI_GUID gSimpleTextOutProtocolGuid  = EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL_GUID;

#if !defined(TERMINAL_HOTKEY_POST_MSG) || (!TERMINAL_HOTKEY_POST_MSG)
EFI_GUID gEfiSerialIoProtocolGuid    = EFI_SERIAL_IO_PROTOCOL_GUID;
#endif
static EFI_GUID gEfiDevPathProtocolGuid     = EFI_DEVICE_PATH_PROTOCOL_GUID;

EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL     *gSTConOut;
extern EFI_BOOT_SERVICES            *gBS;
extern EFI_SYSTEM_TABLE             *gST;

VOID                                *SimpleTextOutRegistration=NULL;
TERMINAL_CON_OUT                    *DListHeadPtr=NULL;
EFI_EVENT                           CallBackEvt=NULL;
VOID                                *OrgSetMode = NULL;


SIMPLE_TEXT_OUTPUT_MODE ESATerminalMasterMode =
    {
    1,      // MaxMode
    0,      // Current Mode
    0x0F,   // Attribute
    0,      // Column
    0,      // Row
    1       // CursorVisible
    };

EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL ESATerminalCSOutProtocol = {
        ESATerminalCSReset,
        ESATerminalCSOutString,
        ESATerminalCSTestString,
        ESATerminalCSQueryMode,
        ESATerminalCSSetMode,
        ESATerminalCSSetAttribute,
        ESATerminalCSClearScreen,
        ESATerminalCSSetCursorPosition,
        ESATerminalCSEnableCursor,
    &ESATerminalMasterMode
};


// <AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Name:    InitAndSwitchTerminalCS
//
// Description: This Function used to switch ConOut to TerminalCS 
//
// Input:       None
//
// Output:      None
//
// Modified:    gST->ConOut
//
//
// Referrals:
//
// Notes:
//
//--------------------------------------------------------------------------
// <AMI_PHDR_END>
EFI_STATUS InitAndSwitchTerminalCS()
{
    EFI_STATUS  Status;
//    EFI_EVENT   BootEvent;

    // Save the System Table ConOut
    gSTConOut=gST->ConOut;

    Status = pBS->AllocatePool (EfiBootServicesData, sizeof(TERMINAL_CON_OUT), (VOID**)&DListHeadPtr);

    if (EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return EFI_OUT_OF_RESOURCES;
    }
    // Initialize the Double Linked List Head Pointer
    InitializeListHead(&DListHeadPtr->Link);

    Status = ESACreateTerminalSimpleOutList();
    if (EFI_ERROR(Status)) {
        return EFI_NOT_FOUND;
    }
    // Event for Simple Text Out CallBack
    Status = gBS->CreateEvent (
                                EFI_EVENT_NOTIFY_SIGNAL,
                                TPL_NOTIFY,
                                ESASimpleTextOutCallBack,
                                NULL,
                                &CallBackEvt
                              );
    if (EFI_ERROR(Status)){
       ASSERT_EFI_ERROR(Status);
       ESACloseEventsandLists();
       return Status;
    }

    Status = gBS->RegisterProtocolNotify( &gSimpleTextOutProtocolGuid,
                                          CallBackEvt,
                                          &SimpleTextOutRegistration
                                        );
    if (EFI_ERROR(Status)){
       ASSERT_EFI_ERROR(Status);
       ESACloseEventsandLists();
       return Status;
    }

    // Update the Terminal Consplitter pointer to System table ConOut
    gST->ConOut = &ESATerminalCSOutProtocol;

    return Status;    
}
/*
 * GetTerminalCSKey()
 * 
 * Params: AMI_EFI_KEY_DATA* KeyData
 * 
 * Status: EFI_SUCCESS if the key was entered through terminal
 * 
 */
EFI_STATUS GetTerminalCSKey(AMI_EFI_KEY_DATA* KeyData)
{
    EFI_STATUS          Status;
    TERMINAL_CON_OUT    *TerminalConout;

    // Check the Linked list and verify it's not Empty

    if (IsListEmpty (&DListHeadPtr->Link)) {
        return EFI_NOT_READY; //EFI_DEVICE_ERROR;
    }
    // Get the First Node
    TerminalConout = (TERMINAL_CON_OUT*)GetFirstNode(&DListHeadPtr->Link);

    while( TerminalConout != DListHeadPtr ){

        Status = TerminalConout->KeycodeIn->ReadEfikey(TerminalConout->KeycodeIn, KeyData);
        if((KeyData->KeyState.KeyToggleState & KEY_STATE_EXPOSED) ==  KEY_STATE_EXPOSED) {
                 if( (!EFI_ERROR( Status )) && (KeyData->Key.ScanCode==0) && (KeyData->Key.UnicodeChar==0)) {
                        Status = EFI_NOT_READY;
                 }
             }
        if (!EFI_ERROR( Status ))
            return Status;
        
        // Get the Next Terminal
        TerminalConout = (TERMINAL_CON_OUT*)GetNextNode(&DListHeadPtr->Link,&TerminalConout->Link);
    }
    return EFI_NOT_READY;
}
    
    
    
// <AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Name:        SimpleTextOutCallBack
//
// Description: This Function used to Add the Node to Doubly linked list
//              when serial io protocol installed
//
// Input:       EFI_EVENT , VOID *
//
// Output:      EFI_STATUS
//
// Modified:
//
// Referrals: 
//
// Notes:
//
//--------------------------------------------------------------------------
// <AMI_PHDR_END>

VOID 
EFIAPI
ESASimpleTextOutCallBack(
    EFI_EVENT Event,
    VOID *Context
)
{
    EFI_STATUS                          Status;
    EFI_STATUS                          Status1;
    EFI_HANDLE                          *HandleBuffer = NULL;
    UINTN                               NumHandles = 0;
    UINTN                               Index = 0;    
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL     *TerminalSimpleTxtOut;
    AMI_EFIKEYCODE_PROTOCOL             *KeyCode;
    EFI_DEVICE_PATH_PROTOCOL            *TerminalDevicePath;
    TERMINAL_CON_OUT                    *ConOutEntry;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL     *OrgStConOut=NULL;

    do{
        Status1 = gBS->LocateHandleBuffer(
                                            ByRegisterNotify,
                                            NULL,
                                            SimpleTextOutRegistration,
                                            &NumHandles,
                                            &HandleBuffer);
        if (!EFI_ERROR (Status1)) {
            // Find the simple text out pointer
            Status=gBS->HandleProtocol( HandleBuffer[Index],
                                        &gSimpleTextOutProtocolGuid,
                                        (VOID**)&TerminalSimpleTxtOut);
            if (EFI_ERROR(Status)) {
//                ASSERT_EFI_ERROR(Status);
                continue;
            }
            // Find the Terminal driver AMIKeyCodeProtocol
            Status = gBS->HandleProtocol(
                    HandleBuffer[Index],
                    &gAmiEfiKeycodeProtocolGuid,
                    (VOID**)&KeyCode);

            if (EFI_ERROR (Status)) {
 //               ASSERT_EFI_ERROR(Status);
                continue;
            }
            Status=gBS->HandleProtocol( HandleBuffer[Index],
                                        &gEfiDevPathProtocolGuid,
                                        (VOID**)&TerminalDevicePath );

            if((EFI_SUCCESS == Status)) { 
                while(TerminalDevicePath->Type != END_DEVICE_PATH){

                    if ((TerminalDevicePath->Type == MESSAGING_DEVICE_PATH) && 
                             (TerminalDevicePath->SubType == MSG_UART_DP) ) {

                        Status = pBS->AllocatePool(
                                                    EfiBootServicesData,
                                                    sizeof(TERMINAL_CON_OUT),
                                                    (VOID**)&ConOutEntry);
                        if (EFI_ERROR(Status)) {
                            ASSERT_EFI_ERROR(Status);
                            if (NumHandles) {
                                gBS->FreePool(HandleBuffer);
                            }
                            return;
                        }
                        OrgSetMode = TerminalSimpleTxtOut->SetMode;
                        TerminalSimpleTxtOut->SetMode = ESASetModeHook;
                        ConOutEntry->SimpleOut   = TerminalSimpleTxtOut;
                        ConOutEntry->KeycodeIn   = KeyCode;
                        ConOutEntry->Handle      = HandleBuffer[Index];

                        // Add the Terminal Simple Textout Protocol into the Linked List
                        InsertHeadList(&DListHeadPtr->Link,&ConOutEntry->Link);
                        OrgStConOut= gST->ConOut;
                        gST->ConOut=TerminalSimpleTxtOut;
                        gST->ConOut = OrgStConOut;
                        break;
                    }
                    TerminalDevicePath = NEXT_NODE(TerminalDevicePath);
                }
            } else {
                continue;
            }
        }
    }while(!EFI_ERROR(Status1));
 
}
// <AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Name:        RestoreSTConOut
//
// Description: This Function used to restore the Consplitter pointer to the
//              System Table on entering Setup.
//
// Input:       None
//
// Output:      None
//
// Modified:    System Table ConOut
//
// Referrals:
//
// Notes:
//
//--------------------------------------------------------------------------
// <AMI_PHDR_END>

BOOLEAN  ESARestoreSTConOut()
{
    if ( (gST->ConOut != gSTConOut) && (gSTConOut != NULL) ) {
        gST->ConOut=gSTConOut;
        ESACloseEventsandLists();
        return TRUE;
    }
    return FALSE;
}

// <AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Name:        CreateTerminalSimpleOutList
//
// Description: This Function is used to create linked list, each node contains the
//              simple text out pointer  supported by the Terminal driver.
//
// Input:       None
//
// Output:      None
//
// Modified:    System Table ConOut
//
// Referrals:
//
// Notes:
//
//--------------------------------------------------------------------------
// <AMI_PHDR_END>
EFI_STATUS ESACreateTerminalSimpleOutList()
{
    UINTN                                   HandleCount;
    UINTN                                   Index=0;
    UINTN                                   i=0;
    UINTN                                   EntryCount=0;
    EFI_HANDLE                              *HandleBuffer;
    EFI_STATUS                              Status;
    EFI_OPEN_PROTOCOL_INFORMATION_ENTRY     *OpenInBuffer=NULL;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL         *SimTxtOut;
    AMI_EFIKEYCODE_PROTOCOL                 *KeyCode;
    TERMINAL_CON_OUT                        *ConOutEntry;


    // Find the number of Handle that is supported by the serial IO protocol

    Status = gBS->LocateHandleBuffer ( ByProtocol,
                                        &gEfiSerialIoProtocolGuid,
                                        NULL,
                                        &HandleCount,
                                        &HandleBuffer);
    if (EFI_ERROR (Status)) {
        return Status;
    }

    for (Index = 0; Index < HandleCount; Index++){

        Status = gBS->OpenProtocolInformation (
                                            HandleBuffer[Index],
                                            &gEfiSerialIoProtocolGuid,
                                            &OpenInBuffer,
                                            &EntryCount);

        if (EFI_ERROR (Status)) {
            ASSERT_EFI_ERROR(Status);
            continue;
        }
        for (i = 0; i < EntryCount; i++){
            if (OpenInBuffer[i].Attributes & EFI_OPEN_PROTOCOL_BY_CHILD_CONTROLLER) {

                // Find the Terminal driver simple text out pointer

                Status = gBS->HandleProtocol(
                                            OpenInBuffer[i].ControllerHandle,
                                            &gSimpleTextOutProtocolGuid,
                                            (VOID**)&SimTxtOut);
                if (EFI_ERROR (Status)) {
                    ASSERT_EFI_ERROR(Status);
                    continue;
                }
                
                // Find the Terminal driver AMIKeyCodeProtocol
                Status = gBS->HandleProtocol(
                                OpenInBuffer[i].ControllerHandle,
                                &gAmiEfiKeycodeProtocolGuid,
                                (VOID**)&KeyCode);

                if (EFI_ERROR (Status)) {
                    ASSERT_EFI_ERROR(Status);
                    continue;
                }
                
                Status = pBS->AllocatePool(EfiBootServicesData,sizeof(TERMINAL_CON_OUT),(VOID**)&ConOutEntry);

                if (EFI_ERROR (Status)) {
                    ASSERT_EFI_ERROR(Status);
                    if (HandleCount) {
                        gBS->FreePool(HandleBuffer);
                        gBS->FreePool(OpenInBuffer);
                    }
                    return EFI_OUT_OF_RESOURCES;
                }
                ConOutEntry->SimpleOut = SimTxtOut;
                ConOutEntry->KeycodeIn = KeyCode;
                ConOutEntry->Handle    = OpenInBuffer[i].ControllerHandle;

                OrgSetMode = ConOutEntry->SimpleOut->SetMode;
                ConOutEntry->SimpleOut->SetMode = ESASetModeHook;
                // Add Terminal Simple Textout Protocol into Linked List

                InsertHeadList(&DListHeadPtr->Link,&ConOutEntry->Link);

            }
        }
    }

    if (HandleCount) {
        gBS->FreePool(HandleBuffer);
        gBS->FreePool(OpenInBuffer);
    }

    return Status;
}

// <AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Name:        CheckTerminalNode
//
// Description: Check the Terminal Simple Textout Protocol handle is valid
//              or not
//
//
// Input:       EFI_HANDLE SerialIoHandle
//
//
// Output:      Status
//
// Modified:
//
// Referrals:
//
// Notes:
//
//--------------------------------------------------------------------------
// <AMI_PHDR_END>
EFI_STATUS ESACheckTerminalNode(
    IN TERMINAL_CON_OUT **TerminalConOut
)
{
    EFI_STATUS  Status;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *SimTxtOut;
    TERMINAL_CON_OUT    *TempTerminalConout;

    TempTerminalConout = (TERMINAL_CON_OUT*)(*TerminalConOut);

    Status = gBS->HandleProtocol(TempTerminalConout->Handle,
                                &gSimpleTextOutProtocolGuid,
                                (VOID**)&SimTxtOut);

    if (EFI_ERROR(Status)) {
        *TerminalConOut = (TERMINAL_CON_OUT*)GetNextNode(&DListHeadPtr->Link,&TempTerminalConout->Link);
        RemoveEntryList(&TempTerminalConout->Link);
        gBS->FreePool(TempTerminalConout);
    }

    return Status;
}

// <AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Name:        TerminalCSReset
//
// Description: This function resets the text serial output device
//
// Input:       IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
//              IN BOOLEAN                         EV
//
//
// Output:  EFI_STATUS
//          EFI_SUCCESS - All serial devices were reset successfully
//          EFI_DEVICE_ERROR - Error occured during resetting the device
//
//
// Modified:
//
// Referrals:
//
// Notes:
//
//--------------------------------------------------------------------------
// <AMI_PHDR_END>
EFI_STATUS 
EFIAPI
ESATerminalCSReset(
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    IN BOOLEAN                         ExtendedVerification
)
{
    EFI_STATUS          Status;
    TERMINAL_CON_OUT    *TerminalConout;

    // Check the Linked list and verify it's not Empty

    if (IsListEmpty (&DListHeadPtr->Link)) {
       return EFI_DEVICE_ERROR;
    }

    // Get the First Node

    TerminalConout = (TERMINAL_CON_OUT*)GetFirstNode(&DListHeadPtr->Link);

    while( TerminalConout != DListHeadPtr ){

        // Validate the Terminal Handle is still Present
        Status = ESACheckTerminalNode(&TerminalConout);

        if (EFI_ERROR(Status)) {
            continue;
        }

       TerminalConout->SimpleOut->Reset(TerminalConout->SimpleOut,ExtendedVerification);

        // Get the Next Terminal Simple Textout
        TerminalConout = (TERMINAL_CON_OUT*)GetNextNode(&DListHeadPtr->Link,&TerminalConout->Link);
    }

    return Status;
}

// <AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Name:        TerminalCSOutString
//
// Description: This function writes a string to the serial output device.
//
// Input:       IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL   *This,
//              IN CHAR16                            *String
//
// Output:      EFI_STATUS
//              EFI_SUCCESS - function executed successfully
//
// Modified:
//
// Referrals:
//
// Notes:
//
//--------------------------------------------------------------------------
// <AMI_PHDR_END>
EFI_STATUS 
EFIAPI
ESATerminalCSOutString(
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    IN CHAR16 *String
)
{

    EFI_STATUS          Status;
    TERMINAL_CON_OUT    *TerminalConout;

    // Check the Linked list and verify it's not Empty

    if (IsListEmpty (&DListHeadPtr->Link)) {
       return EFI_DEVICE_ERROR;
    }

    // Get the First Node

    TerminalConout = (TERMINAL_CON_OUT*)GetFirstNode(&DListHeadPtr->Link);

    while( TerminalConout != DListHeadPtr ){

        // Validate the Terminal Handle is still Present
        Status = ESACheckTerminalNode(&TerminalConout);

        if (EFI_ERROR(Status)) {
            continue;
        }

        TerminalConout->SimpleOut->OutputString(TerminalConout->SimpleOut,String);

        // Get the Next Terminal Simple Textout
        TerminalConout = (TERMINAL_CON_OUT*)GetNextNode(&DListHeadPtr->Link,&TerminalConout->Link);
    }

    return Status;

}
// <AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Name: CSTestString
//
// Description:
//  This function tests whether all characters in String can be drawn on device
//
// Input:   
//  IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This - pointer to protocol instance
//  IN CHAR16 *String - pointer to string to test
//
// Output:
//      EFI_STATUS
//          EFI_SUCCESS - all characters can be drawn
//          EFI_UNSUPPORTED - there are characters that cannot be drawn
// 
// Modified:
//
// Referrals:
//
// Notes:
//
//-------------------------------------------------------------------------- 
// <AMI_PHDR_END>

EFI_STATUS 
EFIAPI
ESATerminalCSTestString( 
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This, 
    IN CHAR16                          *String
    )
{
    EFI_STATUS          Status;
    TERMINAL_CON_OUT    *TerminalConout;

    // Check the Linked list and verify it's not Empty

    if (IsListEmpty (&DListHeadPtr->Link)) {
       return EFI_DEVICE_ERROR;
    }

    // Get the First Node

    TerminalConout = (TERMINAL_CON_OUT*)GetFirstNode(&DListHeadPtr->Link);

    while( TerminalConout != DListHeadPtr ){

        // Validate the Terminal Handle is still Present
        Status = ESACheckTerminalNode(&TerminalConout);

        if (EFI_ERROR(Status)) {
            continue;
        }

        TerminalConout->SimpleOut->TestString(TerminalConout->SimpleOut,String);

        // Get the Next Terminal Simple Textout
        TerminalConout = (TERMINAL_CON_OUT*)GetNextNode(&DListHeadPtr->Link,&TerminalConout->Link);
    }

    return Status;

}



// <AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Name:        TerminalCSQueryMode
//
// Description: This function returns information about text mode referred by ModeNum
//
// Input:       IN  EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL	*This,
//              IN  UINTN                           ModeNum,
//
// Output:      EFI_STATUS
//                   EFI_SUCCESS - function executed successfully
//                   EFI_UNSUPPORTED - given mode unsupported
//                   EFI_DEVICE_ERROR - error occured during execution
//
// Modified:
//
// Referrals:
//
// Notes:
//
//--------------------------------------------------------------------------
// <AMI_PHDR_END>
EFI_STATUS 
EFIAPI
ESATerminalCSQueryMode(
    IN  EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    IN  UINTN                           ModeNum,
    OUT UINTN                           *Col,
    OUT UINTN                           *Row
)
{
    EFI_STATUS          Status;
    TERMINAL_CON_OUT    *TerminalConout;

    // Check the Linked list and verify it's not Empty

    if (IsListEmpty (&DListHeadPtr->Link)) {
       return EFI_DEVICE_ERROR;
    }

    // Get the First Node

    TerminalConout = (TERMINAL_CON_OUT*)GetFirstNode(&DListHeadPtr->Link);

    while( TerminalConout != DListHeadPtr ){

        // Validate the Terminal Handle is still Present
        Status = ESACheckTerminalNode(&TerminalConout);

        if (EFI_ERROR(Status)) {
            continue;
        }

        TerminalConout->SimpleOut->QueryMode(TerminalConout->SimpleOut,ModeNum, Col,Row);

        // Get the Next Terminal Simple Textout
        TerminalConout = (TERMINAL_CON_OUT*)GetNextNode(&DListHeadPtr->Link,&TerminalConout->Link);
    }

    return Status;

}
// <AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Name:        TerminalCSSetMode
//
// Description: This function is used to set the background and foreground color 
//              of all serial output devices.
//
// Input:       IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This
//              IN UINTN                           ModeNumber
//
// Output:      EFI_STATUS
//                  EFI_SUCCESS - attribute was changed successfully
//                  EFI_DEVICE_ERROR - device had an error
//                  EFI_UNSUPPORTED - attribute is not supported
//
// Modified:
//
// Referrals:
//
// Notes:
//
//--------------------------------------------------------------------------
// <AMI_PHDR_END>
EFI_STATUS 
EFIAPI
ESATerminalCSSetMode(
    IN  EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    IN  UINTN                           ModeNum
)
{
    EFI_STATUS          Status;
    TERMINAL_CON_OUT    *TerminalConout;

    // Check the Linked list and verify it's not Empty

    if (IsListEmpty (&DListHeadPtr->Link)) {
       return EFI_DEVICE_ERROR;
    }

    // Get the First Node

    TerminalConout = (TERMINAL_CON_OUT*)GetFirstNode(&DListHeadPtr->Link);

    while( TerminalConout != DListHeadPtr ){

        // Validate the Terminal Handle is still Present
        Status = ESACheckTerminalNode(&TerminalConout);

        if (EFI_ERROR(Status)) {
            continue;
        }

        TerminalConout->SimpleOut->SetMode(TerminalConout->SimpleOut,ModeNum);

        // Get the Next Terminal Simple Textout
        TerminalConout = (TERMINAL_CON_OUT*)GetNextNode(&DListHeadPtr->Link,&TerminalConout->Link);
    }

    return Status;

}

// <AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Name:        TerminalCSSetAttribute
//
// Description: This function is used to set the background and foreground color of all
//              serial output devices.
//
// Input:       IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This
//              IN UINTN                           Attribute
//
// Output:      EFI_STATUS
//                  EFI_SUCCESS - attribute was changed successfully
//                EFI_DEVICE_ERROR - device had an error
//                EFI_UNSUPPORTED - attribute is not supported
//
// Modified:
//
// Referrals:
//
// Notes:
//
//--------------------------------------------------------------------------
// <AMI_PHDR_END>
EFI_STATUS 
EFIAPI
ESATerminalCSSetAttribute(
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    IN UINTN                           Attribute
)
{
    EFI_STATUS          Status;
    TERMINAL_CON_OUT    *TerminalConout;

    // Check the Linked list and verify it's not Empty

    if (IsListEmpty (&DListHeadPtr->Link)) {
       return EFI_DEVICE_ERROR;
    }

    // Get the First Node

    TerminalConout = (TERMINAL_CON_OUT*)GetFirstNode(&DListHeadPtr->Link);

    while( TerminalConout != DListHeadPtr ){

        // Validate the Terminal Handle is still Present
        Status = ESACheckTerminalNode(&TerminalConout);

        if (EFI_ERROR(Status)) {
            continue;
        }

        TerminalConout->SimpleOut->SetAttribute(TerminalConout->SimpleOut,Attribute);

        // Get the Next Terminal Simple Textout
        TerminalConout = (TERMINAL_CON_OUT*)GetNextNode(&DListHeadPtr->Link,&TerminalConout->Link);
    }

    return Status;

}

// <AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Name:        TerminalCSClearScreen
//
// Description: This function is used to clear the screen of all serial  output device.
//
// Input:       IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL	*This
//
// Output:      EFI_STATUS
//
// Modified:
//
// Referrals:
//
// Notes:
//
//--------------------------------------------------------------------------
// <AMI_PHDR_END>
EFI_STATUS  
EFIAPI
ESATerminalCSClearScreen(
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL  *This
)
{

    EFI_STATUS          Status;
    TERMINAL_CON_OUT    *TerminalConout;

    // Check the Linked list and verify it's not Empty

    if (IsListEmpty (&DListHeadPtr->Link)) {
       return EFI_DEVICE_ERROR;
    }

    // Get the First Node

    TerminalConout = (TERMINAL_CON_OUT*)GetFirstNode(&DListHeadPtr->Link);

    while( TerminalConout != DListHeadPtr ){

        // Validate the Terminal Handle is still Present
        Status = ESACheckTerminalNode(&TerminalConout);

        if (EFI_ERROR(Status)) {
            continue;
        }

        TerminalConout->SimpleOut->ClearScreen(TerminalConout->SimpleOut);

        // Get the Next Terminal Simple Textout
        TerminalConout = (TERMINAL_CON_OUT*)GetNextNode(&DListHeadPtr->Link,\
                                                        &TerminalConout->Link);
    }

    return Status;

}

// <AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Name:        TerminalCSSetCursorPosition
//
// Description: This function is used to set the cursor position to serial output devices.
//
// Input:       IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL  *This
//              IN UINTN                            Column
//              IN UINTN                            Row
//
//
// Output:      EFI_STATUS
//                  EFI_SUCCESS - function executed successfully
//                  EFI_DEVICE_ERROR - error occured during execution
//                  EFI_UNSUPPORTED - given position cannot be set
//
// Modified:
//
// Referrals:
//
// Notes:
//
//--------------------------------------------------------------------------
// <AMI_PHDR_END>
EFI_STATUS 
EFIAPI
ESATerminalCSSetCursorPosition(
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    IN UINTN                           Column,
    IN UINTN                           Row
)
{
    EFI_STATUS          Status;
    TERMINAL_CON_OUT    *TerminalConout;

    // Check the Linked list and verify it's not Empty

    if (IsListEmpty (&DListHeadPtr->Link)) {
       return EFI_DEVICE_ERROR;
    }

    // Get the First Node

    TerminalConout = (TERMINAL_CON_OUT*)GetFirstNode(&DListHeadPtr->Link);

    while( TerminalConout != DListHeadPtr ){

        // Validate the Terminal Handle is still Present
        Status = ESACheckTerminalNode(&TerminalConout);

        if (EFI_ERROR(Status)) {
            continue;
        }

        TerminalConout->SimpleOut->SetCursorPosition(\
                                            TerminalConout->SimpleOut,\
                                            Column,Row);

        // Get the Next Terminal Simple Textout
        TerminalConout = (TERMINAL_CON_OUT*)GetNextNode(&DListHeadPtr->Link,\
                                                        &TerminalConout->Link);
    }

    return Status;

}

// <AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Name:        TerminalCSEnableCursor
//
// Description: This function is used to Enable or Disable the Cursor on
//              serial output devices.
//
// Input:       IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL  *This
//              IN BOOLEAN                          Visible
//
// Output:      EFI_STATUS
//                  EFI_SUCCESS - function executed successfully
//                  EFI_DEVICE_ERROR - error occured during execution
//
// Modified:
//
// Referrals:
//
// Notes:
//
//--------------------------------------------------------------------------
// <AMI_PHDR_END>
EFI_STATUS  
EFIAPI
ESATerminalCSEnableCursor(
   IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
   IN BOOLEAN Visible
)
{
    EFI_STATUS          Status;
    TERMINAL_CON_OUT    *TerminalConout;

    // Check the Linked list and verify it's not Empty

    if (IsListEmpty (&DListHeadPtr->Link)) {
       return EFI_DEVICE_ERROR;
    }

    // Get the First Node

    TerminalConout = (TERMINAL_CON_OUT*)GetFirstNode(&DListHeadPtr->Link);

    while( TerminalConout != DListHeadPtr ){

        // Validate the Terminal Handle is still Present
        Status = ESACheckTerminalNode(&TerminalConout);

        if (EFI_ERROR(Status)) {
            continue;
        }

       TerminalConout->SimpleOut->EnableCursor(TerminalConout->SimpleOut,Visible);
           

        // Get the Next Terminal Simple Textout
        TerminalConout = (TERMINAL_CON_OUT*)GetNextNode(&DListHeadPtr->Link,&TerminalConout->Link);
    }

    return Status;

}

// <AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Name:        SetModeHook
//
// Description: This is an hook function for setmode
//              
//
// Input:       IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This
//              IN UINTN                           ModeNumber
//
// Output:      EFI_STATUS
//                  EFI_SUCCESS - Original SetMode Function is restored 
//
// Modified:
//
// Referrals:
//
// Notes:
//
//--------------------------------------------------------------------------
// <AMI_PHDR_END>
EFI_STATUS 
EFIAPI
ESASetModeHook(
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    IN UINTN                            ModeNumber
)
{
       This->SetMode = OrgSetMode;
       return EFI_SUCCESS;

}


// <AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Name:        DeleteLists
//
// Description: This function deallocates the memory used for maintaining the
//              terminal consplitter.
//              
//
// Input:       NONE
//
// Output:      NONE
//
//--------------------------------------------------------------------------
// <AMI_PHDR_END>


VOID ESADeleteLists()
{
    TERMINAL_CON_OUT    *ConOutEntry;


    if (DListHeadPtr != NULL) {
        while (!IsListEmpty (&DListHeadPtr->Link)) {
            ConOutEntry = BASE_CR (DListHeadPtr->Link.ForwardLink, TERMINAL_CON_OUT, Link);
            ConOutEntry =(TERMINAL_CON_OUT *)DListHeadPtr->Link.ForwardLink;
            RemoveEntryList (&ConOutEntry->Link);
            gBS->FreePool (ConOutEntry);
        }
        gBS->FreePool (DListHeadPtr);
        DListHeadPtr=NULL;
    }
}


// <AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Name:        CloseEventsandLists
//
// Description: This function closes the events created and calls deletelists()
//              to deallocate the memory used for maintaining the terminal consplitter.
//
// Input:       NONE
//
// Output:      NONE
//
//--------------------------------------------------------------------------
// <AMI_PHDR_END>

VOID ESACloseEventsandLists()
{
    EFI_STATUS Status;
    if (CallBackEvt != NULL) {
	    Status = gBS->CloseEvent(CallBackEvt);
	    if(!EFI_ERROR(Status))
            CallBackEvt =NULL;
    }
   
    ESADeleteLists();
}
