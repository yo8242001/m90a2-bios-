//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
    @file DxeWifiCfgRwLib.c
    Implementation of Wi-Fi configuration read/write functions.
**/

#include "WifiCfgRwLib.h"
#include "Wifi.h"
#include <Library/BaseLib.h>
#include <Library/BaseCryptLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>

STATIC UINT8 gWifiPseudoKey[] = PSEUDO_KEY;
STATIC EFI_GUID gVariableGuid = WIFI_CFG_VARIABLE_GUID;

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
WifiPkcs5Padding (
    IN     UINT8 *Source,
    IN     UINTN SourceSize,
       OUT UINT8 **PaddingBuffer,
       OUT UINTN *PaddingBufferSize
    )
{
    UINT8 *TempBuffer = NULL;
    UINTN TempBufferSize = 0;
    UINTN PadNum = 0;
    UINTN Index = 0;

    if (
         SourceSize == 0 || Source == NULL || \
         PaddingBuffer == NULL || PaddingBufferSize == NULL
       ) {
        return EFI_INVALID_PARAMETER;
    }

    TempBufferSize = (SourceSize | (AES_BLOCK_SIZE - 1)) + 1;
    if (TempBufferSize == SourceSize) {
        return EFI_NOT_FOUND;
    }
    *PaddingBufferSize = TempBufferSize;
    TempBuffer = (UINT8 *)AllocateZeroPool (TempBufferSize);
    if (TempBuffer == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }
    CopyMem (TempBuffer, Source, SourceSize);

    PadNum = TempBufferSize - SourceSize;

    for (Index = TempBufferSize; Index > SourceSize; --Index) {

        TempBuffer[Index - 1] = (UINT8) PadNum;

    }
    *PaddingBuffer = TempBuffer;

    return EFI_SUCCESS;
}

/**
    The function returns the data size after removing PKCS#5 standard padding.

    @param[in]      Source               A pointer to the buffer to be removed padding.
    @param[in]      SourceSize           The size of the source buffer.
    @param[out]     DepaddingBufferSize  The size of the depadded buffer.

    @retval EFI_SUCCESS  The buffer depadding succeeded.
    @retval Others       The buffer depadding failed.

**/
STATIC
EFI_STATUS
WifiPkcs5Depadding (
    IN     UINT8 *Source,
    IN     UINTN SourceSize,
       OUT UINTN *DepaddingBufferSize
    )
{
    UINTN TempBufferSize = 0;
    UINTN PadNum = 0;

    if (
         SourceSize == 0 || Source == NULL || \
         DepaddingBufferSize == NULL
       ) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return EFI_INVALID_PARAMETER;
    } 

    PadNum = (UINTN) (Source[SourceSize - 1]);
    if (PadNum > SourceSize) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return EFI_OUT_OF_RESOURCES;
    }

    TempBufferSize = SourceSize - PadNum;
    if (TempBufferSize == SourceSize) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return EFI_NOT_FOUND;
    }

    *DepaddingBufferSize = TempBufferSize;

    return EFI_SUCCESS;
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
WifiCreateRandomValue (
    IN OUT  UINT8    *Value,
    IN      UINTN    Size
    )
{
    BOOLEAN Result  = 0;

    if (Value == NULL || Size == 0)
        return FALSE;

    Result = RandomSeed (NULL, 0);
    if (!Result) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return FALSE;
    }

    if (!RandomBytes (Value, Size)) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return FALSE;
    }

    if (Value != NULL) {
        /* WIFI_DEBUG (DEBUG_INFO, "Generate random value : \n"); */
        (*Value)++;
        /* WifiDataDump (DEBUG_INFO, Value, Size); */
        return TRUE;
    }

    return FALSE;
}

