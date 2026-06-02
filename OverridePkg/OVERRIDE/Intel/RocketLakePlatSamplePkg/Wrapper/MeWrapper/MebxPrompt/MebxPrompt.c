//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
#include <SetupVariable.h>
#include <Protocol/ConsoleControl.h>
#include <Protocol/SimpleTextInEx.h>
#include <Protocol/AmtPolicy.h>
#include <AmtConfig.h>
#include <MeBiosPayloadData.h>
#include <MeBiosPayloadHob.h>
#include <Protocol/HeciProtocol.h>
#include <Library/ConfigBlockLib.h>
#include <MebxDataHob.h>
#include <Library/HobLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Setup/MeSetup.h>
#include <Token.h>
//
//Below header file is the OUTPUTREGISTER from RocketLakePlatSamplePkg\Features\TrustedDeviceSetup\TrustedDeviceSetupExtensionProtocol.h
//
#include <AmiTrustedDeviceSetupExtensionProtocol.h>

#if defined iAMT_SUPPORT && iAMT_SUPPORT == 1
#include <Protocol/AmtWrapperProtocol.h>
#endif
#include <Library\PcdLib.h> //EIP579007 & EIP579011  [USI][Lenovo-AIO][M90a-2] Set SVP or SMP, input Ctrl+P and can't show BIOS password message box. & Set SVP & POP, input Ctrl+P and input POP into Mebx menu. 

extern EFI_STATUS             PostManagerDisplayPostMessage( CHAR16 *message );

#if((MEBX_UNICODE>0x40 && MEBX_UNICODE<0x5b) || (MEBX_UNICODE>0x60 && MEBX_UNICODE<0x7b))
EFI_HANDLE                    MebxKeyHandle[4];
#else
EFI_HANDLE                    MebxKeyHandle[2];
#endif

#if((CIRA_UNICODE>0x40 && CIRA_UNICODE<0x5b) || (CIRA_UNICODE>0x60 && CIRA_UNICODE<0x7b))
EFI_HANDLE                    CiraKeyHandle[8];
#else
EFI_HANDLE                    CiraKeyHandle[4];
#endif
                                            
AMT_POLICY_PROTOCOL           *gDxePlatformAmtPolicy = NULL;

#define EFI_EVENT_ME_PLATFORM_READY_TO_BOOT \
  { \
    0x3fdf171, 0x1d67, 0x4ace, 0xa9, 0x4, 0x3e, 0x36, 0xd3, 0x38, 0xfa, 0x74 \
  }
EFI_GUID                      gMePlatformReadyToBootGuid = EFI_EVENT_ME_PLATFORM_READY_TO_BOOT;

/**
    Checks if Manageability is supported.
    This function is from reference code

    @retval True           Manageability is supported.
    @retval False          Manageability is not supported.
**/
BOOLEAN
IsManageabilitySupported()
{
    ME_BIOS_PAYLOAD_HOB   *MbpHob;

    MbpHob = GetFirstGuidHob (&gMeBiosPayloadHobGuid);
    if (MbpHob == NULL) {
      DEBUG ((DEBUG_ERROR, "No MBP Data Protocol available\n"));
      return FALSE;
    }

    if (MbpHob->MeBiosPayload.FwCapsSku.FwCapabilities.Fields.Amt == 0) {
      return FALSE;
    }

    return TRUE;
}

/**
    Set to GraphicMode

    @param Event
    @param ParentImageHandle

    @retval VOID
**/
VOID
EFIAPI
SetConsoleControlModeBack(
    EFI_EVENT   Event,
    VOID        *ParentImageHandle
)
{
    EFI_STATUS                        Status;
    EFI_CONSOLE_CONTROL_PROTOCOL      *ConsoleControl;

    Status = gBS->LocateProtocol( &gEfiConsoleControlProtocolGuid, NULL, (VOID **)&ConsoleControl);

    //Set back to Graphics
    Status = ConsoleControl->SetMode( ConsoleControl, EfiConsoleControlScreenGraphics );

    gBS->CloseEvent(Event);
    return;
}

