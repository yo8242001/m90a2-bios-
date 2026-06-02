/** @file
  Implementation of an instance of the AbtCryptoLib library class that uses
  BaseCryptLib to provide the low-level cryptographic operations.

  This library instance provides compatibility with CryptoMechanisim 0x10,
  ABT_00_SHA256_RSA2048_OAEP_PSS: Hash=SHA-256, Cipher=RSAES-OAEP,
  Signature=RSASSA-PSS.

  The Symmetric Cipher is implemented as AES supporting
  both ECB and CBC chaining modes.

  BaseCryptLib functions used:
    RandomSeed
    RandomBytes
    Sha256GetContextSize
    Sha256Init
    Sha256Update
    Sha256Final
    RsaNew
    RsaFree
    RsaSetKey
    Sha256HashAll
    AesGetContextSize
    AesInit
    AesEcbEncrypt
    AesEcbDecrypt
    AesCbcEncrypt
    AesCbcDecrypt

  OpenSSL lib functions used:
    RSA_public_encrypt
    RSA_public_decrypt
    RSA_verify_PKCS1_PSS

  Copyright (c) 2015-2019 Absolute Software Corporation. All rights reserved.
  Reproduction or transmission in whole or in part, in any form or by any means,
  electronic, mechanical or otherwise, is prohibited without the prior written
  consent of the copyright owner.
**/
#include  <Uefi.h>
#include  <Library/DebugLib.h>
#include  <Library/UefiLib.h>
#include  <Library/BaseMemoryLib.h>
#include  <Library/MemoryAllocationLib.h>
#include  <Library/BaseCryptLib.h>

#include  <AbtTypes.h>
#include  <Library/AbtCryptoLib.h>

/* OpenSsl functions and structures needed to supplement BaseCryptLib. */

INT32
RSA_public_encrypt (
  IN  INT32          flen,
  IN  CONST UINT8    *from,
  OUT UINT8          *to,
  IN  VOID           *rsa,
  IN  INT32          padding
  );

INT32
RSA_public_decrypt (
  IN  INT32          flen,
  IN  CONST UINT8    *from,
  OUT UINT8          *to,
  IN  VOID           *rsa,
  IN  INT32          padding
  );

typedef struct evp_md_st EVP_MD;
const EVP_MD *EVP_sha256(void);
typedef struct rsa_st RSA;
int RSA_verify_PKCS1_PSS(RSA *rsa, const unsigned char *mHash,
                         const EVP_MD *Hash, const unsigned char *EM,
                         int sLen);

// Symmetric Cipher and Mode supported by this library instance.
// Only one Cipher and one Mode may be supplied since there is currently
// no way for the Server to request that a specific one be used.
UINT32 const  mSymmetric = AES_CIPHER_SYMM_CAP | CBC_CHAIN_SYMM_CAP;

// Use a salt that is the same length as the hash output.
#define ABT_SALT_LENGTH     SHA256_DIGEST_SIZE

// All CryptoMechanisms supported by this library instance.
// This is a binary OR of the supported CryptoMechanisms, with the
// caveat that all supported mechanisms must be within the same Group.
#define SUPPORTED_CRYPTO_MECHANISMS   (ABT_00_SHA256_RSA2048_OAEP_PSS)

/* ################ Utility Functions #################################### */

/** Count the number of set bits in a 32-bit value.

  @param[in]  Value   The 32-bit value to count the bits in.

  @return Returns the number of set, 1, bits in Value.
**/
static
UINT32
CountSetBits (
  UINT32 Value
  )
{
  UINT32  Count = 0;

  while(Value != 0) {
    if (Value & 1) {
      ++Count;
    }
    Value >>= 1;
  }
  DEBUG((DEBUG_VERBOSE, "%a: %d bits set.\n", __FUNCTION__, Count));
  return Count;
}

/** Check validity of the Selected CryptoMechanism.
  The Selected CryptoMechanism is NOT valid if:
    - Supported & Selected is Zero
    - Multiple bits are set in Selected.
    - Selected and Supported are not in the same Group.

  @param[in,out]  Context     Pointer to the context structure returned by AbtCryptoInit.

  @retval TRUE  The Selected CryptoMechanism is NOT valid.
  @retval FALSE The Selected CryptoMechanism IS valid.
**/
static
BOOLEAN
SelectedIsBad (
  ABT_CRYPTO_CONTEXT *Context
  )
{
  ABT_CRYPTO_MECHANISM  Supported;
  ABT_CRYPTO_MECHANISM  Selected;

  Supported.Record  = Context->Supported;
  Selected.Record   = Context->Characteristics.Mechanism.Record;

  if ((Supported.field.Group != Selected.field.Group)   ||
      ((Supported.field.Mechanisms & Selected.field.Mechanisms) == 0))
  {
    DEBUG((DEBUG_INFO, "%a: Group mismatch or unsupported mechanism.\n", __FUNCTION__));
    DEBUG((DEBUG_INFO, "    Supported = 0x%08x,  Selected = 0x%08x.\n", Supported.Record, Selected.Record));
    return TRUE;
  }
  return (CountSetBits((UINT32)Selected.field.Mechanisms) != 1);
}

