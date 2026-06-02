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


#ifndef __LEMBSP_LIB__H__
#define __LEMBSP_LIB__H__


BOOLEAN
LEMCheckIfIsOnBoardLanHook(
    IN  UINT8  BusNum,
    IN  UINT8  DevNum,
    IN  UINT8  FuncNum
);

EFI_STATUS
LEMGetDimm0SpdHook(
    IN  OUT  UINT8 * SpdValueBuffer,
	IN  OUT  UINTN * SpdLength		
);
//LEM_D20150414_IH_ASSETIDReplacement>>>	
EFI_STATUS
LEMAmdPrxSupportHook(     
);

EFI_STATUS
//LEM_D20150414_IH_ASSETIDReplacement<<<
OEMCMOSBadHOOK(
    BOOLEAN   *CheckFlag 
);

BOOLEAN LNVCheckCSMOff();


//LEM_D20150203_SK_GetMotherboardHeadersStatus Start
EFI_STATUS
CheckUsbPortConnectStateHook(
  IN  UINT32 *ConnectStatus 
);
//LEM_D20150203_SK_GetMotherboardHeadersStatus End

EFI_STATUS
CheckACBatteryLowHOOK(
    BOOLEAN   *CheckFlag 
);

#endif		// __OEMBSPLIB__H__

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
