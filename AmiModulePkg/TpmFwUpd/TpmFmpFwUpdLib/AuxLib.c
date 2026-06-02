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

/**
 * @file AuxLib.c
 * Auxiliary Library
 */

#include <Uefi.h>
#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/IoLib.h>
#include <Protocol/FirmwareVolume2.h>
#include <Library/DevicePathLib.h>
#include <Library/PrintLib.h>
#include <Token.h>
#include "Tpm20.h"

#if defined(SMDBG_SUPPORT_LIB) && SMDBG_SUPPORT_LIB
#undef TRACE
#undef DEBUG
    #define DEBUG(Args) SMDbgTrace Args
    #define TRACE(Arguments) SMDbgTrace Arguments
    #undef  ASSERT_EFI_ERROR
    #undef  ASSERT
    #define ASSERT(Condition) if(!(Condition)) { \
        SMDbgTrace((UINTN)-1,(CHAR8*)"ASSERT in %s on %i: %s\n",__FILE__, __LINE__, #Condition);\
        SMDbgStepBreak("");\
        }
    #define ASSERT_EFI_ERROR(Status) if(EFI_ERROR(Status)) { \
        SMDbgTrace((UINTN)-1,(CHAR8*)"ASSERT in %s on %i: -%r\n",__FILE__, __LINE__, Status);\
        SMDbgStepBreak("");\
        }
#endif

#define SHA256_MAC_LEN 32

VOID sha256_vector(UINTN num_elem, const UINT8 *addr[], const UINTN *len,
            UINT8 *mac);

#define MAX_MSG_STR_BUFFER_LEN  0x100
CHAR16  gMsgStr[MAX_MSG_STR_BUFFER_LEN];
UINTN   gMsgStrBufSize = MAX_MSG_STR_BUFFER_LEN * sizeof(CHAR16);

/**
 * Function get the internal string buffer
 *
 * @retval CHAR16*      return the internal string buffer
 */
CHAR16* GetMsgStrBuf()
{
    return gMsgStr;
}

/*
 * Function get the internal string buffer size
 *
 * @retval  UINTN       return the buffer size
 * */
UINTN GetMsgStrBufSize()
{
    return gMsgStrBufSize;
}

typedef struct {
  MEDIA_FW_VOL_FILEPATH_DEVICE_PATH   File;
  EFI_DEVICE_PATH_PROTOCOL            End;
} FV_FILEPATH_DEVICE_PATH;

/**
 * Function for load UEFI driver by GUID
 *
 * @param   DrvGuid     The UEFI driver GUID
 *
 * @retval  EFI_SUCCESS
 * @retval  Status      Status of function { gBS of function return }
 */
EFI_STATUS  LoadUefiDriverByGuid
(
    EFI_GUID    *DrvGuid
)
{
    EFI_STATUS                      Status;
    UINT8                           *FfsFile;
    UINTN                           FfsSize;
    UINTN                           NumHandles;
    EFI_HANDLE                      *HandleBuffer;
    EFI_FIRMWARE_VOLUME2_PROTOCOL   *FwVol;
    UINTN                           Index1;
    UINT32                          AuthStat;
    EFI_DEVICE_PATH_PROTOCOL        *DevicePath;
    EFI_DEVICE_PATH_PROTOCOL        *TempDevicePath;
    FV_FILEPATH_DEVICE_PATH         FvDevicePath;
    EFI_HANDLE                      FmpImageHandle = NULL;
    UINTN                           ExitDataSize = 0;

    DEBUG(( DEBUG_INFO, "[%d]: Load the FFS DRIVER by GUID from ROM\n", __LINE__));

    Status = gBS->LocateHandleBuffer(ByProtocol,&gEfiFirmwareVolume2ProtocolGuid,NULL,&NumHandles,&HandleBuffer);
    if (EFI_ERROR(Status)) {
        DEBUG(( DEBUG_ERROR, "[%d]: Can not locate gEfiFVProtocolGuid - %r\n", __LINE__, Status));
        return Status;
    }

    TempDevicePath = NULL;
    do
    {
        for (Index1 = 0; Index1 < NumHandles; ++Index1)
        {
            Status = gBS->HandleProtocol( HandleBuffer[Index1], &gEfiFirmwareVolume2ProtocolGuid, (VOID**)&FwVol);
            if (EFI_ERROR(Status))
            {
                continue;
            }

            FfsFile = NULL;
            Status     = FwVol->ReadSection(
                FwVol,
                DrvGuid,
                EFI_SECTION_PE32,
                0,
                (VOID**)&FfsFile,
                &FfsSize,
                &AuthStat
                );

            if( !EFI_ERROR(Status))
            {
                DEBUG(( DEBUG_INFO, "[%d]: -- Find Match Ffs Guid --\n", __LINE__));
                gBS->FreePool( FfsFile );
                FfsFile = NULL;
                break;
            }
        }

        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_INFO, "[%d]: -- Did not find the FFS - %r\n", __LINE__, Status));
            break;
        }

        DevicePath = NULL;
        Status = gBS->HandleProtocol (
                      HandleBuffer[Index1],
                      &gEfiDevicePathProtocolGuid,
                      (VOID**)&DevicePath
                      );
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Error for Locate DevicePath - %r\n", __LINE__, Status));
            break;
        }

        EfiInitializeFwVolDevicepathNode (&FvDevicePath.File, DrvGuid);
        SetDevicePathEndNode (&FvDevicePath.End);

        TempDevicePath = AppendDevicePath (
                                DevicePath,
                                (EFI_DEVICE_PATH_PROTOCOL *)&FvDevicePath
                                );

        Status = gBS->LoadImage(
                        FALSE,
                        gImageHandle,
                        TempDevicePath,
                        NULL,
                        0,
                        &FmpImageHandle
                        );

        if( EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Error for LoadImage(...) - %r\n", __LINE__, Status));
            break;
        }

        Status = gBS->StartImage(
                        FmpImageHandle,
                        &ExitDataSize,
                        NULL
                        );
        if (EFI_ERROR(Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Error for StartImage(...) - %r\n", __LINE__, Status));
            break;
        }

    } while (FALSE);

    if( TempDevicePath != NULL )
    {
        gBS->FreePool( TempDevicePath );
        TempDevicePath = NULL;
    }

    if( NULL != HandleBuffer )
    {
        gBS->FreePool( HandleBuffer );
        HandleBuffer = NULL;
    }

    return Status;
}

