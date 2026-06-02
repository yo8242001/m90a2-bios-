//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiBiosGuardVerifyRomPeiLib.c


*/

#include <Token.h>
#include <Uefi.h>
#include <Base.h>
#include <Library/BaseMemoryLib.h>
#include <Library/HobLib.h>
#include <Library/DebugLib.h>
#include <AmiBiosGuardHeader.h>
#include <Protocol/AmiDigitalSignature.h>
#include "BaseCryptLib.h"
#include <PPI/CryptoPPI.h>
#include <Library/BaseMemoryLib.h>
#include <Library/HobLib.h>
#include <AmiBiosGuard.h>
#include "AmiCertificate.h"

CONST EFI_PEI_SERVICES  **gPeiServices;
static AMI_CRYPT_DIGITAL_SIGNATURE_PPI *gpAmiSigPPI=NULL;

/**    
    Swap byte reverse.

    @param Key - pointer to the public key
    
    @retval  EFI_SUCCESS - Set Capsule Update EFI Variable success.
**/
VOID SwapByteReverse(
    UINT8           *Key
)
{
    UINTN       unKeySize = 0x100;
    UINTN       unIdx, unLastOfst;
    UINT8       u8TmpVal;

    for( unIdx=0, unLastOfst=0xff; unIdx < unKeySize/2; ++unIdx, --unLastOfst ) {
        u8TmpVal = Key[unIdx];
        Key[unIdx] = Key[unLastOfst];
        Key[unLastOfst] = u8TmpVal;
    }
}

/**    
    Verify Image hash value with signature.

    @param Pubkey - pointer to the public key
    @param unTpmPubKeySize - size of the public key
    @param messageHash - verify Image hash
    @param SignValue - pointer to the signature
    @param unSignSize - size of the signature

    @retval  EFI_SUCCESS - Set Capsule Update EFI Variable success.
**/
EFI_STATUS BIOS_Verify256(
    EFI_PEI_SERVICES    **PeiServices,
    UINT8               *Pubkey,
    UINTN               unTpmPubKeySize,
    UINT8               *messageHash,
    UINT8               *SignValue,
    UINTN               unSignSize
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT8                   *pDecData;
    UINTN                   pDecDataSize = 0x100;
    struct crypto_rsa_key*  pPubKey = NULL;
    const UINT32            expE = 0x10001;
    UINT8                   *pPubkey = NULL;
    UINTN                   PubKeySize = 0x100;
    UINT8                   *pEncData;
    UINTN                   unEncDataSize;

    Status = ((*PeiServices)->AllocatePool)((CONST EFI_PEI_SERVICES **)PeiServices, pDecDataSize, (VOID **)&pPubkey);
    ASSERT_EFI_ERROR(Status);
    if (EFI_ERROR(Status)) {
        DEBUG((DEBUG_ERROR, "Fail to allocate memory\n"));
        return Status;
    }
    CopyMem( pPubkey, Pubkey, PubKeySize );
    
    SwapByteReverse( pPubkey );

    Status = ((*PeiServices)->AllocatePool)((CONST EFI_PEI_SERVICES **)PeiServices, pDecDataSize, (VOID **)&pDecData);
    ASSERT_EFI_ERROR(Status);
    if (EFI_ERROR(Status)) {
        DEBUG((DEBUG_ERROR, "Fail to allocate memory1\n"));
        return Status;
    }

    ResetCRmm();

    pEncData = SignValue;
    unEncDataSize = unSignSize;

    pPubKey = crypto_import_rsa2048_public_key( pPubkey, PubKeySize, (UINT8*)&expE, 3);
    Status = crypto_rsa_exptmod( (UINT8*)pEncData, unEncDataSize, pDecData, &pDecDataSize, pPubKey, 0);
    if (EFI_ERROR(Status)) {
        goto Verify_RSASSAPKCS1v15_SHA1_end;
    }
    
    // Compare the Hash and Sign Hash
    if( 0 == CompareMem( &pDecData[0x100-SHA256_DIGEST_SIZE], messageHash, SHA256_DIGEST_SIZE) ) {
        Status = EFI_SUCCESS;
    } else {
        Status = EFI_UNSUPPORTED;
    }

Verify_RSASSAPKCS1v15_SHA1_end:
    //
    // security concern need to clear the key data.
    //
    SetMem(pPubkey, PubKeySize, 0xff);
    SetMem(pDecData, SHA256_DIGEST_SIZE, 0xff);

    return Status;
}

#if defined(SHA256_FULL_IMAGE_WAY) && SHA256_FULL_IMAGE_WAY == 2

