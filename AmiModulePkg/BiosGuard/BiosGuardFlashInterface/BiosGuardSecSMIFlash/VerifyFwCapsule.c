//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file VerifyFwCapsule.c
    This file contains Verify Aptio FW capsule integrity and performs other 
    security checks

**/
#include <Token.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Protocol/SecSmiFlash.h>
#include <Library/AmiBufferValidationLib.h>
#include <Ppi/FwVersion.h>
#include <Ffs.h>
#include "AmiCertificate.h"
#include <Library/DebugLib.h>

//----------------------------------------------------------------------------
// Function Externs
extern AMI_DIGITAL_SIGNATURE_PROTOCOL *gAmiSig;
extern EFI_SHA256_HASH  *gHashTbl;

#if defined(SecureMod_SUPPORT) && SecureMod_SUPPORT == 1
// extern UINTN     gFwCapMaxSize; // add 4k for capsule's header
UINTN gFwCapMaxSize = FWCAPSULE_IMAGE_SIZE;
// extern EFI_GUID  gFWCapsuleGuid;
extern EFI_GUID  gPRKeyGuid;
// extern EFI_GUID  gFwCapFfsGuid;
EFI_GUID gFWCapsuleGuid         = APTIO_FW_CAPSULE_GUID;
// EFI_GUID gPRKeyGuid             = PR_KEY_GUID;
EFI_GUID gFwCapFfsGuid          = AMI_FW_CAPSULE_FFS_GUID;

extern CRYPT_HANDLE  gpPubKeyHndl;
// extern UINT8     gHashDB[SHA512_DIGEST_SIZE];
UINT8             gHashDB[SHA512_DIGEST_SIZE];

#define ___INTERNAL_CONVERT_TO_STRING___(a) #a
#define CONVERT_TO_STRING(a) ___INTERNAL_CONVERT_TO_STRING___(a)
//----------------------------------------------------------------------------
// Local prototypes
static EFI_STATUS VerifyFwRevision (
    IN APTIO_FW_CAPSULE_HEADER  *FWCapsuleHdr,
    IN UINT8 *RomData
);
EFI_STATUS CapsuleValidate (
    IN OUT UINT8     **pFwCapsule,
    IN OUT APTIO_FW_CAPSULE_HEADER     **pFWCapsuleHdr
);

typedef struct {
    EFI_FFS_FILE_HEADER FfsHdr;
    EFI_COMMON_SECTION_HEADER SecHdr;
    EFI_GUID            SectionGuid;
    UINT8                FwCapHdr[0];
} AMI_FFS_COMMON_SECTION_HEADER;

//----------------------------------------------------------------------------
// Local Variables

const UINT8 *FwBadKey = (UINT8*)"$BAD";

//----------------------------------------------------------------------------
#if IGNORE_RUNTIME_UPDATE_IMAGE_REVISION_CHECK == 0
//----------------------------------------------------------------------------
typedef struct _FID_SECTION {
    EFI_GUID   Guid;
    FW_VERSION FwVersion;
} FID_SECTION;

static EFI_GUID FidSectionGuid = \
    { 0x2EBE0275, 0x6458, 0x4AF9, {0x91, 0xed, 0xD3, 0xF4, 0xED, 0xB1, 0x00, 0xAA }};

const UINT8 *FidSignature = (UINT8*)"$FID";
//----------------------------------------------------------------------------
// Function Definitions

