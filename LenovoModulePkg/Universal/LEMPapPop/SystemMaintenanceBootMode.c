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
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>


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
    Is System Maintenance Boot Mode
    
    @param 
    
    @retval BOOLEAN
      TRUE: Is System Maintenance Boot Mode
      FALSE: Not System Maintenance Boot Mode; default
    
**/
BOOLEAN
IsSystemMaintenanceBootMode(
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT8           MaintenanceBootMode = 0;
    UINTN           VariableSize = 0;
    
    
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable (L"MaintenanceMode",
                      &gLenovoGlobalVariableGuid,
                      NULL,
                      &VariableSize,
                      &MaintenanceBootMode );
    LEM_DEBUG (( DEBUG_ERROR, "  [Maintenance Boot Mode] GetVariable MaintenanceMode %r \n",Status));
    if(!EFI_ERROR(Status) && MaintenanceBootMode)
    {
        LEM_DEBUG (( DEBUG_ERROR, "  Is System Maintenance Boot Mode \n"));
        return TRUE;
    }
    
    LEM_DEBUG (( DEBUG_ERROR, "  Not System Maintenance Boot Mode \n"));
    return FALSE;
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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
