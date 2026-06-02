//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include <DXE.h>
#include "token.h"
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AMIVfr.h>
#include <Setup.h>
#include <Protocol\SimpleTextin.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <Protocol\AssetIdProtocol.h>
#include <Library\SHA256Lib.h>
#include <Library\SM3Lib.h>
#include <Library\OEMEMLib.h>
#include <AssetIDLib.H>
#include <GenericVar.h>
#include "PasswordEncodeLcl.h"


//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#define STRONG_PASSWORD_MIN_LENGTH     8
#define PASSWORD_MIN_LENGTH            1
#define CharIsUpper(c) ((c >= L'A') && (c <= L'Z'))
#define CharIsLower(c) ((c >= L'a') && (c <= L'z'))
#define CharIsNumeric(c) ((c >= L'0') && (c <= L'9'))

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
UINT32
EfiLenovoPasswordStatusFunction();

EFI_STATUS
EfiLenovoPasswordEncodeFunction (
    IN      CHAR16      *Password,
    IN      UINTN       PasswordSize,
    IN OUT  UINT8       *HashResult,
    IN      UINTN       HashResultSize
);

EFI_STATUS
EfiLenovoPapPopEncodeFunction (
    IN      CHAR16      *Password,
    IN      UINTN       PasswordSize,
    IN OUT  UINT8       *HashResult,
    IN      UINTN       HashResultSize
);

EFI_STATUS
EfiLenovoHdpEncodeFunction (
    IN      CHAR8       *HdpInAsset,
    IN      UINTN       HdpInAssetSize,
    IN      UINT8       *HddSerialNumber,
    IN OUT  UINT8       *HashResult,
    IN      UINTN       HashResultSize
);

EFI_STATUS
EfiLenovoPapPopEncodeFunction2(
    IN      UINT8      *pHashedBuffer,
    IN      UINTN       HashedBufferSize,
    IN OUT  UINT8       *HashResult,
    IN      UINTN       HashResultSize
);

EFI_STATUS 
EfiLenovoStrongPasswordCheckFunction (
    IN      CHAR16      *Password,
    IN      UINTN       PasswordSize
);

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_LENOVO_ASSETID_PROTOCOL *gAssetIdProtocol = NULL;
UINT8	LmRandomNumber[RANDOM_NUMBER_LEN];


