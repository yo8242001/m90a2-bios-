//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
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
// Revision History
// ----------------
//
// 1. Create component, Duly Du
//
//**********************************************************************
#include "Efi.h"
#include "token.h"
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AmiVfr.h>
#include <Protocol/OemSmiDispatchProtocol.h>
#include "LenovoServiceSwSmi.h"

EFI_GUID gAMITSESetupGuid = AMITSESETUP_GUID;


/**
    Procedure:   LenovoServiceVerifyPassword
    Description: Verify PAP/POP
    
    @param[in] UINT8       *Buffer,
    @param[in] UINT8       CpuBL,
    @param[in] UINT16      BufferLength
    
    @retval EFI_STATUS  EFI_SUCCESS: password is consistent
                        EFI ERROR: password is not consistent
    
**/
EFI_STATUS
LenovoServiceVerifyPassword(
    UINT8       *Buffer,
    UINT8       CpuBL,
    UINT16      BufferLength
)
{
    EFI_STATUS          Status;
    AMITSESETUP         AMITSESetupVar;
    UINTN               VariableSize;

    //the input buffer length should not less than PW_ASSETID_LENGTH
    if(BufferLength<PW_ASSETID_LENGTH) return EFI_INVALID_PARAMETER;

    //try to get PAP/POP 
    VariableSize = sizeof(AMITSESETUP);
	Status = pRS->GetVariable(L"AMITSESetup",
        &gAMITSESetupGuid,
        NULL,
        &VariableSize,
        &AMITSESetupVar
    );
    if(EFI_ERROR(Status)) return Status;

    Status = EFI_UNSUPPORTED;

    if(CpuBL == 0) { //verify POP
        if(!MemCmp((VOID*)&Buffer[0], (VOID*)&AMITSESetupVar.UserPassword[0], PW_ASSETID_LENGTH))
            Status = EFI_SUCCESS;
    } else if(CpuBL == 1) { //verify PAP
        if(!MemCmp((VOID*)&Buffer[0], (VOID*)&AMITSESetupVar.AdminPassword[0], PW_ASSETID_LENGTH))
            Status = EFI_SUCCESS;
    }

    return Status;
}



/**
    Procedure:   LenovoServiceSetPassword
    Description: Set PAP/POP
    
    @param[in] UINT8       *Buffer,
    @param[in] UINT8       CpuBL,
    @param[in] UINT16      BufferLength
    
    @retval EFI_STATUS  EFI_SUCCESS: password is consistent
                        EFI ERROR: password is not consistent
    
**/
EFI_STATUS
LenovoServiceSetPassword(
    UINT8      *Buffer,
    UINT8      CpuBL,
    UINT16     BufferLength
)
{
    EFI_STATUS          Status = EFI_UNSUPPORTED;
    AMITSESETUP         AMITSESetupVar;
    UINTN               VariableSize;
    UINT32              AmiTseAttr = 0;

    //let's verify password firstly, if consistent, return success directly
    Status = LenovoServiceVerifyPassword(Buffer, CpuBL, BufferLength);
    if((Status == EFI_SUCCESS) || (Status == EFI_INVALID_PARAMETER)) return Status;

    //Get PAP/POP 
    VariableSize = sizeof(AMITSESETUP);
	Status = pRS->GetVariable(L"AMITSESetup",
        &gAMITSESetupGuid,
        &AmiTseAttr,
        &VariableSize,
        &AMITSESetupVar
    );
    if(EFI_ERROR(Status)) return Status;
    
    //not consistent, update it
    if(CpuBL == 0) { //update POP
        MemCpy((VOID*)&AMITSESetupVar.UserPassword[0], (VOID*)&Buffer[0], PW_ASSETID_LENGTH);
    } else if(CpuBL == 1) { //update PAP
        MemCpy((VOID*)&AMITSESetupVar.AdminPassword[0], (VOID*)&Buffer[0], PW_ASSETID_LENGTH);
    }

	Status = pRS->SetVariable(
        L"AMITSESetup",
        &gAMITSESetupGuid,
        AmiTseAttr,
        VariableSize,
        &AMITSESetupVar
    );

    return Status;
}


/**
    Procedure:   LenovoServicePasswordHandler
    Description: There are two functions in this hander, first is "Verify Password", the
                 second is "Set Password". If there is no password set, you can call
                 "Set Password" to set it. If there has been a PAP set and you want
                 to change the password, you must call "Verify Password" for
                 authorization first. And a "retry times exceed" tracking also needed.
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                DS:ESI     Password buffer for verification, default length is 128 bytes. (ASCII type)
                ES:EDI     Password buffer for setting, default length is 128 bytes. (ASCII type)
                BL Password type
                    0: POP
                    1: PAP
                BH:     Function
                    0:Verify Password
                    1:Set Password
                    High 16bits: Reserved 
                ECX
                    CX  Length of Password buffer(ds:esi).
                    High 16bits: Length of Password buffer(es:edi).
                AX 0170
    
    @retval EFI_STATUS  EAX 0: Succeed
                            1: Failed
    
**/
EFI_STATUS
LenovoServicePasswordHandler(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{
    EFI_STATUS  Status = EFI_UNSUPPORTED;
    UINT32      CpuEsi, CpuEdi;
    UINT8       CpuBL, CpuBH;
    UINT16      CpuCX, CpuHighCX;
    UINT8       *InputBuffer, *SettingBuffer;
    
    CpuBL = (UINT8)((pOemSwSmiCpuState->RegEBX)&0x000000FF); //password type
    CpuBH = (UINT8)(((pOemSwSmiCpuState->RegEBX)&0x0000FF00)>>8); //function
    CpuCX = (UINT16)((pOemSwSmiCpuState->RegECX)&0x0000FFFF); //buffer length for ESI
    CpuHighCX = (UINT16)(((pOemSwSmiCpuState->RegECX)&0xFFFF0000)>>16); //buffer length for EDI
    CpuEsi = pOemSwSmiCpuState->RegESI; //verification buffer
    CpuEdi = pOemSwSmiCpuState->RegEDI; //setting buffer

    //copy password from input buffer and setting buffer
    InputBuffer = (UINT8*)(CpuEsi);
    SettingBuffer = (UINT8*)(CpuEdi);

    if(CpuBH == 0) { //Verify Password function 
        return LenovoServiceVerifyPassword(InputBuffer, CpuBL, CpuCX);
    } else if(CpuBH == 1) { //Set password
        return LenovoServiceSetPassword(SettingBuffer, CpuBL, CpuHighCX);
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
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
