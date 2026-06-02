//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#ifndef __AmtAsfMsgLib__H__
#define __AmtAsfMsgLib__H__
#ifdef __cplusplus
extern "C"
{
#endif

#include <IndustryStandardAsf.h>
#include <IntelAsfExtensions.h>
#include <AsfMsgs.h>
#include <MeState.h>
#include <Library/BaseMemoryLib.h>
#include <Pi/PiBootMode.h>
#include <Ppi/HeciPpi.h>
#include <CoreBiosMsg.h>
#include <Library/UefiBootServicesTableLib.h>

extern  ASF_FRAMEWORK_MESSAGE mAsfFrameworkMessage[];
extern  UINTN                 AsfFrameworkMessageSize;

EFI_STATUS
PeiSendPostPacket (
  IN  ASF_FRAMEWORK_MESSAGE_TYPE            MessageType
  );

EFI_STATUS
DxeSendPostPacket (
  IN  ASF_FRAMEWORK_MESSAGE_TYPE      MessageType
  );

EFI_STATUS
PeiSendAsfMsg (
  IN  ASF_MESSAGE                          *AsfMessage
  );

EFI_STATUS
DxeSendAsfMsg (
  IN  ASF_MESSAGE                          *AsfMessage
  );

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
