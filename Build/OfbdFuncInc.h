//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file 
Ofbd.h

Header file for the Ofbd module

*/

#ifndef _EFI_OFBD_H_
#define _EFI_OFBD_H_

///
///	OFBD Handler Guid for ARM
///
/// {3346D44E-B699-46ce-9737-D26C5E78463E}
#define	OFBD_HANDLER_GUID	\
	{0x3346d44e, 0xb699, 0x46ce, 0x97, 0x37, 0xd2, 0x6c, 0x5e, 0x78, 0x46, 0x3e}

		
#ifdef __cplusplus
extern "C" {
#endif

//----------------------------------------------------------------------------
//	On Flash Block Structure Definition
//----------------------------------------------------------------------------

#pragma pack(1)

/**
  AFRI_OFBD_BUFFER : OFBD Header structure for ARM
*/

typedef struct _AFRI_OFBD_BUFFER {
	UINT32			Command;
	UINT8			Data[1];	/// OFBD Data
} AFRI_OFBD_BUFFER;

/**
  OFBD_HDR : OFBD Header structure
*/

typedef struct 
{
    UINT32 OFBD_SIG;            ///< 'OFBD'
    UINT16 OFBD_VER;            ///< 0200
    UINT16 OFBD_Size;           ///< Ofbd buffer total size
    UINT32 OFBD_FS;             ///< On Flash Status 
    UINT16 OFBD_RS;             ///< Return Status
    UINT16 OFBD_HDR_SIZE;       ///< Header Size
    UINT16 OFBD_OS;             ///< OS environment 
}OFBD_HDR;

#pragma pack()

///
///	OFBD_FS : On Flash Status
///

#define     OFBD_FS_VC          BIT00
#define     OFBD_FS_BBLK        BIT01
#define     OFBD_FS_NVRAM       BIT02
#define     OFBD_FS_MAIN        BIT03
#define     OFBD_FS_NCB         BIT04
#define     OFBD_FS_ROMH        BIT05
#define     OFBD_FS_SFU         BIT06
#define     OFBD_FS_OA          BIT07
#define     OFBD_FS_AFU_MFG     BIT08
#define     OFBD_FS_FLASH_PDR   BIT11		//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function +
#define     OFBD_FS_AC_BAT      BIT16
#define     OFBD_FS_GET_PAT     BIT17
//#define     OFBD_FS_OACU        BIT18     // Already defined in OACU module
#define     OFBD_FS_FLASH_LOG   BIT19
#define     OFBD_FS_SECURUD     BIT22
//#define     OFBD_FS_BGU         BIT22     // Already defined in Intel Bios Guard module
#define     OFBD_FS_ERR_LOG     BIT23
#define     OFBD_FS_OEM_CMD     BIT24
#define     OFBD_FS_SETUP       BIT25
#define     OFBD_FS_MEUD        BIT26
#define     OFBD_FS_EC          BIT27
#define     OFBD_FS_ORI         BIT28
#define     OFBD_FS_PWD         BIT29
#define     OFBD_FS_CFG         BIT30
#define     OFBD_FS_BIOS_CFG_PRESERVE   BIT31

///
///	OFBD_RS : Return Status
///

#define OFBD_RS_SUPPORT         BIT00
#define OFBD_RS_PROTECT         BIT01
#define OFBD_RS_PROTECT_PART    BIT02
#define OFBD_RS_ERR_OUT         BIT03
#define OFBD_RS_DIS_OEMSTR      BIT04

///
///	OFBD_OS : OS environment 
///

#define OFBD_OS_DOS     BIT00
#define OFBD_OS_WIN     BIT01
#define OFBD_OS_LINUX   BIT02
#define OFBD_OS_FREEBSD BIT03
#define OFBD_OS_EFI     BIT04
#define OFBD_OS_WINGUI  BIT05

#pragma pack(1)

/**
  OFBD_EXT_HDR : OFBD Extended Table Header Structure
*/

typedef struct
{
    UINT8 TypeCodeID;       ///< Type Code ID
    UINT8 NumTCStruct;      ///< Number of structure
    UINT16 TCStructSize;    ///< Number of structure size
}OFBD_EXT_HDR;

/**
  OFBD_END : OFBD End Structure
*/

typedef struct
{
    UINT32  OFBD_END;       ///< Ofbd buffer end point
}OFBD_END;

#pragma pack()

#define OFBD_EXT_TBL_END    0x0FFFF55AA
#define OFBD_MAX_STRING_SIZE    0x100

///
///	TypeCodeID : Type Code ID
///

#define OFBD_EXT_TC_ROMHOLE     0x50
#define OFBD_EXT_TC_AFUDEFCFG   0x51
#define OFBD_EXT_TC_PWD         0x52
#define OFBD_EXT_TC_ORI         0x53
#define OFBD_EXT_TC_EC          0x54
#define OFBD_EXT_TC_MEUD        0x55
#define OFBD_EXT_TC_SETUP       0x56
#define OFBD_EXT_TC_OEM_CMD     0x57
#define OFBD_EXT_TC_CLN_ERR_LOG 0x58
#define OFBD_EXT_TC_SECURE_UD   0x59
#define OFBD_EXT_TC_OA_HANDLE   0x5A
#define OFBD_EXT_TC_AC_BAT      0x5B
#define OFBD_EXT_TC_GET_PATTERN 0x5C
//#define OFBD_EXT_TC_OACU        0x5D      // Already defined in OACU module
#define OFBD_EXT_TC_FLASH_PDR   0x60		//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function +
#define OFBD_EXT_TC_SFU         0x70
#define OFBD_EXT_TC_AFU_MFG     0x71
//#define OFBD_EXT_TC_BGU         0x72      // Already defined in Intel Bios Guard module
#define OFBD_EXT_TC_FLASH_LOG   0x73
#define OFBD_EXT_TC_BIOS_CFG_PRESERVE 0x80
//----------------------------------------------------------------------------
//	On Flash Block Type Code Structure Section
//----------------------------------------------------------------------------

#pragma pack(1)

/**
  OFBD_TC_50_RH_STRUCT : Type Code 50 - Oem Rom Hole Checking Structure (display message only)
*/

typedef struct
{
    UINT32      ddExtCmd;   ///< Check Afu flash command
    EFI_GUID    HoleGuid;   ///< Check RomHole Guid
}OFBD_TC_50_RH_STRUCT;

/**
  OFBD_TC_51_DC_STRUCT : Type Code 51 - Afu Default Command Configuration Structure
*/

typedef struct
{
    UINT32 ddExtCfg;        ///< Cancel Afu flash command
    UINT32 ddRetSts;        ///< Add Afu flash command
}OFBD_TC_51_DC_STRUCT;

typedef struct
{
    UINT32 ddIndexCfg;      ///< Check current is Ln or Kn command
    UINT16 ddExtCfg;        ///< Add Ln or Kn command
    UINT16 ddIgnCfg;        ///< Cancel Ln or Kn command
}OFBD_TC_51_DC_EXT_STRUCT;

/**
  OFBD_TC_52_PC_STRUCT : Type Code 52 - Oem Password Check Structure
*/

typedef struct
{
    UINT16 dwPwdLen;        ///< Password Length
    UINT8 dbGetCkSts;       ///< Get Check Status
    UINT8 dbRetSts;         ///< Return Status
}OFBD_TC_52_PC_STRUCT;

/**
  OFBD_TC_53_ORI_STRUCT : Type Code 53 - Oem Rom Id Check Structure
*/

typedef struct
{
    UINT8 dwGetCkSts;           ///< Get Check Status
    UINT8 dwRetSts;             ///< Return Status
    UINT32 ddStartAddrLow;      ///< The Low part of Check Address Buffer
    UINT32 ddStartAddrHigh;     ///< The High part of Check Address Buffer
    UINT32 ddSize;              ///< The Check Address Buffer Size
}OFBD_TC_53_ORI_STRUCT;

/**
  OFBD_TC_54_STD_EC_STRUCT : Type Code 54 - AMI Standard EC Flash Structure
*/

typedef struct
{
    UINT8 dbFlaSts;         ///< EC Set & Check Status
    UINT16 dwRetSts;        ///< EC Return Status
    UINT32 ddChkSum;        ///< EC Data CheckSum
    UINT32 ddSize;          ///< EC Data Size
}OFBD_TC_54_STD_EC_STRUCT;

/**
  OFBD_TC_55_MEUD_STRUCT : Type Code 55 - Intel ME Ignition Firmware Update Structure
*/

typedef struct 
{
    UINT8   bReturnStatus;          ///< Return status of Intel ME update
    UINT8   bSubFunction;           ///< Sub function for advanced operation
    UINT32  dMERuntimeBase;         ///< File offset of ME firmware
    UINT32  dMERuntimeLength;       ///< Size of ME firmware
    UINT32  dMEBiosRegionBase;      ///< File offset of BIOS region
    UINT32  dMEBiosRegionLength;    ///< Size of BIOS region
#if (OFBD_VERSION >= 0x0210)
    UINT32  ddFlashBufOffset;       ///< Flash Buffer Offset
    UINT32  ddBlockAddr;            ///< ME firmware each block address
    UINT32  ddBlockSize;            ///< Each block size
#endif
}OFBD_TC_55_MEUD_STRUCT;

/**
  OFBD_TC_56_SETUP_STRUCT : Type Code 56 - Oem Setup/Nvram Preserve Structure
*/

typedef struct
{
    UINT8 dbGetSts;             ///< Get Status
    UINT8 dbRetSts;             ///< Return Status
}OFBD_TC_56_SETUP_STRUCT;

/**
  OFBD_TC_57_OEM_CMD_STRUCT : Type Code 57 - Oem Command Structure
*/

typedef struct 
{
    UINT16  dwFlaSts;           ///< 0: Before Flash, 1: After Flash, 2: Before End
    UINT16  dwRetSts;           ///< 0: Failure, 1: Successfully
    UINT32  ddCMD;              ///< Bit 0~15: OEM CMD
    UINT32  ddReserve;          ///< Reserve
} OFBD_TC_57_OEM_CMD_STRUCT;

/**
  OFBD_TC_58_CEL_STRUCT : Type Code 58 - Clean Event Log Structure
*/

typedef struct 
{
    UINT16  dwFunSts;           ///< 0: Do nothing 1: Clean Event Log
    UINT16  dwRetSts;           ///< 0: Failure, 1: Successfully
} OFBD_TC_58_CEL_STRUCT;

/**
  OFBD_TC_59_SECURE_UD : Type Code 59 - Oem Secure Update Structure
*/

typedef struct 
{
    UINT64      BufAddr;        ///< Buffer address
    UINT32      BlockAddr;      ///< 0 starts at 0xfff0_0000
    UINT32      BlockSize;      ///< Block Size
    UINT8       ErrorCode;      ///< Error Code returns
    UINT8       bSubFunction;   ///< Sub functions
} OFBD_TC_59_SECURE_UD;

/**
  OFBD_TC_5A_OA_HANDLE_STRUCT : Type Code 5A - Oem Oa Data Handle Structure
*/

typedef struct 
{
    UINT8   dbOASts;        ///< Bit 0: Notification BIOS, utility is now ready to update the OA data.								- OFBD_TC_OA_UPDATE_NOTIFY
                            ///< Bit 1~7: Reserved
    UINT8   dbErrorID;      ///< 0~255 : Filled by O.E.M.
    UINT16  dwRetSts;       ///< Bit 0: OA data is invalid, tell the utility stop the flash procedure                               - OFBD_RS_OA_DATA_IS_INVALID
                            ///< Bit 1: OA data has be modified, tell the utility use the new data to update                        - OFBD_RS_OA_DATA_IS_MODIFIED
                            ///< Bit 2: BIOS has updated the OA, so tell the utility doesn't to update                              - OFBD_RS_OA_UPDATE_SKIPPED
                            ///< Bit 3: BIOS doesn't allow the OA update, tell the utility stop the flash procedure                 - OFBD_RS_OA_UPDATE_DECLINED
                            ///< Bit 4: BIOS has updated the OA, so tell the utility to normally exit                               - OFBD_RS_OA_UPDATE_SUCCESS_STOP_AFU
                            ///< Bit 5: BIOS has updated the OA, and tell the utility continue other flash procedure                - OFBD_RS_OA_UPDATE_SUCCESS_CONTINUE_AFU           
                            ///< Bit 6~14: Reserved
                            ///< Bit 15: Use dbErrorID field for utility return OEM specific error code, when this Bit is set to 1. - OFBD_RS_OA_USE_OEM_ERROR_ID
    UINT32  ddOABlockAddr;  ///< OA Block Address of BIOS ROM (For NCB mode to use)
    UINT64  ddOADataBuffer; ///< OA Data Buffer
    UINT32  dwOADataSize;   ///< OA Data Buffer Size
} OFBD_TC_5A_OA_HANDLE_STRUCT;

/**
  OFBD_TC_5B_AC_BATTERY_STRUCT : Type Code 5B - AC/Battery Checking Structure
*/

typedef struct
{
    UINT8   dbGetSts;               ///< Get Status
    UINT8   dbRetSts;               ///< Return Status
} OFBD_TC_5B_AC_BATTERY_STRUCT;

/**
  OFBD_TC_5C_GET_PATTERN_STRUCT : Type Code 5C - Oem Get Pattern of Rom File Structure
*/

typedef struct
{
    UINT8   FunSts;                 ///< Function Status
    UINT8   RetSts;                 ///< Return Status
    UINT16  SignatureDataSize;      ///< The specific Signature data size range that you want the AFU to capture.
                                    ///< # 1. If the BIOS does not fill size range, that AFU default will get 1K data buffer size
                                    ///< # 2. Maximum size is 32 KB
                                    ///< # 3. BIOS can get data buffer pointer from OFBD_EXT_TBL_END
    UINT8   PatternSignature[64];   ///< The specific Signature value that you want the AFU to search entire Rom File
} OFBD_TC_5C_GET_PATTERN_STRUCT;

//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
typedef struct
{
    UINT64  BufAddr;        ///< Physical address of data buffer
    UINT32  BlockAddr;      ///< Block offset of Rom image
    UINT32  BlockSize;      ///< Size of block (Default 4KBytes)
    UINT32  Checksum;       ///< Data buffer checksum
    UINT8   ErrorCode;      ///< Error code (0: Update Success, 1: Update Fail, 2~255: Preserve)
    UINT8   UpdateMode;     ///< Update Mode (0: Runtime, 1: Capsule, 2: Recovery, 3~255: Preserve)
    UINT8   Reserved[2];    ///< Reserved bytes
} OFBD_TC_60_FLASH_PDR_STRUCT;
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++

/**
  OFBD_TC_70_SFU_STRUCT : Type Code 70 - Secure Flash Update Structure
*/

typedef struct
{
    UINT8   Command;                ///< Secure Flash Command
    UINT8   Status;                 ///< Return Status
} OFBD_TC_70_SFU_STRUCT;

#pragma pack()

//=============================
// Type Code Specific Status   
//=============================

///
/// Type Code 50 Return Status 
///

#define OFBD_TC_GRS_PROTECT     BIT00

///
/// Type Code 50 Hole Description 
///

#define OFBD_TC_RH_HD_ROMHOLE   BIT00
#define OFBD_TC_RH_HD_NCB       BIT01

///
/// Type Code 51 Return Status  
///

#define OFBD_TC_CFG_P           BIT00
#define OFBD_TC_CFG_B           BIT01
#define OFBD_TC_CFG_N           BIT02
#define OFBD_TC_CFG_K           BIT03
#define OFBD_TC_CFG_E           BIT04
#define OFBD_TC_CFG_Q           BIT05
#define OFBD_TC_CFG_REBOOT      BIT06
#define OFBD_TC_CFG_X           BIT07
#define OFBD_TC_CFG_S           BIT08
#define OFBD_TC_CFG_ECUF        BIT09
#define OFBD_TC_CFG_SHUTDOWN        BIT10
#define OFBD_TC_CFG_SETUPRESERVE    BIT11
#define OFBD_TC_CFG_ROMHOLE         BIT12
#define OFBD_TC_CFG_NCB             BIT13
#define OFBD_TC_CFG_CLNEVNLOG       BIT14
#define OFBD_TC_CFG_R           BIT15
#define OFBD_TC_CFG_O           BIT16
#define OFBD_TC_CFG_GAN         BIT17
#define OFBD_TC_CFG_KN          BIT18
#define OFBD_TC_CFG_L           BIT19
#define OFBD_TC_CFG_LN          BIT20
#define OFBD_TC_CFG_A           BIT21
#define OFBD_TC_CFG_OAD         BIT22
#define OFBD_TC_CFG_CAPSULE     BIT23
#define OFBD_TC_CFG_RECOVERY    BIT24
#define OFBD_TC_CFG_CAF         BIT25
     
///
/// Type Code 52 Get Check Status 
///

#define OFBD_TC_OPC_GET         BIT00
#define OFBD_TC_OPC_CHECK       BIT01
 
///
/// Type Code 52 Return Status 
///

#define OEM_RS_PC_REQ               BIT00
#define OEM_RS_PC_CK_OK             BIT01
#define OEM_RS_PC_TIMES_EXCEEDED    BIT02

///
/// Type Code 53 Get & Check Status
///

#define OFBD_TC_ORI_GET         BIT00
#define OFBD_TC_ORI_CHECK       BIT01

///
/// Type Code 53 Return Status
///

#define OFBD_TC_ORI_REQ         BIT00
#define OFBD_TC_ORI_ROM         BIT01
#define OFBD_TC_ORI_MOD         BIT02
#define OFBD_TC_ORI_GUID        BIT03
#define OFBD_TC_ORI_CK_OK       BIT04

///
/// Type Code 54 Set Status		
///

#define OFBD_TC_STD_EC_START    BIT00
#define OFBD_TC_STD_EC_FLASH    BIT01
#define OFBD_TC_STD_EC_END      BIT02
#define OFBD_TC_ECX_SIZE        BIT03
#define OFBD_TC_ECX_ERASE       BIT04
#define OFBD_TC_ECX_VERIFY      BIT05
#define OFBD_TC_ECX_RETRY       BIT06

///
/// Type Code 54 Return Status		
///

#define OFBD_RS_EC_OK       BIT00
#define OFBD_RS_EC_CHKSUM   BIT01
#define OFBD_RS_EC_ENTRY    BIT02
#define OFBD_RS_EC_ERASE    BIT03
#define OFBD_RS_EC_INIT     BIT04
#define OFBD_RS_EC_START    BIT05
#define OFBD_RS_EC_WRITE    BIT06
#define OFBD_RS_EC_EXIT     BIT07
#define OFBD_RS_EC_CHIPID   BIT08

///
/// Type Code 55 SubFunction  
///

#define OFBD_TC_MEUD_GETINFO        0
#define OFBD_TC_MEUD_START          BIT00
 
///
/// Type Code 55 Return Status 
///

#define OFBD_TC_MEUD_OK             BIT00
#define OFBD_TC_MEUD_ERROR          BIT01

///
/// Type Code 56 Get Check Status 
///

#define OFBD_TC_SETUP_SUPPORT       BIT00
#define OFBD_TC_SETUP_STORE         BIT01
#define OFBD_TC_SETUP_RESTORE       BIT02
#define OFBD_TC_DMI_STORE           BIT03
#define OFBD_TC_DMI_RESTORE         BIT04
 
///
/// Type Code 56 Return Status 
///

#define OFBD_TC_SETUP_OK            BIT00
#define OFBD_TC_SETUP_NOT_SUPPORT   BIT01
#define OFBD_TC_SETUP_STORE_ERROR   BIT02
#define OFBD_TC_SETUP_RESTORE_ERROR BIT03
#define OFBD_TC_DMI_STORE_ERROR     BIT04
#define OFBD_TC_DMI_RESTORE_ERROR   BIT05

///
/// Type Code 57 Flash Status
///

#define OFBD_TC_OEM_CMD_BF     1
#define OFBD_TC_OEM_CMD_AF     2
#define OFBD_TC_OEM_CMD_BE     3
#define OFBD_TC_OEM_CMD_SF     4
#define OFBD_TC_OEM_CMD_BUF    5
#define OFBD_TC_OEM_CMD_BUF_SF 6
#define OFBD_TC_OEM_CMD_BUF_AF 7
#define OFBD_TC_OEM_CMD_BUF_BE 8

///
/// Type Code 57 Return Status
///

#define OFBD_TC_OEM_CMD_OK              BIT00
#define OFBD_TC_OEM_CMD_NOT_SUPPORT     BIT01
#define OFBD_TC_OEM_CMD_ERROR           BIT02

///
/// Type Code 58 Func Status 
///

#define OFBD_TC_CEL_FUNC_REQ            BIT00

///
/// Type Code 58 Return Status 
///

#define OFBD_TC_CEL_OK                  BIT00
#define OFBD_TC_CEL_ERROR               BIT01
#define OFBD_TC_CEL_BIOS_NOT_SUPPORT    BIT02

///
/// Type Code 59 SubFunction  
///

#define OFBD_TC_SECUREUD_LOAD2SMM       BIT00
#define OFBD_TC_SECUREUD_VERIFY_SMM     BIT01
#define OFBD_TC_SECUREUD_DONE           BIT02

///
/// Type Code 5A Func Status 
///

#define OFBD_TC_OA_UPDATE_NOTIFY        BIT00
#define OFBD_TC_OA_UPDATA_OAD_NOTIFY    BIT01

///
/// Type Code 5A Return Status 
///

#define OFBD_RS_OA_DATA_IS_INVALID              BIT00
#define OFBD_RS_OA_DATA_IS_MODIFIED             BIT01
#define OFBD_RS_OA_UPDATE_SKIPPED               BIT02
#define OFBD_RS_OA_UPDATE_DECLINED              BIT03
#define OFBD_RS_OA_UPDATE_SUCCESS_STOP_AFU      BIT04
#define OFBD_RS_OA_UPDATE_SUCCESS_CONTINUE_AFU  BIT05
#define OFBD_RS_OA_USE_OEM_ERROR_ID             BIT15

///
/// Type Code 5B Func Status 
///

#define OFBD_TC_AC_BAT_INFO_REQ         BIT00

///
/// Type Code 5B Return Status 
///

#define OFBD_RS_AC_BAT_OK               BIT00
#define OFBD_RS_AC_BAT_ERR              BIT01

///
/// Type Code 5C Func Status 
///

#define OFBD_TC_GET_PAT_REQ             BIT00
#define OFBD_TC_GET_PAT_CHK             BIT01
#define OFBD_TC_GET_PAT_NOT_FOUND       BIT02
#define OFBD_TC_GET_PAT_LENGTH_CHECK  	BIT07

///
/// Type Code 5C Return Status 
///

#define OFBD_RS_GET_PAT_OK              BIT00
#define OFBD_RS_GET_PAT_ERROR           BIT01

///
/// Type Code 70 Get & Set Status     
///

#define OFBD_TC_SFU_GET_FLASH_INFO              BIT00
#define OFBD_TC_SFU_LOAD_FIRMWARE_IMAGE         BIT01
#define OFBD_TC_SFU_GET_FLASH_UPDATE_POLICY     BIT02
#define OFBD_TC_SFU_SET_FLASH_UPDATE_METHOD     BIT03
#define OFBD_TC_SFU_RUNTIME_FLASH               BIT04

///
/// Type Code 70 Return Status   
///

#define OFBD_TC_SFU_OK                                  BIT00
#define OFBD_TC_SFU_NOT_SUPPORTED                       BIT01
#define OFBD_TC_SFU_FW_AUTH_FAILED                      BIT02
#define OFBD_TC_SFU_INVALID_FW_CAPSULE_HDR              BIT03
#define OFBD_TC_SFU_SIGNING_KEYS_DONT_MATCH             BIT04
#define OFBD_TC_SFU_UNSUPPORTED_CERTIFICATE_HDR_FORMAT  BIT05

///
/// Type Code 71 Return Status   
///

#define OFBD_TC_AFU_MFG_OK          BIT00
#define OFBD_TC_AFU_MFG_ERROR       BIT01

///
/// This is Ofbd In Smm Function Prototype Define
///

typedef VOID (OFBD_INIT_SMM_FUNC) (VOID);

///
/// This is Ofbd Init Parts Function Prototype Define
///

typedef VOID (OFBD_INIT_PARTS_FUNC) (IN VOID *pOFBDBuffer, IN OUT UINT8 *pOFBDDataHandled);

///
/// Extern Ofbd buffer total size
///
extern UINT16   gOFBD_Size;


///
/// Ofbd change StrCpy to AsciiStrCpyS macro define
///
#define OfbdStrCpy(a,b) AsciiStrCpyS(a, OFBD_MAX_STRING_SIZE, b) 

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif


//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file Meud.h

**/
#ifndef _EFI_MEUD_H_
#define _EFI_MEUD_H_
#ifdef __cplusplus
extern "C" {
#endif

#define MEUD_ERROR_GUID \
    { \
        0x732BD39, 0xD6B0, 0x4039, 0xB6, 0xC2, 0x96, 0x54, 0x46, 0x6D, 0xE5, 0x25 \
    }

#ifdef FLASH_BASE_ADDRESS
#undef FLASH_BASE_ADDRESS
#endif
#define FLASH_BASE_ADDRESS(a) (UINTN)(0xFFFFFFFF - gCspMeudBiosLimit + 1 + (UINTN)a)

#define ME_BLK_PROTECT BIT00

extern UINT32 gCspMeudBiosLimit;

typedef enum
{
    //Old definition
    FDT_BLK,    //Region0 - Descriptor
    PDR_BLK,    //Region4 - Platform Data
    GBE_BLK,    //Region3 - GbE
    ME_BLK,     //Region2 - ME
    ME_OPR_BLK,
    BIOS_BLK,   //Region1 - Bios
    DER_BLK,    //Region5 - DeviceExpansion1
    //Programming guide definition
    REG7_BLK,
    REG8_BLK,   //Region8 - BMC, EC
    REG9_BLK,   //Region9 - DeviceExpansion2
    REGA_BLK,   //Region10 - IE
    REGB_BLK,   //Region11 - 10 GbE
    REGC_BLK,   //Region12 - Oprom
    REGD_BLK,
    REGE_BLK,
    REGF_BLK,
    //Confilict with old definition
    BIOS_2ND_BLK,    //Region6 - 2nd BIOS, conflict with DER_BLK
    MAX_BLK
}ME_BLOCK_TYPE;

typedef enum
{
    MEUD_FIRMWARE_ME,
    MEUD_FIRMWARE_SPS,
    MEUD_FIRMWARE_TXE,
    MEUD_FIRMWARE_OEM
}MEUD_FIRMWARE_TYPE;

#pragma pack(1)
typedef struct
{
    UINT8   FlashRegion;
    UINT8   Command[5];
}FLASH_REGIONS_DESCRIPTOR;

typedef struct
{
    CHAR8   Command[4];
    CHAR8   Description[64];
    UINT32  StartAddress;
    UINT32  BlockSize;
    UINT8   Type;
    UINT8   Status;
}ME_BLOCK_T;

typedef struct
{
    UINT8       bReturnStatus;
    UINT8       bSubFunction;
    UINT16      TotalBlocks;
    ME_BLOCK_T  BlockInfo[MAX_BLK];
}OFBD_TC_55_ME_INFO_STRUCT;

typedef struct
{
    UINT8   bReturnStatus;
    UINT8   bSubFunction;
    UINT32  TotalBlocks;
    UINT32  BlockIndex;
    UINT8   bHandleRequest;
    UINT8   bBlockType;
    UINT16  UpdateResult;
    UINT32  ddMeDataBuffer;
    UINT32  ddMeDataSize;
    UINT32  ddMeDataChecksum;
    UINT32  ddMessageBuffer;
}OFBD_TC_55_ME_PROCESS_STRUCT;

typedef struct
{
    UINT8   ReturnStatus; //0x1 mean Afu use new process.
    UINT8   SubFunction;
    UINT8   FwType;
    UINT8   MeudVersion; //Return Meud version to Afu.
    UINT8   MeStructVersion; //Return 1, it mean we are using this struct.
    UINT8   AfuVersion;
    UINT8   AfuSubVersion;
    UINT8   AfuBuildVersion;
    UINT32  Reserved[4];
}OFBD_TC_55_ME_VERSION_STRUCT;

typedef struct
{
    UINT8        bReturnStatus;            
    UINT8        bSubFunction;             // SubFunction : 0x0D
    UINT8        StructVersion;            // 01
    UINT8        bHandleRequest;           // For SubFunction using :
                                           // Bit 0: Check have support
                                           // Bit 1: Set flash region
    UINT32       FwBitMap;                 // Region Bit Map, following EDS definition
    UINT32       Reserved[4];
    UINT16       TotalBlocks;              // Total no. of blocks in ME image
    ME_BLOCK_T   BlockInfo[MAX_BLK];       // pointer to ME block info
}OFBD_TC_55_ME_SPS_RECOVERY_STRUCT;

#pragma pack()

VOID
MeudEntry(
    VOID    *Buffer,
    UINT8   *pOFBDDataHandled
);

VOID
MeudInSmm(
    VOID
);

//if SPS_FW_RECOVERY_UPDATE_SUPPORT is enable, use the functions in the SpsRecoveryLib
#if (SPS_FW_RECOVERY_UPDATE_SUPPORT == 0)
UINT32
GetFlashCapacity(
    VOID
);

EFI_STATUS
GetRegionOffset(
    IN      UINT8   Region,
    IN  OUT UINT32  *Offset,
    IN  OUT UINT32  *Length
);
#endif

VOID
CspMeudInSmm(
    VOID
);

VOID
SpsRecoveryInSmm(
    VOID
);

VOID
MEProcessHandler(
    IN OUT OFBD_TC_55_ME_PROCESS_STRUCT  **MEProcessStructPtr
);

EFI_STATUS
CspReportMeInfo(
    UINT8   Func_Num,
    UINT32  *BASE_Address,
    UINT32  *Length
);

VOID
CspMeudReportFirmwareType(
    IN  OFBD_TC_55_ME_VERSION_STRUCT    *MeVersionStructPtr
);
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************


/** @file AfuCommunication.h

Header file for the AFUCommunication

**/

#ifndef _EFI_AFUBIOSPRESERVECOMN_H_
#define _EFI_AFUBIOSPRESERVECOMN_H_

#pragma pack(1)

#define AFU_BCP_SHARING_PROTOCOL_GUID  \
    { 0x6f99815a, 0x5b81, 0x438d, 0x96, 0x4f, 0x97, 0xb1, 0x1c, 0xfe, 0x4a, 0x16 }

#define RECOVERY_FLASH_UPDATE 	0
#define RUNTIME_FLASH_UPDATE 	1
#define CAPSULE_FLASH_UPDATE 	2
#define PLDM_DATA_SHARING 		3

///
/// Type Code 80 Get & Set Status
///

#define OFBD_TC_BCP_SET_CONFIG_PRESERVE_INFO    BIT00
#define OFBD_TC_BCP_LOAD_PLDM_DATA              BIT01

///
/// Type Code 80 Return Status   
///
#define OFBD_TC_BCP_RS_OK                       BIT00
#define OFBD_TC_BCP_RS_NOT_SUPPORTED            BIT01
#define OFBD_TC_BCP_RS_PRESERVE_CFG_FAILED      BIT02
#define OFBD_TC_BCP_RS_FV_SIZE_EXCEED_FAILED    BIT03
#define OFBD_TC_BCP_RS_FV_SUPPORT_ENABLED      	BIT04

///
/// Structures for Get & Set Status
///

typedef struct
{
	UINT8 	Command;  		// BIOS config preserve command
    UINT8 	Status;   		// Return status
} OFBD_TC_80_BCP_STRUCT;
 
typedef struct {
    UINT8 	FlashOpType;   	// Indicates the flash mode
    UINT32 	Length;       	// Size of entire structure
//    UINT8 	*PldmFileName; 	// PLDM file name
} BIOS_CONFIG_PRESERVE_INFO;
 
typedef struct 
{
    UINT32 	Length;  		// Size of PLDM data block
//    UINT8 	*Data;    		// PLDM data block
} BCP_PLDM_DATA_BLOCK;


VOID BiosConfigPreserveInSmm (
	VOID
);

VOID BiosConfigPreserveFnc (
	VOID		*Buffer,
	UINT8		*pOFBDDataHandled
);

typedef struct _AFU_BCP_SHARING_PROTOCOL AFU_BCP_SHARING_PROTOCOL;

typedef
EFI_STATUS
(EFIAPI *AFU_BCP_GETVARIABLE) (
	IN CONST AFU_BCP_SHARING_PROTOCOL *This,
	CHAR16					*VarName,
	OUT void    			**Buffer,
	OUT UINT32  			*BufferSize,
	OUT CHAR16 				**CapsuleDataName,
	OUT void    			**RomLocation,
	OUT void    			**FVLocation
	);

struct _AFU_BCP_SHARING_PROTOCOL{
	AFU_BCP_GETVARIABLE		AfuBcpGetVariable;
};

CHAR16 		*BCPGetLastFwCapsuleVariable (void);
EFI_STATUS 	InstallAfuBcpSharingProtocol (void);

#pragma pack()

#endif

//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************

/** @file 
DefCfg.h

Header file for the DefCfg

*/

#ifndef _EFI_DEFCFG_H_
#define _EFI_DEFCFG_H_
#ifdef __cplusplus
extern "C" {
#endif

VOID DEFCFGEntry (IN VOID *Buffer, IN OUT UINT8 *pOFBDDataHandled);

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2014, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************

/** @file 
OemCmd.h

Header file for the OemCmd

*/

#ifndef _EFI_OEMCMD_H_
#define _EFI_OEMCMD_H_
#ifdef __cplusplus
extern "C" {
#endif

VOID OEMCMDEntry (IN VOID *Buffer, IN OUT UINT8 *pOFBDDataHandled);

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2014, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************

/** @file 
OemRomId.h

Header file for the OemRomId

*/

#ifndef _EFI_OEMROMID_H_
#define _EFI_OEMROMID_H_
#ifdef __cplusplus
extern "C" {
#endif

VOID OEMROMIDEntry (IN VOID *Buffer, IN OUT UINT8 *pOFBDDataHandled);

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2014, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************

/** @file 
OemPwdCk.h

Header file for the OemPwdCk

*/

#ifndef _EFI_OEMPWDCK_H_
#define _EFI_OEMPWDCK_H_
#ifdef __cplusplus
extern "C" {
#endif
//Type code 52
//Lenovo_eModule_Files_Override Start
//#define OFBD_TC_DEV_OPC_GET     BIT02
//#define OFBD_TC_DEV_OPC_CHECK   BIT03
//Lenovo_eModule_Files_Override End

//Type code 52  Get Check Status 
//EIP498056:Add check function about MFGdone and password end
#define OFBD_TC_SCE_GET         BIT02
#define OFBD_TC_SCE_CHECK       BIT03
#define OFBD_TC_SCE_GET_MFG_FLAG BIT04      //(Inv)(EIP515715)+
//EIP498056:Add check function about MFGdone and password end

/// Type Code 52 Return Status
#define OEM_RS_PC_MFG_FLAG          BIT03   //(Inv)(EIP515715)+


VOID OEMPWDCKEntry (IN VOID *Buffer, IN OUT UINT8 *pOFBDDataHandled);

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2014, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************

/** @file 
OemSetup.h

Header file for the OemSetup

*/

#ifndef _EFI_OEMSETUP_H_
#define _EFI_OEMSETUP_H_
#ifdef __cplusplus
extern "C" {
#endif

VOID OEMSETUPEntry (IN VOID *Buffer, IN OUT UINT8 *pOFBDDataHandled);

//Lenovo_eModule_Files_Override Start
EFI_STATUS
LemOfbdStoreSetupFunction();

EFI_STATUS
LemOfbdReStoreSetupFunction();
//Lenovo_eModule_Files_Override End

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2014, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************

/** @file 
OemOaHandle.h

Header file for the OemOaHandle

*/

#ifndef _EFI_OEMOAHANDLE_H_
#define _EFI_OEMOAHANDLE_H_
#ifdef __cplusplus
extern "C" {
#endif

VOID OemOAHandleEntry (IN VOID *Buffer, IN OUT UINT8 *pOFBDDataHandled);

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2014, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************

/** @file 
BatteryCheck.h

Header file for the BatteryCheck

*/

#ifndef _EFI_EC_BATTERY_CHECK_STATUS_H_
#define _EFI_EC_BATTERY_CHECK_STATUS_H_
#ifdef __cplusplus
extern "C" {
#endif

VOID BatteryCheckEntry (IN VOID *Buffer, IN OUT UINT8 *pOFBDDataHandled);

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2014, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************

/** @file 
OemGetPattern.h

Header file for the OemGetPattern

*/

#ifndef _EFI_OEM_GET_PATTERN_H_
#define _EFI_OEM_GET_PATTERN_H_
#ifdef __cplusplus
extern "C" {
#endif

VOID OemGetPatternEntry (IN VOID *Buffer, IN OUT UINT8 *pOFBDDataHandled);

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2014, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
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
/** @file BiosGuardOfbdHook.h

**/

#ifndef _BIOSGUARD_OFBD_HOOK_H_
#define _BIOSGUARD_OFBD_HOOK_H_

VOID BGUInSmm (
    VOID
);

VOID BGUEntry (
    VOID        *Buffer,
    UINT8       *pOFBDDataHandled
);

#endif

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
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2011, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

//**********************************************************************
// $Header: $
//
// $Revision: $
//
// $Date: $
//**********************************************************************
// Revision History
// ----------------
// $Log: $
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: SecureFlash.h
//
// Description: Header file for OFBD Secure Flash module.
//
//<AMI_FHDR_END>
//**********************************************************************
#ifndef _EFI_ASFU_H_
#define _EFI_ASFU_H_
#ifdef __cplusplus
extern "C" {
#endif

VOID ASFUInSmm (
	VOID
);

VOID ASFUEntry (
	IN		VOID		*Buffer,
	IN OUT	UINT8		*pOFBDDataHandled
);

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2011, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2011, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

//**********************************************************************
// $Header: $
//
// $Revision: $
//
// $Date: $
//**********************************************************************
// Revision History
// ----------------
// $Log: $
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: OFBDInSmmFunctionInit.h
//
// Description: 
//
//<AMI_FHDR_END>
//**********************************************************************
#ifndef _OFBD_INSMM_INIT_H_
#define _OFBD_INSMM_INIT_H_
#ifdef __cplusplus
extern "C" {
#endif

VOID InSmmFunctionInit (
    VOID
);

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2011, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2011, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

//**********************************************************************
// $Header: $
//
// $Revision: $
//
// $Date: $
//**********************************************************************
// Revision History
// ----------------
// $Log: $
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: OFBDSMIHandlerPreEnd.h
//
// Description: 
//
//<AMI_FHDR_END>
//**********************************************************************
#ifndef _OFBD_SMIHANDLER_PREEND_H_
#define _OFBD_SMIHANDLER_PREEND_H_
#ifdef __cplusplus
extern "C" {
#endif

VOID OFBDSMIHandlerfirstly (
    VOID        *Buffer,
    UINT8       *pOFBDDataHandled
);

VOID OFBDSMIHandlerfinal (
    VOID        *Buffer,
    UINT8       *pOFBDDataHandled
);

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2011, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
