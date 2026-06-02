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
  Implement Password Operation Matrix.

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

#include <PasswordOperPrivilege.h>

///
/// The table is used during WMI, it used to tell the caller about the
/// privilege.
///
/// Follow the request from <b>2.5 Relationship of SVP, SMP and POP</b>
///
/// Version 'D003-Lenovo Desktop Password Specification 2.1_draft_20210204'
///
PER_PASS_OPER_PRIVILEGE WmiPassOperArray[] = {
    {4, 4, {G_CONF_Y, C_G_SETS_Y, C_S_SETS_1_Y, C_S_SETS_2_Y,     C_ACL_P_Y, S_SVP_N, C_SVP_Y, S_SMP_Y,     C_SMP_N, S_POP_Y, C_POP_Y} } ,
    {4, 0, {G_CONF_Y, C_G_SETS_N, C_S_SETS_1_N, C_S_SETS_2_N,     C_ACL_P_N, S_SVP_N, C_SVP_N, S_SMP_ACL_2, C_SMP_N, S_POP_N, C_POP_N} } ,
    {6, 4, {G_CONF_Y, C_G_SETS_Y, C_S_SETS_1_Y, C_S_SETS_2_Y,     C_ACL_P_Y, S_SVP_N, C_SVP_Y, S_SMP_N,     C_SMP_Y, S_POP_Y, C_POP_Y} } ,
    {6, 2, {G_CONF_Y, C_G_SETS_Y, C_S_SETS_1_N, C_S_SETS_2_ACL_1, C_ACL_P_N, S_SVP_N, C_SVP_N, S_SMP_N,     C_SMP_Y, S_POP_N, C_POP_Y} } ,
    {6, 0, {G_CONF_Y, C_G_SETS_N, C_S_SETS_1_N, C_S_SETS_2_N,     C_ACL_P_N, S_SVP_N, C_SVP_N, S_SMP_N,     C_SMP_N, S_POP_N, C_POP_N} } ,
    {2, 2, {G_CONF_Y, C_G_SETS_Y, C_S_SETS_1_N, C_S_SETS_2_ACL_1, C_ACL_P_N, S_SVP_N, C_SVP_N, S_SMP_N,     C_SMP_Y, S_POP_N, C_POP_Y} } ,
    {2, 0, {G_CONF_Y, C_G_SETS_N, C_S_SETS_1_N, C_S_SETS_2_N,     C_ACL_P_N, S_SVP_N, C_SVP_N, S_SMP_N,     C_SMP_N, S_POP_N, C_POP_N} } ,
    {0, 0, {G_CONF_Y, C_G_SETS_Y, C_S_SETS_1_N, C_S_SETS_2_N,     C_ACL_P_N, S_SVP_N, C_SVP_N, S_SMP_ACL_2, C_SMP_N, S_POP_N, C_POP_N} } ,
} ;
UINT8 WmiPassOperArraySize = sizeof(WmiPassOperArray) / sizeof(WmiPassOperArray[0]) ;
