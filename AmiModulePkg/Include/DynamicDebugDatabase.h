//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file
  @brief Dynamic Debug Header file.

  The file contains definitions of Dynamic debug database structure, Guid and constants.
**/

#ifndef _DYNAMIC_DEBUG_DATABASE_H_
#define _DYNAMIC_DEBUG_DATABASE_H_

// Dynamic Debug Database Version
#define DYNAMIC_DEBUG_DATABASE_TABLE_VERSION 1

// Dynamic Debug Database Guid
#define DYNAMIC_DEBUG_DATABASE_GUID \
  {0x4a3231f7, 0xe580, 0x4c09, {0xb6, 0xc0, 0x7d, 0xe5, 0xe6, 0xdd, 0xe2, 0x2d}}

// Dynamic Debug Signature
#define DYNAMIC_DEBUG_SIGNATURE         SIGNATURE_32 ('_', 'D', 'D', '_')

// Dynamic Debug Database structure definition
// This structure will expand dynamically based on the number of modules part of project build
// Some of the member fields contains offset to dynamic entries
typedef struct {
    // Version of the Database
    UINT32                Version;

    // Length includes default structure size and dynamically extended entries
    UINT32                Length;

    // Global level support and error level
    UINT32                GlobalPrintSupport;
    UINT32                GlobalPrintErrorLevel;

    // PEI Phase level support, error level and Module view
    UINT32                PeiPrintSupport;
    UINT32                PeiPrintErrorLevel;
    UINT32                PeiModuleView;

    // DXE Phase level support, error level and Module view
    UINT32                DxePrintSupport;
    UINT32                DxePrintErrorLevel;
    UINT32                DxeModuleView;

    // Offset and Number of entries of IA32 and X64 tables
    UINT32                PeiTableOffset;
    UINT32                PeiTableEntries;
    UINT32                DxeTableOffset;
    UINT32                DxeTableEntries;

    // Dynamically extended module entries go here
    //VOID                Ia32Table[];            // IA32 Module file guide table
    //VOID                X64Table[];             // X64 Module file guide table
} DYNAMIC_DEBUG_DATABASE;

// Definitions for Global, Phase and module level support values
#define DD_MODULE_LEVEL_VALUE                   0x00
#define DD_PHASE_LEVEL_VALUE                    0x01
#define DD_GLOBAL_LEVEL_VALUE                   0x02

// Definitions for Minimum and Maximum Error level supported values
#define MIN_ERROR_LEVEL_VALUE                   0x0
#define MAX_ERROR_LEVEL_VALUE                   0x807FFFFF
// Identification to load/use module Error levels
#define LOAD_DEFAULT_IDENTIFICATION_VALUE       0xFFFFFFFF

#endif

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
