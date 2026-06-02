//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************

/** @file
  Authenticate the image which the FMP is inside in.

  @copyright
  Copyright(c) 2019 American Megatrends Software(KunShan) Co.,Ltd.

  The AMI(KunShan) is the acronym of American Megatrends Software(KunShan)
  Co.,Ltd. It will be used in following copyright statement.

  The source code contained or described herein and all documents related to
  the source code ("Material") are owned by AMI(KunShan) or its suppliers or
  licensors. Title to the Material remains with AMI(KunShan) or its suppliers
  and licensors. The Material may contain trade secrets and proprietary and
  confidential information of AMI(KunShan) and its suppliers and licensors,
  and is protected by worldwide copyright and trade secret laws and treaty
  provisions. No part of the Material may be used, copied, reproduced,
  modified, published, uploaded, posted, transmitted, distributed, or disclosed
  in any way without AMI(KunShan)'s prior express written permission.

  No license under any patent, copyright, trade secret or other intellectual
  property right is granted to or conferred upon you by disclosure or delivery
  of the Materials, either expressly, by implication, inducement, estoppel or
  otherwise. Any license under such intellectual property rights must be
  express and approved by AMI(KunShan) in writing.

  Unless otherwise agreed by AMI(KunShan) in writing, you may not remove or
  alter this notice or any other notice embedded in Materials by AMI(KunShan)
  or AMI(KunShan)'s suppliers or licensors in any way.

  This file contains a ManufactureLib function declaration and is licensed as
  such under the terms of your license agreement with AMI(KunShan) or your
  vendor.
  This file may be modified by the user, subject to the additional terms of the
  license agreement.

**/

#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/BaseMemoryLib.h>
#include <Protocol/FirmwareVolume2.h>
#include <CryptLib.h>
#include <Token.h>
#include <FlashUpd.h>
#include <AmiCertificate.h>

///
/// Specify the length for buffer used to save the public key.
///
#define     PUB_KEY_SIZE    256

///
/// Global variable to save the public key data
/// Those variable is used to save the public key and point to the buffer.
///
UINT8       gPubKey[PUB_KEY_SIZE + sizeof (UINT64)] = {0} ;

///
/// Pointer to the location which the the public key data is placed at
///
UINT8       *pPubKey = NULL ;

///
/// The switch is used to control if print key information.
/// Default TRUE to print the key information.
///
BOOLEAN     bShowDebugInfo = TRUE ;

/**
  Print the buffer.

  @param[in] unBufSize The buffer size
  @param[in] _buf Point to the buffer.

  @return Nothing.
**/
VOID
PrintBuf (
    IN UINTN    unBufSize ,
    IN UINT8*   _buf
)
{
    UINTN   unIdx;
    for( unIdx = 0; unIdx<unBufSize; ++unIdx )
    {
        if( unIdx % 0x10 == 0 )
            LEM_DEBUG (( DEBUG_VERBOSE , "\n" )) ;

        LEM_DEBUG (( DEBUG_VERBOSE , " %02x", _buf[unIdx] )) ;
    }

    LEM_DEBUG (( DEBUG_VERBOSE , "\n" )) ;
}