/* ################ Pseudo-Random Number Generation ###################### */

/** Sets up the seed value for the pseudorandom number generator.

  This function sets up the seed value for the pseudorandom number generator.
  If Seed is not NULL, then the seed passed in is used.
  If Seed is NULL, then default seed is used.
  If this interface is not supported, then return EFI_NOT_SUPPORTED.

  @param[in]  Seed      Pointer to seed value.
                        If NULL, default seed is used.
  @param[in]  SeedSize  Size of seed value.
                        If Seed is NULL, this parameter is ignored.

  @retval   EFI_SUCCESS             Pseudorandom number generator is seeded.
  @retval   EFI_INVALID_PARAMETER   Seed is not NULL but SeedSize is 0.
  @retval   EFI_NOT_READY           Pseudorandom number generator is not ready.
**/
EFI_STATUS
EFIAPI
AbtRandomSeed (
  const UINT8 *Seed OPTIONAL,
  UINTN        SeedSize
  )
{
  if (Seed && (SeedSize == 0)) {
    return EFI_INVALID_PARAMETER;
  }
  if (RandomSeed(Seed, SeedSize)) {
    return EFI_SUCCESS;
  }
  return EFI_NOT_READY;
}

/** Generates a pseudorandom byte stream of the specified size.

  @param[out]  Output  Pointer to buffer to receive random value.
  @param[in]   Size    Size of random bytes to generate.

  @retval   EFI_SUCCESS             Pseudorandom byte stream generated successfully.
  @retval   EFI_INVALID_PARAMETER   Output is NULL or Size is 0.
  @retval   EFI_NOT_READY           Pseudorandom number generator failed.
**/
EFI_STATUS
EFIAPI
AbtRandomBytes (
  UINT8       *Output,
  UINTN        Size
  )
{
  if ((Output == NULL) || (Size == 0)) {
    return EFI_INVALID_PARAMETER;
  }
  if (RandomBytes(Output, Size)) {
    return EFI_SUCCESS;
  }
  return EFI_NOT_READY;
}

/* ################ Hashing ############################################## */

/** Initialize Context.HashCtx for subsequent use.

  Context->HashCtx is not changed if this function fails.

  @param[in,out]  Context     Pointer to the context structure returned by AbtCryptoInit.

  @retval EFI_SUCCESS           HashCtx context initialization succeeded.
  @retval EFI_INVALID_PARAMETER Context is NULL.
  @retval EFI_ALREADY_STARTED   Context->HashCtx is not NULL.
  @retval EFI_BAD_BUFFER_SIZE   Error determining the size of the Hash Context.
  @retval EFI_OUT_OF_RESOURCES  Insufficient memory to allocate a Hash Context.
  @retval EFI_COMPROMISED_DATA  Hash context initialization failed.
**/
EFI_STATUS
EFIAPI
AbtHashInit (
  ABT_CRYPTO_CONTEXT *Context
  )
{
  void    *HashContext = NULL;
  UINTN    CtxSize;   // Size of required context buffer.
  BOOLEAN  RetVal;

  if (Context == NULL) {
    return EFI_INVALID_PARAMETER;
  }
  if (Context->HashCtx != NULL) {
    return EFI_ALREADY_STARTED;
  }
  CtxSize = Sha256GetContextSize();
  if (CtxSize == 0) {
    return EFI_BAD_BUFFER_SIZE;
  }
  HashContext = AllocateZeroPool(CtxSize);
  if (HashContext == NULL) {
    ASSERT(HashContext != NULL);
    return EFI_OUT_OF_RESOURCES;
  }
  RetVal = Sha256Init(HashContext);
  if (RetVal == FALSE) {
    FreePool(HashContext);
    return EFI_COMPROMISED_DATA;
  }
  Context->HashCtx = HashContext;
  return EFI_SUCCESS;
}

/** Digests the input data and updates Context.HashCtx.

  This function computes a hash digest on a data buffer of the specified size.
  It can be called multiple times to compute the digest of long or discontinuous
  data streams.  Context->HashCtx should be already correctly initialized by
  HashInit(), and should not have been finalized by HashFinal().
  Behavior with an invalid context is undefined.

  @param[in,out]  Context     Pointer to the context structure returned by AbtCryptoInit.
  @param[in]      Data        Pointer to the buffer containing the data to be hashed.
  @param[in]      DataSize    Size of Data buffer in bytes.

  @retval   EFI_SUCCESS             Hash data digest succeeded.
  @retval   EFI_INVALID_PARAMETER   Context or Data is NULL.
  @retval   EFI_INVALID_PARAMETER   DataSize is zero.
  @retval   EFI_COMPROMISED_DATA    Hash data digest failed.
  @retval   EFI_NOT_READY           Context->HashCtx is NULL.
**/
EFI_STATUS
EFIAPI
AbtHashUpdate (
  ABT_CRYPTO_CONTEXT *Context,
  const void *Data,
  const UINTN DataSize
  )
{
  BOOLEAN  RetVal;

  if (Context == NULL) {
    return EFI_INVALID_PARAMETER;
  }
  if (Context->HashCtx == NULL) {
    return EFI_NOT_READY;
  }
  if ((Data == NULL) || (DataSize == 0)) {
    return EFI_INVALID_PARAMETER;
  }
  RetVal = Sha256Update(Context->HashCtx, Data, DataSize);
  if (RetVal == FALSE) {
    return EFI_COMPROMISED_DATA;
  }
  return EFI_SUCCESS;
}

