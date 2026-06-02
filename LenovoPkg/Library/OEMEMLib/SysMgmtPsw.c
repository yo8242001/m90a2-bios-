/** @file
  Define function and global variable to implement the system management password feature.
  Those functions and global variables is designed to be used in DXE phase and SMM phase.

**/

#include <Setup.h>
#include <AmiDxeLib.h>
#include <Library\BaseMemoryLib.h>
#include <SysMgmtPsw.h>
#include <AssetIDLib.h>

///
/// Declare functions
///

// defined in WMISwSmi driver rather than library, need declare it.
EFI_STATUS
WMIPasswordEncode (
    UINT8   *pPasswordBuffer ,
    UINT8   *pHashResult ,
    BOOLEAN EncodeHDP
    ) ;

/**
  Get the status if the system management password present
  Use global variable pRS, the caller should make sure that it is valid.

  @retval   TRUE    if the system management password is present.
  @retval   FALSE   if the system management password is not present.
**/
BOOLEAN
SysMgmtPswPresent (
    VOID
)
{
#if LEM_SMP_SUPPORT
    UINTN           VariableSize = sizeof(AMITSESETUP) ;
    AMITSESETUP     AmiTseSetupVar ;
    BOOLEAN         IsSysMgmtPswPresent ;
    EFI_GUID        AmiTseSetupGuid = AMITSESETUP_GUID ;
    EFI_STATUS      Status ;

    Status = pRS->GetVariable(
                    L"AMITSESetup" ,
                    &AmiTseSetupGuid ,
                    NULL ,
                    &VariableSize ,
                    &AmiTseSetupVar
    );
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
            "Error: [LSMPSW]Get AMITSESetup variable error with %r, return FALSE to indicate no system management password\n" ,
            Status )) ;
        return FALSE ;
    }

    IsSysMgmtPswPresent = !IsZeroBuffer ( &AmiTseSetupVar.SystemPassword[0] ,
                                    SETUP_PASSWORD_LENGTH * sizeof(CHAR16) ) ;

    LEM_DEBUG (( DEBUG_VERBOSE , "[LSMPSW]The system management password is %a\n" ,
                IsSysMgmtPswPresent?"present":"not present" )) ;
    return IsSysMgmtPswPresent ;
#else
    return FALSE ;
#endif
}

/**
  Get the value if it is allowed that set system management password through WMI.
  The SR tool may invoke it, but not do it currently.
  Use global variable pRS, the caller should make sure that it is valid.

  @retval   TRUE    if it is allowed that set system management password through
                    WMI or SR.
  @retval   FALSE   if it is not allowed that set system management password
                    through WMI or SR. you must provide the supervisor password.
**/
BOOLEAN
AllowRemoteSetSmp (
    VOID
)
{
    SETUP_DATA  SetupData ;
    UINTN       VarSize = sizeof(SETUP_DATA) ;
    EFI_STATUS  Status ;
    EFI_GUID    SetupGuid = SETUP_GUID ;

    Status = pRS->GetVariable (L"Setup",
                    &SetupGuid,
                    NULL,
                    &VarSize,
                    &SetupData
                ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
            "Get Setup variable error with %r, return FALSE to indicate not allow set system management password remotely.\n" )) ;
        return FALSE ;
    }

    if ( SetupData.AccessSMP == 1 )
    {
        LEM_DEBUG (( DEBUG_VERBOSE ,
            "Allow to set the system management password remotely, you can set system management password without supervisor password.\n" )) ;
        return TRUE ;
    }
    else
    {
        LEM_DEBUG (( DEBUG_VERBOSE ,
            "Not allow to set the system management password remotely, please provide the supervisor password.\n" )) ;
        return FALSE ;
    }
}