/**    
    Verify Fw revision compatibility
    NewVer > OldVer, newProjectTAGid = oldProjectTAGid
    Local PEI $FID is linked with CspLib. extern FW_VERSION FwVersionData;
    Find $FID in new Fw FVs. Any found should do for us. Use RomMap from Capsule's Hdr
    compare local BB and Main $Fid BIOS Major/Minor revs with New one.

    @param FW_VERSION

    @retval  Status
**/
EFI_STATUS VerifyProjectId (
    IN FW_VERSION      *FwVersionData
)
{
/*
	CHAR8       BiosTag[9];     //BIOS Tag
	EFI_GUID    FirmwareGuid;   //Firmware GUID
	CHAR8       CoreMajorVersion[3];
	CHAR8       CoreMinorVersion[3];
	CHAR8       ProjectMajorVersion[3];
	CHAR8       ProjectMinorVersion[3];
*/
// Project ID, Major, Minor rev 
    char  *strOrgProjectId = CONVERT_TO_STRING(PROJECT_TAG);
    UINTN  Size = sizeof(CONVERT_TO_STRING(PROJECT_TAG));
#if IGNORE_FID_FW_VERSION_GUID_CHECK == 0
    EFI_GUID FirmwareGuid = FW_VERSION_GUID;
#endif //#if IGNORE_FID_FW_VERSION_GUID_CHECK == 0
// DEBUG_CODE (
//     char   strProjectId[sizeof(CONVERT_TO_STRING(PROJECT_TAG))];

//     SetMem(&strProjectId, Size, 0);
//     CopyMem( strProjectId, FwVersionData->BiosTag, Size-1);
//     DEBUG ((DEBUG_INFO, "Org/New BiosTag: %a=%a\nOrg/New ProjVer: %d=%d\nOrg/New FwGuid: %g=%g\n",
//         strOrgProjectId, strProjectId,(PROJECT_MAJOR_VERSION*100+PROJECT_MINOR_VERSION),
//         (AsciiStrDecimalToUintn(FwVersionData->ProjectMajorVersion)*100+AsciiStrDecimalToUintn(FwVersionData->ProjectMinorVersion)),
//         &FirmwareGuid, &(FwVersionData->FirmwareGuid)
//     ));
// );
    if (!Size || CompareMem (strOrgProjectId, FwVersionData->BiosTag, Size-1)) return EFI_SECURITY_VIOLATION;
#if IGNORE_FID_FW_VERSION_GUID_CHECK == 0
    if(!CompareGuid(&FirmwareGuid, &(FwVersionData->FirmwareGuid)) ) return EFI_SECURITY_VIOLATION;
#endif

#if IGNORE_IMAGE_ROLLBACK == 0
    if((AsciiStrDecimalToUintn(FwVersionData->ProjectMajorVersion)*100+AsciiStrDecimalToUintn(FwVersionData->ProjectMinorVersion)) <
       (PROJECT_MAJOR_VERSION*100+PROJECT_MINOR_VERSION) 
     ){
        return EFI_INCOMPATIBLE_VERSION;
    }
#endif

    return EFI_SUCCESS;
}

/**    
    Function to read FFS FID data structure from the given data buffer

    @param **Fid - pointer to output buffer
    @param *pFV - pointer to data buffer to read from

    @retval  Status
**/
BOOLEAN GetFidData(
    IN  VOID           *pFV,
    IN  UINT32          Size,
    OUT FW_VERSION    **FwVersionData
)
{
//    UINT32 Signature;
    UINT8 *SearchPointer;
    FID_SECTION *Section;

// Simplified search by $FID signature only.
//    SearchPointer = (UINT32 *)((UINT8 *)pFV + sizeof(EFI_GUID));
//    Signature = FidSectionGuid.Data1;
    SearchPointer = (UINT8 *)pFV;
    do {
//        if(*SearchPointer == Signature) {
            Section = (FID_SECTION *)SearchPointer;
            if(CompareGuid(&FidSectionGuid, &(Section->Guid)) && 
               (*((UINT32*)(&Section->FwVersion.FirmwareID[0])) == *(UINT32*)FidSignature)){ 
                *FwVersionData = &Section->FwVersion;
                return TRUE;
            }
//        }
    } while( SearchPointer++ < (UINT8*)((UINTN)pFV+Size));

    return FALSE;
}

