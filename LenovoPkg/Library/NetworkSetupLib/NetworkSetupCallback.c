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
  Instances for the network setup callback functions.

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

#include <Library/DebugLib.h>
#include <Setup.h>
#include <Guid/NetworkStackSetup.h>
#include <Token.h>
#include <AmiDxeLib.h>

/**
  It is inactive and will only be invoked when you change 'HTTPs Support'
  setup item.

  It will invoke the GetCallbackParameters function to get the parameters.

  @param[in] HiiHandle Is is used to get HII data.
  @param[in] Class     Specify the page.
  @param[in] SubClass  Specify the subpage.
  @param[in] Key       The identifier of 'HTTPs Support', it is unique.

  @return Always return EFI_SUCCESS, debug it through the debug.
**/
EFI_STATUS
NetworkHttpsBootCallback (
    IN  EFI_HII_HANDLE  HiiHandle ,
    IN  UINT16          Class ,
    IN  UINT16          SubClass ,
    IN  UINT16          Key
)
{
    CALLBACK_PARAMETERS    *Callback = NULL ;
    EFI_STATUS             Status ;
    NETWORK_STACK          Variable ;
    UINTN                  VariableSize = sizeof(NETWORK_STACK) ;
    EFI_GUID               NetworkGuid = NETWORK_STACK_GUID ;

    Callback = GetCallbackParameters() ;
    if ( Callback->Action != EFI_BROWSER_ACTION_CHANGED )
        return EFI_SUCCESS ;

    LEM_DEBUG (( DEBUG_VERBOSE ,
                "Changed the 'HTTPs Support', running it's callback\n" )) ;

    Status = HiiLibGetBrowserData ( &VariableSize , &Variable , &NetworkGuid ,
                L"NetworkStackVar" ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "Get 'NetworkStackVar' %r\n" , Status )) ;
    if ( EFI_ERROR(Status) ) return EFI_SUCCESS ;

    // Synchronize the 'HTTPs Support', the IPV4 and IPV6 will be same with
    // the item. the IPV4 and IPV6 always be same.
    Variable.Ipv6Http = Variable.Ipv4Http = Callback->Value->u8 ;
    LEM_DEBUG (( DEBUG_VERBOSE , "Current IPV4=%d, IPV6=%d\n" ,
                Variable.Ipv4Http , Variable.Ipv6Http )) ;

    Status = HiiLibSetBrowserData ( VariableSize , &Variable , &NetworkGuid ,
                L"NetworkStackVar" ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "Set 'NetworkStackVar' %r\n" , Status )) ;

    return EFI_SUCCESS ;
}
