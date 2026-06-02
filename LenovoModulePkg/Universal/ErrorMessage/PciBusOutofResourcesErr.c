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
// $Header:\LenovoPkg\Universal\ErrorMessage\PciBusOutofResourcesErr.c   2015/10/13 15:49:11 $
//
// $Revision: 1 $
//
// $Date:2015/10/13 15:49:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ErrorMessage\PciBusOutofResourcesErr.c $
//
// 1. 2015/10/13 15:49:11$
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: PciBusOutofResourcesErr.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\LEMErrorMessage.h>
#include <GenericVar.h>
#include <Library\OEMEMLib.h>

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
    Procedure:    CheckPciBusOutofResourcesError
    Description:  Error detection check if DXE_PCI_BUS_OUT_OF_RESOURCES
        
    @param[in]UINT16 ErrorNumber
    
    @retval VOID
    
**/
VOID CheckPciBusOutofResourcesError(
    IN UINT16 ErrorNumber
)
{
    POST_ERROR_LEVEL    ErrorLevel;
    
    GetSetMatchedErrorLevelFromTable(ErrorNumber, TRUE, &ErrorLevel); //Get
    
    AddErrorMessageToList(ErrorNumber, ErrorLevel, NULL);
    
#if ERROR_LOG_SUB_FUNCTION
//Add Event Log Function >>>>
    LenovoELogStatusCodeReportWorker(39);
    LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 39, 0, NULL, NULL); 
//Add Event Log Function <<<<
#endif
    
    return ;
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