/** Completes computation of the Hash digest value.

  This function completes the hash computation and retrieves the digest value
  into the specified memory location. After this function has been called,
  Context->HashCtx cannot be used again and will be freed by the function.
  Context->HashCtx should have been correctly initialized by HashInit(), and should
  not have been finalized by HashFinal().
  Behavior with an invalid Context or Context->HashCtx is undefined.

  Upon successful completion, Context.HashCtx is set to NULL.

  @param[in,out]  Context     Pointer to the context structure returned by AbtCryptoInit.
  @param[out]     HashValue   Pointer to a buffer that receives the Hash digest
                              value.  The length of this buffer should match
                              the HashSize value in Context->Characteristics.HashSize.

  @retval   EFI_SUCCESS             Hash data digest succeeded.
  @retval   EFI_INVALID_PARAMETER   Context or HashValue is NULL.
  @retval   EFI_NOT_READY           Context->HashCtx is NULL.
  @retval   EFI_COMPROMISED_DATA    Hash data digest failed.
**/
EFI_STATUS
EFIAPI
AbtHashFinal (
  ABT_CRYPTO_CONTEXT *Context,
  UINT8 *HashValue
  )
{
  BOOLEAN RetVal;

  if (Context == NULL) {
    return EFI_INVALID_PARAMETER;
  }
  if (Context->HashCtx == NULL) {
    return EFI_NOT_READY;
  }
  if (HashValue == NULL) {
    return EFI_INVALID_PARAMETER;
  }
  RetVal = Sha256Final(Context->HashCtx, HashValue);
  if (RetVal == TRUE) {
    // If successful, finalize context.
    FreePool(Context->HashCtx);
    Context->HashCtx = NULL;
    return EFI_SUCCESS;
  }
  return EFI_COMPROMISED_DATA;
}

/** Computes the message digest (hash) of an input data buffer.

  This function calculates the message digest of a given data buffer, and places
  the digest value into a specified memory location.

  @param[in]   Data       Pointer to the buffer containing the data to be hashed.
  @param[in]   DataSize   Size of Data buffer in bytes.
  @param[out]  HashValue  Pointer to a buffer that receives the digest value.
                          The buffer must be large enough to hold a digest
                          that is HashSize bytes long, as specified by the
                          HashSize value in Context->Characteristics.HashSize.

  @retval   EFI_SUCCESS             Hash data digest succeeded.
  @retval   EFI_INVALID_PARAMETER   Data or HashValue is NULL.
  @retval   EFI_INVALID_PARAMETER   DataSize is zero.
  @retval   EFI_BAD_BUFFER_SIZE     Error determining the size of the Hash Context.
  @retval   EFI_COMPROMISED_DATA    Hash data digest failed.
  @retval   EFI_OUT_OF_RESOURCES    A required resource is not available.
**/
EFI_STATUS
EFIAPI
AbtHashAll (
  const void *Data,
  UINTN DataSize,
  UINT8 *HashValue
  )
{
  BOOLEAN   RetVal;

  if ((Data == NULL) || (HashValue == NULL) || (DataSize == 0)) {
    return EFI_INVALID_PARAMETER;
  }
  RetVal = Sha256HashAll(Data, DataSize, HashValue);
  if (RetVal)   return EFI_SUCCESS;
  return  EFI_COMPROMISED_DATA;
}

/* ################ Encryption / Decryption ############################## */

/** Initializes memory as the Cipher context for subsequent use.

  This function initializes data pointed to by Context->AsymmetricCtx as the
  Cipher context.  In addition, it sets up all key materials for subsequent
  encryption and decryption operations.

  @param[in,out]  Context     Pointer to the context structure returned by AbtCryptoInit.

  @retval   EFI_SUCCESS             Cipher context initialization succeeded.
  @retval   EFI_INVALID_PARAMETER   Context is NULL.
  @retval   EFI_INVALID_PARAMETER   The selected CryptoMechanism is not supported.
  @retval   EFI_ALREADY_STARTED     Context->AsymmetricCtx is not NULL.
  @retval   EFI_COMPROMISED_DATA    Cipher context initialization failed.
**/
EFI_STATUS
EFIAPI
AbtAsymmetricInit (
  ABT_CRYPTO_CONTEXT *Context
  )
{
  void   *CipherContext;

  if (Context == NULL) {
    return EFI_INVALID_PARAMETER;
  }
  if (Context->AsymmetricCtx != NULL) {
    return EFI_ALREADY_STARTED;
  }
  if (SelectedIsBad(Context)) {
    return EFI_INVALID_PARAMETER;
  }
  CipherContext = RsaNew();
  if (CipherContext == NULL) {
    DEBUG((DEBUG_INFO, "%a: RsaNew() returned NULL.\n", __FUNCTION__));
    return EFI_COMPROMISED_DATA;
  }
  Context->AsymmetricCtx = CipherContext;
  return EFI_SUCCESS;
}

