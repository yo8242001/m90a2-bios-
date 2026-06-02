#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Setup.h>
#include "bootflow.h"
#include <Protocol\SimpleTextInEx.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <Library\OEMEMLib.h>
#include <Library\LEMBoardIdsLib.h>
#include "commonoem.h"

VOID PrintEnterSetupMessage();
VOID PrintEnterBBSPopupMessage ();
VOID CheckandDeactivateSoftkbd();

#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
BOOLEAN CheckAdvShiftState (UINT32 AmiKeyShiftState, UINT32 CondShiftState);
#endif

//EIP592276 [USI][Lenovo-AIO][M90a-2] Release add TDS_patch test BIOS. >>
#if defined LEMTrustedDeviceSetup_SUPPORT
extern BOOLEAN gLEMTrustedDeviceInactiveHotKey;
#endif
//EIP592276 [USI][Lenovo-AIO][M90a-2] Release add TDS_patch test BIOS. <<

//defined in \AmiTsePkg\EDK\MiniSetup\BootOnly\minisetup.h
extern EFI_BOOT_SERVICES      *gBS;
extern EFI_SYSTEM_TABLE       *gST;
extern EFI_RUNTIME_SERVICES   *gRT;

extern BOOLEAN      gEnterSetup;
extern UINT32       gBootFlow;
BOOLEAN     gF2FunctionKey = FALSE;
BOOLEAN     gF11FunctionKey = FALSE;
BOOLEAN     gEnterFunctionKey = FALSE;
//EIP540594 Stop Fastboot by LEM Hotkey-S
#if defined LEMFAST_BOOT_SUPPORT && LEMFAST_BOOT_SUPPORT == 1
typedef struct _OEM_KEY_LIST{
    UINT8   UnicodeChar;
    UINT8   ScanCode;
    UINT16   Flag;
} OEM_KEY_LIST;
OEM_KEY_LIST gDeafultOemHotKeyList[] = FAST_BOOT_OEM_KEY_LIST;
#endif
//EIP540594 Stop Fastboot by LEM Hotkey-E

static LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;


BOOLEAN UefiDMBMHOTKeyPressed = FALSE;

static EFI_GUID      gEfiSimpleTextInExProtocolGuid = EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL_GUID;

BOOLEAN
LnvF12HotKeyActive()
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINTN                   VarSize = 0;
    EFI_GUID                pSetupGuid = SETUP_GUID;
    SETUP_DATA              SetupData = {0};
    
    
    VarSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable ( L"Setup", &pSetupGuid, NULL, &VarSize, &SetupData);
    if(!EFI_ERROR(Status))
    {
        if(SetupData.STARTUP_DEVMENUPROMPT) //"Enabled"
            return TRUE;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] Lenovo F12 HotKey Inactive \n"));
    
    return FALSE;
}

EFI_STATUS LEMDetectHotKeyCallBack
(
  IN EFI_KEY_DATA *Key
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT8   Data =0;
    UINT8   DMBMHOTKey = 0;
    UINT8   AvoidRunDMBM = 0;
    UINT16  *LEMHotKeyActiveFlag = NULL;
    UINTN   VarSize;
    UINT32  VarAttribute;
    EFI_GUID  gEfiLEMPostFlagProtocolGuid = EFI_LEM_POST_FLAG_PROTOCOL_GUID;
//EIP540594 Stop Fastboot by LEM Hotkey-S
#if defined LEMFAST_BOOT_SUPPORT && LEMFAST_BOOT_SUPPORT == 1
    UINT8   FastBootHotkeyAbort = 0;
    UINTN   KeyListSize;
    UINT8   KeyScan;
#endif
//EIP540594 Stop Fastboot by LEM Hotkey-E
    
    
    if ( gEnterSetup || gBootFlow )
        return EFI_SUCCESS;

//EIP592276 [USI][Lenovo-AIO][M90a-2] Release add TDS_patch test BIOS. >>    
#if defined LEMTrustedDeviceSetup_SUPPORT
    if ( gLEMTrustedDeviceInactiveHotKey ) {
        LEM_DEBUG((DEBUG_INFO,"[LEM] gLEMTrustedDeviceInactiveHotKey = 1, Inactive Hot Keys \n"));
        return EFI_SUCCESS;
    }
#endif
//EIP592276 [USI][Lenovo-AIO][M90a-2] Release add TDS_patch test BIOS. <<
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(UINT16), &LEMHotKeyActiveFlag);
    pBS->SetMem(LEMHotKeyActiveFlag,sizeof(UINT16),0xFF);
    
    if(!PostFlagProtocol) Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(!EFI_ERROR(Status)){
        POST_FLAG_READ_MARCO(PostFlagProtocol, LEMHotKeyActive, sizeof(UINT16),LEMHotKeyActiveFlag);
    }
    
