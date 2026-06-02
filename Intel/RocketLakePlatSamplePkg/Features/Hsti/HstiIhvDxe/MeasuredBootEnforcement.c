/** @file
  This file contains the tests for the MeasuredBootEnforcement BIT

@copyright
  INTEL CONFIDENTIAL
  Copyright 2015 - 2020 Intel Corporation.

  The source code contained or described herein and all documents related to the
  source code ("Material") are owned by Intel Corporation or its suppliers or
  licensors. Title to the Material remains with Intel Corporation or its suppliers
  and licensors. The Material may contain trade secrets and proprietary and
  confidential information of Intel Corporation and its suppliers and licensors,
  and is protected by worldwide copyright and trade secret laws and treaty
  provisions. No part of the Material may be used, copied, reproduced, modified,
  published, uploaded, posted, transmitted, distributed, or disclosed in any way
  without Intel's prior express written permission.

  No license under any patent, copyright, trade secret or other intellectual
  property right is granted to or conferred upon you by disclosure or delivery
  of the Materials, either expressly, by implication, inducement, estoppel or
  otherwise. Any license under such intellectual property rights must be
  express and approved by Intel in writing.

  Unless otherwise agreed by Intel in writing, you may not remove or alter
  this notice or any other notice embedded in Materials by Intel or
  Intel's suppliers or licensors in any way.

  This file contains an 'Intel Peripheral Driver' and is uniquely identified as
  "Intel Reference Module" and is licensed for Intel CPUs and chipsets under
  the terms of your license agreement with Intel or your vendor. This file may
  be modified by the user, subject to additional terms of the license agreement.

@par Specification
**/

#include "HstiIhvDxe.h"
#include <Register/FlashRegs.h>

#define PCR_7_SELECTION_MASK 0x80

TPM2B_AUTH             mNewPlatformAuth;

/**
  Check if buffer is all zero.

  @param[in] Buffer      Buffer to be checked.
  @param[in] BufferSize  Size of buffer to be checked.

  @retval TRUE  Buffer is all zero.
  @retval FALSE Buffer is not all zero.
**/
BOOLEAN
IsZeroBufferLocal (
  IN VOID  *Buffer,
  IN UINTN BufferSize
  )
{
  UINT8 *BufferData;
  UINTN Index;

  BufferData = Buffer;
  for (Index = 0; Index < BufferSize; Index++) {
    if (BufferData[Index] != 0) {
      return FALSE;
    }
  }
  return TRUE;
}

/**
  Return the Hash Algorithm Authorization size

  @param[in] PcrHash  PCR Hash Digest value

  @return HashSize    Return Hash Digest Authorization Size found in the Active PCR
  @return SHA512      Return default Hash Authorization size
**/
UINT16
GetPcrHashSize (
  IN UINT16 Hash
  )
{
  UINT16 HashSize;

  switch (Hash) {
    case TPM_ALG_SHA1:
      HashSize = SHA1_DIGEST_SIZE;
      DEBUG ((DEBUG_INFO, "       Algorithm size = SHA1\n"));
      break;
    case TPM_ALG_SHA256:
      HashSize = SHA256_DIGEST_SIZE;
      DEBUG ((DEBUG_INFO, "       Algorithm size = SHA256\n"));
      break;
    case TPM_ALG_SHA384:
      HashSize = SHA384_DIGEST_SIZE;
      DEBUG ((DEBUG_INFO, "       Algorithm size = SHA384\n"));
      break;
    case TPM_ALG_SHA512:
      HashSize = SHA512_DIGEST_SIZE;
      DEBUG ((DEBUG_INFO, "       Algorithm size = SHA512\n"));
      break;
    case TPM_ALG_SM3_256:
      HashSize = SM3_256_DIGEST_SIZE;
      DEBUG ((DEBUG_INFO, "       Algorithm size = SM3_256\n"));
      break;
    default:
      HashSize = MAX_NEW_AUTHORIZATION_SIZE;
      DEBUG ((DEBUG_INFO, "       Algorithm not supported by BIOS for this Pcr\n"));
      DEBUG ((DEBUG_INFO, "       Hash Algorithm set to default Authorization Size (SHA512)\n"));
  }

  return HashSize;
}

