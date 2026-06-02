//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file
  AMI Hid Device Protocol .

**/

#ifndef __AMI_HID_DEVICE_H__
#define __AMI_HID_DEVICE_H__

#include <Protocol/AmiHidService.h>
#include <Protocol/DevicePath.h>

#define AMI_HID_DEVICE_PROTOCOL_GUID \
  { \
    0x1CBFAB25, 0x2201, 0x48D4, { 0xA3, 0xEC, 0x36, 0xB2, 0xC4, 0xC4, 0x87, 0x9C } \
  }

typedef struct _AMI_HID_DEVICE_PROTOCOL AMI_HID_DEVICE_PROTOCOL;

struct _AMI_HID_DEVICE_PROTOCOL {
    EFI_HANDLE                   Handle;
    HID_DEV_TYPE_ENUM            HidDevType;
    UINT8                        ReportId;
    EFI_DEVICE_PATH_PROTOCOL     *HidDp;
    AMI_HID_SERVICE_BINDING      *AmiHidService;
};


extern EFI_GUID     gAmiHidDeviceProtocolGuid;

#endif  //  __AMI_HID_DEVICE_H__

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
