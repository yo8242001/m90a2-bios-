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


#ifndef __TPM_FMP_AUTHENTICATION_LIB_H__
#define __TPM_FMP_AUTHENTICATION_LIB_H__

#include <Protocol/FirmwareManagement.h>

/*
  The function is used to do the authentication for FMP capsule based upon EFI_FIRMWARE_IMAGE_AUTHENTICATION.

  @param   Image           Points to an FMP authentication image, started from EFI_FIRMWARE_IMAGE_AUTHENTICATION.
  @param   ImageSize       Size of the authentication image in bytes.
  @param   PublicKeyData   The public key data used to validate the signature.
  @param   PublicKeyDataLength     The length of the public key data.

  @retval  EFI_SUCCESS                 Authentication pass.
  @retval  EFI_SECURITY_VIOLATION      Authentication fail.
  @retval  EFI_INVALID_PARAMETER       The image is in an invalid format.
  @retval  EFI_UNSUPPORTED             No Authentication handler associated with CertType.
  @retval  EFI_OUT_OF_RESOURCES        No Authentication handler associated with CertType.
  */
EFI_STATUS
EFIAPI
AuthenticateFmpImage (
    EFI_FIRMWARE_IMAGE_AUTHENTICATION   *Image,
    UINTN                               ImageSize,
    CONST UINT8                         *PublicKeyData,
    UINTN                               PublicKeyDataLength
);

/**
  OpenSSL SHA Algorithm
 */
// VOID sha256_vector( UINTN num_elem, CONST UINT8 *addr[], CONST UINTN *len, UINT8 *mac );

/**
  BIOS RSA2048 Verification

  @param   Pubkey      Public Key of RSA2048
  @param   messageHash Verify SHA256 message
  @param   SignValue   Signature of RSA2048

  @retval  EFI_SUCCESS                 Verify Passed.
  @retval  EFI_SECURITY_VIOLATION      Verified Failed.
 */
EFI_STATUS BIOS_Verify256(
    UINT8           *Pubkey,            // Size should be 256 byte
    UINT8           *messageHash,       // Size should be 32 byte
    UINT8           *SignValue          // Size should be 256 byte
);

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