/**
    Update AMT DXE config block to enter Cira

    @param Key

    @retval EFI_STATUS Status
**/
EFI_STATUS 
EFIAPI
CiraCheckForKey
(
    IN EFI_KEY_DATA *Key
)
{
#if CIRA_SCANCODE || CIRA_UNICODE
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *SimpleTextInEx;
    EFI_STATUS                        Status;
    UINTN                             HandleCount, i;
    EFI_HANDLE                        *HandleBuffer;
    AMT_DXE_CONFIG                    *AmtDxeConfig; 

    if(gDxePlatformAmtPolicy == NULL)
    {
        Status = gBS->LocateProtocol (&gDxeAmtPolicyGuid, NULL, (VOID**)&gDxePlatformAmtPolicy);
        if (EFI_ERROR(Status)) return Status;
    }
    Status = GetConfigBlock ((VOID *) gDxePlatformAmtPolicy, &gAmtDxeConfigGuid, (VOID *) &AmtDxeConfig);
    ASSERT_EFI_ERROR (Status);

    Status = gBS->HandleProtocol(gST->ConsoleInHandle,
                                 &gEfiSimpleTextInputExProtocolGuid,
                                 (VOID**)&SimpleTextInEx);

    if (EFI_ERROR(Status)) return Status;
    HandleCount = 0;
    Status = gBS->LocateHandleBuffer (
              ByProtocol,
              &gEfiSimpleTextInputExProtocolGuid,
              NULL,
              &HandleCount,
              &HandleBuffer
              );
    for(i = 0 ; i < HandleCount ; i++)
    {
        Status = gBS->HandleProtocol (
                        HandleBuffer[i],
                        &gEfiSimpleTextInputExProtocolGuid,
                        (VOID**)&SimpleTextInEx
                        );
        if(EFI_ERROR(Status))
            continue;
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, CiraKeyHandle[0]);  
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, CiraKeyHandle[1]);  
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, CiraKeyHandle[2]);  
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, CiraKeyHandle[3]);  
        if((CIRA_UNICODE>0x40 && CIRA_UNICODE<0x5b) || (CIRA_UNICODE>0x60 && CIRA_UNICODE<0x7b))
        {
            Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, CiraKeyHandle[4]);
            Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, CiraKeyHandle[5]);
            Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, CiraKeyHandle[6]);
            Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, CiraKeyHandle[7]);
        }
    }

    AmtDxeConfig->CiraRequest = 1;
    PostManagerDisplayPostMessage(L"Requesting CIRA ......");
#endif
    return EFI_SUCCESS;
}

