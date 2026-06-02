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
  Instances for NetworkSetup which initialize the configuration and so on.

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
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Guid/NetworkStackSetup.h>
#include <NetworkSetup.h>
#include <Token.h>

/**
  Initialize the variable used to decide the visual attribute for 'HTTPs
  Support'.

  Use global variable gRT.
**/
VOID
NetworkSetupInit (
    VOID
)
{
    EFI_STATUS          Status ;
    NETWORK_STACK       Variable ;
    UINTN               VariableSize = sizeof(NETWORK_STACK) ;
    POST_STATIC_SETUP   StaticSetup ;
    EFI_GUID            PostStaticSetupGuid = POST_STATIC_SETUP_GUID ;
    EFI_GUID            NetworkStackSetupGuid = NETWORK_STACK_GUID ;

    Status = gRT->GetVariable ( L"NetworkStackVar" ,
                    &NetworkStackSetupGuid ,
                    NULL ,
                    &VariableSize ,
                    &Variable ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "Get 'NetworkStackVar' %r\n" , Status )) ;

    if ( EFI_ERROR(Status) )
        StaticSetup.HttpsBoot = 0 ; // Always hide HTTPs Configuration
    else if ( (Variable.Enable == 0) || (Variable.Ipv4Http == 0) ||
                (Variable.Ipv6Http == 0) )
     // StaticSetup.HttpsBoot = 0 ;       //EIP573593 [USI][Lenovo-AIO][M90a-2][Internal] Integrate CloudBootMenu module --
        StaticSetup.CustomHttpsBoot = 0 ; //EIP573593 [USI][Lenovo-AIO][M90a-2][Internal] Integrate CloudBootMenu module ++
    else
        StaticSetup.HttpsBoot = 1 ;
    LEM_DEBUG (( DEBUG_VERBOSE , "The post HttpsBoot = %d\n" ,
                StaticSetup.HttpsBoot )) ;

    VariableSize = sizeof(POST_STATIC_SETUP) ;
    Status = gRT->SetVariable ( L"PostStaticSetup" ,
                    &PostStaticSetupGuid ,
                    EFI_VARIABLE_BOOTSERVICE_ACCESS ,
                    VariableSize ,
                    &StaticSetup ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "Set 'PostStaticSetup' %r\n" , Status )) ;
}
