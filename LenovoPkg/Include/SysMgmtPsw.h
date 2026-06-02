/**
  Define the macros, struct, and so on.
  Declare the function, global variables which used to implement the system management password.

**/

#ifndef __SYS_MGMT_PSW__
#define __SYS_MGMT_PSW__

#include <LenovoModulePkg\Universal\WMISwSmi\WMISwSmi.h> // for use ACPI_WMI_OperationRegion structure.
#include <Protocol\LEMPasswordStoreProtocol.h> // for use LEM_PASSWORD_SMM_READ_PROTOCOL structure.

///
/// Macros Definitions
///
#define WMI_SMP_MASK    (1 << 4)        ///< the mask is used to set the system management password
                                        ///< requirement

#define WMI_SET_SMP     (1 << 4)        ///< When request to set the system management password,
                                        ///< set the flag to this, the consumer will set the
                                        ///< system management password according this requirement.

#define WMI_CHG_SMP                     ///< When request to change the system management password,
                                        ///< set the flag to this, the consumer will change the
                                        ///< system management password according this requirement.
                                        ///< the flag not used temporarily.

///
/// Declare global variables
///
extern  BOOLEAN     SMPCheckStatus ; // save the SMP status.

///
/// Struct Definitions
///
typedef struct
_ACL_VAR_MEM_ITEM {
    CHAR16      *Name ;     /// The variable name
    EFI_GUID    Guid ;      /// The GUID
    UINT16      Offset ;    /// The offset
} ACL_VAR_MEM_ITEM ;

///
/// Functions Declarations
///

/**
  Authenticate the supervisor password, it will only check the supervisor password.
  The function is only used in WMI and should be invoked by other component.

  @param[in, out]   LenPwdSmmRead   the protocol record the password information.
  @param[in, out]   AcpiWmio        the pointer where the WMI context reside in.

  @retval EFI_NOT_READY The supervisor password haven't been installed in the system.
  @retval EFI_ABORTED The tried count exceed the maximum count.
  @retval EFI_ABORTED The user input empty supervisor.
**/
EFI_STATUS
AuthSupervisorPsw (
    IN OUT  LEM_PASSWORD_SMM_READ_PROTOCOL  *LenPwdSmmRead ,
    IN OUT  ACPI_WMI_OperationRegion        *AcpiWmio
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
    ) ;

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
    ) ;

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
    ) ;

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
    ) ;

/**
  Check the buffer which store the input old password.

  @param[in]   AcpiWmio        the pointer where the WMI context reside in.

  @retval TRUE if the the user input the empty original password.
  @retval FALSE if the user input a no empty original password.
**/
BOOLEAN
EmptyOldPsw (
    IN  ACPI_WMI_OperationRegion    *AcpiWmio
    ) ;

/**
  Get the flag that if it is allowed that clear the super password through the jumper.
  It is invoked by the AssetID recovery function.
  It is should only used during the DXE phase.
  Use the global variable pRS.
**/
BOOLEAN
SmpAllowPhyResetSuperPsw (
    VOID
    ) ;

/**
  Set the presence about the supervisor password.
  Use the global variable gSuperPasswordPresent to implement it.
  You should only you the function in TSE and ESA module, no use it
  in other modules.
**/
VOID
SetSuperPasswordPresent (
    VOID
    ) ;

/**
  Set the privilege that enter with the system management password.
  Use the global variable gEnterWithSysMgmtPsw to implement it.
  You should only you the function in TSE and ESA module, no use it
  in other modules.

  @retval   TRUE    if enter with the system management password.
                    the value is used to passed to SetPasswordType function 
                    to set privilege.
**/
BOOLEAN
SetEnterWithSysMgmtPsw (
    VOID
    ) ;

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
    ) ;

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
    ) ;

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
BOOLEAN
SMPAuthenticate (
    IN CHAR16 *Password
    ) ;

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
    ) ;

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
    ) ;

#endif // end the __SYS_MGMT_PSW__
