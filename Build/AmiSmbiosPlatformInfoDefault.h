//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiSmbiosPlatformInfoDefaultSample.h
    This file will depend on AMI smbios module to define the default
    mDefaultSmbiosPlatformInfo table for SmbiosPlatformInfo driver used
    in PlatformSamplePkg.
**/

#ifndef _AMI_SMBIOS_PLATFORM_INFO_DEFAULT_H_
#define _AMI_SMBIOS_PLATFORM_INFO_DEFAULT_H_

SMBIOS_PLATFORM_INFO mDefaultSmbiosPlatformInfo[] = {
  { NULL,                                          NULL,                                           SIZEOF_SMBIOS_STRINGS(00), FALSE, 1 }, // SMBIOS Type 0  - BiosVendor
  { NULL,                                          NULL,                                           SIZEOF_SMBIOS_STRINGS(01), FALSE, 1 }, // SMBIOS Type 1  - SystemManufacturer
  { NULL,                                          NULL,                                           SIZEOF_SMBIOS_STRINGS(02), FALSE, 1 }, // SMBIOS Type 2  - BaseBoardManufacturer
  { NULL,                                          NULL,                                           SIZEOF_SMBIOS_STRINGS(03), FALSE, 1 }, // SMBIOS Type 3  - ChassisManufacturer
  { (VOID*)(&mDefaultBootInfo),                    NULL,                                           0,                         FALSE, 1 }, // SMBIOS Type 32 - BootInfoStatus
  { (VOID*)(&mDefaultBiosLangInfo),                (VOID*)(&mDefaultBiosLangStrings[0]),           SIZEOF_SMBIOS_STRINGS(13), FALSE, 1 }, // SMBIOS Type 13 - BiosLanguagesInfo
  { NULL,                                          NULL,                                           SIZEOF_SMBIOS_STRINGS(12), FALSE, 1 }, // SMBIOS Type 12 - SystemOptionString
  { (VOID*)(&mDefaultPortConnectorsInfo),          (VOID*)(&mDefaultPortConnectorsStrings),        SIZEOF_SMBIOS_STRINGS(8),  FALSE, 1 }, // SMBIOS Type 8  - PortConnectors
  { (VOID*)(&mDefaultOemType136),                  NULL,                                           0,                         FALSE, 1 }, // SMBIOS Type 136 - OemType136
  { NULL,                                          NULL,                                           SIZEOF_SMBIOS_STRINGS(22), FALSE, 1 }, // SMBIOS Type 22 - PortableBattery
  { NULL,                                          NULL,                                           SIZEOF_SMBIOS_STRINGS(27), FALSE, 1 }, // SMBIOS Type 27 - CoolingDevice
  { NULL,                                          NULL,                                           SIZEOF_SMBIOS_STRINGS(39), FALSE, 1 }, // SMBIOS Type 39 - SystemPowerSupply
  { NULL,                                          NULL,                                           SIZEOF_SMBIOS_STRINGS(41), FALSE, 1 }, // SMBIOS Type 41 - OnBoardDeviceExtended
  { NULL,                                          NULL,                                           SIZEOF_SMBIOS_STRINGS(9),  FALSE, 1 }  // SMBIOS Type 9  - SystemSlot
};
#endif //_AMI_SMBIOS_PLATFORM_INFO_DEFAULT_H_
