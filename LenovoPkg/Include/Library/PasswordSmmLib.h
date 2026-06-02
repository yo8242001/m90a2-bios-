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
  Interfaces for LENOVO password feature.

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

#ifndef __PASSWORD_SMM_LIB_H__
#define __PASSWORD_SMM_LIB_H__

#include <Uefi.h>
#include <PasswordOperPrivilege.h>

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
    ) ;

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
    ) ;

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
    ) ;

#ifdef NEED_CHECK_SUPERVISOR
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
    ) ;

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
    ) ;
#endif

#endif // __PASSWORD_SMM_LIB_H__