/**
   Return the TCG Registry Hash Algorithm mapped to a TPM algorithm ID.

   @param[in] Hash     TPMI_ALG_HASH value from hash field in TPMS_PCR_SELECTION Structure

   @return TCG Registry Hash Algorithm ID mapped to the Hash value.
**/
UINT32
TpmPcrBankHashAlgoRegistryMapping (
  TPMI_ALG_HASH Hash
                                  )
{
  UINT32 MappedTpmAlg = 0;

  switch (Hash) {
  case TPM_ALG_SHA1:
    MappedTpmAlg = HASH_ALG_SHA1;
    break;
  case TPM_ALG_SHA256:
    MappedTpmAlg = HASH_ALG_SHA256;
    break;
  case TPM_ALG_SHA384:
    MappedTpmAlg = HASH_ALG_SHA384;
    break;
  case TPM_ALG_SHA512:
    MappedTpmAlg = HASH_ALG_SHA512;
    break;
  case TPM_ALG_SM3_256:
    MappedTpmAlg = HASH_ALG_SM3_256;
    break;
  default:
    MappedTpmAlg = 0;
    break;
  }

  return MappedTpmAlg;
}

/**
   TPM 2.0 PCR 7 Initialization test case

   This function will read the set of supported and active PCRs and return whether
   these PCRs have been initialized.

   @param[out] Pcr7Initialized  Pointer to the boolean variable to store the test result

   @retval EFI_SUCCESS     Test case was execution steps completed and output result is valid.
   @retval other           Some error occurs during test case execution.
**/
EFI_STATUS
CheckPcr7Initialization (
  BOOLEAN                           *Pcr7Initialized
  )
{
  EFI_STATUS                        Status;
  TPML_PCR_SELECTION                Pcrs;
  TPML_PCR_SELECTION                PcrSelectionIn;
  UINT32                            PcrUpdateCounter;
  TPML_PCR_SELECTION                PcrSelectionOut;
  TPML_DIGEST                       PcrValues;

  EFI_TCG2_EVENT_ALGORITHM_BITMAP   TpmHashAlgorithmBitmap;
  TPMI_ALG_HASH                     CurrentPcrBankHash;

  UINT32                            Index;
  UINT32                            ActivePcrBanks;
  UINT32                            HashAlg;
  BOOLEAN                           CurrentPcrBankInitialized;

  CurrentPcrBankInitialized = TRUE;
  ZeroMem (&PcrSelectionIn, sizeof (PcrSelectionIn));
  ZeroMem (&PcrUpdateCounter, sizeof (UINT32));
  ZeroMem (&PcrSelectionOut, sizeof (PcrSelectionOut));
  ZeroMem (&PcrValues, sizeof (PcrValues));
  ZeroMem (&Pcrs, sizeof (TPML_PCR_SELECTION));

  //
  // Read TPM capabilities
  //
  Status = Tpm2GetCapabilityPcrs (&Pcrs);

  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Unable to read TPM capabilities\n"));
    return EFI_DEVICE_ERROR;
  }

  DEBUG ((DEBUG_ERROR, "TPM supported PCR count = 0x%x\n", Pcrs.count));

  //
  // Get Active Pcrs
  //
  Status = Tpm2GetCapabilitySupportedAndActivePcrs (&TpmHashAlgorithmBitmap, &ActivePcrBanks);

  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Unable to read TPM capabilities and active PCRs\n"));
    return EFI_DEVICE_ERROR;
  }

  //
  // Select from Active PCRs
  //
  for (Index = 0; Index < Pcrs.count; Index++) {
    CurrentPcrBankHash = Pcrs.pcrSelections[Index].hash;
    HashAlg = TpmPcrBankHashAlgoRegistryMapping (CurrentPcrBankHash);

    //
    // Skip inactive PCRs
    //
    if ((HashAlg & ActivePcrBanks) == 0) {
      continue;
    }

    //
    // Select PCR 7 from current active bank
    //
    PcrSelectionIn.pcrSelections[PcrSelectionIn.count].hash = Pcrs.pcrSelections[Index].hash;
    PcrSelectionIn.pcrSelections[PcrSelectionIn.count].sizeofSelect = PCR_SELECT_MAX;
    PcrSelectionIn.pcrSelections[PcrSelectionIn.count].pcrSelect[0] = PCR_7_SELECTION_MASK;
    PcrSelectionIn.pcrSelections[PcrSelectionIn.count].pcrSelect[1] = 0x00;
    PcrSelectionIn.pcrSelections[PcrSelectionIn.count].pcrSelect[2] = 0x00;
    PcrSelectionIn.count++;
  }

  //
  // Read PCRs
  //
  Status = Tpm2PcrRead (&PcrSelectionIn, &PcrUpdateCounter, &PcrSelectionOut, &PcrValues);

  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Unable to read PCRs\n"));
    return EFI_DEVICE_ERROR;
  }

  //
  // Parse through read PCRs
  //
  for (Index = 0; Index < PcrSelectionOut.count; Index++) {
    CurrentPcrBankHash = PcrSelectionOut.pcrSelections[Index].hash;
    HashAlg = TpmPcrBankHashAlgoRegistryMapping (CurrentPcrBankHash);

    //
    // Skip inactive PCRs
    //
    if ((HashAlg & ActivePcrBanks) == 0) {
      continue;
    }

    CurrentPcrBankInitialized = !IsZeroBufferLocal (PcrValues.digests[Index].buffer, PcrValues.digests[Index].size);

    if (CurrentPcrBankInitialized == FALSE) {
      DEBUG ((DEBUG_INFO, "        PcrRead from PcrSelectionOut.pcrSelections[%d].hash = 0x%x\n is not initialized!", Index, CurrentPcrBankHash));
      break;
    }
  }

  *Pcr7Initialized = CurrentPcrBankInitialized;
  return EFI_SUCCESS;
}

