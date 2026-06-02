////////////////////////////////////////////////////////////////////////////////////////////////////
//
// TSE Elinks MACROs values
//
//////////////////////////////////////////////////////////////////////////////////////////////////////

VOID DrawQuietBootLogoHook(VOID); 
VOID LenovoFPPromptProtocol(VOID); 
VOID NECWlanDrawPromptProtocol(VOID); 
VOID LEMDrawQuietBootLogo(VOID); 
VOID DrawOemSpecialLogo(VOID); 
VOID AmiTcgInstallPpiGuid(VOID); 
VOID DrawOptionKeysMessage(VOID); 
VOID ProcessEnterSetupHook(VOID); 
VOID SetupUnlockPAPEntry(VOID); 
VOID ProcessEnterSetup(VOID); 
VOID TbtSetupEnterHook(VOID); 
VOID MebxProcessEnterSetup(VOID); 
VOID TcgDefaultsEnterSetupHook(VOID); 
VOID NetworkSetupInit(VOID); 
VOID PasswordSetupInit(VOID); 
VOID AmiSetupFormSetValid(VOID); 
VOID InitLEMPostFlagSetupData(VOID); 
VOID ReCalculateLastSetupChecksum(VOID); 
VOID AbtSyncSetup(VOID); 
VOID ChangeUefiBootNames(VOID); 
VOID CollectCustomHttpsBootOption(VOID); 
VOID ProcessProceedToBootHook(VOID); 
VOID AmiBdsBootViaAsf(VOID); 
VOID ProcessProceedToBoot(VOID); 
VOID OemCloudBootOptionEnabled(VOID); 
VOID SetExBootOrderHook(VOID); 
VOID PriorOptionBootProcess(VOID); 
VOID MinisetupDriverEntryHookHook(VOID); 
VOID MinisetupDriverEntryHook(VOID); 
VOID RegisterSimpleTextInExProtocolHook(VOID); 
VOID DrawStartupInterruptMenu(VOID); 
VOID SearchAndBootLenovoBtEfi(VOID); 
VOID FastBootMinisetupDriverEntryHook(VOID); 
VOID TseEsaSwitchVarInit(VOID); 
VOID InstallTseInterfacesUsedOnLEMProtocol(VOID); 
VOID LenovoGamingFunctionProtocolEntry(VOID); 
VOID RnRSetEnableF12Key(VOID); 
VOID KeepTSEHiiHandle(VOID); 
VOID gDateredirection(VOID); 
VOID gTimeRedirection(VOID); 
VOID gPageredirection(VOID); 
VOID gBootFlowTabledirection(VOID); 
VOID Enable_AMITSESETUP_AMISilentBoot(VOID); 
VOID OsUpdateCapsuleWrapLEMOverride(VOID); 
VOID PostManagerHandShakeHookHook(VOID); 
VOID PostManagerHandShakeHook(VOID); 
VOID AmiProcessBdsBoot(VOID); 
VOID HandleErrorMessageHotkey(VOID); 
VOID EsaShowPostErrorMessage(VOID); 
VOID AssetIDChangePassword(VOID); 
VOID AfuCapsuleOnDiskUpdateBootFlow(VOID); 
VOID InstallPasswordEncodeTseProtocol(VOID); 
VOID InstallSetupItemLinkageProtocol(VOID); 
VOID LenovoGamingInitStrings(VOID); 
VOID UpdateEnterSetupPolicy(VOID); 
VOID RnRPostManagerHandshake(VOID); 
VOID UefiDMBMEntry(VOID); 
VOID ProcessHdpAppRequest(VOID); 
VOID PostUnlockPasswordEntry(VOID); 
VOID MegerExBootItemHook(VOID); 
VOID SetDefaultFirstBootDevice(VOID); 
VOID ResetBackupBootOrderHook(VOID); 
VOID CreateExBootSequenceHook(VOID); 
VOID InstallLEMPasswordStoreTseProtocol(VOID); 
VOID BeforeLegacyBootLaunchHook(VOID); 
VOID BeforeLegacyBootLaunch(VOID); 
VOID EraseRsdpInFseg(VOID); 
VOID UpdateResetType(VOID); 
VOID LemACPIUpdateFunBeforeBootLaunch(VOID); 
VOID AfterLegacyBootLaunchHook(VOID); 
VOID AfterLegacyBootLaunch(VOID); 
VOID BeforeEfiBootLaunchHook(VOID); 
VOID LemACPIUpdateFunBeforeBootLaunch(VOID); 
VOID BeforeEfiBootLaunch(VOID); 
VOID CreateRsdpInFseg(VOID); 
VOID BiosVerPlusEntryPoint(VOID); 
VOID SMBIOSTablePlusEntryPoint(VOID); 
VOID UpdateShadow(VOID); 
VOID UpdateResetType(VOID); 
VOID AfterEfiBootLaunchHook(VOID); 
VOID AfterEfiBootLaunch(VOID); 
VOID EraseShadow(VOID); 
VOID SavedConfigChangesHook(VOID); 
VOID SavedConfigChanges(VOID); 
VOID SetupChangeCount(VOID); 
VOID EsaOemExBootOrderSavedConfigChanges(VOID); 
VOID ExBootSequenceSaveChangesHook(VOID); 
VOID SetExBootOrderHook(VOID); 
VOID LEMOemLogoCallBack(VOID); 
VOID SetupChecksumCallBack(VOID); 
VOID LoadedConfigDefaultsHook(VOID); 
VOID TbtSetupLoadDefaultHook(VOID); 
VOID MeLoadDefaultSetupHook(VOID); 
VOID LoadPatchConfigurationData(VOID); 
VOID LoadedConfigDefaults(VOID); 
VOID UpdateSecureVariableBrowserInfo(VOID); 
VOID EsaOemExBootOrderLoadedConfigDefaults(VOID); 
VOID LoadDefaultKeepLEMSpecialItems(VOID); 
VOID LoadDefaultKeepELogStyle(VOID); 
VOID LoadDefaultKeepComputraceItem(VOID); 
VOID LoadDefaultKeepPchBiosLock(VOID); 
VOID LoadDefaultKeepFprrEnable(VOID); 
VOID TcgUpdateDefaultsHook(VOID); 
VOID LenovoSetupUpdateDefaultsHook(VOID); 
VOID TimeOutLoopHookHook(VOID); 
VOID TimeOutLoopHook(VOID); 
VOID InvalidActionHookHook(VOID); 
VOID InvalidActionHook(VOID); 
VOID LEMInvalidActionHook(VOID); 
VOID LoadedUserDefaultsHook(VOID); 
VOID LoadedUserDefaults(VOID); 
VOID LoadedBuildDefaultsHook(VOID); 
VOID LoadedBuildDefaults(VOID); 
VOID LoadedPreviousValuesHook(VOID); 
VOID LoadedPreviousValues(VOID); 
VOID EsaOemExBootOrderLoadPreviousValue(VOID); 
VOID UpdateSecureVariableBrowserInfo(VOID); 
VOID SetupConfigModifiedHook(VOID); 
VOID SetupConfigModified(VOID); 
VOID DrawPopupMenuHook(VOID); 
VOID CheckPapBeforePopupMenu(VOID); 
VOID ResetDeploymentMode(VOID); 
VOID ExPopupMenuDisplayHook(VOID); 
VOID SetExBootOrderHook(VOID); 
VOID BbsBootHook(VOID); 
VOID ExBbsBoot(VOID); 
VOID PreSystemResetHookHook(VOID); 
VOID PreSystemResetHook(VOID); 
VOID TbtSetupResetHook(VOID); 
VOID ProcessProceedToBootNowHook(VOID); 
VOID ProcessProceedToBootNow(VOID); 
VOID OemCloudBootOptionEnabled(VOID); 
VOID ProcessConOutAvailableHook(VOID); 
VOID ProcessConOutAvailable(VOID); 
VOID ProcessUIInitHookHook(VOID); 
VOID ProcessUIInitHook(VOID); 
VOID TcgSetupDataSync(VOID); 
VOID AfterInitPostScreenHook(VOID); 
VOID AfterInitPostScreen(VOID); 
VOID RnRShowShortcutKeyInfo(VOID); 
VOID AmiTcgInstallPpiGuid(VOID); 
VOID SwitchToPostScreenHook(VOID); 
VOID SwitchToPostScreen(VOID); 
VOID ShowPostScreenInfo(VOID); 
VOID ShowPostErrorMessage(VOID); 
VOID LastTSEHook(VOID); 

