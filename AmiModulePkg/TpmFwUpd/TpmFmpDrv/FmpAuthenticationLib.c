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

#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Protocol/FirmwareManagement.h>
#include <Library/BaseMemoryLib.h>
#if !defined(GUID_VARIABLE_DECLARATION)
#define GUID_VARIABLE_DECLARATION(a,b)
#endif
#include <Protocol/AmiDigitalSignature.h>
#include <Token.h>
#include "TpmFmpUefiDrv.h"

#define USE_AMI_DIGSIG      1

#ifndef SHA256_DIGEST_SIZE
#define SHA256_DIGEST_SIZE  32
#endif

EFI_STATUS
EFIAPI
VerifyPubKeyAUTH (
    UINT8       *PubKey,
    UINTN       PubKeySize
);

/*
 * The function is used to do the authentication for FMP capsule based upon EFI_FIRMWARE_IMAGE_AUTHENTICATION.
 *
 * @param   Image           Points to an FMP authentication image, started from EFI_FIRMWARE_IMAGE_AUTHENTICATION.
 * @param   ImageSize       Size of the authentication image in bytes.
 * @param   PublicKeyData   The public key data used to validate the signature.
 * @param   PublicKeyDataLength     The length of the public key data.
 *
 * @retval  EFI_SUCCESS                 Authentication pass.
 * @retval  EFI_SECURITY_VIOLATION      Authentication fail.
 * @retval  EFI_INVALID_PARAMETER       The image is in an invalid format.
 * @retval  EFI_UNSUPPORTED             No Authentication handler associated with CertType.
 * @retval  EFI_OUT_OF_RESOURCES        No Authentication handler associated with CertType.
 * */
EFI_STATUS
EFIAPI
AuthenticateFmpImage (
    EFI_FIRMWARE_IMAGE_AUTHENTICATION   *Image,
    UINTN                               ImageSize,
    CONST UINT8                         *PublicKeyData,
    UINTN                               PublicKeyDataLength
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    CONST UINTN                     CN_SUPPORT_CERT_SIZE = 0x230;
    EFI_CERT_BLOCK_RSA_2048_SHA256  *Rsa2048Block = NULL;
    UINT8                           *Buffer = NULL;
    UINT8                           Sha256Hash[SHA256_DIGEST_SIZE];
    CONST UINT8                     *HashVector[1];
    UINTN                           HashVectorLen[1];
#if defined(USE_AMI_DIGSIG) && USE_AMI_DIGSIG
    AMI_DIGITAL_SIGNATURE_PROTOCOL  *DigitalSigProtocol = NULL;
#endif


    do
    {
#if defined(USE_AMI_DIGSIG) && USE_AMI_DIGSIG
        Status = gBS->LocateProtocol(
                    &gAmiDigitalSignatureProtocolGuid, NULL, (VOID**)&DigitalSigProtocol
                    );
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_ERROR, "[%d] Did not locate gAmiDigitalSignatureProtocolGuid\n  -%r\n", __LINE__, Status));
            break;
        }
