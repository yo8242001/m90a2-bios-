/** @file
  Define function and global variable to implement the system management password feature.
  Those functions and global variables is designed to be used in TSE and ESA.

**/

#include <Setup.h>
#include <AmiDxeLib.h>
#include <PwdLib.h>
#include <variable.h>
#include <mem.h>
#include <TseCommon.h>
#include <minisetup.h>
#include <PasswordEncode\PasswordEncode.h>

///
/// Define global variables
///
BOOLEAN     SMPCheckStatus = FALSE ;    /// default FALSE mean that the system 
                                        /// management password authentication fail,
                                        /// set to TRUE when it is successful that
                                        /// authenticate the system management password.

UINT8       gEnterWithSysMgmtPsw = 0 ;  /// default is 0, if it is successful that check
                                        /// the system management password, set it to 1.

UINT8       gSuperPasswordPresent ;     /// have no default value, you should set it
                                        /// carefully to avoid unreliable status.

UINT8       gSysMgmtPswCurPhase = 0 ;   ///< The current phase that the CheckSystemPassword
                                        ///< function was invoked. 1 mean the boot authentication.
                                        ///< other value is meaningless

/**
  Clear the access control policy.
  Customer need ACL keep default if no the supervisor password.
  The function invoked between ESA and TSE module.
**/
VOID
ClearAccessCtrlPolicy (
    VOID
)
{
    SETUP_DATA  SetupData ;
    UINTN       VarSize = sizeof(SETUP_DATA) ;
    UINT32      Attribute ;
    EFI_STATUS  Status ;
    EFI_GUID    SetupGuid = SETUP_GUID ;

    Status = pRS->GetVariable (L"Setup",
                    &SetupGuid,
                    &Attribute,
                    &VarSize,
                    &SetupData
                ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
            "Get Setup variable error with %r, return without do clear action.\n" )) ;
        return ;
    }

    if ( (SetupData.AccessSMP != 0) || (SetupData.AccessSecuritySettings != 0) )
    {
        SetupData.AccessSMP = 0 ;
        SetupData.AccessSecuritySettings = 0 ;
        Status = pRS->SetVariable (L"Setup",
                        &SetupGuid,
                        Attribute,
                        VarSize,
                        &SetupData
                    ) ;
        LEM_DEBUG (( DEBUG_VERBOSE ,
            "Clear to the default ACL policy, clear return with %r.\n" , Status )) ;
        return ;
    }
    else
    {
        LEM_DEBUG (( DEBUG_VERBOSE ,
            "Already default ACL policy, do nothing.\n" )) ;
        return ;
    }    
}

/**
  Set the presence about the supervisor password.
  Use the global variable gSuperPasswordPresent to implement it.
  You should only you the function in TSE and ESA module, no use it
  in other modules.
**/
VOID
SetSuperPasswordPresent (
    VOID
)
{
    UINTN           VariableSize = sizeof(AMITSESETUP) ;
    AMITSESETUP     AmiTseSetupVar ;
    CHAR16          TestPassword[SETUP_PASSWORD_LENGTH + 1] = {0} ;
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
            "Get AMITSESetup variable error with %r, assmue the supervisor password is not present\n" ,
            Status )) ;
        gSuperPasswordPresent = 0 ;
        return ;
    }

    if ( MemCmp ( TestPassword ,
                  &AmiTseSetupVar.AdminPassword[0] ,
                  SETUP_PASSWORD_LENGTH * sizeof(CHAR16) ) )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "The Supervisor Password is present\n" )) ;
        gSuperPasswordPresent = 1 ; 
        return ;
    }

    gSuperPasswordPresent = 0 ;
    LEM_DEBUG (( DEBUG_VERBOSE , "The Supervisor Password is not present\n" )) ;
    //ClearAccessCtrlPolicy () ;
}

