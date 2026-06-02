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

#ifndef _WMISwSmi_H_
#define _WMISwSmi_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/
//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#ifndef __SYS_MGMT_PSW__
#include "DXE.h"
#include "Efi.h"
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include "GenericVar.h"
#include <AssetIDLib.h>
#include <Protocol\ACPISupport.h>
#include <ACPI.h>
#include <AMIVfr.h>
#include <Setup.h>
#include "OemExBootOrderCommon.h"
#endif // end of __SYS_MGMT_PSW__

#pragma pack(push, 1)

#ifndef __SYS_MGMT_PSW__
//#define     Port80Debug(arg)        IoWrite8 (0x80,arg)
#define     Port80Debug(arg)        
#endif // end of __SYS_MGMT_PSW__
//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
//#define     LEN_INT_MAIL        0x40
//#define     LEN_SST             EEPROM_CMPSST_SIZE
//#define     LEN_HDP_DATA        EEPROM_HDP_LENGTH

//#define     FIXED_TOTAL_BOOT_DEV_GROUPS   0x6

/*
typedef struct {
        UINT8       Req_Type;                           // 0x00
        UINT8       Request;                            // 0x01
        #define         CMPMAIL_INT_REQ_CONTROL         0x00            
        #define         CMPMAIL_INT_REQ_TEMP_SST        0x01            
        #define         CMPMAIL_INT_REQ_HDP             0x02            
        UINT16      ControlBits;                        // 0x02
        #define         CMPMAIL_CTRL_ENABLE             0x01        
        UINT8       TempSST[LEN_SST];                           // 0x04
        UINT8       hdpCmd;                             // 0x0c    set, unlock, disable(clear), invalid
        UINT8       uHdp[2][LEN_HDP_DATA];              // 0x0d - 2*0x0c
        UINT8       mHdp[2][LEN_HDP_DATA];              // 0x25 - 2*0x0c
        UINT8       Reserved[LEN_INT_MAIL-1-1-2-8-1-4*LEN_HDP_DATA-2];      // 0x3d
        UINT16      Req_CRC;                            // 0x3e
} cmpIntMailStruct;
*/
/*
typedef struct _LEM_DEVICE_STR_FOR_WMI {
    UINT8    Type;
    CHAR8    *Str; 
}LEM_DEVICE_STR_FOR_WMI ;
*/
/*
typedef struct _ACPI_WMI_OPREGION_STRUC {
    ACPI_HDR                sWMIAcpiHeader;
    UINT8                   dDummyByte[0x80];
} ACPI_WMI_OPREGION_STRUC;
*/
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
typedef struct  {
    UINT8 ItemType;
    UINT16 OptionNum;
}BSTL_BOOT_DEVICE ;
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
typedef struct {

        UINT8   CMD; // function number of F5 SMI function
        UINT32  ERR;
        UINT32  PAR0; //Subfunction number
        UINT32  PAR1; //ItemID for SOS
        UINT32  PAR2;
        UINT32  PAR3;
        
        UINT8   WITM; // Item Index
        UINT8   WSEL; // Selection Index
      //  UINT8   WLS[FIXED_TOTAL_BOOT_DEV_GROUPS];  // List data 0~7
     //   UINT8   INCL;  // record numbers of include item
      
        UINT8   WENC; // Encoding (ascii or scancode)
        UINT8   WKBD; // Keyboard type (us/fr/gr)
        UINT8   WPTY; // Password type
        UINT8   OPTY; //Opcode Type
//LEM_D20151110_CZ_WMICreatMasterHDP Start		
        UINT8   UMTY; 
//LEM_D20151110_CZ_WMICreatMasterHDP End		
        UINT8   TPTY; //Tpm type
        UINT8   WPAS[129];// Password (128 char + null)
        UINT8   WPNW[129];// Password (128 char + null)
//LEM_D20131018_IG_WMIChangePOPByCFGWIN Start
        UINT8   WPAP[129];//admin
//LEM_D20131018_IG_WMIChangePOPByCFGWIN End 
        UINT8   BTST[129];
//LEM_D20151110_CZ_WMICreatMasterHDP Start
        UINT8   UMOP[129];  //OldMhdp
        UINT8   UMNP[129];  //NewMhdp
//LEM_D20151110_CZ_WMICreatMasterHDP End 
//        UINT8   BSST[256]; //Boot Sequence String buffer 
        UINT8   WSPM;     // Password mode                                 
        UINT8   WSPS;     // Password state                                
        UINT8   WSMN;     // Minimum password length                  
        UINT8   WSMX;     // Maximum password length                 
        UINT8   WSEN;     // Supported encode                            
        UINT8   WSKB;     // Supported keyboard type                  
        
        UINT32  HDUP;     // HardDiskUserPasswordState
        UINT32  HDMP;     // HardDiskMasterPasswordState
        UINT32  NUPS;     // NvmeUserPasswordState
        UINT32  NMPS;     // NvmeMasterPasswordState
        
        UINT8   BSTL[129];   //Boot Sequence Type List; 45 byte
        
        UINT8   BID;
        UINT8   RTC0;
        UINT8   RTC1;
        UINT8   RTC2;
		UINT8   RTC3;
		UINT8   RTC4;
		UINT8   RTC5;
		UINT8   RTC6;
		UINT8   RTC7;
		UINT8   RTC8;
		UINT8   TMCG;
		UINT8   DTCG;  
        UINT8   UMCG;     
}ACPI_WMI_OperationRegion;

