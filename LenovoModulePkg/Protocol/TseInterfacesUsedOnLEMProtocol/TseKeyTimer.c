#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Setup.h>
#include "minisetup.h"


BOOLEAN LEMStopTseKeyTimer = FALSE;

/**
    StopTseKeyTimer

    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
StopTseKeyTimer(
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    
    //Indicate it is the display interface ,and hot keys should't be accepted
    PcdSet8(IsLnvPostDisplayInterface, 1);
    
    if (gKeyTimer)
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] StopTseKeyTimer \n"));
        TimerStopTimer( &gKeyTimer );
        LEMStopTseKeyTimer = TRUE;
    }
    
    return Status;
}

/**
    StartTseKeyTimer

    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
StartTseKeyTimer(
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    
    //display finish, hot keys can be accepted
    PcdSet8(IsLnvPostDisplayInterface, 0);
            
    if(LEMStopTseKeyTimer == TRUE)
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] StartTseKeyTimer \n"));
        InstallKeyHandlers();
        LEMStopTseKeyTimer = FALSE;
    }
    
    return Status;
}

