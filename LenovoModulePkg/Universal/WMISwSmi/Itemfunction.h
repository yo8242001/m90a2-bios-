//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009 Lenovo Group		           **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**										    **
//*************************************************************************
//*************************************************************************
//
// $Header: \Lenovo\WMISwSmi\Itemfunction.c $
//
//******************************************************************************
// Revision History
// ----------------
// ----------------

// 1     08/13/09 Teren Zhang
//Support new item control feature
/*for example:
refer to this structure:
typedef struct{
        UINT8   *pItemValue;
        ITEM_CONTROL_FUNCTION	pItemControlFucntion;	
        								//if returen VisibleItem(0), that mean it is visible
        								//if this function return InvisibleItem(1), that means this item is invisible
	        							//if this function return ShowOnlyItem(2), that means this item is show only
	        							//if this function return HidedChangableItem(3), that means this item is hided, but its item value is changable.
        								//values which  >3  is undefined and reserved for future usage
} SETUP_ITEM_STRUCTURE;

A.
	  &SetupData.UsbPort0,	(ITEM_CONTROL_FUNCTION)NULL,	//null means: item is always visible	  
	  
    	   if     SETUP_ITEM_STRUCTURE.pItemControlFucntion=NULL,  It means this item always visible.
    	   
B.  
	&SetupData.UsbPort0,	(ITEM_CONTROL_FUNCTION)AutoDetectUSB0,	
	
	  if function: AutoDetectUSB0() return InvisibleItem, then this item is invisible
	  if function: AutoDetectUSB0() return ShowOnlyItem , then this item is show only
	  if function: AutoDetectUSB0() return HidedChangableItem , then this item is hided and changable

Please add auto detect function in Itemfunction.h.	  
*/
//

/*
Because of different platform has different setup definition, in order to 
make OEM/ODM build pass, we set WMI function default is disabled.
*/
	
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
//The module need OEM/ODM to porting, AMI Lenovo team only supplys sample code
//in here, and the module set default to disabled, if you meet some problems when 
//you enable it, we hope OEM/ODM debug it first.
//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
//Follow sample code base on Lenovo Manhattan project. 

//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function>>*
//  <<<<<<<<<<<<<<<<<<<<<<<< Serial Port Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<

UINT8	AutoDetectComA()
{
    if(SetupData.SeriaPortDetection[0] == 1 )
        return  VisibleItem;
    return InvisibleItem;
}
#if 0
UINT8	AutoDetectComB()
{
    if(OemDevDetectData.Com2AutoDetect == 0)
        return  InvisibleItem;
    return  VisibleItem;
}

//  >>>>>>>>>>>>>>>>>>>>>>>> Serial Port Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>

