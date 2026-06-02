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
  Instances corresponding to LnvDevicePathLib.
  Refer the corresponding header for more details.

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

  @par Reference Specification:
  NONE
**/

#include <Uefi/UefiBaseType.h>
#include <Protocol/DevicePath.h>
#include <Library/DevicePathLib.h>
#include <Library/DebugLib.h>
#include <Token.h>

/**
  Check the device path for boot is Nonempty URI device path.

  LENOVO have special request for HTTP, they want only list HTTP related
  options. the routine is for this requirement.

  @param[in] BootDevicePath Pointer to the location in which the device path
                            for boot will be stored.
  @retval TRUE  Return this if the device path for boot is nonempty URI device
                path.
  @retval FALSE Return this it in other case.
**/
BOOLEAN
IsNonemptyUriDevicePath (
    IN  EFI_DEVICE_PATH_PROTOCOL    *BootDevicePath
)
{
    EFI_DEVICE_PATH_PROTOCOL    *TempDevicePath = NULL ;
    UINT16                      TempDevicePathLen ;

    if ( !BootDevicePath  || EFI_ERROR(IsDevicePathValid(BootDevicePath,0)) )
        return FALSE ;

    for ( TempDevicePath=BootDevicePath ; !IsDevicePathEndType(TempDevicePath) ;
            TempDevicePath = NextDevicePathNode(TempDevicePath) )
    {
        if( (TempDevicePath->Type == MESSAGING_DEVICE_PATH) &&
                (TempDevicePath->SubType == MSG_URI_DP) )
        {
            TempDevicePathLen = TempDevicePath->Length[1] ;
            TempDevicePathLen = (TempDevicePathLen << 8) + TempDevicePath->Length[0] ;
            if ( TempDevicePathLen > 0x4 )
            {
                LEM_DEBUG (( DEBUG_VERBOSE ,
                        "[LDPL] This device path is nonempty URI device path\n" )) ;
                return TRUE ;
            }
        }
    }
    return FALSE ;
}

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
