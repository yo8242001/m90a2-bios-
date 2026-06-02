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
#include <Setup.h>
#include <GenericVar.h>
#include <Ppi\ReadOnlyVariable2.h>
#include <Ppi\LEMPostFlagPpi.h>
#include <PEI.h>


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
    This is the entry point into the SyncUpNvramToPostFlag
    subsystem.

        
    @param FfsHeader 
        --  EFI_FFS_FILE_HEADER pointer
    @param PeiServices 
        --  EFI_PEI_SERVICES pointer

    @retval 
        EFI_STATUS (Return Value)
        = EFI_SUCCESS on successful completion
        or valid EFI error code

**/
EFI_STATUS
SyncUpNvramToPostFlagEntryPoint(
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
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SyncUpNvramToPostFlagEntryPoint \n" )) ;
    
    Status = (*PeiServices)->LocatePpi(
                                 PeiServices,
                                 &gEfiLemPostFlagPpiGuid,
                                 0,
                                 NULL,
                                 &LemPostFlagPpi);
    if(EFI_ERROR(Status)) return Status;
    
    Status = (*PeiServices)->LocatePpi(
                                 PeiServices,
                                 &gEfiPeiReadOnlyVariable2PpiGuid,
                                 0,
                                 NULL,
                                 &ReadOnlyVar2);
    if(EFI_ERROR(Status)) return Status;
    
    VariableSize = sizeof(SETUP_DATA);
    Status = ReadOnlyVar2->GetVariable( ReadOnlyVar2, L"Setup",
                               &gSetupGuid, NULL, &VariableSize, &SetupData);
    if(EFI_ERROR(Status)) return Status;
    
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
