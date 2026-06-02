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
#include <Library\SmmServicesTableLib.h>
#include <Library\BaseMemoryLib.h>
#include <Protocol\SmmVariable.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <PasswordOperPrivilege.h>
#include <PwdLib.h> 
#include <Token.h>
#include <AMIVfr.h> // it should follow Token.h in which many macros depend by it is defined in.
#include <LenovoModulePkg\Universal\WMISwSmi\WMISwSmi.h> // for use ACPI_WMI_OperationRegion structure.

///
/// Declaration for Password Operation Privilege Matrix
///
PER_PASS_OPER_PRIVILEGE WmiPassOperArray[] ;
UINT8                   WmiPassOperArraySize ;

///
/// Defined in WMISetBiosPassword.c file and it is used to store password.
///
extern AMITSESETUP AMITSESetupVar ;

///
/// defined in WMISwSmi driver rather than library, need declare it.
///
EFI_STATUS
WMIPasswordEncode (
    UINT8   *pPasswordBuffer ,
    UINT8   *pHashResult ,
    BOOLEAN EncodeHDP
    ) ;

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
  Get the password stored in the system and output the status about the stored
  password.

  @param[out] PswInsted Pointer to the location which store the status about
                        password in to.
  @param[out] SmpInsted Pointer to the location which store the status about
                        SMP in to.
**/
VOID
GetStoredPsw (
    OUT UINTN   *PswInsted ,
    OUT BOOLEAN *SmpInsted
)
{
    EFI_STATUS                  Status ;
    UINTN                       VariableSize = sizeof(AMITSESETUP) ;
    EFI_SMM_VARIABLE_PROTOCOL   *SmmVariable ;

    Status = gSmst->SmmLocateProtocol (
                    &gEfiSmmVariableProtocolGuid ,
                    NULL ,
                    (VOID**)&SmmVariable
                );
    LEM_DEBUG (( DEBUG_VERBOSE , "[LSMPSW] SmmLocate SmmVariable %r\n" , Status )) ;
    if ( EFI_ERROR(Status) ) return ;

    Status = SmmVariable->SmmGetVariable ( L"AMITSESetup" ,
                               &gAmiTseSetupVarGuid ,
                               NULL ,
                               &VariableSize ,
                               &AMITSESetupVar ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "[LSMPSW] Get 'AMITSESetup' %r\n" , Status )) ;
    if ( !IsZeroBuffer ( &AMITSESetupVar.AdminPassword[0] ,
            SETUP_PASSWORD_LENGTH*sizeof(CHAR16) ) )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[LSMPSW] AdminPassword exist \n" )) ;
        *PswInsted |= AMI_PASSWORD_ADMIN ;
    }
        
    if ( (LEM_SMP_SUPPORT == 1)
            #if LEM_SMP_SUPPORT
            && !IsZeroBuffer ( &AMITSESetupVar.SystemPassword[0] ,
                    SETUP_PASSWORD_LENGTH*sizeof(CHAR16) )
            #endif
        )
        *SmpInsted = TRUE ;
    else
        *SmpInsted = FALSE ;
}

