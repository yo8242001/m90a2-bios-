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
  Instances for LENOVO password feature.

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

#include <Uefi.h>
#include <Library\DebugLib.h>
#include <Library\UefiRuntimeServicesTableLib.h>
#include <PasswordOperPrivilege.h>
#include <PwdLib.h> 
#include <Token.h>
#include <Setup.h>

///
/// Declaration for Password Operation Privilege Matrix
///
PER_PASS_OPER_PRIVILEGE SetupPassOperArray[] ;
UINT8                   SetupPassOperArraySize ;

/**
  Convert the password level for user provide.

  Normally, user will provide the password when it is need to verify user.
  the original code will do it and store the level as \b PasswordCheck.
  i need use the password level to generate password privilege matrix and
  will use new level format to do the work. so i define the routine to do
  the work.
  The routine accept one type password, so the priority will be applied in
  the routine, the high priority is SVP, the low priority is SMP. when check
  password provided by user is SVP, it will return SVP level directly, when
  check password provided by user is SMP, it will return SMP level directly,
  other case will return unauthenticated.

  @param[in] PswCheck Specify the level the original code got.
  @param[in] SmpCheck Specify if check SMP pass, the newest LENOVO password
                      have three type password, it is SVP, SMP, POP, the
                      SVP is equal to the old PAP, the POP is equal to the
                      old POP, the SMP is new type and not present in old
                      password design, so it need pass in specially.
                      \b TRUE mean checking SMP pass, \b FALSE mean checking
                      SMP fail.

  @retval 4 It mean that the level for the user is SVP.
  @retval 2 It mean that the level for the user is SMP.
  @retval 0 It mean that the level for the user is unauthenticated.

**/
UINT8
ConvertPswLevel (
    IN UINTN    PswCheck ,
    IN BOOLEAN  SmpCheck
)
{
    UINT8   ConvertedLevel = 0 ;

    if ( (PswCheck & AMI_PASSWORD_ADMIN) == AMI_PASSWORD_ADMIN )
    {
        ConvertedLevel = 4 ;
        LEM_DEBUG (
            ( DEBUG_VERBOSE , "[LPSWE] current user level is SVP\n" )
                    ) ;
        return ConvertedLevel ;
    }

    if ( SmpCheck )
    {
        ConvertedLevel = 2 ;
        LEM_DEBUG (
            ( DEBUG_VERBOSE , "[LPSWE] current user level is SMP\n" )
                    ) ;
        return ConvertedLevel ;
    }

    LEM_DEBUG (
        ( DEBUG_VERBOSE , "[LPSE] current user level is unauthenticated\n" )
                ) ;
    return ConvertedLevel ;
}

/**
  Convert the status about the stored password.

  Normally, the system will store the password when user provide the password.
  the original code will get the status about it and store it to
  \b PasswordInstalled.
  i need use the status about the stored password to generate password
  privilege matrix and will use new status format to do the work.
  so i define the routine to do the work.

  @param[in] PswInsted Specify the status the original code get.
  @param[in] SmpInsted Specify the status about SMP, the newest LENOVO password
                       have three type password, it is SVP, SMP, POP, the SVP
                       is equal to the old PAP, the POP is equal to the old POP,
                       the SMP is new type and not present in old password
                       design, so it need pass in specially.
                       \b TRUE mean the SMP is be installed, \b FALSE mean the
                       SMP is not installed yet.

  @retval 4 It mean that only SVP is stored in the current system.
  @retval 6 It mean that both SVP and SMP are stored in the current system.
  @retval 2 It mean that only SMP is stored in the current system.
  @retval 0 It mean that neither SVP nor SMP is stored in the current system.

**/
UINT8
ConvertStoredPswSts (
    IN UINTN    PswInsted ,
    IN BOOLEAN  SmpInsted
)
{
    UINT8   StoredPswSts = 0 ;

    if ( (PswInsted & AMI_PASSWORD_ADMIN) == AMI_PASSWORD_ADMIN )
        StoredPswSts |= 4 ;

    if ( SmpInsted )
        StoredPswSts |= 2 ;

    LEM_DEBUG (
        ( DEBUG_VERBOSE ,
            "[LPSE] current status about the stored password is %x\n" ,
            StoredPswSts )
                            ) ;
    return StoredPswSts ;
}

