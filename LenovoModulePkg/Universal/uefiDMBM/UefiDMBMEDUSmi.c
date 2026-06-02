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
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Universal\uefiDMBM\UefiDMBMEDUSmi.c  2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\uefiDMBM\UefiDMBMEDUSmi.c $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: UefiDMBMEDUSmi.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AMIVfr.h>
#include <GenericVar.h>
#include <Protocol\SmmSwDispatch2.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include "UefiDMBM.H"
#include "UefiDMBMEDUSmi.h"

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------
//(SUBSMI_FUN)
EDU_SUBSMI_TABLE EDUSubSmiTable[] = { 
    {smmEDUSetupUpdate,       smmEDUSetupUpdateHandler    }, 
    {smmEDUCSMCtrlUpdate,     smmEDUCSMCtrlUpdateHandler  },
    {smmEDUBIOSSetupUpdate,   smmEDUBIOSSetupUpdateHandler}
};

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------
 
/**
    Procedure:  smmEDUSetupUpdateHandler
    Description:  
        
    @param[in] UINT8 VarValue
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS smmEDUSetupUpdateHandler(
  IN  UINT8 VarValue
)
{
    EFI_STATUS  Status;
    UINT32      Attributes;
    UINTN       VariableSize;

    if(VarValue>=LRS_EDU_SETUPMODE_MAX) return EFI_INVALID_PARAMETER;

    VariableSize = sizeof(UINT8);
    Attributes = EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE;
    Status = pRS->SetVariable(
                        L"EDUSetup",
                        &gLenovoDmVariableGuid,
                        Attributes,
                        VariableSize,
                        &VarValue);
    return Status;
}

/**
    Procedure:  smmEDUCSMCtrlUpdateHandler
    Description:  
        
    @param[in] UINT8 VarValue
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS smmEDUCSMCtrlUpdateHandler(
  IN  UINT8 VarValue
)
{
    EFI_STATUS  Status;
    UINT32      Attributes;
    UINTN       VariableSize;

    VariableSize = sizeof(UINT8);
    Attributes = EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE;
    Status = pRS->SetVariable(
                        L"EDUCSMCtrl",
                        &gLenovoDmVariableGuid,
                        Attributes,
                        VariableSize,
                        &VarValue);
    return Status;
}
 
/**
    Procedure:  smmEDUBIOSSetupUpdateHandler
    Description:  
        
    @param[in] UINT8 VarValue
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS smmEDUBIOSSetupUpdateHandler(
  IN  UINT8 VarValue
)
{
    EFI_STATUS  Status;
    UINT32      Attributes;
    UINTN       VariableSize;

    if(VarValue>=EDU_BIOS_SETUP_MAX) return EFI_INVALID_PARAMETER;

    VariableSize = sizeof(UINT8);
    Attributes = EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE;
    Status = pRS->SetVariable(
                        L"EDUBIOSSetup",
                        &gLenovoDmVariableGuid,
                        Attributes,
                        VariableSize,
                        &VarValue);
    return Status;
}
 
/**
    Procedure:  DispatchEDUSubSmi
    Description:  
        
    @param[in] UINT8     SubSmiFunNum,
    @param[in][OUT]  UINT8     VarValue
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
DispatchEDUSubSmi(
  IN      UINT8     SubSmiFunNum,
  IN OUT  UINT8     VarValue
)
{
    UINTN      i;
    EFI_STATUS Status = EFI_NOT_FOUND;

    for(i=0;i<sizeof(EDUSubSmiTable)/sizeof(EDU_SUBSMI_TABLE);i++){
        if(EDUSubSmiTable[i].SubSmiFunNum == SubSmiFunNum){
            Status = EDUSubSmiTable[i].SubSmiHandler(VarValue);
            break;
        }
    }
    return Status;
}
 
/**
    Procedure:  EDUSwSmiHandler
    Description:  
        
    @param[in][OUT] EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
EDUSwSmiHandler (
        IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT32      SwSmiInputValue;
    UINT8       SubSmiFunNum, VarValue;
    UINT8       BL,BH;

    SwSmiInputValue = pOemSwSmiCpuState->RegEAX;

    if(SwSmiInputValue!=EDU_SW_SMI_VALUE) return Status;

    BL = (UINT8)(pOemSwSmiCpuState->RegEBX & 0xFF);
    BH = (UINT8)( (pOemSwSmiCpuState->RegEBX & 0xFF00) >>8);

    SubSmiFunNum = BL;
    VarValue = BH;

    Status = DispatchEDUSubSmi(SubSmiFunNum, VarValue);
    if(!EFI_ERROR(Status)) {
        pOemSwSmiCpuState->RegEAX = smmSuccess;
    } 
    else if(Status == EFI_NOT_FOUND){
        pOemSwSmiCpuState->RegEAX = smmUnsupported | smmFailed;
    }
    else if(Status == EFI_INVALID_PARAMETER){
        pOemSwSmiCpuState->RegEAX = smmInvalidParameter | smmFailed;
    }
    else {
        pOemSwSmiCpuState->RegEAX = smmFailed;
    }
    return Status;
}
 
/**
    Procedure:  InSmmFunction
    Description:  
        
    @param[in] EFI_HANDLE ImageHandle,
    @param[in] EFI_SYSTEM_TABLE *SystemTable
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS 
InSmmFunction(
    EFI_HANDLE ImageHandle,
    EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS    Status;
    EFI_HANDLE    Handle = NULL;
    EFI_OEM_SWSMI_DISPATCH_PROTOCOL  *pOemSwSmiDispatch = NULL;
    EFI_OEM_SWSMI_DISPATCH_CONTEXT   BiosSwSmiContext = { \
                                         EDU_SW_SMI_VALUE,
                                         OemSwSmiValueWidthDword ,
                                         EDUSwSmiHandler};
    
    InitAmiSmmLib( ImageHandle, SystemTable );

    Status = pSmst->SmmLocateProtocol( \
                        &gEfiOemSwSmiDispatchProtocolGuid, NULL, &pOemSwSmiDispatch);
    if(EFI_ERROR(Status))  return    Status;

    //register Swsmi
    Status = pOemSwSmiDispatch->Register(
                    pOemSwSmiDispatch,
                    &BiosSwSmiContext,
                    &Handle
    );
    LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] EDU Register SMI(0x%x)=%r\n" , BiosSwSmiContext.OemSwSmiValue ,Status));

    return Status;
}

/**
    Procedure:  UefiDMBMEDUSmiEntry
    Description:  
        
    @param[in] EFI_HANDLE ImageHandle,
    @param[in] EFI_SYSTEM_TABLE *SystemTable
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS UefiDMBMEDUSmiEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{
    InitAmiLib(ImageHandle,SystemTable);
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
}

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
//**                     (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                               All Rights Reserved                           **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                            Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
