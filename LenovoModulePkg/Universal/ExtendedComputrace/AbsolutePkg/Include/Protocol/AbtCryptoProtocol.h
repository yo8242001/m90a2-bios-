/** @file
  Declarations and Macros for the Protocol implementation of AbtCryptoLib.

  Copyright (c) 2018-2019 Absolute Software Corporation. All rights reserved.<BR>
  Reproduction or transmission in whole or in part, in any form or by any means,
  electronic, mechanical or otherwise, is prohibited without the prior written
  consent of the copyright owner.
*/
#ifndef   ABT_CRYPTO_PROTOCOL_H_
#define   ABT_CRYPTO_PROTOCOL_H_

#include  <Library/AbtCryptoLib.h>

#define ABT_CRYPTO_PROTOCOL_REVISION   0x00010000

// {BFE06174-9EC3-4CDD-8ABB-3F673AAF0137}   Protocol Revision 1.0
#define ABT_CRYPTO_PROTOCOL_GUID \
  { \
    0xBFE06174, 0x9EC3, 0x4CDD, {0x8A, 0xBB, 0x3F, 0x67, 0x3A, 0xAF, 0x01, 0x37 } \
  }

#ifdef __cplusplus
extern "C" {
#endif

/* ################ Pseudo-Random Number Generation ###################### */

/** Sets up the seed value for the pseudorandom number generator.

  This function sets up the seed value for the pseudorandom number generator.
  If Seed is not NULL, then the seed passed in is used.
  If Seed is NULL, then default seed is used.

  @param[in]  Seed      Pointer to seed value.
                        If NULL, default seed is used.
  @param[in]  SeedSize  Size of seed value.
                        If Seed is NULL, this parameter is ignored.

  @retval   EFI_SUCCESS             Pseudorandom number generator is seeded.
  @retval   EFI_INVALID_PARAMETER   Seed is not NULL but SeedSize is 0.
  @retval   EFI_NOT_READY           Pseudorandom number generator is not ready.
  @retval   EFI_NOT_FOUND           A required protocol was not found.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_RANDOM_SEED) (
  const UINT8 *Seed OPTIONAL,
  UINTN        SeedSize
  );

/** Generates a pseudorandom byte stream of the specified size.

  @param[out]  Output  Pointer to buffer to receive random value.
  @param[in]   Size    Size of random bytes to generate.

  @retval   EFI_SUCCESS             Pseudorandom byte stream generated successfully.
  @retval   EFI_INVALID_PARAMETER   Output is NULL or Size is 0.
  @retval   EFI_NOT_READY           Pseudorandom number generator failed.
  @retval   EFI_NOT_FOUND           A required protocol was not found.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_RANDOM_BYTES) (
  UINT8       *Output,
  UINTN        Size
  );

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
  @retval EFI_NOT_FOUND         A required protocol was not found.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_HASH_INIT) (
  ABT_CRYPTO_CONTEXT *Context
  );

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
  @retval   EFI_NOT_FOUND           A required protocol was not found.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_HASH_UPDATE) (
  ABT_CRYPTO_CONTEXT *Context,
  const void *Data,
  const UINTN DataSize
  );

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
  @retval   EFI_NOT_FOUND           A required protocol was not found.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_HASH_FINAL) (
  ABT_CRYPTO_CONTEXT *Context,
  UINT8 *HashValue
  );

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
  @retval   EFI_NOT_FOUND           A required protocol was not found.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_HASH_ALL) (
  const void *Data,
  UINTN DataSize,
  UINT8 *HashValue
  );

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
  @retval   EFI_NOT_FOUND           A required protocol was not found.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_ASYMMETRIC_INIT) (
  ABT_CRYPTO_CONTEXT *Context
  );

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
  @retval   EFI_NOT_FOUND           A required protocol was not found.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_ASYMMETRIC_SET_KEY) (
  ABT_CRYPTO_CONTEXT *Context,
  ABT_KEY_TAG AbtKeyTag,
  UINT8 const *Key,
  UINTN KeySize
  );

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
  @retval   EFI_NOT_FOUND           A required protocol was not found.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_ASYMMETRIC_ENCRYPT) (
  ABT_CRYPTO_CONTEXT *Context,
  const UINT8 *Input,
  UINTN InputSize,
  UINT8 *Output,
  INT32 Padding
  );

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
  @retval   EFI_NOT_FOUND           A required protocol was not found.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_ASYMMETRIC_DECRYPT) (
  ABT_CRYPTO_CONTEXT *Context,
  const UINT8 *Input,
  UINTN InputSize,
  UINT8 *Output,
  INT32 Padding
  );

/** Finalize / Reset the Cipher Context.

  @param[in,out]  Context     Pointer to the context structure returned by AbtCryptoInit.

  @retval   EFI_SUCCESS             The function completed successfully.
  @retval   EFI_INVALID_PARAMETER   Context is an unsupported value.
  @retval   EFI_NOT_READY           Context->AsymmetricCtx is NULL.
  @retval   EFI_NOT_FOUND           A required protocol was not found.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_ASYMMETRIC_FINAL) (
  ABT_CRYPTO_CONTEXT *Context
  );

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
  @retval EFI_NOT_FOUND           A required protocol was not found.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_SYMMETRIC_INIT) (
  ABT_CRYPTO_CONTEXT *Context,
  UINT8 const *Key,
  UINTN KeySize
  );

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
  @retval   EFI_NOT_FOUND           A required protocol was not found.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_SYMMETRIC_ENCRYPT) (
  ABT_CRYPTO_CONTEXT *Context,
  CHAIN_MODE Mode,
  const UINT8 *Input,
  UINTN InputSize,
  UINT8 *Output,
  ...
  );

/** VA_LIST version of AbtSymmetricEncrypt.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_SYMMETRIC_ENCRYPT_VA) (
  ABT_CRYPTO_CONTEXT *Context,
  CHAIN_MODE Mode,
  const UINT8 *Input,
  UINTN InputSize,
  UINT8 *Output,
  VA_LIST Marker
  );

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
  @retval   EFI_NOT_FOUND           A required protocol was not found.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_SYMMETRIC_DECRYPT) (
  ABT_CRYPTO_CONTEXT *Context,
  CHAIN_MODE Mode,
  const UINT8 *Input,
  UINTN InputSize,
  UINT8 *Output,
  ...
  );

/** VA_LIST version of AbtSymmetricDecrypt.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_SYMMETRIC_DECRYPT_VA) (
  ABT_CRYPTO_CONTEXT *Context,
  CHAIN_MODE Mode,
  const UINT8 *Input,
  UINTN InputSize,
  UINT8 *Output,
  VA_LIST Marker
  );

/** Finalize / Reset the Cipher Context.

  Terminates the Symmetric Cipher operation(s), clears, and frees SymmetricCtx
  so that Context is ready for another AbtSymmetricInit() call.

  @param[in,out]  Context     Pointer to a context structure returned by AbtCryptoInit.

  @retval   EFI_SUCCESS             The function completed successfully.
  @retval   EFI_INVALID_PARAMETER   Context is NULL.
  @retval   EFI_NOT_READY           Context->SymmetricCtx is NULL.
  @retval   EFI_NOT_FOUND           A required protocol was not found.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_SYMMETRIC_FINAL) (
  ABT_CRYPTO_CONTEXT *Context
  );

/* ################ Signatures ########################################### */

/** Verify the signature is correct for a message of specified length.

  Calculates a digest for InData and verifies that it matches the digest
  pointed to by pSignature.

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
  @retval   EFI_NOT_FOUND           A required protocol was not found.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_VERIFY_SIGNATURE) (
  ABT_CRYPTO_CONTEXT *Context,
  const void *pSignature,
  const UINT8 *InData,
  UINTN DataLength
  );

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
  @retval EFI_NOT_FOUND           A required protocol was not found.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_CRYPTO_INIT) (
  ABT_CRYPTO_CONTEXT *Context
  );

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
  @retval   EFI_NOT_FOUND           A required protocol was not found.
**/
typedef
EFI_STATUS
(EFIAPI *ABT_CRYPTO_FINAL) (
  ABT_CRYPTO_CONTEXT *Context
  );

#pragma pack(push, 8)

typedef struct AbtCryptoProtocol {
  ABT_CRYPTO_INIT           AbtCryptoInit;
  ABT_CRYPTO_FINAL          AbtCryptoFinal;
  ABT_RANDOM_SEED           AbtRandomSeed;
  ABT_RANDOM_BYTES          AbtRandomBytes;
  ABT_HASH_INIT             AbtHashInit;
  ABT_HASH_UPDATE           AbtHashUpdate;
  ABT_HASH_FINAL            AbtHashFinal;
  ABT_HASH_ALL              AbtHashAll;
  ABT_ASYMMETRIC_INIT       AbtAsymmetricInit;
  ABT_ASYMMETRIC_SET_KEY    AbtAsymmetricSetKey;
  ABT_ASYMMETRIC_ENCRYPT    AbtAsymmetricEncrypt;
  ABT_ASYMMETRIC_DECRYPT    AbtAsymmetricDecrypt;
  ABT_ASYMMETRIC_FINAL      AbtAsymmetricFinal;
  ABT_SYMMETRIC_INIT        AbtSymmetricInit;
  ABT_SYMMETRIC_ENCRYPT     AbtSymmetricEncrypt;
  ABT_SYMMETRIC_ENCRYPT_VA  AbtSymmetricEncryptVA;
  ABT_SYMMETRIC_DECRYPT     AbtSymmetricDecrypt;
  ABT_SYMMETRIC_DECRYPT_VA  AbtSymmetricDecryptVA;
  ABT_SYMMETRIC_FINAL       AbtSymmetricFinal;
  ABT_VERIFY_SIGNATURE      AbtVerifySignature;
} ABT_CRYPTO_PROTOCOL;

extern EFI_GUID   gAbtCryptoProtocolGuid;

#pragma pack(pop)

#ifdef __cplusplus
}
#endif
#endif  // ABT_CRYPTO_PROTOCOL_H_
