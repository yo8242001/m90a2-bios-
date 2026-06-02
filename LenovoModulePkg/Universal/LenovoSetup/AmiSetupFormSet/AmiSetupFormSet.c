#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Setup.h>
#include <Protocol\SimpleTextInEx.h>
#include <Protocol\RomHoleReplacementProtocol.h>


#define EFI_AMI_SETUP_FORMSET_VALID_GUID \
  {0x6eb84b2d, 0xab4c, 0x4e29, 0xb6, 0xbe, 0xf2, 0x50, 0x44, 0x2c, 0x43, 0x32}

//defined in \AmiTsePkg\EDK\MiniSetup\BootOnly\minisetup.h
extern EFI_BOOT_SERVICES      *gBS;
extern EFI_SYSTEM_TABLE       *gST;
extern EFI_RUNTIME_SERVICES   *gRT;

#ifdef TSE_FOR_APTIO_4_50
extern BOOLEAN gBrowserCallbackEnabled;
#else
BOOLEAN gBrowserCallbackEnabled = FALSE;
#endif //#ifndef TSE_FOR_APTIO_4_50

static EFI_GUID      gEfiSimpleTextInExProtocolGuid = EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL_GUID;
static EFI_GUID      gEfiAmiSetupFormSetValidGuid = EFI_AMI_SETUP_FORMSET_VALID_GUID;
static EFI_GUID      gLenovoGlobalGuid = LENOVO_GLOBAL_VARIABLE_GUID;

//Left Ctrl + Left Shift + h
//Left Ctrl + z
//Right Ctrl + z
#if defined SHIP_SUPPORT && SHIP_SUPPORT == 1
EFI_KEY_DATA               ShowCrbItemHotKey[] = {
                                      {0, 0x7A/*L'z'*/, LEFT_CONTROL_PRESSED, 0},
                                      {0, 0x7A/*L'z'*/, RIGHT_CONTROL_PRESSED, 0}
                                    };
#else
 EFI_KEY_DATA               ShowCrbItemHotKey[] = {
                                       {0, 0x48/*L'H'*/, LEFT_CONTROL_PRESSED | SHIFT_STATE_VALID, 0},
                                       {0, 0x7A/*L'z'*/, LEFT_CONTROL_PRESSED, 0},
                                       {0, 0x7A/*L'z'*/, RIGHT_CONTROL_PRESSED, 0}
                                     };
#endif

EFI_STATUS AmiSetupFormSetValidHotKey(
  IN EFI_KEY_DATA *EfiKey
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  Handle = NULL;
    UINTN                       j = 0;
    
    
    for(j = 0 ; j < (sizeof(ShowCrbItemHotKey)/sizeof(EFI_KEY_DATA)); j++){
        if((EfiKey->Key.ScanCode == ShowCrbItemHotKey[j].Key.ScanCode) &&
                (EfiKey->Key.UnicodeChar == ShowCrbItemHotKey[j].Key.UnicodeChar)){
            if(!ShowCrbItemHotKey[j].KeyState.KeyShiftState) break;
            if((EfiKey->KeyState.KeyShiftState & ShowCrbItemHotKey[j].KeyState.KeyShiftState) == ShowCrbItemHotKey[j].KeyState.KeyShiftState) break;
        }
    }
    if(j == (sizeof(ShowCrbItemHotKey)/sizeof(EFI_KEY_DATA))) return EFI_NOT_FOUND;
    
    gBS->InstallProtocolInterface (
            &Handle, &gEfiAmiSetupFormSetValidGuid, EFI_NATIVE_INTERFACE, NULL
        );
    gBS->UninstallProtocolInterface (
            Handle, &gEfiAmiSetupFormSetValidGuid, NULL
    );
   
    return Status;
}

VOID AmiSetupFormSetValidCallback(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    AMI_SETUP_FORMSET_VAR       AmiSetupFormSetVar;
    UINTN                       VarSize = sizeof(AMI_SETUP_FORMSET_VAR);
    BOOLEAN     tmpBrowserCallbackEnabled = gBrowserCallbackEnabled;
    
    gBrowserCallbackEnabled = TRUE;
    
    Status = HiiLibGetBrowserData(&VarSize, &AmiSetupFormSetVar, &gLenovoGlobalGuid, AmiSetupFormSetVarName );
    AmiSetupFormSetVar.Show = 1;
    Status = HiiLibSetBrowserData(VarSize, &AmiSetupFormSetVar, &gLenovoGlobalGuid, AmiSetupFormSetVarName);
    
    gBrowserCallbackEnabled = tmpBrowserCallbackEnabled;
    
    return;
}