#endif
        // Check the format is WIN_CERTIFICATE_UEFI_GUID struct
        if ( 0 != CompareMem (&Image->AuthInfo.CertType, &gEfiCertTypeRsa2048Sha256Guid, sizeof(EFI_GUID)) )
        {
            Status = EFI_INVALID_PARAMETER;
            DEBUG ((DEBUG_ERROR, "[%d] fail to check gEfiCertTypeRsa2048Sha256Guid\n  [%g]\n", __LINE__, Image->AuthInfo.CertType));
            break;
        }

        // Check the Header Size
        if (CN_SUPPORT_CERT_SIZE != Image->AuthInfo.Hdr.dwLength + sizeof(Image->MonotonicCount) || ImageSize <= CN_SUPPORT_CERT_SIZE )
        {
            Status = EFI_INVALID_PARAMETER;
            DEBUG ((DEBUG_ERROR, "[%d] fail to check Auth Size\n", __LINE__, Image->AuthInfo.Hdr.dwLength + sizeof(Image->MonotonicCount) ));
            DEBUG ((DEBUG_ERROR, "  Auth Section Size[0x%x], ImageSize[0x%x]\n", Image->AuthInfo.Hdr.dwLength + sizeof(Image->MonotonicCount), \
                    ImageSize ));
            break;
        }

        //
        if (WIN_CERT_TYPE_EFI_GUID != Image->AuthInfo.Hdr.wCertificateType )
        {
            Status = EFI_INVALID_PARAMETER;
            DEBUG ((DEBUG_ERROR, "[%d]: fail to check wCertificateType [0x%x]\n", __LINE__, Image->AuthInfo.Hdr.wCertificateType ));
            break;
        }

        //
        Rsa2048Block = (EFI_CERT_BLOCK_RSA_2048_SHA256*)Image->AuthInfo.CertData;
        if ( 0 != CompareMem (&Rsa2048Block->HashType, &gEfiCertRsa2048Guid, sizeof(EFI_GUID)) )
        {
            Status = EFI_INVALID_PARAMETER;
            DEBUG ((DEBUG_ERROR, "[%d]: fail to check wCertificateType [0x%x]\n", __LINE__, Image->AuthInfo.Hdr.wCertificateType ));
            break;
        }

        Status = VerifyPubKeyAUTH (Rsa2048Block->PublicKey, sizeof(Rsa2048Block->PublicKey));
        if (EFI_ERROR (Status))
        {
            Status = EFI_SECURITY_VIOLATION;
            DEBUG ((DEBUG_ERROR, "[%d]: RSA Public Key verification failed\n", __LINE__));
            break;
        }

        //
        Buffer = (UINT8*)Image;
        Buffer += CN_SUPPORT_CERT_SIZE;
        HashVector[0] = Buffer;
        HashVectorLen[0] = ImageSize - CN_SUPPORT_CERT_SIZE;
#if defined(USE_AMI_DIGSIG) && USE_AMI_DIGSIG
        Status = DigitalSigProtocol->Hash (
                                DigitalSigProtocol,
                                &gEfiHashAlgorithmSha256Guid,
                                1, HashVector, HashVectorLen, (UINT8*)&Sha256Hash[0]
                                );
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_ERROR, "[%d]: DigitalSigProtocol->Hash(...) failed - %r\n", __LINE__, Status));
            break;
        }
#else
        sha256_vector( 1, HashVector, HashVectorLen, Sha256Hash);
#endif

        Status = BIOS_Verify256 (Rsa2048Block->PublicKey, Sha256Hash, Rsa2048Block->Signature);
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_ERROR, "[%d]: RSA Signature Verify failed\n", __LINE__));
            break;
        }

    } while (FALSE);

    return Status;
}

/**
 * Verify Public key Authentication
 *
 * @param   Pubkey      Public Key of RSA2048
 *
 * @retval  EFI_SUCCESS                 Verify Passed.
 * @retval  EFI_SECURITY_VIOLATION      Verified Failed.
 */
EFI_STATUS
EFIAPI
VerifyPubKeyAUTH (
    UINT8       *PubKey,
    UINTN       PubKeySize
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    typedef UINT8   Sha2Declare[SHA256_DIGEST_SIZE];
    Sha2Declare     PubkeySha2Hash[] = {
                            TPM_FMP_PUBKEY_1_SHA2_HASH,
                            TPM_FMP_PUBKEY_2_SHA2_HASH,
                        };
    Sha2Declare     PubKeyHash;
    UINTN           unIdx = 0;
    CONST UINT8     *HashVector[1];
    UINTN           HashVectorLen[1];

#if defined(USE_AMI_DIGSIG) && USE_AMI_DIGSIG
    AMI_DIGITAL_SIGNATURE_PROTOCOL  *mDigitalSigProtocol = NULL;
#endif

    do
    {

#if defined(USE_AMI_DIGSIG) && USE_AMI_DIGSIG
        Status = gBS->LocateProtocol(
                    &gAmiDigitalSignatureProtocolGuid, NULL, (VOID**)&mDigitalSigProtocol
                    );
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_ERROR, "[%d] Did not locate gAmiDigitalSignatureProtocolGuid\n  -%r\n", __LINE__, Status));
            break;
        }
