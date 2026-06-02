//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//**********************************************************************
// $Header:  $
//
// $Revision:  $
//
// $Date:  $
//**********************************************************************
// Revision History
// ----------------
// $Log: $
//**********************************************************************


#ifndef _LEM_BOARD_LIB_H_
#define _LEM_BOARD_LIB_H_

EFI_STATUS
CheckChassisIntrusionRoutine(
  IN OUT BOOLEAN   *CheckFlag 
);

EFI_STATUS
ClearChassisIntrusionRoutine(
);

GetOnboardAudioValueRoutine(
  IN OUT BOOLEAN     *OnboardAudioStatus
);

EFI_STATUS 
GetOnboardEthernetValueRoutine(
  IN OUT BOOLEAN     *OnboardEthernetStatus
);

EFI_STATUS 
GetActiveVideoValueRoutine(
  IN OUT UINTN     *ActiveVideoItem    //out: 0-PEG;1-PCI;2-IGD
);

EFI_STATUS
CheckIsBoardhaveTPMRoutine(
  IN OUT BOOLEAN     *BoardhaveTPMFlag
);

#endif		// _LEM_BOARD_LIB_H_

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
