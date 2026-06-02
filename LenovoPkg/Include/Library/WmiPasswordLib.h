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
  Definitions for LENOVO password feature, it is only for WMI.

  The file follow the <b>Lenovo Desktop Password Specification Revision 2.1</b>.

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

/**
  Activate the library, when you active it, you should set status about
  password meanwhile.

  @param[in] UserPsw   The status about the password from user, it is used to
                       verify the privilege of the user who provide the
                       password.
  @param[in] UserSmp   The status about the password from user, it only for
                       verify if the user is the system manager rather than
                       supervisor.
  @param[in] SmpAcl1   Specify the level about access control list, if the value
                       is 0, cannot access security settings, if the value is 1,
                       can access security settings.
  @param[in] SmpAcl2   Specify the level about remote set smp, if the value is 0,
                       cannot remote set SMP but can change, if the value is 1,
                       can remotely set SMP.
**/
VOID
ActivateWmiPasswordLib (
    IN  UINTN   UserPsw ,
    IN  BOOLEAN UserSmp ,
    IN  UINT8   SmpAcl1 ,
    IN  UINT8   SmpAcl2
    ) ;

/**
  Inactive the library, all functions in the library will be invalid and you should
  use them any more before active it again.
**/
VOID
InactivateWmiPasswordLib (
    VOID
    ) ;

/**
  Check the privilege and see if it have the privilege to get configuration.
  The function will check the password by itself and the caller needn't pass
  it.

  @retval TRUE Have he privilege to get configuration.
  @retval FALSE Haven't the privilege to get configuration. 
**/
BOOLEAN
GetConfig (
    VOID
    ) ;

/**
  Check the privilege and see if it have the privilege to change
  settings in corresponding group.
  The function will check the password by itself and the caller needn't pass
  it.

  @param[in] GroupSets Specify the group for specific setting.

  @retval TRUE Have he privilege to change the configuration.
  @retval FALSE Haven't the privilege to change the configuration. 
**/
BOOLEAN
ChangeGroupSets (
    IN LNV_GROUP_SETS   GroupSets
    ) ;

/**
  Check the privilege to see if it has the privilege to do the 
  operations about password specified by corresponding group 
  including change password & set password.

  @param[in] Specific operation about password assigned by conditions .

  @retval TRUE Can take the operation to the corresponding password.
  @retval FALSE Cannot take the operation to change the password. 
**/
BOOLEAN
GetPrivilegeForPwdChange (
    IN LNV_PASSWORD_GROUP_SETS   PwdOperations
);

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
