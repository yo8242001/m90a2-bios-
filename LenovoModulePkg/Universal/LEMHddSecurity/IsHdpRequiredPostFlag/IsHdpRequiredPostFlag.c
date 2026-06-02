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
// $Header:\LenovoPkg\Universal\LEMHddSecurity\IsHdpNotRequiredPostFlag\IsHdpRequiredPostFlag.c 2014/11/21 17:50:40 $
//
// $Revision: 1 $
//
// $Date: 2013/8/26 15:18:33 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMHddSecurity\IsHdpNotRequiredPostFlag\IsHdpRequiredPostFlag.c $
//
// 1. 2014/11/21 17:50:40
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: IsHdpRequiredPostFlag.c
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
#include <Setup.h>
#include <GenericVar.h>
#include <Ppi\ReadOnlyVariable2.h>
#include <Ppi\LEMPostFlagPpi.h>
#include <PEI.h>
#include <Library\LEMBSPLib.h>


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
    Procedure:  IsHdpRequiredPostFlagEntryPoint
    Description: This Function will store the 
    
    @param[in]EFI_FFS_FILE_HEADER       *FfsHeader,
    @param[in]EFI_PEI_SERVICES          **PeiServices
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
IsHdpRequiredPostFlagEntryPoint(
  IN EFI_FFS_FILE_HEADER       *FfsHeader,
  IN EFI_PEI_SERVICES          **PeiServices
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI     *ReadOnlyVar2 = NULL;
    LEM_POST_FLAG_PPI  *LemPostFlagPpi = NULL;
    EFI_GUID            gSetupGuid = SETUP_GUID;
    UINTN               VariableSize = 0;
    SETUP_DATA          SetupData;
    UINT8               IsHdpRequired = 0;
    
    Status = (*PeiServices)->LocatePpi(
                 PeiServices,
                 &gEfiLemPostFlagPpiGuid,
                 0,
                 NULL,
                 &LemPostFlagPpi
                );
    if(EFI_ERROR(Status)) return Status;
    POST_FLAG_WRITE_MARCO(LemPostFlagPpi, IsHdpRequired, sizeof(UINT8), &IsHdpRequired);

    Status = (*PeiServices)->LocatePpi(
                 PeiServices,
                 &gEfiPeiReadOnlyVariable2PpiGuid,
                 0,
                 NULL,
                 &ReadOnlyVar2
                );
    if(EFI_ERROR(Status)) return Status;

    VariableSize = sizeof(SETUP_DATA);
    Status = ReadOnlyVar2->GetVariable(
                 ReadOnlyVar2,
                 L"Setup",
                 &gSetupGuid,
                 NULL,
                 &VariableSize,
                 &SetupData
             );
    if(EFI_ERROR(Status)) return Status;
    
    IsHdpRequired = SetupData.Require_HDP_On_SystemBoot;
    /*Auto 1;NO 0*/
    POST_FLAG_WRITE_MARCO(LemPostFlagPpi, IsHdpRequired, sizeof(UINT8), &IsHdpRequired);
   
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
