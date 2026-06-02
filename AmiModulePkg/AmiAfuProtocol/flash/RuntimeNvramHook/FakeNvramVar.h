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
/** @file 
FakeNvramVar.h

*/
#ifndef _FAKE_NVRAM_VAR__H_
#define _FAKE_NVRAM_VAR__H_

#include <Token.h>

// Only Non-SMI Call Interface used.
#define AMI_FIRMWARE_RUNTIME_INTERFACE_STR  "AFRI"
#define AMI_FIRMWARE_RUNTIME_INTERFACE_WSTR L"AFRI"

#define AMI_FIRMWARE_RUNTIME_INTERFACE_GUID_STR "{280BCC15-2CD7-467C-9647-1B30307D7ED5}"
#define AMI_FIRMWARE_RUNTIME_INTERFACE_GUID \
    { 0x280BCC15, 0x2CD7, 0x467C, 0x96, 0x47, 0x1B, 0x30, 0x30, 0x7D, 0x7E, 0xD5 }

#define AMI_FRI_FLASH_HANDLER_GUID  \
    {0xb0e02005, 0xae2a, 0x4aad, 0x92, 0xce, 0x69, 0x45, 0xa5, 0x9b, 0x62, 0x49}
#define AMI_FRI_OFBD_HANDLER_GUID \
    {0x3346d44e, 0xb699, 0x46ce, 0x97, 0x37, 0xd2, 0x6c, 0x5e, 0x78, 0x46, 0x3e}

//  {448f0506-a2fa-4b5d-ba5a-2e55b5eb51a3}
#define AMI_FRI_CAPSULE_HANDLER_GUID \
    {0x448f0506, 0xa2fa, 0x4b5d, 0xba, 0x5a, 0x2e, 0x55, 0xb5, 0xeb, 0x51, 0xa3}

/**
 *  @AFRI Return Value
 */
#define AFRI_ERROR_BIT                  0x8000
#define AFRI_SUCCESSFUL                 0                       ///Successful
#define AFRI_INVALID_HEADER_REVISION    (AFRI_ERROR_BIT | 1)    ///Invalid Header Revision
#define AFRI_NOT_SUPPORTED              (AFRI_ERROR_BIT | 2)
#define AFRI_INVALID_UINTN_SIZE         (AFRI_ERROR_BIT | 3)
#define AFRI_NOT_TRIGGERED              (AFRI_ERROR_BIT | 4)

/**
 *  @Flash Commands
 */
#define WRAP_FLASH_ENABLE       0x20
#define WRAP_FLASH_READ         0x21
#define WRAP_FLASH_ERASE        0x22
#define WRAP_FLASH_WRITE        0x23
#define WRAP_FLASH_DISABLE      0x24
#define WRAP_GET_FLASH_INFO     0x25
#define WRAP_SET_FLASH_INFO     0x26

#define MAX_NUMBER_OF_BLOCKS        64
#define AFRI_BUFFER_SIZE            512
#define FLASH_PART_STRING_LENGTH    0x30

#define EFI_SIGNATURE_16(A, B)  ((A) | (B << 8))
#define EFI_SIGNATURE_32(A, B, C, D) \
    (EFI_SIGNATURE_16 (A, B) | (EFI_SIGNATURE_16 (C, D) << 16))

#define AMI_FRI_FLASH_BLOCK_TYPE_PEI        0
#define AMI_FRI_FLASH_BLOCK_TYPE_DXE        1
#define AMI_FRI_FLASH_BLOCK_TYPE_NVRAM      2
#define AMI_FRI_FLASH_BLOCK_TYPE_EC         3
#define AMI_FRI_FLASH_BLOCK_TYPE_UNKNOWN    4
#define AMI_FRI_FLASH_BLOCK_TYPE_OA3        0x4A
#define AMI_FRI_FLASH_BLOCK_TYPE_NCB        0x80

#define AFRI_CAPSULE_OP_CHECK   0x1
#define AFRI_CAPSULE_OP_SEND    0x2
#define AFRI_CAPSULE_OP_SET     0x3

#define AFRI_CAPSULE_RETURN_SUCCESS     0
#define AFRI_CAPSULE_RETURN_ERROR       1
#define AFRI_CAPSULE_RETURN_WITH_MSG    2

#pragma pack(1)

/**
 * @AMI Firmware Runtime Interface Data Header.
 */
typedef struct _AMI_FRI_DATA_HEADER {
    UINT16      HeaderLength;       ///< Header Length
    UINT16      Revision;           ///< should be 0. This field indicates the revision of the AMI_FRI_DATA and AMI_FRI_DATA_HEADER.
    UINT16      UintnSize;          ///< 4 for x32 and 8 for x64. On mismatch return INVALID_UINTN
    UINT16      ReturnValue;        ///< Indicate the execution result of the AFRI call.
} AMI_FRI_DATA_HEADER;

