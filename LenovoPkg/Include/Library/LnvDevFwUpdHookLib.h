//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**   Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************

/** @file
  Interfaces for LENOVO firmware update hook.

  @copyright
  Copyright(c) 1985-2019 American Megatrends Software(KunShan) Co.,Ltd.

  The terminology AMI(KunShan) mean American Megatrends Software(KunShan) Co.,Ltd.
  It will be used in following copyright statement.

  <em>
  The source code contained or described herein and all documents related to
  the source code ("Material") are owned by AMI(KunShan) or its suppliers or
  licensors. Title to the Material remains with AMI(KunShan) or its suppliers
  and licensors. The Material may contain trade secrets and proprietary and
  confidential information of AMI(KunShan) and its suppliers and licensors,
  and is protected by worldwide copyright and trade secret laws and treaty
  provisions. No part of the Material may be used, copied, reproduced, modified,
  published, uploaded, posted, transmitted, distributed, or disclosed in any way
  without AMI(KunShan)'s prior express written permission.

  No license under any patent, copyright, trade secret or other intellectual
  property right is granted to or conferred upon you by disclosure or delivery
  of the Materials, either expressly, by implication, inducement, estoppel or
  otherwise. Any license under such intellectual property rights must be
  express and approved by AMI(KunShan) in writing.

  Unless otherwise agreed by AMI(KunShan) in writing, you may not remove or
  alter this notice or any other notice embedded in Materials by AMI(KunShan)
  or AMI(KunShan)'s suppliers or licensors in any way.
  </em>

**/

#ifndef __LNV_DEV_FW_UPD_HOOK_LIB__
#define __LNV_DEV_FW_UPD_HOOK_LIB__

/**
  Some function that related with specific device should be invoked
  before SetImage

  @param[in] DevTypeGuid Pointer to GUID
  @param[in, out] VendorCode Pointer to pointer to the location in which the
                    VendorCode is stored.
**/
VOID
LnvDevFwUpdBeforeSetImage (
    IN      EFI_GUID    *DevTypeGuid ,
    IN OUT  VOID        **VendorCode
    ) ;

/**
  Some function that related with specific device should be invoked
  after SetImage

  @param[in] DevTypeGuid Pointer to GUID
  @param[in] VendorCode Pointer to pointer to the location in which the
                VendorCode is stored.
**/
VOID
LnvDevFwUpdAfterSetImage (
    IN  EFI_GUID    *DevTypeGuid ,
    IN  VOID        *VendorCode
    ) ;

/**
  The version from the variable may be out of data, the routine cover the
  case.

  It is optional that porting this routine but you may encounter the
  limitation that version is out of data.

  The routine will not return, so it is suggestion that add debug message
  in the routine.

  @param[in] DevName Pointer the location at which the device name is be
                placed.
  @param[out] DevFwInfo Pointer the location at which the firmware version
                should be placed.
**/
VOID
LnvOverrideDevVer (
    IN  EFI_GUID    *DevName,
    OUT UINT32      *DevFwVersion
    ) ;

/**
  The lowest supported version may not be expected by customer, so this allow
  project to override it.

  It is optional that porting this routine but you will found the lowest
  supported version may not meet your request.

  The routine will not return, so it is suggestion that add debug message
  in the routine.

  @param[in] DevName Pointer the location at which the device name is be
                placed.
  @param[out] DevFwInfo Pointer the location at which the lowest support
                version should be placed.
**/
VOID
LnvOverrideLowestSupportedVer (
    IN  EFI_GUID    *DevName,
    OUT UINT32      *DevLowestSupportedVer
    ) ;
#endif // __LNV_DEV_FW_UPD_HOOK_LIB__