/** Sets the tag-designated key component into the established Cipher context.

  This function sets the tag-designated key component into the established
  Cipher context from the user-specified non-negative integer (octet string format)
  If BigNumber is NULL, then the specified key component in Cipher context is cleared.

  @param[in,out]  Context     Pointer to the context structure returned by AbtCryptoInit.
  @param[in]      KeyTag      Tag of key component being set.
  @param[in]      Key         Pointer to an octet integer buffer.
                              If NULL, then the specified key component in
                              Context is cleared.
  @param[in]      KeySize     Size of the Key buffer, in bytes.
                              If Key is NULL, then it is ignored.

  @retval   EFI_SUCCESS             Key component was set successfully.
  @retval   EFI_INVALID_PARAMETER   Context is NULL.
  @retval   EFI_INVALID_PARAMETER   Invalid key component tag.
  @retval   EFI_INVALID_PARAMETER   The selected CryptoMechanism is not supported.
  @retval   EFI_COMPROMISED_DATA    Unable to set the specified Key component.
**/
EFI_STATUS
EFIAPI
AbtAsymmetricSetKey (
  ABT_CRYPTO_CONTEXT *Context,
  ABT_KEY_TAG AbtKeyTag,
  UINT8 const *Key,
  UINTN KeySize
  )
{
  RSA_KEY_TAG KeyTag;
  BOOLEAN     RetVal;

  if (Context == NULL) {
    return EFI_INVALID_PARAMETER;
  }
  if (Context->AsymmetricCtx == NULL) {
    return EFI_NOT_READY;
  }
  if (SelectedIsBad(Context)) {
    return EFI_INVALID_PARAMETER;
  }

  switch (AbtKeyTag) {
    case AbtRsaKeyN:
      KeyTag = RsaKeyN;
      break;
    case AbtRsaKeyE:
      KeyTag = RsaKeyE;
      break;
    case AbtRsaKeyD:
      KeyTag = RsaKeyD;
      break;
    case AbtRsaKeyP:
      KeyTag = RsaKeyP;
      break;
    case AbtRsaKeyQ:
      KeyTag = RsaKeyQ;
      break;
    case AbtRsaKeyDp:
      KeyTag = RsaKeyDp;
      break;
    case AbtRsaKeyDq:
      KeyTag = RsaKeyDq;
      break;
    case AbtRsaKeyQInv:
      KeyTag = RsaKeyQInv;
      break;
    default:
      return EFI_INVALID_PARAMETER;
      break;
  }

  RetVal = RsaSetKey(Context->AsymmetricCtx, KeyTag, Key, KeySize);
  if (RetVal) {
    return EFI_SUCCESS;
  }
  return EFI_COMPROMISED_DATA;
}

/**  Encrypt a data buffer of the specified size.

  This function performs encryption on a data buffer, pointed to by Input, of a
  size specified by InputSize.
  InputSize must be multiple of block size (8 bytes). Context->AsymmetricCtx
  should already be correctly initialized by AbtAsymmetricInit(). Behavior with
  an invalid Cipher context is undefined.

  @param[in,out]  Context     Pointer to the context structure returned by AbtCryptoInit.
  @param[in]      Input       Pointer to a buffer containing the data to be encrypted.
  @param[in]      InputSize   Size of the Input buffer in bytes.
  @param[out]     Output      Pointer to a buffer that receives the encryption output.
  @param[in]      Padding     The padding type to use for encryption.  A value of 0 selects the default.

  @retval   EFI_SUCCESS             Encryption succeeded.
  @retval   EFI_INVALID_PARAMETER   Context, Input, or Output is NULL.
  @retval   EFI_INVALID_PARAMETER   InputSize is zero.
  @retval   EFI_INVALID_PARAMETER   The selected CryptoMechanism is not supported.
  @retval   EFI_NOT_READY           Context->AsymmetricCtx is NULL.
  @retval   EFI_COMPROMISED_DATA    Encryption failed.
**/
EFI_STATUS
EFIAPI
AbtAsymmetricEncrypt (
  ABT_CRYPTO_CONTEXT *Context,
  const UINT8 *Input,
  UINTN InputSize,
  UINT8 *Output,
  INT32 Padding
  )
{
  INT32   RetVal;

  if (Context == NULL) {
    return EFI_INVALID_PARAMETER;
  }
  if (Context->AsymmetricCtx == NULL) {
    return EFI_NOT_READY;
  }
  if (SelectedIsBad(Context)) {
    return EFI_INVALID_PARAMETER;
  }
  if ((Input == NULL) || (Output == NULL) || (InputSize == 0)) {
    return EFI_INVALID_PARAMETER;
  }
  RetVal = RSA_public_encrypt((INT32)InputSize, Input, Output, Context->AsymmetricCtx, Padding);
  if (RetVal < 0) {
    return EFI_COMPROMISED_DATA;
  }
  return EFI_SUCCESS;
}