//EIP540594 Stop Fastboot by LEM Hotkey-S
#if defined LEMFAST_BOOT_SUPPORT && LEMFAST_BOOT_SUPPORT == 1
    KeyListSize = sizeof(gDeafultOemHotKeyList)/sizeof(OEM_KEY_LIST);
    for(KeyScan = 0;KeyScan < KeyListSize ;KeyScan++)
    {    
        if ((Key->Key.UnicodeChar == gDeafultOemHotKeyList[KeyScan].UnicodeChar)&&
            (Key->Key.ScanCode == gDeafultOemHotKeyList[KeyScan].ScanCode)){
            
            switch(gDeafultOemHotKeyList[KeyScan].Flag){
                case 0:
                    if (((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->EnterHotKeyActive)FastBootHotkeyAbort = 0xAA;

                    break;
                case 1:
                    if (((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->F1HotKeyActive)FastBootHotkeyAbort = 0xAA;
                    
                    break;
                case 2:
                    if (((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->F2HotKeyActive)FastBootHotkeyAbort = 0xAA;
                    
                    break;
                case 4:
                    if (((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->F4HotKeyActive)FastBootHotkeyAbort = 0xAA;
                    
                    break;
                case 10:
                    if (((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->F10HotKeyActive)FastBootHotkeyAbort = 0xAA;

                    break;
                case 11:
                    if (((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->F11HotKeyActive)FastBootHotkeyAbort = 0xAA;
                    
                    break;
                case 12:
                    if (((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->F12HotKeyActive)FastBootHotkeyAbort = 0xAA;
                    
                    break;
                default:
                    break;                    
            }
            
        }
    }
    
    if(FastBootHotkeyAbort!=0){

        POST_FLAG_WRITE_MARCO(PostFlagProtocol, FastBootHotkeyAbort, sizeof(UINT8),&FastBootHotkeyAbort); // store the key
    }
#endif
//EIP540594 Stop Fastboot by LEM Hotkey-E  
	
    if(IsNecBoardId()){
        if ((Key->Key.UnicodeChar == CHAR_NULL) && (Key->Key.ScanCode == SCAN_F2) && ((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->F2HotKeyActive
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
             && CheckAdvShiftState(Key->KeyState.KeyShiftState,SETUP_ENTRY_SHIFT_STATE)
#endif 
        ){//F2 Enter Setup for NEC
            CheckandDeactivateSoftkbd();
            PrintEnterSetupMessage();
            return Status;
        }
    }else{
        if ((Key->Key.UnicodeChar == CHAR_NULL) && (Key->Key.ScanCode == SCAN_F1) && ((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->F1HotKeyActive
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
             && CheckAdvShiftState(Key->KeyState.KeyShiftState,SETUP_ENTRY_SHIFT_STATE)
#endif        
        ){ //Only press F1 alone will enter Setup
            CheckandDeactivateSoftkbd();
            PrintEnterSetupMessage();
            return Status;
        }
    
        if (( Key->Key.UnicodeChar == CHAR_NULL ) && ( Key->Key.ScanCode == SCAN_F2 ) && ((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->F2HotKeyActive
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
             && CheckAdvShiftState(Key->KeyState.KeyShiftState,0)
#endif  
        ){
            LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] F2 HotKey Pressed... \n"));
            gF2FunctionKey = TRUE;
            if(UefiDMBMHOTKeyPressed) return Status; 
            if(EFI_ERROR(Status) || (PostFlagProtocol==NULL)) return Status;
            POST_FLAG_READ_MARCO(PostFlagProtocol, AvoidRunDMBM, sizeof(UINT8),&AvoidRunDMBM);
            if(AvoidRunDMBM != 0x01)  DMBMHOTKey = 0x08;  //F2 
        }
    }
    
    if (( Key->Key.UnicodeChar == CHAR_NULL ) && ( Key->Key.ScanCode == SCAN_F4 ) && ((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->F4HotKeyActive
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
             && CheckAdvShiftState(Key->KeyState.KeyShiftState,0)
#endif 
    ){
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] F4 HotKey Pressed... \n"));
        if(UefiDMBMHOTKeyPressed) return Status; 
        DMBMHOTKey = 0x0D;  //F4
    }
    
    if (( Key->Key.UnicodeChar == CHAR_NULL ) && ( Key->Key.ScanCode == SCAN_F10 ) && ((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->F10HotKeyActive
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
             && CheckAdvShiftState(Key->KeyState.KeyShiftState,0)
#endif 
    ){
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] F10 HotKey Pressed... \n"));
        //Indicate is the display interface , MEBX hot keys should't be accepted
        PcdSet8(IsLnvPostDisplayInterface, 1);
        
        VarSize = sizeof(UINT8);
        Status = gRT->GetVariable(L"pcdoctorflag",
                        &gLenovoGlobalVariableGuid,
                        &VarAttribute,
                        &VarSize, 
                        &Data
                        ); 
        if(Status == EFI_NOT_FOUND){
            Data = 0x55;
            Status = gRT->SetVariable(
                        L"pcdoctorflag",
                        &gLenovoGlobalVariableGuid,
                        EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                        VarSize, 
                        &Data
                        );  
            if(EFI_ERROR(Status)) return Status;
        }else if((!EFI_ERROR(Status))&&(Data != 0x55)){
            Data = 0x55;
            Status = gRT->SetVariable (
                                L"pcdoctorflag",
                                &gLenovoGlobalVariableGuid,
                                VarAttribute,
                                VarSize,
                                &Data);
            if(EFI_ERROR(Status)) return Status;  
        }
    }
    
    if (( Key->Key.UnicodeChar == CHAR_NULL ) && ( Key->Key.ScanCode == SCAN_F11 ) && ((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->F11HotKeyActive
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
             && CheckAdvShiftState(Key->KeyState.KeyShiftState,0)
#endif 
    ){
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] F11 HotKey Pressed... \n"));
        gF11FunctionKey = TRUE;
    }
    
    if ((Key->Key.UnicodeChar == CHAR_NULL ) && ( Key->Key.ScanCode == POPUP_MENU_ENTRY_SCAN) &&((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->F12HotKeyActive
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
             && CheckAdvShiftState(Key->KeyState.KeyShiftState,POPUP_MENU_ENTRY_SHIFT_STATE)
#endif 
    ){//F12
        if(LnvF12HotKeyActive())
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] Lenovo F12 HotKey Active \n"));
            //Indicate is the display interface, MEBX hot keys should't be accepted
            PcdSet8(IsLnvPostDisplayInterface, 1);
            
            CheckandDeactivateSoftkbd();
            PrintEnterBBSPopupMessage();
            gBootFlow = BOOT_FLOW_CONDITION_BBS_POPUP;
            return EFI_SUCCESS;
        }
    }

    if ((Key->Key.UnicodeChar == CHAR_CARRIAGE_RETURN) && ( Key->Key.ScanCode == SCAN_NULL) && ((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->EnterHotKeyActive){
        gEnterFunctionKey = TRUE;
    }
    
    if(DMBMHOTKey!=0){
        UefiDMBMHOTKeyPressed = TRUE; 
        POST_FLAG_WRITE_MARCO(PostFlagProtocol, DMBMHOTKey, sizeof(UINT8),&DMBMHOTKey); // store the key
    }
    
    if(LEMHotKeyActiveFlag){
        pBS->FreePool(LEMHotKeyActiveFlag);
    }
    
    return Status;
}

VOID LEMHotKeyRegisterHook(IN EFI_EVENT Event, IN VOID *Context)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  Handle = NULL;
    EFI_KEY_DATA                Key[] = { {EFI_SCAN_F1, CHAR_NULL, 0, 0},
                                          {EFI_SCAN_F2, CHAR_NULL, 0, 0},
                                          {EFI_SCAN_F4, CHAR_NULL, 0, 0},
                                          {EFI_SCAN_F10, CHAR_NULL, 0, 0},
                                          {EFI_SCAN_F11, CHAR_NULL, 0, 0},
                                          {EFI_SCAN_F12, CHAR_NULL, 0, 0},
                                          {SCAN_NULL,CHAR_CARRIAGE_RETURN, 0, 0}
                                        };
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *SimpleTextInEX;
    UINTN                       HandleCount, i, j = 0;
    EFI_HANDLE                  *HandleBuffer;
    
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
        if(EFI_ERROR(Status)) continue;
        
        for(j = 0 ; j < (sizeof(Key)/sizeof(EFI_KEY_DATA)) ; j++){
            Status = SimpleTextInEX->RegisterKeyNotify (SimpleTextInEX, &Key[j], &LEMDetectHotKeyCallBack, &Handle);
        }
    }
    
    return;
}

/**
    StopLenovoHotKeyRegisterHook

    @param EFI_EVENT Event,
    @param VOID *Context
    
    @retval EFI_STATUS
    
**/
VOID
StopLenovoHotKeyRegisterHook(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    LEM_POST_FLAG_PROTOCOL *PostFlagProtocol = NULL;
    UINT16 LEMHotKeyActiveFlag = 0;
        
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(!EFI_ERROR(Status)) {
        POST_FLAG_WRITE_MARCO(PostFlagProtocol, LEMHotKeyActive, sizeof(UINT16), &LEMHotKeyActiveFlag);
    }
}

BOOLEAN RegisterSimpleTextInExProtocolHook(VOID)
{
    EFI_STATUS  Status;
    EFI_EVENT   Event;
    VOID        *Registration;
    EFI_EVENT ReadyToBootEvent;

  
    Status = gBS->CreateEvent(EVT_NOTIFY_SIGNAL,
                              TPL_CALLBACK, 
                              LEMHotKeyRegisterHook, 
                              NULL, 
                              &Event
                                );
    if (!EFI_ERROR (Status))
    {
        Status = gBS->RegisterProtocolNotify(&gEfiSimpleTextInExProtocolGuid, Event, &Registration);
        if (!EFI_ERROR (Status)){
            gBS->SignalEvent(Event);
        }
    }
    
    Status = CreateReadyToBootEvent(TPL_CALLBACK,
                                    StopLenovoHotKeyRegisterHook,
                                    NULL,
                                    &ReadyToBootEvent);

    
    return TRUE;
}