/**
    Mixed pseudo key and IV to generate a real key.

    @param[in] Ivec  Pointer to initialization vector.

    @retval Pointer to the mixed key or NULL if allocation fails.

**/
STATIC
UINT8*
WifiAesKeyGet (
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
    Internal function to performs AES encryption or decryption with 256-bits Key in CBC mode.

    @param[in]      CryptoFlag  TRUE  - AES encryption.
                                FALSE - AES decryption.
    @param[in]      Data        Pointer to the buffer containing the data to be encrypted or decrypted.
    @param[in]      DataSize    Size of the input Data in bytes.
    @param[in]      Key         Pointer to the user-supplied AES key.
    @param[in]      KeyBitSize  Size of the Key in bits.
    @param[in]      Ivec        Pointer to initialization vector.
    @param[in,out]  Output      Pointer to a buffer that receives the AES encryption or decryption output.

    @retval TRUE   AES encryption or decryption succeeded.
    @retval FALSE  AES encryption or decryption failed.

**/
STATIC
BOOLEAN
WifiAesCbcCrypto (
    IN      BOOLEAN    CryptoFlag,
    IN      UINT8      *Data,
    IN      UINTN      DataSize,
    IN      UINT8      *Key,
    IN      UINTN      KeyBitSize,
    IN      UINT8      *Ivec,
    IN OUT  UINT8      *Output
    )
{
    UINTN   ContextSize   = 0;
    UINT8   *Context      = NULL;
    BOOLEAN Result        = FALSE;
    UINTN   DataReSize    = 0;
    UINT8   *InputData    = NULL;

    if (
         Data == NULL || DataSize   == 0    ||
         Key  == NULL || KeyBitSize == 0    ||
         Ivec == NULL || Output     == NULL
       ) {
        return FALSE;
    }

    ContextSize = AesGetContextSize ();
    Context = AllocateZeroPool (ContextSize);
    if (Context == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return FALSE;
    }

    Result = AesInit (Context, Key, KeyBitSize);
    if (!Result) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        FreePool (Context);
        Context = NULL;
        return Result;
    }

    // Padding zero for the input Data if needed.
    DataReSize = ALIGN_VALUE (DataSize, AES_BLOCK_SIZE);
    InputData  = AllocateZeroPool (DataReSize);
    if (InputData == NULL) {
        FreePool (Context);
        Context = NULL;
        return FALSE;
    }

    CopyMem (InputData, Data, DataSize);

    if (CryptoFlag) {  // encode
        Result = AesCbcEncrypt (Context, InputData, DataReSize, Ivec, Output);
    } else {           // decode
        Result = AesCbcDecrypt (Context, InputData, DataReSize, Ivec, Output);
    }

    if (!Result) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
    }

    if (Context != NULL) {
        FreePool (Context);
        Context = NULL;
    }

    if (InputData != NULL) {
        FreePool (InputData);
        InputData = NULL;
    }

    return Result;
}

