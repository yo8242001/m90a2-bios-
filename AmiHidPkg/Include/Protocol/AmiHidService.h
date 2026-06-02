//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file
  Hid Service Protocol .

**/

#ifndef __AMI_HID_SERVICE_H__
#define __AMI_HID_SERVICE_H__
#include <Library/BaseHidParseReportLib.h>
#include <Protocol/DevicePath.h>
#include <Protocol/AmiHidIo.h>

#define AMI_HID_SERVICE_PROTOCOL_GUID \
  { \
    0x6A2F2B53, 0x25BE, 0x48E7, {0xA2, 0x4D, 0x8B, 0x80, 0x12, 0x78, 0xAC, 0xD9 } \
  }


typedef struct _AMI_HID_SERVICE_BINDING AMI_HID_SERVICE_BINDING;

#define MAX_HID_DEVICE_IN_BINDING     10

struct _AMI_HID_SERVICE_BINDING {
    AMI_HID_IO                         *HidIo;
    HID_REPORT_LIST                    HidReportList;
    UINT8                              HidDeviceCount;
};

extern EFI_GUID     gAmiHidServiceProtocolGuid;

#endif  //  __AMI_HID_SERVICE_H__

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
