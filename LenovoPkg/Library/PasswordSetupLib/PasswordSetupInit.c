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
  Initialize the variable that control the visuable for setup item.

  The file implement the <b>Lenovo Desktop Password Specification Revision 2.1</b>.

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
  [Lenovo Desktop Password Specification, Revision 2.1](C:\Users\kerwinjiang\Desktop\SystemManageMent\Lenovo Desktop Password Specification 2.1_draft_20190523.docx)

**/

#include <Uefi.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <PasswordOperPrivilege.h>
#include <Token.h>

/**
  Initialize the variable that control the visible for setup items.

  Many setup item should be grayed or suppressed if the user have no privilege.
  The routine initialize those condition to full privilege.

  Follow LENOVO request from <b>2.5 Relationship of SVP, SMP and POP</b>
**/
VOID
InitPrivilegeVar (
    VOID
)
{
    EFI_STATUS                  Status ;
    EFI_GUID                    PassOperPrivilegeGuid = PASS_OPER_PRIVILEGE_GUID ;
    UINTN                       VariableSize = sizeof(PASS_OPERATION_PRIVILEGE) ;
    /// set default policy.
    PASS_OPERATION_PRIVILEGE    PassOperPrivilege = {G_CONF_N, C_G_SETS_Y, C_S_SETS_1_Y, C_S_SETS_2_Y, C_ACL_P_Y, S_SVP_Y, C_SVP_N, S_SMP_Y, C_SMP_N, S_POP_Y, C_POP_Y} ;

    Status = gRT->GetVariable ( L"PassOperPrivilege" ,
                    &PassOperPrivilegeGuid ,
                    NULL ,
                    &VariableSize ,
                    &PassOperPrivilege ) ;
    if ( !EFI_ERROR(Status) )
    {
        LEM_DEBUG (
            ( DEBUG_VERBOSE , "[LPSWE] 'PassOperPrivilege' have been initialized\n" )) ;
        return ;
    }

    Status = gRT->SetVariable ( L"PassOperPrivilege" ,
                    &PassOperPrivilegeGuid ,
                    EFI_VARIABLE_BOOTSERVICE_ACCESS ,
                    VariableSize ,
                    &PassOperPrivilege ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "Set 'PassOperPrivilege' %r\n" , Status )) ;
}

/**
  Initialize all components for password.

  The routine is wrapper, it will invoke the worker routine.
**/
VOID
PasswordSetupInit (
    VOID
)
{
    InitPrivilegeVar () ;
}
