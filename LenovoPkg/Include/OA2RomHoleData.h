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
//
// $Header:$
//
//******************************************************************************
// Revision History
// ----------------
//******************************************************************************
#ifndef __OA2_ROMHOLE_DATA_HEADER__
#define __OA2_ROMHOLE_DATA_HEADER__

#include "efi.h"
#include <GenericVar.h>

#ifdef __cplusplus
extern "C" {
#endif

//<AMI_FHDR_START>
//---------------------------------------------------------------------------
// Name:	RomHoleData.h
//
// Description:	
//
// TabSize:	
//---------------------------------------------------------------------------
//<AMI_FHDR_END>
//---------------------------------------------------------------------------
// Include Files
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Constants Definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Structure Definitions
//---------------------------------------------------------------------------

//<AMI_SHDR_START>
//----------------------------------------------------------------------------
// Name: OEM_PUBLIC_KEY_STRUCTURE
//
// Description:	This structure comes out of the document:
// OEM Activation version 2.0 for M$ Windows Vista (tm) Operating System
//
// Fields:   Name           Type    Description
//          ------------------------------------------------------------------
//	     StructType     UINT32  0x00000000 = PubKey Structure
//	     LicensingData  UINT32  Length, in bytes, of OEM pub key struct (156)
//	     bType          UINT8   Public Key Type [PUBLICKEYBLOB (6)]
//	     bVersion       UINT8   Version, currently 2 (7/27/2006)
//	     Reserved       UINT16  Zero
//	     aiKeyAlg       UINT32  Key Algorithm. [CALG_RSA_SIGN (0x00002400)]
//	     Magic          UINT32  bytes: 'RSA1'
//	     BitLen         UINT32  1024 converted to hex
//	     Pubexp         UINT32  Exponent of Public Key, usually 257 converted to hex
//	     Modulus[128]   UINT8   Modulus, modulues of the public key
//
//----------------------------------------------------------------------------
//<AMI_SHDR_END>
#pragma pack (1)
typedef struct {
  UINT32  StructType;
  UINT32  LicensingData;
  UINT8   bType;
  UINT8   bVersion;
  UINT16  Reserved;
  UINT32  aiKeyAlg;
  UINT32  Magic;
  UINT32  Bitlen;
  UINT32  Pubexp;
  UINT8   Modulus[128];
} OEM_PUBLIC_KEY_STRUCTURE;

//<AMI_SHDR_START>
//----------------------------------------------------------------------------
// Name: WINDOWS_MARKER_STRUCTURE
//
// Description:	This structure comes out of the document:
// OEM Activation version 2.0 for M$ Windows Vista (tm) Operating System
//
// Fields:   Name            Type    Description
//          ------------------------------------------------------------------
//	     StructType      UINT32  0x00000001 = Windows marker structure
//	     LicensingData   UINT32  Length, in bytes of Windows Marker (182)
//	     dwVersion       UINT32  Version of the Windows Marker (0x0002000)
//	     sOEMID[6]       UINT8   The OEMID value from XSDT and RSDT (must match)
//	     sOEMTABLEID[8]  UINT8   the OEMTABLEID from XSDT and RSDT (must match)
//	     sWindowsFlag[8] UINT8   'WINDOWS ' (notice trailing space, not null terminated)
//	     Reserved[20]    UINT8   Reserved for future use
//	     Signature[128]  UINT8   SHA256 Signature from the Windows Marker
//
//----------------------------------------------------------------------------
//<AMI_SHDR_END>
typedef struct {
  UINT32  StructType;
  UINT32  LicensingData;
  UINT32  dwVersion;
  UINT8   sOEMID[6];
  UINT8   sOEMTABLEID[8];
  UINT8   sWindowsFlag[8];
  UINT8   Reserved[20];
  UINT8   Signature[128];
} WINDOWS_MARKER_STRUCTURE;

typedef union{
    UINT32   dSysManuSetting;
    struct {
        UINT32   TPM_type                : 1;            //BIT0
        UINT32   Dual_Mode_Selection     : 1;            //BIT1
        UINT32   reserved0               : 1;            //BIT2
        UINT32   reserved1               : 1;            //BIT3
        UINT32   Virtual_Device_Support  : 1;            //BIT4
        UINT32   MFGDone                 : 1;            //BIT5
        UINT32   reserved3               : 1;            //BIT6
        UINT32   reserved4               : 1;            //BIT7
        UINT32   ESSupport               : 1;            //BIT8  //LEM_D20150716_ZJ_EnergyStar
        UINT32   reserved6               : 1;            //BIT9
        UINT32   CmpDisable              : 1;            //BIT10 //LEM_D20170221_CZ_ComputraceDisable
        UINT32   LockMTSN                : 1;            //BIT11
        UINT32   LogoType                : 1;            //BIT12
        UINT32   Brand_Type              : 1;            //BIT13
        UINT32   Disketteless_support    : 1;            //BIT14
        UINT32   EDUcation_Mode          : 1;            //BIT15
        
        UINT32   reserved16              : 1;            //BIT16
        UINT32   reserved17              : 1;            //BIT17
        UINT32   reserved18              : 1;            //BIT18
        UINT32   reserved19              : 1;            //BIT19
        UINT32   reserved20              : 1;            //BIT20
        UINT32   reserved21              : 1;            //BIT21
        UINT32   reserved22              : 1;            //BIT22
        UINT32   reserved23              : 1;            //BIT23
        UINT32   ShowCRBItemControl      : 1;            //BIT24
        UINT32   reserved25              : 1;            //BIT25
        UINT32   TCOLogo                 : 1;            //BIT26
        UINT32   reserved27              : 1;            //BIT27
        UINT32   reserved28              : 1;            //BIT28
        UINT32   reserved29              : 1;            //BIT29
        UINT32   reserved30              : 1;            //BIT30
        UINT32   reserved31              : 1;            //BIT31
    };
}SYSTEM_MANUFACTURER_SETTING; //LEN_BIOS_Flag; 

typedef struct _LE_SLP20_ROMHOLE_DATA_P2  LE_SLP20_ROMHOLE_DATA_P2;
typedef struct {
    WINDOWS_MARKER_STRUCTURE WinMarker; //bWinMarker[182]
    struct _LE_SLP20_ROMHOLE_DATA_P2 {
        UINT8   Reserve0[10];
        UINT16  SMI_Port;
        UINT8   Reserve1[14];
        UINT8   Random_Number[RANDOM_NUMBER_LEN];
        UINT8   Reserve2[8];
        UINT8   MFG_Done_Old; //Don't use it now!!!
        UINT8   Language;
        SYSTEM_MANUFACTURER_SETTING  SysManuSettingWord;
        UINT8   Reserve3[10];
        UINT8   Reserve4[5];
        UINT32  HoleStart;
        UINT16  HoleSize;
        UINT8   HeaderSize;
        UINT32  Signature;
        UINT8   MTM_String[8];
        UINT8   SN_String[8];
    };
    OEM_PUBLIC_KEY_STRUCTURE PubKey;    //bPubKey[156]
    UINT8   Reserve6[20];       
} LE_SLP20_ROMHOLE_DATA;

#pragma pack()

#define LENOVO_SYSTEM_MANUFACTURER_SETTING_PROTOCOL_GUID \
    {0x449330c8, 0x9c2b, 0x4ad6, 0xb4, 0xfa, 0x75, 0xa6, 0x94, 0x17, 0x1e, 0xba}

#define READ_CPU_REG 0x00
#define WRITE_CPU_REG 0x01

#define EAX_SEL 0x00
#define EBX_SEL 0x01
#define ECX_SEL 0x02
#define EDX_SEL 0x03

#define UpdateLRomHoleSuccess    0x00000000
#define UpdateLRomHoleFail       0x00000001
#define UpdateLRomHoleNotSupport 0x80000000
#define UpdateLRomHoleOtherError 0xffffffff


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
