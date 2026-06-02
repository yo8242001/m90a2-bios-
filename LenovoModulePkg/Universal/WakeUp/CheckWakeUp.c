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
//
// $Header: $
//
//******************************************************************************

#include <EFI.h>
#include "PEI.h"
#include <AmiLib.h>
#include <AmiPeiLib.h>
#include <Token.h>
#include <PPI\ReadOnlyVariable.h>
#include <Setup.h>
#include <LEMWakeUp.h>
#include <LemProductType.h>
#include <Ppi\LEMPostFlagPpi.h>
#include <Library\LEMBSPPEILib.h>
#include <Ppi\MiscFunctionPortingPpi.h>

EFI_GUID gEfiSetupGuid = SETUP_GUID;
//static EFI_GUID gEfiPeiReadOnlyVariablePpiGuid = EFI_PEI_READ_ONLY_VARIABLE_PPI_GUID;

EFI_STATUS CheckRTCWakeUp(
    IN EFI_PEI_SERVICES **PeiServices,
    SETUP_DATA          *pSetupData,
    BOOLEAN             *WakeUpStatus        
);

//--------------------------------------------------------
//			RTCWakeUpStuHob Entry
//--------------------------------------------------------
EFI_STATUS CheckWakeUp_Entry(
    IN EFI_FFS_FILE_HEADER       *FfsHeader,
    IN EFI_PEI_SERVICES          **PeiServices
)
{
    EFI_STATUS 	                    Status = EFI_SUCCESS;
    BOOLEAN		                    WakeUpStatus = FALSE;
    UINT8                           WakeUpBootModeNow = 0xff;//0: Primary boot sequence
                                                          //1: Auto boot sequence      
                                                          //2: Error boot sequence
                                                          //3: Manufacture boot sequence
    UINTN                           VariableSize;
    SETUP_DATA                      SetupData;
    RTC_WAKE_DATA                   RtcWakeData;
    EFI_PEI_READ_ONLY_VARIABLE_PPI	*ReadOnlyVariable;
    UINT8                           ProductType;
    BOOLEAN  WakeUpMode = FALSE;
    WAKEUP_DEVICE_TYPE              WakeUpDev;
    LEM_POST_FLAG_PPI  * LemPostFlagPpi = NULL;
    MISC_FUNCTION_PORTING_PPI *pMiscFunctionPortingPpi;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] CheckWakeUp_Entry \n"));
    
    LEM_GET_PRODUCT_TYPE(&ProductType);
    Status = (*PeiServices)->LocatePpi(
                PeiServices,
                &gEfiPeiReadOnlyVariablePpiGuid,
                0,
                NULL,
                &ReadOnlyVariable		
                );
    if(EFI_ERROR(Status)) return Status;

    
    
    VariableSize = sizeof(SETUP_DATA);
    Status = ReadOnlyVariable->PeiGetVariable(
                PeiServices,
                L"Setup",
                &gEfiSetupGuid,
                NULL,
                &VariableSize,
                &SetupData
                );
    if(EFI_ERROR(Status)) return Status;
    
//LEM_D20110627_UEFI2.1 >>
    VariableSize = sizeof(RTC_WAKE_DATA);
    Status = ReadOnlyVariable->PeiGetVariable(
                PeiServices,
                L"RtcWakeData",
                &gEfiSetupGuid,
                NULL,
                &VariableSize,
                &RtcWakeData
                );
//LEM_D20110627_UEFI2.1 >>
    if(EFI_ERROR(Status)) return Status;

    Status = (*PeiServices)->LocatePpi(PeiServices,
                                       &gMiscFunctionPortingPpiGuid,
                                       0,
                                       NULL,
                                       &pMiscFunctionPortingPpi);
    if(EFI_ERROR(Status)) return Status;
//1.check Wake on LAN!!! 
    WakeUpStatus = FALSE;
    WakeUpDev = Lan;
    //LEMCheckWakupEventHook(PeiServices,WakeUpDev,&WakeUpStatus);
    Status = pMiscFunctionPortingPpi->CheckWakeupState(PeiServices, WakeUpDev, &WakeUpStatus);

    if(WakeUpStatus == TRUE && SetupData.LEMWakeOnLanS5 != 2) {
        if(SetupData.LEMWakeOnLanS5 == 0) WakeUpBootModeNow = 0;//0: Primary boot sequence
        if(SetupData.LEMWakeOnLanS5 == 1) WakeUpBootModeNow = 1;//1: Auto boot sequence //J_20090916_007
    }
   
