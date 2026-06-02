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

#include <token.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <AmiModulePkg\SmiVariable\SmiVariable.h>
#include <OA2RomHoleData.h>
#include <Library\OEMEMLib.h>
#include <Protocol\RomHoleReplacementProtocol.h>


/**
    SUBFUNCTION Filter

    @param REG_BLOCK* RegBlockPtr
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SceSubFunctionFilter(
    IN REG_BLOCK* RegBlockPtr
)
{
	EFI_STATUS                      Status = EFI_UNSUPPORTED;
    BOOLEAN                         IsMFGDoneSet = FALSE;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SceSubFunctionFilter entry \n"));
    
    Status = pSmst->SmmLocateProtocol (&gRomHoleReplacementSmmProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(!EFI_ERROR(Status))
    {
        Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
        if(!EFI_ERROR(Status))
        {
            if(SysManuSetting.MFGDone) IsMFGDoneSet = TRUE;
        }
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  IsMFGDoneSet = %x \n",IsMFGDoneSet));
    
    Status = EFI_UNSUPPORTED;   //DON'T MODIFY !!!
    
    //SUBFUNCTION Be Filter when return EFI_SUCCESS
    switch((RegBlockPtr->EAX & 0xff00) >> 8){
        case SET_VARIABLE_SUBFUNCTION:
            if(IsMFGDoneSet) Status = EFI_SUCCESS;
            break;
        
        case GET_VARIABLE_SUBFUNCTION:
        case GET_NEXT_VARIABLE_SUBFUNCTION:
        case EXPORT_DATABASE_SUBFUNCTION:
        case COPY_MEMORY_SUBFUNCTION:
            break;
        
        default :
            break;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  SubFun %x %r \n",RegBlockPtr->EAX & 0xff00, Status));
    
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
