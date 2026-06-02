//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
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
// $Header:\WarmResetFlag\WarmResetFlagPost\WarmResetFlagPei.c  2014/4/8 17:50:40  DerekLun $
//
// $Revision: 1 $
//
// $Date: 2013/8/26 15:18:33 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\WarmResetFlag\WarmResetFlagPost\WarmResetFlagPei.c $
//
// 1. 2013/8/26 15:18:39	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: WarmResetFlagPei.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include "token.h"
#include <AmiLib.h>
#include <AmiPeiLib.h>
#include <GenericVar.h>
#include "Ppi\LEMPostFlagPpi.h"
#include "Ppi\ReadOnlyVariable.h"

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
    Procedure:    WarmResetFlagPeiEntryPoint
    Description:  This Function will store the warm reset flag. 
        
    @param[in] EFI_FFS_FILE_HEADER       *FfsHeader,
    @param[in] EFI_PEI_SERVICES          **PeiServices
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
WarmResetFlagPeiEntryPoint(
  IN EFI_FFS_FILE_HEADER       *FfsHeader,
  IN EFI_PEI_SERVICES          **PeiServices
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_PEI_READ_ONLY_VARIABLE_PPI	* ReadOnlyVariable = NULL;
    LEM_POST_FLAG_PPI  * LemPostFlagPpi = NULL;
    UINTN   VariableSize;
    UINT8   WarmResetFlag;
    BOOLEAN  LastIsWarmReset = FALSE;
    
    Status = (*PeiServices)->LocatePpi(
              PeiServices,
              &gEfiLemPostFlagPpiGuid,
              0,
              NULL,
              &LemPostFlagPpi
             );
    if(EFI_ERROR(Status))   return  Status;
        
    POST_FLAG_WRITE_MARCO(LemPostFlagPpi, LastIsWarmReset, sizeof(BOOLEAN), &LastIsWarmReset);

    
    Status = (*PeiServices)->LocatePpi(
              PeiServices,
              &gEfiPeiReadOnlyVariablePpiGuid,
              0,
              NULL,
              &ReadOnlyVariable		
             );
    if(EFI_ERROR(Status))   return  Status;
    
    VariableSize = sizeof(UINT8);
    Status = ReadOnlyVariable->PeiGetVariable(
              PeiServices,
              LEMWarmResetFlagVarName,
              &gLenovoGlobalVariableGuid,
              NULL,
              &VariableSize,
              &WarmResetFlag
             );
    if(EFI_ERROR(Status))   return  Status;
    
    if(WarmResetFlag){
        LastIsWarmReset = TRUE;       
        POST_FLAG_WRITE_MARCO(LemPostFlagPpi, LastIsWarmReset, sizeof(BOOLEAN), &LastIsWarmReset);
    }
                                                        
    return  Status;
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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
