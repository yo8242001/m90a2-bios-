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
  Instances for DevFwUpdHookLib.

  There are lots of device, and those device will need BIOS porting before
  flash, and the library cover those work.

  @copyright
  Copyright(c) 1985-2019 American Megatrends Software(KunShan) Co.,Ltd.

  The terminology AMI(KunShan) mean American Megatrends Software(KunShan)
  Co.,Ltd. It will be used in following copyright statement.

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

#include <Uefi/UefiBaseType.h>
#include <LnvDevFwUpdHookFuncs.h>

typedef EFI_STATUS (DEV_FW_UPD_HOOK) (EFI_GUID*, VOID**) ;
typedef EFI_STATUS (LNV_OEM_OVERRIDE_VER_HOOK)(EFI_GUID*, UINT32*);

extern DEV_FW_UPD_HOOK BEFORE_SET_IMAGE_HOOK ImageHookTermination ;
extern DEV_FW_UPD_HOOK AFTER_SET_IMAGE_HOOK ImageHookTermination ;
extern LNV_OEM_OVERRIDE_VER_HOOK LNV_OEM_OVERRIDE_DEV_VER_HOOK VerHookTermination;
extern LNV_OEM_OVERRIDE_VER_HOOK LNV_OEM_OVERRIDE_LOWEST_SUPPORTED_VER_HOOK VerHookTermination;

DEV_FW_UPD_HOOK* BeforeSetImageHook[] = { BEFORE_SET_IMAGE_HOOK NULL } ;
DEV_FW_UPD_HOOK* AfterSetImageHook[] = { AFTER_SET_IMAGE_HOOK NULL } ;
LNV_OEM_OVERRIDE_VER_HOOK* LnvOemOverrideDevVerHook[] = { LNV_OEM_OVERRIDE_DEV_VER_HOOK NULL } ;
LNV_OEM_OVERRIDE_VER_HOOK* LnvOemOverrideLowestSupportedVerHook[] = { LNV_OEM_OVERRIDE_LOWEST_SUPPORTED_VER_HOOK NULL } ;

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
)
{
    UINT16      i = 0 ;
    EFI_STATUS  Status ;

    for ( ; BeforeSetImageHook[i] != NULL ; ++i )
    {
        Status = BeforeSetImageHook[i] (DevTypeGuid, VendorCode) ;
        if ( !EFI_ERROR(Status) )
            break ;
    }

    return ;
}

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
)
{
    UINT16      i = 0 ;
    EFI_STATUS  Status ;

    for ( ; AfterSetImageHook[i] != NULL ; ++i )
    {
        Status = AfterSetImageHook[i] (DevTypeGuid, &VendorCode) ;
        if ( !EFI_ERROR(Status) )
            break ;
    }

    return ;
}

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
)
{
    UINT16      i = 0 ;
    EFI_STATUS  Status ;

    for ( ; LnvOemOverrideDevVerHook[i] != NULL ; ++i )
    {
        Status = LnvOemOverrideDevVerHook[i] (DevName, DevFwVersion) ;
        if ( !EFI_ERROR(Status) )
            break ;
    }

    return ;
}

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
)
{
    UINT16      i = 0 ;
    EFI_STATUS  Status ;

    for ( ; LnvOemOverrideLowestSupportedVerHook[i] != NULL ; ++i )
    {
        Status = LnvOemOverrideLowestSupportedVerHook[i] (DevName, DevLowestSupportedVer) ;
        if ( !EFI_ERROR(Status) )
            break ;
    }

    return ;
}
