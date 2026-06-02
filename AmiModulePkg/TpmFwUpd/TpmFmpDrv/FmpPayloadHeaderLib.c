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
#include <PiDxe.h>
#include "FmpPayloadHeaderLib.h"

///
/// Define FMP Payload Header structure here so it is not public
///

#pragma pack(1)

typedef struct {
    UINT32  Signature;
    UINT32  HeaderSize;
    UINT32  HdrVersion;
    UINT8   Reverse[4];
}FMP_PAYLOAD_COMMON_HEADER;

typedef struct {
  FMP_PAYLOAD_COMMON_HEADER Header;         // Version must be 0x01
  UINT32                    FwVersion;
  UINT32                    LowestSupportedVersion;
  UINT16                    FwVerBufSize;
  CHAR16                    FwVerStr[1];
} FMP_PAYLOAD_HEADER_1;

#pragma pack()

#define FMP_PAYLOAD_HEADER_VERSION_1    0x01

///
/// Identifier is used to make sure the data in the header is for this structure
/// and version.  If the structure changes update the last digit.
///
#define FMP_PAYLOAD_HEADER_SIGNATURE SIGNATURE_32 ('A', 'M', 'I', ' ')

/*
 * Returns the FMP Payload Header size in bytes.
 *
 * @param   Header          FMP Payload Header to evaluate
 * @param   FmpPayloadSize  Size of FMP payload
 * @param   Size            The size, in bytes, of the FMP Payload Header.
 *
 * @retval  EFI_SUCCESS             The firmware version was returned.
 * @retval  EFI_INVALID_PARAMETER   Invalid Parameter Input.
 * */
EFI_STATUS
EFIAPI
GetFmpPayloadHeaderSize (
    CONST VOID      *Header,
    CONST UINTN     FmpPayloadSize,
    UINT32          *Size
)
{
    FMP_PAYLOAD_HEADER_1  *FmpPayloadHeader;

    FmpPayloadHeader = NULL;

    if (Header == NULL || Size == NULL)
    {
        return EFI_INVALID_PARAMETER;
    }

    FmpPayloadHeader = (FMP_PAYLOAD_HEADER_1 *)Header;

    if (FmpPayloadHeader->Header.Signature != FMP_PAYLOAD_HEADER_SIGNATURE)
    {
        return EFI_INVALID_PARAMETER;
    }

    *Size = FmpPayloadHeader->Header.HeaderSize;
    return EFI_SUCCESS;
}

/*
 * Returns the version described in the FMP Payload Header.
 * @param   Header          FMP Payload Header to evaluate
 * @param   FmpPayloadSize  Size of FMP payload
 * @param   Version         Output version
 *
 * @retval  EFI_SUCCESS         The firmware version was returned.
 * @retval  EFI_INVALID_PARAMETER   Invalid Input Parameter.
 * */
EFI_STATUS
EFIAPI
GetFmpPayloadHeaderVersion (
    CONST VOID      *Header,
    CONST UINTN     FmpPayloadSize,
    UINT32          *Version
)
{
    FMP_PAYLOAD_HEADER_1  *FmpPayloadHeader;

    FmpPayloadHeader = (FMP_PAYLOAD_HEADER_1*)Header;

    if (Header == NULL || Version == NULL)
    {
        return EFI_INVALID_PARAMETER;
    }

    if (FmpPayloadHeader->Header.Signature != FMP_PAYLOAD_HEADER_SIGNATURE)
    {
        return EFI_INVALID_PARAMETER;
    }



    *Version = FmpPayloadHeader->FwVersion;
    return EFI_SUCCESS;
}


/*
 * Returns the lowest supported version described in the FMP Payload Header.
 *
 * @param   Header                  FMP Payload Header to evaluate
 * @param   FmpPayloadSize          Size of FMP payload
 * @param   LowestSupportedVersion  The lowest supported version described in the FMP Payload Header.
 *
 * @retval  EFI_SUCCESS             The lowest support version was returned.
 * @retval  EFI_INVALID_PARAMETER   Invalid Input parameter
 *
 * */
EFI_STATUS
EFIAPI
GetFmpPayloadHeaderLowestSupportedVersion (
    CONST VOID      *Header,
    CONST UINTN     FmpPayloadSize,
    UINT32          *LowestSupportedVersion
)
{
    FMP_PAYLOAD_HEADER_1  *FmpPayloadHeader;

    FmpPayloadHeader = (FMP_PAYLOAD_HEADER_1*)Header;

    if (Header == NULL || LowestSupportedVersion == NULL)
    {
        return EFI_INVALID_PARAMETER;
    }

    FmpPayloadHeader = (FMP_PAYLOAD_HEADER_1 *)Header;

    if (FmpPayloadHeader->Header.Signature != FMP_PAYLOAD_HEADER_SIGNATURE)
    {
        return EFI_INVALID_PARAMETER;
    }

    *LowestSupportedVersion = FmpPayloadHeader->LowestSupportedVersion;
    return EFI_SUCCESS;
}

/*
 * Helper function to safely retrieve the FMP header from
 * within an EFI_FIRMWARE_IMAGE_AUTHENTICATION structure.
 *
 * @param   Image           Pointer to the image.
 * @param   ImageSize       Size of the image.
 * @param   PayloadSize
 *
 * @retval  !NULL           Valid pointer to the header.
 * @retval  NULL            Structure is bad and pointer cannot be found.
 * */
VOID *
GetFmpHeader (
    CONST EFI_FIRMWARE_IMAGE_AUTHENTICATION  *Image,
    CONST UINTN                              ImageSize,
    UINTN                                    *PayloadSize
)
{
    //
    // Check to make sure that operation can be safely performed.
    //
    if (((UINTN)Image + sizeof (Image->MonotonicCount) + Image->AuthInfo.Hdr.dwLength) < (UINTN)Image || \
        ((UINTN)Image + sizeof (Image->MonotonicCount) + Image->AuthInfo.Hdr.dwLength) >= (UINTN)Image + ImageSize)
    {
        //
        // Pointer overflow. Invalid image.
        //
        return NULL;
    }

    *PayloadSize = ImageSize - (sizeof (Image->MonotonicCount) + Image->AuthInfo.Hdr.dwLength);
    return (VOID *)((UINT8 *)Image + sizeof (Image->MonotonicCount) + Image->AuthInfo.Hdr.dwLength);
}

/*
 * Helper function to safely calculate the size of all headers
 * within an EFI_FIRMWARE_IMAGE_AUTHENTICATION structure.
 *
 * @param   Image                   Pointer to the image.
 * @param   AdditionalHeaderSize    Size of any headers that cannot be calculated by this function.
 *
 * @retval  >0          Valid size of all the headers.
 * @retval  0           Structure is bad and size cannot be found.
 *
 * */
UINT32
GetAllHeaderSize (
    CONST EFI_FIRMWARE_IMAGE_AUTHENTICATION *Image,
    UINT32                                  AdditionalHeaderSize
)
{
    UINT32  CalculatedSize;

    CalculatedSize = sizeof (Image->MonotonicCount) +
                       AdditionalHeaderSize +
                       Image->AuthInfo.Hdr.dwLength;

    //
    // Check to make sure that operation can be safely performed.
    //
    if (CalculatedSize < sizeof (Image->MonotonicCount) ||
        CalculatedSize < AdditionalHeaderSize           ||
        CalculatedSize < Image->AuthInfo.Hdr.dwLength      )
    {
        //
        // Integer overflow. Invalid image.
        //
        return 0;
    }

    return CalculatedSize;
}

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