/**
    Update AMT DXE config block to enter Mebx

    @param Key

    @retval EFI_STATUS Status
**/
EFI_STATUS 
EFIAPI
MebxCheckForKey
(
    IN EFI_KEY_DATA *Key
)
{
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *SimpleTextInEx;
    EFI_STATUS                        Status;
    EFI_CONSOLE_CONTROL_PROTOCOL      *ConsoleControl;
    EFI_EVENT                         SetConsoleControlModeBackEvent;
    EFI_CONSOLE_CONTROL_SCREEN_MODE   ScreenMode;
    UINTN                             HandleCount, i;
    EFI_HANDLE                        *HandleBuffer;
    AMT_DXE_CONFIG                    *AmtDxeConfig;

//Lenovo_eModule_Files_Override Start
#if defined LenovoPKG_SUPPORT
  if(PcdGet8(IsLnvPostDisplayInterface) == 1){
      LEM_DEBUG (( DEBUG_INFO, "[LEM] Now it is post display interface, MEBX hot keys should't be accepted\n"));
      return EFI_SUCCESS;
  }
#endif
//Lenovo_eModule_Files_Override End

    if(gDxePlatformAmtPolicy == NULL)
    {
        Status = gBS->LocateProtocol (&gDxeAmtPolicyGuid, NULL, (VOID**)&gDxePlatformAmtPolicy);
        if (EFI_ERROR(Status)) return Status;
    }
    Status = GetConfigBlock ((VOID *) gDxePlatformAmtPolicy, &gAmtDxeConfigGuid, (VOID *) &AmtDxeConfig);
    ASSERT_EFI_ERROR (Status);

    HandleCount = 0;
    Status = gBS->LocateHandleBuffer (
              ByProtocol,
              &gEfiSimpleTextInputExProtocolGuid,
              NULL,
              &HandleCount,
              &HandleBuffer
              );
    for(i = 0 ; i < HandleCount ; i++)
    {
        Status = gBS->HandleProtocol (
                        HandleBuffer[i],
                        &gEfiSimpleTextInputExProtocolGuid,
                        (VOID**)&SimpleTextInEx
                        );
        if(EFI_ERROR(Status))
            continue;
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, MebxKeyHandle[0]);
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, MebxKeyHandle[1]);
#if ((MEBX_UNICODE>0x40 && MEBX_UNICODE<0x5b) || (MEBX_UNICODE>0x60 && MEBX_UNICODE<0x7b))
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, MebxKeyHandle[2]);
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, MebxKeyHandle[3]);
#endif
    }
    AmtDxeConfig->AmtbxHotkeyPressed = 1;
    PostManagerDisplayPostMessage(L"Entering MEBX setup menu ......");
    
    PcdSet16S(LnvRequirePswAtReadyToBootEnterMebx, 0x000B);  //EIP579007 & EIP579011  [USI][Lenovo-AIO][M90a-2] Set SVP or SMP, input Ctrl+P and can't show BIOS password message box. & Set SVP & POP, input Ctrl+P and input POP into Mebx menu. 
    
    // Fix Mebx Setup screen not full screen.
    Status = gBS->LocateProtocol( &gEfiConsoleControlProtocolGuid, NULL, (VOID **)&ConsoleControl);

    ConsoleControl->GetMode(ConsoleControl, &ScreenMode, NULL, NULL);
    if (ScreenMode == EfiConsoleControlScreenGraphics)
    {
        ConsoleControl->SetMode( ConsoleControl, EfiConsoleControlScreenText );
        Status = gBS->CreateEventEx (
                    EFI_EVENT_NOTIFY_SIGNAL,
                    TPL_CALLBACK,
                    SetConsoleControlModeBack,
                    NULL,
                    &gMePlatformReadyToBootGuid,
                    &SetConsoleControlModeBackEvent
                    );
    }
    return EFI_SUCCESS;
}

