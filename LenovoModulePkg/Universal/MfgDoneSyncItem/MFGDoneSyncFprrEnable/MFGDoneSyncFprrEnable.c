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
#include <Setup.h>
#include <OA2RomHoleData.h>
#include <SetupVariable.h>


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
    Sync FprrEnable with OA2 RomHole MFGDone
    
    @param SYSTEM_MANUFACTURER_SETTING     CurrentSystemManufacturerSetting
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
MFGDoneSyncFprrEnableHook(
    SYSTEM_MANUFACTURER_SETTING     CurrentSystemManufacturerSetting
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    PCH_SETUP           PchSetup;
    UINTN               VariableSize = 0;
    UINT32              Attributes = 0;
    UINT8               MFGDone = CurrentSystemManufacturerSetting.MFGDone ? 1 : 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] MFGDoneSyncFprrEnable entry current MFGDone = %x \n",MFGDone));
    
    VariableSize = sizeof(PCH_SETUP);
    Status = pRS->GetVariable( L"PchSetup", &gPchSetupVariableGuid, &Attributes, &VariableSize, &PchSetup );
    if(EFI_ERROR(Status)) return Status;
    
    if( PchSetup.FprrEnable != MFGDone )
    {
        PchSetup.FprrEnable = MFGDone;
        Status = pRS->SetVariable( L"PchSetup", &gPchSetupVariableGuid, Attributes, VariableSize, &PchSetup );
        LEM_DEBUG (( DEBUG_VERBOSE, "  Update FprrEnable to %x %r \n" ,PchSetup.FprrEnable, Status));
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