/**
  Set the privilege when entering with the system management password.
  Use the global variable gEnterWithSysMgmtPsw to implement it.
  You should only use the function in TSE and ESA module, do not use it
  in other modules.

  @retval   TRUE    if enter with the system management password.
                    the value is used to passed to SetPasswordType function 
                    to set privilege.
**/
BOOLEAN
SetEnterWithSysMgmtPsw (
    VOID
)
{
    if ( (PasswordCheckInstalled() & AMI_PASSWORD_ADMIN) == AMI_PASSWORD_ADMIN )
    {
        if ( SMPCheckStatus )
        {  // WOW, you indeed enter with SMP.
            gEnterWithSysMgmtPsw = 1 ;
            LEM_DEBUG (( DEBUG_VERBOSE , "Wonderful, you indeed enter with the system management password\n" )) ;
            return TRUE ;
        }
    }

    LEM_DEBUG (( DEBUG_VERBOSE , "Enter without the system management password\n" )) ;
    return FALSE ;
}

/**
  Synchronize the gSuperPasswordPresent and gEnterWithSysMgmtPsw with the flag
  that control how to display the system management password and the access
  control list.
  You should only you the function in TSE and ESA module, no use it
  in other modules.
**/
VOID
SyncSysMgmtPswDisplayStyle (
    VOID
)
{
#if LEM_SMP_SUPPORT
    UINT8       EnterWithSysMgmtPsw = 0 ; // default not enter with SMP unless you indeed do like this
    UINT8       SuperPasswordPresent = 0 ; // default the Supervisor Password not present.
    UINTN       size = 0 ;
    AMITSESETUP *TempSaveData = (AMITSESETUP *)NULL;

    TempSaveData = (AMITSESETUP *)VarGetNvram( VARIABLE_ID_AMITSESETUP, &size );
    if (TempSaveData)
    {
        if ( TempSaveData->EnterWithSysMgmtPsw != gEnterWithSysMgmtPsw )
        {   // Saved value is not equal to need value.
            TempSaveData->EnterWithSysMgmtPsw = gEnterWithSysMgmtPsw ;
            VarSetNvram( VARIABLE_ID_AMITSESETUP, TempSaveData, sizeof(AMITSESETUP));
        }
        if ( TempSaveData->SuperPasswordPresent != gSuperPasswordPresent )
        { // it rarely run, because i think that you rarely set and delete the supervisor password.
            TempSaveData->SuperPasswordPresent = gSuperPasswordPresent ;
            VarSetNvram( VARIABLE_ID_AMITSESETUP, TempSaveData, sizeof(AMITSESETUP));
        }
        MemFreePointer( (VOID **)&TempSaveData ); // //For MemoryLeak
    }
    else
    {
        LEM_DEBUG (( DEBUG_WARN , "WARNING: Unfortunately, VarGetNvram for AMITseSetup FAIL\n" )) ;
    }
#endif
}

/**
  Check if the SMP have been installed.
  You should only you the function in TSE and ESA module, no use it
  in other modules.

  @retval   TRUE    the system management password is installed.
  @retval   FALSE   the system management password is not installed.
**/
BOOLEAN
SMPCheckInstalled (
    VOID
)
{
#if LEM_SMP_SUPPORT
    UINT8       *setup          = NULL ;
    AMITSESETUP *mSysConf       = NULL ;
    UINTN       VarSize         = 0 ;
    CHAR16      *TestPassword ;
    BOOLEAN     SMPInstalled    = FALSE ;
    
    TestPassword = EfiLibAllocateZeroPool (
                    (TsePasswordLength+1)*sizeof(CHAR16) ) ;
    
    GetAMITSEVariable ( &mSysConf , &setup , &VarSize ) ;
    
    if ( (mSysConf != NULL) && (VarSize == sizeof(AMITSESETUP)) )
    {
        MemSet( TestPassword , (TsePasswordLength+1)*sizeof(CHAR16) , 0 );
        if ( EfiCompareMem( TestPassword, mSysConf->SystemPassword, TsePasswordLength * sizeof(CHAR16) ) )
            SMPInstalled = TRUE;
    }
    
    if(setup)
        MemFreePointer( (VOID **)&setup );
    else
        MemFreePointer( (VOID **)&mSysConf );

    MemFreePointer( (VOID **)&TestPassword);

    return SMPInstalled;
#else
    return FALSE ;
#endif
}