//EfiKey  UniCode  Shift+Unicode  PS2Scancode   
static 
UINT8	EfiKey_LegacyScan[][4]=
{
    EfiKeyC1,       'a',    'A',    0x1e,   // 0x04
    EfiKeyB5,       'b',    'B',    0x30,   // 0x05
    EfiKeyB3,       'c',    'C',    0x2e,   // 0x06
    EfiKeyC3,       'd',    'D',    0x20,   // 0x07
    EfiKeyD3,       'e',    'E',    0x12,   // 0x08
    EfiKeyC4,       'f',    'F',    0x21,   // 0x09
    EfiKeyC5,       'g',    'G',    0x22,   // 0x0A
    EfiKeyC6,       'h',    'H',    0x23,   // 0x0B
    EfiKeyD8,       'i',    'I',    0x17,   // 0x0C
    EfiKeyC7,       'j',    'J',    0x24,   // 0x0D
    EfiKeyC8,       'k',    'K',    0x25,   // 0x0E
    EfiKeyC9,       'l',    'L',    0x26,   // 0x0F
    EfiKeyB7,       'm',    'M',    0x32,   // 0x10
    EfiKeyB6,       'n',    'N',    0x31,   // 0x11
    EfiKeyD9,       'o',    'O',    0x18,   // 0x12
    EfiKeyD10,      'p',    'P',    0x19,   // 0x13
    EfiKeyD1,       'q',    'Q',    0x10,   // 0x14
    EfiKeyD4,       'r',    'R',    0x13,   // 0x15
    EfiKeyC2,       's',    'S',    0x1f,   // 0x16
    EfiKeyD5,       't',    'T',    0x14,   // 0x17
    EfiKeyD7,       'u',    'U',    0x16,   // 0x18
    EfiKeyB4,       'v',    'V',    0x2f,   // 0x19
    EfiKeyD2,       'w',    'W',    0x11,   // 0x1A
    EfiKeyB2,       'x',    'X',    0x2d,   // 0x1B
    EfiKeyD6,       'y',    'Y',    0x15,   // 0x1C
    EfiKeyB1,       'z',    'Z',    0x2c,   // 0x1D
    EfiKeyE1,       '1',    '!',    0x02,   // 0x1E
    EfiKeyE2,       '2',    '@',    0x03,   // 0x1F
    EfiKeyE3,       '3',    '#',    0x04,   // 0x20
    EfiKeyE4,       '4',    '$',    0x05,   // 0x21
    EfiKeyE5,       '5',    '%',    0x06,   // 0x22
    EfiKeyE6,       '6',    '^',    0x07,   // 0x23
    EfiKeyE7,       '7',    '&',    0x08,   // 0x24
    EfiKeyE8,       '8',    '*',    0x09,   // 0x25
    EfiKeyE9,       '9',    '(',    0x0a,   // 0x26
    EfiKeyE10,      '0',    ')',    0x0b,   // 0x27
    EfiKeyEnter,       0x0d,   0x0d,   0x1c,   // 0x28   Enter
    EfiKeyEsc,         0x00,   0x00,   0x01,   // 0x29   Esc
    EfiKeyBackSpace,   0x08,   0x08,   0x0e,   // 0x2A   Backspace
    EfiKeyTab,         0x09,   0x09,   0x0f,   // 0x2B   Tab
    EfiKeySpaceBar,    ' ',    ' ',    0x39,   // 0x2C   Spacebar
    EfiKeyE11,         '-',    '_',    0x0c,   // 0x2D
    EfiKeyE12,         '=',    '+',    0x0d,   // 0x2E
    EfiKeyD11,         '[',    '{',    0x1a,   // 0x2F
    EfiKeyD12,         ']',    '}',    0x1b,   // 0x30
    EfiKeyD13,         '\\',   '|',    0x2b,   // 0x31
    EfiKeyC12,         '\\',   '|',    0x2b,   // 0x32  Keyboard Non-US # and ~
    EfiKeyC10,         ';',    ':',    0x27,   // 0x33
    EfiKeyC11,         '\'',   '"',    0x28,   // 0x34
    EfiKeyE0,          '`',    '~',    0x29,   // 0x35  Keyboard Grave Accent and Tlide
    EfiKeyB8,          ',',    '<',    0x33,   // 0x36
    EfiKeyB9,          '.',    '>',    0x34,   // 0x37
    EfiKeyB10,         '/',    '?',    0x35,   // 0x38
    EfiKeyCapsLock,    0x00,   0x00,   0x00,   // 0x39   CapsLock
    EfiKeyF1,          0x00,   0x00,   0x3b,   // 0x3A
    EfiKeyF2,          0x00,   0x00,   0x3c,   // 0x3B
    EfiKeyF3,          0x00,   0x00,   0x3d,   // 0x3C
    EfiKeyF4,          0x00,   0x00,   0x3e,   // 0x3D
    EfiKeyF5,          0x00,   0x00,   0x3f,   // 0x3E
    EfiKeyF6,          0x00,   0x00,   0x40,   // 0x3F
    EfiKeyF7,          0x00,   0x00,   0x41,   // 0x40
    EfiKeyF8,          0x00,   0x00,   0x42,   // 0x41
    EfiKeyF9,          0x00,   0x00,   0x43,   // 0x42
    EfiKeyF10,         0x00,   0x00,   0x44,   // 0x43
    EfiKeyF11,         0x00,   0x00,   0x85,   // 0x44   F11
    EfiKeyF12,         0x00,   0x00,   0x86,   // 0x45   F12
    EfiKeyPrint,       0x00,   0x00,   0x00,   // 0x46   PrintScreen
    EfiKeySLck,        0x00,   0x00,   0x00,   // 0x47   Scroll Lock
    EfiKeyPause,       0x00,   0x00,   0x00,   // 0x48   Pause
    EfiKeyIns,         0x00,   0x00,   0x52,   // 0x49
    EfiKeyHome,        0x00,   0x00,   0x47,   // 0x4A
    EfiKeyPgUp,        0x00,   0x00,   0x49,   // 0x4B
    EfiKeyDel,         0x00,   0x00,   0x53,   // 0x4C
    EfiKeyEnd,         0x00,   0x00,   0x4f,   // 0x4D
    EfiKeyPgDn,        0x00,   0x00,   0x51,   // 0x4E
    EfiKeyRightArrow,  0x00,   0x00,   0x4d,   // 0x4F
    EfiKeyLeftArrow,   0x00,   0x00,   0x4b,   // 0x50
    EfiKeyDownArrow,   0x00,   0x00,   0x50,   // 0x51
    EfiKeyUpArrow,     0x00,   0x00,   0x48,   // 0x52
    EfiKeyNLck,        0x00,   0x00,   0x00,   // 0x53   NumLock
    EfiKeySlash,       '/',    '/',    0x35,   // 0x54
    EfiKeyAsterisk,    '*',    '*',    0x37,   // 0x55
    EfiKeyMinus,       '-',    '-',    0x4a,//0x4a,   // 0x56       //scan 0x4a
    EfiKeyPlus,        '+',    '+',    0x4e,//0x4e,   // 0x57       //scan 0x4e
    EfiKeyEnter,       0x0d,   0x0d,   0x1c,   		  // 0x58
    EfiKeyOne,         '1',    '1',    0x02, //0x4f,//0x02,   // 0x59       //scan 0x4f
    EfiKeyTwo,         '2',    '2',    0x03, //0x50,//0x03,   // 0x5A		//scan 0x50		
    EfiKeyThree,       '3',    '3',    0x04, //0x51,//0x04,   // 0x5B		//scan 0x51	
    EfiKeyFour,        '4',    '4',    0x05, //0x4b,//0x05,   // 0x5C		//scan 0x4b	
    EfiKeyFive,        '5',    '5',    0x06, //0x4c,//0x06,   // 0x5D		//scan 0x4c	
    EfiKeySix,         '6',    '6',    0x07, //0x4d,//0x07,   // 0x5E		//scan 0x4d	
    EfiKeySeven,       '7',    '7',    0x08, //0x47,//0x08,   // 0x5F		//scan 0x47	
    EfiKeyEight,       '8',    '8',    0x09, //0x48,//0x09,   // 0x60		//scan 0x48	
    EfiKeyNine,        '9',    '9',    0x0a, //0x49,//0x0a,   // 0x61		//scan 0x49	
    EfiKeyZero,        '0',    '0',    0x0b, //0x52,//0x0b,   // 0x62		//scan 0x52	
    EfiKeyPeriod,      '.',    '.',    0x53, //0x53,   // 0x63		//scan 0x53	
    EfiKeyD13,         '\\',   '|',    0x2b,   // 0x64 Keyboard Non-US \ and |
    0,                0x00,    0x00,   0x00,   // 0x65 Keyboard Application
    0,                0x00,    0x00,   0x00,   // 0x66 Keyboard Power
    0,                '=' ,    '=',    0x0d    // 0x67 Keypad =
};

EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL gEfiLenovoPasswordEncode = {
    EfiLenovoPasswordStatusFunction,
	EfiLenovoPasswordEncodeFunction,
	EfiLenovoPapPopEncodeFunction,
	EfiLenovoHdpEncodeFunction,
	LenovoCRC16,
	EfiLenovoPapPopEncodeFunction2,
	Sha256Hash,
	EfiLenovoStrongPasswordCheckFunction,
    LenovoPasswordGetVariable
};

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Get Password Encryption Algorithm
        
    @param UINT8 *EncryptionAlgorithm
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
PasswordEncryptionAlgorithm(
    IN        UINT8    *String,
    IN        UINTN    Size,
    IN OUT    UINT8    *Result,
    IN        UINTN    ResultSize
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    SETUP_DATA          SetupData;
    EFI_GUID            SetupGuid  = SETUP_GUID;
    UINTN               SetupSize = sizeof(SETUP_DATA); 
    UINT8               EncryptionAlgorithm = LEM_SETUP_DEFAULT_PASSWORD_ENCRYPTION_ALGORITHM;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  PasswordEncryptionAlgorithm start \n" )) ;
    
    Status = LenovoPasswordGetVariable( L"Setup", &SetupGuid, NULL, &SetupSize, &SetupData );
    if(!EFI_ERROR(Status))
    {
        EncryptionAlgorithm = SetupData.PasswordEncryptionAlgorithm;
        LEM_DEBUG (( DEBUG_VERBOSE , "  EncryptionAlgorithm = %x \n",EncryptionAlgorithm )) ;
    }
    
    switch(EncryptionAlgorithm)
    {
    case 1: //SM3
        Status = Sm3Hash(String, Size, Result, ResultSize);
        LEM_DEBUG (( DEBUG_VERBOSE , "  Sm3Hash %r \n" , Status )) ;
        break;
        
    case 0: //SHA256
    default:
        //Lenovo use SHA256 to encrypt
        Status = Sha256Hash(String, Size, Result, ResultSize);
        LEM_DEBUG (( DEBUG_VERBOSE , "  Sha256Hash %r \n" , Status )) ;
        break;
    }
    
    return Status;
}

