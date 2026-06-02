//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************

/** @file
  Map the project device name GUID to the device type GUID. every project may
  have the different project device name GUID but the device type GUID may be
  same.

**/

#ifndef __DEV_MAP_TYPE_ID__
#define __DEV_MAP_TYPE_ID__

/**
  project EC name GUID
**/
#ifndef PROJ_EC_DEVICE_NAME
#define PROJ_EC_DEVICE_NAME NULL_GUID
#endif

/**
  project TPM name GUID
**/
#ifndef PROJ_TPM_DEVICE_NAME
#define PROJ_TPM_DEVICE_NAME NULL_GUID
#endif

/**
  EC device type GUID, defined by LENOVO
**/
#define EC_DEVICE_TYPE \
    {0xFEEC6121, 0x32D6, 0x4922, 0xB9, 0x64, 0x5A, 0xD8, 0xA8, 0xDD, 0x63, 0xEA}

/**
  TPM device type GUID, defined by LENOVO
**/
//EIP573175 [USI][Lenovo-AIO][M90a2] Add WFU-TPM FW function. >>*
//GUID must match FMP driver
#define TPM_DEVICE_TYPE \
    {0x0EB9BDA9, 0x3010, 0x493A, 0xA6, 0xA8, 0xB5, 0xE8, 0x0E, 0xDD, 0xF8, 0x70}
//    {0x97A94CF0, 0xD0B9, 0x4838, 0x95, 0xE0, 0x1E, 0x18, 0xF6, 0xB1, 0x81, 0x69}
//EIP573175 [USI][Lenovo-AIO][M90a2] Add WFU-TPM FW function. <<*

/**
  NULL GUID
**/
#define NULL_GUID \
    {0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}

/**
  Map the project device name to device type.

  If unmatch or NULL, do not map and return the original pointer.

  @return EFI_GUID Return the original pointer if unmatch GUID, otherwise
    return the mapped GUID pointer.
**/
EFI_GUID*
MapTypeId (
    EFI_GUID *DeviceName
    ) ;
#endif // __DEV_MAP_TYPE_ID__