VOID LenovoSetupUpdateDefaultsHook(VOID )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    AMI_SETUP_FORMSET_VAR       AmiSetupFormSetVar;
    UINTN                       VarSize = sizeof(AMI_SETUP_FORMSET_VAR);
    BOOLEAN     tmpBrowserCallbackEnabled = gBrowserCallbackEnabled;
    
    gBrowserCallbackEnabled = TRUE;
    
    Status = HiiLibGetBrowserData(&VarSize, &AmiSetupFormSetVar, &gLenovoGlobalGuid, AmiSetupFormSetVarName );
    AmiSetupFormSetVar.Show = 0;
    Status = HiiLibSetBrowserData(VarSize, &AmiSetupFormSetVar, &gLenovoGlobalGuid, AmiSetupFormSetVarName);
    
    gBrowserCallbackEnabled = tmpBrowserCallbackEnabled;
    
    return;
}

BOOLEAN ShowCRBItemControl (VOID)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
    EFI_GUID                        gRomHoleReplacementProtocolGuid = ROMHOLE_REPLACEMENT_PROTOCOL_GUID;
    
    
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(!EFI_ERROR(Status)){
        Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
        if(!EFI_ERROR(Status)){
            if(!SysManuSetting.ShowCRBItemControl) return FALSE;
        }
    }
    
    return TRUE;
}

VOID
InitAmiSetupFormSetVar( VOID )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    AMI_SETUP_FORMSET_VAR       AmiSetupFormSetVar;
    UINTN                       DataSize = 0;
    EFI_GUID                    mLenovoGlobalVariableGuid = LENOVO_GLOBAL_VARIABLE_GUID;
    
    
    MemSet((void *)&AmiSetupFormSetVar, sizeof(AMI_SETUP_FORMSET_VAR), 0);
    DataSize = sizeof(AMI_SETUP_FORMSET_VAR);
    AmiSetupFormSetVar.Show = 0;
    Status = gRT->SetVariable ( AmiSetupFormSetVarName,
            &mLenovoGlobalVariableGuid,
            EFI_VARIABLE_BOOTSERVICE_ACCESS,
            DataSize,
            &AmiSetupFormSetVar
          );
    
    return;
}


VOID AmiSetupFormSetValid (VOID)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  Handle = NULL;
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *SimpleTextInEX;
    UINTN                       HandleCount, i, j = 0;
    EFI_HANDLE                  *HandleBuffer;
    
    VOID                        *pRegistration;
    EFI_EVENT                   pEvent;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] AmiSetupFormSetValid \n"  )) ;
    
    //always init
    InitAmiSetupFormSetVar();
    
#if defined SHIP_SUPPORT && SHIP_SUPPORT == 1
    if(!ShowCRBItemControl()) return ;
#endif
    
    Status = gBS->LocateHandleBuffer (
                    ByProtocol,
                    &gEfiSimpleTextInExProtocolGuid,
                    NULL, 
                    &HandleCount,
                    &HandleBuffer
                  );
    
    for(i = 0 ; i < HandleCount ; i++)
    {
        Status = gBS->HandleProtocol (
                        HandleBuffer[i],
                        &gEfiSimpleTextInExProtocolGuid,
                        &SimpleTextInEX
                      );
        if(EFI_ERROR(Status))
            continue;
        
        for(j = 0 ; j < (sizeof(ShowCrbItemHotKey)/sizeof(EFI_KEY_DATA)) ; j++){
            Status = SimpleTextInEX->RegisterKeyNotify (SimpleTextInEX, &ShowCrbItemHotKey[j], &AmiSetupFormSetValidHotKey, &Handle);
        }
    }

    // have some issue if invoke the callback immediately and use the callback can avoid this issue.
    // @todo need to figure out why the callback not work when invoke it directly sometimes.
    Status = gBS->CreateEvent(
            EVT_NOTIFY_SIGNAL,
            TPL_CALLBACK,
            (EFI_EVENT_NOTIFY)AmiSetupFormSetValidCallback,
            NULL,
            &pEvent);
    
    Status = gBS->RegisterProtocolNotify(
            &gEfiAmiSetupFormSetValidGuid,
            pEvent,
            &pRegistration);
    
    return ;
}
