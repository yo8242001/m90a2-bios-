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
    Sync BiosGuard with OA2 RomHole MFGDone
    
    @param SYSTEM_MANUFACTURER_SETTING     CurrentSystemManufacturerSetting
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SyncMFGDone2BiosGuard(
    SYSTEM_MANUFACTURER_SETTING     CurrentSystemManufacturerSetting
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    SETUP_DATA          gSetupData;
    EFI_GUID            gEfiSetupGuid = SETUP_GUID;
    UINTN               VariableSize = 0;
    UINT32              Attributes = 0;
    UINT8               MFGDone = CurrentSystemManufacturerSetting.MFGDone ? 1 : 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SyncMFGDone2BiosGuard entry current MFGDone = %x \n",MFGDone));
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup", &gEfiSetupGuid, &Attributes, &VariableSize, &gSetupData );
    if(EFI_ERROR(Status)) return Status;
    
    if( gSetupData.BiosGuard != MFGDone )
    {
        gSetupData.BiosGuard = MFGDone;
        Status = pRS->SetVariable( L"Setup", &gEfiSetupGuid, Attributes, VariableSize, &gSetupData );
        LEM_DEBUG (( DEBUG_VERBOSE, "  Update BiosGuard to %x %r \n" ,gSetupData.BiosGuard, Status));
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
