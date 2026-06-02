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
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\Universal\SwSmi\BiosSwSmi\534D0740\ResetOAUpdate.c   2013/11/5 15:50:36  DerekLun $
//
// $Revision: 1 $
//
// $Date:2013/11/5 15:50:48  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\SwSmi\BiosSwSmi\534D0740\ResetOAUpdate.c $
//
// 1. 2013/11/5 15:51:02	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ResetOAUpdate.c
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
#include <Protocol\SmramRomHoleK0Protocol.h>
#include <Protocol\SmmBase.h>
#include <Protocol\SmmSwDispatch.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>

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
    Procedure:   ResetOAUpdateSwSmi
    Description: This SMI is used to reset the OA 3.0 status.
                 After MFGDONE is set, you need to invoke this SMI to reset OA 3.0 status before injecting an OA 3.0 key to BIOS. 
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *OemSwSmiCpuState
                   
    
    @retval EFI_STATUS
            
**/
EFI_STATUS
ResetOA3UpdateSwSmi(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{   
    EFI_STATUS  Status = EFI_SUCCESS;
    SMRAM_ROMHOLE_K0_BUFFER   *Smram_RomHole_K0_Buffer = NULL;

    Status = pSmst->SmmLocateProtocol( \
                        &gSmramRomHoleK0ProtocolGuid, NULL, &Smram_RomHole_K0_Buffer);
                        
    if (EFI_ERROR(Status)) { pOemSwSmiCpuState->RegEAX = 0x00000008; return Status;}

//LEM_D20140905_IG_CombineOA2andOA3Backdoor Start
    if(Smram_RomHole_K0_Buffer != NULL){
        Smram_RomHole_K0_Buffer->OA3BackDoorFlag =1;
        Smram_RomHole_K0_Buffer->SLP20MarkerFlag = 1;
    }
//LEM_D20140905_IG_CombineOA2andOA3Backdoor End

    return  Status;
}
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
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
