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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include "token.h"
#include <AmiLib.h>
#include <AmiPeiLib.h>
#include "Ppi/LEMPostFlagPpi.h"
#include <Library/LEMBSPLib.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:   LEMBootModeFlagPeiEntryPoint
    Description:  This Function will store the 
    
    @param  EFI_FFS_FILE_HEADER       *FfsHeader,
    @param  EFI_PEI_SERVICES          **PeiServices
    
    @retval  
**/
EFI_STATUS
LEMBBRecoveryPostFlagEntryPoint(
  IN EFI_FFS_FILE_HEADER       *FfsHeader,
  IN EFI_PEI_SERVICES          **PeiServices
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    LEM_POST_FLAG_PPI   *LemPostFlagPpi = NULL;
    BOOLEAN             BbrFailLastTime = FALSE;    //Default : FALSE
    
    
    Status = (*PeiServices)->LocatePpi(
              PeiServices,
              &gEfiLemPostFlagPpiGuid,
              0,
              NULL,
              &LemPostFlagPpi
             );
    if(EFI_ERROR(Status)) return Status;
    
    IoWrite8(0x72, CMOS_RECOVERY_0162_ERROR);
    if(IoRead8(0x73) == CMOS_RECOVERY_0162_ERROR)
        BbrFailLastTime = TRUE;
    
    POST_FLAG_WRITE_MARCO(LemPostFlagPpi, BbrFailLastTime, sizeof(BOOLEAN), &BbrFailLastTime);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] BbrFailLastTime = %x \n",BbrFailLastTime));
    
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
