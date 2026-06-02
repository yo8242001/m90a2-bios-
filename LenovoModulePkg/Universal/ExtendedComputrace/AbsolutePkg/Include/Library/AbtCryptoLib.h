/** @file
  Interface functions to connect AbtDxe to the low-level Crypto Library.

  CryptoMechanism
  ---------------
  Each instance of this library must make a list of supported CryptoMechanisms,
  and their characteristics, available through the CryptoMechanism functions
  declared below.  Usually, only a single CryptoMechanism is supported.

  NO Constructor or Destructor
  ----------------------------
  Instances of this library class are not permitted to have a Constructor or
  a Destructor.  EDK II based build environments will not call a library's
  Constructor or Destructor unless it is a top-level library and the instance
  is defined in the Platform .DSC file.

  Instead, the AbtCryptoInit() and AbtCryptoFinal() functions may contain the
  functionality that would have been in the Constructor or Destructor, respectively.
  AbtCryptoInit() will be called before any other function in the library, and
  AbtCryptoFinal() will be the last function called.

  Once AbtCryptoFinal() has been called, AbtCryptoInit() may be called to initiate
  another crypto session.

  AbtCryptoInit() may be called multiple times, with different Context objects,
  without intervening calls to AbtCryptoFinal(). This is useful, for example, to
  perform both Symmetric and Asymmetric encryption or decryption during the same
  session.

  Not all return values listed for a function are required to be returned.
  Each instance of AbtCryptoLib has different requirements and particular
  return values may not be relevant.  Additional return values are permitted,
  with the caveat that they will be treated by Absolute code as generic errors.

  Copyright (c) 2018-2019 Absolute Software Corporation. All rights reserved.<BR>
  Reproduction or transmission in whole or in part, in any form or by any means,
  electronic, mechanical or otherwise, is prohibited without the prior written
  consent of the copyright owner.
**/
#ifndef ABT_CRYPTO_LIB_H_
#define ABT_CRYPTO_LIB_H_

#include  <Library/CryptoMechanisms.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ABT_RSA_PKCS1_PADDING       1
#define ABT_RSA_SSLV23_PADDING      2
#define ABT_RSA_NO_PADDING          3
#define ABT_RSA_PKCS1_OAEP_PADDING  4
#define ABT_RSA_X931_PADDING        5

/** Absolute Key Tags Definition used by the AbtAsymmetricSetKey() function for
    identifying the 'key' component.

    This is a superset of the RSA_KEY_TAG enum from BaseCryptLib.

    This enum will be extended as support for additional key types is added.
**/
typedef enum AbtKeyTag {
  AbtFirstKeyTag,
  AbtRsaKeyFirst,
  AbtRsaKeyN,      ///< RSA public Modulus (N)
  AbtRsaKeyE,      ///< RSA Public exponent (e)
  AbtRsaKeyD,      ///< RSA Private exponent (d)
  AbtRsaKeyP,      ///< RSA secret prime factor of Modulus (p)
  AbtRsaKeyQ,      ///< RSA secret prime factor of Modulus (q)
  AbtRsaKeyDp,     ///< p's CRT exponent (== d mod (p - 1))
  AbtRsaKeyDq,     ///< q's CRT exponent (== d mod (q - 1))
  AbtRsaKeyQInv,   ///< The CRT coefficient (== 1/q mod p)

  AbtRsaKeyLast,                ///< The last RSA Key tag, +1

  AbtLastKeyTag                 ///< This must be the last entry in the enum.
} ABT_KEY_TAG;

typedef enum ChainMode {
  EcbMode       = 0,   ///< Electronic Codebook
  CbcMode,             ///< Cipher Block Chaining
  CtrMode,             ///< Counter
  PcbcMode,            ///< Propagating Cipher Block Chaining
  CfbMode,             ///< Cipher Feedback
  OfbMode,             ///< Output Feedback

  LastChainMode     ///< Must be the last entry in the ChainMode enum.
} CHAIN_MODE;

typedef enum SymmetricCipherType {
  AesCipher     = 0,
  TdesCipher,
  Arc4Cipher,
  TwoFishCipher,
  BlowfishCipher,
  SkipjackCipher,

  LastCipherType
} SYMM_CIPHER_TYPE;

/** Bit-map definitions for the Symmetric Cipher capabilities.
  Cipher Type is provided for informational purposes.
  The bits within the CHAIN_MASK field indicate the operational modes supported
  for the cipher.

  @{
**/

#define CHAIN_MASK_SYMM_CAP         0x0000FFFFU   ///< Supported Chaining Modes.
#define CIPHER_MASK_SYMM_CAP        0xFFFF0000U   ///< Symmetric Cipher Type Mask.
#define CIPHER_SHIFT_SYMM_CAP       16            ///< Number of bits to shift

#define BITMAP_CIPHER_SYMM_CAP(x)   ((UINT32)(0x00010000U << x))
#define BITMAP_CHAIN_SYMM_CAP(x)    ((UINT32)(0x00000001U << x))

