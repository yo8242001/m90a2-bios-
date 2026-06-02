#ifndef _AMI_PROROCOL_ACAU__H_
#define _AMI_PROROCOL_ACAU__H_

//===================//
// ACAU Port //
//==================//
#define ACAU_SWSMI_PORT     0x2A
#define ACAU_SIG            "ACAU"

//==============//
// ACAU Verison //
//==============//
#define ACAU_VER_1          0x0100  //Major

//=================//
// On Flash Status //
//=================//
#define ACAU_FS_SSB         BIT24

//===================//
// ACAU Type Code ID //
//===================//
#define ACAU_EXT_TC_SSB     0x57

//===================================//
// Type Code General Return Status   //
//===================================//
#define ACAU_EXT_TBL_END    0xFFFF88CC

//===============//
// Return Status //
//===============//
#define ACAU_RS_SUPPORT         BIT00
#define ACAU_RS_PROTECT         BIT01
#define ACAU_RS_PROTECT_PART    BIT02
#define ACAU_RS_ERR_OUT         BIT03
#define ACAU_RS_DIS_OEMSTR      BIT04

//================//
// OS environment //
//================//
#define ACAU_OS_DOS         BIT00
#define ACAU_OS_WIN         BIT01
#define ACAU_OS_LINUX       BIT02
#define ACAU_OS_FREEBSD     BIT03
#define ACAU_OS_EFI         BIT04
#define ACAU_OS_WINGUI      BIT05

//====================================//
// Type Code 57 Flash & Return Status //
//====================================//
// SSB - Flash Status.
#define ACAU_TC_SSB_BUF_BF      0x05  // For /SSB: + 2019/03/20
#define ACAU_TC_SSB_BUF_SF      0x06
#define ACAU_TC_SSB_BUF_AF      0x07
#define ACAU_TC_SSB_BUF_BE      0x08

// SSB - Return Status.
#define ACAU_TC_SSB_OK          BIT00
#define ACAU_TC_SSB_NOT_SUPPORT BIT01
#define ACAU_TC_SSB_ERROR       BIT02


// For FID FFS
#define EFI_FID_MODULE_GUID\
        {0x3fd1d3a2, 0x99F7, 0x420b, {0xBC, 0x69, 0x8B, 0xB1, 0xD4, 0x92, 0xA3, 0x32}}

#define EFI_FID_MODULE_SEC_GUID\
        {0x2ebe0275, 0x6458, 0x4af9, {0x91, 0xed, 0xd3, 0xf4, 0xed, 0xb1, 0x00, 0xaa}}

#define FWGUID_LENGTH   0x10

typedef struct _ROMIDREC
{
    UINT8   FwGuid[FWGUID_LENGTH];  ///< ROM GUID.
    UINT8   FwId[FWID_LENGTH];      ///< ROM ID.
    UINT32  Offset;                 ///< ROM ID Offset Address.
    UINT8   BlockType;              ///< ROM ID in Block Type.
}ROMIDREC, *LPROMIDREC;

//  {5bec715a-23de-43a9-8f4c-10fad698de15}
#define CONCAT_ROM_HEADER_GUID \
    { 0x5bec715a, 0x23de, 0x43a9, 0x8f, 0x4c, 0x10, 0xfa, 0xd6, 0x98, 0xde, 0x15 }

#define TABLE_OFFSET_ALIGN  2048
#define HEADER_VERSION      1
#define MAX_CONCAT_ROM_NUM  16

#pragma pack(1)
typedef struct _CONCAT_ROM_HEADER {
    EFI_GUID    Signature;                      /// The signature of the header
    UINT32      Version;                        /// The version number of the header
    UINT32      RomNumber;                      /// The counter of ROMs in this package
    UINT32      RomSize[MAX_CONCAT_ROM_NUM];    /// The size of each ROMs in this package
} ConcatRomHeader, *PtrConcatRomHeader;


// AMD Combo AM4 Update Descriptor Version 1.0
// ACAU_Descriptor Version 1.0
typedef struct ACAU_Struct_V1 {
    DWORD   ddSignature;
    WORD    dwVersion;
    WORD    dwSize;
    DWORD   ddFlashStatus;
    WORD    dwRetuenStatus;
    WORD    dwHdrSize;
    WORD    dwOS;
} ACAU_STRUCT_V1, *PACAU_STRUCT_V1;

// ACAU_TypeCode Version 1.0
typedef struct ACAU_TypeCode_Struct_V1 {
    BYTE    dbCode;
    BYTE    dbNumHole;
    WORD    dwTCStructSize;
} ACAU_TYPECODE_V1, *PACAU_TYPECODE_V1;

typedef struct ACAU_ExtHeader_End {
    DWORD   ddHdrEnd;
} ACAU_EXTHDR_END, *PACAU_EXTHDR_END;

// ACAU_TC_57_SSB_STRUCT
typedef struct ACAU_TC_57_SSB_STRUCT {
    WORD    dwFlaSts;   // 0: Before Flash, 1: After Flash, 2: Before End
    WORD    dwRetSts;   // 0: Failure, 1: Successfully
    DWORD   ddCMD;      // /SSB: String Offset
    DWORD   ddReserve;  // For /SSB: String Length
} ACAU_SSB, *PACAU_SSB;

#pragma pack()

INT32           ACAU_GetCurrentRomDataIndex(PBYTE lpFilebuff, DWORD filesize);
EFI_STATUS      ACAU_GetRomAddress(UINTN Index, VOID ** RomFileBufAddr, UINTN * RomSize);
BOOLEAN         ACAU_GetRomID(PBYTE lpFilebuff, DWORD filesize, LPROMIDREC lpRomIDData);

WORD            ACAU_GetVersion();
BOOLEAN         ACAU_IsSupport();
INT32           ACAU_GetSelectedIndex();
UINTN           ACAU_GetSelectedBufAddr();
UINT32          ACAU_GetSelectedBufSize();

ENUM_ERR_ID     ACAU_SSB_BeginFlash(PCHAR CmdString);
ENUM_ERR_ID     ACAU_SSB_StartFlash();
ENUM_ERR_ID     ACAU_SSB_AfterFlash();
ENUM_ERR_ID     ACAU_SSB_BeginEnd();

#endif  // _AMI_PROROCOL_ACAU__H_
