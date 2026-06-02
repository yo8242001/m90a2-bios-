//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**        5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093         **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//

/** @file LenovoSmbios.h
    Lenovo Smbios Header file.

**/

#ifndef _LENOVO_SMBIOS_H_
#define _LENOVO_SMBIOS_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------ 
#pragma pack(1)

#define LENOVO_SMBIOS_PROTOCOL_GUID    {0xf670f9d2, 0x19f0, 0x4254, 0xaf, 0xe1, 0x69, 0x30, 0xe4, 0xd7, 0x68, 0xc5}


//**********************************************************************//
// Lenovo Smbios Protocol
//**********************************************************************//
typedef struct _LENOVO_SMBIOS_PROTOCOL LENOVO_SMBIOS_PROTOCOL;

typedef
EFI_STATUS
(EFIAPI *CUT_OFF_STRING_TO_LIMITED_LENGTH)(
   IN CONST LENOVO_SMBIOS_PROTOCOL *This,
   IN       UINT8                  Type,
   IN       UINT8                  Instance,
   IN       UINTN                  StringNumber,
   IN       UINTN                  Length
);

typedef struct _LENOVO_SMBIOS_PROTOCOL{
    CUT_OFF_STRING_TO_LIMITED_LENGTH    CutOffStringToLimitedLength;
};

#pragma pack()

//**********************************************************************//
// LENOVO SMBIOS Functions
//**********************************************************************//

EFI_STATUS
CutOffStringToLimitedLength(
    IN CONST LENOVO_SMBIOS_PROTOCOL *This,
    IN       UINT8                  Type,
    IN       UINT8                  Instance,
    IN       UINTN                  StringNumber,
    IN       UINTN                  Length
);

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gLenovoSmbiosProtocolGuid;

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**        5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093         **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