/**  Decrypt a data buffer of the specified size.

  This function performs decryption of a data buffer pointed to by Input, of
  a size specified of InputSize.
  InputSize must be multiple of block size (8 bytes). Context->AsymmetricCtx
  should be already correctly initialized by AbtAsymmetricInit().
  Behavior with an invalid Cipher context is undefined.

  @param[in,out]  Context     Pointer to the context structure returned by AbtCryptoInit.
  @param[in]      Input       Pointer to the buffer containing the data to be decrypted.
  @param[in]      InputSize   Size of the Input buffer in bytes.
  @param[out]     Output      Pointer to a buffer that receives the decryption output.
  @param[in]      Padding     The padding type to use for decryption.  A value of 0 selects the default.

  @retval   EFI_SUCCESS             Decryption succeeded.
  @retval   EFI_INVALID_PARAMETER   Context, Input, or Output is NULL.
  @retval   EFI_INVALID_PARAMETER   InputSize is zero.
  @retval   EFI_INVALID_PARAMETER   The selected CryptoMechanism is not supported.
  @retval   EFI_NOT_READY           Context->AsymmetricCtx is NULL.
  @retval   EFI_COMPROMISED_DATA    Decryption failed.
**/
EFI_STATUS
EFIAPI
AbtAsymmetricDecrypt (
  ABT_CRYPTO_CONTEXT *Context,
  const UINT8 *Input,
  UINTN InputSize,
  UINT8 *Output,
  INT32 Padding
  )
{
  INT32   RetVal;

  if (Context == NULL) {
    return EFI_INVALID_PARAMETER;
  }
  if (Context->AsymmetricCtx == NULL) {
    return EFI_NOT_READY;
  }
  if (SelectedIsBad(Context)) {
    return EFI_INVALID_PARAMETER;
  }
  if ((Input == NULL) || (Output == NULL) || (InputSize == 0)) {
    return EFI_INVALID_PARAMETER;
  }

  RetVal = RSA_public_decrypt((INT32)InputSize, Input, Output, Context->AsymmetricCtx, Padding);
  if (RetVal < 0) {
    return EFI_COMPROMISED_DATA;
  }
  return EFI_SUCCESS;
}

/** Finalize / Reset the Cipher Context.

  @param[in,out]  Context     Pointer to the context structure returned by AbtCryptoInit.

  @retval   EFI_SUCCESS             The function completed successfully.
  @retval   EFI_INVALID_PARAMETER   Context is an unsupported value.
  @retval   EFI_NOT_READY           Context->AsymmetricCtx is NULL.
**/
EFI_STATUS
EFIAPI
AbtAsymmetricFinal (
  ABT_CRYPTO_CONTEXT *Context
  )
{
  if (Context == NULL) {
    return EFI_INVALID_PARAMETER;
  }
  if (Context->AsymmetricCtx == NULL) {
    return EFI_NOT_READY;
  }
  RsaFree(Context->AsymmetricCtx);
  Context->AsymmetricCtx = NULL;
  return EFI_SUCCESS;
}

/* ################ Symmetric Encryption / Decryption ################### */

/** Initializes Context for subsequent Symmetric cipher operations.

  This function initializes data pointed to by Context->SymmetricCtx as the
  Cipher context.  In addition, it sets up all key materials for subsequent
  encryption and decryption operations.

  There are 3 options for key length: 128 bits, 192 bits, and 256 bits.
  Typically, Absolute firmware will call this function with KeySize = 32; for 256 bits.

  @param[in,out]  Context     Pointer to a context structure returned by AbtCryptoInit.
  @param[in]      Key         Pointer to octet integer buffer containing the key.
  @param[in]      KeySize     Size of Key in bytes.

  @retval EFI_SUCCESS             Key component was set successfully.
  @retval EFI_INVALID_PARAMETER   Context or Key is NULL.
  @retval EFI_BAD_BUFFER_SIZE     Error determining the size of the Symmetric Context.
  @retval EFI_ALREADY_STARTED     Context->SymmetricCtx is not NULL.
  @retval EFI_OUT_OF_RESOURCES    Insufficient memory to allocate a new context.
  @retval EFI_COMPROMISED_DATA    Cipher context initialization failed.
**/
EFI_STATUS
EFIAPI
AbtSymmetricInit (
  ABT_CRYPTO_CONTEXT *Context,
  UINT8 const *Key,
  UINTN KeySize
  )
{
  void   *CipherContext;
  UINTN   ContextSize;
  BOOLEAN RetVal;

  if ((Context == NULL) || (Key == NULL)) {
    return EFI_INVALID_PARAMETER;
  }
  if (Context->SymmetricCtx != NULL) {
    return EFI_ALREADY_STARTED;
  }
  ContextSize = AesGetContextSize();
  if (ContextSize == 0) {
    return EFI_BAD_BUFFER_SIZE;
  }
  CipherContext = AllocateZeroPool(ContextSize);
  if (CipherContext == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }
  Context->SymmetricCtx = CipherContext;

  // AesInit expects the key size in bits so multiply KeySize by 8.
  RetVal = AesInit(CipherContext, Key, KeySize * 8);

  if (!RetVal) {
    // AesInit() failed.  Clean up before exiting.
    Context->SymmetricCtx = NULL;
    FreePool(CipherContext);
    return EFI_COMPROMISED_DATA;
  }
  return EFI_SUCCESS;
}

