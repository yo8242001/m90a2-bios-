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
// $Header:LenovoPkg\Universal\ErrorMessage\UnauthorBIOSUpdateSetFlag.c  2013/5/6 09:19:26 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/11/6 09:19:29  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\ErrorMessage\UnauthorBIOSUpdateSetFlag.c$
//
// 1. 2013/11/6 09:19:29 $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: UnauthorBIOSUpdateSetFlag.c
//
// Description: 
//       
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\LEMErrorMessage.h>
#include <AssetIDLib.h>
#include <Setup.h>
#include <Include\LmTSECallback.h>
#include <Include\GenericVar.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static UINT32       InSmiflashFlag = 0;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:    BeforeSetAfuFlag
    Description:  Set before afu Flag. 
        
    @param[in]VOID
    
    @retval VOID
    
**/
VOID
BeforeSetAfuFlag (VOID)
{
    InSmiflashFlag = 0x50494D41;
}

/**
    Procedure:    AfterSetAfuFlag
    Description:  Set Afu Flag. 
        
    @param[in]VOID
    
    @retval VOID
    
**/
VOID
AfterSetAfuFlag (VOID)
{
    UINT8       UnauthorBIOSUpdatedFlag = 0;

    if(InSmiflashFlag == 0x50494D41) {
        pRS->SetVariable(
            L"UnauthorBIOSUpdated",
            &gLenovoGlobalVariableGuid,
            EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS,
            sizeof(UINT8),
            &UnauthorBIOSUpdatedFlag
            );
        InSmiflashFlag = 0;
    }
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