/**
    EfiLenovoPasswordStatusFunction
        if corresponding bit is set, means corresponding password is present
        
    @param 
    
    @retval UINT32
        0: POP  
        1: PAP
        2: HDP  
    
**/
UINT32
EfiLenovoPasswordStatusFunction()
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT8                   eePAPOffset, eePOPOffset;
    UINT8                   SecurityDataOffset = 0;
    UINT32                  PasswordStatus = 0;
    UINT8                   ZeroPassword[PW_ASSETID_LENGTH];
    UINT8                   EmptyPassword[PW_ASSETID_LENGTH];
    ASSETID_SECURITY_BLOCK_STRUC    SecurityCrcBlock;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  [Password][Encode] EfiLenovoPasswordStatusFunction start \n" )) ;
    
    //POP: bit0  
    //PAP: bit1
    //HDP: bit2
    //We need to read password from Asset ID...

    if(gAssetIdProtocol == NULL) return PasswordStatus;
        
    eePAPOffset = SecurityDataOffset + (UINT8)((UINT8*)&SecurityCrcBlock.PAPHashData[0] - (UINT8*)&SecurityCrcBlock);
    eePOPOffset = SecurityDataOffset + (UINT8)((UINT8*)&SecurityCrcBlock.POPHashData[0] - (UINT8*)&SecurityCrcBlock);

    MemSet((VOID*)&SecurityCrcBlock, sizeof(ASSETID_SECURITY_BLOCK_STRUC), 0);
    //read PAP and POP from AssetID
    //for(ii=0; ii<PW_ASSETID_LENGTH; ii++) {
    Status = gAssetIdProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, eePAPOffset, ASSETID_PW_LENGTH, (UINT8*)&SecurityCrcBlock.PAPHashData);
    Status = gAssetIdProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, eePOPOffset, ASSETID_PW_LENGTH, (UINT8*)&SecurityCrcBlock.POPHashData);
    //}

    MemSet((VOID*)ZeroPassword, sizeof(ZeroPassword), 0x00);
    MemSet((VOID*)EmptyPassword, sizeof(ZeroPassword), 0xff);
    
    if(MemCmp((VOID*)&SecurityCrcBlock.POPHashData[0], (VOID*)ZeroPassword, PW_ASSETID_LENGTH) &&
       MemCmp((VOID*)&SecurityCrcBlock.POPHashData[0], (VOID*)EmptyPassword, PW_ASSETID_LENGTH) ) {
        PasswordStatus |= BIT00; //POP: bit0
    }

    if(MemCmp((VOID*)&SecurityCrcBlock.PAPHashData[0], (VOID*)ZeroPassword, PW_ASSETID_LENGTH) &&
       MemCmp((VOID*)&SecurityCrcBlock.PAPHashData[0], (VOID*)EmptyPassword, PW_ASSETID_LENGTH) ) {
        PasswordStatus |= BIT01; //PAP: bit1
    }

    //Need add code to check HDP.

    return  PasswordStatus;
}

/**
    EfiLenovoPasswordEncodeFunction
        convert password assic code to scan code, use sha256 to encrypt
        
    @param CHAR16      *Password,
    @param UINTN       PasswordSize,
    @param UINT8       *HashResult,
    @param UINTN       HashResultSize
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
EfiLenovoPasswordEncodeFunction (
    IN      CHAR16      *Password,
    IN      UINTN       PasswordSize,
    IN OUT  UINT8       *HashResult,
    IN      UINTN       HashResultSize
)
{
    EFI_STATUS  Status;
	UINTN	ii, jj;
    UINT8	LegacyScanKey = 0xff;
    UINT8   BytePassword[SETUP_PASSWORD_LENGTH];
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  [Password][Encode] EfiLenovoPasswordEncodeFunction start \n" )) ;
    
    MemSet(BytePassword, SETUP_PASSWORD_LENGTH, 0);

    //convert password unicode to PS2Scan code at first
    for( ii=0; ii<SETUP_PASSWORD_LENGTH; ii++ ) {
	    if(Password[ii] == 0x0000) continue;//EfiKeyLCtrl

		for(jj=0; jj<(sizeof(EfiKey_LegacyScan)/4); jj++) {
	        if( Password[ii] == (EfiKey_LegacyScan[jj][1]) || Password[ii] == (EfiKey_LegacyScan[jj][2])) {
				LegacyScanKey = /*EfiKey_LegacyScan[jj][3]*/(UINT8)Password[ii];
				break;
			}
        }
		if(jj == (sizeof(EfiKey_LegacyScan)/4))	LegacyScanKey = 0x0000;

   	 	BytePassword[ii] = LegacyScanKey;
    }

    //get valid character length to encrypt, valid key scan number must not be 0
    for(ii=0; ii<SETUP_PASSWORD_LENGTH; ii++) {if(BytePassword[ii] == 0) break;}

    //if there is no valid key input, return error
    if(ii==0) return EFI_INVALID_PARAMETER;

    //Lenovo encrypt
    Status = PasswordEncryptionAlgorithm(BytePassword, SETUP_PASSWORD_LENGTH, HashResult, HashResultSize);
    LEM_DEBUG (( DEBUG_VERBOSE , "  PasswordEncryptionAlgorithm %r \n" ,Status)) ;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "%a return %r\n" , __FUNCTION__ , Status )) ;
    return Status;
}