/**
    Determine if Mebx hot key is pressed.

    @param VOID

    @retval VOID
**/
VOID MebxPromptConInAvailabilityHook  (VOID)
{
#if defined iAMT_SUPPORT && iAMT_SUPPORT == 1
    EFI_STATUS                        Status;
    UINTN                             VarSize;
    ME_SETUP                          MeSetup;
//EIP575604 >>>     
    SETUP_DATA                        SetupData;
    EFI_GUID                          gSetupGuid  = SETUP_GUID;
//EIP575604 <<<
#if MEBX_UNICODE>0x40 && MEBX_UNICODE<0x5b == 1
    // ScanCode, UnicodeChar, KeyShiftState, KeyToggleState
    EFI_KEY_DATA                      Key[] = {{MEBX_SCANCODE, MEBX_UNICODE, MEBX_KeyShiftState_R, MEBX_KeyToggleState},
                                              {MEBX_SCANCODE, MEBX_UNICODE, MEBX_KeyShiftState_L, MEBX_KeyToggleState},
                                              {MEBX_SCANCODE, MEBX_UNICODE+0x20, MEBX_KeyShiftState_R, MEBX_KeyToggleState},
                                              {MEBX_SCANCODE, MEBX_UNICODE+0x20, MEBX_KeyShiftState_L, MEBX_KeyToggleState}};
#else
#if MEBX_UNICODE>0x60 && MEBX_UNICODE<0x7b == 1
    EFI_KEY_DATA                      Key[] = {{MEBX_SCANCODE, MEBX_UNICODE-0x20, MEBX_KeyShiftState_R, MEBX_KeyToggleState},
                                              {MEBX_SCANCODE, MEBX_UNICODE-0x20, MEBX_KeyShiftState_L, MEBX_KeyToggleState},
                                              {MEBX_SCANCODE, MEBX_UNICODE, MEBX_KeyShiftState_R, MEBX_KeyToggleState}
                                              {MEBX_SCANCODE, MEBX_UNICODE, MEBX_KeyShiftState_L, MEBX_KeyToggleState}};
#else
    EFI_KEY_DATA                      Key[] = {{MEBX_SCANCODE, MEBX_UNICODE, MEBX_KeyShiftState_R, MEBX_KeyToggleState},
                                              {MEBX_SCANCODE, MEBX_UNICODE, MEBX_KeyShiftState_L, MEBX_KeyToggleState}};
#endif
#endif
    HECI_PROTOCOL                     *Heci;
    UINT32                            MeMode = ME_MODE_FAILED;
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *SimpleTextInEx;
    UINTN                             HandleCount, i;
    EFI_HANDLE                        *HandleBuffer;
    AMT_DXE_CONFIG                    *AmtDxeConfig;
    AMT_WRAPPER_PROTOCOL              *AmtWrapperProtocol;
    EFI_HOB_GUID_TYPE                 *GuidHob;
    AMT_PEI_CONFIG                    *AmtPeiConfig;
    TRUSTED_DEVICE_SETUP_EXTENSION_PROTOCOL *TrustedDeviceSetupExtensionProtocol;   
    
    //
    // Skip hot key check if TDS feature is enabled.
    //    
    Status = gBS->LocateProtocol (
	                 &gTrustedDeviceSetupExtensionProtocolGuid, 
					 NULL, 
					 (VOID**)&TrustedDeviceSetupExtensionProtocol
					 );    
    if (Status == EFI_SUCCESS) {
      DEBUG ((DEBUG_INFO, "TDS feature is enabled,so do not need to register MEBX hot key.\n"));  
      return;
    }
    
    GuidHob = GetFirstGuidHob (&gAmtPolicyHobGuid);
    if (GuidHob == NULL)
    {
        return;
    }
    AmtPeiConfig = (AMT_PEI_CONFIG *) GET_GUID_HOB_DATA (GuidHob);

    Status = gBS->LocateProtocol (&gAmtWrapperProtocolGuid, NULL, (VOID**)&AmtWrapperProtocol);
    if (EFI_ERROR(Status)) return;

    //
    // Skip hot key check if ASF SOL or KVM enabled.
    //
    if ((AmtPeiConfig->AmtEnabled == 0)      ||
        (AmtWrapperProtocol->IsKvmEnabled()) ||
        (AmtWrapperProtocol->IsSolEnabled()) ||
        (!IsManageabilitySupported()))
        return;

    VarSize = sizeof(ME_SETUP);
    Status = gRT->GetVariable (
                    L"MeSetup",
                    &gMeSetupVariableGuid,
                    NULL,
                    &VarSize,
                    &MeSetup
                    );
    if (EFI_ERROR(Status)) return;

    if(MeSetup.MeImageType != ME_IMAGE_CORPORATE_SKU_FW)
        return;

//EIP575604 >>>
    VarSize = sizeof(SETUP_DATA);
    Status = gRT->GetVariable(L"Setup",
            &gSetupGuid,
            NULL,
            &VarSize,
            &SetupData
            );

    if(!EFI_ERROR(Status)) {
        if(!SetupData.IntelMebxEnter) return;
    }
//EIP575604 <<<
    Status = gBS->LocateProtocol (
                    &gHeciProtocolGuid,
                    NULL,
                    (VOID**)&Heci
                    );

    if (EFI_ERROR(Status)) return;

    Status = Heci->GetMeMode (&MeMode);
    //Skip hot key check if ME is not normal mode.
    if(MeMode != 0)
        return;

    if(gDxePlatformAmtPolicy == NULL)
    {
        Status = gBS->LocateProtocol (&gDxeAmtPolicyGuid, NULL, (VOID**)&gDxePlatformAmtPolicy);

        if (EFI_ERROR(Status))
            return;
    }
    Status = GetConfigBlock ((VOID *) gDxePlatformAmtPolicy, &gAmtDxeConfigGuid, (VOID *) &AmtDxeConfig);
    ASSERT_EFI_ERROR (Status);

    if(AmtDxeConfig->AmtbxHotkeyPressed == 1)
    {
        EFI_EVENT                         SetConsoleControlModeBackEvent;
        EFI_CONSOLE_CONTROL_PROTOCOL      *ConsoleControl;
        EFI_CONSOLE_CONTROL_SCREEN_MODE   ScreenMode;

        // Fix Mebx Setup screen not full screen.
        Status = gBS->LocateProtocol(
                 &gEfiConsoleControlProtocolGuid, NULL, (VOID**)&ConsoleControl);

        ConsoleControl->GetMode(ConsoleControl, &ScreenMode, NULL, NULL);
        if (ScreenMode == EfiConsoleControlScreenGraphics)
        {
            Status = gBS->CreateEventEx (
                            EFI_EVENT_NOTIFY_SIGNAL,
                            TPL_CALLBACK,
                            SetConsoleControlModeBack,
                            NULL,
                            &gMePlatformReadyToBootGuid,
                            &SetConsoleControlModeBackEvent
                            );
        }
        return;
    }

    HandleCount = 0;
    Status = gBS->LocateHandleBuffer (
              ByProtocol,
              &gEfiSimpleTextInputExProtocolGuid,
              NULL,
              &HandleCount,
              &HandleBuffer
              );

    for(i = 0 ; i < HandleCount ; i++)
    {
        Status = gBS->HandleProtocol (
                        HandleBuffer[i],
                        &gEfiSimpleTextInputExProtocolGuid,
                        (VOID**)&SimpleTextInEx
                        );
        if(EFI_ERROR(Status))
            continue;
        Status = SimpleTextInEx->RegisterKeyNotify (SimpleTextInEx, &Key[0], &MebxCheckForKey, &MebxKeyHandle[0]);
        Status = SimpleTextInEx->RegisterKeyNotify (SimpleTextInEx, &Key[1], &MebxCheckForKey, &MebxKeyHandle[1]);
#if ((MEBX_UNICODE>0x40 && MEBX_UNICODE<0x5b) || (MEBX_UNICODE>0x60 && MEBX_UNICODE<0x7b))
        Status = SimpleTextInEx->RegisterKeyNotify (SimpleTextInEx, &Key[2], &MebxCheckForKey, &MebxKeyHandle[2]);
        Status = SimpleTextInEx->RegisterKeyNotify (SimpleTextInEx, &Key[3], &MebxCheckForKey, &MebxKeyHandle[3]);
#endif
    }

    PostManagerDisplayPostMessage(L"Press <CTRL + P> to Enter MEBX setup menu ");
#endif
    return;
}
/**
    Determine if Cira hot key is pressed.

    @param VOID

    @retval VOID
**/
VOID RemoteAssistConInAvailabilityHook  (VOID)
{
#if CIRA_SUPPORT
    EFI_STATUS                        Status;
    AMT_WRAPPER_PROTOCOL              *AmtWrapperProtocol;
    UINTN                             HandleCount, i;
    EFI_HANDLE                        *HandleBuffer;
    AMT_DXE_CONFIG                    *AmtDxeConfig;
    EFI_HOB_GUID_TYPE                 *GuidHob;
    MEBX_DATA_HOB                     *MebxData;
    AMT_PEI_CONFIG                    *AmtPeiConfig;
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *SimpleTextInEx;
#if CIRA_UNICODE>0x40 && CIRA_UNICODE<0x5b == 1
    // ScanCode, UnicodeChar, KeyShiftState, KeyToggleState
    EFI_KEY_DATA      Key[] = {{CIRA_SCANCODE, CIRA_UNICODE, CIRA_KeyShiftState_1, CIRA_KeyToggleState},
                               {CIRA_SCANCODE, CIRA_UNICODE, CIRA_KeyShiftState_2, CIRA_KeyToggleState},
                               {CIRA_SCANCODE, CIRA_UNICODE, CIRA_KeyShiftState_3, CIRA_KeyToggleState},
                               {CIRA_SCANCODE, CIRA_UNICODE, CIRA_KeyShiftState_4, CIRA_KeyToggleState},
                               {CIRA_SCANCODE, CIRA_UNICODE+0x20, CIRA_KeyShiftState_1, CIRA_KeyToggleState},
                               {CIRA_SCANCODE, CIRA_UNICODE+0x20, CIRA_KeyShiftState_2, CIRA_KeyToggleState},
                               {CIRA_SCANCODE, CIRA_UNICODE+0x20, CIRA_KeyShiftState_3, CIRA_KeyToggleState},
                               {CIRA_SCANCODE, CIRA_UNICODE+0x20, CIRA_KeyShiftState_4, CIRA_KeyToggleState}};
#else
#if CIRA_UNICODE>0x60 && CIRA_UNICODE<0x7b == 1
    // ScanCode, UnicodeChar, KeyShiftState, KeyToggleState
    EFI_KEY_DATA      Key[] = {{CIRA_SCANCODE, CIRA_UNICODE-0x20, CIRA_KeyShiftState_1, CIRA_KeyToggleState},
                               {CIRA_SCANCODE, CIRA_UNICODE-0x20, CIRA_KeyShiftState_2, CIRA_KeyToggleState},
                               {CIRA_SCANCODE, CIRA_UNICODE-0x20, CIRA_KeyShiftState_3, CIRA_KeyToggleState},
                               {CIRA_SCANCODE, CIRA_UNICODE-0x20, CIRA_KeyShiftState_4, CIRA_KeyToggleState},
                               {CIRA_SCANCODE, CIRA_UNICODE, CIRA_KeyShiftState_1, CIRA_KeyToggleState},
                               {CIRA_SCANCODE, CIRA_UNICODE, CIRA_KeyShiftState_2, CIRA_KeyToggleState},                              
                               {CIRA_SCANCODE, CIRA_UNICODE, CIRA_KeyShiftState_3, CIRA_KeyToggleState},
                               {CIRA_SCANCODE, CIRA_UNICODE, CIRA_KeyShiftState_4, CIRA_KeyToggleState}};
#else
    EFI_KEY_DATA      Key[] = {{CIRA_SCANCODE, CIRA_UNICODE, CIRA_KeyShiftState_1, CIRA_KeyToggleState},
                               {CIRA_SCANCODE, CIRA_UNICODE, CIRA_KeyShiftState_2, CIRA_KeyToggleState},
                               {CIRA_SCANCODE, CIRA_UNICODE, CIRA_KeyShiftState_3, CIRA_KeyToggleState},
                               {CIRA_SCANCODE, CIRA_UNICODE, CIRA_KeyShiftState_4, CIRA_KeyToggleState}};
#endif
#endif

    GuidHob  = NULL;
    MebxData = NULL;

    Status = gBS->LocateProtocol (&gDxeAmtPolicyGuid, NULL, (VOID**)&gDxePlatformAmtPolicy);
    if (EFI_ERROR(Status)) return;

    Status = GetConfigBlock ((VOID *) gDxePlatformAmtPolicy, &gAmtDxeConfigGuid, (VOID *) &AmtDxeConfig);
    ASSERT_EFI_ERROR (Status);

    Status = gBS->LocateProtocol (&gAmtWrapperProtocolGuid, NULL, (VOID**)&AmtWrapperProtocol);
    if (EFI_ERROR(Status)) return;

    GuidHob = GetFirstGuidHob (&gAmtMebxDataGuid);
    if (GuidHob != NULL)
    {
      MebxData = (MEBX_DATA_HOB *) GET_GUID_HOB_DATA (GuidHob);
    }

    if (MebxData == NULL)
    {
        return;
    }

    GuidHob = GetFirstGuidHob (&gAmtPolicyHobGuid);
    if (GuidHob == NULL) 
    {
        return;
    }
    AmtPeiConfig = (AMT_PEI_CONFIG *) GET_GUID_HOB_DATA (GuidHob);

    //
    // Skip hot key check if ASF SOL or KVM enabled.
    //
    if ((AmtPeiConfig->AmtEnabled == 0)      ||
        (AmtWrapperProtocol->IsKvmEnabled()) ||
        (AmtWrapperProtocol->IsSolEnabled()) ||
        (!IsManageabilitySupported()))
        return;
    
    // Check if Remote Assistance Prompt can be displayed.
    if ((AmtDxeConfig->AmtbxSelectionScreen != 0) || (MebxData->RemoteAssistanceTriggerAvailablilty != 1))
    {
        return;
    }

    HandleCount = 0;
    Status = gBS->LocateHandleBuffer (
              ByProtocol,
              &gEfiSimpleTextInputExProtocolGuid,
              NULL,
              &HandleCount,
              &HandleBuffer
              );

    for(i = 0 ; i < HandleCount ; i++)
    {
        Status = gBS->HandleProtocol (
                        HandleBuffer[i],
                        &gEfiSimpleTextInputExProtocolGuid,
                        (VOID**)&SimpleTextInEx
                        );
        if(EFI_ERROR(Status))
            continue;
        Status = SimpleTextInEx->RegisterKeyNotify (SimpleTextInEx, &Key[0], &CiraCheckForKey, &CiraKeyHandle[0]);
        Status = SimpleTextInEx->RegisterKeyNotify (SimpleTextInEx, &Key[1], &CiraCheckForKey, &CiraKeyHandle[1]);
        Status = SimpleTextInEx->RegisterKeyNotify (SimpleTextInEx, &Key[2], &CiraCheckForKey, &CiraKeyHandle[2]);
        Status = SimpleTextInEx->RegisterKeyNotify (SimpleTextInEx, &Key[3], &CiraCheckForKey, &CiraKeyHandle[3]);
#if ((CIRA_UNICODE>0x40 && CIRA_UNICODE<0x5b) || (CIRA_UNICODE>0x60 && CIRA_UNICODE<0x7b))
        Status = SimpleTextInEx->RegisterKeyNotify (SimpleTextInEx, &Key[4], &CiraCheckForKey, &CiraKeyHandle[4]);
        Status = SimpleTextInEx->RegisterKeyNotify (SimpleTextInEx, &Key[5], &CiraCheckForKey, &CiraKeyHandle[5]);
        Status = SimpleTextInEx->RegisterKeyNotify (SimpleTextInEx, &Key[6], &CiraCheckForKey, &CiraKeyHandle[6]);
        Status = SimpleTextInEx->RegisterKeyNotify (SimpleTextInEx, &Key[7], &CiraCheckForKey, &CiraKeyHandle[7]);
#endif
    }
    PostManagerDisplayPostMessage(L"Press <CTRL + ALT + F1> Remote Assistance");
#endif //CIRA_SUPPORT
    return;
}
/**
    Unregister hotkey before enter Setup

    @param VOID

    @retval VOID
**/
VOID MebxProcessEnterSetup(VOID)
{
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *SimpleTextInEx;
    EFI_STATUS                        Status;
    UINTN                             HandleCount, i;
    EFI_HANDLE                        *HandleBuffer;

    HandleCount = 0;
    Status = gBS->LocateHandleBuffer (
              ByProtocol,
              &gEfiSimpleTextInputExProtocolGuid,
              NULL,
              &HandleCount,
              &HandleBuffer
              );

    for(i = 0 ; i < HandleCount ; i++)
    {
        Status = gBS->HandleProtocol (
                        HandleBuffer[i],
                        &gEfiSimpleTextInputExProtocolGuid,
                        (VOID**)&SimpleTextInEx
                        );
        if(EFI_ERROR(Status))
            continue;
#if CIRA_SUPPORT
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, CiraKeyHandle[0]);
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, CiraKeyHandle[1]);
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, CiraKeyHandle[2]);
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, CiraKeyHandle[3]);
#if ((CIRA_UNICODE>0x40 && CIRA_UNICODE<0x5b) || (CIRA_UNICODE>0x60 && CIRA_UNICODE<0x7b))
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, CiraKeyHandle[4]);
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, CiraKeyHandle[5]);
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, CiraKeyHandle[6]);
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, CiraKeyHandle[7]);
#endif
#endif
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, MebxKeyHandle[0]);
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, MebxKeyHandle[1]);
#if ((MEBX_UNICODE>0x40 && MEBX_UNICODE<0x5b) || (MEBX_UNICODE>0x60 && MEBX_UNICODE<0x7b))
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, MebxKeyHandle[2]);
        Status = SimpleTextInEx->UnregisterKeyNotify (SimpleTextInEx, MebxKeyHandle[3]);
#endif
    }
}