/**
  Convert the status about the stored password.

  Check the storage directly and convert the password to the format that
  the privilege matrix acknowledge.

  @retval 4 It mean that only SVP is stored in the current system.
  @retval 6 It mean that both SVP and SMP are stored in the current system.
  @retval 2 It mean that only SMP is stored in the current system.
  @retval 0 It mean that neither SVP nor SMP is stored in the current system.

**/
UINT8
ConvertStoredPswSts (
    VOID
)
{
    UINT8   StoredPswSts = 0 ;
    UINTN   PswInsted = AMI_PASSWORD_NONE ;
    BOOLEAN SmpInsted = FALSE ;
    CHAR8   SinglePsw[5] = {0} ; // the string will be used only one type password is present.

    GetStoredPsw ( &PswInsted , &SmpInsted ) ;

    LEM_DEBUG (( DEBUG_VERBOSE , "[LPSE] ConvertStoredPswSts Entry \n" )) ;
    if ( (PswInsted & AMI_PASSWORD_ADMIN) == AMI_PASSWORD_ADMIN )
    {
        StoredPswSts |= 4 ;
        CopyMem ( SinglePsw , "SVP\0\0" , 5 ) ;
    }

    if ( SmpInsted )
    {
        StoredPswSts |= 2 ;
        CopyMem ( SinglePsw , "SMP\0\0" , 5 ) ;
    }

    LEM_DEBUG (
        ( DEBUG_VERBOSE ,
            "[LPSE] current status about the stored password is %a\n" ,
            ((StoredPswSts & 6) == 6)?"SVP+SMP":SinglePsw )
                            ) ;
    return StoredPswSts ;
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
  @param[in] PswOperPrivilege Pointer to point the location in which the data
                              will be placed.

  @retval EFI_SUCCESS Return successfully.
**/
EFI_STATUS
GetPswOperPrivilege (
    IN  UINT8                       UserInputPsw ,
    IN  UINT8                       StoredPswSts ,
    IN  PASS_OPERATION_PRIVILEGE    **PswOperPrivilege
    )
{
    UINT8                       Index ;
    EFI_GUID                    PassOperPrivilegeGuid = PASS_OPER_PRIVILEGE_GUID ;
    UINTN                       VariableSize = sizeof(PASS_OPERATION_PRIVILEGE) ;

    LEM_DEBUG (( DEBUG_VERBOSE , "[LPSWE] GetPswOperPrivilege Entry \n" )) ;
    
    for ( Index=0 ; Index < WmiPassOperArraySize ; Index++ )
    {
        if ( (WmiPassOperArray[Index].StoredPswSts == StoredPswSts) &&
            (WmiPassOperArray[Index].UserInputPsw == UserInputPsw) )
        {
            *PswOperPrivilege = &WmiPassOperArray[Index].PswOperPrivilege ;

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

    LEM_DEBUG (
        ( DEBUG_VERBOSE , "[LPSWE] Have set 'PassOperPrivilege'\n" )
                ) ;

    return EFI_SUCCESS ;
}

/**
  User have provide the password through WMI, check it with the supervisor
  password stored in system.
  Retrying will not care in this routine, you can always try.
  @param[in, out] LemPasswordSmmRead Pointer to the location which place the
                                     protocol in.
  @param[in, out] AcpiWmio           Pointer to the location which the WMI is
                                     saved in.
  @return 
**/
UINTN
CheckSuperviosrPsw (
    IN OUT  LEM_PASSWORD_SMM_READ_PROTOCOL  *LemPasswordSmmRead ,
    IN OUT  ACPI_WMI_OperationRegion        *AcpiWmio
)
{
    EFI_STATUS  Status = EFI_ABORTED ;
    UINT8       *pValue ;
    UINT8       HashResult[ASSETID_PW_LENGTH+1] ;
    BOOLEAN     RetryCountExceed = FALSE ;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LSMPSW] CheckSuperviosrPsw Entry \n"));
    
    if ( (ConvertStoredPswSts() & 4) != 4 )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[LSMPSW] Haven't detect the supervisor, ignore check supervisor\n" )) ;
        return AMI_PASSWORD_NONE ;
    }

    pValue = (UINT8*)AMITSESetupVar.AdminPassword ;

    /*Status = WMIPasswordEncode ( AcpiWmio->WPAP , HashResult , FALSE ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [LSMPSW] Execute WMIPasswordEncode %r, ignore supervisor\n" ,
                    Status )) ;
        return  AMI_PASSWORD_NONE ;
    }

    if ( CompareMem(pValue, HashResult, ASSETID_PW_LENGTH) != 0 )
    {
        LEM_DEBUG (( DEBUG_ERROR, "Error: [LSMPSW] Mismatch with supervisor stored in system\n" )) ;
        return AMI_PASSWORD_NONE ;
    }

    return AMI_PASSWORD_ADMIN ;*/
    
    Status = WMIPasswordEncode ( AcpiWmio->WPAP , HashResult , FALSE ) ;
    if ( !EFI_ERROR(Status) )
    {
        if ( CompareMem(pValue, HashResult, ASSETID_PW_LENGTH) == 0 )
        {
            return AMI_PASSWORD_ADMIN ;
        }
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "[LSMPSW] Check the WPAS start \n" )) ;
    /*Status = WMIPasswordEncode ( AcpiWmio->WPAS , HashResult , FALSE ) ;
    if ( !EFI_ERROR(Status) )
    {
        if ( CompareMem(pValue, HashResult, ASSETID_PW_LENGTH) == 0 )
        {
            return AMI_PASSWORD_ADMIN ;
        }
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "[LSMPSW] CheckSuperviosrPsw return None password \n" )) ;*/
    return  AMI_PASSWORD_NONE ;
}

/**
  User have provide the password through WMI, check it with the system
  management password stored in system.
  Retrying will not care in this routine, you can always try.
  @param[in, out] LemPasswordSmmRead Pointer to the location which place the
                                     protocol in.
  @param[in, out] AcpiWmio           Pointer to the location which the WMI is
                                     saved in.
  @return
**/
BOOLEAN
CheckSysMgmtPsw (
    IN OUT  LEM_PASSWORD_SMM_READ_PROTOCOL  *LemPasswordSmmRead ,
    IN OUT  ACPI_WMI_OperationRegion        *AcpiWmio
)
{
#if LEM_SMP_SUPPORT
    EFI_STATUS  Status = EFI_ABORTED ;
    UINT8       *pValue ;
    UINT8       HashResult[ASSETID_PW_LENGTH+1] ;
    BOOLEAN     RetryCountExceed = FALSE ;

    LEM_DEBUG (( DEBUG_VERBOSE , "[LSMPSW] CheckSysMgmtPsw Entry \n"));
    if ( (ConvertStoredPswSts() & 2) != 2 )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[LSMPSW] Haven't detect the system management password, ignore check system management password\n" )) ;
        return FALSE ;
    }

    pValue = (UINT8*)AMITSESetupVar.SystemPassword ;

    /*Status = WMIPasswordEncode ( AcpiWmio->WPAP , HashResult , FALSE ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [LSMPSW] Execute WMIPasswordEncode %r, ignore system management password\n" ,
                    Status )) ;
        return  FALSE ;
    }

    if ( CompareMem(pValue, HashResult, ASSETID_PW_LENGTH) != 0 )
    {
        LEM_DEBUG (( DEBUG_ERROR, "Error: [LSMPSW] Mismatch with system management stored in system\n" )) ;
        return FALSE ;
    }

    return TRUE ;*/
    
    Status = WMIPasswordEncode ( AcpiWmio->WPAP , HashResult , FALSE ) ;
    if ( !EFI_ERROR(Status) )
    {
        if ( CompareMem(pValue, HashResult, ASSETID_PW_LENGTH) == 0 )
        {
            return TRUE ;
        }
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "[LSMPSW] Check the WPAS start \n" )) ;
   /* Status = WMIPasswordEncode ( AcpiWmio->WPAS , HashResult , FALSE ) ;
    if ( !EFI_ERROR(Status) )
    {
        if ( CompareMem(pValue, HashResult, ASSETID_PW_LENGTH) == 0 )
        {
            return TRUE ;
        }
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "[LSMPSW] CheckSuperviosrPsw return None password \n" )) ;*/
    return  FALSE ;
    
#else
    return FALSE ;
#endif
}
