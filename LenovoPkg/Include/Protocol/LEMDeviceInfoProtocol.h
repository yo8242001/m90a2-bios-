//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
#ifndef _LEM_DEVICE_INFO_PROTOCOL_H_
#define _LEM_DEVICE_INFO_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif


//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------

#define LEM_DEVICE_INFO_PROTOCOL_GUID \
  {0x7a8bea76, 0x5024, 0x4f86, 0x86, 0x4, 0xb2, 0xf0, 0x92, 0x2b, 0xe5, 0xe2}

#pragma pack(1)

//if only one CPU FAN, count from 1
//the same rule on all Fan-s

#define LEM_CPU_FAN_1       0
#define LEM_CPU_FAN_2       1
#define LEM_SYSTEM_FAN_1    2
#define LEM_SYSTEM_FAN_2    3
#define LEM_AUX_FAN_1       4
#define LEM_AUX_FAN_2       5
#define LEM_FRONT_FAN_1     6
#define LEM_FRONT_FAN_2     7
#define LEM_REAR_FAN_1      8
#define LEM_REAR_FAN_2      9
#define LEM_ODD_FAN_1       10
#define LEM_ODD_FAN_2       11
#define LEM_DIMM_FAN_1      12
#define LEM_DIMM_FAN_2      13

#define LEM_MAX_FAN_NUM     14


typedef EFI_STATUS (EFIAPI *LEM_SET_FAN_PRINTED_STATUS)(
  IN      UINT8     FanType,
  IN OUT  BOOLEAN   Present
);

typedef EFI_STATUS (EFIAPI *LEM_GET_FAN_PRINTED_STATUS)(
  IN      UINT8     FanType,
  IN OUT  BOOLEAN   *Present
);

typedef EFI_STATUS (EFIAPI *LEM_GET_FAN_OPERATING_STATUS)(
  IN      UINT8     FanType,
  IN OUT  BOOLEAN   *Operating
);

///
typedef struct _LEM_DEVICE_INFO_PROTOCOL{
    LEM_SET_FAN_PRINTED_STATUS      SetFanPrintedStatus;
    LEM_GET_FAN_PRINTED_STATUS      GetFanPrintedStatus;
    LEM_GET_FAN_OPERATING_STATUS    GetFanOperatingStatus;
    
} LEM_DEVICE_INFO_PROTOCOL;

#pragma pack()
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gLEMDeviceInfoProtocolGuid;

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
