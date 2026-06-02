//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Token.h>
#include <AmiDxeLib.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#if defined (LenovoSelfhealingEC_RoT_SUPPORT) && (LenovoSelfhealingEC_RoT_SUPPORT == 1)
#include <Library\EcrotCmdLib.h>
#endif
#include <BiosSwSmiCommon.h>

/** 
    EC ROT Protecting Setting

    @param EFI_OEM_SWSMI_CPU_STATE  *OemSwSmiCpuState
    
    AH = 07h
    BL = 0ah
    CX = 00h  Set
    CX = 01h  Clear
    @retval EFI_STATUS
    
**/
#if defined (LenovoSelfhealingEC_RoT_SUPPORT) && (LenovoSelfhealingEC_RoT_SUPPORT == 1)
EFI_STATUS
EcrotProtectingSetting(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*OemSwSmiCpuState
)
{   
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT8           SecProtFlag = 0;
    UINT8           RetStatus = 0xFF;
    
    if (!CheckSupportEcModelWrapper())
        return EFI_UNSUPPORTED;
    
    SecProtFlag =  (UINT8)OemSwSmiCpuState->RegECX;
    if(  ( (SecProtFlag == 1) && MFGDoneSet() )
      || ( (SecProtFlag & 0xFE) != 0 )  ){
         OemSwSmiCpuState->RegEAX |= BIT3;
        return EFI_UNSUPPORTED;
    }
    //Send SEC_PROT_EN to EC
    RetStatus = EcRotSendCmdToEC (EcRotCommandSecProtEn,SecProtFlag,FALSE);
     
    if(!RetStatus)
        OemSwSmiCpuState->RegEAX &= ~BIT3;
    else {
        OemSwSmiCpuState->RegEAX |= BIT3;
        Status = EFI_DEVICE_ERROR;
    }
    
    return  Status;
}
#endif