#endif
        HashVector[0] = PubKey;
        HashVectorLen[0] = PubKeySize;
#if defined(USE_AMI_DIGSIG) && USE_AMI_DIGSIG
        Status = mDigitalSigProtocol->Hash (
                                mDigitalSigProtocol,
                                &gEfiHashAlgorithmSha256Guid,
                                1, HashVector, HashVectorLen, (UINT8*)&PubKeyHash[0]
                                );
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_ERROR, "[%d]: mDigitalSigProtocol->Hash(...) failed - %r\n", __LINE__, Status));
            break;
        }
#else
        sha256_vector( 1, HashVector, HashVectorLen, PubKeyHash);
#endif
        DEBUG (( -1, "[%d]: Verify Pubkey Hash", __LINE__));
        PrintBuf (sizeof (PubKeyHash), PubKeyHash);

        Status = EFI_SECURITY_VIOLATION;
        for (unIdx = 0; unIdx < sizeof(PubkeySha2Hash)/sizeof(PubkeySha2Hash[0]); ++unIdx )
        {
            if ( 0 == CompareMem (PubkeySha2Hash[unIdx], PubKeyHash, SHA256_DIGEST_SIZE))
            {
                DEBUG (( -1, "[%d]: Match the Pubkey in record\n", __LINE__));
                Status = EFI_SUCCESS;
                break;
            }
        }
    } while (FALSE);

    if (EFI_ERROR (Status))
    {
        DEBUG (( -1, "[%d]: Error. Did not find Pubkey in record\n", __LINE__));
    }

    return Status;
}

/*
 * Verify the RSA2048 SHA256 Signature
 *
 * @param   PubKey      Public Key, It must be RSA2048 publick key
 * @param   messageHash Verify message Hash, it must be SHA256
 * @param   SignValue   Signature, it must be RSA2048 signature.
 * */
EFI_STATUS BIOS_Verify256(
    UINT8           *Pubkey,            // Size should be 256 byte
    UINT8           *MessageHash,       // Size should be 32 byte
    UINT8           *SignValue          // Size should be 256 byte
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
#if defined(USE_AMI_DIGSIG) && USE_AMI_DIGSIG
    AMI_DIGITAL_SIGNATURE_PROTOCOL  *DigitalSigProtocol = NULL;
    CRYPT_HANDLE                    PublicKey;
    CRYPT_HANDLE                    HashToVerify;
    CONST UINTN                     PubKeySize = 0x100;
#else
    VOID*                   PubKey = NULL;
    const UINT32            ExpE = 0x10001;
    UINTN                   PubKeySize = 0x100;
    UINT8                   *EncData = SignValue;
    UINTN                   EncDataSize = 0x100;
    UINT8                   DecData[0x100];
    UINTN                   DecDataSize = sizeof(DecData);
    BOOLEAN                 ShowDebugInfo = TRUE;
    UINT8                   *OrigRsaEvaBuf = NULL;
    UINT8                   *RsaEvaBuf = NULL;
    UINTN                   RsaEvaBufSize ;
    void InitCRmm (void* pHeap, UINTN HeapSize);
    void ResetCRmm();
    VOID *crypto_import_rsa2048_public_key(const UINT8 *KeyN, UINTN lenN, const UINT8 *KeyE, UINTN lenE);
    int crypto_rsa_exptmod(const UINT8 *in, UINTN inlen, UINT8 *out, UINTN *outlen,VOID *key, int use_private);
#endif

#if !(defined(USE_AMI_DIGSIG) && USE_AMI_DIGSIG)
    if (TRUE == ShowDebugInfo)
    {
        DEBUG ((DEBUG_INFO, "The BIOS_Verify PubKey:"));
        PrintBuf (256, Pubkey);
        DEBUG ((DEBUG_INFO, "\n"));
        DEBUG ((DEBUG_INFO, "The BIOS_Verify SignValue:"));
        PrintBuf (EncDataSize, EncData);
    }
#endif

    do
    {
#if defined(USE_AMI_DIGSIG) && USE_AMI_DIGSIG
        Status = gBS->LocateProtocol(
                    &gAmiDigitalSignatureProtocolGuid, NULL, (VOID**)&DigitalSigProtocol
                    );
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_ERROR, "[%d] Did not locate gAmiDigitalSignatureProtocolGuid\n  -%r\n", __LINE__, Status));
            break;
        }

        PublicKey.AlgGuid = gEfiCertRsa2048Guid;
        PublicKey.BlobSize = (UINT32)PubKeySize;
        PublicKey.Blob = Pubkey;

        HashToVerify.AlgGuid = gEfiHashAlgorithmSha256Guid;
        HashToVerify.BlobSize = SHA256_DIGEST_SIZE;
        HashToVerify.Blob = MessageHash;

        Status = DigitalSigProtocol->Pkcs1Verify (
                                        DigitalSigProtocol,
                                        &PublicKey,
                                        &HashToVerify,
                                        SignValue,
                                        PubKeySize,
                                        EFI_CRYPT_RSASSA_PKCS1V15
                                        );
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_INFO, "[%d]: Failed, DigitalSigProtocol->Pkcs1Verify(...) - %r\n", __LINE__, Status));
            break;
        }

