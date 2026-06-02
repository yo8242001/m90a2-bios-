//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Universal\LEMSecureFlash\LEMSAPAMLock\LEMSAPAMLock.c  2015/01/10 17:28:17  $
//
// $Revision: 1 $
//
// $Date:  2015/01/10 17:28:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMSecureFlash\LEMSAPAMLock\LEMSAPAMLock.c $
//
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LEMSAPAMLock.c
//
// Description: 
//   
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include "token.h"
#include <AmiDxeLib.h>
#include <GenericVar.h>

#include <Protocol\LegacyBiosExt.h>
#include "..\..\..\..\LenovoModulePkg\Universal\uefiDMBM\uefiDMBM.h"
#include <Library/PciLib.h>

#if defined LEGACY_TO_EFI_DEFAULT && LEGACY_TO_EFI_DEFAULT
#ifndef LTEB_GUID
#define LTEB_GUID  \
    {0xC8BCA618, 0xBFC6, 0x46B7, 0x8D, 0x19, 0x83, 0x14, 0xE2, 0xE5, 0x6E, 0xC1}
#endif
#endif  //#if defined LEGACY_TO_EFI_DEFAULT && LEGACY_TO_EFI_DEFAULT

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
BOOLEAN     SkipSAPAMLock = FALSE;
#define     LEM_R_SA_PAM0      0x80

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

/**
  This function locks the PAM register as part of the SA Security requirements.
**/
VOID
EFIAPI
SaPamLock (
  IN EFI_EVENT Event,
  IN VOID      *Context
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT32      Data32_SA_PAM0;
    UINT8       DMBMHOTKey;
    UINTN       VariableSize;
    
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable(
            L"DMBMHOTKey",
            &gLenovoDmVariableGuid,
            NULL,
            &VariableSize,
            &DMBMHOTKey
            );
    if(EFI_ERROR(Status)) DMBMHOTKey = 0;
    //00H: boot to normal OS
    //06H: boot to Numeral  household appliances
    //08H: boot to LEOS
    //0AH: boot to LEOS, Blue Button is pressed
    //0CH: boot to One-key anti-virus
    //0DH: boot to Driver install
    //0FH: boot to call One Key Recovery function
    //10H: boot to Lenovo Management Solution
    if((DMBMHOTKey == 0x06 || DMBMHOTKey == 0x08 || DMBMHOTKey == 0x0A || 
        DMBMHOTKey == 0x0C || DMBMHOTKey == 0x0D || DMBMHOTKey == 0x0F || DMBMHOTKey == 0x10) &&
       SkipSAPAMLock)
      return;
    
    Data32_SA_PAM0 = PciRead32(PCI_LIB_ADDRESS(0, 0, 0, LEM_R_SA_PAM0));
    Data32_SA_PAM0 |= BIT00;
    PciWrite32 (PCI_LIB_ADDRESS(0, 0, 0, LEM_R_SA_PAM0), Data32_SA_PAM0);
    
    return;
}
 
/**
    Procedure:   LemSkipSAPAMLockFun
    Description: 
    
    @param[in] EFI_EVENT    Event,
    @param[in] VOID         *Context
    
    @retval   

**/
VOID LemSkipSAPAMLockFun(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    SkipSAPAMLock = TRUE;
    
    return;
}

#if defined LEGACY_TO_EFI_DEFAULT && LEGACY_TO_EFI_DEFAULT
 
/**
    Procedure:   SkipSAPAMLockRestoreDefault
    Description: 
    
    @param[in] EFI_EVENT    Event,
    @param[in] VOID         *Context
    
    @retval   

**/
VOID SkipSAPAMLockRestoreDefault(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    SkipSAPAMLock = FALSE;
    
    return;
}
#endif  //#if defined LEGACY_TO_EFI_DEFAULT && LEGACY_TO_EFI_DEFAULT
 
/**
    Procedure:   LEM_SA_PAM_LOCK
    Description: 
    
    @param[in] 
    
    @retval   

**/
VOID
LEM_SA_PAM_LOCK()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_EVENT   AmiEvent;
    VOID        *NotifyReg;

    Status = pBS->CreateEvent (
                    EVT_NOTIFY_SIGNAL,
                    TPL_CALLBACK,
                    SaPamLock,
                    NULL,
                    &AmiEvent
                    );
    ASSERT_EFI_ERROR (Status);

    Status = pBS->RegisterProtocolNotify (
                    &gAmiLegacyBootProtocolGuid,
                    AmiEvent,
                    &NotifyReg
                    );
    ASSERT_EFI_ERROR (Status);    

    return;
  }
 
/**
    Procedure:   LEMSAPAMLockEntryPoint
    Description:  
    
    @param[in]EFI_HANDLE           ImageHandle
    @param[in]EFI_SYSTEM_TABLE    *SystemTable

    @retval  EFI_STATUS

**/
EFI_STATUS LEMSAPAMLockEntryPoint(
  IN EFI_HANDLE         ImageHandle,
  IN EFI_SYSTEM_TABLE   *SystemTable 
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    EFI_EVENT       Event;
    VOID            *pRegistration;
//    CPU_FAMILY      CpuFamilyId;
#if defined LEGACY_TO_EFI_DEFAULT && LEGACY_TO_EFI_DEFAULT
    EFI_GUID        pLTEBGuid = LTEB_GUID;  
    EFI_EVENT       pLTEBEvent;
#endif  //#if defined LEGACY_TO_EFI_DEFAULT && LEGACY_TO_EFI_DEFAULT
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
//    CpuFamilyId = GetCpuFamily();
    
//    if((CpuFamilyId == EnumCpuBdw) || (CpuFamilyId == EnumCpuBcw)){
        LEM_SA_PAM_LOCK();
//    }
    
    Status = RegisterProtocolCallback(
            &gLenovoSkipSAPAMLockGuid,
            LemSkipSAPAMLockFun,
            NULL, &Event, &pRegistration
    );
    
#if defined LEGACY_TO_EFI_DEFAULT && LEGACY_TO_EFI_DEFAULT
    //Restore SkipSAPAMLock when LegacyToEfi function support
    Status = pBS->CreateEventEx( EVT_NOTIFY_SIGNAL,
            TPL_CALLBACK,
            SkipSAPAMLockRestoreDefault,
            NULL,
            &pLTEBGuid,
            &pLTEBEvent);
#endif  //#if defined LEGACY_TO_EFI_DEFAULT && LEGACY_TO_EFI_DEFAULT
    
    return EFI_SUCCESS;
}
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