/**  Performs Symmetric Encryption on a data buffer of the specified size.

  This function performs encryption on a data buffer, pointed to by Input, of a
  size specified by InputSize.
  InputSize must be multiple of block size (16 bytes). Context->SymmetricCtx
  should already be correctly initialized by AbtSymmetricInit().
  Behavior with an invalid Cipher context is undefined.

  If non-NULL, the initialization vector, Ivec, points to a 16-byte block and
  selects encryption in Cbc mode.  Otherwise, encryption procedes in Ecb mode.

  If Mode is EcbMode, then encryption is done in Ecb mode and there are no additional parameters.
  If Mode is CbcMode or CtrMode, then encryption is done in the selected mode
  and the initialization vector, Ivec, is the only additional parameter.
      const UINT8 *Ivec

  Other chaining modes and Cipher Types may require additional parameters within
  the scope of the ... parameter.

  @param[in,out]  Context     Pointer to the context structure returned by AbtCryptoInit.
  @param[in]      Mode        The Chaining Mode to use for this operation.
  @param[in]      Input       Pointer to the buffer containing the data to be encrypted.
  @param[in]      InputSize   Size of the Input buffer in bytes.
  @param[out]     Output      Pointer to a buffer that receives the encryption output.
  @param[in]      ...         Additional parameters as required for the Chaining Mode.
                              For Ecb mode, no further parameters are required.
                              For Cbc or Ctr mode, an additional parameter,
                              const UINT8 *Ivec, is required.  Ivec points to a
                              16-byte block containing the initialization vector.

  @retval   EFI_SUCCESS             Encryption succeeded.
  @retval   EFI_COMPROMISED_DATA    Encryption failed.
  @retval   EFI_INVALID_PARAMETER   Context, Input, Output, or Ivec is NULL.
  @retval   EFI_INVALID_PARAMETER   InputSize is zero.
  @retval   EFI_INVALID_PARAMETER   Mode is not valid.
  @retval   EFI_NOT_READY           Context->SymmetricCtx is NULL.
**/
EFI_STATUS
EFIAPI
AbtSymmetricEncrypt (
  ABT_CRYPTO_CONTEXT *Context,
  CHAIN_MODE Mode,
  const UINT8 *Input,
  UINTN InputSize,
  UINT8 *Output,
  ...
  )
{
  VA_LIST               Marker;
  EFI_STATUS            Status;

  // All error checking is performed in the called function.

  VA_START(Marker, Output);
  Status = AbtSymmetricEncryptVA(Context, Mode, Input, InputSize, Output, Marker);
  VA_END(Marker);

  return Status;
}

/** VA_LIST version of AbtSymmetricEncrypt.
**/
EFI_STATUS
EFIAPI
AbtSymmetricEncryptVA (
  ABT_CRYPTO_CONTEXT *Context,
  CHAIN_MODE Mode,
  const UINT8 *Input,
  UINTN InputSize,
  UINT8 *Output,
  VA_LIST Marker
  )
{
  const UINT8          *Ivec;
  BOOLEAN               RetVal;

  if (Context == NULL) {
    return EFI_INVALID_PARAMETER;
  }
  if (Context->SymmetricCtx == NULL) {
    return EFI_NOT_READY;
  }
  if ((Input == NULL) || (Output == NULL) || (InputSize == 0)) {
    return EFI_INVALID_PARAMETER;
  }

  if (Mode == EcbMode) {
    RetVal = AesEcbEncrypt(Context->SymmetricCtx, Input, InputSize, Output);
  }
  else if (Mode == CbcMode) {
    Ivec = VA_ARG(Marker, const UINT8 *);
    if (Ivec == NULL) {
      RetVal = FALSE;
    }
    else {
      RetVal = AesCbcEncrypt(Context->SymmetricCtx, Input, InputSize, Ivec, Output);
    }
  }
  else {
    // Unknown Chain Mode.
    return EFI_INVALID_PARAMETER;
  }
  if (RetVal) {
    return EFI_SUCCESS;
  }
  return EFI_COMPROMISED_DATA;
}

/**  Performs Symmetric Decryption on a data buffer of the specified size.

  This function performs Symmetric decryption on data buffer pointed by Input,
  of specified size InputSize.
  InputSize must be multiple of block size (16 bytes). Context->SymmetricCtx
  should already be correctly initialized by AbtSymmetricInit().
  Behavior with an invalid Cipher context is undefined.

  @param[in,out]  Context     Pointer to the context structure returned by AbtCryptoInit.
  @param[in]      Mode        The Chaining Mode to use for this operation.
  @param[in]      Input       Pointer to the buffer containing the data to be decrypted.
  @param[in]      InputSize   Size of the Input buffer in bytes.
  @param[out]     Output      Pointer to a buffer that receives the decryption output.
  @param[in]      ...         Additional parameters as required for the Chaining Mode.
                              For Ecb mode, no further parameters are required.
                              For Cbc or Ctr mode, an additional parameter,
                              const UINT8 *Ivec, is required.  Ivec points to a
                              16-byte block containing the initialization vector.

  @retval   EFI_SUCCESS             Decryption succeeded.
  @retval   EFI_COMPROMISED_DATA    Decryption failed.
  @retval   EFI_INVALID_PARAMETER   Context, Input, Output, or Ivec is NULL.
  @retval   EFI_INVALID_PARAMETER   InputSize is zero.
  @retval   EFI_INVALID_PARAMETER   Mode is not valid.
  @retval   EFI_NOT_READY           Context->SymmetricCtx is NULL.
**/
EFI_STATUS
EFIAPI
AbtSymmetricDecrypt (
  ABT_CRYPTO_CONTEXT *Context,
  CHAIN_MODE Mode,
  const UINT8 *Input,
  UINTN InputSize,
  UINT8 *Output,
  ...
  )
{
  VA_LIST               Marker;
  EFI_STATUS            Status;

  // All error checking is performed in the called function.

  VA_START(Marker, Output);
  Status = AbtSymmetricDecryptVA(Context, Mode, Input, InputSize, Output, Marker);
  VA_END(Marker);

  return Status;
}