/**
    Encode data with AES encryption.

    @param[in,out]  EncodeInfo        Pointer to a buffer for saving encoded information.
                                      The buffer contains 16-bytes initialization vector and encoded data.
    @param[in]      EncodeInfoSize    Size of the EncodeInfo buffer.
    @param[in]      InputBuffer       Pointer to a data buffer to be encoded.
    @param[in]      InputBufferSize   Size of the input buffer.

    @retval TRUE    AES encryption succeeded.
    @retval FALSE   AES encryption failed.

**/
STATIC
BOOLEAN
WifiEncode (
    IN OUT  UINT8    *EncodeInfo,
    IN      UINTN    EncodeInfoSize,
    IN      UINT8    *InputBuffer,
    IN      UINTN    InputBufferSize
    )
{
    BOOLEAN                 Result                  = FALSE;
    UINT8                   *EncodedData            = NULL;
    UINTN                   EncodedDataSize         = 0;
    UINT8                   *Key                    = NULL;
    UINT8                   Ivec[AES_BLOCK_SIZE];

    if (EncodeInfo == NULL || EncodeInfoSize == 0 || InputBuffer == NULL || InputBufferSize == 0) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return FALSE;
    }

    if (EncodeInfoSize <= AES_BLOCK_SIZE) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return FALSE;
    }

    EncodedDataSize = EncodeInfoSize - AES_BLOCK_SIZE;
    if (InputBufferSize > EncodedDataSize) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return FALSE;
    }

    ZeroMem (EncodeInfo, EncodeInfoSize);
    ZeroMem (Ivec, sizeof (Ivec));
    CopyMem (EncodeInfo + AES_BLOCK_SIZE, InputBuffer, InputBufferSize);

    Result = WifiCreateRandomValue (Ivec, sizeof (Ivec));
    if (!Result) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return Result;
    }

    Key = WifiAesKeyGet (Ivec);
    if (Key == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return FALSE;
    }

    EncodedData = (UINT8 *) AllocateZeroPool (EncodedDataSize);
    if (EncodedData == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        FreePool (Key);
        return FALSE;
    }

    // AES encode
    Result = WifiAesCbcCrypto (
                TRUE,         // Encode
                EncodeInfo + AES_BLOCK_SIZE,
                EncodedDataSize,
                Key,
                AES_KEY_BITS_CONVERT(sizeof (gWifiPseudoKey)),
                Ivec,
                EncodedData
                );
    if (!Result) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
    } else {
        CopyMem (EncodeInfo, Ivec, sizeof (Ivec));
        CopyMem (EncodeInfo + AES_BLOCK_SIZE, EncodedData, EncodedDataSize);
    }

    /* WIFI_DEBUG (DEBUG_INFO, "Encoded value : \n"); */
    /* WifiDataDump (DEBUG_INFO, EncodeInfo, EncodeInfoSize); */

    FreePool (EncodedData);
    FreePool (Key);

    return Result;
}

