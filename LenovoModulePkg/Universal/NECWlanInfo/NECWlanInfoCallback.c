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
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "minisetup.h"
#include <AutoId.h>
#include <protocol\AMIPostMgr.h>
#include <Protocol\FormBrowser2.h>
#include <Include\GenericVar.h>
#include <Setup.h>
#include <LenovoModulePkg\Universal\NECWlanInfo\NECWlanInfo.h>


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
    NECWlanInfoCallback
        Call back function .

    @param 

    @retval

**/
void NECWlanInfoCallback(	
)
{      
    EFI_STATUS                       Status = EFI_SUCCESS;
    EFI_GUID                         NECWlanDrawPromptProtocolGuid = NEC_WLAN_PROMPT_PROTOCOL_GUID;
    NEC_WLAN_PROMPT_PROTOCOL         *NECWlanPromptProtocol = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM][NECWlanInfo] NECWlanInfoCallback entry \n"));
    
    Status = gBS->LocateProtocol (&NECWlanDrawPromptProtocolGuid, NULL, (VOID **) &NECWlanPromptProtocol);
    if ( EFI_ERROR(Status) ) return;
    
    NECWlanPromptProtocol->DrawPrompt(0,0);
    
    return ;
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
