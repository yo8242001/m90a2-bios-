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
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:LenovoPkg\Universal\SwSmi\BiosSwSmi\534D0140\CheckPassword.c   2013/8/16 13:33:33    Cliff $
//
// $Revision: 1
//
// $Date:2013/8/16 13:33:33
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\SwSmi\BiosSwSmi\534D0140\CheckPassword.c
//
// 1.  2013/8/16 13:33:33    Cliff
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: CheckPassword.c
//
// Description: 
//        
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Efi.h>
#include <Token.h>
#include <AmiVfr.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <AssetIdLib.h>
#include "BiosSwSmiCommon.h"
#include <LemProductType.h>
#include <Protocol/OemSwSmiDispatchProtocol.h>
#include <Protocol\LEMPasswordStoreProtocol.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
UINT8    RetryCount = 0;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------


/**
    Procedure:   ChekckPSWRetryCount
    Description: check password retry count 
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
    
    @retval EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
            
**/EFI_STATUS
ChekckPSWRetryCount(
    IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINTN       VarSize = 0;
    UINT8       SysPwdInvalidError = 0x03;
    BOOLEAN     Report0199Error = TRUE;
    UINT8 ProductType;
    LEM_PASSWORD_SMM_READ_PROTOCOL *LenovoPswSmmReadProtocol = NULL;
    UINT32      PAPPOPInstalled = 0;
    BOOLEAN     RetryCountExceed = FALSE;
    
    
    LEM_GET_PRODUCT_TYPE(&ProductType);

    if(ProductType == LNV_PRODUCT_CONSUMER)  Report0199Error = FALSE;  //LBG Consumer don't need 0199 error.
    
    Status = pSmst->SmmLocateProtocol (&gLemPasswordSmmStoreProtocolGuid, NULL, &LenovoPswSmmReadProtocol);
    if(EFI_ERROR(Status)) return Status;
    
//    if(LenovoPswSmmReadProtocol) RetryCount = LenovoPswSmmReadProtocol->SMIPasswordRetryCount;
    PAPPOPInstalled = LenovoPswSmmReadProtocol->PAPPOPCheckInstalled();
    
    if(PAPPOPInstalled & LEM_ADMINISTRATOR_PASSWORD){
        if(LenovoPswSmmReadProtocol->PAPRetryCount >= LenovoPswSmmReadProtocol->PAPMaximumRetryCount) RetryCountExceed = TRUE;
    }else if(PAPPOPInstalled & LEM_POWER_ON_PASSWORD){
    //    New password require no verify POP
    //    if(LenovoPswSmmReadProtocol->POPRetryCount >= LenovoPswSmmReadProtocol->POPMaximumRetryCount) RetryCountExceed = TRUE;
    }
    
//    if( RetryCount >= 3)
    if( RetryCountExceed)
    {
        pOemSwSmiCpuState->RegEAX |= (BIT1 | BIT30);
        if(Report0199Error)
        {
            VarSize = sizeof(UINT8);
            Status = pRS->SetVariable(
                            L"SysPwdInvalidError",
                            &gLenovoGlobalVariableGuid,
                            EFI_VARIABLE_NON_VOLATILE | \
                            EFI_VARIABLE_BOOTSERVICE_ACCESS | \
                            EFI_VARIABLE_RUNTIME_ACCESS,
                            VarSize,
                            &SysPwdInvalidError
                        );
        }
        Status = EFI_ACCESS_DENIED;
    }
    else
    {
        Status = CheckInputPassword(pOemSwSmiCpuState);
        if(EFI_ERROR(Status))
        {
            if(PAPPOPInstalled & LEM_ADMINISTRATOR_PASSWORD){
                LenovoPswSmmReadProtocol->PAPRetryCount += 1;
            }else if(PAPPOPInstalled & LEM_POWER_ON_PASSWORD){
            // New password require no verify POP
            //    LenovoPswSmmReadProtocol->POPRetryCount += 1;
            }
            
            RetryCount++;
            pOemSwSmiCpuState->RegEAX |= (BIT0 | BIT30);
        }
        else{
            if(PAPPOPInstalled & LEM_ADMINISTRATOR_PASSWORD){
                LenovoPswSmmReadProtocol->PAPRetryCount = 0;
            }else if(PAPPOPInstalled & LEM_POWER_ON_PASSWORD){
            // New password require no verify POP
            //    LenovoPswSmmReadProtocol->POPRetryCount = 0;
            }
    
            RetryCount = 0;
        }
    }
//    if(LenovoPswSmmReadProtocol) LenovoPswSmmReadProtocol->SMIPasswordRetryCount = RetryCount;
    
    return Status;
}
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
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
