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

//******************************************************************************
// $Header:\LenovoPkg\Universal\SwSmi\SpecialSwSmi\LenovoSpecialSwSmi.c   2015/11/16 11:00:11 $
//
// $Header: $
//
//******************************************************************************
// Revision History
// ----------------
//******************************************************************************

//<AMI_FHDR_START>
//---------------------------------------------------------------------------
//
// Name:		LenovoSpecialSwSmi.c
//
// Description:	Provide functions change setup items
//              
//
//---------------------------------------------------------------------------
//<AMI_FHDR_END>

//----------------------------------------------------------------------
// Includes
#include <Efi.h>
#include <Token.h>
#include <AmiDxeLib.h>
#include <Protocol\SmmSwDispatch2.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Library\OEMEMLib.h>
#include "LenovoSpecialSwSmi.h"

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

BIOS_SWSMI_CONTEXT ChassisRelatedSubSmiFunc[] = {
//    BL  , PswRetry   ,PswRetryMaxCnt, Report0199Error,   SubFunction
    {0x01,  0x00,       0x00,           FALSE,      DetectChassisIntrusion},
    {0x02,  0x00,       0x03,           FALSE,      ClearChassisIntrusionFlag}
};


/**
    Procedure:   ChassisRelatedSwSmiHandler
    Description: Nvram related DF20 Smm Function.
    
    @param [in][out]EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
    @retval EFI_STATUS
    
**/
EFI_STATUS
ChassisRelatedSwSmiHandler(
    IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    EFI_STATUS     Status = EFI_SUCCESS;
    UINT8    RegBL = (UINT8)(pOemSwSmiCpuState->RegEBX & 0x000000FF);
    UINTN    BiosSwSmiCnt = sizeof(ChassisRelatedSubSmiFunc)/sizeof(BIOS_SWSMI_CONTEXT);
    UINTN    Index = 0;
    BIOS_SWSMI_CONTEXT  *pChassisRelatedSubSmiFunc = ChassisRelatedSubSmiFunc;

    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] ChassisRelatedSwSmiHandler\n"));
    pOemSwSmiCpuState->RegEAX = 0;

    for(Index=0; Index<BiosSwSmiCnt; Index++, pChassisRelatedSubSmiFunc++)
    {
        if(RegBL == pChassisRelatedSubSmiFunc->SubFuncInBL)
        {
            //Check system password firstly if needed.
            if(pChassisRelatedSubSmiFunc->PswRetryMaxCnt != 0)
            {
                Status = HandleInputPassword(\
                        pOemSwSmiCpuState, \
                        pChassisRelatedSubSmiFunc->Report0199Error, \
                        &(pChassisRelatedSubSmiFunc->PswRetryCnt),\
                        &(pChassisRelatedSubSmiFunc->PswRetryMaxCnt) \
                        );
            }
            if(!EFI_ERROR(Status)){
                Status = pChassisRelatedSubSmiFunc->SubFunction(pOemSwSmiCpuState);
            }
            break;
        }
    }

    if(EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= BIT30;   //BIT30 = 1 if SMI failed
    if(Index >= BiosSwSmiCnt)
    {
        Status = EFI_UNSUPPORTED;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
    }

    return Status;
}


/**
    Procedure:   InSmmFunction
    Description: Install Lenovo Special SMI Handlers.
    
    @param [in]EFI_HANDLE           ImageHandle
    @param [in]EFI_SYSTEM_TABLE    *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS InSmmFunction(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    EFI_STATUS    Status;
    EFI_HANDLE  Handle = NULL;
    EFI_OEM_SWSMI_DISPATCH_PROTOCOL  *pOemSwSmiDispatchProtocol = NULL;
    EFI_OEM_SWSMI_DISPATCH_CONTEXT BiosSwSmiContext = { \
                                       ChassisIntrusion_SW_SMI_VALUE,
                                       OemSwSmiValueWidthDword ,
                                       ChassisRelatedSwSmiHandler};
    
    InitAmiSmmLib( ImageHandle, SystemTable );
    
    Status = pSmst->SmmLocateProtocol( \
                        &gEfiOemSwSmiDispatchProtocolGuid, NULL, &pOemSwSmiDispatchProtocol);
    if(EFI_ERROR(Status))  return    Status;
    
    //register Swsmi
    Status = pOemSwSmiDispatchProtocol->Register(
            pOemSwSmiDispatchProtocol,
            &BiosSwSmiContext,
            &Handle
    );
    
    return Status;
}


/**
    Procedure:   LenovoSpecialSwSmiEntryPoint
    Description: 
    
    @param [in]EFI_HANDLE           ImageHandle
    @param [in]EFI_SYSTEM_TABLE    *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS LenovoSpecialSwSmiEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{
    InitAmiLib(ImageHandle,SystemTable);
    
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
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