/**
  Some password privilege field should be updated before enter setup, the
  routine do this work.

  @param[in, out] PswOperPrivilege Pointer the structure in which the privilege
                      information will be stored.
  @return EFI_STATUS The subroutine will return it.
**/
EFI_STATUS
UpdatePswOperPrivilege (
    IN OUT PASS_OPERATION_PRIVILEGE     *PswOperPrivilege
)
{
    EFI_STATUS  Status ;
    SETUP_DATA  SetupData ;
    UINTN       SetupSize = sizeof(SETUP_DATA) ;
    EFI_GUID    SetupGuid = SETUP_GUID ;

    Status = gRT->GetVariable (
                    L"Setup" ,
                    &SetupGuid ,
                    NULL ,
                    &SetupSize ,
                    &SetupData
                    ) ;
    if ( EFI_ERROR(Status) ) return Status ;

    if ( SetupData.POPChangeable == 0 )
        PswOperPrivilege->ChgPop = C_POP_N ;

    return Status ;
}
/**
  Get the password operation privilege.<br>

  The routine is designed only invoked during POST(BIOS SETUP).

  It is assumed that the passphrase provided by user have been authenticated
  successfully.
  It is assumed that the status about stored password which either is provided
  by user early or is present default is known.

  Use global variable gRS to set variable.

  Follow LENOVO request from <b>2.5 Relationship of SVP, SMP and POP</b>

  @param[in] UserInputPsw Specify the password level that user provide, it may
                          be SVP, SMP, POP.
  @param[in] StoredPswSts Specify the status about the stored password, it may
                          be SVP, SVP+SMP, SMP, NO.

  @retval EFI_SUCCESS Return successfully.
**/
EFI_STATUS
GetPswOperPrivilege (
    IN  UINT8   UserInputPsw ,
    IN  UINT8   StoredPswSts
    )
{
    UINT8                       Index ;
    EFI_GUID                    PassOperPrivilegeGuid = PASS_OPER_PRIVILEGE_GUID ;
    UINTN                       VariableSize = sizeof(PASS_OPERATION_PRIVILEGE) ;
    EFI_STATUS                  Status ;
    PASS_OPERATION_PRIVILEGE    *PswOperPrivilege ;

    for ( Index=0 ; Index < SetupPassOperArraySize ; Index++ )
    {
        if ( (SetupPassOperArray[Index].StoredPswSts == StoredPswSts) &&
            (SetupPassOperArray[Index].UserInputPsw == UserInputPsw) )
        {
            PswOperPrivilege = &SetupPassOperArray[Index].PswOperPrivilege ;

            Status = UpdatePswOperPrivilege ( PswOperPrivilege ) ;
            LEM_DEBUG (( DEBUG_VERBOSE ,
                        "[LPSWPL] Update password operation privilege %r\n" ,
                        Status )) ;
            if ( ( (StoredPswSts == 4) || (StoredPswSts == 0) ) &&
                (UserInputPsw == 0) )
            {
                //PassOperPrivilege->SetSmp = (CheckSmpPolicy() & 2) == 2 ;
            }
            else if ( ((StoredPswSts & 2) == 2) && (UserInputPsw == 2) )
            {
                //PassOperPrivilege->ChgSecuritySettings =
                //PassOperPrivilege->ChgCriticalSetting =
                //                            (CheckSmpPolicy() & 1) == 1 ;
            }
        }
    }

    Status = gRT->SetVariable ( L"PassOperPrivilege" ,
                    &PassOperPrivilegeGuid ,
                    EFI_VARIABLE_BOOTSERVICE_ACCESS ,
                    VariableSize ,
                    PswOperPrivilege ) ;
    LEM_DEBUG (
        ( DEBUG_VERBOSE , "[LPSWE] Set 'PassOperPrivilege' %r\n" , Status )
                ) ;

    return EFI_SUCCESS ;
}
