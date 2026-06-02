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
#include <SetupVariable.h>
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
    Sync PchBiosLock with OA2 RomHole MFGDone

    @param EFI_RUNTIME_SERVICES    *pRS,
    @param SYSTEM_MANUFACTURER_SETTING     OrgSystemManufacturerSetting,
    @param SYSTEM_MANUFACTURER_SETTING     ModSystemManufacturerSetting
    
    @retval void
    
**/
EFI_STATUS
SyncMFGDone2PchBiosLock(
    EFI_RUNTIME_SERVICES    *pRS,
    SYSTEM_MANUFACTURER_SETTING     OrgSystemManufacturerSetting,
    SYSTEM_MANUFACTURER_SETTING     ModSystemManufacturerSetting
)
{
#if defined BIOS_LOCK_ENABLE
    EFI_STATUS          Status = EFI_SUCCESS;
    PCH_SETUP           PchSetup;
    UINTN               VariableSize = 0;
    UINT32              Attributes = 0;
    UINT8               ModPchBiosLock = ModSystemManufacturerSetting.MFGDone ? 1 : 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SyncMFGDone2PchBiosLock entry ModPchBiosLock = %x \n",ModPchBiosLock));
    
    VariableSize = sizeof(PCH_SETUP);
    Status = pRS->GetVariable( L"PchSetup", &gPchSetupVariableGuid, &Attributes, &VariableSize, &PchSetup );
    if(EFI_ERROR(Status)) return Status;
    if(PchSetup.PchBiosLock == ModPchBiosLock) return EFI_SUCCESS;
    
    PchSetup.PchBiosLock = ModPchBiosLock;
    Status = pRS->SetVariable( L"PchSetup", &gPchSetupVariableGuid, Attributes, VariableSize, &PchSetup );

#endif
    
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