/**    
    Verify Fw revision compatibility
    NewVer > OldVer, newProjectTAGid = oldProjectTAGid
    Local PEI $FID is linked with CspLib. extern FW_VERSION FwVersionData;
    Find $FID in new Fw FVs. Any found should do for us. Use RomMap from Capsule's Hdr
    compare local BB and Main $Fid BIOS Major/Minor revs with New one.

    @param *pCapsule

    @retval  Status
**/
static EFI_STATUS VerifyFwRevision (
    IN APTIO_FW_CAPSULE_HEADER  *FWCapsuleHdr,
    IN UINT8 *RomData
)    
{
    ROM_AREA                *Area;
    EFI_PHYSICAL_ADDRESS    FvAddress;
    FW_VERSION             *FwVersionData;

    Area = (ROM_AREA *)((UINTN)FWCapsuleHdr+FWCapsuleHdr->RomLayoutOffset);
    for (; Area->Size != 0; Area++) {
        if (!(Area->Attributes & ROM_AREA_FV_SIGNED)) 
            continue;
        //  $FID can be in FV with either PEI or DXE
        if (!(Area->Attributes & (ROM_AREA_FV_PEI+ROM_AREA_FV_DXE))) 
            continue;

        FvAddress = (EFI_PHYSICAL_ADDRESS)RomData + (Area->Offset);
        if (GetFidData((UINT8*)FvAddress, Area->Size, &FwVersionData)) {
            return VerifyProjectId(FwVersionData);
        }
    } 
// At least one FW block must be signed OR no $FID structure found in the new FW image
    return EFI_INCOMPATIBLE_VERSION;
}

#endif // #if IGNORE_RUNTIME_UPDATE_IMAGE_REVISION_CHECK == 0

/**    
    Function to read FW Cap Sig data from Ffs

    @param **pFwCapHdr - pointer to output buffer
    @param *pCapsule - pointer to data buffer to read from

    @retval  Status - EFI_SUCCESS if Capsule Hdr with Signature is retrieved
**/
EFI_STATUS FindCapHdrFFS(
    IN  VOID    *pCapsule,
    OUT UINT8 **pFfsData
)
{
    UINT32 Signature;
    UINT32 *SearchPointer;
    AMI_FFS_COMMON_SECTION_HEADER *FileSection;
    APTIO_FW_CAPSULE_HEADER *pFwCapHdr;
    static EFI_GUID FwCapSectionGuid = AMI_FW_CAPSULE_SECTION_GUID;

    SearchPointer = (UINT32 *)((UINT8 *)pCapsule - sizeof(AMI_FFS_COMMON_SECTION_HEADER) + FWCAPSULE_MAX_PAYLOAD_SIZE);
    Signature = gFwCapFfsGuid.Data1;
    do {
        if(*SearchPointer == Signature) {
            FileSection = (AMI_FFS_COMMON_SECTION_HEADER *)SearchPointer;
            if(CompareGuid(&gFwCapFfsGuid, &(FileSection->FfsHdr.Name))
               && CompareGuid(&FwCapSectionGuid, &(FileSection->SectionGuid))
            ){
                pFwCapHdr = (APTIO_FW_CAPSULE_HEADER*)(FileSection->FwCapHdr);
                // just a sanity check - Cap Size must match the Section size
                if(((*(UINT32 *)FileSection->FfsHdr.Size) & 0xffffff) >=
                        pFwCapHdr->CapHdr.HeaderSize + sizeof(AMI_FFS_COMMON_SECTION_HEADER) &&
                    CompareGuid((EFI_GUID*)&pFwCapHdr->CapHdr.CapsuleGuid, &gFWCapsuleGuid)
                ){
                    *pFfsData = (UINT8*)pFwCapHdr;
                        return EFI_SUCCESS;
                }
            }
        }
    } while(SearchPointer-- != pCapsule);

    return EFI_NOT_FOUND;
}
#endif //#if defined(SecureMod_SUPPORT) && SecureMod_SUPPORT == 1