/**
   TPM 2.0 Hierarchy Change Auth *negative* test case

   This function will attempt to change the Platform Authentication using NULL auth.

   @param[out] HierarchyChangeSuccess Pointer to the boolean variable to store the test result

   @retval EFI_SUCCESS     Test case was execution steps completed and output result is valid.
   @retval other           Some error occurs during test case execution.
**/
EFI_STATUS
CheckTpm2HierarchyChangeAuth (
  BOOLEAN *HierarchyChangeSuccess
  )
{
  EFI_STATUS                        Status;
  UINT32                            Index;
  TPML_PCR_SELECTION                Pcrs;
  TPMS_AUTH_COMMAND                 LocalAuthSession;
  UINT16                            AuthSize;

  AuthSize = MAX_NEW_AUTHORIZATION_SIZE;
  ZeroMem (&Pcrs, sizeof (TPML_PCR_SELECTION));
  Status = Tpm2GetCapabilityPcrs (&Pcrs);

  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Unable to read TPM capabilities\n"));
    return Status;
  }

  for (Index = 0; Index < Pcrs.count; Index++) {
    AuthSize = GetPcrHashSize (Pcrs.pcrSelections[Index].hash);
  }

  ZeroMem (mNewPlatformAuth.buffer, AuthSize);
  ZeroMem (&LocalAuthSession, sizeof (LocalAuthSession));
  LocalAuthSession.sessionHandle = TPM_RS_PW;
  LocalAuthSession.hmac.size = AuthSize;
  CopyMem (LocalAuthSession.hmac.buffer, mNewPlatformAuth.buffer, AuthSize);

  //
  // Negative Test (Expected Status: Device Error)
  //
  Status = Tpm2HierarchyChangeAuth (TPM_RH_PLATFORM, NULL, &mNewPlatformAuth);
  DEBUG ((DEBUG_INFO, "        Tpm2HierarchyChangeAuth with NULL auth Result: - %r\n", Status));

  if (EFI_ERROR (Status)) {
    *HierarchyChangeSuccess = FALSE;
  } else {
    *HierarchyChangeSuccess = TRUE;
  }

  return EFI_SUCCESS;
}

