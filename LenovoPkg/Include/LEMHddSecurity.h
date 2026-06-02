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
  Interfaces for HDD Security.
**/

#ifndef __LEM_HDD_SECURITY_H__
#define __LEM_HDD_SECURITY_H__

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
//#include "EFI.h"
#include "Token.h"

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------ 

/*
* Message Box Type Definiton For Lenovo Style Hdd Password Setup
*/
#define  CHANGE_ALL_HDP_MSGBOX            0
#define  SET_HDP_ALL_MSGBOX               1
#define  SET_HDP_MASTER_MSGBOX            2
#define  SET_HDP_USER_MSGBOX              3
#define  HDP_FROZEN_MSGBOX                4
#define  HDP_RETRY_COUNT_ERROR_MSGBOX     5
#define  HDP_CHECKEC_FAIL_MSGBOX          6
#define  CHANGES_HAVE_BEEN_SAVED          7
#define  HDP_SET_PASSWORD_FAIL_MSGBOX     8
#define  REQ_MASTER_DISABLE_PSWD_MSGBOX   9
#define  SECURITY_ERASE_FAIL_MSGBOX       18
#define  REQ_ADMIN_DISABLE_PSWD_MSGBOX    25

/*
//Popup edit type definiton
*/
#define  SINGLE_POPUP_EDIT               1
#define  DUAL_POPUP_EDIT_SET_USER_HDP    2
#define  DUAL_POPUP_EDIT_SET_MASTER_HDP  3

#define USER_HDP        0
#define MASTER_HDP      1
#define USER_OR_MASTER  2
//EIP577869 update OpalPasswordSupport minimum patch >>+
#define USER_NVME_HDP   3
#define ADMIN_NVME_HDP  4
#define MAX_HDP_TYPE    5
//EIP577869 update OpalPasswordSupport minimum patch <<+

#define SecuritySupportedMask   0x0001
#define SecurityEnabledMask     0x0002
#define SecurityLockedMask      0x0004
#define SecurityFrozenMask      0x0008

#define Rev92_USER_MASTER     0x02
#define Rev92_USER            0x01
//EIP577869 update OpalPasswordSupport minimum patch >>+
#define Rev92_USER_ADMIN      0x03
#define Rev92_ADMIN           0x04
//EIP577869 update OpalPasswordSupport minimum patch <<+

#define LEMHddSecurityConfigVarName L"LEMHDDSecConfig"

#define SECURITY_STATUS_LEVEL_MAXIMUM               0x100   //Bit 8
//Bits 7-6: Reserved
#define SECURITY_STATUS_ENHANCED_ERASE_SUPPORTED    0x20    //Bit 5
#define SECURITY_STATUS_COUNT_EXPIRED               0x10    //Bit 4
#define SECURITY_STATUS_FROZEN                      0x8     //Bit 3
#define SECURITY_STATUS_LOCKED                      0x4     //Bit 2
#define SECURITY_STATUS_ENABLED                     0x2     //Bit 1
#define SECURITY_STATUS_SUPPORTED                   0x1     //Bit 0

#define LEM_HDD_SECURITY_CONFIG_VAR_GUID \
    { 0xaed21355, 0x636a, 0x42bb, 0x9c, 0xc0, 0x10, 0x31, 0x7e, 0xed, 0xa6, 0x10 }

#define LEM_HDD_SECURITY_LOAD_SETUP_DEFAULTS_GUID \
        { 0xdbc7da9c, 0x971e, 0x49ea, 0xa8, 0xd0, 0xbd, 0x86, 0x1c, 0xe4, 0x26, 0x5a }

#pragma pack(1)

typedef struct _LEM_HDD_SECURITY_CONFIG {
    UINT16      Present;                // hdd is Present or not
    UINT16      Supported;              // hdd support HDP?
    UINT16      Enabled;                // HDP set or not
    UINT16      Locked;                 // HDD is locked , can not read/write HDD content
    UINT16      Frozen;                 // HDD is frozen, can not try HDP
    UINT16      UserPasswordStatus;     // User HDD set?
    UINT16      MasterPasswordStatus;   // Master HDD set?  
}LEM_HDD_SECURITY_CONFIG;

typedef struct _LEM_HDD_SECURITY_CONFIG_ALL {
    UINT16      Present[SETUP_MAX_HDD_NUMBER];              // hdd is Present or not
    UINT16      Supported[SETUP_MAX_HDD_NUMBER];            // hdd support HDP?
    UINT16      Enabled[SETUP_MAX_HDD_NUMBER];              // HDP set or not
    UINT16      Locked[SETUP_MAX_HDD_NUMBER];               // HDD is locked , can not read/write HDD content
    UINT16      Frozen[SETUP_MAX_HDD_NUMBER];               // HDD is frozen, can not try HDP
    UINT16      UserPasswordStatus[SETUP_MAX_HDD_NUMBER];   // User HDD set?
    UINT16      MasterPasswordStatus[SETUP_MAX_HDD_NUMBER]; // Master HDD set?  
}LEM_HDD_SECURITY_CONFIG_ALL;