/**    
    The Rom image hash is calculated based on info from the Rom Area map

    @param Payload - pointer to a FW Image
    @param FwCapsuleHdr - pointer to a FW Capsule Hdr
    @param RomSize - Size of Rom Image
    @param HashAlgorithm
    @param HashDB

    @retval EFI_SUCCESS - capsule processed successfully
    @retval EFI_DEVICE_ERROR - capsule processing failed
**/
EFI_STATUS HashFwRomMapImage (
    IN APTIO_FW_CAPSULE_HEADER  *FWCapsuleHdr,
    IN UINT8                    *Payload,
    IN UINTN                     RomSize,
    IN EFI_GUID                 *HashAlgorithm,
    IN OUT UINT8                *HashDB
){
    EFI_STATUS  Status = EFI_SUCCESS;
    ROM_AREA    *RomAreaTbl;
    UINTN       *Addr;
    UINTN       *Len;
    UINTN        i, RomMap_size, max_num_elem, num_elem, max_hash_elem;

    RomAreaTbl = (ROM_AREA *)((UINTN)FWCapsuleHdr+FWCapsuleHdr->RomLayoutOffset);

    RomMap_size = FWCapsuleHdr->RomImageOffset-FWCapsuleHdr->RomLayoutOffset;
    max_num_elem = RomMap_size/sizeof(ROM_AREA);
// assume max size of RomMap array = RomMap_size/sizeof(ROM_AREA);
// or better yet ...calculate exact number
    num_elem = 0;
    for (i=0; i < max_num_elem && RomAreaTbl[i].Size != 0; i++ )
    {   
        if (RomAreaTbl[i].Attributes & ROM_AREA_FV_SIGNED)
            num_elem++;
    }
    max_num_elem  = i;
    max_hash_elem = num_elem+2; // add 2 extra entries
    DEBUG ((DEBUG_INFO, "Max Num elem %d\nNum Hash elem %d\n", max_num_elem, max_hash_elem));
    Addr = (UINTN*)gHashTbl;
    Len = (UINTN*)((UINTN)gHashTbl + max_hash_elem*sizeof(UINTN));

    num_elem = 0;
    for(i=0; i < max_num_elem && num_elem < max_hash_elem && RomAreaTbl[i].Size != 0; i++)
    {
        if(!(RomAreaTbl[i].Attributes & ROM_AREA_FV_SIGNED)) 
            continue;
    // sanity check for buffer overruns
        if(RomAreaTbl[i].Offset > RomSize || 
           ((UINT64)RomAreaTbl[i].Offset + RomAreaTbl[i].Size) > RomSize )
            return EFI_SECURITY_VIOLATION;
    // RomArea only holds offsets within a payload
        Addr[num_elem] = (UINTN)Payload + RomAreaTbl[i].Offset;
        Len[num_elem] = RomAreaTbl[i].Size;

        num_elem++;

    }
    if(num_elem >= max_hash_elem) return EFI_SECURITY_VIOLATION;
//
//  Hash of Capsule Hdr + FW Certificate Hdr
//
    if(FWCapsuleHdr->CapHdr.Flags & CAPSULE_FLAGS_CAPHDR_IN_SIGNCERT) {
        Addr[num_elem] = (UINTN) FWCapsuleHdr;
        Len[num_elem] = (UINTN)&FWCapsuleHdr->FWCert.SignCert.CertData - (UINTN)FWCapsuleHdr;
        num_elem++;
        if(num_elem >= max_hash_elem) 
            return EFI_SECURITY_VIOLATION;
    }
//
//  Hash of the ROM_MAP table
//
    Addr[num_elem] = (UINTN)RomAreaTbl;
    Len[num_elem] = (i+1)*sizeof(ROM_AREA);
    num_elem++;

// DEBUG_CODE (
// for (i=0; i<num_elem; i++) DEBUG ((DEBUG_INFO, "Hash Range %2d: %08lX:%08lX (%4X)\n", i+1, 
//             ((UINTN)Addr[i]>=(UINTN)Payload)?((UINTN)Addr[i]-(UINTN)Payload):((UINTN)Addr[i]-(UINTN)FWCapsuleHdr), 
//             ((UINTN)Addr[i]>=(UINTN)Payload)?((UINTN)Addr[i]+Len[i]-(UINTN)Payload):((UINTN)Addr[i]+Len[i]-(UINTN)FWCapsuleHdr),
//             (UINT32)*(UINT32*)Addr[i]));
// );
    Status = gAmiSig->Hash(gAmiSig, HashAlgorithm/*&gEfiHashAlgorithmSha256Guid*/, 
                num_elem, (const UINT8**)Addr,  (const UINTN*)Len, HashDB );

    for (i=0; i<16; i++) DEBUG ((DEBUG_INFO," %02X", (HashDB[i]) ));
    DEBUG ((DEBUG_INFO, "\nHash of FW Image %r\nSHA Algorithm %g\n", Status, HashAlgorithm));

    return Status;
}