/**
   TPM 2.0 Event Log test case

   This function will attempt to retrieve the TPM event log from the Tcg2Protocol and return its location

   @param[out] EventLogLocation Pointer to the event log

   @retval EFI_SUCCESS     Test case was execution steps completed and output result is valid.
   @retval other           Some error occurs during test case execution.
**/
EFI_STATUS
CheckTpmEventLog (
  EFI_PHYSICAL_ADDRESS *EventLogLocation
  )
{

  EFI_STATUS                        Status;
  EFI_TCG2_PROTOCOL                 *Tcg2Protocol = NULL;
  EFI_PHYSICAL_ADDRESS              EventLogLastEntry;
  BOOLEAN                           EventLogTruncated;
  UINT32                            ActivePcrBanks;

  Status = gBS->LocateProtocol (
                  &gEfiTcg2ProtocolGuid,
                  NULL,
                  (VOID **)&Tcg2Protocol
                  );

  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Unable to locate TCG2 Protocol!\n"));
    return Status;
  }

  Status = Tcg2Protocol->GetActivePcrBanks (Tcg2Protocol, &ActivePcrBanks);

  if(!EFI_ERROR ( Status )) {
    //
    // If only SHA1 then follow TCG 1.2 event log format
    //
    if(ActivePcrBanks == EFI_TCG2_BOOT_HASH_ALG_SHA1) {
      Status = Tcg2Protocol->GetEventLog (
                               Tcg2Protocol,
                               EFI_TCG2_EVENT_LOG_FORMAT_TCG_1_2,
                               EventLogLocation,
                               &EventLogLastEntry,
                               &EventLogTruncated
                               );

    } else if (ActivePcrBanks != 0) {
      //
      // All other SHA's follows TCG 2 event log format
      //
      Status = Tcg2Protocol->GetEventLog (
                               Tcg2Protocol,
                               EFI_TCG2_EVENT_LOG_FORMAT_TCG_2,
                               EventLogLocation,
                               &EventLogLastEntry,
                               &EventLogTruncated
                               );
    }

    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "Failed to retrieve TCG2 event log!\n"));
      return Status;
    }
  }

  DEBUG ((DEBUG_INFO, "        EventLogLocation - EventLogLocation - %x\n", *EventLogLocation));
  return EFI_SUCCESS;
}

