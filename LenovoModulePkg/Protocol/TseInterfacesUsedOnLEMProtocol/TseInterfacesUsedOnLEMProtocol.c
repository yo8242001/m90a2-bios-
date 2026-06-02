#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Setup.h>
#include "minisetup.h"
#include <Protocol\TseInterfacesUsedOnLEMProtocol.h>


extern BOOLEAN LEMStopTseKeyTimer;
extern EFI_STATUS StopTseKeyTimer();
extern EFI_STATUS StartTseKeyTimer();

#if defined LEM_TSEESA_COMPAT_SUPPORT && LEM_TSEESA_COMPAT_SUPPORT
UINT8 LemPswSetupMessagebox(
    IN  UINT8   MsgBoxType
);
#endif


UINT8 LnvDisplayMsgBoxEx(
    IN  UINT8   MsgBoxType
)
{
#if defined LEM_TSEESA_COMPAT_SUPPORT && LEM_TSEESA_COMPAT_SUPPORT
    return LemPswSetupMessagebox(MsgBoxType);
#endif
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  LnvDisplayMsgBoxEx function fail \n"));
    return 0;
}

/**
    Install gTseInterfacesUsedOnLEMProtocolGuid

    @param 
    
    @retval EFI_STATUS
    
**/
VOID
InstallTseInterfacesUsedOnLEMProtocol(
    VOID
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    EFI_HANDLE                          Handle = NULL;
    TSE_INTERFACES_USED_ON_LEM_PROTOCOL      *pTseInterfacesUsedOnLEMProtocol = NULL;
    
    
    //init to the default value
    LEMStopTseKeyTimer = FALSE;
    
    Status = gBS->AllocatePool(EfiBootServicesData, sizeof(TSE_INTERFACES_USED_ON_LEM_PROTOCOL), (VOID**)&pTseInterfacesUsedOnLEMProtocol);
    if(EFI_ERROR(Status)) return;
    
    pTseInterfacesUsedOnLEMProtocol->StopTseKeyTimer = StopTseKeyTimer;
    pTseInterfacesUsedOnLEMProtocol->StartTseKeyTimer = StartTseKeyTimer;
    pTseInterfacesUsedOnLEMProtocol->DisplayMsgBoxEx = LnvDisplayMsgBoxEx;
    
    //install protocol
    Status = gBS->InstallProtocolInterface (
                        &Handle,
                        &gTseInterfacesUsedOnLEMProtocolGuid, 
                        EFI_NATIVE_INTERFACE,
                        pTseInterfacesUsedOnLEMProtocol
                    );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] Install TseInterfacesUsedOnLEMProtocol %r \n",Status));
    
    return;
}

