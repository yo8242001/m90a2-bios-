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


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
#ifdef TSE_FOR_APTIO_4_50
extern BOOLEAN gBrowserCallbackEnabled;
#else
BOOLEAN gBrowserCallbackEnabled = FALSE;
#endif //#ifndef TSE_FOR_APTIO_4_50
extern SETUP_DATA                  *SetupDataBfF9; 
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

/**
    Keep ComputraceAction when Setup F10 LoadDefault

    @param 
    
    @retval VOID
    
**/
VOID
LoadDefaultKeepComputraceItem()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    SETUP_DATA                  *SetupData = NULL;
    UINTN                       SetupVarSize = sizeof(SETUP_DATA);
    EFI_GUID                    SetupGuid = SETUP_GUID;
    
    BOOLEAN     tmpBrowserCallbackEnabled = gBrowserCallbackEnabled;
    gBrowserCallbackEnabled = TRUE;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "LoadDefaultKeepComputraceItem Come\n"));
    Status = pBS->AllocatePool(EfiBootServicesData, SetupVarSize, &SetupData);
    if(EFI_ERROR(Status)) goto Exit;
    
    Status = HiiLibGetBrowserData(&SetupVarSize, SetupData, &SetupGuid, L"Setup" );    
    
    if(SetupDataBfF9->ComputraceAction == 2 ) SetupData->ComputraceAction = 2;
      
    Status = HiiLibSetBrowserData(SetupVarSize, SetupData, &SetupGuid, L"Setup");
    
Exit:
    if(SetupData)
        pBS->FreePool(SetupData);
    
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
