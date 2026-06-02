/** @file
    Sample driver producing an instance of the AbtCryptoProtocol which uses
    the AbtCryptoLibOpenSslEx library to implement the operations.

  Copyright (c) 2018-2019 Absolute Software Corporation. All rights reserved.<BR>
  Reproduction or transmission in whole or in part, in any form or by any means,
  electronic, mechanical or otherwise, is prohibited without the prior written
  consent of the copyright owner.
**/

#include  <Uefi.h>
#include  <Library/DebugLib.h>
#include  <Library/UefiBootServicesTableLib.h>

#include  <AbtTypes.h>
#include  <Library/AbtCryptoLib.h>
#include  <Protocol/AbtCryptoProtocol.h>

ABT_CRYPTO_PROTOCOL  Proto = {
  AbtCryptoInit,
  AbtCryptoFinal,
  AbtRandomSeed,
  AbtRandomBytes,
  AbtHashInit,
  AbtHashUpdate,
  AbtHashFinal,
  AbtHashAll,
  AbtAsymmetricInit,
  AbtAsymmetricSetKey,
  AbtAsymmetricEncrypt,
  AbtAsymmetricDecrypt,
  AbtAsymmetricFinal,
  AbtSymmetricInit,
  AbtSymmetricEncrypt,
  AbtSymmetricEncryptVA,
  AbtSymmetricDecrypt,
  AbtSymmetricDecryptVA,
  AbtSymmetricFinal,
  AbtVerifySignature
};

EFI_STATUS
EFIAPI
DriverEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
)
{
  EFI_STATUS  Status;

  // Install the protocol.
  Status = gBS->InstallMultipleProtocolInterfaces(
             &gImageHandle,
             &gAbtCryptoProtocolGuid, &Proto,
             NULL);

  return Status;
}