/**
  Verify the digest with the public key.

  @param[in] Pubkey Point to the location which the public is placed, the
                buffer size is 256 bytes.
  @param[in] messageHash Point to the location which the digest is placed, the
                buffer size is 32 bytes.
  @param[in] SignValue Point to the location which the signed data is placed,
                the buffer size is 256 bytes.

  @return EFI_STATUS Return the status corresponding operation.
                @todo Need to list all status.
**/
EFI_STATUS
BIOS_Verify256 (
    IN UINT8    *Pubkey ,
    IN UINT8    *messageHash ,
    IN UINT8    *SignValue
)
{
    EFI_STATUS      Status          = EFI_SUCCESS ;
    VOID*           pPubKey         = NULL ;
    const UINT32    expE            = 0x10001 ;
    UINT8           *pPubkey        = NULL ;
    UINTN           PubKeySize      = 0x100 ;
    UINT8           *pEncData       = SignValue ;
    UINTN           unEncDataSize   = 0x100 ;
    UINT8           pDecData[0x100] ;
    UINTN           pDecDataSize    = sizeof(pDecData) ;
    BOOLEAN         bShowDebugInfo  = TRUE ;
    UINT8           *pOrigRsaEvaBuf = NULL ;
    UINT8           *pRsaEvaBuf     = NULL ;
    UINTN           RsaEvaBufSize ;

    if ( TRUE == bShowDebugInfo )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "The BIOS_Verify PubKey:" )) ;
        PrintBuf ( 256 , Pubkey ) ;
        LEM_DEBUG (( DEBUG_VERBOSE , "\n" )) ;
        LEM_DEBUG (( DEBUG_VERBOSE , "The BIOS_Verify SignValue:" )) ;
        PrintBuf ( unEncDataSize , pEncData ) ;
    }

    do
    {
        RsaEvaBufSize = 0x100000 ;
        Status = gBS->AllocatePool ( EfiBootServicesData , RsaEvaBufSize ,
                        &pOrigRsaEvaBuf ) ;
        if (EFI_ERROR (Status))
        {
            LEM_DEBUG (( DEBUG_VERBOSE ,
                    "AllocatePoll %r\n" , Status )) ;
            break ;
        }

        pRsaEvaBuf = pOrigRsaEvaBuf ;
        // Alignment buffer been UINT64
        if ((UINTN)pRsaEvaBuf & (sizeof(UINT64)-1))
        {
            RsaEvaBufSize += ((UINTN)pRsaEvaBuf & (sizeof(UINT64)-1)) ;
            RsaEvaBufSize -= sizeof (UINT64) ;
            pRsaEvaBuf += sizeof(UINT64) ;
            pRsaEvaBuf -= ((UINTN)pRsaEvaBuf & (sizeof(UINT64)-1)) ;
        }

        InitCRmm (pRsaEvaBuf, RsaEvaBufSize) ;
        ResetCRmm () ;

        pPubKey = crypto_import_rsa2048_public_key( Pubkey, PubKeySize, (UINT8*)&expE, 3);
        Status = crypto_rsa_exptmod( pEncData, unEncDataSize, pDecData, &pDecDataSize, pPubKey, 0);
        if (Status)
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "BIOS_Verify(...) Error\n" )) ;
            break ;
        }

        if (TRUE == bShowDebugInfo)
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "\nRSA DecData:" )) ;
            PrintBuf ( pDecDataSize , pDecData ) ;
            LEM_DEBUG (( DEBUG_VERBOSE , "\nVerify Digest:" )) ;
            PrintBuf ( SHA256_DIGEST_SIZE , messageHash ) ;
        }

        if( 0 != CompareMem( &pDecData[0x100-SHA256_DIGEST_SIZE], messageHash, SHA256_DIGEST_SIZE) )
        {
            Status = EFI_SECURITY_VIOLATION ;
            break ;
        }
    } while (FALSE) ;

    if ( NULL == pOrigRsaEvaBuf )
    {
        gBS->FreePool (pOrigRsaEvaBuf) ;
        pOrigRsaEvaBuf = NULL ;
    }

    return Status ;
}

/**
  Load FFS from firmware volume.

  @param FfsGuid    Point to the FFS GUID
  @param FfsType    FFS Guid section type
  @param OutBuffer  Allocate a new FFS Buffer
  @param OutBufSize Indicate the FFS Buffer Size

  @return  EFI_STATUS return the protocol return status
**/
EFI_STATUS  GetFfsByGuid (
    IN  EFI_GUID            *FfsGuid ,
    IN  EFI_SECTION_TYPE    FfsType ,
    OUT UINT8               **OutBuffer ,
    OUT UINTN               *OutBufSize )
{
    EFI_STATUS                      Status = EFI_SUCCESS ;
    UINTN                           NumHandles ;
    EFI_HANDLE                      *HandleBuffer ;
    EFI_FIRMWARE_VOLUME2_PROTOCOL   *FwVol ;
    UINTN                           unIdx1 ;
    UINT32                          AuthStat ;

    Status = gBS->LocateHandleBuffer ( ByProtocol ,
                    &gEfiFirmwareVolume2ProtocolGuid ,
                    NULL ,
                    &NumHandles ,
                    &HandleBuffer ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                "Locate FimwareVolume2 HandleBuffer %r\n", Status )) ;
        return Status ;
    }

    LEM_DEBUG (( DEBUG_VERBOSE , "Total %d FirmwareVolume2 handles\n" , NumHandles )) ;
    for ( unIdx1 = 0; unIdx1 < NumHandles; ++unIdx1 )
    {
        Status = gBS->HandleProtocol( HandleBuffer[unIdx1] ,
                        &gEfiFirmwareVolume2ProtocolGuid ,
                        &FwVol ) ;
        if ( EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_WARN , "Handle [%d] FirmwareVolume2 %r\n" ,
                    unIdx1 , Status )) ;
            continue ;
        }

        *OutBuffer = NULL ;
        Status     = FwVol->ReadSection (
                        FwVol ,
                        FfsGuid ,
                        FfsType ,
                        0 ,
                        OutBuffer ,
                        OutBufSize ,
                        &AuthStat
                        ) ;
        if( !EFI_ERROR(Status) )
        {
            LEM_DEBUG(( DEBUG_VERBOSE , "Find matched FFS\n" )) ;
            break ;
        }
    }

    if( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "Can't find %g FFS\n", FfsGuid )) ;
    }

    return Status ;
}

