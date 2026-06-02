//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//<AMI_FHDR_START>
//
// Name:        TerminalCSOut.h [PostRedirect.h]
//
// Description:	This file contains the function declaration. 
//    
//<AMI_FHDR_END>
//**********************************************************************
#ifndef __TerminalCSOut__H__
#define __TerminalCSOut__H__
#ifdef __cplusplus
extern "C" {
#endif

#include <AmiDxeLib.h>
#include <Token.h>
#include <Protocol/SerialIo.h>
#include <Protocol/SimpleTextOut.h>
#include <Protocol/SimpleTextIn.h>
#include <Protocol/SimpleTextInEx.h>
#include <Protocol/DevicePath.h>
#include <Protocol/AmiKeycode.h>

typedef struct _TERMINAL_CON_OUT {
    EFI_LIST_ENTRY Link;    
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *SimpleOut;
    AMI_EFIKEYCODE_PROTOCOL *KeycodeIn;
    EFI_HANDLE Handle;
}TERMINAL_CON_OUT;


VOID 
EFIAPI
ESASimpleTextOutCallBack(
    EFI_EVENT Event,
    VOID *Context
);


VOID MemSet(
    VOID* pBuffer, 
    UINTN Size, 
    UINT8 Value
);

EFI_STATUS  ESACreateTerminalSimpleOutList(
);                                 

EFI_STATUS ESACheckTerminalNode(
    IN TERMINAL_CON_OUT **TerminalConOut
);

EFI_STATUS 
EFIAPI
ESATerminalCSReset(
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    IN BOOLEAN                         ExtendedVerification
);

EFI_STATUS 
EFIAPI
ESATerminalCSOutString(
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    IN CHAR16 *String
);

EFI_STATUS 
EFIAPI
ESATerminalCSTestString( 
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This, 
    IN CHAR16                          *String
    );

EFI_STATUS 
EFIAPI
ESATerminalCSQueryMode(
    IN  EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    IN  UINTN                           ModeNum,
    OUT UINTN                           *Col,
    OUT UINTN                           *Row
);

EFI_STATUS 
EFIAPI
ESATerminalCSSetMode(
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL  *This,
    IN UINTN                            ModeNumber
);

EFI_STATUS 
EFIAPI
ESATerminalCSSetAttribute(
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    IN UINTN                           Attribute
);

EFI_STATUS  
EFIAPI
ESATerminalCSClearScreen(
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL  *This
);

EFI_STATUS 
EFIAPI
ESATerminalCSSetCursorPosition(
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    IN UINTN                           Column,
    IN UINTN                           Row
);

EFI_STATUS  
EFIAPI
ESATerminalCSEnableCursor(
   IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
   IN BOOLEAN Visible
);


EFI_STATUS 
EFIAPI
ESASetModeHook(
    IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    IN UINTN                            ModeNumber
);


VOID ESADeleteLists();

VOID ESACloseEventsandLists();

#ifdef __cplusplus
}
#endif
#endif
