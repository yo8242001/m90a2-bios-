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
// $Header:\Universal\SwSmi\BiosSwSmi\534D0740\GetRomHoleRandomNumber.c   2013/11/5 15:50:36  DerekLun $
//
// $Revision: 1 $
//
// $Date:2013/11/5 15:50:48  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\SwSmi\BiosSwSmi\534D0740\GetRomHoleRandomNumber.c $
//
// 1. 2013/11/5 15:51:02	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: GetRomHoleRandomNumber.c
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
#include <OA2RomHoleData.h>
#include <Library\OEMEMLib.h>
#include <BiosSwSmiCommon.h>
#include <Protocol\RomHoleReplacementProtocol.h>
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
#include <Library\AmiBufferValidationLib.h>
#endif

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
    Procedure:   GetRomHoleRandomNumber
    Description: This SMI is used to Get RomHole Random Number
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *OemSwSmiCpuState
             
    
    @retval EFI_STATUS                    
    
**/
EFI_STATUS
GetRomHoleRandomNumber(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{   
    EFI_STATUS                  Status = EFI_SUCCESS;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplaceProtocol = NULL;
    LE_SLP20_ROMHOLE_DATA       *Slp20RomHoleData = NULL;
    UINTN                       RomHoleReplaceSize = 0;
    UINT32                      CpuEsi = pOemSwSmiCpuState->RegESI;
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
    UINT8                       *DataBuffer = NULL;

    DataBuffer = (UINT8*)CpuEsi;
    Status = AmiValidateMemoryBuffer((VOID*)DataBuffer, 8);
    if (EFI_ERROR(Status)){
        pOemSwSmiCpuState->RegEAX |= BIT2 ;
        return EFI_SECURITY_VIOLATION;
    }
#endif    
    
    Status = pSmst->SmmLocateProtocol(&gRomHoleReplacementSmmProtocolGuid, NULL, &gRomHoleReplaceProtocol);
    if(!EFI_ERROR(Status))
    {
        Status = gRomHoleReplaceProtocol->GetRomHoleReplacement(RomHoleReplaceMentOA2, &RomHoleReplaceSize, &Slp20RomHoleData);
        if(!EFI_ERROR(Status))
        {
            MemCpy((UINT8*)CpuEsi, Slp20RomHoleData->Random_Number, 8);
        }
        if(Slp20RomHoleData) pSmst->SmmFreePool(Slp20RomHoleData);
    }
    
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