#ifndef __SYS_MGMT_PSW__
typedef UINT8 (EFIAPI *ITEM_CONTROL_FUNCTION) ();

typedef struct{
        UINT8   *pItemValue;
        LNV_GROUP_SETS ItemGroup ;                     ///< All setup item will be divided into 4 groups:
                                                       /// GeneralGroup:The item can be set by SMP, the SMP column in setup layout is "Y";
                                                       /// SecurityGroup1:The item can not be set by SMP if SVP exist, the SMP column in setup layout is "N";
                                                       /// SecurityGroup2:The item only can be modified when Access Security Settings=Enabled, the SMP column in setup layout is "ACL";
                                                       /// AclPolicyGroup:Only AccessSecuritySettings and RemoteSetSMP belong to this group.
        ITEM_CONTROL_FUNCTION   pItemControlFucntion;   //if this function return 1, that means this item is invisible
                                                        //if returen 0, that mean it is visible
                                                        //values which  >1  is undefined and reserved for future usage
}SETUP_ITEM_STRUCTURE;

//EfiKey  UniCode  Shift+Unicode  PS2Scancode   
static 
UINT8   Ascii_Scancode[][4]=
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
    EfiKeySlash,       '/',    '/',    0x35,   // 0x54
    EfiKeyAsterisk,    '*',    '*',    0x37,   // 0x55
    EfiKeyMinus,       '-',    '-',    0x4a,//0x4a,   // 0x56       //scan 0x4a
    EfiKeyPlus,        '+',    '+',    0x4e,//0x4e,   // 0x57       //scan 0x4e
    EfiKeyEnter,       0x0d,   0x0d,   0x1c,          // 0x58
    EfiKeyOne,         '1',    '1',    0x02, //0x4f,//0x02,   // 0x59       //scan 0x4f
    EfiKeyTwo,         '2',    '2',    0x03, //0x50,//0x03,   // 0x5A       //scan 0x50     
    EfiKeyThree,       '3',    '3',    0x04, //0x51,//0x04,   // 0x5B       //scan 0x51 
    EfiKeyFour,        '4',    '4',    0x05, //0x4b,//0x05,   // 0x5C       //scan 0x4b 
    EfiKeyFive,        '5',    '5',    0x06, //0x4c,//0x06,   // 0x5D       //scan 0x4c 
    EfiKeySix,         '6',    '6',    0x07, //0x4d,//0x07,   // 0x5E       //scan 0x4d 
    EfiKeySeven,       '7',    '7',    0x08, //0x47,//0x08,   // 0x5F       //scan 0x47 
    EfiKeyEight,       '8',    '8',    0x09, //0x48,//0x09,   // 0x60       //scan 0x48 
    EfiKeyNine,        '9',    '9',    0x0a, //0x49,//0x0a,   // 0x61       //scan 0x49 
    EfiKeyZero,        '0',    '0',    0x0b, //0x52,//0x0b,   // 0x62       //scan 0x52 
    EfiKeyPeriod,      '.',    '.',    0x53, //0x53,   // 0x63      //scan 0x53 
    EfiKeyD13,         '\\',   '|',    0x2b,   // 0x64 Keyboard Non-US \ and |
    0,                '=' ,    '=',    0x0d    // 0x67 Keypad =
};

