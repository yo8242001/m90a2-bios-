//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2020, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

#include <Token.h>
#include <AmiDxeLib.h>
#include <Protocol\SmmBase.h>
#include <Protocol\SmmSwDispatch.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Protocol\LenovoOdometerMetricsProtocol.h>


/**
    Odometer System metrics reset
    This SMI used to reset Odometer System metrics

    @param EFI_OEM_SWSMI_CPU_STATE  *OemSwSmiCpuState
    
    AH = 07h
    BL = 09h
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
OdometerSysMetricsResetFnc(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*OemSwSmiCpuState
)
{   
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_LENOVO_ODOMETER_PROTOCOL    *SmmOdometerProtocol;
    EFI_GUID                        SmmOdometerProtocolGuid = SMM_LENOVO_ODOMETER_PROTOCOL_GUID;


    Status = pSmst->SmmLocateProtocol(&SmmOdometerProtocolGuid, NULL, &SmmOdometerProtocol);
    if (EFI_ERROR(Status))
    {   
        OemSwSmiCpuState->RegEAX |= BIT3;
        return Status;
    }
    Status = SmmOdometerProtocol->ResetMetrics(SmmOdometerProtocol);
    if(!EFI_ERROR(Status))
        OemSwSmiCpuState->RegEAX &= ~BIT3;
    return  Status;
}

//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2020, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
