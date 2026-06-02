//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:Universal\SwSmi\BiosSwSmi\534D0140\ChangeRequirementofPasswordforAFU.c   2013/8/7 14:57:03    CliffZhu $
//
// $Revision: 1 $
//
// $Date: 2013/8/7 14:57:03  $
//******************************************************************************
// Revision History
// ----------------
// $Log:Universal\SwSmi\BiosSwSmi\534D0140\ChangeRequirementofPasswordforAFU.c  $
//
// 1. 2013/8/7 14:57:03    CliffZhu 
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ChangeRequirementofPasswordforAFU.c
//
// Description: 
//		
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <AmiSmm.h>
#include <Setup.h>
#include <GenericVar.h>
#include <AMIVfr.h>
#include <Protocol/SmmBase.h>
#include <Protocol/SmmSwDispatch.h>
#include <Protocol/OemSwSmiDispatchProtocol.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:   ChangeRequirementofPasswordforAFU
    Description: Change requirement of password for aufdos

    @param[in][out]EFI_OEM_SWSMI_CPU_STATE *pOemSwSmiCpuState
    
    @retval EFI_OEM_SWSMI_CPU_STATE *pOemSwSmiCpuState
            
**/
EFI_STATUS
ChangeRequirementofPasswordforAFU(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT32                  CpuEcx = pOemSwSmiCpuState->RegECX;
    UINTN                   VariableSize;
    UINT8                   AFUPswFlagValue;

    switch(CpuEcx) {
        case 0:
            AFUPswFlagValue = 0;
            VariableSize = sizeof(UINT8);
            Status = pRS->SetVariable (
                                AFUPSWFLAG,
                                &gLenovoGlobalVariableGuid,
                                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                VariableSize,
                                &AFUPswFlagValue
                                );
            if(EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX = 0x80000000;
            break;
        case 1:
            AFUPswFlagValue = 1;
            VariableSize = sizeof(UINT8);
            Status = pRS->SetVariable (
                                AFUPSWFLAG,
                                &gLenovoGlobalVariableGuid,
                                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                VariableSize,
                                &AFUPswFlagValue
                                );
            if(EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX = 0x80000000;
            break;
        default:
            Status = EFI_UNSUPPORTED;
            pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
            break;
    }

    return Status;
}
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