/**
    The Rom image hash is calculated based on info from the Rom Area map

    @param[in]   FwCapsuleHdr - pointer to a FW Capsule Hdr
    @param[in]   Payload - pointer to a FW Image
    @param[in]   RomSize - Size of Rom Image
    @param[in]   HashAlgorithm
    @param[in]   HashDB

    @retval      Status 
                 EFI_SUCCESS
                 EFI_SECURITY_VIOLATION
**/
EFI_STATUS BgHashFwRomMapImage (
    IN APTIO_FW_CAPSULE_HEADER  *FWCapsuleHdr,
    IN UINT8                    *Payload,
    IN UINTN                     RomSize,
    IN EFI_GUID                 *HashAlgorithm,
    IN OUT UINT8                *HashDB
){
    EFI_STATUS  Status = EFI_SUCCESS;
    ROM_AREA    *RomAreaTbl;
// Allocate Hash Descr table
    UINTN *AddrList=NULL;
    UINTN *LenList=NULL;
    UINTN HashNumElem=0;

    UINTN    i, RomMap_size, max_num_elem, num_elem;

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
    // at least one signed range must be included
    if(num_elem == 0) return EFI_SECURITY_VIOLATION;
    max_num_elem=i;
    num_elem+=2; // add 2 extra entries
    if(!AddrList || !HashNumElem || HashNumElem<num_elem) {
        HashNumElem = num_elem;
        i = num_elem*sizeof(UINTN);
        Status = (*gPeiServices)->AllocatePool(gPeiServices, i*2, (void**)&AddrList);
        ASSERT_EFI_ERROR (Status);
        if(EFI_ERROR(Status)) return Status;
        LenList = (UINTN*)((UINTN)AddrList + i);
    }
    num_elem = 0;
    for(i=0; i < max_num_elem && num_elem < HashNumElem && RomAreaTbl[i].Size != 0; i++)
    {
        if(!(RomAreaTbl[i].Attributes & ROM_AREA_FV_SIGNED)) 
            continue;
    // sanity check for buffer overruns
        if(RomAreaTbl[i].Offset > RomSize ||
           ((UINT64)RomAreaTbl[i].Offset + RomAreaTbl[i].Size) > RomSize )
            return EFI_SECURITY_VIOLATION;
    // RomArea only holds offsets within a payload
        AddrList[num_elem] = (UINTN)Payload + RomAreaTbl[i].Offset;
        LenList[num_elem] = RomAreaTbl[i].Size;

        num_elem++;
    }
    if(num_elem >= HashNumElem) return EFI_SECURITY_VIOLATION;
//
//  Hash of Capsule Hdr + FW Certificate Hdr
//
    if(FWCapsuleHdr->CapHdr.Flags & CAPSULE_FLAGS_CAPHDR_IN_SIGNCERT) {
        AddrList[num_elem] = (UINTN) FWCapsuleHdr;
        LenList[num_elem] = (UINTN)&FWCapsuleHdr->FWCert.SignCert.CertData - (UINTN)FWCapsuleHdr;
        num_elem++;
        if(num_elem >= HashNumElem) return EFI_SECURITY_VIOLATION;
    }
//
//  Hash of the ROM_MAP table
//
    AddrList[num_elem] = (UINTN)RomAreaTbl;
    LenList[num_elem] = (i+1)*sizeof(ROM_AREA);
    num_elem++;

    Status = gpAmiSigPPI->Hash(gpAmiSigPPI, HashAlgorithm,
                 num_elem, (const UINT8**)AddrList,  (const UINTN*)LenList, HashDB );

    DEBUG ((DEBUG_INFO, "FW Hash: %r\nSHA Algorithm: %g\n", Status, HashAlgorithm));

    return Status;
}