//2.check Wake from PCI Modem!!!
    if(ProductType != LNV_PRODUCT_CONSUMER){
        WakeUpStatus = FALSE;
        WakeUpDev = PciModem;
        //LEMCheckWakupEventHook(PeiServices,WakeUpDev,&WakeUpStatus);
        Status = pMiscFunctionPortingPpi->CheckWakeupState(PeiServices, WakeUpDev, &WakeUpStatus);
        if(WakeUpStatus == TRUE && SetupData.WakeOnPciS5 != 2) {
            if(SetupData.WakeOnPciS5 == 0) WakeUpBootModeNow = 0;//0: Primary boot sequence
            if(SetupData.WakeOnPciS5 == 1) WakeUpBootModeNow = 1;//1: Auto boot sequence //J_20090916_007
        }

//3.check Wake from Serial Port Ring!!!
        WakeUpStatus = FALSE;
        WakeUpDev = Ring;
        //LEMCheckWakupEventHook(PeiServices,WakeUpDev,&WakeUpStatus);
        Status = pMiscFunctionPortingPpi->CheckWakeupState(PeiServices, WakeUpDev, &WakeUpStatus);
        if(WakeUpStatus == TRUE && SetupData.WakeOnRingS5 != 2) {
            if(SetupData.WakeOnRingS5 == 0) WakeUpBootModeNow = 0;//0: Primary boot sequence
//            if(SetupData.WakeOnRingS5 == 1) WakeUpBootModeNow = 1;//1: Auto boot sequence //J_20090916_007
        }

//4.check Wake from PCI Device!!!
        WakeUpStatus = FALSE;
        WakeUpDev = PciDevice;
        //LEMCheckWakupEventHook(PeiServices,WakeUpDev,&WakeUpStatus);
        Status = pMiscFunctionPortingPpi->CheckWakeupState(PeiServices, WakeUpDev, &WakeUpStatus);
        if(WakeUpStatus == TRUE && SetupData.WakeOnPCIDev != 2) {
            if(SetupData.WakeOnPCIDev == 0) WakeUpBootModeNow = 0;//0: Primary boot sequence
            if(SetupData.WakeOnPCIDev == 1) WakeUpBootModeNow = 1;//1: Auto boot sequence //J_20090916_007
        }
    }
//5.check Wake Up on Alarm!!!
    WakeUpStatus = FALSE;
    CheckRTCWakeUp(PeiServices,&SetupData,&WakeUpStatus);
//LEM_D20110627_UEFI2.1 >>
/*	
    if(WakeUpStatus == TRUE && SetupData.ALARM_Wake != 3) {
        if(SetupData.RTCStartupSequence == 0) WakeUpBootModeNow = 0;//0: Primary boot sequence
        if(SetupData.RTCStartupSequence == 1) WakeUpBootModeNow = 1;//1: Auto boot sequence //J_20090916_007
    }
*/
    if(WakeUpStatus == TRUE && RtcWakeData.ALARM_Wake != 3) {
        if(RtcWakeData.RTCStartupSequence == 0) WakeUpBootModeNow = 0;//0: Primary boot sequence
        if(RtcWakeData.RTCStartupSequence == 1) WakeUpBootModeNow = 1;//1: Auto boot sequence //J_20090916_007
    }

//LEM_D20110627_UEFI2.1 >>
	
//Post the wakeup flag to end post..
    
    Status = (*PeiServices)->LocatePpi(
                 PeiServices,
                 &gEfiLemPostFlagPpiGuid,
                 0,
                 NULL,
                 &LemPostFlagPpi
                );
    if(EFI_ERROR(Status))   return  Status;

    POST_FLAG_WRITE_MARCO(LemPostFlagPpi, WakeUpMode, sizeof(BOOLEAN), &WakeUpMode);

    if(WakeUpBootModeNow != 0xff){
        WakeUpMode = TRUE;
        POST_FLAG_WRITE_MARCO(LemPostFlagPpi, WakeUpMode, sizeof(BOOLEAN), &WakeUpMode);
        POST_FLAG_WRITE_MARCO(LemPostFlagPpi, CurrentBootSequence, sizeof(UINT8), &WakeUpBootModeNow);
    }
        

   	return EFI_SUCCESS;
}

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
