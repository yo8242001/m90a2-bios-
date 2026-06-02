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
  Instances for LENOVO password feature, it only define interface for WMI.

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

#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/PasswordSmmLib.h>
#include <Token.h>

///
/// Record the status about activation, the library only can be used when it
/// is active, if not, it will have may potential issue.<br>
/// You should reset the status when no use the library to avoid the issue
/// that use it without activation.<br>
/// The variable is static and can be only used in this file.<br>
/// You should set all status about password when you activate it.
///
static BOOLEAN  gLibActivated = FALSE ;

///
/// Record the privilege about the current user who are access the computer
/// setting. the library depend on the privilege, so the variable must be 
/// initialized. the variable is static and should only be used in this
/// file.
///
static PASS_OPERATION_PRIVILEGE *gPswOperPrivilege = NULL ;

///
/// Record the level about SMP access security settings, forbid accessing
/// security settings if the value is 0. allow accessing security security
/// if the value is 1.
/// The variable should be initialized when this library is initialized.
/// Forbid accessing the security settings as default.
///
static UINT8    gSmpAcl1 = 0 ;

///
/// Record the level about remotely set SMP, forbid set SMP if the value is 0,
/// allow set SMP if the value is 1.
/// The variable should be initialized when this library is initialized.
/// Forbid set SMP as default.
/// Change or delete SMP will not affect by this variable.
///
static UINT8    gSmpAcl2 = 0 ;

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
)
{
    LEM_DEBUG (( DEBUG_VERBOSE , "[LWMIP] %a running\n" , __FUNCTION__ )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "[LWMIP] ActivateWmiPasswordLib Entry \n" )) ;
    gLibActivated = TRUE ;
    gSmpAcl1 = SmpAcl1 ;
    gSmpAcl2 = SmpAcl2 ;

    GetPswOperPrivilege ( 
            ConvertPswLevel ( UserPsw , UserSmp ) ,
            ConvertStoredPswSts () ,
            &gPswOperPrivilege ) ;
}

