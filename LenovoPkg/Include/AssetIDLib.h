//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************
//*****************************************************************************

/** @file
  Interfaces for AssetID.
**/

#ifndef __ASSETID_LIB_H__
#define __ASSETID_LIB_H__

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <Token.h>


//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#define GUID_ASSETID_ON_RECOVERY_HOB \
    { 0xB7DDE092, 0x1131, 0x447C,  0x88, 0x35, 0xDE, 0x71, 0xD, 0x43, 0x27, 0x2E  }

#define MESSAGE_BLOCK_SIGNATURE                       '@MB@'

#define AssetIDBloc6DataVarName                       L"LenovoAssetIDBloc6"
#define AssetIDBloc7DataVarName                       L"LenovoAssetIDBloc7"

//Lenovo Sr tool use MailBox tool, and tool use fixed Mailbox size
#if defined(LEM_PASSWORD_LENGTH)
#if LEM_PASSWORD_LENGTH == 12
#define ASSETID_SECURITY_BLOCK_SIZE                   0x60                
#else if LEM_PASSWORD_LENGTH == 32
#define ASSETID_SECURITY_BLOCK_SIZE                   0xA0                //160
#endif
#endif  //#if defined(LEM_PASSWORD_LENGTH)

#if defined(LEM_PASSWORD_LENGTH)
#if LEM_PASSWORD_LENGTH == 12
#define ASSETID_MAILBOX_BLOCK_SIZE                    0x40                
#else if LEM_PASSWORD_LENGTH == 32

//Lenovo Desktop OEM BIOS Services Specification 2.8 draft.doc <2019/07/29>
//MAILBOX_BIOS_PASS_CHG_INPUT.Reserved[97]
#define ASSETID_MAILBOX_BLOCK_SIZE                    0xC5                //197
#endif
#endif  //#if defined(LEM_PASSWORD_LENGTH)

#define ASSETID_DWORD_SIZE                            0x04
#define ASSETID_WORD_SIZE                             0x02
#define ASSETID_BYTE_SIZE                             0x01

#define ASSETID_PW_LENGTH                             LEM_PASSWORD_LENGTH

#define ASSETID_CMPSST_SIZE                           0xC
#define ASSETID_SECDATA_SIZE                          0x20
#define ASSETID_SECURITY_BLOCK_RESERVED_SIZE          (ASSETID_SECURITY_BLOCK_SIZE - 3*ASSETID_PW_LENGTH - 4 - 2 - 2 - 2 - 1 - 1 - ASSETID_SECDATA_SIZE -  1 - ASSETID_CMPSST_SIZE - 2)

#define ASSETID_DATA_SIZE                             (ASSETID_MAILBOX_BLOCK_SIZE - 1 - 2)
#define ASSETID_COMPUTRACE_RESERVED_SIZE              (ASSETID_MAILBOX_BLOCK_SIZE - 1 - 1 - 4 - 2)
#define ASSETID_PASSWORD_RESERVED_SIZE                (ASSETID_MAILBOX_BLOCK_SIZE - 1 - 1 - 3*ASSETID_PW_LENGTH - 2)
#define ASSETID_HDP_RESERVED_SIZE                     (ASSETID_MAILBOX_BLOCK_SIZE- 1 - 1 - 1- 4*ASSETID_PW_LENGTH - 2)
#define ASSETID_MFGPP_RESERVED_SIZE                   (ASSETID_MAILBOX_BLOCK_SIZE - 1 - 1 - ASSETID_PW_LENGTH - 2)
//
#define ASSETID_BLOCK_6                               0x06
#define ASSETID_BLOCK_7                               0x07
#define ASSETID_SECURITY_BLOCK                        0x06
#define ASSETID_MAILBOX_BLOCK                         0x07

//ASSETID ATTRIBUTE
#define ASSETID_ATTRIBUTE_LOCK                        0x00
#define ASSETID_ATTRIBUTE_RO                          0x01
#define ASSETID_ATTRIBUTE_RW                          0x02

#pragma pack(push,1)