//  <<<<<<<<<<<<<<<<<<<<<<<< Parallel Port Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<
UINT8	AutoDetectLptIo()
{
	if(OemDevDetectData.LptAutoDetect == 0)
		return	InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectLptMode()
{
	if(OemDevDetectData.LptAutoDetect == 0)
		return	InvisibleItem;
    if(SetupData.LptIo == 6 || SetupData.LptIo == 2)
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectLptEppVer()
{
	if(OemDevDetectData.LptAutoDetect == 0)
		return	InvisibleItem;
    if(SetupData.LptIo == 6 || SetupData.LptIo == 2)
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectLptEcpDma()
{
	if(OemDevDetectData.LptAutoDetect == 0)
		return	InvisibleItem;
    if(SetupData.LptIo == 6 || SetupData.LptIo == 1)
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectLptIrq()
{
	if(OemDevDetectData.LptAutoDetect == 0)
		return	InvisibleItem;
    if(SetupData.LptIo == 6)
        return  InvisibleItem;
    return  VisibleItem;
}

//  >>>>>>>>>>>>>>>>>>>>>>>> Parallel Port Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>

//  <<<<<<<<<<<<<<<<<<<<<<<< USB Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<
UINT8	AutoDetectExtUsb30Card()
{
    if(OemDevDetectData.ExtUsb30Card == 0)
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectUsbLegacySupport()
{
    if(SetupData.UsbSupport == 0)
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectUsb30Support()
{
    if(SetupData.UsbSupport == 0)
        return  InvisibleItem;
    return  VisibleItem;
}
#endif
UINT8	AutoDetectUsbFrontAndRear()
{
    if(SetupData.UsbSupport == 0)
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectUsbPort1To2()
{
//EIP570571 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 01 >>*
//  if(SetupData.UsbSupport == 0 || SetupData.UsbFrontPort == 0 )                                    //EIP570571 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 01 ==
    if((SetupData.UsbSupport == 0) || (SetupData.UsbFrontPort == 0) || (SetupData.UsbSidePort == 0)) //EIP570571 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 01 ++
//EIP570571 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 01 >>*
    return  InvisibleItem;
    return  VisibleItem;
}
#if 0
UINT8	AutoDetectUsbPort3To5()
{
    if(SetupData.UsbSupport == 0 || SetupData.UsbRear == 0)
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectUsbPort6To8()
{
    if(SetupData.UsbSupport == 0 || SetupData.UsbRear == 0 || BoardId == 0x0f)
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectUsbPort9To10()
{
    if(SetupData.UsbSupport == 0 || SetupData.UsbFront == 0 || OemDevDetectData.UsbAutoDetect[1] == 0 || BoardId == 0x0f)
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectUsbCable()
{
    if(SetupData.UsbSupport == 0 || OemDevDetectData.UsbCableAutoDetect == 0 || BoardId != 0x0f)
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectUsbBluetooth()
{
    if(SetupData.UsbSupport == 0 || OemDevDetectData.UsbBTAutoDetect == 0 || BoardId != 0x0f)
        return  InvisibleItem;
    return  VisibleItem;
}

//  >>>>>>>>>>>>>>>>>>>>>>>> USB Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>
#endif
//  <<<<<<<<<<<<<<<<<<<<<<<< SATA Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<
UINT8	AutoDetectSataPort0()
{
    if(PchSetup.PchSata == 0)
        return  InvisibleItem;
     return  VisibleItem;
}
#if 0
UINT8	AutoDetectSataPort1()
{
    if(SetupData.PchSata == 0)
        return  InvisibleItem;
    if (OemDevDetectData.Sata1Hide == OEM_SETUP_ITEM_HIDE)
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectSataPort2()
{
    if(SetupData.PchSata == 0)
        return  InvisibleItem;
    if (OemDevDetectData.Sata2Hide == OEM_SETUP_ITEM_HIDE)
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectSataPort3()
{
    if(SetupData.PchSata == 0)
        return  InvisibleItem;
    if (OemDevDetectData.Sata3Hide == OEM_SETUP_ITEM_HIDE)
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectSataPort4()
{
    if(SetupData.PchSata == 0)
        return  InvisibleItem;
    if (OemDevDetectData.Sata4Hide == OEM_SETUP_ITEM_HIDE)
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectSataPort5()
{
    if(SetupData.PchSata == 0)
        return  InvisibleItem;
    if (OemDevDetectData.Sata5Hide == OEM_SETUP_ITEM_HIDE)
        return  InvisibleItem;
    return  VisibleItem;
}
#endif
UINT8	AutoDetectSataMode()
{
    if(PchSetup.PchSata == 0)
        return  InvisibleItem;
    return  VisibleItem;
}
#if 0
UINT8	AutoDetectSataNativeMode()
{
    if(SetupData.SataInterfaceMode != 0 || SetupData.PchSata == 0)
        return  InvisibleItem;
    return  VisibleItem;
}

//  >>>>>>>>>>>>>>>>>>>>>>>> SATA Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>
#endif
//  <<<<<<<<<<<<<<<<<<<<<<<< Video Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<
UINT8	AutoDetectVideoMode()
{
    if(SaSetup.PrimaryDisplay != 0)
        return  InvisibleItem;
    return  VisibleItem;
}
#if 0
UINT8	AutoDetectPVAP()
{
    if(SetupData.HIDE_ITEM == 0 || SetupData.HIDE_ITEM == 1)
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectMultiMonitor()
{
    if(BoardId == 0x0f)
        return  InvisibleItem;
    return  VisibleItem;
}

//  >>>>>>>>>>>>>>>>>>>>>>>> Video Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>

//  <<<<<<<<<<<<<<<<<<<<<<<< Network Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<
UINT8	AutoDetectPxeBootOption()
{
    if(SetupData.PchLan == 0)
        return  InvisibleItem;
    return  VisibleItem;
}
#endif
UINT8	AutoDetectWiFi()
{
	if(SetupData.WifiDetected != 1)
		return	InvisibleItem;
	return	VisibleItem;
}
#if 0
//  >>>>>>>>>>>>>>>>>>>>>>>> Network Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>

//  <<<<<<<<<<<<<<<<<<<<<<<< Rapid Drive Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<
UINT8	AutoDetectRapidDriveSupport()
{
	return	InvisibleItem;
}

//  >>>>>>>>>>>>>>>>>>>>>>>> Rapid Drive Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>

//  >>>>>>>>>>>>>>>>>>>>>>>> TDT Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>
UINT8	AutoDetectTDT()
{
    if(TdtSetupData.TdtEnroll == 1)
        return  ShowOnlyItem;
    return  VisibleItem;
}

UINT8	AutoDetectTdtSuspend()
{
    if(TdtSetupData.TdtEnroll == 0)
        return  ShowOnlyItem;
    return  VisibleItem;
}

//  <<<<<<<<<<<<<<<<<<<<<<<< TDT Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<

//  <<<<<<<<<<<<<<<<<<<<<<<< AOAC Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<
UINT8	AutoDetectAOAC()
{
    if(SetupData.AOACCONFIGURATION == 0)
        return  InvisibleItem;
    return  VisibleItem;
}
//  >>>>>>>>>>>>>>>>>>>>>>>> AOAC Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>
#endif
//  <<<<<<<<<<<<<<<<<<<<<<<< CPU Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<
UINT8	AutoDetectCoreMultiProcessing()
{
    if(CpuSetup.Txt == 1)
        return  ShowOnlyItem;
    return  VisibleItem;
}

UINT8	AutoDetectHTD()
{
    if(CpuSetup.Txt == 1)
        return  ShowOnlyItem;
    return  VisibleItem;
}
#if 0
UINT8	AutoDetectXDBit()
{
    if(CpuFeatures.XDBitAvailable == 0)
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectVT()
{
    if(CpuFeatures.VTAvailable == 0)
        return  InvisibleItem;
    return  VisibleItem;
}
#endif
UINT8	AutoDetectVTd()
{
    if(CpuSetup.VT == 0) //EIP578994**
        return  ShowOnlyItem;
    return  VisibleItem;
}

UINT8	AutoDetectTXT()
{
//EIP578994>>**
    if (SaSetup.EnableVtd == 0){
        return ShowOnlyItem;
    }
    return VisibleItem;
//EIP578994<<**
}

UINT8	AutoDetectTurboMode()
{
    if(CpuSetup.EnableGv == 0)
        return  InvisibleItem;
    return  VisibleItem;
}

//  >>>>>>>>>>>>>>>>>>>>>>>> CPU Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>

//  <<<<<<<<<<<<<<<<<<<<<<<< AMT Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<
//EIP603746 >>*
UINT8	AutoDetectAMT()
{
   if((SetupData.OemBoardID == 0x2) || (SetupData.OemBoardID == 0x4)){
        return  InvisibleItem;
   }
   if(PchSetup.PchLan == 0) //EIP577588**
        return  ShowOnlyItem;
    return  VisibleItem;
}
#if 0 
UINT8	AutoDetectAMTReset()
{
    if(SetupData.PchLan == 0 || SetupData.Amt == 0)
        return  ShowOnlyItem;
    return  VisibleItem;
}
#endif
UINT8	AutoDetectAMTConfig()
{
//EIP591736 [USI][Lenovo-AIO][M90a-2]"Press <Ctrl-P> to Enter MEBx" BIOS Item can't be changed by CFGWinGUI TOOL >>/*
//    M838: CFGWinGUI執行 List All後，setting.txt不出現CtrlPEnterMEBx。
//    M90a: CFGWinGUI執行 List All後，setting.txt須出現CtrlPEnterMEBx。
//    M930: CFGWinGUI執行 List All後，setting.txt須出現CtrlPEnterMEBx。
    if((SetupData.OemBoardID == 0x2) || (SetupData.OemBoardID == 0x4)){
        return  InvisibleItem;
    } else {
      if(PchSetup.PchLan == 0 || MeSetup.Amt == 0) //EIP577588**
        return  ShowOnlyItem;
    }
//EIP591736 [USI][Lenovo-AIO][M90a-2]"Press <Ctrl-P> to Enter MEBx" BIOS Item can't be changed by CFGWinGUI TOOL <<*/
    return  VisibleItem;
}

UINT8	HideAmtItemsFor848z()
{
    if((SetupData.OemBoardID == 0x2) || (SetupData.OemBoardID == 0x4))
        return  InvisibleItem;
    return  VisibleItem;
}
//EIP603746 <<*
#if 0
//  >>>>>>>>>>>>>>>>>>>>>>>> AMT Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>

//  <<<<<<<<<<<<<<<<<<<<<<<< iFFS Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<
UINT8	AutoDetectS3RtcWake()
{
    if(SetupData.EnableIffs == 0)
		return	InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectActivePageSupport()
{
    if(SetupData.HIDE_ITEM == 0 || SetupData.HIDE_ITEM == 1)
		return	InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectS3WakeTimeMin()
{
    if(SetupData.EnableIffs == 0 || SetupData.EntryOnS3RtcWake == 0)
		return	InvisibleItem;
    return  VisibleItem;
}

//  >>>>>>>>>>>>>>>>>>>>>>>> iFFS Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>

//  <<<<<<<<<<<<<<<<<<<<<<<< SIIP Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<
UINT8	AutoDetectCpuCrid()
{
    if(SetupData.IntelSippSupport == 1)
        return  VisibleItem;
    else
        return  ShowOnlyItem;
}

UINT8	AutoDetectChipsetCrid()
{
    if(SetupData.IntelSippSupport == 1)
        return  VisibleItem;
    else
        return ShowOnlyItem;
}

//  >>>>>>>>>>>>>>>>>>>>>>>> SIIP Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>
#endif
//  <<<<<<<<<<<<<<<<<<<<<<<< Wakeup Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<
UINT8	AutoDetectWakeOnLan()
{
    if(SetupData.SmartPowerOn == 1)
        return InvisibleItem;
    if(SetupData.WakeOnLanLockHide == 2)
        return  ShowOnlyItem;
    if(SetupData.WakeOnLanLockHide == 1)
        return  InvisibleItem;
    return  VisibleItem;
}


UINT8	AutoDetectWakeAlarm()
{
    if(RtcWakeData.ALARM_Wake == 3)
        return  ShowOnlyItem;
    return  VisibleItem;
}

UINT8   AutoDetectWakeAlarmWeek()
{
    if(RtcWakeData.ALARM_Wake == 0 || RtcWakeData.ALARM_Wake == 1 || RtcWakeData.ALARM_Wake == 3 || RtcWakeData.ALARM_Wake == 4)
        return  ShowOnlyItem;
    return  VisibleItem;
}

UINT8   AutoDetectWakeAlarmTime()
{
    if(RtcWakeData.ALARM_Wake == 3 || RtcWakeData.ALARM_Wake == 4)
        return  ShowOnlyItem;
    else
        return  VisibleItem;
}

UINT8   AutoDetectWakeAlarmDate()
{
    if(RtcWakeData.ALARM_Wake == 1 || RtcWakeData.ALARM_Wake == 2 || RtcWakeData.ALARM_Wake == 3 || RtcWakeData.ALARM_Wake == 4)
        return  ShowOnlyItem;
    return  VisibleItem;
}

UINT8	AutoDetectUserDefinedAlarmWeek()
{
	if(RtcWakeData.ALARM_Wake == 0 || RtcWakeData.ALARM_Wake == 1 || RtcWakeData.ALARM_Wake == 2 || RtcWakeData.ALARM_Wake == 3)
		return  ShowOnlyItem;
	else
		return  VisibleItem;;
}

UINT8   AutoDetectDustFilterAlter()
{
#if defined(DustFilterAlert_SUPPORT) && DustFilterAlert_SUPPORT == 1
    if(DustFilterAlertSupportVar.Supported == 0)
        return InvisibleItem;
    return VisibleItem;
#else
    return InvisibleItem;
#endif
}

UINT8   AutoDetectHDDPreDelayTime()
{
#if defined(HddPreDelay_SUPPORT) && HddPreDelay_SUPPORT == 1
    return VisibleItem;
#else
    return InvisibleItem;
#endif
}

//*Security*//

UINT8   AutoDetectPasswordEncryptionAlgorithm()
{
    if(LnvAnyPasswordPresent.Present) return ShowOnlyItem;
    return VisibleItem;
}

UINT8   AutoDetectAccessSecuritySettings()
{
    return VisibleItem;
}

UINT8   AutoDetectAccessSMP()
{
    return VisibleItem;
}

UINT8   AutoDetectMaxPasswordRetry()
{
    if(CustomPasswordMode) return VisibleItem;
    return InvisibleItem;
}
UINT8   AutoDetectPasswordChangeTime()
{

    if(CustomPasswordMode) return VisibleItem;
    return InvisibleItem;

}

//# 0 - not support
//# 1 - support
//# default(0xFF) - not define
UINT8   AutoDetectKeyboardSelection()
{
    if(LnvPostFlag->LnvKbdLayoutSupported == 1) return VisibleItem;
    return InvisibleItem;
}

UINT8   AutoDetectRollBackSupport()
{
#if defined LEMSecureFlash_SUPPORT && LEMSecureFlash_SUPPORT == 1
    return  VisibleItem;
#else
    return InvisibleItem;
#endif
}

UINT8   AutoDetectFlashing_Check_PAP_Enable()
{
#if defined OEMPWDCK_WRAPPER_SUPPORT && OEMPWDCK_WRAPPER_SUPPORT == 1
    return  VisibleItem;
#else
    return InvisibleItem;
#endif
}

UINT8   AutoDetectWindowsUEFIFirmwareUpdate()
{
#if defined SUPPORT_ESRT && SUPPORT_ESRT == 1
    if(RomholeLogoStruc.CNRomholeLogoType == 1)
        return InvisibleItem;
    return  VisibleItem;
#else
    return InvisibleItem;
#endif
}

UINT8   AutoDetectReqPOPonSystemBoot()
{
#if defined LEMPapPop_SUPPORT && LEMPapPop_SUPPORT == 1
    return  VisibleItem;
#else
    return InvisibleItem;
#endif
}

UINT8   AutoDetectReqPOPonRstQuestion()
{
#if defined LEMPapPop_SUPPORT && LEMPapPop_SUPPORT == 1
    return  VisibleItem;
#else
    return InvisibleItem;
#endif
}

UINT8   AutoDetectPOPChangeable()
{
#if defined LEMPapPop_SUPPORT && LEMPapPop_SUPPORT == 1
    if(PapInSystemOem == FALSE)
        return InvisibleItem;
    return  VisibleItem;
#else
    return InvisibleItem;
#endif
}

UINT8   AutoDetectReqPapBeforePopupMenu()
{
#if defined LEMPapPop_SUPPORT && LEMPapPop_SUPPORT == 1
    return  VisibleItem;
#else
    return InvisibleItem;
#endif
}

UINT8   AutoDetectUsbMassAccessProtection()
{
#if defined SmartUsbFunction_SUPPORT && SmartUsbFunction_SUPPORT == 1
    return  VisibleItem;
#else
    return InvisibleItem;
#endif
}

UINT8 AutoDetectSecureWipeEnable()
{
#if defined LenovoSecureWipe_SUPPORT && LenovoSecureWipe_SUPPORT == 1
    return  VisibleItem;
#else
    return InvisibleItem;
#endif
}

UINT8   AutoDetectFingerPrintClear()
{
#if defined(FINGER_PRINT_SUPPORT) && FINGER_PRINT_SUPPORT == 1
    if(LEMFingerPrintVar.Present == 0)
        return ShowOnlyItem;
    return  VisibleItem;
#else
    return InvisibleItem;
#endif
}

//  <<<<<<<<<<<<<<<<<<<<<<<< TCG Feature Setup Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.>>-
/*
UINT8 AutoDetectTpmSupport()
{
    if(SetupData.TpmHWPresent != 2 && SetupData.TpmHWPresent != 3)  
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8 AutoDetectTpmEnable()
{
    if(SetupData.TpmSupport ==0 || SetupData.TpmHWPresent = 2)
        return InvisibleItem;
    return VisibleItem;
}
*/
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.<<-

UINT8   AutoDetectTPMPReqForProvision()
{
    if( SetupData.TpmSupport == 0 || SetupData.TpmEnable == 0 || SetupData.TpmHWPresent != 1)
        return  InvisibleItem;
    return VisibleItem;
}

UINT8   AutoDetectTPMPReqForClear()
{
    if(SetupData.TpmSupport == 0 || SetupData.TpmEnable == 0 || SetupData.TpmHWPresent != 1)
        return  InvisibleItem;
    return VisibleItem;
}
//  >>>>>>>>>>>>>>>>>>>>>>>> TCG Feature Setup Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>

UINT8   AutoDetectComputraceAction()
{
#if defined(Computrace_SUPPORT) && Computrace_SUPPORT == 1
    if(CptVar.CurrentState==1)
        return ShowOnlyItem;
//    if(SetupData.ComputraceAction==2)
//        return ShowOnlyItem;
    return  VisibleItem;
#else
    return InvisibleItem;
#endif
}

UINT8   AutoDetectNOLSwitch()
{
#if defined(NETWORK_OFFLINE_LOCKER_SUPPORT) && NETWORK_OFFLINE_LOCKER_SUPPORT == 1
    return ShowOnlyItem;
#else
    return InvisibleItem;
#endif
}

UINT8   AutoDetectAllow3rdPartyUEFICA()
{
    if(UefiCaVar.Present == 0)
        return InvisibleItem;    
#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT
    if(SetupData.LEMDeviceGuard == 1)
        return ShowOnlyItem;
#endif
    return VisibleItem;
}

UINT8   AutoDetectLEMDeviceGuard()
{
#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT == 1
    if(LEMDeviceGuardSupported == 0)
        return InvisibleItem;
    return VisibleItem;
#else
    return InvisibleItem;
#endif
}

UINT8   AutoDetectChassisIntrusion()
{
#if defined LemChassisIntrusio_SUPPORT && LemChassisIntrusio_SUPPORT == 1
    if(LEMProductType.ProductType == LNV_PRODUCT_CONSUMER)
        return InvisibleItem;
    return VisibleItem;
#else
    return InvisibleItem;
#endif
}

UINT8   AutoDetectConfigChangeDetectEnable()
{
#if defined ErrorMessage_SUPPORT && ErrorMessage_SUPPORT == 1
    if(LEMProductType.ProductType == LNV_PRODUCT_CONSUMER)
        return InvisibleItem;
    return VisibleItem;
#else
    return InvisibleItem;
#endif
}

UINT8   AutoDetectPost0199ErrorEnable()
{
#if defined ErrorMessage_SUPPORT && ErrorMessage_SUPPORT == 1
    if(LEMProductType.ProductType == LNV_PRODUCT_CONSUMER)
        return InvisibleItem;
    return VisibleItem;
#else
    return InvisibleItem;
#endif
}

//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.>>++
UINT8   AutoDetectFirstBootDevice()
{
    if(CheckMfgDone())
     return VisibleItem;    
    return InvisibleItem;
}
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.<<++

//*Startup*//
UINT8   AutoDetectBootOptionFilter()
{
#if defined OemExBootOrder_SUPPORT && OemExBootOrder_SUPPORT == 1
#if defined CSM_SUPPORT && CSM_SUPPORT == 1 
    if(SetupData.CsmSupport == 0)
        return InvisibleItem;
    return VisibleItem;
#endif
#endif
    return InvisibleItem;
}
UINT8   AutoDetectLNVBootPriority()
{
#if defined OemExBootOrder_SUPPORT && OemExBootOrder_SUPPORT == 1
#if defined CSM_SUPPORT && CSM_SUPPORT == 1 
    if(SetupData.CsmSupport == 0 || SetupData.BootOptionFilter == 1 || SetupData.BootOptionFilter == 2)
        return InvisibleItem;
    return VisibleItem;
#endif
#endif
    return InvisibleItem;
}
UINT8   AutoDetectNumlock()
{
#if defined MainPage_SUPPORT && MainPage_SUPPORT == 1
    return VisibleItem;
#endif
    return InvisibleItem;
}
UINT8   AutoDetectOPTKEYDISP()
{
#if defined LNV_LEGACY_TVT_SUPPORT && LNV_LEGACY_TVT_SUPPORT == 1
    if(SetupData.OsOptimize == 1)
        return InvisibleItem;
    return VisibleItem;
#endif
    return InvisibleItem;
}
UINT8   AutoDetectOPTKEYDISPSTYLE()
{
#if defined LNV_LEGACY_TVT_SUPPORT && LNV_LEGACY_TVT_SUPPORT == 1
    if(SetupData.STARTUP_OPTKEYDISP == 0)
        return InvisibleItem;
    return VisibleItem;
#endif
    return InvisibleItem;
}
UINT8   AutoDetectSerialNumberStyle()
{
    //if(SetupData.HIDE_ITEM == 0)
        return  HidedChangableItem;
    //return  VisibleItem;
}

//*Exit*//
UINT8   AutoDetectOsOptimize()
{
#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT
    if(SetupData.LEMDeviceGuard == 1)
        return ShowOnlyItem;
#endif
    
    return VisibleItem;
}

//  >>>>>>>>>>>>>>>>>>>>>>>> Wakeup Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>
#if 0
//  <<<<<<<<<<<<<<<<<<<<<<<< CMP Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<
UINT8	AutoDetectCmpCtrl()
{
    if(BoardId == 0x05)
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8	AutoDetectCmpStatus()
{
    if(BoardId == 0x05)
        return  InvisibleItem;
	if(SetupData.CmpCtrl == 0x00 || SetupData.CmpCtrl == 0x01)
		return	ShowOnlyItem;
    return  VisibleItem;
}

//  >>>>>>>>>>>>>>>>>>>>>>>> CMP Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>

//  <<<<<<<<<<<<<<<<<<<<<<<< HDP Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<
UINT8	AutoDetectReqHDPonRst()
{
#if defined CMP_SUPPORT && CMP_SUPPORT == 1
	if(SetupData.CmpStatus == 0x02 || StoreAssertIDFlag.AssertID_Status_Flag == 0)  
    	return  InvisibleItem;
#else
    if(StoreAssertIDFlag.AssertID_Status_Flag == 0)  
    	return  InvisibleItem; // Not hdd connect
#endif
	return VisibleItem;
}

//  >>>>>>>>>>>>>>>>>>>>>>>> HDP Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>

UINT8   AutoDetectPCDoctorSupport()
{
	if(SetupData.HIDE_ITEM == 0)
		return	 InvisibleItem;
    return  HidedChangableItem;
}    

//  <<<<<<<<<<<<<<<<<<<<<<<< FingerPrint Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<
UINT8	AutoDetectUPEK_FP_SETTING()
{
	if(BoardId == 0x05)
        return InvisibleItem;
	return	VisibleItem;
}

//  >>>>>>>>>>>>>>>>>>>>>>>> FingerPrint Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>

//  <<<<<<<<<<<<<<<<<<<<<<<< ChassisIntrusion Auto Detect <<<<<<<<<<<<<<<<<<<<<<<<<<
UINT8	AutoDetectChassisIntrusion()
{
	if(PapInSystemOem == FALSE || BoardId == 0x05)
		return	InvisibleItem;
	return	VisibleItem;
}

//  >>>>>>>>>>>>>>>>>>>>>>>> ChassisIntrusion Auto Detect >>>>>>>>>>>>>>>>>>>>>>>>>>

UINT8	AutoDetectSilentBoot()
{
	if(SetupData.HIDE_ITEM == 0)
 		return  InvisibleItem;
	return	VisibleItem;
}

#endif //#if 0


UINT8   AutoDectectUsbTimingEX()
{
    if( SetupData.UsbSupport == 1 )
        return VisibleItem;
    return InvisibleItem;
}

UINT8   AutoDetectUsbPort3To8()
{
    if(SetupData.UsbSupport == 0 || SetupData.UsbRearPort == 0 )
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8   AutoDetectSataHotPlug()
{
    if(PchSetup.PchSata == 0)
        return  InvisibleItem;
    return  VisibleItem;
}

UINT8   AutoDetectAudio()
{
    if(PchSetup.PchHdAudio == 0)
        return InvisibleItem;
    return VisibleItem;
}

UINT8   AutoDetectCamera()
{
    if(SetupData.CameraDetect == 1 )
        return VisibleItem;
    return InvisibleItem;
}
UINT8   AutoDetectTouchScreen()
{
    if(SetupData.TouchScreenDetect == 1 )
        return VisibleItem;
    return InvisibleItem;
}
UINT8   AutoDetectCardReader()
{
    if(SetupData.CardReaderDetect == 1 )
        return VisibleItem;
    return InvisibleItem;
}

//EIP604618 [Lenovo][USI][M90a-2] "AbsolutePersistenceModule" BIOS Item WMI function has error.>>/*
#if defined(ExtendedComputrace_Support) && (ExtendedComputrace_Support == 1)
UINT8   AutoDetectComputrace()
{
    if( SetupData.ComputraceAction == 2)
        return InvisibleItem;
    return VisibleItem;
}
#endif
//EIP604618 [Lenovo][USI][M90a-2] "AbsolutePersistenceModule" BIOS Item WMI function has error.<<*/

//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function<<*

//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function>>*
SETUP_ITEM_STRUCTURE pItemDataAddr[]={
//Please add code to here for Manchester...
//note: please make sure that the item sequence is matched to wmiswsmi.asl's Name(ITEM, Package() {...}
			//* Devices *//
//Serial Port Setup

            &SetupData.SerialPort[0],              GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectComA,                      	// 0
        //    &SetupData.ComBIo,                    GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectComB,

        //Parallel Port Setup
        //    &SetupData.LptIo,                     GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectLptIo,                     
        //    &SetupData.LptMode,                   GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectLptMode,                   
        //    &SetupData.LptEppVer,                 GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectLptEppVer,                 
        //    &SetupData.LptEcpDma,                 GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectLptEcpDma,                 
        //    &SetupData.LptIrq,                    GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectLptIrq,                    
            
        //USB Setup
        //    &SetupData.Usb30ExtCard,              GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectExtUsb30Card,               
            &SetupData.UsbSupport,                GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                  // 1
            &SetupData.UsbTimingEX,               GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                 					// 2
        //    &gUsbSupportSetup.UsbLegacySupport,   GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsbLegacySupport,          
        //    &SetupData.PchUsb30PBootMode,         GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsb30Support,              
        //    &SetupData.UsbFrontPort,           GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsbFrontAndRear,              //EIP570571 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 01 --
            &SetupData.UsbSidePort,            GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsbFrontAndRear,             	// 3 //EIP570571 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 01 ++
            &SetupData.UsbPort[0],             GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsbPort1To2,                 	// 4
            &SetupData.UsbPort[1],             GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsbPort1To2,                 	// 5 
        //    &SetupData.UsbRearPort,            GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsbFrontAndRear,             	//EIP570571 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 01 --
            &SetupData.UsbPort[2],             GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsbPort3To8,                 	// 6
            &SetupData.UsbRearPort,            GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsbFrontAndRear,             	// 7 //EIP570571 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 01 ++
            &SetupData.UsbPort[3],             GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsbPort3To8,                 	// 8
            &SetupData.UsbPort[4],             GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsbPort3To8,                 	// 9
            &SetupData.UsbPort[5],             GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsbPort3To8,                 	// 10
            &SetupData.UsbPort[6],             GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsbPort3To8,                 	// 11
        //    &SetupData.UsbPort[7],             GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsbPort3To8,                 	//EIP570571 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 01 --
        //    &SetupData.PchUsbPort[8],             GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsbPort9To10,              
        //    &SetupData.PchUsbPort[9],             GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsbPort9To10,              
        //    &SetupData.UsbCableDetect,            GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsbCable,                  
        //    &SetupData.UsbBTDetect,               GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsbBluetooth,              

        //ATA Drive Setup
            &PchSetup.PchSata,                          GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                            // 12
            &PchSetup.SataPort[0],                      GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectSataPort0,             // 13
            &PchSetup.SataPort[1],                      GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectSataPort0,             // 14 //EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.++ ITEM_CONTROL_FUNCTION same with AutoDetectSataPort0
            &PchSetup.SataHotPlug[1],                   GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectSataHotPlug,           // 15
        //    &SetupData.SataPort[OFFSET_1],          GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectSataPort1,                 
        //    &SetupData.SataPort[OFFSET_2],          GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectSataPort2,                 
        //    &SetupData.SataPort[OFFSET_3],          GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectSataPort3,                 
        //    &SetupData.SataPort[OFFSET_4],          GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectSataPort4,                 
        //    &SetupData.SataPort[OFFSET_5],          GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectSataPort5,                 
            &PchSetup.SataInterfaceMode,                SecurityGroup2 , (ITEM_CONTROL_FUNCTION)AutoDetectSataMode,				// 16 //EIP590324*
        //    &SetupData.SataNativeMode,              GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectSataNativeMode,           
        //    &SetupData.DustFilterAlter,             GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectDustFilterAlter,         
            &SetupData.HDDPreDelayTime,                 GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                            // 17
            
        //Video Setup
            &SetupData.PrimaryDisplayOem,               GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                            // 18
            &SaSetup.IgdDvmt50PreAlloc,                 GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectVideoMode,             // 19
            &SaSetup.IgdDvmt50TotalAlloc,               GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectVideoMode,             // 20
        //    &SetupData.MultiMonitor,              GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectMultiMonitor,              
        //    &SetupData.PAVP,                      GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectPVAP,                      

        // Audio Setup
            &PchSetup.PchHdAudio,                       GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                            // 21
            &SetupData.AudioIntelSpeaker,               GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectAudio,                 // 22
            &SetupData.AudioMicroPhone,                 GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectAudio,                 // 23

        // Network Setup
            &PchSetup.PchLan,                           GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                            // 24 //EIP577588**
        //    &SetupData.PxeBootOption,             GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectPxeBootOption,
            &SetupData.NetworkWirelessLan,              GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                      		// 25
            &SetupData.WirelessLanPxeBoot,              GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                      		// 26
            &SetupData.WirelessAutoDisconnection,       GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                      		// 27
            &mNetworkStackData.Ipv4Pxe,                 GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                            // 28
            &mNetworkStackData.Ipv6Pxe,                 GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                            // 29

//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error. >>++
        //Devices
            &SetupData.IntegratedCamera,                GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectCamera,                // 30
            &SetupData.CardReader,                      GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectCardReader,            // 31
            &SetupData.BlueTooth,                       GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                            // 32
            &SetupData.TouchScreen,                     GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectTouchScreen,           // 33
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error. <<++
//EIP589340 [USI][Lenovo-AIO][M90a-2] BIOS Item "Express Card" need to be hidden >>--
//-            &SetupData.ExpressCard,                     GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                
//-            &SetupData.FrontButtonsCtrl,                GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                
//-            &SetupData.SideButtonsCtrl,                 GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                
//EIP589340 [USI][Lenovo-AIO][M90a-2] BIOS Item "Express Card" need to be hidden <<-

                    //* Advanced *//
        // Rapid Drive Support
        //  &SetupData.PxeBootOption,               GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectRapidDriveSupport,         

        //Intel Anti-Theft Technology Configuration
        //    &SetupData.TdtConfig,                 GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectTDT,                       
        //    &SetupData.TdtEnterSuspendState,      GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectTdtSuspend,                

            // AOAC Configuration
        //    &SetupData.AOACCONFIGURATION,         GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                
        //    &SetupData.AOACNOTIFICATION,          GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectAOAC,                      
        //    &SetupData.AOACWLAN,                  GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectAOAC,                      
        //    &SetupData.AOACWWAN,                  GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectAOAC,                      


        // CPU Setup
        //    &CpuSetup.EnableGv,                     GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                              //EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.--
            &CpuSetup.EnableHwp,                    GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                // 34 // EIP590282 [USI][Lenovo-AIO][M90a-2]Can't find "Intel(R) Speed Shift Technology" BIOS item+
            
            &CpuSetup.HyperThreading,               GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectHTD,                       // 35
            &CpuSetup.ActiveCoreCount,              GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectCoreMultiProcessing,       // 36
        //    &SetupData.HTD,                       GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectHTD,                       
        //    &SetupData.XDBit,                     GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectXDBit,                     
            &CpuSetup.VT,                           GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                        		// 37
            &SaSetup.EnableVtd,                     GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectVTd,                       // 38
            &CpuSetup.Txt,                          GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectTXT,                       // 39
            &SetupData.ControlIommu,                GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                // 40
            &CpuSetup.EnableC1e,                    GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                // 41
            &CpuSetup.PkgCStateLimit,               GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                // 42
            &CpuSetup.TurboMode,                    GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectTurboMode,                 // 43  
            
//EIP603746- #if defined Project_Type && Project_Type == 0 //EIP590324_2 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.++
        // Intel(R) Manageability
            &MeSetup.Amt,                           GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectAMT,                       // 44
        //    &SetupData.UnConfigureMe,             GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectAMTReset,                  
            &SetupData.IntelMebxEnter,              GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectAMTConfig,                 // 45

            &SetupData.IntelSolMode,                GeneralGroup  , (ITEM_CONTROL_FUNCTION)HideAmtItemsFor848z,              	// 46
            &MeSetup.UsbProvision,                  GeneralGroup  , (ITEM_CONTROL_FUNCTION)HideAmtItemsFor848z,              	// 47
//EIP603746- #endif //EIP590324_2 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.++

        // Intel(R) Software Guard Extensions
        //    &CpuSetup.EnableSgx,                    GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                


        // Intelr Fast Flash Standby
        //  &SetupData.EnableIffs,                  GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                
        //  &SetupData.EntryOnS3RtcWake,            GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectS3RtcWake,                 
            //&SetupData.EntryOnS3CritBattWake,     GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                
        //  &SetupData.ActivePageThresholdSupport,  GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectActivePageSupport,         
            
        //
            &SetupData.IntelSippSupport,            GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                // 48
        //    &SetupData.EnableNbCrid,              GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectCpuCrid,                   
        //    &SetupData.PchEnableCrid,             GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectChipsetCrid,               

                    //*Power*//
            &SetupData.AC_Support,                  GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                // 49
            &SetupData.EnhancedPwrSaveMode,         GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                // 50
            &SetupData.SmartPowerOn,                GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                // 51

            // Intelligent Cooling Engine (ICE)
            &SetupData.IcePerfMode,                 GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                // 52
        //    &SetupData.IceThermalAlert,           GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                

            // Automatic Power On
            &SetupData.LEMWakeOnLanS5,               GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                               // 53 //EIP577588*
        //    &SetupData.WakeOnPciModemS5,          GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                
        //    &SetupData.WakeOnRingS5,              GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                
        //    &SetupData.WakeOnPCIDev,              GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                
            
                &RtcWakeData.ALARM_Wake,            GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                // 54
        //        &RtcWakeData.RTCStartupSequence,    GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectWakeAlarm,               // EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.
                &SetupData.LEM_HIDE_ITEM,           GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectWakeAlarmTime,             // 55
                &SetupData.LEM_HIDE_ITEM,           GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectWakeAlarmDate,             // 56
                &RtcWakeData.AlarmWeek,             GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectWakeAlarmWeek,             // 57
                //User Defined Alarm//
                &RtcWakeData.UserDefineAlarmSunday,     GeneralGroup , (ITEM_CONTROL_FUNCTION)AutoDetectUserDefinedAlarmWeek,   // 58
                &RtcWakeData.UserDefineAlarmMonday,     GeneralGroup , (ITEM_CONTROL_FUNCTION)AutoDetectUserDefinedAlarmWeek,   // 59
                &RtcWakeData.UserDefineAlarmTuesday,    GeneralGroup , (ITEM_CONTROL_FUNCTION)AutoDetectUserDefinedAlarmWeek,   // 60
                &RtcWakeData.UserDefineAlarmWednesday,  GeneralGroup , (ITEM_CONTROL_FUNCTION)AutoDetectUserDefinedAlarmWeek,   // 61
                &RtcWakeData.UserDefineAlarmThursday,   GeneralGroup , (ITEM_CONTROL_FUNCTION)AutoDetectUserDefinedAlarmWeek,   // 62
                &RtcWakeData.UserDefineAlarmFriday,     GeneralGroup , (ITEM_CONTROL_FUNCTION)AutoDetectUserDefinedAlarmWeek,   // 63
                &RtcWakeData.UserDefineAlarmSaturday,   GeneralGroup , (ITEM_CONTROL_FUNCTION)AutoDetectUserDefinedAlarmWeek,   // 64
                &SetupData.LEM_HIDE_ITEM,               GeneralGroup , (ITEM_CONTROL_FUNCTION)AutoDetectUserDefinedAlarmWeek,   // 65

                    //*Security*//
        //    &SetupData.CmpCtrl,                   GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectCmpCtrl,                   
                
            //WMI cannot change password algorithm : Setup Layout Spec 200428  //EIP536527
            //&SetupData.PasswordEncryptionAlgorithm,     GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectPasswordEncryptionAlgorithm,          
            
        //    &SetupData.MaxPasswordRetry,            GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectMaxPasswordRetry,          
        //    &SetupData.PasswordChangeTime,          GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectPasswordChangeTime,        
        //"Keyboard Layout"
//#if defined(KeyboardLayouts_SUPPORT) && (KeyboardLayouts_SUPPORT == 1)
   //(UINT8 *)&SetupData.KeyboardSelection,           GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectKeyboardSelection,         
//#endif
//EIP576806>>**
            &SetupData.AccessSecuritySettings,          AclPolicyGroup  , (ITEM_CONTROL_FUNCTION)NULL,           				// 66
            &SetupData.AccessSMP,                       AclPolicyGroup  , (ITEM_CONTROL_FUNCTION)NULL,           				// 67
//EIP576806<<**
            &SetupData.Require_HDP_On_SystemBoot,       GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,           					// 68
            &SetupData.BlockSidSetup,       			SecurityGroup2 , (ITEM_CONTROL_FUNCTION)NULL,           					// 69 //EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.	
            &SetupData.SetMinimumPasswordLength,        GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                            // 70
            &SetupData.SetStrongPassword,               GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                            // 71
#if defined(KeyboardLayouts_SUPPORT) && (KeyboardLayouts_SUPPORT == 1)                                                          
            (UINT8 *)&SetupData.KeyboardSelection,               GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                   // 72
#endif
            &SetupData.ReqPOPonSystemBoot,              GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,           					// 73
            &SetupData.ReqPOPonRstQuestion,             GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                            // 74
            &SetupData.ReqPapBeforePopupMenu,           GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                            // 75
            &SetupData.Flashing_Check_PAP_Enable,       GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                            // 76
            &SetupData.POPChangeable,                   GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectPOPChangeable,         // 77 //EIP577588*
            &SetupData.AllowPPResetSVP,                 GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,           					// 78
            &SetupData.Post0199ErrorEnable,             GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,           					// 79
            &SetupData.SecureRollBackPrevention,        GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,           					// 80
            &SetupData.WindowsUEFIFirmwareUpdate,       GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,           					// 81
            &SetupData.UsbMassAccessProtection,         GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,           					// 82

        //    &SetupData.RollBackSupport,             GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectRollBackSupport,           
        //    &SetupData.Flashing_Check_PAP_Enable,   GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectFlashing_Check_PAP_Enable, 
        //    &SetupData.WindowsUEFIFirmwareUpdate,   GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectWindowsUEFIFirmwareUpdate, 
        //    &SetupData.ReqPOPonSystemBoot,          GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectReqPOPonSystemBoot,        
        //    &SetupData.ReqPOPonRstQuestion,         GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectReqPOPonRstQuestion,       
        //    &SetupData.POPChangeable,               GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectPOPChangeable,             
        //    &SetupData.ReqPapBeforePopupMenu,       GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectReqPapBeforePopupMenu,     
        //    &SetupData.UsbMassAccessProtection,     GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUsbMassAccessProtection,   

        //    &SetupData.PcDoctorSupport,           GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectPCDoctorSupport,           


        // Hard Disk Password
        //    &SetupData.Require_HDP_On_Restart,    GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectReqHDPonRst,               
        //#if FINGER_PRINT_SUPPORT == 1
        // Fingerprint Setup
        //    &SetupData.UPEK_FP_SETTING,           GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectUPEK_FP_SETTING,           
        //    &SetupData.FingerPrintClear,          GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectFingerPrintClear,          
        //#endif
        //    &SetupData.NOLSwitch,                   GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectNOLSwitch,               
        //Computrace "Current Setting"
        //    &SetupData.ComputraceAction,            GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,          
            
        //TCG Feature Setup
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.>>++
            &SetupData.SecureWipeEnable,            SecurityGroup2  , (ITEM_CONTROL_FUNCTION)NULL,           						// 83
#if Project_Type == 0 //M90a2, Note: SetupData.TpmSupport for both dTPM and fTPM(SetupData.TpmSupport), we are handling it in WMISwSmi.c
            &AmiWrapperSetup.TpmDeviceSelection,    AclPolicyGroup, (ITEM_CONTROL_FUNCTION)NULL,           						// 84
            //&SetupData.TpmSupport,          		AclPolicyGroup, (ITEM_CONTROL_FUNCTION)NULL,           						
            &SetupData.TpmSupport,                  SecurityGroup1 , (ITEM_CONTROL_FUNCTION)NULL,                                 // 85 //EIP590324_1 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.*
#endif            
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.<<++
        //    &SetupData.TpmSupport,                  SecurityGroup , (ITEM_CONTROL_FUNCTION)AutoDetectTpmSupport,                
        //    &SetupData.TpmEnable,                   SecurityGroup , (ITEM_CONTROL_FUNCTION)AutoDetectTpmEnable,                 
        //    &SetupData.TPMPPRequestForProvisioning, GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectTPMPReqForProvision,       
            &SetupData.TPM2PPRequestForClear,       GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,  //EIP588950 [USI][Lenovo-AIO][M90a-2] After setting password, "security setting" still be setting.                             // 86 //EIP589923 [Lenovo][USI][M90a-2] "Physical Presence for Clear" BIOS item can be changed without password. //EIP588950 [USI][Lenovo-AIO][M90a-2] After setting password, "security setting" still be setting.
        //    &SetupData.TPMPPRequest,                GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                

        //Secure Boot 
            &SecureBootSetupData.SecureBootSupport, GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,    							// 87 //EIP576805
            &SetupData.Allow3rdPartyUEFICA,         GeneralGroup,   (ITEM_CONTROL_FUNCTION)AutoDetectAllow3rdPartyUEFICA,

//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.>>*
#if defined(ExtendedComputrace_Support) && (ExtendedComputrace_Support == 1) //EIP604618 [Lenovo][USI][M90a-2] "AbsolutePersistenceModule" BIOS Item WMI function has error.--
        //Computrace
            &SetupData.ComputraceAction,            GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectComputrace,                // 88
#endif  //EIP604618 [Lenovo][USI][M90a-2] "AbsolutePersistenceModule" BIOS Item WMI function has error.--
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.<<*

            &SetupData.LEMDeviceGuard,              SecurityGroup2 , (ITEM_CONTROL_FUNCTION)NULL,                                // 89
//-            &SetupData.LEMELock,                    GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                             //EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.--
            &SetupData.Chassis_Intrusion_Enable,    GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                // 90
            &SetupData.ConfigChangeDetectEnable,    GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                // 91
        //    &SetupData.Post0199ErrorEnable,         GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectPost0199ErrorEnable,     
            
                        //*Startup*//
            &SetupData.FirstBootDevice,            GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectFirstBootDevice,            // 92 //EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.++
//#if defined CSM_SUPPORT && CSM_SUPPORT == 1
        //    &SetupData.CsmSupport,                  CriticalGroup , (ITEM_CONTROL_FUNCTION)NULL,
        //    &SetupData.BootOptionFilter,            GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectBootOptionFilter,
//#endif
        //    &SetupData.LNVBootPriority,             GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectLNVBootPriority,
        //  &SetupData.QuickBoot,                   GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                
            &SetupData.Numlock,                     GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                // 93 //EIP577588**
            &SetupData.LNVFastBoot,                 GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                // 94
        //  &SetupData.KbdError,                    GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                              
            &SetupData.STARTUP_OPTKEYDISP,          GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                // 95
            &SetupData.STARTUP_OPTKEYDISPSTYLE,     GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectOPTKEYDISPSTYLE,           // 96
            &SetupData.ReservedSetupData_Byte_0,    GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                                // 97 USBBootSupport
        //  &SetupData.STARTUP_DEVMENUPROMPT,       GeneralGroup  , (ITEM_CONTROL_FUNCTION)NULL,                              
            
        //    &SetupData.Serial_Num_Style,            GeneralGroup  , (ITEM_CONTROL_FUNCTION)AutoDetectSerialNumberStyle,
            
                        //*Exit*//
        //    &SetupData.OsOptimize,                  CriticalGroup , (ITEM_CONTROL_FUNCTION)AutoDetectOsOptimize,
        //  NULL, NULL, //Please remove it, when you porting the function.
};
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function<<*
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1   
EX_BOOT_SEQUENCE_ITEM *pOemExBootOrder = NULL;

UINTN   OemExBootOrderSize = 0;

#else
BOOT_ORDER_ITEM *pOemExBootOrder[4]={
        NULL,
		NULL,
        NULL,        
        NULL
};
UINTN	OemExBootOrderSize[4] = {0,0,0,0};
#endif
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
