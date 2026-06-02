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
#include <token.h>
#include <Efi.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Library\ManufactureLib.h>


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
    Is LEMManufacturingMode
        Return the manufacture mode flag
        amide /ss /sp
    
    @param
    
    @retval BOOLEAN
    
**/
static
BOOLEAN IsLEMManufacturingMode()
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT8           MfgFlag = 0;
    UINTN           VariableSize = sizeof(UINT8);
    EFI_GUID        gEfiManufactureModeVarGuid = EFI_MANUFACTURE_MODE_VAR_GUID;
    
    
    //get smbios MFG flag
    Status = pRS->GetVariable(ManufactureModeVarName, &gEfiManufactureModeVarGuid, NULL, &VariableSize, &MfgFlag);
    if(!EFI_ERROR(Status))
    {
        if(MfgFlag) return TRUE;
    }
    
    return FALSE;
}

/**
    Force Image Always Execute
    
    @param
    
    @retval BOOLEAN
    
**/
BOOLEAN
LnvSecureBootSecurityStubForceImageAlwaysExecute(
)
{
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] LnvSecureBootSecurityStubForceImageAlwaysExecute start \n"));
    
    //skip secure boot when Manufacturing Mode (AMIDE /SS /SP as default)
    //add MFGDone check as Lenovo Fisher's request
    if(IsLEMManufacturingMode() && !MtpCheckssBit(5)) return TRUE;
    
    return FALSE;   //default
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
