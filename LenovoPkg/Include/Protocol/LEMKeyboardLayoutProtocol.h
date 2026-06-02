//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2019  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//<AMI_FHDR_START>
//
// Name:	LEMKeyboardLayoutProtocol.h
//
// Description:	
//
//<AMI_FHDR_END>
//*****************************************************************************
#ifndef __LEM_KEYBOARD_LAYOUT_PROTOCOL__H__
#define __LEM_KEYBOARD_LAYOUT_PROTOCOL__H__
#ifdef __cplusplus
extern "C" {
#endif

#include "EFI.h"

#define LEM_KEYBOARD_LAYOUT_PROTOCOL_GUID \
  { \
    0x97e05f73, 0xb45b, 0x4415, {0x8d, 0x84, 0xb6, 0xec, 0x89, 0x9f, 0x91, 0xdd} \
  }

#pragma pack(push,1)

typedef struct _LEM_KEYBOARD_LAYOUT_PROTOCOL LEM_KEYBOARD_LAYOUT_PROTOCOL;

typedef BOOLEAN (EFIAPI *LENOVO_KEYBOARD_LAYOUT_SUPPORTED) (
    IN LEM_KEYBOARD_LAYOUT_PROTOCOL      *This
);

typedef EFI_STRING (EFIAPI *LENOVO_GET_KEYBOARD_LAYOUT_LANGUAGE) (
    IN LEM_KEYBOARD_LAYOUT_PROTOCOL      *This
);

typedef EFI_STATUS (EFIAPI *LENOVO_GET_KEYBOARD_LAYOUT) (
    IN LEM_KEYBOARD_LAYOUT_PROTOCOL      *This,
    IN OUT  UINT16                       *SetupKeyboardLayout
);

typedef EFI_STATUS (EFIAPI *LENOVO_SET_KEYBOARD_LAYOUT) (
    IN LEM_KEYBOARD_LAYOUT_PROTOCOL      *This,
    IN      UINT16                       NewKeyboardLayout,
    IN OUT  UINT16                       *OldKeyboardLayout
);

struct _LEM_KEYBOARD_LAYOUT_PROTOCOL {
    LENOVO_KEYBOARD_LAYOUT_SUPPORTED             LenovoKeyboardLayoutSupported;
    LENOVO_GET_KEYBOARD_LAYOUT_LANGUAGE          LenovoGetKeyboardLayoutLang;
    LENOVO_GET_KEYBOARD_LAYOUT                   LenovoGetSetupKeyboardLayout;
    LENOVO_SET_KEYBOARD_LAYOUT                   LenovoSetKeyboardLayout;
};

#pragma pack(pop)

extern  EFI_GUID gLenovoKeyboardLayoutProtocolGuid;

#ifdef __cplusplus
}
#endif
#endif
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
