//
// This file contains a 'Sample Driver' and is licensed as such
// under the terms of your license agreement with Intel or your
// vendor.  This file may be modified by the user, subject to
// the additional terms of the license agreement
//
/** @file
  This file contains definitions for TPM provisioning feature.

  Copyright (c) 2015, Intel Corporation. All rights reserved.<BR>
  This software and associated documentation (if any) is furnished
  under a license and may only be used or copied in accordance
  with the terms of the license. Except as permitted by such
  license, no part of this software or documentation may be
  reproduced, stored in a retrieval system, or transmitted in any
  form or by any means without the express written consent of
  Intel Corporation.

**/

#ifndef _TPM_PROVISION_H_
#define _TPM_PROVISION_H_

#pragma pack (1)

typedef struct {              //Definition for an Index                         SHA 256      SHA256       SHA256       SHA1         SHA1         SHA1
  UINT32 NvIndex;             // Index handle                                   03 00 80 01  01 00 80 01  04 00 80 01  03 00 80 01  01 00 80 01  04 00 80 01
  UINT8  Write;               // Indicates if BIOS writes the data              00           01           00           00           01           00
  UINT8  WriteProtect;        // Indicates if BIOS write-protects the data      00           01           00           00           01           00
  UINT16 Reserved;            // Reserved for future use                        00 00        00 00        00 00        00 00        00 00        00 00
  UINT32 CreateCmdSize;       // size of TPM command to create the index        4D 00 00 00  4D 00 00 00  4D 00 00 00  41 00 00 00  41 00 00 00  41 00 00 00
  UINT16 CreateCmdOffset;     // Offset from table start to TPM create command  FF FF        FF FF        FF FF        FF FF        FF FF        FF FF
  UINT32 WriteCmdSize;        // size of TPM command to write the index         00 00 00 00  69 00 00 00  00 00 00 00  00 00 00 00  69 00 00 00  00 00 00 00
  UINT16 WriteCmdOffset;      // Offset from table start to TPM wrie command    FF FF        FF FF        FF FF        FF FF        FF FF        FF FF
} NV_INFO;                    //20 bytes

typedef struct {              // TPM1.2 Provisioning Table
  UINT64  Signature;          // "TPM1Prov"
  UINT32  Length;             // Total length if this binary table
  UINT8   Major;              // Major Version                                  01
  UINT8   Minor;              // Minor Version                                  00
  UINT16  Reserved[3];        // Reserved for future use                        00 00 00 00 00 00
  UINT8   UserInfo[32];       // Reserved - not used by prov driver             31 31 2D 32 35 2D 32 30 31 34 20 54 50 4D 31 2E 32 20 50 72 6F 76 20 47 65 6E 20 54 6F 6F 6C 00
  UINT16  Reserved1;          // Reserved for future use                        00 00
  UINT8   NumIndexes;         // Number of NV Indexes to provision              04
  UINT8   NvInfoSize;         // Size of NV_INFO for a sanity check 20 bytes    14
  NV_INFO Params[8];          // Indexes to be provisioned 20 x 4 bytes
} PROV1_TABLE;                // 148 bytes with 4 indexes

typedef struct {              // TPM2 ProvParameters (one per Hash Alg)            sha1           sha256
  UINT16 HashAlgID;           // Hash algorithm                                    04 00          0B 00
  UINT16 HashDigestSize;      // Size of hash digest                               14 00          20 00
  UINT32 SetPhPolSize;        // Size of SetPhPol command                          33 00 00 00    3F 00 00 00
  UINT16 SetPhPolOffset;      // Offset from table start to PH authPolicy command  FF FF          FF FF
  UINT16 Reserved;            // Reserved for future use                           00 00          00 00
  UINT8  NumIndexes;          // Number of indexes to create                       03             03
  UINT8  NvInfoSize;          // Size of NV_INFO for a sanity check                14             14
  UINT16 ParamsOffset;        // Offset of array of NV_INFO Indexes for this algorithm
} ALG_INFO;                   // 16 bytes

typedef struct {              // TPM2 Binary Provisioning table
  UINT64    Signature;        // "TPM2Prov"
  UINT32    Length;           // Total length if this binary table
  UINT8     Major;            // Major Version                                  01
  UINT8     Minor;            // Minor Version                                  00
  UINT16    Reserved[3];      // Reserved for future use                        00 00 00 00 00 00
  UINT8     UserInfo[32];     // Reserved not used by prov driver               00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  UINT16    Reserved1;        // Reserved for future use                        00 00
  UINT8     NumAlgs;          // Number of algorithms to test                   02
  UINT8     AlgInfoSize;      // Size of ALG_INFO sanity check 16 bytes         10
  ALG_INFO  AlgParams[4];     // array of information for each algorithm
} PROV2_TABLE;

// AMI_OVERRIDE_START
typedef struct
{
    UINT16 Tag;
    UINT32 ParamSize;
    UINT32 CommandCode;
    UINT32 caparea;
    UINT32 subCapSize;
    UINT32 subCap;
} TPM_GetCapabilities_Input;

typedef struct
{
    UINT16 Tag;
    UINT32 ParamSize;
    UINT32 RetCode;
    UINT32 respSize;
    UINT16 tag;
    UINT8  disabled;
    UINT8  ownership;
    UINT8  deactivated;
    UINT8  readPubek;
    UINT8  disableOwnerClear;
    UINT8 allowMaintenance;
    UINT8 physicalPresenceLifetimeLock;
    UINT8 physicalPresenceHWEnable;
    UINT8 physicalPresenceCMDEnable;
    UINT8 CEKPUsed;
    UINT8 TPMpost;
    UINT8 TPMpostLock;
    UINT8 FIPS;
    UINT8 Operator;
    UINT8 enableRevokeEK;
    UINT8 nvLocked;
    UINT8 readSRKPub;
	UINT8 tpmEstablished;
	UINT8 maintenanceDone;
	UINT8 disableFullDALogicInfo;
} TPM_Capabilities_PermanentFlag;
// AMI_OVERRIDE_END

#pragma pack ()

// AMI_OVERRIDE_START
#define TPM_H2NS( x ) \
    (((UINT16)(x) << 8) | ((UINT16)(x) >> 8))
#define TPM_H2NL( x ) \
    (UINT32)((((UINT32)(x)) >> 24)    \
             | (((x) >> 8) & 0xff00)  \
             | ((x) << 24)            \
             | (((x) & 0xff00) << 8))			 
// AMI_OVERRIDE_END

#define TPM12_PROVISION_TABLE_GUID { \
    0x67ef90c3, 0x9815, 0x454e, { 0xbf, 0xfa, 0x70, 0x10, 0x72, 0xb9, 0xba, 0x4 } \
  }

#define TPM20_PROVISION_TABLE_GUID { \
    0x7dbac6b6, 0x4b71, 0x4953, { 0x90, 0xbf, 0x39, 0x21, 0x81, 0xc1, 0xa9, 0x5c } \
  }

#endif