BOOLEAN ProcessConInAvailabilityHook(); 
BOOLEAN MebxPromptConInAvailabilityHook(); 
BOOLEAN RemoteAssistConInAvailabilityHook(); 
BOOLEAN LEMRemoveProcessConInAvailability(); 
BOOLEAN AmiEnterSetupViaAsf(); 
BOOLEAN RegisterHddNotification(); 
BOOLEAN RegisterSecurityEndNotification(); 

CONTROL_ACTION MapControlKeysHook(AMI_EFI_KEY_DATA key); 
CONTROL_ACTION LEMMapControlKeys(AMI_EFI_KEY_DATA key); 

VOID CheckForKeyHook(EFI_EVENT Event, VOID *Context); 
VOID TrustedDeviceBeforeTseCheckForKey(EFI_EVENT Event, VOID *Context); 
VOID CheckForKey(EFI_EVENT Event, VOID *Context); 
VOID TrustedDeviceAfterTseCheckForKey(EFI_EVENT Event, VOID *Context); 
VOID LEMTrustedDeviceSetupInactiveHotKey(EFI_EVENT Event, VOID *Context); 
VOID CheckForClickHook(EFI_EVENT Event, VOID *Context); 
VOID CheckForClick(EFI_EVENT Event, VOID *Context); 