#else
        RsaEvaBufSize = 0x100000;
        Status = gBS->AllocatePool (EfiBootServicesData, RsaEvaBufSize, &OrigRsaEvaBuf);
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_INFO, "[%d]: Memory Allocate Failed - %r\n", __LINE__, Status));
            break;
        }

        RsaEvaBuf = OrigRsaEvaBuf;
        // Alignment buffer been UINT64
        if ((UINTN)RsaEvaBuf & (sizeof(UINT64)-1))
        {
            RsaEvaBufSize += ((UINTN)RsaEvaBuf & (sizeof(UINT64)-1));
            RsaEvaBufSize -= sizeof (UINT64);
            RsaEvaBuf += sizeof(UINT64);
            RsaEvaBuf -= ((UINTN)RsaEvaBuf & (sizeof(UINT64)-1));
        }

        InitCRmm (RsaEvaBuf, RsaEvaBufSize);
        ResetCRmm ();

        PubKey = crypto_import_rsa2048_public_key( Pubkey, PubKeySize, (UINT8*)&ExpE, 3);
        Status = crypto_rsa_exptmod( EncData, EncDataSize, DecData, &DecDataSize, PubKey, 0);
        if (Status)
        {
            DEBUG ((DEBUG_INFO, "[%d]: BIOS_Verify(...) Error\n", __LINE__));
            break;
        }

        if (TRUE == ShowDebugInfo)
        {
            DEBUG ((DEBUG_INFO, "\nRSA DecData:"));
            PrintBuf (DecDataSize, DecData);
            DEBUG ((DEBUG_INFO, "\nVerify Digest:"));
            PrintBuf (SHA256_DIGEST_SIZE, MessageHash);
        }

        // Compare the Hash and Sign Hash
        if( 0 != CompareMem( &DecData[0x100-SHA256_DIGEST_SIZE], MessageHash, SHA256_DIGEST_SIZE) )
        {
            Status = EFI_SECURITY_VIOLATION;
            break;
        }
#endif

    } while (FALSE);

#if !(defined(USE_AMI_DIGSIG) && USE_AMI_DIGSIG)
    if (NULL == OrigRsaEvaBuf)
    {
        gBS->FreePool (OrigRsaEvaBuf);
        OrigRsaEvaBuf = NULL;
    }
#endif

    return Status;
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