/**
  Inactive the library, all functions in the library will be invalid and you should
  use them any more before active it again.
**/
VOID
InactivateWmiPasswordLib (
    VOID
)
{
    gLibActivated = FALSE ;
}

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
)
{
    if ( !gLibActivated )
    {
        LEM_DEBUG (( DEBUG_WARN ,
                "Warning: [LWMIP] WmiPasswordLib haven't been activated,forbid getting configuration\n" )) ;
        return FALSE ;
    }

    if ( !gPswOperPrivilege )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "Haven't get the privilege, forbid any operation\n" )) ;
        return FALSE ;
    }

    if ( gPswOperPrivilege->GetCurrConfig == G_CONF_Y )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "The user can get the current configuration\n" )) ;
        return TRUE ;
    }
    else
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "The user haven't the privilege to get the current configuration\n" )) ;
        return FALSE ;
    }
}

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
)
{
    CHAR8   StrGroupName[10] = {0} ; // Security1 , Security2 , General all less than 10.
    BOOLEAN AllowChgCurGrp = FALSE ; // Allow change setting in specific group.

    LEM_DEBUG (( DEBUG_VERBOSE , "ChangeGroupSets Entry\n" )) ;
    CopyMem ( StrGroupName , "Default\0\0\0" , 10 ) ;
    
    if ( !gLibActivated )
    {
        LEM_DEBUG (( DEBUG_WARN ,
                "Warning: [LWMIP] WmiPasswordLib isn't activated,forbid change settings\n" )) ;
        return FALSE ;
    }

    if ( !gPswOperPrivilege )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "Haven't get the privilege, forbid any operation\n" )) ;
        return FALSE ;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "GroupSets = %x \n" , GroupSets)) ;
    
    switch ( GroupSets )
    {
    case GeneralGroup :
        CopyMem ( StrGroupName , "General\0\0\0" , 10 ) ;
        AllowChgCurGrp =
                    (gPswOperPrivilege->ChgGeneralSettings == C_G_SETS_Y) ;
        break ;
    case SecurityGroup1 :
        CopyMem ( StrGroupName , "Security1\0" , 10 ) ;
        AllowChgCurGrp =
            (gPswOperPrivilege->ChgSecuritySettings1 == C_S_SETS_1_Y) ? TRUE :
                ( (gPswOperPrivilege->ChgSecuritySettings1 == C_S_SETS_1_ACL_1)
                   && (gSmpAcl1 == 1) ) ;
        break ;
    case SecurityGroup2 :
        CopyMem ( StrGroupName , "Security2\0" , 10 ) ;
        AllowChgCurGrp =
            (gPswOperPrivilege->ChgSecuritySettings2 == C_S_SETS_2_Y) ? TRUE :
                ( (gPswOperPrivilege->ChgSecuritySettings2 == C_S_SETS_2_ACL_1)
                   && (gSmpAcl1 == 1) ) ;
        break ;
        
    case AclPolicyGroup :
        CopyMem ( StrGroupName , "AclPolicy\0" , 10 ) ;
        AllowChgCurGrp =
            (gPswOperPrivilege->ChgAclPolicy == C_ACL_P_Y) ? TRUE :
                FALSE ;
        break ;
        
    default :
        LEM_DEBUG (( DEBUG_WARN , "Warning: [LWMIP] Caller haven't provide a valid group, forbid doing anything\n" )) ;
        AllowChgCurGrp = FALSE ;
        break ;
    }

    LEM_DEBUG (( DEBUG_VERBOSE , "[LWMIP] Changing '%a' group settings is %a\n" ,
            StrGroupName , AllowChgCurGrp?"Allowed":"Forbidden" )) ;
    return AllowChgCurGrp ;
}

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
)
{
    BOOLEAN AlloModifyCurPwd    = FALSE ;  //Including change and set
    //CHAR8   PwdStrGroupName[10] = {0} ; //SVP/SMP/POP
    //CopyMem ( PwdStrGroupName , "Default\0\0\0" , 10 ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "GetPrivilege for password change Entry\n" )) ;
    
    if ( !gLibActivated )
    {
        LEM_DEBUG (( DEBUG_WARN ,
                "Warning: [LWMIP] WmiPasswordLib haven't been activated for password ,forbid change password\n" )) ;
        return FALSE ;
    }
    if ( !gPswOperPrivilege )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "Can't get the privilege for password, forbid any operation\n" )) ;
        return FALSE ;
    }
    
    switch ( PwdOperations )
    {
        case SetSvp :
            AlloModifyCurPwd =(gPswOperPrivilege->SetSvp == S_SVP_Y) ;
            LEM_DEBUG (( DEBUG_VERBOSE , "[CHL]SetSvp = %x\n" ,gPswOperPrivilege->SetSvp)) ;
            break ;
            
        case ChangeSvp :
            AlloModifyCurPwd =(gPswOperPrivilege->ChgSvp == C_SVP_Y) ;
            LEM_DEBUG (( DEBUG_VERBOSE , "[CHL]ChgSvp = %x\n" ,gPswOperPrivilege->ChgSvp)) ;
            break ;
            
        case SetSmp :
            AlloModifyCurPwd =(gPswOperPrivilege->SetSmp == S_SMP_Y) ? TRUE :
                    ( (gPswOperPrivilege->SetSmp == S_SMP_ACL_2)
                       && (gSmpAcl2 == 1) ) ;
            LEM_DEBUG (( DEBUG_VERBOSE , "[CHL]SetSmp = %x\n" ,gPswOperPrivilege->SetSmp)) ;
            break ;
            
        case ChangeSmp :
            AlloModifyCurPwd =(gPswOperPrivilege->ChgSmp == C_SMP_Y) ;
            LEM_DEBUG (( DEBUG_VERBOSE , "[CHL]ChgSmp = %x\n" ,gPswOperPrivilege->ChgSmp)) ;
            break ;
            
        case SetPop :
            AlloModifyCurPwd =(gPswOperPrivilege->SetPop == S_POP_Y) ;
            LEM_DEBUG (( DEBUG_VERBOSE , "[CHL]SetPop = %x\n" ,gPswOperPrivilege->SetPop)) ;
            break ;
            
        case ChangePop :
            AlloModifyCurPwd =(gPswOperPrivilege->ChgPop == C_POP_Y) ;
            LEM_DEBUG (( DEBUG_VERBOSE , "[CHL]ChgPop = %x\n" ,gPswOperPrivilege->ChgPop)) ;
            break ;
            
        default :
            LEM_DEBUG (( DEBUG_WARN , "Warning: [LWMIP] Caller haven't provide a valid group, forbid doing anything\n" )) ;
            AlloModifyCurPwd = FALSE ;
            break ;
    }
    
    return AlloModifyCurPwd ;
    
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
