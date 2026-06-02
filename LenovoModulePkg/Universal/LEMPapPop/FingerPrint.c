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
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\LEMFingerPrintProtocol.h>
#include "PostUnlockPasswordLcl.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

 
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------


/**
    Finger Print Unlock Password
    
    @param IN UINT8 PasswordType
    @param IN UINT8 PasswordType
    @param IN AMITSESETUP *AMITSESetupVar
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
FingerPrintUnlockPassword(
  IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPsw,
  IN UINT8 PasswordType,
  IN AMITSESETUP *AMITSESetupVar
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    BOOLEAN                         IsPasswordMatch = FALSE;    //default
    LEM_FINGER_PRINT_PROTOCOL       *pFingerPrintProtocol = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  FingerPrintUnlockPassword entry \n"));
    
    if(PostUnlockPsw == NULL) return EFI_INVALID_PARAMETER;
    if(
       (PasswordType != LEM_ADMINISTRATOR_PASSWORD)
    && (PasswordType != LEM_POWER_ON_PASSWORD)
      ) return EFI_INVALID_PARAMETER;
    
    
    Status = pBS->LocateProtocol(&gLEMFingerPrintProtocolGuid, NULL, &pFingerPrintProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE ,  "  Locate gLEMFingerPrintProtocolGuid = %r \n", Status));
    if(EFI_ERROR(Status)) return Status;
    
    if(pFingerPrintProtocol->AuthenticationRunCount == 0)
    {
        Status = pFingerPrintProtocol->FingerPrintAuthenticate();
    }
    
    // if have swiped a valid fingerprint
    if(pFingerPrintProtocol->AuthenticateStatus == FP_SWIPE_AUTHENTICATE_PASS)
    {
        if( pFingerPrintProtocol->SuervisorPasswordLength == LEM_PASSWORD_LENGTH )
        {
            if(!MemCmp( (VOID*)AMITSESetupVar->AdminPassword, (VOID*)pFingerPrintProtocol->SuervisorPassword, LEM_PASSWORD_LENGTH ))
            {
                IsPasswordMatch = TRUE;
            }
        }
        
        if( PasswordType == LEM_ADMINISTRATOR_PASSWORD )
        {
            if(PostUnlockPsw->PAP.POPEqualToPAP)
            {
                if( pFingerPrintProtocol->PowerOnPasswordLength == LEM_PASSWORD_LENGTH )
                {
                    if(!MemCmp( (VOID*)AMITSESetupVar->UserPassword, (VOID*)pFingerPrintProtocol->PowerOnPassword, LEM_PASSWORD_LENGTH) )
                    {
                        IsPasswordMatch = TRUE;
                    }
                }
            }
        }
        
        if( PasswordType == LEM_POWER_ON_PASSWORD )
        {
            if( pFingerPrintProtocol->PowerOnPasswordLength == LEM_PASSWORD_LENGTH )
            {
                if(!MemCmp( (VOID*)AMITSESetupVar->UserPassword, (VOID*)pFingerPrintProtocol->PowerOnPassword, LEM_PASSWORD_LENGTH) )
                {
                    IsPasswordMatch = TRUE;
                }
            }
        }
        
        if(!IsPasswordMatch)
        {
            // if swipe the FP but found User password in FP device is not correct , prompt link UI
            pFingerPrintProtocol->LinkSystemPasswordUI();
        }
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  IsPasswordMatch = %x \n", IsPasswordMatch));
    if(IsPasswordMatch)
    {
        // clear FP password buffer
        pFingerPrintProtocol->ClearFingerPrintCriticalBuffer();
        
        return EFI_SUCCESS;
    }
    
    //password not match
    return EFI_UNSUPPORTED;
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