#if defined(SecureMod_SUPPORT) && SecureMod_SUPPORT == 1
/**    
    This code verifies FW Capsule is genuine, 
    and performs following checks on the image:
        1. Signing certificate is chained to a root Platform key
        2. Integrity check. Image Signature verification

    @param Payload - pointer to a FW Image
    @param FwCapsuleHdr - pointer to a FW Capsule Hdr
    @param RomSize - Size of Rom Image

    @retval EFI_SUCCESS - capsule processed successfully
    @retval EFI_DEVICE_ERROR - capsule processing failed
**/
EFI_STATUS VerifyFwCertPkcs7 (
    IN APTIO_FW_CAPSULE_HEADER  *FWCapsuleHdr,
    IN UINT8                    *Payload,
    IN UINTN                     RomSize
){
    EFI_STATUS              Status;
    UINT8                  *Pkcs7Cert, *pDigest, *TrustCert;
    UINTN                   Pkcs7Cert_len, DigestLen, CertSize;
    EFI_GUID               *HashAlgorithm;
    UINT8                   DigestAlgo;
    UINT8                  *pDigestAlgo;
    UINTN                   Size;

    EFI_CERT_X509_SHA256    HashCert;

    DEBUG ((DEBUG_INFO, "Verify Fw Pkcs7 Cert\n"));
//
// 1. Verify Platform Key algo matches x509 cert or Sha256 (possibly a hash of x509 cert)
//
    if(CompareGuid(&gpPubKeyHndl.AlgGuid, &gEfiCertX509Guid)) { 
        TrustCert = gpPubKeyHndl.Blob;
        CertSize  = gpPubKeyHndl.BlobSize;
    } else
    if(CompareGuid(&gpPubKeyHndl.AlgGuid, &gEfiCertSha256Guid)) {
        SetMem((UINT8*)&HashCert, sizeof(HashCert), 0);
        CopyMem(HashCert.ToBeSignedHash, gpPubKeyHndl.Blob, SHA256_DIGEST_SIZE);
        TrustCert = (UINT8*)&HashCert;
        CertSize = sizeof(EFI_CERT_X509_SHA256);
    } else 
        return EFI_UNSUPPORTED;

  pDigest = &gHashDB[0];
  Pkcs7Cert = (UINT8*)&FWCapsuleHdr->FWCert.SignCert.CertData; 
  Pkcs7Cert_len = FWCapsuleHdr->FWCert.SignCert.Hdr.Hdr.dwLength-sizeof(WIN_CERTIFICATE_UEFI_GUID_1);

  // get Digest Algorithm
  Size         = 0;  
  pDigestAlgo  = (UINT8*)&DigestAlgo;
  Status = gAmiSig->Pkcs7Verify( gAmiSig,
                      Pkcs7Cert, Pkcs7Cert_len,
                      NULL,
                      0,
                      &pDigestAlgo,
                      &Size,
                      Pkcs7GetDigestAlgorithm,
                      LOCK
                          );
  if (EFI_ERROR(Status)) 
    return Status;

  switch(DigestAlgo) {
      case SHA256: 
          HashAlgorithm = &gEfiHashAlgorithmSha256Guid;
          DigestLen = SHA256_DIGEST_SIZE;
      break;
      case SHA384: 
          HashAlgorithm = &gEfiHashAlgorithmSha384Guid;
          DigestLen = SHA384_DIGEST_SIZE;
      break;
      case SHA512: 
          HashAlgorithm = &gEfiHashAlgorithmSha512Guid;
          DigestLen = SHA512_DIGEST_SIZE;
      break;
      default: 
          DEBUG ((DEBUG_INFO, "Unsupported Hash Algorithm(1-3) %d\n", DigestAlgo));
          return EFI_UNSUPPORTED;
  }

// 2. Verify Signing Cert Signature
//
// 2.1 The Rom image hash is calculated based on info from the Rom Area map
//
    Status = HashFwRomMapImage(FWCapsuleHdr, Payload, RomSize, HashAlgorithm, gHashDB);
    if (EFI_ERROR(Status)) return Status;

// 2.2 Verify Fw Certificate
    Status = gAmiSig->Pkcs7Verify( gAmiSig,
                     Pkcs7Cert, Pkcs7Cert_len,           // Pkcs7Cert
                     TrustCert, CertSize,
                     &pDigest, &DigestLen,               // In/OutData
                     Pkcs7CertValidate,
                     RELEASE                             // Flags, mutex
                     );

    return Status;
}