/**
 * Function for ResetSystem after FMP Update success
 *
 * @param   ResetType
 *
 * @retval  EFI_NO_RESPONSE         Fail on gRT->ResetSystem(...)
 */
EFI_STATUS EFIAPI FmpResetSystem(
    EFI_RESET_TYPE  ResetType
)
{
    EFI_STATUS      Status = EFI_SUCCESS;

    do
    {
        if( 1 == EZ_FMP_RESETSYSTEM_ACCESS_IO )
        {
            IoWrite8( 0xcf9, 0x0e);
        }
        gRT->ResetSystem(ResetType, EFI_SUCCESS, 0, NULL);
        Status = EFI_NO_RESPONSE;
    } while( FALSE );

    return Status;
}

/**
 * Debug Use, Print the internal buffer message.
 *
 * @param   BufSize     Buffer size
 * @param   Buffer      Buffer
 *
 */
VOID PrintBufMixChar(
    UINTN           BufSize,
    CONST UINT8*    Buffer
)
{
    UINTN           Idx;
    UINT8           LineBuf[0x10];
    UINT8           LineBuf2[0x11];
    UINTN           Remainder;

    DEBUG(( DEBUG_INFO, "\n"));
    SetMem(&LineBuf2[0], sizeof(LineBuf2), 0);
    SetMem(&LineBuf[0], sizeof(LineBuf), 0);

    for( Idx = 0; Idx<BufSize; ++Idx )
    {
        LineBuf[ Idx%0x10 ] = Buffer[Idx];

        if( Buffer[Idx] > 0x1F && Buffer[Idx] < 0x7F )
            LineBuf2[ Idx%0x10 ] = Buffer[Idx];
        else
            LineBuf2[ Idx%0x10 ] = '.';

        if( 0x0F == Idx % 0x10 )
        {
            DEBUG(( DEBUG_INFO, " "));
            for( Remainder=0; Remainder < 0x10; ++Remainder )
            {
                DEBUG(( DEBUG_INFO, " %02x", (UINTN)LineBuf[Remainder] ));
            }
            DEBUG(( DEBUG_INFO, " | " ));
            for( Remainder=0; Remainder < 0x10; ++Remainder )
            {
                DEBUG(( DEBUG_INFO, "%c", (UINTN)LineBuf2[Remainder] ));
            }
            DEBUG(( DEBUG_INFO, "\n"));
            SetMem(&LineBuf2[0], sizeof(LineBuf2), 0);
        }
    }

    Remainder = Idx % 0x10;

    if( Remainder )
    {
        DEBUG(( DEBUG_INFO, " "));
        for( Idx=0; Idx<Remainder; ++Idx)
        {
            DEBUG(( DEBUG_INFO, " %02x", (UINTN)LineBuf[Idx] ));
        }
        for( ; Idx%0x10; ++Idx )
        {
            DEBUG(( DEBUG_INFO, "   "));
        }
        DEBUG(( DEBUG_INFO, " | " ));
        for( Idx=0; Idx<Remainder; ++Idx)
        {
            DEBUG(( DEBUG_INFO, "%c", (UINTN)LineBuf2[Idx] ));
        }
        DEBUG(( DEBUG_INFO, "\n"));
    }
}