static 
UINT8   FrToUs[][3]=
{
    'a',    'A',    'q',
    'q',    'Q',    'a',
    'm',    'M',    ';',
    ',',    '?',    'm',
    ';',    '.',    ',',
    '\0',  '\0',    '\0' //end, do not remove
};

static 
UINT8   GrToUs[][3]=
{
    'y',    'Y',    'z',
    'z',    'Z',    'y',
    ';',    ',',    '"',
    '\0',  '\0',    '\0' //end, do not remove
};


//WMI Preload Language
typedef struct{
    UINT64 Lenovo_PreloadLanguage;
} Lenovo_PRELOADElement;

typedef struct{
    UINT8   Cmd;
    UINT8   Status;
    UINT64  Data;
}WMI_PreloadLanguage;

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
#endif // end of __SYS_MGMT_PSW__
#define     WmiSuccess			0
#define     WmiNotSupported    	1
#define     WmiInvalidParameter	2
#define     WmiAccessDenied		3
#define     WmiSystemBusy		4
#define     WmiItemShowOnly		5
#define     WmiAllocatePoolFailed 6
#define     WmiMFGDoneAndPasswordChkFailed  7
#define     WmiBootSequenceTotalNumChg   9
#define     WmiTPMSettingMeet      11
#define     WmiAdminPswChkFailed      12    //Linux_WMI +
#define     WmiPasswordRetryCountExceeded 13  //Password Retry count exceeded
#define     WmiStrongPasswordCheckFailed  14


#define bit0  (1 << 0)
#define bit1  (1 << 1)
#define bit2  (1 << 2)
#define bit3  (1 << 3)
#define bit4  (1 << 4)
#define bit5  (1 << 5)
#define bit6  (1 << 6)
#define bit7  (1 << 7)
#define bit8  (1 << 8)

#ifndef __SYS_MGMT_PSW__
#define WMI_DEFAULT_NV_DATA_GUID	\
	{ 0xe38fbebd, 0xa50d, 0x41e4, 0xac, 0xfb, 0xbc, 0x2a, 0xb7, 0xb6, 0xec, 0xa2 }
#define OEM_BOOT_SEQUENCE_VARIABLE_GUID \
    { 0x396d23af, 0xe40c, 0x4651, 0xa2, 0x11, 0xe8, 0x5d, 0xf, 0xdd, 0x81, 0x97}

//For AssetID Lock/UnLock
//#define AssetIDLock     0x00
//#define AssetIDRO       0x01
//#define AssetIDRW       0x02

#define PasswordBlockNum	6
#define MailBoxBlockNum		7
#define ChangePAP	(1 << 0)
#define ChangePOP	(1 << 1)
#define ClearPAP	(1 << 2)
#define ClearPOP	(1 << 3)

// Password Mode
#define WMI_PMOD_LEGACY         0x0
#define WMI_PMOD_PHRASE         0x01
#define WMI_PMOD_CMP            0x02

// Suppported password encoding
#define WMI_ENCCAP_ASCII        0x01
#define WMI_ENCCAP_SCANCODE     0x02

// Supported Keyboard language
#define WMI_CAPKBD_US           0x01
#define WMI_CAPKBD_FR           0x02
#define WMI_CAPKBD_GR           0x04

#define PAPType		0
#define POPType		1