#define AES_CIPHER_SYMM_CAP         BITMAP_CIPHER_SYMM_CAP(AesCipher)       ///< AES Cipher
#define TDES_CIPHER_SYMM_CAP        BITMAP_CIPHER_SYMM_CAP(TdesCipher)      ///< TDES Cipher
#define ARC4_CIPHER_SYMM_CAP        BITMAP_CIPHER_SYMM_CAP(Arc4Cipher)      ///< ARC4 Cipher
#define TWOFISH_CIPHER_SYMM_CAP     BITMAP_CIPHER_SYMM_CAP(TwoFishCipher)   ///< TwoFish Cipher
#define BLOWFISH_CIPHER_SYMM_CAP    BITMAP_CIPHER_SYMM_CAP(BlowfishCipher)  ///< Blowfish Cipher
#define SKIPJACK_CIPHER_SYMM_CAP    BITMAP_CIPHER_SYMM_CAP(SkipjackCipher)  ///< SkipJack Cipher

#define ECB_CHAIN_SYMM_CAP          BITMAP_CHAIN_SYMM_CAP(EcbMode)    ///< Electronic Code Book Mode.
#define CBC_CHAIN_SYMM_CAP          BITMAP_CHAIN_SYMM_CAP(CbcMode)    ///< Cipher Block Chaining Mode.
#define CTR_CHAIN_SYMM_CAP          BITMAP_CHAIN_SYMM_CAP(CtrMode)    ///< Counter Mode.
#define PCBC_CHAIN_SYMM_CAP         BITMAP_CHAIN_SYMM_CAP(PcbcMode)   ///< Propagating Cipher Block Chaining Mode.
#define CFB_CHAIN_SYMM_CAP          BITMAP_CHAIN_SYMM_CAP(CfbMode)    ///< Cipher Feedback Mode.
#define OFB_CHAIN_SYMM_CAP          BITMAP_CHAIN_SYMM_CAP(OfbMode)    ///< Output Feedback Mode.

/// @}

#pragma pack(push, 8)

/** Context established for all operations by this library.

  @param  HashCtx           Pointer to the context structure used by Hashing
                            functions and initialized by a call to HashInit().
  @param  SymmetricCtx      Pointer to the context structure used by the Symmetric Cipher
                            functions and initialized by a call to CipherInit().
  @param  AsymmetricCtx     Pointer to the context structure used by the Cipher
                            functions and initialized by a call to CipherInit().
  @param  Supported         A single CryptoMechanism value indicating every
                            CryptoMechanism supported by this library.  This is
                            logically equivalent to an OR of the individual
                            CryptoMechanisms.  This value need only be initialized
                            once, at startup.
  @param  Symmetric         A bitmapped value identifying the Symmetric cipher
                            properties supported by the library instance.
  @param  Characteristics   A structure specifying the currently selected
                            CryptoMechanism's Hash, Key, and Signature sizes.
**/
typedef struct AbtCryptoContext {
  void                 *HashCtx;
  void                 *SymmetricCtx;
  void                 *AsymmetricCtx;
  UINT32                Supported;
  UINT32                Symmetric;
  ABT_CRYPTO_DATA       Characteristics;
} ABT_CRYPTO_CONTEXT;

#pragma pack(pop)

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
EFI_STATUS
EFIAPI
AbtRandomSeed (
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
EFI_STATUS
EFIAPI
AbtRandomBytes (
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
EFI_STATUS
EFIAPI
AbtHashInit (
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
EFI_STATUS
EFIAPI
AbtHashUpdate (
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
EFI_STATUS
EFIAPI
AbtHashFinal (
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
EFI_STATUS
EFIAPI
AbtHashAll (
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
EFI_STATUS
EFIAPI
AbtAsymmetricInit (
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
EFI_STATUS
EFIAPI
AbtAsymmetricSetKey (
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
EFI_STATUS
EFIAPI
AbtAsymmetricEncrypt (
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
EFI_STATUS
EFIAPI
AbtAsymmetricDecrypt (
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
EFI_STATUS
EFIAPI
AbtAsymmetricFinal (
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
EFI_STATUS
EFIAPI
AbtSymmetricInit (
  ABT_CRYPTO_CONTEXT *Context,
  UINT8 const *Key,
  UINTN KeySize
  );

/**  Performs Symmetric Key Encryption on a data buffer of a specified size.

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
EFI_STATUS
EFIAPI
AbtSymmetricEncrypt (
  ABT_CRYPTO_CONTEXT *Context,
  CHAIN_MODE Mode,
  const UINT8 *Input,
  UINTN InputSize,
  UINT8 *Output,
  ...
  );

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
EFI_STATUS
EFIAPI
AbtSymmetricDecrypt (
  ABT_CRYPTO_CONTEXT *Context,
  CHAIN_MODE Mode,
  const UINT8 *Input,
  UINTN InputSize,
  UINT8 *Output,
  ...
  );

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
EFI_STATUS
EFIAPI
AbtSymmetricFinal (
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
EFI_STATUS
EFIAPI
AbtVerifySignature (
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
EFI_STATUS
EFIAPI
AbtCryptoInit (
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
EFI_STATUS
EFIAPI
AbtCryptoFinal (
  ABT_CRYPTO_CONTEXT *Context
  );

#ifdef __cplusplus
}
#endif

#endif  // ABT_CRYPTO_LIB_H_
