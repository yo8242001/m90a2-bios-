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

#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <AmiSmm.h>
#include <Protocol\SmmBase.h>
#include <Protocol\SmmSwDispatch.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <GenericVar.h>


/**
    Configure Usb Boot Function
    This SMI used to configure USB Boot function flag

    @param EFI_OEM_SWSMI_CPU_STATE  *OemSwSmiCpuState
    
    AH = 07h
    BL = 08h
    
    ECX = 0, Enable USB Boot function
    ECX = 1, Disable USB Boot function
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ConfigureUsbBootFunction(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*OemSwSmiCpuState
)
{   
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       bUsbBoot = 0;   //0 - Enable USB Boot function; 1 - Disable USB Boot function
    
    
    bUsbBoot = (UINT8)OemSwSmiCpuState->RegECX;
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] ConfigureUsbBootFunction bUsbBoot = %x \n",bUsbBoot));
    
    Status = pRS->SetVariable( LEMConfigureUsbBootMailBoxVarName,
            &gLenovoGlobalVariableGuid,
            EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
            sizeof(UINT8),
            &bUsbBoot
        );
    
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