/** VA_LIST version of AbtSymmetricDecrypt.
**/
EFI_STATUS
EFIAPI
AbtSymmetricDecryptVA (
  ABT_CRYPTO_CONTEXT *Context,
  CHAIN_MODE Mode,
  const UINT8 *Input,
  UINTN InputSize,
  UINT8 *Output,
  VA_LIST Marker
  )
{
  const UINT8          *Ivec;
  BOOLEAN               RetVal;

  if (Context == NULL) {
    return EFI_INVALID_PARAMETER;
  }
  if (Context->SymmetricCtx == NULL) {
    return EFI_NOT_READY;
  }
  if ((Input == NULL) || (InputSize == 0) || (Output == NULL)) {
    return EFI_INVALID_PARAMETER;
  }

  if (Mode == EcbMode) {
    RetVal = AesEcbDecrypt(Context->SymmetricCtx, Input, InputSize, Output);
  }
  else if (Mode == CbcMode) {
    Ivec = VA_ARG(Marker, const UINT8 *);
    if (Ivec == NULL) {
      return EFI_INVALID_PARAMETER;
    }
    RetVal = AesCbcDecrypt(Context->SymmetricCtx, Input, InputSize, Ivec, Output);
  }
  else {
    // Unknown Chain Mode.
    return EFI_INVALID_PARAMETER;
  }
  if (RetVal) {
    return EFI_SUCCESS;
  }
  return EFI_COMPROMISED_DATA;
}

/** Finalize / Reset the Cipher Context.

  Terminates the Symmetric Cipher operation(s), clears, and frees SymmetricCtx
  so that Context is ready for another AbtSymmetricInit() call.

  @param[in,out]  Context     Pointer to a context structure returned by AbtCryptoInit.

  @retval   EFI_SUCCESS             The function completed successfully.
  @retval   EFI_INVALID_PARAMETER   Context is NULL.
  @retval   EFI_NOT_READY           Context->SymmetricCtx is NULL.
**/
EFI_STATUS
EFIAPI
AbtSymmetricFinal (
  ABT_CRYPTO_CONTEXT *Context
  )
{
  if (Context == NULL) {
    return EFI_INVALID_PARAMETER;
  }
  if (Context->SymmetricCtx == NULL) {
    return EFI_NOT_READY;
  }
  FreePool(Context->SymmetricCtx);
  Context->SymmetricCtx = NULL;
  return EFI_SUCCESS;
}

/* ################ Signatures ########################################### */

/** Verify the signature is correct for a message of specified length.

  Calculates a digest for InData and verifies that it matches the digest
  pointed to by pSignature.

  This instance uses the EVP_sha256, Sha256HashAll, RsaGetKey, and
  RSA_verify_PKCS1_PSS functions from the OpenSsl library.

  Context->AsymmetricCtx will have been initialized and will contain the correct key(s).

  @param[in,out]  Context       Pointer to the context structure returned by AbtCryptoInit.
  @param[in]      pSignature    Pointer to the signature block to be checked.
                                The signature is Context->Characteristics.SignatureSize
                                bits long in a buffer that is
                                ((Context->Characteristics.SignatureSize + 7) / 8)
                                bytes long.
  @param[in]      InData        Pointer to the message that was signed.
  @param[in]      DataLength    Length, in bytes, of the message.

  @retval   EFI_SUCCESS             The signature verified successfully.
  @retval   EFI_COMPROMISED_DATA    The signature did not match.
  @retval   EFI_CRC_ERROR           The digest operation failed.
  @retval   EFI_SECURITY_VIOLATION  Unable to decrypt the signature.
  @retval   EFI_INVALID_PARAMETER   Context, pSignature, or InData is NULL.
  @retval   EFI_INVALID_PARAMETER   DataLength is zero.
**/
EFI_STATUS
EFIAPI
AbtVerifySignature (
  ABT_CRYPTO_CONTEXT *Context,
  const void *pSignature,
  const UINT8 *InData,
  UINTN DataLength
  )
{
  const EVP_MD   *Hash;
  INT32   OSslStat;
  UINT8   PlainSig[sizeof(UINT2048)];
  UINT8   Digest[SHA256_DIGEST_SIZE];
  BOOLEAN RetVal;

  if ((Context    == NULL)  ||
      (pSignature == NULL)  ||
      (InData     == NULL)  ||
      (DataLength == 0))
  {
    return EFI_INVALID_PARAMETER;
  }

  Hash = EVP_sha256();

  OSslStat = RSA_public_decrypt(sizeof(UINT2048), pSignature, PlainSig, Context->AsymmetricCtx, ABT_RSA_NO_PADDING);
  if (OSslStat < 0) {
    DEBUG((DEBUG_INFO, "RSA_public_decrypt returns: %d\n", OSslStat));
    return EFI_SECURITY_VIOLATION;
  }

  RetVal = Sha256HashAll(InData, DataLength, Digest);
  if (RetVal == FALSE) {
    return EFI_CRC_ERROR;
  }

  RetVal = (BOOLEAN)RSA_verify_PKCS1_PSS(
                        (RSA *)Context->AsymmetricCtx,
                        Digest,
                        Hash,
                        (UINT8*)PlainSig,
                        ABT_SALT_LENGTH
                    );
  if (RetVal == FALSE) {
    DEBUG((DEBUG_INFO, "RSA_verify_PKCS1_PSS returned FALSE\n"));
    return EFI_COMPROMISED_DATA;
  }

  return EFI_SUCCESS;
}

