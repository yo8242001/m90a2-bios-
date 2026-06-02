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
// $Header:\BiosSwSmi\534D0040\ComputeandUpdateNvRamCheckSum.c   2012/8/31 10:00:15    DerekLun $
//
// $Revision: 1 $
//
// $Date: 2012/8/31 10:03:37  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\BiosSwSmi\534D0040\ComputeandUpdateNvRamCheckSum.c $
//
// 1. 2012/8/31 10:04:58	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ComputeandUpdateNvRamCheckSum.c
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
#include <Setup.h>
#include <GenericVar.h>
#include <Library\OEMEMLib.h>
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
    Procedure:   ComputeandUpdateNvRamCheckSumInSwSmi
    Description: This function will calculate the setup checksum value..
       
    @param[in][out] EFI_OEM_SWSMI_CPU_STATE *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ComputeandUpdateNvRamCheckSumInSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    EFI_GUID      gEfiSetupGuid = SETUP_GUID;
    UINT32        VarAttribute;
    UINT16        SetupCheckSum=0;
    UINTN         VarSize=sizeof(SETUP_DATA);
    SETUP_DATA    SetupData;
   
    Status = pRS->GetVariable(L"Setup", &gEfiSetupGuid, NULL, &VarSize, &SetupData );
    if(EFI_ERROR(Status))   goto  _UpdateCheckSumeError;
    
    //Caculate the checksum
    SetupCheckSum = CalculateChecksumWord(&SetupData,VarSize);

    //Update last checksume
    VarAttribute = EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE;
    Status = pRS->SetVariable( LemSetupCheckSum,&gLenovoGlobalVariableGuid, VarAttribute, sizeof(UINT16), &SetupCheckSum);
    
_UpdateCheckSumeError:
    if (EFI_ERROR(Status)) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;
    }
    
    return Status;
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