EFI_STATUS OemKey1HookHook(BOOT_FLOW *bootFlowPtr); 
EFI_STATUS OemKey1Hook(BOOT_FLOW *bootFlowPtr); 
EFI_STATUS OemKey2HookHook(BOOT_FLOW *bootFlowPtr); 
EFI_STATUS OemKey2Hook(BOOT_FLOW *bootFlowPtr); 
EFI_STATUS OemKey3HookHook(BOOT_FLOW *bootFlowPtr); 
EFI_STATUS OemKey3Hook(BOOT_FLOW *bootFlowPtr); 
EFI_STATUS OemKey4HookHook(BOOT_FLOW *bootFlowPtr); 
EFI_STATUS OemKey4Hook(BOOT_FLOW *bootFlowPtr); 

VOID PasswordEncodeHook(CHAR16 *Password, UINTN MaxSize); 
VOID LEMSystemPasswordEncode(CHAR16 *Password, UINTN MaxSize); 

EFI_STATUS SetControlColorsHook(UINT8 *BGColor, UINT8 *FGColor, UINT8 *SecBGColor, UINT8 *SecFGColor, UINT8 *SelBGColor, UINT8 *SelFGColor, UINT8 *NSelBGColor, UINT8 *NSelFGColor,
                                 UINT8 *LabelBGColor, UINT8 *LabelFGColor,UINT8 *NSelLabelFGColor, UINT8 *EditBGColor, UINT8 *EditFGColor,
                                 UINT8 *PopupFGColor, UINT8 *PopupBGColor); 
EFI_STATUS SetControlColors(UINT8 *BGColor, UINT8 *FGColor, UINT8 *SecBGColor, UINT8 *SecFGColor, UINT8 *SelBGColor, UINT8 *SelFGColor, UINT8 *NSelBGColor, UINT8 *NSelFGColor,
                                 UINT8 *LabelBGColor, UINT8 *LabelFGColor,UINT8 *NSelLabelFGColor, UINT8 *EditBGColor, UINT8 *EditFGColor,
                                 UINT8 *PopupFGColor, UINT8 *PopupBGColor); 

VOID MapControlMouseActionHook(VOID *MouseInfo); 
VOID MapControlMouseAction(VOID *MouseInfo); 

BOOLEAN SetupEntryHook(VOID); 
BOOLEAN GetSetupMode(VOID); 

EFI_STATUS BootFlowExitHookHook(); 
EFI_STATUS BootFlowExitHook(); 
EFI_STATUS SetupReentryHookHook(); 
EFI_STATUS SetupReentryHook(); 

VOID LoadSetupDefaultsHook( NVRAM_VARIABLE *defaults, UINTN data ); 
VOID BeforeTSELoadSetupDefaults( NVRAM_VARIABLE *defaults, UINTN data ); 
VOID GetELogStyleBeforeLoadDefaults( NVRAM_VARIABLE *defaults, UINTN data ); 
VOID LoadSetupDefaults( NVRAM_VARIABLE *defaults, UINTN data ); 
VOID TcgSecurityLoadSetupDefaults( NVRAM_VARIABLE *defaults, UINTN data ); 
VOID LEMHddSecurityLoadSetupDefaults( NVRAM_VARIABLE *defaults, UINTN data ); 
