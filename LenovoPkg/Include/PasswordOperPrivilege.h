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
  Define the structure for the password operation privilege.

  The file is for <b>Lenovo Desktop Password Specification Revision 2.1</b>.

  It is the LENOVO essential feature.

  It will be referred by many component, for example SETUP, POST, WMI, SR, etc.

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

#ifndef __PASSWORD_OPER_PRIVILEGE_H__
#define __PASSWORD_OPER_PRIVILEGE_H__

///
/// The GUID is used to specify the PASS_OPERATION_PRIVILEGE buffer.
///
#define PASS_OPER_PRIVILEGE_GUID \
    {0xdc6fb12a, 0x4e52, 0x4829, 0x9f, 0xa6, 0x6c, 0x4, 0x8e, 0x2d, 0x97, 0x2d}

///
/// The structure come from section 2.5 Relationship of SVP, SMP and POP.
/// It is used to control privilege for specific password. The SETUP and WMI
/// will only refer the structure.
///
typedef struct _PASS_OPERATION_PRIVILEGE {
    ///
    /// The field is only used by WMI, Can list WMI items if the field is G_CONF_Y.
    ///
    UINT8 GetCurrConfig ;

    ///
    /// You can access the general settings if the field is C_G_SETS_Y.
    ///
    UINT8 ChgGeneralSettings ;

    ///
    /// You can access the security settings 1 if the field is C_S_SETS_Y.
    ///
    UINT8 ChgSecuritySettings1 ;

    ///
    /// You can access the security settings 2 if the field is TRUE.
    ///
    UINT8 ChgSecuritySettings2 ;

    ///
    /// You can change the ACL policy if the field is TRUE.
    ///
    UINT8 ChgAclPolicy ;

    ///
    /// You can set SVP if the field is TRUE.
    ///
    UINT8 SetSvp ;

    ///
    /// You can change SVP if the field is TRUE.
    ///
    UINT8 ChgSvp ;

    ///
    /// You can set SMP if the field is TRUE.
    ///
    UINT8 SetSmp ;

    ///
    /// You can change SMP if the field is TRUE.
    ///
    UINT8 ChgSmp ;

    ///
    /// You can set POP if the field is TRUE.
    ///
    UINT8 SetPop ;

    ///
    /// You can change POP if the field is TRUE.
    ///
    UINT8 ChgPop ;
} PASS_OPERATION_PRIVILEGE ;

///
/// The specific user within specific stored password will get
/// the specific operation privilege.
///
typedef struct _PER_PASS_OPER_PRIVILEGE {
    ///
    /// The status about the stored password in the system, it may SVP,
    /// SVP+SMP, SMP, NO.
    ///
    /// BIT01 -- SMP
    /// BIT02 -- SVP
    ///
    UINT8                       StoredPswSts ;
    ///
    /// The level for the user, it may be SVP, SMP, NO.
    ///
    UINT8                       UserInputPsw ;
    ///
    /// The password operation privilege
    ///
    PASS_OPERATION_PRIVILEGE    PswOperPrivilege ;
} PER_PASS_OPER_PRIVILEGE ;

#ifndef VFRCOMPILE
///
/// Current setup have been split into 3 group, general group, security group,
/// and critical group, one question in setup can be in only one group.<br>
/// The structure define the group
///
typedef enum _LNV_GROUP_SETS {
    ReservedGroup   = 0 ,
    GeneralGroup    = 1 ,
    SecurityGroup1   = 2 ,
    SecurityGroup2   = 3 ,
    AclPolicyGroup  = 4 ,
    MaxGroup        = 5 ///< Current only support 4 groups, may be added in the future.
} LNV_GROUP_SETS ;
#endif

#ifndef VFRCOMPILE
///
/// Current operations about password have been split into 2 group , change & set 
/// and each kind of operation include three kinds of password , SVP/SMP/POP .<br>
/// The structure define the operations about password 
///
typedef enum _LNV_PASSWORD_GROUP_SETS {
    SetSvp,
    ChangeSvp ,
    SetSmp,
    ChangeSmp,
    SetPop,
    ChangePop,
    ExtraGroup///< Current only support 6 groups, may be added in the future.
} LNV_PASSWORD_GROUP_SETS ;
#endif

///
/// Get current configuration, suffix _Y mean that can get configuration,
/// _N mean that cannot get configuration.
///
#define G_CONF_N        0
#define G_CONF_Y        1

///
/// Change general settings, suffix _Y mean that can change general settings,
/// _N mean that cannot change general settings.
///
#define C_G_SETS_N      0
#define C_G_SETS_Y      1

///
/// Change security settings 1, suffix _Y mean that can change security settings,
/// _N mean that cannot change security settings, _ACL_1 mean that depend on
/// the ACL policy.
/// ACL policy is not used in 20210204 password spec matrix . 
///
#define C_S_SETS_1_N      0
#define C_S_SETS_1_Y      1
#define C_S_SETS_1_ACL_1  2

///
/// Change critical settings, suffix _Y mean that can change critical settings,
/// _N mean that cannot change critical settings, _ACL_1 mean that depend on
/// the ACL policy.
///
#define C_S_SETS_2_N      0
#define C_S_SETS_2_Y      1
#define C_S_SETS_2_ACL_1  2

///
/// Change ACL policy, suffix _Y mean that can change ACL policy, _N mean that
/// cannot change ACL policy.
///
#define C_ACL_P_N       0
#define C_ACL_P_Y       1

///
/// Set supervisor password, suffix _Y mean that can set supervisor password,
/// _N mean that cannot set supervisor password.
///
#define S_SVP_N         0
#define S_SVP_Y         1

///
/// Change supervisor password, suffix _Y mean that can change supervisor password,
/// _N mean that cannot change supervisor password.
///
#define C_SVP_N         0
#define C_SVP_Y         1

///
/// Set system management password, suffix _Y mean that can set system management
/// password, _N mean that cannot set system management password, _ACL_2 mean
/// that depend on the ACL policy.
///
#define S_SMP_N         0
#define S_SMP_Y         1
#define S_SMP_ACL_2     2

///
/// Change system management password, suffix _Y mean that can change the
/// system management password, _N mean that cannot change the
/// system management password.
///
#define C_SMP_N         0
#define C_SMP_Y         1

///
/// Set power-on password, suffix _Y mean that can set power-on password,
/// _N mean that cannot set power-on password.
///
#define S_POP_N         0
#define S_POP_Y         1

///
/// Change power-on password, suffix _Y mean that can change power-on password,
/// _N mean that cannot change power-on password.
///
#define C_POP_N         0
#define C_POP_Y         1

#endif // __PASSWORD_OPER_PRIVILEGE_H__
