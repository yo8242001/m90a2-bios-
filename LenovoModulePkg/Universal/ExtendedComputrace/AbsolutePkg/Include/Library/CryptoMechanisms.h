/** @file
  Definitions of the Cryptographic Mechanisms structure and bits.

  Copyright (c) 2017-2019 Absolute Software Corporation. All rights reserved.
  Reproduction or transmission in whole or in part, in any form or by any means,
  electronic, mechanical or otherwise, is prohibited without the prior written
  consent of the copyright owner.
**/
#ifndef   ABT_CRYPTO_MECHANISMS_H
#define   ABT_CRYPTO_MECHANISMS_H

#pragma pack(push, 8)

/// Cryptographic Mechanisms Record.
typedef union unCRYPTO_MECH {
  struct stFIELD {
    UINT32      Mechanisms:24;  /// Supported Mechanisms.
    UINT32      Group     :8;   /// Mechanism Group, [0..0xFE].
  } field;
  UINT32        Record;         /// Group + Mechanisms as a single entity.
} ABT_CRYPTO_MECHANISM;

/** CryptoMechanism characteristics - for AbtCryptoLib.
**/
typedef struct stAbtCryptoDataEx {
  ABT_CRYPTO_MECHANISM  Mechanism;
  UINT16                SignatureSize;  ///< Size in bits.
  UINT16                KeySize;        ///< Size in bits.
  UINT16                HashSize;       ///< Size in bits.
} ABT_CRYPTO_DATA;

#pragma pack(pop)

#define SIZE_IN_BITS_TO_BYTES(x) ((x + 7) >> 3)

// Group 0 Mechanisms
#define   ABT_00_ABTGCM_RSA2048_ABT         0x00000001U
#define   ABT_00_SHA256_RSA2048_PKCS1_15    0x00000002U
#define   ABT_00_SHA256_RSA2048_PKCS1_21    0x00000004U
#define   ABT_00_SHA256_RSA2048_OAEP        0x00000008U
#define   ABT_00_SHA256_RSA2048_OAEP_PSS    0x00000010U

#ifdef __cplusplus
extern "C" {
#endif

// Pointer to the attributes of the currently selected CryptoMechanism.
extern  ABT_CRYPTO_DATA   *mAbtCryptoAttributes;

#ifdef __cplusplus
}
#endif
#endif  // ABT_CRYPTO_MECHANISMS_H