/**
    EfiLenovoPapPopEncodeFunction2
        Second phase of 256 hash with random number
        
    @param UINT8      *pHashedBuffer,
    @param UINTN       HashedBufferSize,
    @param UINT8       *HashResult,
    @param UINTN       HashResultSize
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
EfiLenovoPapPopEncodeFunction2(
    IN      UINT8      *pHashedBuffer,
    IN      UINTN       HashedBufferSize,
    IN OUT  UINT8       *HashResult,
    IN      UINTN       HashResultSize
)
{
    EFI_STATUS  Status;
    UINT8       TempBuffer[VALID_PAP_POP_LENGTH];
    UINT8       HashedBuffer2[VALID_HASH_RESULT_LENGTH];
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  [Password][Encode] EfiLenovoPapPopEncodeFunction2 start \n" )) ;
    
    //check HashResultSize firstly
    if((HashedBufferSize < PW_ASSETID_LENGTH) || (HashResultSize < PW_ASSETID_LENGTH)) return EFI_INVALID_PARAMETER;

    MemSet(TempBuffer, VALID_PAP_POP_LENGTH, 0);

    //Lenovo has "Unique Number" for PAP/POP encrypt
    //POP/PAP = the result of (SHA 256 Hash (Unique System Number + SHA 256 Hash (Bytes Entered)) )
    //Unique System Number = Random Number in IBMBBC Structure (Which is also used in OA2 design)
    MemCpy((UINT8*)&TempBuffer[0], (UINT8*)pHashedBuffer, RANDOM_NUMBER_LEN);
    MemCpy((UINT8*)&TempBuffer[RANDOM_NUMBER_LEN], (UINT8*)&LmRandomNumber[0], PW_ASSETID_LENGTH); 

    //clear pHashedBuffer
    MemSet(HashedBuffer2, VALID_HASH_RESULT_LENGTH, 0);
    Status = PasswordEncryptionAlgorithm(TempBuffer, VALID_PAP_POP_LENGTH, HashedBuffer2, VALID_HASH_RESULT_LENGTH);
    LEM_DEBUG (( DEBUG_VERBOSE , "  PasswordEncryptionAlgorithm %r \n" ,Status)) ;
    
    if (EFI_ERROR(Status)) return Status;

    //save first 12 bytes
    MemSet(HashResult, HashResultSize, 0);
    MemCpy(HashResult, HashedBuffer2, PW_ASSETID_LENGTH);
    
    return EFI_SUCCESS;
}

/**
  Encode the password, it use SHA256 to encode to make it more secure.
  It is used to encode the supervisor password, power-on password, system management
  password.

  @param[in]      Password     Point to the buffer that store the password.
  @param[in]      PasswordSize The password buffer size.
  @param[in, out] HashResult   Store the returned hash to the buffer pointed by
                               the parameter.
  @param[in]                   the hash result buffer size.
**/
EFI_STATUS
EfiLenovoPapPopEncodeFunction (
    IN      CHAR16      *Password ,
    IN      UINTN       PasswordSize ,
    IN OUT  UINT8       *HashResult ,
    IN      UINTN       HashResultSize
)
{
    EFI_STATUS  Status ;
    UINT8       pHashedBuffer[VALID_HASH_RESULT_LENGTH] ;
    UINT8       TempBuffer[VALID_PAP_POP_LENGTH] ;

    LEM_DEBUG (( DEBUG_VERBOSE , "%a Enter\n" , __FUNCTION__ )) ;

#if VALID_PAP_POP_LENGTH < RANDOM_NUMBER_LEN+PW_ASSETID_LENGTH
#error "The password length too small, please define a lager length"
#endif
#if PW_ASSETID_LENGTH > VALID_HASH_RESULT_LENGTH
#error "The stored hash is larger than the calculated size, will result overflow. please reduce it."
#endif

    //use sha256 encrypt
    Status = EfiLenovoPasswordEncodeFunction ( Password , PasswordSize ,
                pHashedBuffer , VALID_HASH_RESULT_LENGTH ) ;
    if ( EFI_ERROR(Status) ) return Status ;

    MemSet ( TempBuffer , VALID_PAP_POP_LENGTH , 0 ) ;

    //Lenovo has "Unique Number" for Supervisor, Power-on, System Mangement password encrypt
    //Password = the result of (SHA 256 Hash (Lenovo Random Number + SHA 256 Hash (Bytes Entered)) )
    //Lenovo Random Number = Random Number in IBMBBC Structure (Which is also used in OA2 design)

    MemCpy ( (UINT8*)&TempBuffer[0] , (UINT8*)pHashedBuffer ,
                    RANDOM_NUMBER_LEN ) ;
    MemCpy ( (UINT8*)&TempBuffer[RANDOM_NUMBER_LEN] , (UINT8*)&LmRandomNumber[0] ,
                    PW_ASSETID_LENGTH ) ;
    

    //clear pHashedBuffer
    MemSet ( pHashedBuffer , VALID_HASH_RESULT_LENGTH , 0 ) ;
    Status = PasswordEncryptionAlgorithm ( TempBuffer , VALID_PAP_POP_LENGTH , pHashedBuffer ,
                VALID_HASH_RESULT_LENGTH ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "  PasswordEncryptionAlgorithm %r \n" ,Status)) ;
    
    if ( EFI_ERROR(Status) ) return Status ;
    LEM_DEBUG (( DEBUG_VERBOSE , "%a Exit\n" , __FUNCTION__ )) ;
    //save hash bytes
    MemSet ( HashResult , HashResultSize , 0 ) ;
    MemCpy ( HashResult , pHashedBuffer , PW_ASSETID_LENGTH ) ;

    return EFI_SUCCESS ;
}

