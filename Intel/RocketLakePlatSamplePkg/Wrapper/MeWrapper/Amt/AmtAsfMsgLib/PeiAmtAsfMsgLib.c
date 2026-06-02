//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file PeiAmtAsfMsgLib.c
    Library for sending Asf message in Pei phase

**/

#include <Library/PeiServicesLib.h>
#include <Library/AmtAsfMsgLib.h>

/**
  Send ASF Message through HECI.

  @param[in] AsfMessage           Pointer to ASF message

  @retval EFI_SUCCESS             Boot options copied
  @retval EFI_INVALID_PARAMETER   Invalid pointer
  @retval EFI_NOT_READY           No controller
**/

EFI_STATUS
PeiSendAsfMsg (
  IN  ASF_MESSAGE                          *AsfMessage
  )
{
  EFI_STATUS                  Status;
  HECI_PPI                    *Heci;
  UINT32                      HeciLength;
  HECI_ASF_PUSH_PROGRESS_CODE HeciAsfPushProgressCode;
  UINT32                      MeStatus;
  UINT32                      MeMode;

  Status = PeiServicesLocatePpi (
             &gHeciPpiGuid,
             0,
             NULL,
             (VOID **) &Heci
             );

  if (EFI_ERROR (Status)) {
    return Status;
  }

  Status = Heci->GetMeStatus (&MeStatus);
  if (EFI_ERROR (Status)) {
    return Status;
  }

  ///
  /// Get ME Operation Mode
  ///
  Status = Heci->GetMeMode (&MeMode);
  if (EFI_ERROR (Status)) {
    return Status;
  }

  ///
  /// Only send ASF Push Progress code when ME is ready and ME is in normal mode.  Ignore FW Init Status.
  ///
  if (ME_STATUS_ME_STATE_ONLY (MeStatus) == ME_READY && MeMode == ME_MODE_NORMAL) {
    ZeroMem ((VOID *) &HeciAsfPushProgressCode, sizeof (HECI_ASF_PUSH_PROGRESS_CODE));
    HeciAsfPushProgressCode.Command   = ASF_MESSAGE_COMMAND_MESSAGE;
    HeciAsfPushProgressCode.ByteCount = ASF_MESSAGE_BYTE_COUNT_MAP (HECI_ASF_PUSH_PROGRESS_CODE);
    HeciLength                        = sizeof (HECI_ASF_PUSH_PROGRESS_CODE);
    CopyMem ((VOID *) &(HeciAsfPushProgressCode.AsfMessage), (VOID *) AsfMessage, sizeof (ASF_MESSAGE));

    Status = Heci->SendMsg (
                     HECI1_DEVICE,
                     (UINT32 *) &HeciAsfPushProgressCode,
                     HeciLength,
                     BIOS_ASF_HOST_ADDR,
                     HECI_ASF_MESSAGE_ADDR
                     );
  }

  return Status;
}

/**
  Sends a POST packet across ASF

  @param[in] MessageType          POST Status Code

  @retval EFI_DEVICE_ERROR        No message found
  @retval EFI_SUCCESS             Boot options copied
  @retval EFI_INVALID_PARAMETER   Invalid pointer
  @retval EFI_NOT_READY           No controller
**/
EFI_STATUS
PeiSendPostPacket (
  IN  ASF_FRAMEWORK_MESSAGE_TYPE      MessageType
  )
{
  EFI_STATUS  Status;
  UINTN       Index;

  Status = EFI_DEVICE_ERROR;
  ///
  /// Find the message to send across the wire
  ///
  for (Index = 0; Index < AsfFrameworkMessageSize / sizeof (ASF_FRAMEWORK_MESSAGE); Index++) {
    if (mAsfFrameworkMessage[Index].MessageType == MessageType) {
      Status = PeiSendAsfMsg (&mAsfFrameworkMessage[Index].Message);
      break;
    }
  }

  return Status;
}
