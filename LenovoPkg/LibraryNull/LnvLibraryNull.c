//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                          All Rights Reserved.                           **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************

/** @file
  Null instances for LENOVO library class.

  Every library class need instance, this is the basic and make sure that
  those components depended on LENOVO library can build and work, when this
  library is used, those components depended on LENOVO will follow it original
  logic rather than logic customized for LENOVO.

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

#include <Uefi/UefiBaseType.h>
#include <Token.h>

/** @{ **/
/** Null library just need declaration and needn't the actual structure. **/
typedef VOID HTTP_BOOT_FORM_CALLBACK_INFO ;
/** Null library just need declaration and needn't the actual structure. **/
typedef VOID HTTP_BOOT_PRIVATE_DATA ;
/** Null library just need declaration and needn't the actual structure. **/
typedef VOID EFI_CAPSULE_HEADER ;
/** @} **/

#if !(LnvHttpBootLib_SUPPORT == 1)
/**
  When save new boot option for HTTP Boot, the routine will be invoked, it
  will invoke HttpBootAddBootOption routine when implement the interface.

  @param[in] HttpCallBackInfo Information for the callback, when you add new
                Boot Option for HTTP, the information will be filled.

  @retval FALSE the interface is not be implemented, it will follow the
            original logic rather than customized logic for LENOVO.
  @retval TRUE the interface is implemented. it will follow customized logic
            for LENOVO.
**/
BOOLEAN
LnvAddHttpBootOption (
    IN  HTTP_BOOT_FORM_CALLBACK_INFO    *HttpCallBackInfo
)
{
    return FALSE ;
}

/**
  When create new form for HTTP Boot, it will be invoked, it will record
  private data and those will be used for create boot option for HTTP.

  @param[in] HttpPrivateData Pointer to the location in which the private data
                for HTTP will be placed.
**/
VOID
LnvRecordHttpPrivData (
    IN  HTTP_BOOT_PRIVATE_DATA  *HttpPrivateData
)
{}
#endif

#if !(LnvCapsuleUpdateLib_SUPPORT == 1)
/**
  Refer AmiIsFwUpdateCapsule, it will check if the capsule is in support
  list for LENOVO.

  The caller should verify the input and the routine always trust the input.

  @retval TRUE if the capsule is in support list.
  @retval FALSE otherwise
**/
BOOLEAN LnvIsFwUpdateCapsule (
    IN EFI_CAPSULE_HEADER *Capsule
)
{
    return FALSE ;
}

/**
  Check if the specific GUID for device can be found in the list

  @param[in] DevGuid The GUID waiting for checking in the list.

  @retval FALSE when empty function or can't found the specific GUID.
  @retval TRUE  when the specific GUID is found in the list.
**/
BOOLEAN
LnvDevListFound (
    IN  EFI_GUID    *DevGuid
)
{
    return FALSE ;
}

/**
  Check if it is need to freeze the device.
**/
BOOLEAN
LnvDevToFreeze (
    IN  EFI_GUID    *DevGuid
)
{
    return FALSE ;
}

/**
  Return the next device GUID in the device list. if the input is NULL_GUID,
  then first GUID will be return. you must use the GUID returned by the
  routine.

  @param[in, out] NextDevGuid Pointer to the location in which the next device
                    GUID will be stored.

  @retval EFI_SUCCESS the function execute successfully and found the GUID.
  @retval EFI_OUT_OF_RESOURCES the function have not been implement or out of
            device list.
**/
EFI_STATUS
LnvNextDevInList (
    IN OUT  EFI_GUID    *NextDevGuid
)
{
    return EFI_OUT_OF_RESOURCES ;
}

/**
  Indicate whether it is present for system firmware.

  Recovery fail beep is only for system firmware in current design from
  LENOVO. other firmware like EC, TPM haven't defined the behavior.

  The interface for below scenario:
  1. No system firmware in capsule, this interface should return FALSE and
  skip report RECOVERY_FAILED.
  2. Detect system firmware in capsule, this interface should return TRUE,
  and @b Recovery @e routine should check and return correspondingly.

  Use sample logical as @b FindFwCapsuleHob @e routine to implement the
  interface.

  The routine is designed for DxeIpl, please don't use it in other place.

  @retval TRUE Detect BIOS capsule.
  @retval FALSE No detect BIOS capsule or no HOB.
**/
BOOLEAN
BiosCapsuleDetected (
    VOID
)
{
    return TRUE ; // compatible with the CRB behavior
}
#endif

#if !(FmpDevLockLib_SUPPORT == 1)
/**
  Freeze the device firmware.

  The device is sensitive and should freeze it to forbid anyone to program it.

  It is need to freeze the device when S3 resume, and it is necessary to use
  the BootScript to do it.

  In some case, such as manufactory and capsule should skip the function to
  make the device can be programmed to fix defects.

  The function should print debug message to make the developer know it
  when debug.

  @todo The developer should porting the routine according to the project,
  the developer should run command in the function and save the BootScript
  to make BootScriptExecutor execute it when S3 resume.

  @param[in] DevTypeGuid Pointer to the GUID which identify the type of the
                device.
**/
VOID
FreezeDevice (
    IN EFI_GUID *DevTypeGuid
)
{}
#endif

#if !(LnvDevFwUpdHookLib_SUPPORT == 1)
/**
  Some function that related with specific device should be invoked
  before SetImage
**/
VOID
LnvDevFwUpdBeforeSetImage (
    IN EFI_GUID *DevTypeGuid
)
{}

/**
  Some function that related with specific device should be invoked
  after SetImage
**/
VOID
LnvDevFwUpdAfterSetImage (
    IN EFI_GUID *DevTypeGuid
)
{}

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
{}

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
{}
#endif