/**
 *  @AMI EFI SMM Communication Header.
 */
typedef struct _AMI_EFI_SMM_COMMUNICATE_HEADER {
    EFI_GUID        HeaderGuid;
    UINTN           MessageLength;  /// Describes the size of Data (in bytes) and does not include the size of the header.
} AMI_EFI_SMM_COMMUNICATE_HEADER;

#define STD_AFRI_HEADER_SIZE    (sizeof(AMI_FRI_DATA_HEADER) + sizeof(AMI_EFI_SMM_COMMUNICATE_HEADER))

/**
 *  @AMI Firmware Runtime Interface Descriptor of ROM Blocks
 */
typedef struct _AFRI_FLASH_BLOCK_DESC {
    UINT32          OffsetFile;     /// The offset of the block in ROM file
    UINT32          OffsetDevice;   /// The offset of the block in flash chip
    UINT32          Size;           /// The size of the block
    UINT8           Type;           /// The area type of the block, refer to AMI_FRI_FLASH_BLOCK_TYPE
} AFRI_FLASH_BLOCK_DESC;

typedef struct _AFRI_FLASH_TAG_LENGTH {
    UINT32          Signature;
    UINT8           Length;
} AFRI_FLASH_TAG_LENGTH;

typedef struct _AFRI_FLASH_CHIP_INFO {
    UINT32          Signature;
    UINT32          Length;
    UINT8           FlashChipName[FLASH_PART_STRING_LENGTH];
} AFRI_FLASH_CHIP_INFO;

/**
 *  @AMI Firmware Runtime Interface BIOS layout and information
 */
typedef struct _AFRI_ROM_INFO {
    UINT32      Length;             /// The length of buffer to store Flash Info
    UINT8       Implemented;        /// For utility to confirm whether BIOS supports this interface
    UINT8       Version;            /// The version of this interface
    UINT16      TotalBlocks;        /// The count number of array of Blocks
    UINT32      ECVersionOffset;
    UINT32      ECVersionMask;
    UINT32      FlashBlockSize;
    AFRI_FLASH_BLOCK_DESC   Blocks[MAX_NUMBER_OF_BLOCKS];   /// The info of each blocks
    AFRI_FLASH_TAG_LENGTH   TagLength;                      /// The length of BIOS project tag
    AFRI_FLASH_CHIP_INFO    FlashChipInfo;                  /// The vendor or product name of flash chip
} AFRI_ROM_INFO;

/**
 *  @AMI Firmware Runtime Interface Data buffer information
 */
typedef struct _AFRI_DATA_INFO {
    UINT64      Reserved;
    UINT32      BlockAddr;          ///< Offset of the block
    UINT32      BlockSize;          ///< Size of the block
    UINT8       ErrorCode;          ///< Result of operation
    UINT8       Data[AFRI_BUFFER_SIZE];
} AFRI_DATA_INFO;

/**
 *  @AMI Firmware Capsule Utility Communication Buffer
 */
typedef struct _AFRI_CAPSULE_BUFFER {
    UINT32      ReturnCode;
    UINT32      Version;
    UINT64      Offset;
    UINT64      Length;
    UINT64      Reserved[2];
    UINT8       Data[AFRI_BUFFER_SIZE];
} AFRI_CAPSULE_BUFFER;

/**
 *  @AMI Firmware Runtime Interface Flash Utility Buffer
 */
typedef struct _AFRI_FLASH_UTILITY_BUFFER {
    UINT32          Command;
    union {
        AFRI_ROM_INFO           BiosInfo;
        AFRI_DATA_INFO          DataInfo;
        AFRI_CAPSULE_BUFFER     CapsuleInfo;
    } ControlBlock;
} AFRI_FLASH_UTILITY_BUFFER;

/**
 *  @AMI Firmware Runtime Interface Data wrapped with Flash Control Data
 */
typedef struct _AMI_FRI_WRAP_DATA {
    AMI_FRI_DATA_HEADER                 AmiFriDataHdr;
    AMI_EFI_SMM_COMMUNICATE_HEADER      AmiEfiSmmCommHdr;
    AFRI_FLASH_UTILITY_BUFFER           Buffer;
} AMI_FRI_WRAP_DATA;

typedef struct _ROM_AREA_INFO {
    AFRI_FLASH_BLOCK_DESC     AreaList[NCB_TYPE_NUMBER];
    UINT32                    AreaSize;
} RomAreaInfo;

#pragma pack()

#endif  // _FAKE_NVRAM_VAR__H_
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
