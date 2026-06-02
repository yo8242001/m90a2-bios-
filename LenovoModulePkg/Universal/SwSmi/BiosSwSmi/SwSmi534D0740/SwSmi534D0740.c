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
// $Header:\LenovoPkg\Universal\SwSmi\BiosSwSmi\534D0740\SwSmi534D0740.c   2012/12/4 11:00:11 DerekLun $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\SwSmi\BiosSwSmi\534D0740\SwSmi534D0740.c $
//
// 1. 2012/12/4 11:00:11 DerekLun $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SwSmi534D0740.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Efi.h>
#include <Token.h>
#include <AmiDxeLib.h>
#include <LEMCommonDef.h>
#include <SwSmi534D0740.h>
#include <BiosSwSmiCommon.h>
#include <Protocol\SmmSwDispatch2.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Protocol\FlashProtocol.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
FLASH_PROTOCOL      * gSmmFlash = NULL;

BIOS_SWSMI_CONTEXT MFGDONERelatedSubSmiFunc[] = {
//    BL  , PswRetry   ,PswRetryMaxCnt, Report0199Error ,  SubFunction
    {0x00,     0x00,     0X00,          FALSE,          GetRomHoleRandomNumber},
    {0x01,     0x00,     0x00,          FALSE,          ClearMFGDoneSwSmiHandler},
    {0x02,     0x00,     0x00,          FALSE,          ResetOA3UpdateSwSmi},
    //Set/Get ME control GPIO   //todo
    {0x04,     0x00,     0x00,          FALSE,          GetEventLogDataFunction},
    {0x05,     0x00,     0x00,          FALSE,          ClearEventLogDataFunction},
    {0x06,     0x00,     0x00,          FALSE,          GetMotherboardHeadersStatus},
    //Get Machine Type  //todo
    {0x08,     0x00,     0x00,          FALSE,          ConfigureUsbBootFunction},
    {0x09,     0x00,     0x00,          FALSE,          OdometerSysMetricsResetFnc}, // LVIF-Odometer ++
//EIP578088 [Lenovo][USI][M90a-2] Support NIST BIOS Self-healing. >>++
//LVIF_Files_Override_EC_RoT_Start
#if defined (LenovoSelfhealingEC_RoT_SUPPORT) && (LenovoSelfhealingEC_RoT_SUPPORT == 1)
    {0x0a,     0x00,     0x00,          FALSE,          EcrotProtectingSetting},
#endif
//LVIF_Files_Override_EC_RoT_End
//EIP578088 [Lenovo][USI][M90a-2] Support NIST BIOS Self-healing. <<++
};


/**
    Procedure:   MfgDoneRelatedSwSmiHandler
    Description: Nvram related 0740 Smm Function.
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
    
    @retval EFI_STATUS
            
**/
EFI_STATUS
MfgDoneRelatedSwSmiHandler(
    IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    EFI_STATUS     Status = EFI_SUCCESS;
    UINT8    RegBL = (UINT8)(pOemSwSmiCpuState->RegEBX & 0x000000FF);
    UINTN    BiosSwSmiCnt = sizeof(MFGDONERelatedSubSmiFunc)/sizeof(BIOS_SWSMI_CONTEXT);
    UINTN    Index = 0;
    BIOS_SWSMI_CONTEXT  *pMFGDONERelatedSubSmiFunc = MFGDONERelatedSubSmiFunc;

    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] MfgDoneRelatedSwSmiHandler\n"));
    pOemSwSmiCpuState->RegEAX = 0;

    for(Index=0; Index<BiosSwSmiCnt; Index++, pMFGDONERelatedSubSmiFunc++)
    {
        if(RegBL == pMFGDONERelatedSubSmiFunc->SubFuncInBL)
        {
            //Check system password firstly if needed.
            if(pMFGDONERelatedSubSmiFunc->PswRetryMaxCnt != 0)
            {
                Status = HandleInputPassword(\
                        pOemSwSmiCpuState, \
                        pMFGDONERelatedSubSmiFunc->Report0199Error, \
                        &(pMFGDONERelatedSubSmiFunc->PswRetryCnt),\
                        &(pMFGDONERelatedSubSmiFunc->PswRetryMaxCnt)\
                        );
            }
            if(!EFI_ERROR(Status)){
                Status = pMFGDONERelatedSubSmiFunc->SubFunction(pOemSwSmiCpuState);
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
    Description: Smm Function.
    
    @param[in]EFI_HANDLE       ImageHandle,
    @param[in]EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
            
**/
EFI_STATUS InSmmFunction(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    EFI_STATUS    Status;
    EFI_HANDLE  Handle = NULL;
    EFI_OEM_SWSMI_DISPATCH_PROTOCOL  *pOemSwSmiDispatchProtocol = NULL;
    EFI_OEM_SWSMI_DISPATCH_CONTEXT BiosSwSmiContext = { \
                                       CLEAR_MFGDONE_SW_SMI_VALUE,
                                       OemSwSmiValueWidthDword ,
                                       MfgDoneRelatedSwSmiHandler};
    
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
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] OemSwSmi Register SMI(0x%x)=%r\n" , BiosSwSmiContext.OemSwSmiValue ,Status));
    
    //Public some global protocol interface..
    Status = pSmst->SmmLocateProtocol(&gFlashSmmProtocolGuid, NULL, &gSmmFlash);
    if(EFI_ERROR(Status)) Status = pBS->LocateProtocol(&gFlashSmmProtocolGuid, NULL, &gSmmFlash);
    if(EFI_ERROR(Status)) gSmmFlash = NULL;
    
    return Status;
}

/**
    Procedure:   BiosSwSmi534D0740EntryPoint
    Description: The Entry point of SW SMI 534D0740.
    
    @param[in]EFI_HANDLE       ImageHandle,
    @param[in]EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
            
**/
EFI_STATUS BiosSwSmi534D0740EntryPoint(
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
