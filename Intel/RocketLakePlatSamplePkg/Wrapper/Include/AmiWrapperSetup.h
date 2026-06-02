#ifndef _AMI_WRAPPER_SETUP_H_
#define _AMI_WRAPPER_SETUP_H_

typedef struct {
  UINT8   IrmtHwNotification;
  UINT8   IrmtState;
  UINT8   LimitCpuid;
  UINT8   TpmDeviceSelection;
} AMI_WRAPPER_SETUP;

#define AMI_WRAPPER_SETUP_GUID \
 { 0xc61c31a3, 0xcb5d, 0x46dd, { 0x9f, 0xe5, 0x8a, 0x82, 0xbb, 0xc7, 0x24, 0x83 } }

#endif // _AMI_WRAPPER_SETUP_H_
