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
// $Header:\Universal\OEMINT15\ShadowINT15\SWSMI_Shadow.c   2013/9/26 11:00:11 lucifer$
//
// $Revision: 1 $
//
// $Date: 2013/9/26 11:00:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\OEMINT15\ShadowINT15\SWSMI_Shadow.c $
//
// 1. 2013/9/26 11:00:11 lucifer
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SWSMI_Shadow.c
//
// Description: 
//		
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <AmiDxeLib.h>
#include <Token.h>
#include <Protocol\SmmSwDispatch2.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <AmiSmm.h>
#include <Library\LEMCSPLib.h>
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

typedef struct{
    UINT16  ControlBit;
    UINT32  StartAddress;
    UINT32  Length;
} SHADOW_CONTROL;

SHADOW_CONTROL mShadowControl[] =
{
    {BIT0,  0xc0000, 0x4000},   
    {BIT1,  0xc4000, 0x4000},   
    {BIT2,  0xc8000, 0x4000},   
    {BIT3,  0xcc000, 0x4000},   
    {BIT4,  0xd0000, 0x4000},   
    {BIT5,  0xd4000, 0x4000},   
    {BIT6,  0xd8000, 0x4000},   
    {BIT7,  0xdc000, 0x4000},   
    {BIT8,  0xe0000, 0x4000},
    {BIT9,  0xe4000, 0x4000},
    {BIT10, 0xe8000, 0x4000},
    {BIT11, 0xec000, 0x4000},
    {BIT12, 0xf0000, 0x10000}
};
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:   ShadowSMIHandler
    Description: SMI Handler,enable or disable phase shadow. 
    
    @param   EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
    
    @retval IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
**/
EFI_STATUS ShadowSMIHandler (
        IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT8                   SwSmiInputValue;
    UINT32                  CpuEax;
    UINT16                  CpuCX;
    UINT8                   CpuBL;
    UINT8                   EnableFlag;
    UINT16                  i;
    
    SwSmiInputValue = (UINT8)(pOemSwSmiCpuState->RegEAX& 0xff);
    if(SwSmiInputValue!=Shadow_SW_SMI_VALUE) 
    {
        pOemSwSmiCpuState->RegEAX = 0xcccc;
        return Status;
    }
    CpuEax = pOemSwSmiCpuState->RegEAX;
    CpuBL = (UINT8)(pOemSwSmiCpuState->RegEBX & 0xff);
    CpuCX = (UINT16)(pOemSwSmiCpuState->RegECX & 0xffff);

    
    if(CpuBL == 1) {
        EnableFlag = 1;
    } else if(CpuBL == 2) {
        EnableFlag = 0;
    } else {
        //return error.
        pOemSwSmiCpuState->RegEAX = 0xEEEE;
        return Status;
    }

    for(i=0;i<(sizeof(mShadowControl)/sizeof(SHADOW_CONTROL));i++) {  
        if(CpuCX & mShadowControl[i].ControlBit) {
            EnableDisablePhaseShadowWriteRoutine(EnableFlag, mShadowControl[i].StartAddress, mShadowControl[i].Length);
        }     
    }
    
    if(EnableFlag == 1) {
        pOemSwSmiCpuState->RegEAX = 0xaaaaaaaa;
    } else if(EnableFlag == 0) {
        pOemSwSmiCpuState->RegEAX = 0x12345678;
    }

    return Status;
}
 
/**
    Procedure:   InSmmFunction
    Description: Register SMI handle. 
    
    @param  EFI_HANDLE         ImageHandle
    @param  EFI_SYSTEM_TABLE   SystemTable
    
    @retval 
**/
EFI_STATUS
InSmmFunction(
    EFI_HANDLE ImageHandle,
    EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                      Status;
    EFI_HANDLE                      Handle;
    EFI_OEM_SWSMI_DISPATCH_PROTOCOL  *pOemSwSmiDispatch = NULL;
    EFI_OEM_SWSMI_DISPATCH_CONTEXT   BiosSwSmiContext = { \
                                         Shadow_SW_SMI_VALUE,
                                         OemSwSmiValueWidthByte ,
                                         ShadowSMIHandler};
    
    InitAmiSmmLib( ImageHandle, SystemTable );

    Status = pSmst->SmmLocateProtocol( \
                        &gEfiOemSwSmiDispatchProtocolGuid, NULL, &pOemSwSmiDispatch);

    ASSERT_EFI_ERROR(Status);

    //register Swsmi
    Status = pOemSwSmiDispatch->Register(
                    pOemSwSmiDispatch,
                    &BiosSwSmiContext,
                    &Handle
    );
    
    ASSERT_EFI_ERROR(Status);
    
    return Status;
}
 
/**
    Procedure:   SWSMI_ShadowFunc
    Description: Module entry point,init smmhandler. 
    
    @param  EFI_HANDLE         ImageHandle
    @param  EFI_SYSTEM_TABLE   SystemTable
    
    @retval 
**/
EFI_STATUS SWSMI_ShadowFunc(
    IN EFI_HANDLE            ImageHandle,
    IN EFI_SYSTEM_TABLE      *SystemTable
)
{
    InitAmiLib(ImageHandle, SystemTable);
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);	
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