#define UHDP0Type   2
#define MHDP0Type   3
#define UHDP1Type	4
#define MHDP1Type	5
#define UHDP2Type	6
#define MHDP2Type	7
#define UHDP3Type	8
#define MHDP3Type	9
#define UHDP4Type	10
#define MHDP4Type	11
#define UHDP5Type	12
#define MHDP5Type	13
#define UHDP6Type	14
#define MHDP6Type	15
#define UHDP7Type	16
#define MHDP7Type	17
#define UHDP8Type   18
#define MHDP8Type   19
#define UHDP9Type   20
#define MHDP9Type   21
#define UHDP10Type   22
#define MHDP10Type   23
#define UHDP11Type   24
#define MHDP11Type   25
#define UHDP12Type   26
#define MHDP12Type   27
#define UHDP13Type   28
#define MHDP13Type   29
#define UHDP14Type   30
#define MHDP14Type   31
#define UHDP15Type   32
#define MHDP15Type   33
#define UHDP16Type   34
#define MHDP16Type   35
#define UHDP17Type   36
#define MHDP17Type   37
#define UHDP18Type   38
#define MHDP18Type   39
#define UHDP19Type   40
#define MHDP19Type   41

#define UNVP0Type   42
#define MNVP0Type   43
#define UNVP1Type   44
#define MNVP1Type   45
#define UNVP2Type   46
#define MNVP2Type   47
#define UNVP3Type   48
#define MNVP3Type   49
#define UNVP4Type   50
#define MNVP4Type   51
#define UNVP5Type   52
#define MNVP5Type   53
#define UNVP6Type   54
#define MNVP6Type   55
#define UNVP7Type   56
#define MNVP7Type   57
#define UNVP8Type   58
#define MNVP8Type   59
#define UNVP9Type   60
#define MNVP9Type   61
#define UNVP10Type   62
#define MNVP10Type   63
#define UNVP11Type   64
#define MNVP11Type   65
#define UNVP12Type   66
#define MNVP12Type   67
#define UNVP13Type   68
#define MNVP13Type   69
#define UNVP14Type   70
#define MNVP14Type   71
#define UNVP15Type   72
#define MNVP15Type   73
#define UNVP16Type   74
#define MNVP16Type   75
#define SmpType      76

#define muhdp0  0
#define muhdp1  1
#define muhdp2  2
#define muhdp3  3
#define muhdp4  4
#define muhdp5  5 
#define muhdp6  6 
#define muhdp7  7
#define muhdp8  8
#define muhdp9  9 
#define muhdp10 10
#define muhdp11 11
#define muhdp12 12 
#define muhdp13 13 
#define muhdp14 14 
#define muhdp15 15 
#define muhdp16 16 
#define muhdp17 17 
#define muhdp18 18 
#define muhdp19 19 
#define munvp0  20 
#define munvp1  21 
#define munvp2  22
#define munvp3  23 
#define munvp4  24 
#define munvp5  25 
#define munvp6  26 
#define munvp7  27
#define munvp8  28 
#define munvp9  29

#define VisibleItem				0
#define InvisibleItem			1
#define ShowOnlyItem			2
#define HidedChangableItem		3
//"WmiOpcode:Pass:Type:",
//"WmiOpcode:Pass:Current01:",
//"WmiOpcode:Pass:Current02:",
//"WmiOpcode:Pass:Current03:",
//"WmiOpcode:Pass:Current04:",
//"WmiOpcode:Pass:New01:",
//"WmiOpcode:Pass:New02:",
//"WmiOpcode:Pass:New03:",
//"WmiOpcode:Pass:New04:",
//"WmiOpcode:Pass:Encode:",
typedef enum {
  OpcodePasswordType,
  OpcodePasswordCurrent01,
  OpcodePasswordCurrent02,
  OpcodePasswordCurrent03,
  OpcodePasswordCurrent04,
  OpcodePasswordNew01,
  OpcodePasswordNew02,
  OpcodePasswordNew03,
  OpcodePasswordNew04,
  OpcodePasswordEncode,
  OpcodePasswordSetUpdate,
  OpcodePasswordAdmin,
  OpcodeTPM,
  OpcodePasswordFree,
} WMI_OPCODE_TYPE;
//----------------------------------------------------------------------
// Request Packets                                                      
//----------------------------------------------------------------------
#define		ReqTypeCmp              0x023
//---------------------------------------------------------------------------
// Internal Mail Structure
//---------------------------------------------------------------------------
#endif // end of __SYS_MGMT_PSW__

#pragma pack(pop)
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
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