/*
 * Debug Use, Print the Hash array
 *
 * @param   AryCount          Array Count
 * @param   Addr[]              Array buffer
 * @param   Len[]               Array buffer length
 * */
VOID PrintSHACalcAry(
    UINTN           AryCount,
    CONST UINT8     *Addr[],
    CONST UINTN     *Len
)
{
    UINTN           Idx = 0;

    for (Idx = 0; Idx < AryCount; ++Idx)
    {
        DEBUG(( DEBUG_INFO, "SHA Array Index[%02d], Size[0x%x]:", Idx, Len[Idx]));
        PrintBufMixChar ((UINTN)Len[Idx], (UINT8*)Addr[Idx]);
    }
}

/*
 * Get the Ascii string length
 *
 * @param   _str            Ascii string buffer
 *
 * @retval  UINT32          Ascii string length
 * */
UINT32 GetStrLen(CONST CHAR8* _str)
{
    UINT32  StrCount;
    for(StrCount = 0; _str[StrCount] != '\0'; ++StrCount) {};
    return StrCount;
}

/*
 * The function is for Support CryptLib sha256_vector
 *
 * @param   num_elem            Address array counts
 * @param   addr                address array
 * @param   len                 length array correspond addr[]
 * @param   mac                 Output Sha256 hash
 *
 * */
VOID SHA2_vector(
    UINTN       num_elem,
    CONST UINT8 *addr[],
    CONST UINTN *len,
    UINT8       *mac
)
{
    sha256_vector (num_elem, addr, len, mac);
}

/*
 * The function is for Support CryptLib hmac_sha256_vector (RFC 2104)
 *
 * @param   key             Key for HMAC operations
 * @param   key_len         Length of the key in bytes
 * @param   num_elem        Number of elements in the data vector
 * @param   addr            Pointers to the data areas
 * @param   len             Lengths of the data blocks
 * @param   mac             Buffer for the hash (32 bytes)
 *
 * */
VOID HMAC_SHA2_vector(
    CONST UINT8     *key,
    UINTN           key_len,
    UINTN           num_elem,
    CONST UINT8     *addr[],
    CONST UINTN     *len,
    UINT8           *mac
)
{
    UINT8           k_pad[64]; /* padding - key XORd with ipad/opad */
    UINT8           tk[32];
    const UINT8 *   _addr[6];
    UINTN           _len[6], i;

    if (num_elem > 5) {
        /*
         * Fixed limit on the number of fragments to avoid having to
         * allocate memory (which could fail).
         */
        return;
    }

    /* if key is longer than 64 bytes reset it to key = SHA256(key) */
    if (key_len > 64) {
    sha256_vector(1, &key, &key_len, tk);
    key = tk;
    key_len = 32;
    }

    /* the HMAC_SHA256 transform looks like:
     *
     * SHA256(K XOR opad, SHA256(K XOR ipad, text))
     *
     * where K is an n byte key
     * ipad is the byte 0x36 repeated 64 times
     * opad is the byte 0x5c repeated 64 times
     * and text is the data being protected */

    /* start out by storing key in ipad */
    SetMem (k_pad, sizeof(k_pad), 0);
    CopyMem (k_pad, key, key_len);
    /* XOR key with ipad values */
    for (i = 0; i < 64; i++)
        k_pad[i] ^= 0x36;

    /* perform inner SHA256 */
    _addr[0] = k_pad;
    _len[0] = 64;
    for (i = 0; i < num_elem; i++) {
        _addr[i + 1] = addr[i];
        _len[i + 1] = len[i];
    }
    sha256_vector(1 + num_elem, _addr, _len, mac);

    SetMem(k_pad, sizeof(k_pad), 0);
    CopyMem(k_pad, key, key_len);
    /* XOR key with opad values */
    for (i = 0; i < 64; i++)
        k_pad[i] ^= 0x5c;

    /* perform outer SHA256 */
    _addr[0] = k_pad;
    _len[0] = 64;
    _addr[1] = mac;
    _len[1] = SHA256_MAC_LEN;
    sha256_vector(2, _addr, _len, mac);
}

