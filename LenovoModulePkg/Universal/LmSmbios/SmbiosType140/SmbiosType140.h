//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
#ifndef __LENOVO_SMBIOS_TYPE140__H__
#define __LENOVO_SMBIOS_TYPE140__H__
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <token.h>
#include <Protocol\AmiSmbios.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#pragma pack(1)
typedef struct {
    SMBIOS_STRUCTURE_HEADER          Header;
    UINT8                            Signature[6];       // Lenovo unique oem structure, signature='LENOVO'
    UINT8                            Offset;             // Offset to the lenovo unique oem structure
} LNV_OEM_STRUCTURE_COMMON_HEADER;

// BIOS Interface Information
typedef struct {
    LNV_OEM_STRUCTURE_COMMON_HEADER  Header;
    UINT8                            StructNO;           // Oem structure number
    UINT8                            Revision;           // Oem structure revision
    UINT16                           SoftSMIPort;        // 0xB2    Software SMI port
    UINT16                           Signature;          // 0x534D  Signature to be set in the upper 16bits of EAX
    UINT8                            FuncNumber;         // 0x20    Function number to be set in the bit 0 to 7 of EAX
    UINT8                            Reserved;           // 0x00    Reserved
} LNV_BIOS_INTERFACE_INFO;

// EC Information
typedef struct {
    LNV_OEM_STRUCTURE_COMMON_HEADER  Header;
    UINT8                            StructNO;           // Oem structure number
    UINT8                            Revision;           // Oem structure revision
    UINT8                            BuildID;            // String number of the EC Build ID, ex "G1HT01WW"
    UINT8                            BuildDate;          // String number of the EC Build Date (mm/dd/yyyy format)
} LNV_EC_INFO;
#pragma pack()

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
#define LNV_OEM_STRUCTURE_SIGNATURE          "LENOVO" 
#define BIOS_INTERFACE_INFO_STRUCTURE         0x04 
#define EC_INFO_STRUCTURE                     0x07 

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
