//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd. **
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
  Implement interface for cummunicating between FMP driver and system firmware.

  @copyright
  Copyright(c) 2019 American Megatrends Software(KunShan) Co.,Ltd.

  The AMI(KunShan) is the acronym of American Megatrends Software(KunShan)
  Co.,Ltd. It will be used in following copyright statement.

  The source code contained or described herein and all documents related to
  the source code ("Material") are owned by AMI(KunShan) or its suppliers or
  licensors. Title to the Material remains with AMI(KunShan) or its suppliers
  and licensors. The Material may con55tain trade secrets and proprietary and
  confidential information of AMI(KunShan) and its suppliers and licensors,
  and is protected by worldwide copyright and trade secret laws and treaty
  provisions. No part of the Material may be used, copied, reproduced,
  modified, published, uploaded, posted, transmitted, distributed, or
  disclosed in any way without AMI(KunShan)'s prior express written permission.

  No license under any patent, copyright, trade secret or other intellectual
  property right is granted to or conferred upon you by disclosure or delivery
  of the Materials, either expressly, by implication, inducement, estoppel or
  otherwise. Any license under such intellectual property rights must be
  express and approved by AMI(KunShan) in writing.

  Unless otherwise agreed by AMI(KunShan) in writing, you may not remove or'
  alter this notice or any other notice embedded in Materials by AMI(KunShan)
  or AMI(KunShan)'s suppliers or licensors in any way.

  This file contains a ManufactureLib function declaration and is licensed
  as such under the terms of your license agreement with AMI(KunShan) or your
  vendor.

  This file may be modified by the user, subject to the additional terms of the
  license agreement.

**/

#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <DevFmpPlatInfo.h>
#include <Token.h>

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
)
{
    EFI_STATUS              Status ;
    LEM_FMP_PLATFORM_INFO   FmpPlatInfo ;

    FmpPlatInfo.SystemPowerState            = EC_FMP_SYSTEM_POWER_GOOD        ;
    FmpPlatInfo.SystemThermalState          = EC_FMP_SYSTEM_THERMAL_GOOD      ;
    FmpPlatInfo.SystemEnvState              = EC_FMP_SYSTEM_ENVIRONMENT_GOOD  ;
    FmpPlatInfo.LowestSupportedVersionCheck = 
                                        EC_FMP_CHECK_LOWEST_SUPPORTED_VERSION ;
    FmpPlatInfo.LockFmpDevice               = EC_FMP_UNLOCK_FMP_DEVICE ;
    FmpPlatInfo.Reserved                    = 0 ;

    Status = gRT->SetVariable (
                    L"LemFmpPlatInfo" ,
                    DevTypeGuid ,
                    EFI_VARIABLE_BOOTSERVICE_ACCESS ,
                    sizeof (LEM_FMP_PLATFORM_INFO) ,
                    &FmpPlatInfo
                    ) ;
    LEM_DEBUG (( DEBUG_VERBOSE ,
            "[LECFWU] Set 'LemFmpPlatInfo' variable %r\n" , Status )) ;
}