/**
    Retrieve data by decoding the encoded EncodeInfo with AES.

    @param[in]      EncodeInfo        Input buffer contains the encoded information.
                                      The buffer contains 16-bytes initialization vector and encoded data.
    @param[in]      EncodeInfoSize    Size of the EncodeInfo buffer.
    @param[in,out]  DecodeData        Pointer to the buffer to retrieve the data.

    @retval TRUE   AES decryption succeeded.
    @retval FALSE  AES decryption failed.

**/
STATIC
BOOLEAN
WifiDecode (
    IN      UINT8    *EncodeInfo,
    IN      UINTN    EncodeInfoSize,
    IN OUT  UINT8    *DecodeData
    )
{
    BOOLEAN  Result                 = FALSE;
    UINT8    *EncodedData           = NULL;
    UINTN    EncodedDataSize        = 0;
    UINT8    *Key                   = NULL;
    UINT8    Ivec[AES_BLOCK_SIZE];

    if (EncodeInfo == NULL || EncodeInfoSize == 0 || DecodeData == NULL)
        return FALSE;

    if (EncodeInfoSize <= AES_BLOCK_SIZE)
        return FALSE;

    /* WIFI_DEBUG (DEBUG_INFO, "Encoded value : \n"); */
    /* WifiDataDump (DEBUG_INFO, EncodeInfo, EncodeInfoSize); */

    // Get data as plaintext
    if (IsZeroBuffer (EncodeInfo, AES_BLOCK_SIZE)) {
        CopyMem (DecodeData, EncodeInfo + AES_BLOCK_SIZE, EncodeInfoSize - AES_BLOCK_SIZE);
        return TRUE;
    }

    EncodedDataSize = EncodeInfoSize - AES_BLOCK_SIZE;
    EncodedData = (UINT8 *) AllocateZeroPool (EncodedDataSize);
    if (EncodedData == NULL)
        return FALSE;

    ZeroMem (Ivec, sizeof (Ivec));

    CopyMem (Ivec, EncodeInfo, sizeof (Ivec));
    CopyMem (EncodedData, EncodeInfo + AES_BLOCK_SIZE, EncodedDataSize);

    Key = WifiAesKeyGet (Ivec);
    if (Key == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        FreePool (EncodedData);
        return FALSE;
    }

    // AES decode
    Result = WifiAesCbcCrypto (
                FALSE,        // Decode
                EncodedData,
                EncodedDataSize,
                Key,
                AES_KEY_BITS_CONVERT(sizeof (gWifiPseudoKey)),
                Ivec,
                DecodeData
                );
    if (!Result) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
    }/*  else { */
    /*     WIFI_DEBUG (DEBUG_INFO, "Decoded value :\n"); */
    /*     WifiDataDump (DEBUG_INFO, DecodeData, EncodedDataSize); */
    /* } */

    FreePool (EncodedData);
    FreePool (Key);

    return Result;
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
    BOOLEAN EncodeResult;
    UINT8 *NewData          = NULL;
    VOID *PaddingBuffer     = NULL;
    UINTN PaddingSize       = 0;
    UINTN NewDataSize       = 0;

    if (Data == NULL || DataSize == 0 || EncodeData == NULL || EncodeDataSize == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    Status = WifiPkcs5Padding (
                Data,
                DataSize,
                (UINT8 **)&PaddingBuffer,
                &PaddingSize
                );
    if (EFI_ERROR (Status)) {
        return Status;
    }

    NewDataSize = MAX_AES_IVEC_BLK_SIZE + PaddingSize;
    NewData = AllocateZeroPool (NewDataSize);
    if (NewData == NULL) {
        FreePool (PaddingBuffer);
        return EFI_OUT_OF_RESOURCES;
    }

    EncodeResult = WifiEncode (
                    NewData,
                    NewDataSize,
                    (UINT8 *) PaddingBuffer,
                    PaddingSize
                    );
    FreePool (PaddingBuffer);
    if (!EncodeResult) {
        FreePool (NewData);
        return EFI_SECURITY_VIOLATION;
    }

    *EncodeData = NewData;
    *EncodeDataSize = NewDataSize;

    return Status;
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
    EFI_STATUS Status;
    UINT8 *DecodeData     = NULL;
    UINTN DecodeDataSize  = 0;
    UINTN NewDataSize     = 0;
    UINTN EncodeDataSize  = 0;

    if (Data == NULL || DataSize == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    if (*DataSize < MAX_AES_IVEC_BLK_SIZE) {
        return EFI_BUFFER_TOO_SMALL;
    }

    EncodeDataSize = *DataSize;
    DecodeDataSize = EncodeDataSize - MAX_AES_IVEC_BLK_SIZE;

    DecodeData = AllocateZeroPool (DecodeDataSize);
    if (DecodeData == NULL) {
        Status =  EFI_OUT_OF_RESOURCES;
        goto EXIT;
    }

    if (!WifiDecode (Data, EncodeDataSize, DecodeData)) {
        Status = EFI_SECURITY_VIOLATION;
        goto EXIT;
    }

    Status = WifiPkcs5Depadding (
                DecodeData,
                DecodeDataSize,
                &NewDataSize
                );
    if (EFI_ERROR (Status)) {
        goto EXIT;
    }

    ZeroMem (Data, EncodeDataSize);
    CopyMem (Data, DecodeData, NewDataSize);

    *DataSize = NewDataSize;

EXIT:
    if (DecodeData != NULL) {
        FreePool (DecodeData);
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

    Status = gRT->GetVariable (
        DataName,
        &gVariableGuid,
        NULL,
        DataSize,
        Data
        );
    if (EFI_ERROR (Status)) {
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
    UINTN EncodeDataSize = 0;
    UINT8 *EncodeData = NULL;
    CONST UINT32 VariableAttributes = AMI_HI_PRI_AP_VARIABLE_ATTR;

    if ((DataName == NULL) || (Data == NULL) || (DataSize == 0)) {
        return EFI_INVALID_PARAMETER;
    }

    Status = WifiCfgEncode ((UINT8*)Data, DataSize, &EncodeData, &EncodeDataSize);
    if (EFI_ERROR (Status)) {
        return Status;
    }

    Status = gRT->SetVariable (
        DataName,
        &gVariableGuid,
        VariableAttributes,
        EncodeDataSize,
        EncodeData
        );

    FreePool (EncodeData);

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

    return gRT->SetVariable (DataName, &gVariableGuid, 0, 0, NULL);

}

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