/**    
    This function is use to verify whole Image in PEI phase
    
    @param OriBiosGuardImageAddr - pointer to the verify image
    @param ImageSize - size of the verify image

    @retval  EFI_SUCCESS - Image is verify pass.
**/
EFI_STATUS
AmiBiosGuardVerifiyBiosImage(
  EFI_PEI_SERVICES         **PeiServices,
  EFI_PHYSICAL_ADDRESS     OriBiosGuardImageAddr,
  UINT32                   ImageSize
)
{
    EFI_STATUS          Status;
    BIOSGUARD_HOB       *BiosGuardHobPtr;
    UINT8               *Pubkey;
    UINT32              AmiBiosGuardHeaderLength = 0;
    BGUP_HEADER         *BgupHdr;
    VOID                *BiosGuardSha256Context;
    UINTN               BiosGuardHashDataSize = 0;
    UINT8               BiosGuardHash256Val[32];
    UINT8               *PubKeyHash;
    EFI_GUID            BiosGuardHobGuid = BIOSGUARD_HOB_GUID;
    APTIO_FW_CAPSULE_HEADER         *FWCapsuleHdr;
    EFI_GUID                        FWCapsuleGuid = APTIO_FW_CAPSULE_GUID;
    UINT8                           *SingData;

    gPeiServices = PeiServices;
    Status = (*PeiServices)->LocatePpi(PeiServices, &gAmiDigitalSignaturePPIGuid, 0, NULL, (void**)&gpAmiSigPPI);
    if(EFI_ERROR(Status)) return Status;

    FWCapsuleHdr = (APTIO_FW_CAPSULE_HEADER*)(OriBiosGuardImageAddr + ImageSize - FWCAPSULE_IMAGE_ALLIGN);
    
    // Get stored BiosGuard public key hash
    BiosGuardHobPtr = GetFirstGuidHob (&BiosGuardHobGuid);
    if (BiosGuardHobPtr == NULL) {        
        DEBUG ((DEBUG_ERROR, "Error! Can not get BiosGuard HOB!!!\n"));
        return EFI_NOT_FOUND;
    } 
    PubKeyHash = BiosGuardHobPtr->Bgpdt.PkeySlot0;   
    
    AmiBiosGuardHeaderLength = *(UINT32*)(UINTN)OriBiosGuardImageAddr;
    BgupHdr = (BGUP_HEADER*)((UINTN)OriBiosGuardImageAddr + AmiBiosGuardHeaderLength);
    AmiBiosGuardHeaderLength += (BgupHdr->ScriptSectionSize + sizeof(BGUP_HEADER) + BgupHdr->DataSectionSize);    
    Pubkey = (UINT8 *)(UINTN)(OriBiosGuardImageAddr + AmiBiosGuardHeaderLength + 8);
    
    BiosGuardHashDataSize = Sha256GetContextSize ();
    Status = ((*PeiServices)->AllocatePool)((const EFI_PEI_SERVICES**)PeiServices, BiosGuardHashDataSize, &BiosGuardSha256Context);
    ASSERT_EFI_ERROR(Status);
    if (EFI_ERROR(Status)) {
        DEBUG ((DEBUG_ERROR, "Error! Fail to allocate memory!!!\n"));
        return Status;
    }
    
    // Get the hash value of the public key
    Sha256Init (BiosGuardSha256Context);
    Sha256Update (BiosGuardSha256Context, (VOID *)Pubkey, VKEYMOD_SIZE + VKEYEXP_SIZE);
    Sha256Final (BiosGuardSha256Context,  BiosGuardHash256Val);
    
    // Verify BiosGuard public key
    if( CompareMem( BiosGuardHash256Val, PubKeyHash, SHA256_DIGEST_SIZE) ) {
        DEBUG((DEBUG_ERROR, "Error! Invalid key.\n"));
        return EFI_ABORTED;
    }

// verify Capsule Mailbox points to FW_CAPSULE hdr
    if(CompareGuid((EFI_GUID*)&FWCapsuleHdr->CapHdr.CapsuleGuid, &FWCapsuleGuid))
    {
        DEBUG((DEBUG_INFO,"Find FW_CAPSULE HDR\n"));
        Status = BgHashFwRomMapImage(FWCapsuleHdr, (VOID *)OriBiosGuardImageAddr, ImageSize - FWCAPSULE_IMAGE_ALLIGN, &gEfiHashAlgorithmSha256Guid, BiosGuardHash256Val);
        if (EFI_ERROR(Status)) return Status;
        SingData = (void*)FWCapsuleHdr->FWCert.SignCert.CertData.Signature;
    } else {
        // Get the hash value of the image
        DEBUG((DEBUG_INFO,"Find SHA256 FullImage Hash\n"));
        Sha256Init (BiosGuardSha256Context);
        Sha256Update (BiosGuardSha256Context, (VOID *)(UINTN)OriBiosGuardImageAddr, ImageSize - SIGNATURE_SIZE);
        Sha256Final (BiosGuardSha256Context,  BiosGuardHash256Val);

        SingData = (UINT8 *)(OriBiosGuardImageAddr + ImageSize - SIGNATURE_SIZE);
    }
    
    // Verify Image
    Status = BIOS_Verify256(PeiServices, Pubkey, VKEYMOD_SIZE, BiosGuardHash256Val, SingData, SIGNATURE_SIZE);
    if (EFI_ERROR(Status)) {
        DEBUG((DEBUG_ERROR, "Error! Image verify fail.\n"));
        return EFI_ABORTED;
    }
    
    return EFI_SUCCESS;
}
#else
EFI_STATUS
AmiBiosGuardVerifiyBiosImage(
  EFI_PEI_SERVICES         **PeiServices,
  EFI_PHYSICAL_ADDRESS     OriBiosGuardImageAddr,
  UINT32                   ImageSize
)
{
    return EFI_SUCCESS;
}
#endif //#if defined(SHA256_FULL_IMAGE_WAY) && SHA256_FULL_IMAGE_WAY == 2
