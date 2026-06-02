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
  Define the interface for cummunicating between FMP driver and system
  firmware.

  @copyright
  Copyright(c) 2019 American Megatrends Software(KunShan) Co.,Ltd.

  The AMI(KunShan) is the acronym of American Megatrends Software(KunShan)
  Co.,Ltd. It will be used in following copyright statement.

  The source code contained or described herein and all documents related to
  the source code ("Material") are owned by AMI(KunShan) or its suppliers or
  licensors. Title to the Material remains with AMI(KunShan) or its suppliers
  and licensors. The Material may contain trade secrets and proprietary and
  confidential information of AMI(KunShan) and its suppliers and licensors,
  and is protected by worldwide copyright and trade secret laws and treaty
  provisions. No part of the Material may be used, copied, reproduced,
  modified, published, uploaded, posted, transmitted, distributed, or disclosed
  in any way without AMI(KunShan)'s prior express written permission.

  No license under any patent, copyright, trade secret or other intellectual
  property right is granted to or conferred upon you by disclosure or delivery
  of the Materials, either expressly, by implication, inducement, estoppel or
  otherwise. Any license under such intellectual property rights must be
  express and approved by AMI(KunShan) in writing.

  Unless otherwise agreed by AMI(KunShan) in writing, you may not remove or alter
  this notice or any other notice embedded in Materials by AMI(KunShan) or
  AMI(KunShan)'s suppliers or licensors in any way.

  This file contains a ManufactureLib function declaration and is licensed
  as such under the terms of your license agreement with AMI(KunShan) or your
  vendor.

  This file may be modified by the user, subject to the additional terms of the
  license agreement.

**/

///
/// When the value is returned, it mean that the system power is good, the FMP
/// driver can assume that the system is good for firmware operating.
///
#define EC_FMP_SYSTEM_POWER_GOOD    1

///
/// When the value is returned, it mean that the system power is bad, the FMP
/// driver should think the system is not good and abort following action.
///
#define EC_FMP_SYSTEM_POWER_BAD     0

///
/// When the value is returned, it mean that the system thermal is good, the
/// FMP driver can assume that the system is good for firmware
/// operating.
///
#define EC_FMP_SYSTEM_THERMAL_GOOD  1

///
/// When the value is returned, it mean that the system thermal is bad, the FMP
/// driver should think the system is not good and abort following action.
///
#define EC_FMP_SYSTEM_THERMAL_BAD   0

///
/// When the value is returned, it mean that the system environment is good,
/// the FMP driver can assume that the system is good for firmware operating.
///
#define EC_FMP_SYSTEM_ENVIRONMENT_GOOD      1

///
/// When the value is returned, it mean that the system environment is bad,
/// the FMP driver should think the system is not good and abort following
/// action.
///
#define EC_FMP_SYSTEM_ENVIRONMENT_BAD       0

///
/// When the value is returned, the FMP driver can skip the lowest supported
/// checks and do execute continuously.
/// In some case, the user may want to flash to very very early version.
/// The user may be manufacturer, and only the old version is good for them.
/// The user may be the vendor, and it need compare the old version to debug
/// issue.
///
#define EC_FMP_NO_CHECK_LOWEST_SUPPORTED_VERSION    0

///
/// When the value is returned, the FMP driver need check the lowest supported
/// version and abort the following action.
/// The old firmware always have some problems and is vulnerable, it is
/// necessary to check the lowest supported version to avoid some problems.
///
#define EC_FMP_CHECK_LOWEST_SUPPORTED_VERSION       1

///
/// When the value is returned, the FMP driver need unlock the FMP device.
/// When in capsule and manufacture process, the FMP device need always can be
/// programed, the value indicate it.
///
#define EC_FMP_UNLOCK_FMP_DEVICE            0

/**
  Include platform information, for example, the system power state, system
  thermal status, system environment status, lowest supported version check,
  lock FMP device.
  The variable 'LemFmpPlatInfo' will fill with the structure, it is
  unidirectional, the system firmware will create it with boot access
  attribute, it is unlock and the application in shell environment can change
  it or create it during boot time.
**/
typedef struct _LEM_FMP_PLATFORM_INFO {
    ///
    /// System Power State, it should be either EC_FMP_SYSTEM_POWER_GOOD or
    /// EC_FMP_SYSTEM_POWER_BAD.
    ///
    UINT32  SystemPowerState            : 1 ; ///< Use bit 0 to indicate it.

    ///
    /// System Thermal State, it should be either EC_FMP_SYSTEM_THERMAL_GOOD or
    /// EC_FMP_SYSTEM_THERMAL_BAD.
    ///
    UINT32  SystemThermalState          : 1 ; ///< Use bit 1 to indicate it.

    ///
    /// System Environment State, it should be either
    /// EC_FMP_SYSTEM_ENVIRONMENT_GOOD or EC_FMP_SYSTEM_ENVIRONMENT_BAD.
    ///
    UINT32  SystemEnvState              : 1 ; ///< Use bit 2 to indicate it.

    ///
    /// Lowest Supported Version Check, it should be either
    /// EC_FMP_NO_CHECK_LOWEST_SUPPORTED_VERSION or
    /// EC_FMP_CHECK_LOWEST_SUPPORTED_VERSION.
    ///
    UINT32  LowestSupportedVersionCheck : 1 ; ///< Use bit 3 to indicate it.

    ///
    /// Lock FMP device, it should always be EC_FMP_UNLOCK_FMP_DEVICE.
    ///
    UINT32  LockFmpDevice               : 1 ; ///< Use bit 4 to indicate it.

    ///
    /// Reserved field in the structure will be used in the future.
    ///
    UINT32  Reserved                    : 27 ; ///< bits 5:31 are reserved.
} LEM_FMP_PLATFORM_INFO ;

/**
  Prepare the platform information.

  The routine create platform information variable which will be used by FMP
  driver. the routine must run and create the variable because it is important
  for FMP driver. the routine only run when the boot mode is capsule update.

  Use global variable gRT.

  If you are updating the EC through FMP driver, any change about the variable
  will result the operation fail.

  The routine will run during DXE phase, i think the system won't have the big
  change from this point to the updated point.

  Characteristic : 0xF(Debug,PerformanceMeasurement,ReportStatusCode,PostCode)

  @param[in] DevTypeGuid The GUID for specific device.
**/
VOID
PrepareFmpPlatInfo (
    IN EFI_GUID     *DevTypeGuid
    ) ;