/**
    EfiLenovoHdpEncodeFunction
        
    @param CHAR8       *HdpInAsset,
    @param UINTN       HdpInAssetSize,
    @param UINT8       *HddSerialNumber,
    @param UINT8       *HashResult,
    @param UINTN       HashResultSize
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
EfiLenovoHdpEncodeFunction (
    IN      CHAR8       *HdpInAsset,
    IN      UINTN       HdpInAssetSize,
    IN      UINT8       *HddSerialNumber,
    IN OUT  UINT8       *HashResult,
    IN      UINTN       HashResultSize
)
{
    EFI_STATUS  Status;
    UINT8       pHashedBuffer[VALID_HASH_RESULT_LENGTH];
    UINT8       TempBuffer[VALID_HDP_LENGTH];
    UINT8       i = 0 ;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  [Password][Encode] EfiLenovoHdpEncodeFunction start \n" )) ;
    
    //check HashResultSize firstly
    if(( HdpInAssetSize < PW_ASSETID_LENGTH) || ( HashResultSize < PW_ASSETID_LENGTH)) return EFI_INVALID_PARAMETER;

    MemSet(TempBuffer, VALID_HDP_LENGTH, 0);

    //Lenovo has "Unique Number" for HDP encrypt
    //Storage Value in EEPROM = SHA 256 Hash (Bytes Entered)
    //Actual HDD password = SHA 256 (Device Unique Number + Storage Value in EEPROM)
    //Device Unique Number = HDD Serial Number
    //Now the length of HDD serial number is 20
    MemCpy((UINT8*)&TempBuffer[0], HddSerialNumber, HDD_SERIAL_NUMBER_LENGTH);
    MemCpy((UINT8*)&TempBuffer[HDD_SERIAL_NUMBER_LENGTH], (UINT8*)HdpInAsset, PW_ASSETID_LENGTH);

    //clear pHashedBuffer
    MemSet(pHashedBuffer, VALID_HASH_RESULT_LENGTH, 0);
    Status = PasswordEncryptionAlgorithm( TempBuffer, VALID_HDP_LENGTH, pHashedBuffer, VALID_HASH_RESULT_LENGTH );
    LEM_DEBUG (( DEBUG_VERBOSE , "  PasswordEncryptionAlgorithm %r \n" ,Status)) ;
    
    if (EFI_ERROR(Status)) return Status;


    //save first 12 bytes
    MemSet(HashResult, HashResultSize, 0);
    for (i = 0 ; i < PW_ASSETID_LENGTH ; i ++)
    {
        if ( pHashedBuffer[i] == 0 )
        {
            pHashedBuffer[i] = 0x20 ;
            LEM_DEBUG (( DEBUG_VERBOSE , " [LEM] Hashedresult[%x] set to 0x20 \n" , i )) ;
        }
    }
    MemCpy(HashResult, pHashedBuffer, PW_ASSETID_LENGTH);


    return EFI_SUCCESS;
}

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
EFI_STATUS 
EfiLenovoStrongPasswordCheckFunction (
    IN      CHAR16      *Password,
    IN      UINTN       PasswordSize
)
{
    EFI_STATUS  Status;
    UINT8       Index = 0;
    BOOLEAN     UpperCaseLetterFound = FALSE;
    BOOLEAN     LowerCaseLetterFound = FALSE;
    BOOLEAN     NumericFound = FALSE;
    UINT8       SetStrongPassword = 0;
    UINT8       SetupDataMinPasswordLength = 0;
    UINT8       MinPswLenRequired;
    SETUP_DATA  SetupData;
    EFI_GUID    SetupGuid  = SETUP_GUID;
    UINTN       VariableSize = sizeof(SETUP_DATA); 
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  [Password][Encode] EfiLenovoStrongPasswordCheckFunction start \n" )) ;
    
    // Check for valid password buffer.
    if(Password == NULL) {
        return EFI_INVALID_PARAMETER;
    }
    // Input password might be a NULL password string, user tried to 
    // clear the password.
    if(PasswordSize == 0) {
        return EFI_SUCCESS;
    }
    // Get the latest setup data SetStrongPassword & SetupDataMinPasswordLength values
    Status = pRS->GetVariable(
                          L"Setup",
                          &SetupGuid,
                          NULL,
                          &VariableSize,
                          &SetupData
                          );
    if(!EFI_ERROR(Status)) {
        SetStrongPassword    = SetupData.SetStrongPassword;
        SetupDataMinPasswordLength = SetupData.SetMinimumPasswordLength;
        MinPswLenRequired = SetupDataMinPasswordLength;
    } else {
        LEM_DEBUG (( DEBUG_ERROR ,"[LEM] Error: Setup data not found!!\n"));
        return Status;
    }
    // 1.Check for Minimum Password length requirement.
    if(!SetupDataMinPasswordLength && !SetStrongPassword ) {
        MinPswLenRequired = PASSWORD_MIN_LENGTH;
    } else if (!SetupDataMinPasswordLength && SetStrongPassword){
        MinPswLenRequired = STRONG_PASSWORD_MIN_LENGTH;
    } else if(SetupDataMinPasswordLength && SetStrongPassword) {
        // If both "Set Minimum Length" and "Set Strong Password" are enabled, 
        // the policy of password minimum length becomes the longer one. 
        MinPswLenRequired = (SetupDataMinPasswordLength > STRONG_PASSWORD_MIN_LENGTH) ? \
                                SetupDataMinPasswordLength : STRONG_PASSWORD_MIN_LENGTH;
    }
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM] Minimum password length required: %d.\n", MinPswLenRequired));
    
    if( PasswordSize < MinPswLenRequired) {
		LEM_DEBUG((DEBUG_ERROR,"[LEM] Minimum password length requirement not met.\n"));
        return EFI_UNSUPPORTED;
    }
    if(!SetStrongPassword) {
        return EFI_SUCCESS;
    }
    // Perform Strong password policy requirement check.
    // 2.Check for at least one upper case character presence.
    // 3.Check for at least one lower case character presence.
    // 4.Check for at least one number presence.
    for(Index = 0; Index < PasswordSize; Index++) {
        
        if(!UpperCaseLetterFound && CharIsUpper(Password[Index]) ) {
            UpperCaseLetterFound = TRUE;
        } else if(!LowerCaseLetterFound && CharIsLower(Password[Index]) ) {
            LowerCaseLetterFound = TRUE;
        } else if(!NumericFound && CharIsNumeric(Password[Index]) ) { 
            NumericFound = TRUE;
        }
        // Check for at least one upper case, lower case character and one number presence.
        if(NumericFound && LowerCaseLetterFound && UpperCaseLetterFound) {
            LEM_DEBUG (( DEBUG_VERBOSE,"[LEM] Strong password policy requirement satisfied\n"));
            return EFI_SUCCESS;
        }
    }
	LEM_DEBUG((DEBUG_ERROR,"[LEM] Strong password policy requirement not satisfied.\n"));
    return EFI_UNSUPPORTED;
}

/**
  Provide the encode protocol to encode password for LENOVO in SMM.
  If you want authenticate password in LENOVO platform in SMM, you should use the protocol provided by this DRIVER.

  @return Any error occurred, it will return, the status is the standard status.
**/
EFI_STATUS
LenPswEnSmmDriver(
    IN EFI_HANDLE                ImageHandle,
    IN EFI_SYSTEM_TABLE          *SystemTable
)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    EFI_HANDLE    Handle = NULL;
    UINTN         VariableSize = sizeof(LEM_RANDOM_NUMBER); 
    
    LEM_DEBUG (( DEBUG_VERBOSE , "%a Running\n" , __FUNCTION__ )) ;
    
    Status = InitAmiSmmLib(ImageHandle,SystemTable);
    if (EFI_ERROR(Status)) return Status;
    
    // locate AssetId SMM protocol 
    Status = pSmst->SmmLocateProtocol (&gAssetIDSmmProtocolGuid, NULL, &gAssetIdProtocol);
    if (EFI_ERROR(Status)) {
        LEM_DEBUG (( DEBUG_ERROR , "Error: Loacte SMM AssetIdProtocol Fail!!\n" )) ;    
        return Status;
    }

    //SMM Get Lenovo Random Number which has been store by Spl2 Update Rom Hole Data module
    MemSet(LmRandomNumber, RANDOM_NUMBER_LEN, 0);
    Status = pRS->GetVariable(RandomNumberVarName,
                    &gLenovoGlobalSmiFlashSaveVarGuid,
                    NULL,
                    &VariableSize,
                    LmRandomNumber
                    );
    if (EFI_ERROR(Status)) {
        LEM_DEBUG (( DEBUG_ERROR , "Error: LmRandomNumber not found!!\n"));
    }
    
    //SMM install password protocols
    Status = pSmst->SmmInstallProtocolInterface (
                    &Handle,
                    &gEfiLenovoPasswordEncodeSmmProtocolGuid, 
                    EFI_NATIVE_INTERFACE,
                    &gEfiLenovoPasswordEncode
                    );
    
    LEM_DEBUG (( DEBUG_VERBOSE , "%a return %r\n" , __FUNCTION__ , Status )) ;
    return Status;
}

