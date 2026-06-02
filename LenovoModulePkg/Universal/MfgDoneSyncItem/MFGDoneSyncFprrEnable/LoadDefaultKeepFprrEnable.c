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


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
#ifdef TSE_FOR_APTIO_4_50
extern BOOLEAN gBrowserCallbackEnabled;
#else
BOOLEAN gBrowserCallbackEnabled = FALSE;
#endif //#ifndef TSE_FOR_APTIO_4_50
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

/**
    Get FprrEnable Value In NVRAM

    @param UINT8 *FprrEnable
    
    @retval VOID
    
**/
VOID
GetFprrEnableValueInNvram(
  UINT8 *FprrEnable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    PCH_SETUP                   *PchSetup = NULL;
    UINTN                       VarSize = sizeof(PCH_SETUP);
    UINT32                      Attributes = 0;
    
    
    Status = pBS->AllocatePool(EfiBootServicesData, VarSize, &PchSetup);
    if(EFI_ERROR(Status)) return;
    
    Status = pRS->GetVariable ( L"PchSetup", &gPchSetupVariableGuid, &Attributes, &VarSize, PchSetup);
    
    *FprrEnable = PchSetup->FprrEnable;
    
    if(PchSetup) pBS->FreePool(PchSetup);
    
    return;
}

/**
    Keep FprrEnable when Setup F10 LoadDefault

    @param 
    
    @retval VOID
    
**/
VOID
LoadDefaultKeepFprrEnable()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    PCH_SETUP                   *PchSetup = NULL;
    UINTN                       VarSize = sizeof(PCH_SETUP);
    UINT32                      Attributes = 0;
    UINT8                       OrgFprrEnable;
    
    BOOLEAN     tmpBrowserCallbackEnabled = gBrowserCallbackEnabled;
    gBrowserCallbackEnabled = TRUE;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] LoadDefaultKeepFprrEnable entry \n"));
    
    Status = pBS->AllocatePool(EfiBootServicesData, VarSize, &PchSetup);
    if(EFI_ERROR(Status)) goto Exit;
    
    Status = HiiLibGetBrowserData(&VarSize, PchSetup, &gPchSetupVariableGuid, L"PchSetup" );
    GetFprrEnableValueInNvram(&OrgFprrEnable);
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] PchSetup->FprrEnable = %x, OrgFprrEnable = %x \n",PchSetup->FprrEnable, OrgFprrEnable));
    if(PchSetup->FprrEnable == OrgFprrEnable) goto Exit;
    
    PchSetup->FprrEnable = OrgFprrEnable;
    Status = HiiLibSetBrowserData(VarSize, PchSetup, &gPchSetupVariableGuid, L"PchSetup");
    
Exit:
    if(PchSetup) pBS->FreePool(PchSetup);
    
    gBrowserCallbackEnabled = tmpBrowserCallbackEnabled;
    
    return;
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