/**    
    This code verifies FW Capsule is genuine, 
    and performs following checks on the image:
        1. Signing certificate is signed with trusted Root Platform key
        2. Integrity check. Image Signature verification

    @param Payload - pointer to a FW Image
    @param FwCapsuleHdr - pointer to a FW Capsule Hdr
    @param RomSize - Size of Rom Image

    @retval EFI_SUCCESS - capsule processed successfully
    @retval EFI_DEVICE_ERROR - capsule processing failed
**/
EFI_STATUS VerifyFwCertRsa2048Sha256 (
    IN APTIO_FW_CAPSULE_HEADER  *FWCapsuleHdr,
    IN UINT8                    *Payload,
    IN UINTN                     RomSize
){
    EFI_STATUS              Status;
    CRYPT_HANDLE            HashHndl;
    CRYPT_HANDLE            PubKeyHndl;
    UINT8                   *pSig;
    UINT32                  Flags;
    UINT8                   *Addr;
    UINTN                   Size;
    EFI_CERT_BLOCK_RSA_2048_SHA256* pRootCert;

    Flags = (FWCapsuleHdr->CapHdr.Flags & CAPSULE_FLAGS_RSA_PSS_PADDING_SCHEME)?EFI_CRYPT_RSASSA_PSS:EFI_CRYPT_RSASSA_PKCS1V15;

    HashHndl.AlgGuid = gEfiHashAlgorithmSha256Guid;
    HashHndl.BlobSize =  SHA256_DIGEST_SIZE;
    HashHndl.Blob = gHashDB;

    PubKeyHndl.AlgGuid = gEfiCertRsa2048Guid;
    PubKeyHndl.BlobSize =  DEFAULT_RSA_KEY_MODULUS_LEN;
//
// 1. Compare Capsule's Sign Cert key with Platform Root Key
//
    PubKeyHndl.Blob = (UINT8*)FWCapsuleHdr->FWCert.SignCert.CertData.PublicKey;
    Status = gAmiSig->VerifyKey(gAmiSig, &gPRKeyGuid, &PubKeyHndl);
    //  Skip the RootCert key checking if SignCert Key and PR Key are matching
    if(EFI_ERROR(Status)) {
//
// 1.1 Compare Platform Root with Capsule's Key from a Root Key store
//
        for (pRootCert = &FWCapsuleHdr->FWCert.RootCert; 
            (UINTN)pRootCert < ((UINT64)(UINTN)&FWCapsuleHdr->FWCert+FWCapsuleHdr->FWCert.SignCert.Hdr.Hdr.dwLength)
                 && pRootCert->PublicKey[0]!=0;
            pRootCert++) 
        {
            PubKeyHndl.Blob = pRootCert->PublicKey;
            Status = gAmiSig->VerifyKey(gAmiSig, &gPRKeyGuid, &PubKeyHndl);
DEBUG ((DEBUG_INFO, "Compare RootCert Key == FW Key : %r (0x%4X, ..)\n", Status, (UINT32)*PubKeyHndl.Blob));
            if (EFI_ERROR(Status)) continue;
//
// 2. Verify RootCert.Signature
//
// 2.1  Compute FWCert.SignCert.PublicKey Hash
            if(FWCapsuleHdr->CapHdr.Flags & CAPSULE_FLAGS_SIGNKEY_IN_ROOTCERT)
            {
                Addr = (UINT8*)&FWCapsuleHdr->FWCert.SignCert.CertData.PublicKey;
                Size = DEFAULT_RSA_KEY_MODULUS_LEN;
            } else
// 2.2  Compute FWCert.SignCert Hash
            {
                Addr = (UINT8*)&FWCapsuleHdr->FWCert.SignCert;
                Size = sizeof(AMI_CERTIFICATE_RSA2048_SHA256);
            }

            Status = gAmiSig->Hash(gAmiSig, &gEfiHashAlgorithmSha256Guid, 1,(CONST UINT8**)&Addr,(CONST UINTN*)&Size, (UINT8*)gHashDB); 
            if (EFI_ERROR(Status)) break;
        
            pSig = (void*)pRootCert->Signature; 
            Status = gAmiSig->Pkcs1Verify(gAmiSig, &PubKeyHndl, &HashHndl, pSig, DEFAULT_RSA_SIG_LEN, Flags); 
DEBUG ((DEBUG_INFO, "Verify Root Cert : %r\n", Status));
            break;
        }
    }
    if (EFI_ERROR(Status)) return EFI_SECURITY_VIOLATION;
// 3. Verify Signing Cert Signature
//
// 3.1 The Rom image hash is calculated based on info from the Rom Area map
//
    Status = HashFwRomMapImage(FWCapsuleHdr, Payload, RomSize, &gEfiHashAlgorithmSha256Guid, gHashDB);
    if (EFI_ERROR(Status)) return Status;

    pSig = (void*)FWCapsuleHdr->FWCert.SignCert.CertData.Signature; 
    PubKeyHndl.Blob = (UINT8*)FWCapsuleHdr->FWCert.SignCert.CertData.PublicKey;
    Status = gAmiSig->Pkcs1Verify(gAmiSig, &PubKeyHndl, &HashHndl, pSig, DEFAULT_RSA_SIG_LEN, Flags); 

    return Status;
}

