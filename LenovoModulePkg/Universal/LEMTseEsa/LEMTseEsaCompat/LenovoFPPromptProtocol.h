//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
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
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:	LenovoPassword.h
//
// Description:	
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _LENOVO_FINGERPRINT_PROMPT_PROTOCOL_H_
#define _LENOVO_FINGERPRINT_PROMPT_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif

#include <Token.h>


#define LENOVO_FP_PROMPT_SCAN_FINGER 0x0000
#define LENOVO_FP_PROMPT_AUTENTICATED 0x0001
#define LENOVO_FP_PROMPT_ERROR 0x0002

#define LENOVO_FINGERPRINT_PROMPT_PROTOCOL_GUID \
    { 0x519daaf1, 0x1b2d, 0x4543, 0xac, 0xab, 0x09, 0xbe, 0x69, 0x39, 0xe5, 0x02 }

#define LENOVO_FINGERPRINT_AUTHENTICATED_LOGO_GUID \
    { 0xa489bbbe, 0x34a7, 0x4aa1, 0xb5, 0xd1, 0x71, 0xf8, 0xc8, 0x56, 0x4d, 0x16 }

#define LENOVO_FINGERPRINT_ERROR_LOGO_GUID \
    { 0xae7307de, 0xf72a, 0x4605, 0xb7, 0xe7, 0xc2, 0xc4, 0x9f, 0xc6, 0xd8, 0x29 }

#define LENOVO_FINGERPRINT_SCAN_FINGER_LOGO_GUID \
    { 0x123a578c, 0xca2a, 0x4eaa, 0x97, 0x72, 0x0, 0x8b, 0x57, 0xb0, 0x48, 0x83 }

#pragma pack(push,1)

typedef struct _LENOVO_FINGERPRINT_PROMPT_PROTOCOL    LENOVO_FINGERPRINT_PROMPT_PROTOCOL;

typedef EFI_STATUS  (EFIAPI *LENOVO_FP_PROMPT_DRAW ) (
    IN LENOVO_FINGERPRINT_PROMPT_PROTOCOL *This,
    IN UINTN PromptId, // Prompt ID
    IN INTN X, // Offset from the left edge
    IN INTN Y // Offset from the top edge
);

typedef struct _LENOVO_FINGERPRINT_PROMPT_PROTOCOL {
    LENOVO_FP_PROMPT_DRAW DrawPrompt; // Draw
};

#pragma pack(pop)

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