/**
  Provide the encode protocol to encode password for LENOVO in DXE.
  If you want authenticate password in LENOVO platform in DXE, you should use the protocol provided by this DRIVER.
  You should use the protocol to encode the password before store the password.

  @return Any error occurred, it will return, the status is the standard status.
**/
EFI_STATUS
LenPswEnDxeDriver(
    IN EFI_HANDLE                ImageHandle,
    IN EFI_SYSTEM_TABLE          *SystemTable
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_HANDLE  Handle = NULL;
    UINTN       VariableSize = sizeof(LEM_RANDOM_NUMBER); 
    
    LEM_DEBUG (( DEBUG_VERBOSE , "%a Running\n" , __FUNCTION__ )) ;
    
    //Get Lenovo Random Number which has been store by Spl2 Update Rom Hole Data module
    MemSet(LmRandomNumber, RANDOM_NUMBER_LEN, 0);
    Status = pRS->GetVariable(RandomNumberVarName,
                    &gLenovoGlobalSmiFlashSaveVarGuid,
                    NULL,
                    &VariableSize,
                    LmRandomNumber
                    );
    if (EFI_ERROR(Status)) {
    	LEM_DEBUG (( DEBUG_ERROR , "Error: LmRandomNumber not found!!\n"));
    }
    
    //install BootService password protocols
    Status = pBS->InstallProtocolInterface (
                    &Handle,
                    &gEfiLenovoPasswordEncodeProtocolGuid, 
                    EFI_NATIVE_INTERFACE,
                    &gEfiLenovoPasswordEncode
                    );

    LEM_DEBUG (( DEBUG_VERBOSE , "%a return %r\n" , __FUNCTION__ , Status )) ;
    return Status;	
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
