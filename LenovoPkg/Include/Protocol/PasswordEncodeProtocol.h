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
//<AMI_FHDR_START>
//
// Name:	LmPassword.h
//
// Description:	
//
//<AMI_FHDR_END>
//*****************************************************************************
#ifndef _PASSWORD_ENCODE_PROTOCOL_H_
#define _PASSWORD_ENCODE_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif

#include "EFI.h"
#include "token.h"

#define VALID_PAP_POP_LENGTH        ( RANDOM_NUMBER_LEN + PW_ASSETID_LENGTH ) //8+12 
#define VALID_HDP_LENGTH            ( HDD_SERIAL_NUMBER_LENGTH + PW_ASSETID_LENGTH )  //20+12

//===================================================================================
//  Related password encode service type had defined in LmService.h
//#include <LmService.h>
//===================================================================================

#define EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL_GUID \
	{0x9c146b6c, 0xbb96, 0x4a46, 0x92, 0xda, 0xdb, 0xe1, 0x8e, 0xba, 0x1e, 0xda}
    // {9C146B6C-BB96-4a46-92DA-DBE18EBA1EDA}

#define EFI_LENOVO_PASSWORD_ENCODE_SMM_PROTOCOL_GUID \
  {0xF1B3A996, 0x612E, 0x443D, 0xA9, 0x85, 0xB4, 0x70, 0x0E, 0x57, 0xE4, 0xF2}

// {405EF37F-F462-4518-9CFD-5313A9B9A3EC}
//0x405ef37f, 0xf462, 0x4518, 0x9c, 0xfd, 0x53, 0x13, 0xa9, 0xb9, 0xa3, 0xec);
#define EFI_LENOVO_PASSWORD_ENCODE_TSE_PROTOCOL_GUID \
  {0x405ef37f, 0xf462, 0x4518, 0x9c, 0xfd, 0x53, 0x13, 0xa9, 0xb9, 0xa3, 0xec}

#pragma pack(push,1)

typedef struct _EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL;


typedef UINT32 (EFIAPI *EFI_LENOVO_PASSWROD_STATUS)();

//Hard disk password and other kinds of passwords 
//like pap & pop are all need two times encoding 
//And EFI_LENOVO_PASSWORD_ENCODE are the first stage for 
//password encoding .
//And if HDp and POP are the same , the encoding results after
//this stage should be the same .
typedef EFI_STATUS (EFIAPI *EFI_LENOVO_PASSWORD_ENCODE) (
    IN      CHAR16      *Password,
    IN      UINTN       PasswordSize,
    IN OUT  UINT8       *HashResult,
    IN      UINTN       HashResultSize
);

// The second stage for PAPPOP kinds of password encoding
typedef EFI_STATUS (EFIAPI *EFI_LENOVO_PAPPOP_ENCODE_2) (
    IN      UINT8      *pHashedBuffer,
    IN      UINTN       HashedBufferSize,
    IN OUT  UINT8       *HashResult,
    IN      UINTN       HashResultSize
);

typedef EFI_STATUS (EFIAPI *EFI_LENOVO_PASSWORD_256HASH) (
  IN        UINT8    *String,
  IN        UINTN    Size,
  IN OUT    UINT8    *Result,
  IN        UINTN    ResultSize
);

//EFI_LENOVO_PAPPOP_ENCODE includes both two stages of 
//PAP&POP password encoding .
typedef EFI_STATUS (EFIAPI *EFI_LENOVO_PAPPOP_ENCODE) (
    IN      CHAR16      *Password,
    IN      UINTN       PasswordSize,
    IN OUT  UINT8       *HashResult,
    IN      UINTN       HashResultSize
);

//The second stage for HDD password encoding 
typedef EFI_STATUS (EFIAPI *EFI_LENOVO_HDP_ENCODE) (
    IN      CHAR8       *HddPasswordBuffer,
    IN      UINTN       BufferSize,
    IN      UINT8       *HddSerialNumber,
    IN OUT  UINT8       *HashResult,
    IN      UINTN       HashResultSize
);

typedef EFI_STATUS (EFIAPI *EFI_LENOVO_COMPUTE_BUFFER_CRC) (
	IN UINT8 *Buffer, IN UINT32 Length, OUT UINT16 *Crc16Value
);

/**
    EfiLenovoStrongPasswordCheck
        Function to validates password input from user against minimum length and strong password policy.

    @param Password      - Input password given by user.
    @param PasswordSize  - Length of the password (not including the null-terminator)
    
    @retval EFI_STATUS
    EFI_SUCCESS - If the password entered meets the requirement of minimum length or strong password setting.
    EFI_UNSUPPORTED - If the password entered doesn't meet the requirement of minimum length or strong password setting.
    EFI_INVALID_PARAMETER - If the password buffer is NULL.
    
**/
typedef EFI_STATUS (EFIAPI *EFI_LENOVO_STRONG_PASSWORD_CHECK) (
    IN      CHAR16      *Password,
    IN      UINTN       PasswordSize
);

typedef EFI_STATUS (EFIAPI *LNV_PASSWORD_GET_VARIABLE)(
    IN     CHAR16                      *VariableName,
    IN     EFI_GUID                    *VendorGuid,
    OUT    UINT32                      *Attributes,    OPTIONAL
    IN OUT UINTN                       *DataSize,
    OUT    VOID                        *Data           OPTIONAL
);

struct _EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL {
    EFI_LENOVO_PASSWROD_STATUS      EFILenovoPasswordStatus;
    EFI_LENOVO_PASSWORD_ENCODE      EfiLenovoPasswordEncode;
    EFI_LENOVO_PAPPOP_ENCODE        EfiLenovoPapPopEncode;
    EFI_LENOVO_HDP_ENCODE           EfiLenovoHdpEncode;
    EFI_LENOVO_COMPUTE_BUFFER_CRC   ComputeBufferCRC; 
    EFI_LENOVO_PAPPOP_ENCODE_2		EfiLenovoPapPopEncode2;
    EFI_LENOVO_PASSWORD_256HASH		EfiLenovoPasswordSha256Hash;
	EFI_LENOVO_STRONG_PASSWORD_CHECK    EfiLenovoStrongPasswordCheck;
    LNV_PASSWORD_GET_VARIABLE           GetVariable;
};


#pragma pack(pop)

extern  EFI_GUID gEfiLenovoPasswordEncodeProtocolGuid;
extern  EFI_GUID gEfiLenovoPasswordEncodeSmmProtocolGuid;
extern  EFI_GUID gEfiLenovoPasswordEncodeTseProtocolGuid;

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
