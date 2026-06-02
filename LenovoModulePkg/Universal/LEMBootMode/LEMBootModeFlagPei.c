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
// $Header:\LenovoPkg\Universal\LEMBootMode\LEMBootModeFlagPei.c  2015/01/08 17:50:40 $
//
// $Revision: 1 $
//
// $Date: 2013/8/26 15:18:33 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMBootMode\LEMBootModeFlagPei.c $
//
// 1. 2015/01/08 17:50:40

/**
     Name: LEMBootModeFlagPei.c
     Description: 
        
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include "token.h"
#include <AmiLib.h>
#include <AmiPeiLib.h>
#include <GenericVar.h>
#include "Ppi\LEMPostFlagPpi.h"
#include <Setup.h>
#include <Library\LEMBSPLib.h>
#include <Ppi\EndOfPeiPhase.h>

#include <Ppi\ReadOnlyVariable2.h>
#include <LEMBootMode.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_STATUS
LEMBootModeFlagPeiFunction(
    IN EFI_PEI_SERVICES  **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID                         *Ppi
);

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

// Notify list that are installed
static EFI_PEI_NOTIFY_DESCRIPTOR LEMBootModeFlagPeiNotify[] =
{
    {
        EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
        &gEfiEndOfPeiSignalPpiGuid,
        LEMBootModeFlagPeiFunction
    }
};

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
     Procedure:   UpdateLemBootModeWithCrbBootMode
     Description: UpdateLemBootModeWithCrbBootMode
     
     @param  UINT32              *LEMBootMode,
     @param  EFI_BOOT_MODE       *BootMode
     
     @retval    
**/
void
UpdateLemBootModeWithCrbBootMode(
        UINT32              *LEMBootMode,
        EFI_BOOT_MODE       *BootMode
)
{
    if(*BootMode == BOOT_WITH_FULL_CONFIGURATION) *LEMBootMode = BOOT_ON_S5_RESUME;
    if(*BootMode == BOOT_ON_S2_RESUME) *LEMBootMode = BOOT_ON_S2_RESUME;
    if(*BootMode == BOOT_ON_S3_RESUME) *LEMBootMode = BOOT_ON_S3_RESUME;
    if(*BootMode == BOOT_ON_S4_RESUME) *LEMBootMode = BOOT_ON_S4_RESUME;
    if(*BootMode == BOOT_ON_S5_RESUME) *LEMBootMode = BOOT_ON_S5_RESUME;
    if(*BootMode == BOOT_WITH_MINIMAL_CONFIGURATION) *LEMBootMode = BOOT_ON_S5_RESUME;
    
    return;
}
 
/**
     Procedure:   UpdateLemBootModeWithCrbSpecificBootMode
     Description: Update LEMBootMode by CRB BootMode
     
     @param  UINT32              *LEMBootMode,
     @param  EFI_BOOT_MODE       *BootMode
     
     @retval    
**/
void
UpdateLemBootModeWithCrbSpecificBootMode(
        UINT32              *LEMBootMode,
        EFI_BOOT_MODE       *BootMode
)
{
    if(*BootMode == BOOT_ON_FLASH_UPDATE) *LEMBootMode = BOOT_ON_FLASH_UPDATE;
    if(*BootMode == BOOT_IN_RECOVERY_MODE) *LEMBootMode = BOOT_IN_RECOVERY_MODE;
    
    return;
}
 
