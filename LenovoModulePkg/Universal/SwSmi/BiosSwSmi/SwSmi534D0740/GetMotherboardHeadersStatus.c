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
// Revision History
// ----------------
// $Log:\Universal\SwSmi\BiosSwSmi\534D0740\GetMotherboardHeadersStatus.c $
// 2015-2-3 15:58:19 
//**********************************************************************


#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <AmiSmm.h>
#include <Library\LEMBSPLib.h>
#include <Protocol\SmmBase.h>
#include <Protocol\SmmSwDispatch.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>


/**
    Procedure:   GetMotherboardHeadersStatus
    Description:  
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *OemSwSmiCpuState
                    AH  =   07h
                    BL  =   06h
             
    
    @retval EFI_STATUS    
                    ECX  ¨C bit 0 = 1 if USB 2.0 header 1 (F_USB1) is connected with cable  
                                  = 0 if cable is not present or USB header is not present               
    
**/
EFI_STATUS
GetMotherboardHeadersStatus(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{   
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT32      *ConnectStatus = 0;

    Status = CheckUsbPortConnectStateHook(ConnectStatus);

    if(!EFI_ERROR(Status)) pOemSwSmiCpuState->RegECX = *ConnectStatus;
    return  Status; 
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

