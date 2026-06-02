//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
    @file SmmWifiCfgRwLib.c
    Implementation of Wi-Fi configuration read/write functions.
**/

#include <Uefi.h>
#include <PiSmm.h>

#include "WifiCfgRwLib.h"
#include "Wifi.h"
#include "AmiWifiManagerProtocol.h"
#include <Library/BaseLib.h>
#include <Library/PrintLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/BaseCryptLib.h>
#include <Library/SmmServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>

#include <Protocol/SmmVariable.h>

STATIC UINT8 gWifiPseudoKey[] = PSEUDO_KEY;
STATIC EFI_GUID gVariableGuid = WIFI_CFG_VARIABLE_GUID;

typedef struct {
    UINT8    Ivec[MAX_AES_IVEC_BLK_SIZE];
    UINT8    Cipher[0];
} WIFI_CFG_ENCODE_INFO;

STATIC EFI_SMM_VARIABLE_PROTOCOL *gSmmVar = NULL;

/**
    Mixed pseudo key and IV to generate a real key.

    @param[in] Ivec  Pointer to initialization vector.

    @retval Pointer to the mixed key or NULL if allocation fails.

**/
STATIC
UINT8*
SmmWifiAesKeyGet (
    IN      UINT8      *Ivec
    )
{
    UINTN Index      = 0;
    UINT8 *MixedKey  = NULL;

    if (Ivec == NULL) {
        return NULL;
    }

    MixedKey = (UINT8 *) AllocateZeroPool(sizeof (gWifiPseudoKey));
    if (MixedKey == NULL) {
        return NULL;
    }

    CopyMem (MixedKey, gWifiPseudoKey, sizeof (gWifiPseudoKey));
    for (Index = 0; Index < MAX_AES_IVEC_BLK_SIZE; Index++) {
        MixedKey[(Ivec[Index] % sizeof (gWifiPseudoKey))] += Ivec[Index];
    }

    return MixedKey;
}

/**
    Generate a random value.

    @param[in,out]  Value  Buffer to receive random value.
    @param[in]      Size   Size in bytes of random value to generate.

    @retval TRUE   Generate Random value successful.
    @retval FALSE  Generate Random value failed.

**/
STATIC
BOOLEAN
SmmWifiCreateRandomValue (
    IN OUT  UINT8    *Value,
    IN      UINTN    Size
    )
{
    BOOLEAN Result  = 0;

    if (Value == NULL || Size == 0) {
        return FALSE;
    }

    Result = RandomSeed (NULL, 0);
    if (!Result) {
        return FALSE;
    }

    if (!RandomBytes (Value, Size)) {
        return FALSE;
    }

    if (Value != NULL) {
        (*Value)++;
        return TRUE;
    }

    return FALSE;
}

