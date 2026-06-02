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

#include <Protocol/FirmwareManagement.h>

#ifndef _TPM_FMP_PAYLOAD_HEADER_LIB_H__
#define _TPM_FMP_PAYLOAD_HEADER_LIB_H__

/*
  Returns the FMP Payload Header size in bytes.

  @param   Header          FMP Payload Header to evaluate
  @param   FmpPayloadSize  Size of FMP payload
  @param   Size            The size, in bytes, of the FMP Payload Header.

  @retval  EFI_SUCCESS             The firmware version was returned.
  @retval  EFI_INVALID_PARAMETER   Invalid Parameter Input.
 * */
EFI_STATUS
EFIAPI
GetFmpPayloadHeaderSize (
    CONST VOID      *Header,
    CONST UINTN     FmpPayloadSize,
    UINT32          *Size
);

/*
  Returns the version described in the FMP Payload Header.
  @param   Header          FMP Payload Header to evaluate
  @param   FmpPayloadSize  Size of FMP payload
  @param   Version         Output version

  @retval  EFI_SUCCESS         The firmware version was returned.
  @retval  EFI_INVALID_PARAMETER   Invalid Input Parameter.
 * */
EFI_STATUS
EFIAPI
GetFmpPayloadHeaderVersion (
    CONST VOID      *Header,
    CONST UINTN     FmpPayloadSize,
    UINT32          *Version
);

/*
  Returns the lowest supported version described in the FMP Payload Header.

  @param   Header                  FMP Payload Header to evaluate
  @param   FmpPayloadSize          Size of FMP payload
  @param   LowestSupportedVersion  The lowest supported version described in the FMP Payload Header.

  @retval  EFI_SUCCESS             The lowest support version was returned.
  @retval  EFI_INVALID_PARAMETER   Invalid Input parameter

 * */
EFI_STATUS
EFIAPI
GetFmpPayloadHeaderLowestSupportedVersion (
    CONST VOID      *Header,
    CONST UINTN     FmpPayloadSize,
    UINT32          *LowestSupportedVersion
);

/*
  Helper function to safely retrieve the FMP header from
  within an EFI_FIRMWARE_IMAGE_AUTHENTICATION structure.

  @param   Image           Pointer to the image.
  @param   ImageSize       Size of the image.
  @param   PayloadSize

  @retval  !NULL           Valid pointer to the header.
  @retval  NULL            Structure is bad and pointer cannot be found.
 * */
VOID *
GetFmpHeader (
    CONST EFI_FIRMWARE_IMAGE_AUTHENTICATION  *Image,
    CONST UINTN                              ImageSize,
    UINTN                                    *PayloadSize
);

/*
  Helper function to safely calculate the size of all headers
  within an EFI_FIRMWARE_IMAGE_AUTHENTICATION structure.

  @param   Image                   Pointer to the image.
  @param   AdditionalHeaderSize    Size of any headers that cannot be calculated by this function.

  @retval  >0          Valid size of all the headers.
  @retval  0           Structure is bad and size cannot be found.

 * */
UINT32
GetAllHeaderSize (
    CONST EFI_FIRMWARE_IMAGE_AUTHENTICATION *Image,
    UINT32                                  AdditionalHeaderSize
);

#pragma pack(1)

#define PAY_LOAD_UEFI_FMP_DRV_ITEM_TYPE 0x01
#define PAY_LOAD_UEFI_FMP_BIN_ITEM_TYPE 0x02

typedef struct {
    UINT32      ItemType;       // Identify the device Info
    UINT32      ItemSize;
    UINT64      ItemOffset;     // Start from FMP_PAYLOAD_IMAGE_DESCRIPTOR_1 Header begin-ing
}PAY_LOAD_ITEM_INFO;

typedef struct {
    UINT32                      PayLoadItemCount;       // Current, Support to 0x02. FmpDrv, FmpData
    UINT8                       Reverse[4];
    PAY_LOAD_ITEM_INFO          ItemOffsetList[1];
}FMP_PAYLOAD_IMAGE_DESCRIPTOR_1;

#pragma pack()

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