/**
  Authenticate the system management password, used in WMI to verify if the
  input password is matched with the system management password.
  @internal
  Used to verify if can save the setting.
  The OpCode will pass the super password, i will use the system management
  password as the supervisor password to be compatible with the legacy interface.
  Use the global variable pRS, the caller should make valid.
  @endinternal

  @param[in, out]   LenPwdSmmRead   the protocol record the password information.
  @param[in, out]   AcpiWmio        the pointer where the WMI context reside in.

  @retval   FALSE   if the system management password is not present under the
                    system.
  @retval   FALSE   if the password that input is not matched with the system
                    management password under the system.
  @retval   FALSE   if the tried count exceed the maximum or parameter is invalid.
  @retval   FALSE   if the input password is empty.
  @retval   FALSE   if the hash function no work.
  @retval   FALSE   if 
  @retval   TRUE    if the password that input is matched with the system
                    management password under the system.
**/
BOOLEAN
SysMgmtPswMatch (
    IN OUT  LEM_PASSWORD_SMM_READ_PROTOCOL  *LenPwdSmmRead ,
    IN OUT  ACPI_WMI_OperationRegion        *AcpiWmio
)
{
#if LEM_SMP_SUPPORT
    UINTN           VariableSize = sizeof(AMITSESETUP) ;
    AMITSESETUP     AmiTseSetupVar ;
    EFI_GUID        AmiTseSetupGuid = AMITSESETUP_GUID ;
    EFI_STATUS      Status ;
    UINT8           *pValue ;
    UINT8           HashResult[ASSETID_PW_LENGTH+1] ;

    Status = pRS->GetVariable(
                    L"AMITSESetup" ,
                    &AmiTseSetupGuid ,
                    NULL ,
                    &VariableSize ,
                    &AmiTseSetupVar
    );
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
            "Error: [LSMPSW]Get AMITSESetup variable error with %r, return FALSE to indicate no system management password\n" ,
            Status )) ;
        return FALSE ;
    }

    if ( IsZeroBuffer ( &AmiTseSetupVar.SystemPassword[0] ,
                            SETUP_PASSWORD_LENGTH * sizeof(CHAR16) ) )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[LSMPSW] The system management password is not present\n" )) ;
        return FALSE ;
    }

    if ( ( (LenPwdSmmRead == NULL) || (AcpiWmio == NULL) ) ? TRUE :
            ( LenPwdSmmRead->SysMgmtPswRetryCount 
                    >= LenPwdSmmRead->SysMgmtPswMaximumRetryCount )
    )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , 
                "[LSMPSW] LenPwdSmmRead or AcpiWmio is invalid or the system manage password retried exceed the maximum\n" )) ;
        AcpiWmio->PAR0 = WmiPasswordRetryCountExceeded ;
        return FALSE ;
    }

    pValue = (UINT8*)AmiTseSetupVar.SystemPassword ;

    if ( IsZeroBuffer ( &AcpiWmio->WPAP[0] ,
                    sizeof(AcpiWmio->WPAP)/sizeof(AcpiWmio->WPAP[0]) ) )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[LSMPSW]Can detect the password from user\n" )) ;
        return FALSE ;
    }

    Status = WMIPasswordEncode ( AcpiWmio->WPAP, HashResult, FALSE ) ;
    if( Status != EFI_SUCCESS )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                "Error: [LSMPSW]Hash function is abnormal, assume match fail to avoid undefined behavior\n" )) ;
        return  FALSE ;
    }

    if ( CompareMem ( pValue ,HashResult , ASSETID_PW_LENGTH ) != 0 )
    {
        LenPwdSmmRead->SysMgmtPswRetryCount ++ ;

        LEM_DEBUG (( DEBUG_VERBOSE ,
                "[LSMPSW] The input password is not matched with the system management password under the system\n" )) ;
        return FALSE ;
    }

    LenPwdSmmRead->SysMgmtPswRetryCount = 0 ;

    LEM_DEBUG (( DEBUG_VERBOSE ,
            "[LSMPSW]The input password is matched with the system management password under the system\n" )) ;
    return TRUE ;
#else
    return FALSE ;
#endif
}

