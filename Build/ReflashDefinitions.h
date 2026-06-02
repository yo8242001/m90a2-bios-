//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

//**********************************************************************
//<AMI_FHDR_START>
//
// Name:	ReFlash.txt
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************

#ifdef  REFLASH_DEFINITIONS_SUPPORT
 

#endif

#ifndef VFRCOMPILE

#define REFLASH_FUNCTION_LIST 
 

typedef VOID (OEM_FLASH_UPDATE_CALLBACK) (VOID);
VOID BiosGuardRecoveryBeforeFlash(VOID);
VOID AutoMeudBeforeReflashHook(VOID);
VOID ReflashBeforeUpdateHook(VOID);
VOID PreservePldmVariables(VOID);
VOID OemDataRegionBeforeFlash(VOID);
VOID SetupLoadDefaultClearFlag(VOID);
VOID SaveEDUVaribles(VOID);
VOID LEMApplySecureFlashUpdateProgress(VOID);
VOID DeleteAfuCapsuleOnDiskEfiFile(VOID);
VOID SavePerdiscptStatus(VOID);
VOID SaveRollBackupValueBeforeFlash(VOID);
VOID SaveRomFileToEsp(VOID);
VOID ClearBootStateCapsuleRecovery(VOID);
VOID ReflashAfterUpdateHook(VOID);
VOID PldmImport(VOID);
VOID ReStoreEDUVariables(VOID);
VOID ReStorePerdiscptStatus(VOID);
VOID EcRotBakupBiosAfterReflashHook(VOID);
VOID AutoMeudAfterReflashHook(VOID);
VOID LEMEpilogue(VOID);

OEM_FLASH_UPDATE_CALLBACK *OemBeforeFlashCallbackList[] = {
   BiosGuardRecoveryBeforeFlash,
   AutoMeudBeforeReflashHook,
   ReflashBeforeUpdateHook,
   PreservePldmVariables,
   OemDataRegionBeforeFlash,
   SetupLoadDefaultClearFlag,
   SaveEDUVaribles,
   LEMApplySecureFlashUpdateProgress,
   DeleteAfuCapsuleOnDiskEfiFile,
   SavePerdiscptStatus,
   SaveRollBackupValueBeforeFlash,
   SaveRomFileToEsp,
   NULL
};
OEM_FLASH_UPDATE_CALLBACK *OemAfterFlashCallbackList[] = {
   ClearBootStateCapsuleRecovery,
   ReflashAfterUpdateHook,
   PldmImport,
   ReStoreEDUVariables,
   ReStorePerdiscptStatus,
   EcRotBakupBiosAfterReflashHook,
   AutoMeudAfterReflashHook,
   LEMEpilogue,
   NULL
};

#include <Token.h>

#if PRESERVE_FFS
EFI_GUID FfsToPreserveGuidArray[] = {

};
UINT32 FfsToPreserveGuidListSize = sizeof (FfsToPreserveGuidArray) / sizeof (EFI_GUID);
EFI_GUID *FfsToPreserveGuidList = FfsToPreserveGuidArray;
#else
EFI_GUID *FfsToPreserveGuidList = NULL;
UINT32 FfsToPreserveGuidListSize = 0;
#endif

#endif

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************