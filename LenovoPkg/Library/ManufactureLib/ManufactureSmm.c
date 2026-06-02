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
  Provide the function that check the manufacture in the file.
  Those function only used in POST phase and can't be used in runtime.

  @copyright
  Copyright(c) 2019 American Megatrends Software(KunShan) Co.,Ltd.

  The AMI(KunShan) is the acronym of American Megatrends Software(KunShan) Co.,Ltd.
  It will be used in following copyright statement.

  The source code contained or described herein and all documents related to the
  source code ("Material") are owned by AMI(KunShan) or its suppliers or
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

  Unless otherwise agreed by AMI(KunShan) in writing, you may not remove or alter
  this notice or any other notice embedded in Materials by AMI(KunShan) or
  AMI(KunShan)'s suppliers or licensors in any way.

  This file contains a ManufactureLib function declaration and is licensed 
  as such under the terms of your license agreement with AMI(KunShan) or your vendor.
  This file may be modified by the user, subject to the additional terms of the
  license agreement.

**/

#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/SmmServicesTableLib.h>
#include <Protocol/RomHoleReplacementProtocol.h>

/**
  Check the manufacture status.
  It is instance used during runtime phase.
  It use the global variable gSmst, the function should be used during
  runtime phase.

  @return BOOLEAN  TRUE if manufacture process is over, FALSE if manufacture
                   process is running.
**/
BOOLEAN
CheckMfgDone (
    VOID
)
{
    EFI_STATUS                      Status ;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL ;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting ;

    Status = gSmst->SmmLocateProtocol ( &gRomHoleReplacementSmmProtocolGuid ,
                                    NULL ,
                                    &gRomHoleReplacementProtocol ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_WARN , "Locate RomHoleReplacement fail with %r, return FALSE to assume the manufacture process is done.\n" , Status )) ;
        return FALSE ;
    }
    Status = gRomHoleReplacementProtocol->GetSysManuSetting (
                                                    &SysManuSetting ) ;
    if ( !EFI_ERROR(Status) )
    {
        if ( SysManuSetting.MFGDone ) return TRUE ;
    }

    LEM_DEBUG (( DEBUG_WARN ,
            "Get system manufacture setting fail or manufacture done field of the system manufacture setting is not set, the return is %r, the manufacture done is %d\n" ,
            Status , SysManuSetting.MFGDone )) ;
    return FALSE ;
}

/**
  Mtp /checkss:bit:BitNum
  It is instance used during POST phase.
  It use the global variable gBS, the function should be used in POST phase.
  
  @param IN UINT8 BitNum
                    0 ~ 31
  
  @return BOOLEAN  TRUE if bit set,
                   FALSE if bit not set (default).
**/
BOOLEAN
MtpCheckssBit (
    IN UINT8 BitNum
)
{
    EFI_STATUS                      Status ;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL ;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting ;
    UINT32                          dSysManuSetting = 0;
    
    
    if(BitNum >= 32)    //max bit number of SYSTEM_MANUFACTURER_SETTING
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  Error !!! out of SYSTEM_MANUFACTURER_SETTING \n" )) ;
        return FALSE;
    }
    
    Status = gSmst->SmmLocateProtocol ( &gRomHoleReplacementSmmProtocolGuid , NULL ,
                                    &gRomHoleReplacementProtocol ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_WARN , "Locate RomHoleReplacement fail with %r, return FALSE as default \n" , Status )) ;
        return FALSE ;
    }
    Status = gRomHoleReplacementProtocol->GetSysManuSetting (
                                                    &SysManuSetting ) ;
    if ( !EFI_ERROR(Status) )
    {
        dSysManuSetting = *((UINT32 *)(&SysManuSetting));
        return (BOOLEAN)((dSysManuSetting >> BitNum) & BIT0) ;
    }

    LEM_DEBUG (( DEBUG_WARN ,
            "Get system manufacture setting fail, the return is %r \n" ,
            Status )) ;
    return FALSE ;
}