/**
  Authenticate the original system management password if it is matched with
  the current system management password.
  @internal
  Used to verify if can save the setting.
  The OpCode will pass the super password, i will use the system management
  password as the supervisor password to be compatible with the legacy interface.
  Use the global variable pRS, the caller should make valid.
  @endinternal

  @param[in, out]   LenPwdSmmRead   the protocol record the password information.
  @param[in, out]   AcpiWmio        the pointer where the WMI context reside in.

  @retval   FALSE   if the system management password is not present under the
                    system.
  @retval   FALSE   if the password that input is not matched with the system
                    management password under the system.
  @retval   FALSE   if the tried count exceed the maximum or parameter is invalid.
  @retval   FALSE   if the input password is empty.
  @retval   FALSE   if the hash function no work.
  @retval   TRUE    if the password that input is matched with the system
                    management password under the system.
**/
BOOLEAN
OrgSysMgmtPswMatch (
    IN OUT  LEM_PASSWORD_SMM_READ_PROTOCOL  *LenPwdSmmRead ,
    IN OUT  ACPI_WMI_OperationRegion        *AcpiWmio
)
{
#if LEM_SMP_SUPPORT
    UINTN           VariableSize = sizeof(AMITSESETUP) ;
    AMITSESETUP     AmiTseSetupVar ;
    EFI_GUID        AmiTseSetupGuid = AMITSESETUP_GUID ;
    EFI_STATUS      Status ;
    UINT8           *pValue ;
    UINT8           HashResult[ASSETID_PW_LENGTH+1] ;

    Status = pRS->GetVariable(
                    L"AMITSESetup" ,
                    &AmiTseSetupGuid ,
                    NULL ,
                    &VariableSize ,
                    &AmiTseSetupVar
    );
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
            "Error: [LSMPSW] Get AMITSESetup variable error with %r, return FALSE to indicate no system management password\n" ,
            Status )) ;
        return FALSE ;
    }

    if ( IsZeroBuffer ( &AmiTseSetupVar.SystemPassword[0] ,
                            SETUP_PASSWORD_LENGTH * sizeof(CHAR16) ) )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[LSMPSW] The system management password is not present\n" )) ;
        return FALSE ;
    }

    if ( ( (LenPwdSmmRead == NULL) || (AcpiWmio == NULL) ) ? TRUE :
            ( LenPwdSmmRead->SysMgmtPswRetryCount
                    >= LenPwdSmmRead->SysMgmtPswMaximumRetryCount )
    )
    {
        LEM_DEBUG (( DEBUG_VERBOSE ,
                "[LSMPSW] LenPwdSmmRead or AcpiWmio is invalid or the system manage password retried exceed the maximum\n" )) ;
        AcpiWmio->PAR0 = WmiPasswordRetryCountExceeded ;
        return FALSE ;
    }

    pValue = (UINT8*)AmiTseSetupVar.SystemPassword ;

    if ( IsZeroBuffer ( &AcpiWmio->WPAS[0] ,
                    sizeof(AcpiWmio->WPAS)/sizeof(AcpiWmio->WPAS[0]) ) )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[LSMPSW]Can detect the password from user\n" )) ;
        return FALSE ;
    }

    Status = WMIPasswordEncode ( AcpiWmio->WPAS, HashResult, FALSE ) ;
    if( Status != EFI_SUCCESS )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                "Error: [LSMPSW] Hash function is abnormal, assume match fail to avoid undefined behavior\n" )) ;
        return  FALSE ;
    }

    if ( CompareMem ( pValue ,HashResult , ASSETID_PW_LENGTH ) != 0 )
    {
        LenPwdSmmRead->SysMgmtPswRetryCount ++ ;

        LEM_DEBUG (( DEBUG_VERBOSE ,
                "[LSMPSW] The input password is not matched with the system management password under the system\n" )) ;
        return FALSE ;
    }

    LenPwdSmmRead->SysMgmtPswRetryCount = 0;

    LEM_DEBUG (( DEBUG_VERBOSE ,
            "[LSMPSW] The input password is matched with the system management password under the system\n" )) ;
    return TRUE ;
#else
    return FALSE ;
#endif
}

/**
  Check the buffer which store the input old password.

  @param[in]   AcpiWmio        the pointer where the WMI context reside in.

  @retval TRUE if the the user input the empty original password.
  @retval FALSE if the user input a no empty original password.
**/
BOOLEAN
EmptyOldPsw (
    IN  ACPI_WMI_OperationRegion    *AcpiWmio
)
{
    BOOLEAN IsEmptyOldPsw ;

    IsEmptyOldPsw = IsZeroBuffer ( &AcpiWmio->WPAS[0] ,
                        sizeof(AcpiWmio->WPAS)/sizeof(AcpiWmio->WPAS[0]) ) ;

    LEM_DEBUG (( DEBUG_VERBOSE , "[LSMPSW] The user input the %a original password\n" ,
            IsEmptyOldPsw?"empty":"no empty" )) ;
    return IsEmptyOldPsw ;
}

/**
  Get the flag that if it is allowed that clear the super password through the jumper.
  It is invoked by the AssetID recovery function.
  It is should only used during the DXE phase.
  Use the global variable pRS.
**/
BOOLEAN
SmpAllowPhyResetSuperPsw (
    VOID
)
{
    SETUP_DATA  SetupData ;
    UINTN       VarSize = sizeof(SETUP_DATA) ;
    EFI_STATUS  Status ;
    EFI_GUID    SetupGuid = SETUP_GUID ;

    Status = pRS->GetVariable (L"Setup",
                    &SetupGuid,
                    NULL,
                    &VarSize,
                    &SetupData
                ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
            "Get Setup variable error with %r, return TRUE to indicate clear the super password.\n" )) ;
        return TRUE ;
    }

    if ( SetupData.AllowPPResetSVP == 1 )
    {
        LEM_DEBUG (( DEBUG_VERBOSE ,
            "Allow clear the super password through the jumper.\n" )) ;
        return TRUE ;
    }
    else
    {
        LEM_DEBUG (( DEBUG_VERBOSE ,
            "Forbid clear the super password through the jumper.\n" )) ;
        return FALSE ;
    }
}
