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
#include <AmiLib.h>
#include <AmiPeiLib.h>
#include <Token.h>
#include <ppi\CspLibPpi.h>
#include <ppi\ReadOnlyVariable.h>
#include <Setup.h>
#include <Library\LEMCSPLib.h>
#include "LEMWakeUp.h"

//--------------------------------------------------------
//			RTCWakeUpInPei 
//--------------------------------------------------------
EFI_STATUS CheckRTCWakeUp(
    IN EFI_PEI_SERVICES **PeiServices,
    SETUP_DATA          *pSetupData,
    BOOLEAN             *WakeUpStatus
)
{
	EFI_STATUS 	                    Status = EFI_SUCCESS;
    UINTN                           Value;
    RTCWAKEUP_STATUS_HOB 	        *pHob;
    EFI_GUID                        guidHob = RTCWAKEUP_STATUS_HOB_GUID;
    //SET DEFAULT;
    *WakeUpStatus  = FALSE; 

	//Get RTC waek up status
    Value=IoRead8(PM_BASE_ADDRESS + 0x01);
	if(Value & 0x04)
        *WakeUpStatus = TRUE;

    if(*WakeUpStatus)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo RTCWakeUp] is RTC Wake up \n"));
    }
    else
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo RTCWakeUp] not RTC Wake up \n"));
    }
	
    Status=(*PeiServices)->CreateHob(PeiServices, EFI_HOB_TYPE_GUID_EXTENSION, sizeof(RTCWAKEUP_STATUS_HOB),&pHob);
	if (!EFI_ERROR(Status))
	{
		pHob->Header.Name = guidHob;
		pHob->RTCWakeUpStatus = *WakeUpStatus;
	}

	return Status;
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
