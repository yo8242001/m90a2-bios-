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
#include <EFI.h>
#include "token.h"
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Include\OA2RomHoleData.h>
#include <Library\OEMEMLib.h>
#include <Protocol\LEMComputraceProtocol.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------


/**
    Sync Cpt RomholeFlag

    @param EFI_RUNTIME_SERVICES    *pRS
    @param SYSTEM_MANUFACTURER_SETTING     OrgSystemManufacturerSetting
    @param SYSTEM_MANUFACTURER_SETTING     ModSystemManufacturerSetting
    
    @retval VOID
    
**/
EFI_STATUS
SyncCptRomholeFlag(
    EFI_RUNTIME_SERVICES    *pRS,
    SYSTEM_MANUFACTURER_SETTING     OrgSystemManufacturerSetting,
    SYSTEM_MANUFACTURER_SETTING     ModSystemManufacturerSetting
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT8               orgMFGDone = OrgSystemManufacturerSetting.MFGDone ? 1 : 0;
    UINT8               orgCmpDisable = OrgSystemManufacturerSetting.CmpDisable ? 1 : 0;
    UINT8               modCmpDisable = ModSystemManufacturerSetting.CmpDisable ? 1 : 0;
    LEM_COMPUTRACE_PROTOCOL     *ComputraceProtocol = NULL;
    
    
    //remove sms bit10 logic
    return EFI_SUCCESS;
    
    
    LEM_DEBUG (( DEBUG_INFO, "[LEM] SyncCptRomholeFlag entry orgMFGDone %x orgCmpDisable %x modCmpDisable %x \n",
            orgMFGDone, orgCmpDisable, modCmpDisable));
    
    if((orgCmpDisable == 1) && (modCmpDisable == 0))
    {
        if(orgMFGDone == 1){    //MFGDone Set
            LEM_DEBUG (( DEBUG_INFO, "  MFGDone set return failed, Otherwise recording actual result \n"));
            return EFI_UNSUPPORTED;
        }
    }
    
    if((orgCmpDisable == 0) && (modCmpDisable == 1))
    {
        Status = pSmst->SmmLocateProtocol (&gLEMComputraceSmmProtocolGuid, NULL, &ComputraceProtocol);
        if(!EFI_ERROR(Status))
        {
            Status = ComputraceProtocol->PermanentlyRemoval(ComputraceProtocol);
            LEM_DEBUG (( DEBUG_INFO, "[LEM] PermanentlyRemoval %r \n",Status));
            
            Status = ComputraceProtocol->SetVariableToPerDis(ComputraceProtocol);
            LEM_DEBUG (( DEBUG_INFO, "[LEM] SetVariableToPerDis %r \n",Status));
            
            Status = ComputraceProtocol->CptSmmSwUnRegister(ComputraceProtocol);
            LEM_DEBUG (( DEBUG_INFO, "[LEM] CptSmmSwUnRegister %r \n",Status));
        }
    }
    
    return EFI_SUCCESS;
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
