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
#include "token.h"
#include "Efi.h"
#include <Pei.h>
#include <AmiPeiLib.h>
#include <AmiLib.h>
#include <Setup.h>
#include <Ppi\MasterBootMode.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_STATUS
SetupLoadDefaultPeiCmosFlag(
    IN EFI_PEI_SERVICES  **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID                         *Ppi
);

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

// Notify list that are installed
static EFI_PEI_NOTIFY_DESCRIPTOR SetupLoadDefaultPeiCmosFlagNotify[] =
{
    {
        EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
        &gEfiPeiMasterBootModePpiGuid,
        SetupLoadDefaultPeiCmosFlag
    }
};

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:    SetupLoadDefaultPeiCmosFlag
    Description:  PPI Notify
        
    @param[in] EFI_PEI_SERVICES  **PeiServices, 
    @param[in] EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    @param[in] VOID                         *Ppi
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
SetupLoadDefaultPeiCmosFlag(
    IN EFI_PEI_SERVICES  **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID                         *Ppi
){
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_BOOT_MODE               BootMode;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SetupLoadDefaultPeiCmosFlag \n"));
    // Get current Boot Mode.
    Status = (*PeiServices)->GetBootMode (PeiServices, &BootMode);
    if(EFI_ERROR(Status)) return Status;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] BootMode = %x \n",BootMode));
    if(BootMode == BOOT_IN_RECOVERY_MODE)
    {
//        IoWrite8(0x72, CMOS_LOAD_DEFAULT_FLAG);
//        IoWrite8(0x73, CMOS_LOAD_DEFAULT_FLAG);
    }
    
    return  Status;
}

/**
    Procedure:    SetupLoadDefaultPeiEntryPoint
    Description:  
        
    @param[in] EFI_FFS_FILE_HEADER       *FfsHeader,
    @param[in] EFI_PEI_SERVICES          **PeiServices
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SetupLoadDefaultPeiEntryPoint(
  IN EFI_FFS_FILE_HEADER       *FfsHeader,
  IN EFI_PEI_SERVICES          **PeiServices
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    Status = (*PeiServices)->NotifyPpi(PeiServices, SetupLoadDefaultPeiCmosFlagNotify);
    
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
