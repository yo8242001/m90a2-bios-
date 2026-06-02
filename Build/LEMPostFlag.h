#ifndef _LEM_POST_FLAG_H_
#define _LEM_POST_FLAG_H_
#ifdef __cplusplus
extern "C" {
#endif

#pragma pack (1)

typedef struct _LEM_POSTFLAG_ {
 UINT8 CurrentBootSequence;
 UINT8 WakeUpMode;
 UINT8 LEMEnterSetup;
 UINT8 DMBMHOTKey;
 UINT8 AvoidRunDMBM;
 UINT8 SetupChecksumBad;
 BOOLEAN IsPOPNotRequired;
 UINT8 LnvPostPasswordPromoteUI;
 UINT8 LogoIndex;
 UINT8 ManufactureMode;
 UINT8 LemProductType;
 UINT8 PostErrorCount;
 UINT8 BGRTFlag;
 BOOLEAN LastIsWarmReset;
 UINT8 LastSystemLoadDefautType;
 UINT64 SetupHiiHandle;
 UINT32 LEMBootMode;
 UINT8 IsHdpRequired;
 UINT8 RtFlashPwdRtyEr;
 UINT8 LEMDeviceGuardSupported;
 BOOLEAN SetupLoadDefaultFlag;
 UINT64 TSEHiiHandle;
 UINT32 RomHoleReplaceFlag;
 BOOLEAN BbrFailLastTime;
 UINT16 LEMHotKeyActive;
 UINT8 CdromPrintedPortExist;
 UINT8 LRSNotLoaded;
 UINT8 LEMBoardId;
 UINT32 LEMAfudosCommandFlag;
 UINT8 LEMBootOnSccmPhyRestart;
 UINT8 LEMNECWlanPresent;
 UINT8 LnvKbdLayoutSupported;
 UINT8 LnvPasswordCheckBeforeF12List;
 UINT8 FastBootHotkeyAbort ;
 UINT8 LEMAfterG3;
}LEM_POSTFLAG;
#pragma pack()
#ifdef __cplusplus 
}
#endif 
#endif

