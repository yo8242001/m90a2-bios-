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
// $Header:\LenovoPkg\Universal\DMBM\DMBMPei.c   2014/4/15 11:00:34    DerekLun $
//
// $Revision: 1 $
//
// $Date: 2014/4/15 11:00:40  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\DMBM\DMBMPei.c $
//
// 1. 2014/4/15 11:00:52	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: DMBMPei.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <AmiPeiLib.h>
#include <Token.h>
#include <AmiLib.h>
#include <Library\LEMCSPLib.h>
#include <Ppi\MiscFunctionPortingPpi.h>

/**
    Procedure:   DMBMPeiClearCmosPara
    Description:   
    
    @param[in]EFI_FFS_FILE_HEADER       *FfsHeader,
    @param[in]EFI_PEI_SERVICES          **PeiServices
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DMBMPeiClearCmosPara(
  IN EFI_FFS_FILE_HEADER       *FfsHeader,
  IN EFI_PEI_SERVICES          **PeiServices
  )
{
  EFI_STATUS Status = EFI_SUCCESS;
  BOOLEAN CheckCMOSFlag = FALSE;
  MISC_FUNCTION_PORTING_PPI *pMiscFunctionPortingPpi;
  
  Status = (*PeiServices)->LocatePpi(PeiServices,
                                     &gMiscFunctionPortingPpiGuid,
                                     0,
                                     NULL,
                                     &pMiscFunctionPortingPpi);
  if(!EFI_ERROR(Status))
      Status = pMiscFunctionPortingPpi->EnhanceCheckCmos(&CheckCMOSFlag);

  if(CheckCMOSFlag) {
      //clear cmos para
      IoWrite8(0x70, CMOS_PARA_OFFSET);
      IoWrite8(0x71, 0x00);
  }
  return Status;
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
