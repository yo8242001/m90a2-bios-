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
  Instances for store, restore, save the platform information for use.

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

  Unless otherwise agreed by AMI(KunShan) in writing, you may not remove or
  alter this notice or any other notice embedded in Materials by AMI(KunShan)
  or AMI(KunShan)'s suppliers or licensors in any way.

  This file contains a ManufactureLib function declaration and is licensed as
  such under the terms of your license agreement with AMI(KunShan) or your
  vendor.

  This file may be modified by the user, subject to the additional terms of the
  license agreement.

**/

#include <Protocol/FirmwareManagement.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <DevPlatformInfoLib.h>
#include <Token.h>

/**
  Save the device firmware information, those information will store in the
  non-volatile RAM.

  @param[in] ImageDesc Pointer to the location in which the image information is placed.

  @return EFI_STATUS SetVariable will return the status when error occurred.
**/
EFI_STATUS
SaveFirmwareInfo (
    IN EFI_GUID                         *DevGuid ,
    IN EFI_FIRMWARE_IMAGE_DESCRIPTOR    *ImageDesc
)
{
    EFI_STATUS              Status ;
    FMP_ESRE_FIRMWARE_INFO  FirmwareInfo ;

    FirmwareInfo.FirmwareVersion = ImageDesc->Version ;
    FirmwareInfo.LowestSupportedVersion = ImageDesc->LowestSupportedImageVersion ;

    Status = gRT->SetVariable (
                    L"DevEsreFwInfo" ,
                    DevGuid ,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS ,
                    sizeof (FMP_ESRE_FIRMWARE_INFO) ,
                    &FirmwareInfo
                    ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "Set 'DevEsreFwInfo' variable %r\n" , Status )) ;
    if ( EFI_ERROR(Status) ) return Status ;

    return EFI_SUCCESS ;
}

/**
  Load the device firmware information, will load from non-volatile RAM.
  The caller should provide the buffer and it is mandatory.

  @param[out] FwInfo Pointer to the location in which save the image.

  @return EFI_STATUS GetVariable will return the status when error occurred.
**/
EFI_STATUS
LoadFirmwareInfo (
    IN  EFI_GUID                *DevFwNameGuid ,
    OUT FMP_ESRE_FIRMWARE_INFO  *FwInfo
)
{
    EFI_STATUS              Status ;
    UINTN                   FwInfoSize = sizeof (FMP_ESRE_FIRMWARE_INFO) ;

    Status = gRT->GetVariable (
                    L"DevEsreFwInfo" ,
                    DevFwNameGuid ,
                    NULL ,
                    &FwInfoSize ,
                    FwInfo
                    ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "Get 'DevEsreFwInfo' variable %r\n" , Status )) ;
    if ( EFI_ERROR(Status) ) return Status ;

    return EFI_SUCCESS ;
}

/**
  Store the firmware information.
  It is used to keep the firmware information when program flash chip.
**/
VOID
StoreFirmwareInfo (
    IN  EFI_GUID    *DevGuid
)
{
    // The valid instance can be found in corresponding SMM library
}

/**
  Restore the firmware information.
  It is used to keep the firmware information when program flash chip.
**/
VOID
RestoreFirmwareInfo (
    IN  EFI_GUID    *DevGuid
)
{
    // The valid instance can be found in corresponding SMM library
}

/**
  Lock the firmware information to avoid modifying it.
  It is optional function and no one invoke it temporarily.
**/
VOID
LockFirmwareInfo (
    IN  EFI_GUID    *DevGuid
)
{
    // empty function and no one invoke it temporarily
}