typedef struct {
	EFI_HOB_GUID_TYPE   Header;
	UINT8               RecoveryOnLastBoot;
}ASSETID_RECOVERYMODE_HOB;

typedef struct {
    UINT8  Block6Attribute;       // R/W/LOCK
    UINT8  Block7Attribute;       // R/W/LOCK   
}MEMORY_ASSETID_ATTRIBUTE;

typedef struct {
    UINT8  Block6Buffer[ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE]; 
    UINT8  Block7Buffer[ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE]; 
}MEMORY_ASSETID_DATA;

typedef struct _ASSETID_SECURITY_BLOCK_STRUC
{
    UINT8   PAPHashData[ASSETID_PW_LENGTH] ;                    ///< Hash Data of PAP
    UINT8   POPHashData[ASSETID_PW_LENGTH] ;                    ///< Hash Data of POP
    UINT8   SmpHashData[ASSETID_PW_LENGTH] ;                    ///< Hash Data of SMP
    UINT32  ComputraceDisableKey ;                              ///< Computrace Data
    UINT16  ComputraceMemoryCRC ;                               ///< 
    UINT16  ComputraceHDDCRC ;                                  ///< 
    UINT16  ComputraceCDROMCRC ;                                ///< 
    UINT8   ComputraceFlag ;                                    ///< 
    UINT8   MiscFlag ;                                          ///< 
    UINT8   SecurityDataHash[ASSETID_SECDATA_SIZE] ;            ///< Hashed value of Security Data.
    UINT8   CMPCtrlByte ;                                       ///< 
    UINT8   CMPSST[ASSETID_CMPSST_SIZE] ;                       ///< For cmp password encode
    UINT8   Reserved[ASSETID_SECURITY_BLOCK_RESERVED_SIZE] ;    ///< 
    UINT16  CRC16 ;                                             ///< 
} ASSETID_SECURITY_BLOCK_STRUC ;                                ///< 

typedef struct _ASSETID_MAILBOX_BLOCK_STRUC_HEADR {
    UINT8    MessageID; 
}ASSETID_MAILBOX_BLOCK_STRUC_HEADR;

typedef struct {  
    UINT8   MessageID;                                          
    UINT8   C2_Misc;                               
    UINT8   Reserved[0x40-1-1-12-2];
    UINT8   Cur_PAP[12];                                     
    UINT16  ValidationCRC;      // Crc: offset == 0x3E ,  CRC = CRC(MessageID+MessageData[61])             
}MAILBOX_MFGPP_PACKET_OLD;

