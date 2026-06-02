//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Token.h>
#include <AmiDxeLib.h>
#include <Protocol/Timer.h>
#if CSM_SUPPORT
#include <Protocol/LegacyBiosExt.h>
#endif

#if CSM_SUPPORT
UINT64                      mTimerPeriod = 0;
EFI_TIMER_ARCH_PROTOCOL     *mTimer = NULL;

EFI_STATUS SbCsm16CallCompanionFunctionsHook (
  IN OUT AMI_CSM_THUNK_DATA   *ThunkData,
  IN BOOLEAN                  Priority
  )
{
  EFI_STATUS Status;
  
  if (mTimer == NULL) {
    Status = pBS->LocateProtocol (&gEfiTimerArchProtocolGuid, NULL, (VOID **)&mTimer);
    ASSERT_EFI_ERROR(Status);
  }
  
  if (Priority) {
    mTimer->GetTimerPeriod (mTimer, &mTimerPeriod); 
    if (mTimerPeriod != 0) {
      mTimer->SetTimerPeriod (mTimer, 0);
    }
  }
  else {
    if (mTimerPeriod != 0) {        
      mTimer->SetTimerPeriod (mTimer, mTimerPeriod);
    }
  }
  
  return EFI_SUCCESS;
}
#endif

