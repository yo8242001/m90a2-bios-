//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

/** @file LEMWakeupLibSample.h
*/
#ifndef  _LEM_WAKEUP_LIB_SAMPLE_H   //To Avoid this header get compiled twice
#define  _LEM_WAKEUP_LIB_SAMPLE_H

EFI_STATUS LEMCheckWakeEventRoutine(
  IN  EFI_PEI_SERVICES **PeiServices,
  IN  WAKEUP_DEVICE_TYPE  DevType, 
  IN  OUT  BOOLEAN  *WakeUpStatus
);

#endif

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