/*
 *
 * */
UINTN CopyAuthVal32( VOID* Dest, CONST VOID* Src, UINTN _size )
{
    CONST UINT8*                    HashVectAddr[1];
    UINTN                           HashVectAddrLen[1];

    if( _size > SHA256_MAC_LEN )
    {
        HashVectAddr[0] = Src;
        HashVectAddrLen[0] = _size;
        _size = SHA256_MAC_LEN;
        SHA2_vector( 1, HashVectAddr, HashVectAddrLen, Dest );
    }
    else
        gBS->CopyMem( Dest, (VOID*)Src, _size );

    return _size;
}

typedef struct {
    TPM_ALG_ID  HashAlg;
    CONST UINT8 kaval[ sizeof(TPMU_HA) ];
} HMAC_KAT;

/* from http://csrc.nist.gov/publications/fips/fips198/fips-198a.pdf */
/* "0123456789:;<=>?@ABC" */
static CONST UINT8 hmac_kat_key[] = {
    0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a,
    0x3b, 0x3c, 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43
    };
/* "Sample #2" */
static CONST UINT8 hmac_kat_data[] = {
    0x53, 0x61, 0x6d, 0x70, 0x6c, 0x65, 0x20, 0x23, 0x32
    };

static CONST HMAC_KAT vector[] = {
    {   TPM_ALG_SHA1,
    { 0x09,0x22,0xd3,0x40,0x5f,0xaa,0x3d,0x19,
      0x4f,0x82,0xa4,0x58,0x30,0x73,0x7d,0x5c,
      0xc6,0xc7,0x5d,0x24 }
    },
    {   TPM_ALG_SHA256,
    { 0xb8,0xf2,0x0d,0xb5,0x41,0xea,0x43,0x09,
      0xca,0x4e,0xa9,0x38,0x0c,0xd0,0xe8,0x34,
      0xf7,0x1f,0xbe,0x91,0x74,0xa2,0x61,0x38,
      0x0d,0xc1,0x7e,0xae,0x6a,0x34,0x51,0xd9 }
    },
};

EFI_STATUS  CheckHMAC()
{
#define MaxHashAdrLen 0x10
    CONST UINT8*    HashAddr[MaxHashAdrLen];
    UINTN           HashLen[MaxHashAdrLen];
    UINTN           HashAryCount = 0;
    UINT8           MacBuf[sizeof(TPMU_HA)];

    DEBUG(( -1, "[%d]:Enter CheckHMAC(...)\n ", __LINE__));

    HashAddr[HashAryCount] = hmac_kat_data;
    HashLen[HashAryCount]  = sizeof(hmac_kat_data);
    ++HashAryCount;

    HMAC_SHA2_vector( &hmac_kat_key[0], sizeof(hmac_kat_key), HashAryCount, HashAddr, HashLen, &MacBuf[0] );
    DEBUG(( -1, "[%d]:hmac sha256:", __LINE__));
    PrintBufMixChar(SHA256_DIGEST_SIZE, &MacBuf[0]);

    DEBUG(( -1, "[%d]:verify hmac sha256:", __LINE__));
    PrintBufMixChar(SHA256_DIGEST_SIZE, (UINT8*)&vector[1].kaval[0]);

//    hmac_sha1_vector(  &hmac_kat_key[0], sizeof(hmac_kat_key), HashAryCount, HashAddr, HashLen, &MacBuf[0] );
//    DEBUG(( -1, "[%d]:hmac sha1:", __LINE__));
//    PrintBufMixChar(SHA1_DIGEST_SIZE, &MacBuf[0]);

//    HashAddr[HashAryCount] = hmac_kat_data;
//    HashLen[HashAryCount]  = sizeof(UINT8);
//    ++HashAryCount;

//    HMAC_SHA2_vector( &hmac_kat_key[0], sizeof(hmac_kat_key), HashAryCount, HashAddr, HashLen, &MacBuf[0] );
//    DEBUG(( -1, "\n[%d]:hmac sha256:", __LINE__));
//    PrintBufMixChar(SHA256_DIGEST_SIZE, &MacBuf[0]);

//    hmac_sha1_vector(  &hmac_kat_key[0], sizeof(hmac_kat_key), HashAryCount, HashAddr, HashLen, &MacBuf[0] );
//    DEBUG(( -1, "[%d]:hmac sha1:", __LINE__));
//    PrintBufMixChar(SHA1_DIGEST_SIZE, &MacBuf[0]);

    return EFI_SUCCESS;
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