/* ################ Library Initialization ############################### */

/** Initialize an AbtCryptoContext structure.

  This is the first function in the library to be called for a crypto session.
  It may perform the same actions as if it were the library's Constructor.

  The linking driver or application may utilize multiple crypto sessions during
  its operational lifetime.

  The caller may set the Characteristics member of the Context before calling
  AbtCryptoInit().  The function will use the contents of Characteristics to
  determine how all other members of the Context will be initialized.

  Context->HashCtx, Context->SymmetricCtx, and Context->AsymmetricCtx are always
  initialized to NULL.  If any of these members is non-null when AbtCryptoInit()
  is called, it will return EFI_ALREADY_STARTED.

  Context->Supported is initialized to an aggregate of all supported CryptoMechanisms.
  Context->Characteristics is initialized to all zero.

  Once a Context has been initialized by AbtCryptoInit(), the Characteristics
  members may be modified at any time until the first call to AbtHashInit(),
  AbtAsymmetricInit(), or AbtSymmetricInit() using that Context.  Once any of
  these functions has been called, the caller may not modify anything within
  that Context structure until all appropriate "Final" functions have been
  called for that Context.

  @param[in,out]  Context   Pointer to a context structure to initialize.

  @retval EFI_SUCCESS             Context was initialized successfully.
  @retval EFI_INVALID_PARAMETER   Context is NULL.
  @retval EFI_ALREADY_STARTED     Context is for an active crypto operation.
                                  This is indicated by Context->HashCtx,
                                  Context->SymmetricCtx, or Context->AsymmetricCtx
                                  being non-NULL.
**/
EFI_STATUS
EFIAPI
AbtCryptoInit (
  ABT_CRYPTO_CONTEXT *Context
  )
{
  DEBUG((DEBUG_INFO, "Using AbtCryptoLibBaseCryptLib\n"));

  if (Context == NULL) {
    return EFI_INVALID_PARAMETER;
  }
  if ((Context->HashCtx       != NULL)  ||
      (Context->SymmetricCtx  != NULL)  ||
      (Context->AsymmetricCtx != NULL))
  {
    return EFI_ALREADY_STARTED;
  }
  ZeroMem((void*)Context, sizeof(ABT_CRYPTO_CONTEXT));
  Context->Supported = SUPPORTED_CRYPTO_MECHANISMS;
  Context->Symmetric = mSymmetric;

  return EFI_SUCCESS;
}

/** Clean up and finalize the Absolute Crypto Environment.

  This is the last function to be called for a crypto session.  It may
  perform the same actions as if it were the library's Destructor.

  The linking driver or application may utilize multiple crypto sessions during
  its operational lifetime.

  Frees the Hash and Cipher contexts, if initialized.
  Context->Supported and Context->Symmetric are set to their initial values.
  All other Context members are set to ZERO.

  This function may be called regardless of whether AbtCryptoInit() had been
  previously called, or not.

  @param[in,out]  Context   Pointer to the context structure to finalize.

  @retval   EFI_SUCCESS             Context was finalized successfully.
  @retval   EFI_INVALID_PARAMETER   Context is NULL.
**/
EFI_STATUS
EFIAPI
AbtCryptoFinal (
  ABT_CRYPTO_CONTEXT *Context
  )
{
  DEBUG((DEBUG_INFO, "AbtCryptoFinal().\n"));

  if (Context == NULL) {
    return EFI_INVALID_PARAMETER;
  }
  if (Context->HashCtx) {
    FreePool(Context->HashCtx);
  }
  if (Context->SymmetricCtx) {
    FreePool(Context->SymmetricCtx);
  }
  if (Context->AsymmetricCtx) {
    RsaFree(Context->AsymmetricCtx);
  }

  ZeroMem((void*)Context, sizeof(ABT_CRYPTO_CONTEXT));
  Context->Supported  = SUPPORTED_CRYPTO_MECHANISMS;
  Context->Symmetric  = mSymmetric;

  return EFI_SUCCESS;
}
