//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include "AutoId.h"
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "minisetup.h"
#include <LEMTseEsa.h>
#include <Library\OEMEMLib.h>
#include <Library\LnvBeepLib.h>
#include <Protocol\AMIPostMgr.h>
#include <GenericVar.h>

static  EFI_GUID    AmiPostManagerProtocolGuid = AMI_POST_MANAGER_PROTOCOL_GUID;

//LEMTseEsa\LEMTse\time.c
VOID gTimeRedirection(VOID)
{
    return;
}
//LEMTseEsa\LEMTse\Date.c
VOID gDateredirection(VOID)
{
    return;
}
//LEMTseEsa\LEMTse\page.c
VOID gPageredirection(VOID)
{
    return;
}

//LEMTseEsa\LEMTse\PopupEdit.c
VOID LEMInvalidActionHook(VOID)
{
    /// Call the Invalid action function (Ex: Beep )
    LemBeep(NULL,1,2,50000);

}
//OemExBootOrder\OemExBootOrderSetup.c
VOID OemExBootOrderLoadedConfigDefaults(VOID)
{

}
VOID OemExBootOrderSavedConfigChanges(VOID)
{
}