/**
  Authenticate the system management password.
  You should only you the function in TSE and ESA module, no use it
  in other modules.
  
  @param[in]    Password    point to the buffer which the system management password
                            stored.
  
  @retval       TRUE        authenticate password, the password is correct.
  @retval       FALSE       authenticate fail, the password is incorrect or not the
                            system management password.
**/
BOOLEAN SMPAuthenticate( CHAR16 *Password )
{
#if LEM_SMP_SUPPORT
    UINT8 *setup = NULL;
    AMITSESETUP *mSysConf = NULL;
    UINTN VarSize = 0;
    CHAR16 *EncPass;
    UINTN   ii;
    BOOLEAN SMPAuthenticated = FALSE;

    GetAMITSEVariable(&mSysConf,&setup,&VarSize);

    if ( ( mSysConf == NULL ) || ( VarSize != sizeof(AMITSESETUP) )
            || !SMPCheckInstalled() )
        return SMPAuthenticated;

    EncPass = EfiLibAllocateZeroPool((TsePasswordLength + 1)*sizeof(CHAR16));

    MemSet( EncPass, (TsePasswordLength + 1)*sizeof(CHAR16), 0 );
    EfiStrCpy( EncPass, Password );
    if (IsPasswordSupportNonCaseSensitive ()) //If admin/user passwords are not encoded then case pbm will arose so avoiding that
    {
        for (ii = 0; ii < TsePasswordLength; ii++)
            Password [ii] = ((Password [ii]>=L'a')&&(Password [ii]<=L'z'))?(Password [ii]+L'A'-L'a'):Password [ii];
    }

    PasswordEncodeHook( EncPass, TsePasswordLength*sizeof(CHAR16));

    if ( ( ! EfiCompareMem( Password, mSysConf->SystemPassword, TsePasswordLength * sizeof(CHAR16) ) ) ||
         ( ! EfiCompareMem( EncPass, mSysConf->SystemPassword, TsePasswordLength * sizeof(CHAR16) ) ) )
    {
        SMPAuthenticated = TRUE;
        gEnterWithSysMgmtPsw = 1 ;
        LEM_DEBUG (( DEBUG_VERBOSE , "Authenticate the SMP successfully, set EnterWithSysMgmtPsw\n" )) ;
    }

    if(setup)
        MemFreePointer( (VOID **)&setup );
    else
        MemFreePointer( (VOID **)&mSysConf );

    MemFreePointer( (VOID **)&EncPass );

    return SMPAuthenticated;
#else
    return FALSE ;
#endif
}

/**
  Get current phase.
  Many functions use CheckSystemPassword function to authenticate the
  password, but i don't know the current phase when the function is invoked.
  If it is the boot authentication, it is not allowed that authenticate with
  the SMP.
  Use global variable gSysMgmtPswCurPhase.
  You should only use the function in TSE and ESA module, no use it in other
  modules.
  
  @return use UINT8 to represent current phase.
  
  @retval 1 current phase is the boot authentication.
**/
UINT8
GetBootPhase (
    VOID
)
{
    LEM_DEBUG (( DEBUG_VERBOSE , "gSysMgmtPswCurPhase(%p)=%d\n" ,
            &gSysMgmtPswCurPhase , gSysMgmtPswCurPhase )) ;
    return gSysMgmtPswCurPhase ;
}

/**
  Set current phase.
  Many functions use CheckSystemPassword function to authenticate the
  password, but the function don't know who invoked it and do special policy.
  Use global variable gSysMgmtPswCurPhase.
  Set 1 to represent that the boot authentication to forbid that authenticate with
  the SMP.
  You should only use the function in TSE and ESA module, no use it in other
  modules.

  @param[in]    BootPhase   The current boot phase when CheckSystemPassword function
                            was invoked.
**/
VOID
SetBootPhase (
    IN  UINT8   BootPhase
)
{
    gSysMgmtPswCurPhase = BootPhase ;
    LEM_DEBUG (( DEBUG_VERBOSE , "gSysMgmtPswCurPhase(%p)=%d\n" ,
            &gSysMgmtPswCurPhase , gSysMgmtPswCurPhase )) ;
}
