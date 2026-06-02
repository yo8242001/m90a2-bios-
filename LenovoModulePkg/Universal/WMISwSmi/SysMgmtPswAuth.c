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
  Instances for verify the password.

  @copyright
  Copyright(c) 2019 American Megatrends Software(KunShan) Co.,Ltd.

  The AMI(KunShan) is the acronym of American Megatrends Software(KunShan) Co.,Ltd.
  It will be used in following copyright statement.

  The source code contained or described herein and all documents related to the
  source code ("Material") are owned by AMI(KunShan) or its suppliers or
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

  Unless otherwise agreed by AMI(KunShan) in writing, you may not remove or alter
  this notice or any other notice embedded in Materials by AMI(KunShan) or
  AMI(KunShan)'s suppliers or licensors in any way.

  This file contains a ManufactureLib function declaration and is licensed 
  as such under the terms of your license agreement with AMI(KunShan) or your vendor.
  This file may be modified by the user, subject to the additional terms of the
  license agreement.

**/

#include <Setup.h>
#include <SysMgmtPsw.h>
#include <AssetIDLib.h>

///
/// Prototype
///

// defined in WMISwSmi driver rather than library, need declare it.
EFI_STATUS
WMIPasswordEncode (
    UINT8   *pPasswordBuffer ,
    UINT8   *pHashResult ,
    BOOLEAN EncodeHDP
    ) ;

///
/// Declaration
///
extern UINT64       PapRetryTimes ;
extern BOOLEAN      PapInSystem ;
extern AMITSESETUP  AMITSESetupVar ;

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
)
{
    EFI_STATUS  Status = EFI_ABORTED ;
    UINT8       *pValue ;
    UINTN       i ;
    UINT8       HashResult[ASSETID_PW_LENGTH+1] ;

    if ( !PapInSystem )
    {
        LEM_DEBUG (( DEBUG_WARN , "The Supervisor Password is not present\n" )) ;
        return EFI_NOT_READY ;
    }

    if (LenPwdSmmRead->PAPRetryCount >= LenPwdSmmRead->PAPMaximumRetryCount)
    {
        AcpiWmio->PAR0 = WmiPasswordRetryCountExceeded ;
        return EFI_ABORTED ;
    }

    pValue = (UINT8*)AMITSESetupVar.AdminPassword ;

    for ( i=0; i<sizeof(AcpiWmio->WPAP); i++ )
        if(AcpiWmio->WPAP[i]) break ;
    if ( i == sizeof(AcpiWmio->WPAP) ) {
        LEM_DEBUG (( DEBUG_WARN , "The user input empty supervisor password\n" )) ;
        return EFI_ABORTED ;
    }

    Status = WMIPasswordEncode ( AcpiWmio->WPAP , HashResult , FALSE ) ;
    if ( Status!=EFI_SUCCESS ) return  Status ;
    
    for ( i=0; i<ASSETID_PW_LENGTH; i++)
    {
        if( pValue[i] != HashResult[i] )
        {
            PapRetryTimes ++ ;
            LenPwdSmmRead->PAPRetryCount += 1 ;
            if ( LenPwdSmmRead->PAPRetryCount >=
                    LenPwdSmmRead->PAPMaximumRetryCount )
                AcpiWmio->PAR0 = WmiPasswordRetryCountExceeded;
            return EFI_ABORTED ;
        }
    }
    PapRetryTimes = 0 ;
    LenPwdSmmRead->PAPRetryCount = 0 ;

    return EFI_SUCCESS ;
}