/**
  Load the key which used to verify the capsule image.
  It will search the FwCapsuleHeader and to get the public key.

  Use global variable gPubKey and pPubKey

  @return EFI_STATUS the subroutine invoked by the routine return it.
**/
EFI_STATUS
LoadRsaSignKey (
    VOID
)
{
    EFI_STATUS              Status = EFI_SUCCESS ;
    EFI_PHYSICAL_ADDRESS    AllocMem = 0 ;
    UINTN                   AllocMemSize = PUB_KEY_SIZE + sizeof(UINT64) ;
    EFI_GUID                FwCapHdrFfsGuid = AMI_FW_CAPSULE_FFS_GUID ;
    EFI_GUID                FwCapSectionGuid = AMI_FW_CAPSULE_SECTION_GUID ;
    APTIO_FW_CAPSULE_HEADER *pFwCapHdr ;
    UINT8                   *pImageBuf = NULL ;
    UINTN                   ImageBufSize = 0 ;

    do
    {
        pPubKey = gPubKey ;
        SetMem (pPubKey, sizeof(gPubKey), 0) ;

        // Alignment buffer been UINT64
        if ( (UINTN)pPubKey & (sizeof(UINT64)-1) )
        {
            pPubKey += sizeof(UINT64) ;
            pPubKey -= ((UINTN)pPubKey & (sizeof(UINT64)-1)) ;
        }

        Status = GetFfsByGuid ( &FwCapHdrFfsGuid , EFI_SECTION_FREEFORM_SUBTYPE_GUID ,
                        &pImageBuf , &ImageBufSize ) ;
        if ( EFI_ERROR (Status) ) break ;

        if ( !CompareGuid ( &FwCapSectionGuid , (EFI_GUID*)pImageBuf ) )
        {
            LEM_DEBUG (
                    ( DEBUG_VERBOSE , "Cannot found BIOS firmware capsule header, Abort with not found\n" )
                ) ;
            return EFI_NOT_FOUND ;
        }

        pFwCapHdr = (APTIO_FW_CAPSULE_HEADER*) ( (EFI_GUID*)pImageBuf + 1 ) ;

        CopyMem (pPubKey, pFwCapHdr->FWCert.SignCert.CertData.PublicKey , PUB_KEY_SIZE ) ;
    } while ( FALSE ) ;

    if ( NULL != pImageBuf )
    {
        gBS->FreePool ( pImageBuf ) ;
        pImageBuf = NULL ;
    }

    return Status ;
}

/**
  Authenticate the capsule.

  @param[in] Buffer Point to the location which capsule is placed.

  @return BOOLEAN Return if it is succeed to authenticate.
  @retval TRUE  Authenticate successfully.
  @retval FALSE Authenticate unsuccessfully.
**/
BOOLEAN
AuthFmpCap (
    IN EFI_CAPSULE_HEADER *Buffer
)
{
    EFI_STATUS              Status = EFI_SUCCESS ;
    UINT8                   VerifySign[PUB_KEY_SIZE] ;
    UINT8                   VerifyDigest[SHA256_DIGEST_SIZE] ;
    UINT8                   *Addr[1] ;
    UINTN                   Len[1] ;
    BOOLEAN                 VerifyPass = TRUE ; /// Assume verify pass as default,
                                                /// it will be overwritten according the actual status.

    do
    {
        SetMem (VerifyDigest, sizeof (VerifyDigest), 0) ;
        Status = LoadRsaSignKey() ;
        if ( EFI_ERROR (Status) )
        {
            LEM_DEBUG (( DEBUG_ERROR , "Error: LoadRsaSignKey return %r\n" ,
                    Status )) ;
            VerifyPass = FALSE ;
            break;
        }

        Addr[0] = (UINT8*)(Buffer) + Buffer->HeaderSize ;
        Len[0] = Buffer->CapsuleImageSize - Buffer->HeaderSize - PUB_KEY_SIZE ;
        sha256_vector (1, Addr, Len, VerifyDigest);

        CopyMem (
            VerifySign ,
            ( (UINT8*)Buffer + Buffer->CapsuleImageSize - PUB_KEY_SIZE ) ,
            PUB_KEY_SIZE ) ;
        Status = BIOS_Verify256 (
                        pPubKey ,
                        VerifyDigest ,
                        VerifySign
                        ) ;
        if ( EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "BIOS_Verify256(...) return %r\n" ,
                    Status )) ;
            VerifyPass = FALSE ;
            break ;
        }
    } while (FALSE) ;

    return VerifyPass ;
}
