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
// $Header:\LenovoPkg\Universal\SwSmi\BiosSwSmi\534D0540\SwSmi534D0540.c   2012/12/4 11:00:11 DerekLun $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\SwSmi\BiosSwSmi\534D0540\SwSmi534D0540.c $
//
// 1. 2012/12/4 11:00:11 DerekLun $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SwSmi534D0240.c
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
#include <Protocol\SmmSwDispatch2.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <SwSmi534D0540.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL  *gEfiLenovoPasswordEncodeSmmProtocol = NULL;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

BIOS_SWSMI_CONTEXT AlgorithmRelatedSubSmiFunc[] = {
//    BL  , PswRetry   ,PswRetryMaxCnt, Report0199Error , SubFunction
    {0x00,     0x00,     0x00,          FALSE,            ComputeCRC16}/*
    {0x01, 0xFF, ComputeHash},
    {0x02, 0x00, ChangeRequirementofPasswordforAFU},
    {0x03, 0x00, ChangeClearBiosPassword},
#if HddSecurity_SUPPORT
    {0x04, 0xFF, ChangeClearHardDiskPassword},
#endif
    {0x05, 0x00, NULL}*/
};


/**
    Procedure:   AlgorithmRelatedSwSmiHandler
    Description: Nvram related 0540 Smm Function.
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
    
    @retval EFI_STATUS
            
**/
EFI_STATUS
AlgorithmRelatedSwSmiHandler(
    IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    EFI_STATUS     Status = EFI_SUCCESS;
    UINT8    RegBL = (UINT8)(pOemSwSmiCpuState->RegEBX & 0x000000FF);
    UINTN    BiosSwSmiCnt = sizeof(AlgorithmRelatedSubSmiFunc)/sizeof(BIOS_SWSMI_CONTEXT);
    UINTN    Index = 0;
    BIOS_SWSMI_CONTEXT  *pAlgorithmRelatedSubSmiFunc = AlgorithmRelatedSubSmiFunc;

    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] AlgorithmRelatedSwSmiHandler\n"));
    pOemSwSmiCpuState->RegEAX = 0;

    for(Index=0; Index<BiosSwSmiCnt; Index++, pAlgorithmRelatedSubSmiFunc++)
    {
        if(RegBL == pAlgorithmRelatedSubSmiFunc->SubFuncInBL)
        {
            //Check system password firstly if needed.
            if(pAlgorithmRelatedSubSmiFunc->PswRetryMaxCnt != 0)
            {
                Status = HandleInputPassword(\
                        pOemSwSmiCpuState, \
                        pAlgorithmRelatedSubSmiFunc->Report0199Error, \
                        &(pAlgorithmRelatedSubSmiFunc->PswRetryCnt),\
                        &(pAlgorithmRelatedSubSmiFunc->PswRetryMaxCnt) \
                        );
            }
            if(!EFI_ERROR(Status)){
                Status = pAlgorithmRelatedSubSmiFunc->SubFunction(pOemSwSmiCpuState);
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
    @param[in] EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
            
**/
EFI_STATUS InSmmFunction(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    EFI_STATUS    Status;
    EFI_HANDLE  Handle = NULL;
    EFI_OEM_SWSMI_DISPATCH_PROTOCOL  *pOemSwSmiDispatchProtocol = NULL;
    EFI_OEM_SWSMI_DISPATCH_CONTEXT BiosSwSmiContext = { \
                                       ALGORITHM_RELATED_SW_SMI_VALUE,
                                       OemSwSmiValueWidthDword ,
                                       AlgorithmRelatedSwSmiHandler};
    
    InitAmiSmmLib( ImageHandle, SystemTable );

    Status = pSmst->SmmLocateProtocol( \
                        &gEfiOemSwSmiDispatchProtocolGuid, NULL, &pOemSwSmiDispatchProtocol);
    if(EFI_ERROR(Status))  return    Status;
    
    Status = pSmst->SmmLocateProtocol(&gEfiLenovoPasswordEncodeSmmProtocolGuid, NULL, &gEfiLenovoPasswordEncodeSmmProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    //register Swsmi
    Status = pOemSwSmiDispatchProtocol->Register(
            pOemSwSmiDispatchProtocol,
            &BiosSwSmiContext,
            &Handle
    );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] OemSwSmi Register SMI(0x%x)=%r\n" , BiosSwSmiContext.OemSwSmiValue ,Status));

    return Status;
}

/**
    Procedure:   BiosSwSmi534D0540EntryPoint
    Description: The Entry point of SW SMI 534D0540.
    
    @param[in]EFI_HANDLE       ImageHandle,
    @param[in] EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
            
**/
EFI_STATUS BiosSwSmi534D0540EntryPoint(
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