typedef union _ASSETID_MAILBOX_BLOCK_STRUC {
	struct {
		UINT8    MessageID;                         //Indicates the requested function.
		UINT8	 MessageData[ASSETID_DATA_SIZE];    //Parameters required for the requested function. 
		UINT16	 ValidationCRC;                     //Validation of this request.  This field serves to validate the message integrity (contains no errors) and, in most cases, as the validation of the requesters credentials.
	}MailboxCommon;

	struct {
	    UINT8    ComputraceFeature;
	    UINT8    ComputraceSubID;
	    UINT32   ComputraceDisableKey;
	    UINT8    Reserved[ASSETID_COMPUTRACE_RESERVED_SIZE];
	    UINT16   CRC16;
	}MailboxComputrace;

	struct {
	    UINT8    MessageId;                                     // must be filled with 0x10
	    UINT8	 ReqType;                                         // password change request type
	    UINT8	 NewAdminPass[ASSETID_PW_LENGTH];                             // 12 bytes hashed value of password
	    UINT8	 NewPop[ASSETID_PW_LENGTH];                             // if you want to clear the password, you.
	    UINT8    NewSmp[ASSETID_PW_LENGTH] ;                                        // save the system management password.
	    UINT8	 Reserved[ASSETID_PASSWORD_RESERVED_SIZE]; // reserved area must be filled with 0
	    UINT16	 ValidationCRC;                             // must be calculated with old admin. password
	}MailboxPassword;
	
	struct {
	    UINT8	 MessageId;		// must be filled with 0x10
	    UINT8	 ReqType;	    // password change request type
	    UINT8    HddMask;        // it is a 8-bit mask that each bit represents
	    UINT8	 NewMhdp[ASSETID_PW_LENGTH];	// hashed HDP
	    UINT8	 NewUhdp[ASSETID_PW_LENGTH];	
	    UINT8    OldMhdp[ASSETID_PW_LENGTH];
	    UINT8    OldUhdp[ASSETID_PW_LENGTH];
	    UINT8	 Reserved[ASSETID_HDP_RESERVED_SIZE];			// reserved area must be filled with 0
	    UINT16	 ValidationCRC;			// must be calculated with old admin. password
	}MailboxHdp;
	
	struct {   
	    UINT8	MessageID;                                           
	    UINT8   C2_Misc;                                
	    UINT8   Reserved[ASSETID_MFGPP_RESERVED_SIZE]; 
	    UINT8   Cur_PAP[ASSETID_PW_LENGTH];                                      
		UINT16	ValidationCRC;                        // Crc: offset == 0x3E ,  CRC = CRC(MessageID+MessageData[61])              
	}MFGPPPacket;  
	
	struct{
	    UINT8   MessageID;      // must be filled with 0x10
	    UINT8   PWChgReqType;       // password change request type
	    // Bit Definition:
	    // Bit 0 = 1 if change Administrator password
	    // Bit 1 = 1 if change Power-On password
	    // Bit 2-7 ¨C Reserved
	    // Value Explanation:
	    // ReqType = 0x01 ¨C Change Administrator password
	    // ReqType = 0x02 ¨C Change Power-On password
	    // ReqType = 0x03 ¨C Change both Administrator password and POP
	    // other values are invalid and the smi should return bad status

	    // 12 bytes hashed value of password
	    // if you want to clear the password, you¡­
	    // ¡­should filled the speicific array with all 0
	    UINT8   NewPAP[ASSETID_PW_LENGTH];
	    UINT8   NewPOP[ASSETID_PW_LENGTH];
	    UINT8   NewSmp[ASSETID_PW_LENGTH];
	    // reserved area must be filled with 0
	    UINT8   Reserved[ASSETID_PASSWORD_RESERVED_SIZE];
	    // must be calculated with old BIOS Administrator password
	    UINT16  ValidationCRC;
	}SwsmiPackage;
	
}ASSETID_MAILBOX_BLOCK_STRUC;

typedef enum{
    SMM_TO_DXE_FUN,
    DXE_TO_SMM_FUN
};

typedef struct _ASSETID_SMM_COMMUNICATE_DATA{
    UINT32                  Signature;
    UINT8                   FunctionNumber;
    EFI_STATUS              Status;
    MEMORY_ASSETID_DATA     Buffer;
}ASSETID_SMM_COMMUNICATE_DATA;



#define  OffsetOfComputraceFlag  (UINT8)EFI_FIELD_OFFSET(ASSETID_SECURITY_BLOCK_STRUC,ComputraceFlag)  //rfidFlagsForComputrace
#define  OffsetOfCDROMCRC  (UINT8)EFI_FIELD_OFFSET(ASSETID_SECURITY_BLOCK_STRUC,ComputraceCDROMCRC)    //rfidCompBindDataBox
#define  OffsetOfHDDCRC  (UINT8)EFI_FIELD_OFFSET(ASSETID_SECURITY_BLOCK_STRUC,ComputraceHDDCRC)        //rfidCompBindDataHDD
#define  OffsetOfMemoryCRC  (UINT8)EFI_FIELD_OFFSET(ASSETID_SECURITY_BLOCK_STRUC,ComputraceMemoryCRC)  //rfidCompBindDataMType
#define  OffsetOfCompDisableKey  (UINT8)EFI_FIELD_OFFSET(ASSETID_SECURITY_BLOCK_STRUC,ComputraceDisableKey)  //rfidCompDisableKey

#pragma pack(pop)
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------


/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif

#endif // __ASSETID_LIB_H__

//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************
//*****************************************************************************