/**
     Procedure:   LEMBootModeFlagPeiFunction
     Description: PPI Notify
     
     @param IN EFI_PEI_SERVICES  **PeiServices,
            IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
            IN VOID                         *Ppi
     
     @retval    
**/
EFI_STATUS 
LEMBootModeFlagPeiFunction(
    IN EFI_PEI_SERVICES  **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID                         *Ppi
){
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT32              LEMBootModeUpdate;
    UINT32              LEMBootMode = BOOT_ON_S5_RESUME;    //S5 as default
    EFI_BOOT_MODE       BootMode;
    UINT8               WarmResetFlag = 0;
    UINTN               VarSize = 0;
    
    EFI_PEI_READ_ONLY_VARIABLE2_PPI  *ReadOnlyVar2 = NULL;
    LEM_POST_FLAG_PPI   *LemPostFlagPpi = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEMBootModeFlagPeiFunction] entry \n"));
    
    // Get current Boot Mode.
    Status = (*PeiServices)->GetBootMode (PeiServices, &BootMode);
    LEM_DEBUG (( DEBUG_VERBOSE , "  BootMode = %x \n",BootMode));
    if(EFI_ERROR(Status)) return Status;
        
    Status = (*PeiServices)->LocatePpi(
              PeiServices,
              &gEfiLemPostFlagPpiGuid,
              0,
              NULL,
              &LemPostFlagPpi
             );
    if(EFI_ERROR(Status)) return Status;

    // Locate Read Only Variable PPI.
    Status = (*PeiServices)->LocatePpi(
              PeiServices,
              &gEfiPeiReadOnlyVariable2PpiGuid,
              0,
              NULL,
              &ReadOnlyVar2
             );
    if(EFI_ERROR(Status)) return  Status;
            
    //if LEM Boot Mode be update in SMI
    VarSize = sizeof(UINT32);
    Status = ReadOnlyVar2->GetVariable(ReadOnlyVar2,LEMBootModeVarName,
              &gLenovoGlobalVariableGuid,
              NULL,
              &VarSize,
              &LEMBootModeUpdate
             );
    LEM_DEBUG (( DEBUG_INFO , "LEMBootMode variable = %x \n",LEMBootModeUpdate ));
    if(!EFI_ERROR(Status)){
        if(LEMBootModeUpdate == BOOT_ON_S3_RESUME) LEMBootMode = BOOT_ON_S3_RESUME;
        if(LEMBootModeUpdate == BOOT_ON_S4_RESUME) LEMBootMode = BOOT_ON_S4_RESUME;
        if(LEMBootModeUpdate == BOOT_ON_S5_RESUME) LEMBootMode = BOOT_ON_S5_RESUME;
    }

    UpdateLemBootModeWithCrbBootMode(&LEMBootMode, &BootMode);
    LEM_DEBUG (( DEBUG_INFO , "[LEMBootModeFlagPeiFunction] LEMBootMode = %x \n",LEMBootMode ));

#if defined WARM_RESET_FALG_SUPPORT && WARM_RESET_FALG_SUPPORT == 1
    //if warm reset flag set
    VarSize = sizeof(UINT8);
    Status = ReadOnlyVar2->GetVariable(ReadOnlyVar2,LEMWarmResetFlagVarName,
              &gLenovoGlobalVariableGuid,
              NULL,
              &VarSize,
              &WarmResetFlag
             );
    if((!EFI_ERROR(Status)) && WarmResetFlag){
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEMBootModeFlagPeiFunction] BOOT_IN_WARMBOOT_MODE \n" )) ;
        LEMBootMode = BOOT_IN_WARMBOOT_MODE;
    }
#endif
    
    UpdateLemBootModeWithCrbSpecificBootMode(&LEMBootMode, &BootMode);
    POST_FLAG_WRITE_MARCO(LemPostFlagPpi, LEMBootMode, sizeof(UINT32),&LEMBootMode);
    LEM_DEBUG (( DEBUG_INFO , "[LEMBootModeFlagPeiFunction] LEMBootMode = %x \n" , LEMBootMode )) ;
    
    return  Status;
}
 
/**
     Procedure:   LEMBootModeFlagPeiEntryPoint
     Description: This Function will store the 
     
     @param IN EFI_FFS_FILE_HEADER       *FfsHeader,
     @param IN EFI_PEI_SERVICES          **PeiServices
     
     @retval    
**/
EFI_STATUS
LEMBootModeFlagPeiEntryPoint(
  IN EFI_FFS_FILE_HEADER       *FfsHeader,
  IN EFI_PEI_SERVICES          **PeiServices
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    
    
    Status = (*PeiServices)->NotifyPpi(PeiServices, LEMBootModeFlagPeiNotify);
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