/**
  Run tests for MeasuredBootEnforcement bit
**/
VOID
CheckMeasuredBootEnforcement (
  VOID
  )
{
  EFI_STATUS                        Status;
  BOOLEAN                           Result;
  BOOLEAN                           TpmPresent;
  BOOLEAN                           Pcr7Initialized;
  BOOLEAN                           HierarchyChangeSuccess;
  UINT32                            TpmVerFtifFtLocMask;
  UINT8                             ValueAtTpmBaseAddress;
  EFI_PHYSICAL_ADDRESS              EventLogLocation;

  ValueAtTpmBaseAddress = *(UINT8 *) (UINTN) TPM_BASE_ADDRESS;

  if ((mFeatureImplemented[0] & HSTI_BYTE0_MEASURED_BOOT_ENFORCEMENT) == 0) {
    return;
  }

  //
  // TPM Presence
  //
  Result     = TRUE;
  TpmPresent = TRUE;
  Status     = EFI_SUCCESS;

  DEBUG ((DEBUG_INFO, "      Chipset supports FW TPM or dTPM Test\n"));
  DEBUG ((DEBUG_INFO, "        If chipset supports FW TPM it must be enabled or the platform must have a dTPM\n"));

  TpmVerFtifFtLocMask =  MmioRead32 (TXT_PUBLIC_BASE + 0x800) & TPM_VER_FTIF_FT_LOC_MASK;
  DEBUG ((DEBUG_INFO, "        TPM Location configured (expected values: dTPM = 0x5 or fTPM = 0x7) = 0x%x\n", (TpmVerFtifFtLocMask >> 16)));
  DEBUG ((DEBUG_INFO, "        Value at TPM Base Address (0x%x) = 0x%x\n", TPM_BASE_ADDRESS, ValueAtTpmBaseAddress));

  if ((((TpmVerFtifFtLocMask & DTPM_LOC) != DTPM_LOC) &&
      ((TpmVerFtifFtLocMask & FTPM_LOC) != FTPM_LOC)) ||
       (ValueAtTpmBaseAddress == 0xFF)) {

    DEBUG ((DEBUG_INFO, "        Unexpected Status: FW TPM not configured or no dTPM present on system\n"));

    BuildAndAppendHstiStatusString (
      HSTI_BYTE0_MEASURED_BOOT_ENFORCEMENT_UNEXP_STATUS_CODE_1,
      HSTI_MEASURED_BOOT_CONFIGURATION,
      HSTI_BYTE0_MEASURED_BOOT_ENFORCEMENT_UNEXP_STATUS_STRING_1
      );

    Result = FALSE;
    TpmPresent = FALSE;
  }

  //
  // PCR 7 Initialization
  //
  DEBUG ((DEBUG_INFO, "      PCR[7] Initialization Check Test\n"));
  Pcr7Initialized = FALSE;

  if (TpmPresent == TRUE) {
    Status = CheckPcr7Initialization (&Pcr7Initialized);
  }

  if ((TpmPresent == FALSE)      ||
      (Pcr7Initialized == FALSE) ||
      EFI_ERROR (Status)) {
    DEBUG ((DEBUG_INFO, "        Unexpected Status: Pcr[7] is not initialized and it is Active\n"));

    BuildAndAppendHstiStatusString (
      HSTI_BYTE0_MEASURED_BOOT_ENFORCEMENT_UNEXP_STATUS_CODE_2,
      HSTI_MEASURED_BOOT_CONFIGURATION,
      HSTI_BYTE0_MEASURED_BOOT_ENFORCEMENT_UNEXP_STATUS_STRING_2
      );

    Result = FALSE;
  }

  //
  // TPM Event Log
  //
  DEBUG ((DEBUG_INFO, "      Event log published Test\n"));
  EventLogLocation = (EFI_PHYSICAL_ADDRESS) NULL;

  if (TpmPresent == TRUE) {
    Status = CheckTpmEventLog (&EventLogLocation);
  }

  if ((TpmPresent == FALSE)                             ||
      (EventLogLocation == (EFI_PHYSICAL_ADDRESS) NULL) ||
      EFI_ERROR (Status)) {
    DEBUG ((DEBUG_INFO, "        Unexpected Status: Event log is not published and must be\n"));

    BuildAndAppendHstiStatusString (
      HSTI_BYTE0_MEASURED_BOOT_ENFORCEMENT_UNEXP_STATUS_CODE_3,
      HSTI_MEASURED_BOOT_CONFIGURATION,
      HSTI_BYTE0_MEASURED_BOOT_ENFORCEMENT_UNEXP_STATUS_STRING_3
      );

    Result = FALSE;
  }

  //
  // TPM Platform Auth Value
  //
  DEBUG ((DEBUG_INFO, "      Platform Auth Value All Zero Test\n"));
  HierarchyChangeSuccess = TRUE;

  if (TpmPresent == TRUE) {
    Status = CheckTpm2HierarchyChangeAuth (&HierarchyChangeSuccess);
  }

  if ((TpmPresent == FALSE)            ||
      (HierarchyChangeSuccess == TRUE) ||
      EFI_ERROR (Status)) {

    DEBUG ((DEBUG_INFO, "        Unexpected Status: Platform Auth Value is Zero\n"));

    BuildAndAppendHstiStatusString (
      HSTI_BYTE0_MEASURED_BOOT_ENFORCEMENT_UNEXP_STATUS_CODE_4,
      HSTI_MEASURED_BOOT_CONFIGURATION,
      HSTI_BYTE0_MEASURED_BOOT_ENFORCEMENT_UNEXP_STATUS_STRING_4
      );

    Result = FALSE;
  }

  //
  // ALL PASS
  //
  if (Result) {

    Status = HstiLibSetFeaturesVerified (
               PLATFORM_SECURITY_ROLE_PLATFORM_REFERENCE,
               NULL,
               0,
               HSTI_BYTE0_MEASURED_BOOT_ENFORCEMENT
               );

    CheckStatusForHstiLibSet (Status);
  }

  return;
}
