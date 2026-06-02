//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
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
// $Header:LenovoPkg\Universal\SwSmi\BiosSwSmi\534D0C20\BIOSCompatibilityFlag.c   2018/01/3 10:10:10  CliffZhu $
//
// $Revision: 1 $
//
// $Date:2018/01/3 10:10:10 $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\SwSmi\BiosSwSmi\534D0C20\BIOSCompatibilityFlag.c $
//
// 1. 2018/01/3 10:10:10  CliffZhu
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: BIOSCompatibilityFlag.c
//
// Description: 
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
#include <Library\OEMEMLib.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <BiosSwSmiCommon.h>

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
    Procedure:   GetCurrentBIOSFlag
    Description: This SMI is used to get the Flag of BIOS Compatibility .
    
    @param[in][out]This SMI is used to get the Flag of BIOS Compatibility .
    
    @retval EFI_STATUS  EBX = BIOSFlag  
                   
    
**/
EFI_STATUS
GetCurrentBIOSFlag(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT8    RegCL = (UINT8)(pOemSwSmiCpuState->RegECX & 0x000000FF);
    
    
    pOemSwSmiCpuState->RegEBX = 0;//Set 0 as default
    if(!RegCL){ //0 Get Flags
        //BIT0 - Flash Keep BIOS Setting
        //  0:SP
        //  1:PLDM
#if defined ENABLE_BIOS_CONFIG_PRESERVE_SUPPORT && ENABLE_BIOS_CONFIG_PRESERVE_SUPPORT == 1                 
        pOemSwSmiCpuState->RegEBX |= BIT0; //PLDM Support           
#endif   
        
        //BIT1 - Restore BIOS Setting
        //  0:SP
        //  1:PLDM
#if defined SmiVariable_SUPPORT && SmiVariable_SUPPORT == 1
        pOemSwSmiCpuState->RegEBX |= BIT1; //PLDM
#endif
        
        pOemSwSmiCpuState->RegEAX = 0 ;//Success
    }else{
        pOemSwSmiCpuState->RegEAX |= BIT0; //Failed
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] BIOS flag(EBX) = %x \n", pOemSwSmiCpuState->RegEBX ));
    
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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