/**
    The function provides padding as specified in the PKCS#5 standard.

    @param[in]  Source             A pointer to the buffer to be padded.
    @param[in]  SourceSize         The size of the source buffer.
    @param[out] PaddingBuffer      A pointer to the padded buffer.
    @param[out] PaddingBufferSize  The size of the padded buffer.

    @retval EFI_SUCCESS  The buffer padding succeeded.
    @retval Others       The buffer padding failed.

**/
STATIC
EFI_STATUS
SmmWifiPkcs5Padding (
    IN     UINT8                *Source,
    IN     UINTN                SourceSize,
       OUT WIFI_CFG_ENCODE_INFO **PaddingBuffer,
       OUT UINTN                *PaddingBufferSize
    )
{
    WIFI_CFG_ENCODE_INFO *TempEncodeInfo = NULL;
    UINTN TempBufferSize = 0;
    UINTN PadNum = 0;
    UINTN Index = 0;

    if (
          Source == NULL        ||
          SourceSize == 0       ||
          PaddingBuffer == NULL ||
          PaddingBufferSize == NULL
       ) {
        return EFI_INVALID_PARAMETER;
    }

    TempBufferSize = (SourceSize | (AES_BLOCK_SIZE - 1)) + 1;

    *PaddingBufferSize = TempBufferSize;
    TempEncodeInfo = (WIFI_CFG_ENCODE_INFO *) AllocateZeroPool (
            sizeof (WIFI_CFG_ENCODE_INFO) +
            TempBufferSize
            );
    if (TempEncodeInfo == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    CopyMem (TempEncodeInfo->Cipher, Source, SourceSize);

    PadNum = TempBufferSize - SourceSize;

    for (Index = TempBufferSize; Index > SourceSize; --Index) {
        TempEncodeInfo->Cipher[Index - 1] = (UINT8) PadNum;
    }
    *PaddingBuffer = TempEncodeInfo;

    return EFI_SUCCESS;
}

/**
    Internal function to performs AES encryption or decryption with 256-bits Key in CBC mode.

    @param[in]      CryptoFlag  TRUE  - AES encryption.
                                FALSE - AES decryption.
    @param[in]      RawData     Pointer to the buffer containing the data to be encrypted or decrypted.
    @param[in]      RawDataSize Size of the input RawData in bytes.
    @param[in]      Key         Pointer to the user-supplied AES key.
    @param[in]      KeyBitSize  Size of the Key in bits.
    @param[in]      Ivec        Pointer to initialization vector.
    @param[in,out]  Output      Pointer to a buffer that receives the AES encryption or decryption output.

    @retval TRUE   AES encryption or decryption succeeded.
    @retval FALSE  AES encryption or decryption failed.

**/
STATIC
BOOLEAN
SmmWifiAesCbcCrypto (
    IN      BOOLEAN    CryptoFlag,
    IN      UINT8      *RawData,
    IN      UINTN      RawDataSize,
    IN      UINT8      *Key,
    IN      UINTN      KeyBitSize,
    IN      UINT8      *Ivec,
    IN OUT  UINT8      *Output
    )
{
    UINTN   ContextSize   = 0;
    UINT8   *Context      = NULL;
    BOOLEAN Result        = FALSE;

    if (
         RawData == NULL || RawDataSize == 0    ||
         Key     == NULL || KeyBitSize  == 0    ||
         Ivec    == NULL || Output      == NULL
       ) {
        return FALSE;
    }

    ContextSize = AesGetContextSize ();
    Context = AllocateZeroPool (ContextSize);
    if (Context == NULL) {
        return FALSE;
    }

    Result = AesInit (Context, Key, KeyBitSize);
    if (!Result) {
        FreePool (Context);
        Context = NULL;
        return Result;
    }

    if (CryptoFlag) {  // encode
        Result = AesCbcEncrypt (Context, RawData, RawDataSize, Ivec, Output);
    } else {           // decode
        Result = AesCbcDecrypt (Context, RawData, RawDataSize, Ivec, Output);
    }

    if (Context != NULL) {
        FreePool (Context);
        Context = NULL;
    }

    return Result;
}

/**
    Decode Wifi configuration data.

    @param[in,out] Data         Pointer to the Wifi configuration data. On input, The data
                                to be decoded. On output, the decoded data will be returned
                                to this buffer.
    @param[in,out] DataSize     A pointer to the size of the Wifi configuration data.On input,
                                The size of the data to be decoded. On output, the size of
                                the decoded after data.

    @retval EFI_SUCCESS         Decode succeeded.
    @retval Others              Decode failed.

**/
STATIC
EFI_STATUS
WifiCfgDecode (
    IN OUT   UINT8 *Data,
    IN OUT   UINTN *DataSize
    )
{
    WIFI_CFG_ENCODE_INFO *EncDecBuf = NULL;
    UINTN EncDecBufSize = 0;
    UINTN DataOrigSize  = 0;
    UINT8 *Key          = NULL;
    UINT8 *AesRltBuf    = NULL;

    if (Data == NULL || DataSize == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    if (*DataSize < MAX_AES_IVEC_BLK_SIZE) {
        return EFI_BUFFER_TOO_SMALL;
    }

    DataOrigSize = *DataSize;

    EncDecBuf = (WIFI_CFG_ENCODE_INFO *) Data;
    EncDecBufSize = *DataSize - sizeof (EncDecBuf->Ivec);

    Key = SmmWifiAesKeyGet (EncDecBuf->Ivec);
    if (Key == NULL) {
        return EFI_LOAD_ERROR;
    }

    AesRltBuf = AllocateZeroPool (EncDecBufSize);
    if (AesRltBuf == NULL) {
        FreePool (Key);
        return EFI_OUT_OF_RESOURCES;
    }

    if (
          SmmWifiAesCbcCrypto (
            FALSE,
            EncDecBuf->Cipher,
            EncDecBufSize,
            Key,
            AES_KEY_BITS_CONVERT(sizeof (gWifiPseudoKey)),
            EncDecBuf->Ivec,
            AesRltBuf) == FALSE
        ) {
        FreePool (Key);
        FreePool (AesRltBuf);
        return EFI_SECURITY_VIOLATION;
    }

    *DataSize = EncDecBufSize;
    ZeroMem (Data, DataOrigSize);
    CopyMem (Data, AesRltBuf, EncDecBufSize);
    FreePool (Key);
    FreePool (AesRltBuf);

    return EFI_SUCCESS;
}

/**
    Encode Wifi configuration data.

    @param[in]   Data            The Wifi configuration data to be encoded.
    @param[in]   DataSize        The size of the Wifi configuration data to be encoded.
    @param[out]  EncodeData      The pointer to the buffer to return the encoded data.
    @param[out]  EncodeDataSize  Pointer to the size of the encoded data.

    @retval EFI_SUCCESS          Encode succeeded.
    @retval Others               Encode failed.

**/
STATIC
EFI_STATUS
WifiCfgEncode (
    IN       UINT8 *Data,
    IN       UINTN DataSize,
       OUT   UINT8 **EncodeData,
       OUT   UINTN *EncodeDataSize
    )
{
    EFI_STATUS Status;
    WIFI_CFG_ENCODE_INFO *EncDecBuf = NULL;
    UINTN EncDecBufSize = 0;
    UINT8 *Key          = NULL;
    UINT8 *AesRltBuf    = NULL;

    if (Data == NULL || DataSize == 0 || EncodeData == NULL || EncodeDataSize == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    Status = SmmWifiPkcs5Padding (
        (UINT8 *)Data,
        DataSize,
        &EncDecBuf,
        &EncDecBufSize
        );
    if (EFI_ERROR(Status)) {
        return Status;
    }

    ZeroMem (EncDecBuf->Ivec, sizeof (EncDecBuf->Ivec));
    if (SmmWifiCreateRandomValue (EncDecBuf->Ivec, sizeof (EncDecBuf->Ivec)) == FALSE) {
        Status = EFI_ACCESS_DENIED;
        goto EXIT;
    }

    Key = SmmWifiAesKeyGet (EncDecBuf->Ivec);
    if (Key == NULL) {
        Status = EFI_LOAD_ERROR;
        goto EXIT;
    }

    AesRltBuf = AllocateZeroPool (EncDecBufSize);
    if (AesRltBuf == NULL) {
        Status = EFI_OUT_OF_RESOURCES;
        goto EXIT;
    }
    if (
          SmmWifiAesCbcCrypto (
            TRUE,
            EncDecBuf->Cipher,
            EncDecBufSize,
            Key,
            AES_KEY_BITS_CONVERT(sizeof (gWifiPseudoKey)),
            EncDecBuf->Ivec,
            AesRltBuf) == FALSE
        ) {

        Status = EFI_SECURITY_VIOLATION;
        goto EXIT;
    }
    CopyMem (EncDecBuf->Cipher, AesRltBuf, EncDecBufSize);
    EncDecBufSize += sizeof (EncDecBuf->Ivec);

    *EncodeData = (UINT8 *)EncDecBuf;
    *EncodeDataSize = EncDecBufSize;

EXIT:
    if (Key != NULL) {
        FreePool (Key);
    }

    if (AesRltBuf != NULL) {
        FreePool (AesRltBuf);
    }

    return Status;
}

/**
    Read Wifi configuration data from the specific storage.

    @param[in]      DataName        Configuration data name.
    @param[in,out]  Data            A pointer to the buffer of data that will be returned.
    @param[in,out]  DataSize        On input, the size in bytes of the return Data buffer.
                                    On output, indicates the amount
                                    of data actually returned.

    @retval EFI_SUCCESS             The configuration data is got successfully.
    @retval Others                  The operation failed.

**/
EFI_STATUS
EFIAPI
WifiCfgRead (
    IN     CHAR16                      *DataName,
    IN OUT VOID                        *Data,
    IN OUT UINTN                       *DataSize
    )
{
    EFI_STATUS Status;

    Status = gSmmVar->SmmGetVariable (
        DataName,
        &gVariableGuid,
        NULL,
        DataSize,
        Data
        );
    if (EFI_ERROR(Status)) {
        return Status;
    }

    Status = WifiCfgDecode ((UINT8 *)Data, DataSize);

    return Status;
}

/**
    Write Wifi configuration data to the specific storage.

    @param[in]  DataName            Configuration data name.
    @param[in]  Data                A pointer to the buffer of data that will be set.
    @param[in]  DataSize            Indicates the size, in bytes, of the data buffer specified by Data.

    @retval EFI_SUCCESS             The configuration data is successfully stored.
    @retval Others                  The operation failed.

**/
EFI_STATUS
EFIAPI
WifiCfgWrite (
    IN CHAR16                          *DataName,
    IN VOID                            *Data,
    IN UINTN                           DataSize
    )
{
    EFI_STATUS Status;
    UINT8 *EncDecBuf = NULL;
    UINTN EncDecBufSize = 0;
    CONST UINT32 VariableAttributes = AMI_HI_PRI_AP_VARIABLE_ATTR;

    if ((DataName == NULL) || (Data == NULL) || (DataSize == 0)) {
        return EFI_INVALID_PARAMETER;
    }

    Status = WifiCfgEncode ((UINT8*)Data, DataSize, &EncDecBuf, &EncDecBufSize);
    if (EFI_ERROR (Status)) {
        return Status;
    }

    Status = gSmmVar->SmmSetVariable(
        DataName,
        &gVariableGuid,
        VariableAttributes,
        EncDecBufSize,
        (VOID *)EncDecBuf
        );

    FreePool (EncDecBuf);

    return Status;

}

/**
    Delete Wifi configuration data.

    @param[in]  DataName            Configuration data name.

    @retval EFI_SUCCESS             The configuration data has been deleted successfully.
    @retval Others                  The operation failed.

**/
EFI_STATUS
EFIAPI
WifiCfgDelete (
    IN CHAR16                          *DataName
    )
{

    if (DataName == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    return gSmmVar->SmmSetVariable (DataName, &gVariableGuid, 0, 0, NULL);

}

/**
    This function is the Constructor for this library. This function
    locates EfiSmmVariableProtocol.

    @param[in] ImageHandle Image handle
    @param[in] SystemTable pointer to the UEFI System Table

    @retval Return Status based on errors generated while locate EfiSmmVariableProtocol.

**/
EFI_STATUS
EFIAPI
SmmWifiCfgRwConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
    if (gSmmVar != NULL) {
        return EFI_SUCCESS;
    }

    return gSmst->SmmLocateProtocol (
        &gEfiSmmVariableProtocolGuid,
        NULL,
        (VOID **)&gSmmVar
        );
}

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