/**    
    This code verifies FW Capsule is genuine, 
    and performs following checks on the image:
        1. FWCapsule Header format
        2. Signer Certificate key is chained to root Platform key
        3. Integrity check. Image Signature verification
        4. Re-Play protection. Verifies that new FW image version is newer then the current one

    @param pFwCapsule - pointer to a FW Image
    @param pFwCapsuleHdr - return a pointer to a FW Capsule Hdr(optional if parameter is not NULL)

    @retval EFI_SUCCESS - capsule processed successfully
    @retval EFI_DEVICE_ERROR - capsule processing failed
**/
EFI_STATUS CapsuleValidate (
    IN OUT UINT8     **pFwCapsule,
    IN OUT APTIO_FW_CAPSULE_HEADER     **pFWCapsuleHdr
){
    EFI_STATUS              Status = EFI_DEVICE_ERROR;
    APTIO_FW_CAPSULE_HEADER *FWCapsuleHdr;
    UINTN                   RomSize;
    UINT8                   *Payload;

/*
 - CapsuleValidate 
     - Look up Capsule GUID
         - Found - 
            update pFwCapsule ptr to beginning of BIOS ROM data
            continue with Image Verify
         - Not found at offs 0 - assume Cap Hdr in FFS
            Call GetSigFFS
            locate FFS by Hole GUID, Sec GUID
             if found, update FWCapsuleHdr,
            continue with Image Verify
*/
// proper FW Capsule presence check
    if(*pFwCapsule == NULL)
        return EFI_SECURITY_VIOLATION;

    FWCapsuleHdr = (APTIO_FW_CAPSULE_HEADER*)*pFwCapsule;
    Payload = *pFwCapsule;

// verify Capsule Mailbox points to FW_CAPSULE hdr
    if(CompareGuid((EFI_GUID*)&FWCapsuleHdr->CapHdr.CapsuleGuid, &gFWCapsuleGuid))
    {
// Update Payload to point to beginning of Bios ROM
        Payload = (UINT8*)((UINTN)FWCapsuleHdr + FWCapsuleHdr->RomImageOffset);
        if ((UINTN)Payload < (UINTN)FWCapsuleHdr)
            return EFI_SECURITY_VIOLATION;

        *pFwCapsule = Payload;
    }
    else
    {
        DEBUG ((DEBUG_INFO, "Looking for embedded Signature...\n"));
        if(EFI_ERROR(FindCapHdrFFS(Payload, (UINT8**)&FWCapsuleHdr)))
            return EFI_SECURITY_VIOLATION;
    }

    RomSize = FWCapsuleHdr->CapHdr.CapsuleImageSize - FWCapsuleHdr->RomImageOffset;
    DEBUG ((DEBUG_INFO, "Fw Capsule GUID %g\nPayload size 0x%X\n", &(FWCapsuleHdr->CapHdr.CapsuleGuid), RomSize));

// Aptio FW Capsule only supporting WIN_CERT_TYPE_EFI_GUID 
// sanity check for buffer overruns
    if((RomSize > gFwCapMaxSize) ||
       (FWCapsuleHdr->FWCert.SignCert.Hdr.Hdr.wCertificateType != WIN_CERT_TYPE_EFI_GUID) ||
       (FWCapsuleHdr->CapHdr.CapsuleImageSize > FWCAPSULE_IMAGE_SIZE) ||
       (FWCapsuleHdr->CapHdr.HeaderSize > FWCapsuleHdr->CapHdr.CapsuleImageSize) ||
       (FWCapsuleHdr->CapHdr.HeaderSize > FWCapsuleHdr->RomImageOffset) ||
       (FWCapsuleHdr->RomImageOffset > (FWCAPSULE_IMAGE_SIZE-FWCAPSULE_MAX_PAYLOAD_SIZE)) || // 16k is a MAX possible FwCap Hdr size
       (FWCapsuleHdr->RomLayoutOffset > FWCapsuleHdr->RomImageOffset) ||
       ((UINT64)FWCapsuleHdr->FWCert.SignCert.Hdr.Hdr.dwLength + offsetof(APTIO_FW_CAPSULE_HEADER, FWCert) >
         FWCapsuleHdr->RomLayoutOffset)
    )
        return EFI_SECURITY_VIOLATION;

    // update return argument with a ptr to FwCapHdr
    if(pFWCapsuleHdr)
        *pFWCapsuleHdr = FWCapsuleHdr;

    // Skip integrity check if the dummy FWkey is detected
    // Only Capsule's Hdr structure in verified in this phase
    if(*((UINT32*)(gpPubKeyHndl.Blob)) == *(UINT32*)FwBadKey) {
        DEBUG ((DEBUG_INFO, "WARNING! FW Key store if empty\n"));
        return EFI_INCOMPATIBLE_VERSION;
    }
    // Key buffer inside SMRAM
    if(EFI_ERROR(AmiValidateSmramBuffer(gpPubKeyHndl.Blob, gpPubKeyHndl.BlobSize))
    )
        return EFI_SECURITY_VIOLATION;
// Begin Authentication
    if(CompareGuid((EFI_GUID*)&FWCapsuleHdr->FWCert.SignCert.Hdr.CertType, &gEfiCertPkcs7Guid))
        Status = VerifyFwCertPkcs7(FWCapsuleHdr, Payload, RomSize);
    else
        Status = VerifyFwCertRsa2048Sha256(FWCapsuleHdr, Payload, RomSize);
    DEBUG ((DEBUG_INFO, "Signature verify %r\n", Status));
    if (EFI_ERROR(Status)) return Status;

#if IGNORE_RUNTIME_UPDATE_IMAGE_REVISION_CHECK == 0
    Status = VerifyFwRevision(FWCapsuleHdr, Payload);
    DEBUG ((DEBUG_INFO, "FW Revision test %r\n", Status));
#endif

    return Status;
}
#endif //#if defined(SecureMod_SUPPORT) && SecureMod_SUPPORT == 1

