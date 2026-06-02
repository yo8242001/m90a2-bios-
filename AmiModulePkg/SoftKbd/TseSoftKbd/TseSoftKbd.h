//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file TseSoftKbd.h
    Header File for TseSoftKeyboard Driver 

**/

#ifndef _TSESOFTKBD_H_
#define _TSESOFTKBD_H_

//---------------------------------------------------------------------------

#include "AmiDxeLib.h"
#include "Token.h"
#include "Include/Protocol/SoftKbdProtocol.h"
#if DYNAMIC_ALPHABET_KEY
#include <MdePkg/Include/Protocol/HiiDatabase.h>
#include <TseCommon.h>
#include <MdePkg/Include/Protocol/HiiFont.h>

//---------------------------------------------------------------------------

#define FONT_1 01
#define FONT_2 02
#define FONT_3 03
#define FONT_4 04

/*#define VA_LIST va_list
#define VA_START va_start
#define VA_ARG va_arg
#define VA_END va_end*/
#endif

extern EFI_BOOT_SERVICES *gBS;
extern EFI_SYSTEM_TABLE *gST;

VOID ActivateSoftKeyboard (
    EFI_EVENT Event,
    VOID      *Context
);

VOID DeActivateSoftKeyboard (
    EFI_EVENT Event,
    VOID      *Context
);

VOID TSESoftKbdInit(
);

VOID TSESoftKbdDeactivate(
);

VOID TSESoftKbdDrawActDeactButton(
);

VOID TSESoftKbdActivate(
);

#if DYNAMIC_ALPHABET_KEY
typedef struct _APP_FONT_TABLE {
    UINT8       FontID;
    CHAR16      *FontName;
    CHAR16      *FontFileName;
    UINT16      FontSize;
    UINT32      FontStyle;
    EFI_GUID    InfGUID;
    EFI_GUID    PkgGUID;
    CHAR8       *GlyphWidthCache;
    UINT8       *FontData;
} APP_FONT_TABLE;

EFI_STATUS TSEGetFontData(EFI_GUID PkgGUID, UINT8 **pFontData);
#endif
#endif /* _TSESOFTKBD_H_ */

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