// NVMe Password >>
typedef struct _LEM_NVME_SECURITY_CONFIG_ALL {
    UINT16      Present[MAX_PCIE_SOLT_NUMBER];              // hdd is Present or not
    UINT16      Supported[MAX_PCIE_SOLT_NUMBER];            // hdd support HDP?
    UINT16      Enabled[MAX_PCIE_SOLT_NUMBER];              // HDP set or not
    UINT16      Locked[MAX_PCIE_SOLT_NUMBER];               // HDD is locked , can not read/write HDD content
    UINT16      Frozen[MAX_PCIE_SOLT_NUMBER];               // HDD is frozen, can not try HDP
    UINT16      UserPasswordStatus[MAX_PCIE_SOLT_NUMBER];   // User HDD set?
    UINT16      MasterPasswordStatus[MAX_PCIE_SOLT_NUMBER]; // Master HDD set?  
}LEM_NVME_SECURITY_CONFIG_ALL;
// NVMe Password <<

/*
typedef struct {
    UINT8   Sata0_HDP_Flag;
    UINT8   Sata1_HDP_Flag;
    UINT8   Sata2_HDP_Flag;
    UINT8   Sata3_HDP_Flag;
    UINT8   Sata4_HDP_Flag;
    UINT8   Sata5_HDP_Flag;
}ASSETID_HDP_FLAG;
*/

typedef struct {
    //HDD Security
    UINT8 SATA0_Master[PW_ASSETID_LENGTH];
    UINT8 SATA0_User[PW_ASSETID_LENGTH];

    UINT8 SATA1_Master[PW_ASSETID_LENGTH];
    UINT8 SATA1_User[PW_ASSETID_LENGTH];
   
    UINT8 SATA2_Master[PW_ASSETID_LENGTH];
    UINT8 SATA2_User[PW_ASSETID_LENGTH];

    UINT8 SATA3_Master[PW_ASSETID_LENGTH];
    UINT8 SATA3_User[PW_ASSETID_LENGTH];

    UINT8 SATA4_Master[PW_ASSETID_LENGTH];
    UINT8 SATA4_User[PW_ASSETID_LENGTH];

    UINT8 SATA5_Master[PW_ASSETID_LENGTH];
    UINT8 SATA5_User[PW_ASSETID_LENGTH];

    UINT8 SATA6_Master[PW_ASSETID_LENGTH];
    UINT8 SATA6_User[PW_ASSETID_LENGTH];
    
    UINT8 SATA7_Master[PW_ASSETID_LENGTH];
    UINT8 SATA7_User[PW_ASSETID_LENGTH];    
    
    UINT8 SATA8_Master[PW_ASSETID_LENGTH];
    UINT8 SATA8_User[PW_ASSETID_LENGTH];
    
    UINT8 SATA9_Master[PW_ASSETID_LENGTH];
    UINT8 SATA9_User[PW_ASSETID_LENGTH];  
    
    UINT8 SATA10_Master[PW_ASSETID_LENGTH];
    UINT8 SATA10_User[PW_ASSETID_LENGTH];    
} HDD_PRINTED_PORT_PASSWORD_ENCODE;

#define LEM_HDDSEC_SETUP_VARIABLE_ID 0xDDDD
// NVMe Password >>
#if LEMNvmeSecurity_SUPPORT
#define LEM_NVMESEC_SETUP_VARIABLE_ID 0xDDD1
#endif
// NVMe Password <<
typedef struct _LEM_HDDSEC_SETUP{
    UINT8  SetupItem[SETUP_MAX_HDD_NUMBER];
    UINT8  HdpPrintedSataSuppress[SETUP_MAX_HDD_NUMBER];
    UINT8  HdpPrintedSataGaryOut[SETUP_MAX_HDD_NUMBER];
    UINT8  HdErsPrintedSataSuppress[SETUP_MAX_HDD_NUMBER];
    UINT8  HdErsPrintedSataGaryOut[SETUP_MAX_HDD_NUMBER];
}LEM_HDDSEC_SETUP;

typedef struct {
    UINT8   ESCKeyPressFlag;
} STORE_ESCKEYPRESS_FLAG;

#define ERASE_COMMAND_TIMEOUT_MULTIPLY(EraseCommandTimeout) { if(EraseCommandTimeout != 0) EraseCommandTimeout = EraseCommandTimeout * 10 / 10; }
// EraseCommandTimeout * 1.1    //Sample
//#define ERASE_COMMAND_TIMEOUT_MULTIPLY(EraseCommandTimeout) { if(EraseCommandTimeout != 0) EraseCommandTimeout = EraseCommandTimeout * 11 / 10; }

#pragma pack()
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern    EFI_GUID gLEMHddSecurityConfigVariableGuid ;

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif

#endif // __LEM_HDD_SECURITY_H__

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
