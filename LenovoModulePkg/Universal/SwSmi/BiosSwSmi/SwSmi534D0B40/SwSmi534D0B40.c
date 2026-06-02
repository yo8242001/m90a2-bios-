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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Efi.h>
#include <Token.h>
#include <AmiDxeLib.h>
#include <SwSmi534D0B40.h>
#include <Protocol/SmmSwDispatch2.h>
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

BIOS_SWSMI_CONTEXT GamingRelatedSubSmiFunc[] = {
//    BL  ,  PswRetry   ,PswRetryMaxCnt,   Report0199Error ,           SubFunction
  //Sub-0: LED Load default   //todo  //Need Project Porting
    {0x01,     0x00,         0x00,             FALSE,              LenovoGamingLEDLoadDefault}  //Need Project Porting
    
    //Sub-01: Set LED   //todo  //Need Project Porting
    //Sub-03: Get LED   //todo  //Need Project Porting
    //Sub-04: Smart Fan set mode    //todo  //Need Project Porting
    //Sub-05: Smart Fan get mode    //todo  //Need Project Porting
    //Sub-06: Smart Fan load default    //todo  //Need Project Porting
};


/**
    Procedure:   GamingRelatedSwSmiHandler
    Description: Nvram related 0B40 Smm Function.
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
                   
             
    
    @retval EFI_STATUS    
                   
    
**/
EFI_STATUS
GamingRelatedSwSmiHandler(
    IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT8           RegBL = (UINT8)(pOemSwSmiCpuState->RegEBX & 0x000000FF);
    UINTN           BiosSwSmiCnt = sizeof(GamingRelatedSubSmiFunc)/sizeof(BIOS_SWSMI_CONTEXT);
    UINTN           Index = 0;
    BIOS_SWSMI_CONTEXT  *pGamingRelatedSubSmiFunc = GamingRelatedSubSmiFunc;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] GamingRelatedSwSmiHandler \n"));
    pOemSwSmiCpuState->RegEAX = 0;
    
    for(Index=0; Index<BiosSwSmiCnt; Index++, pGamingRelatedSubSmiFunc++)
    {
        if(RegBL == pGamingRelatedSubSmiFunc->SubFuncInBL)
        {
            //Check system password firstly if needed.
            if(pGamingRelatedSubSmiFunc->PswRetryMaxCnt != 0)
            {
                Status = HandleInputPassword(\
                        pOemSwSmiCpuState, \
                        pGamingRelatedSubSmiFunc->Report0199Error, \
                        &(pGamingRelatedSubSmiFunc->PswRetryCnt),\
                        &(pGamingRelatedSubSmiFunc->PswRetryMaxCnt)\
                        );
            }
            if(!EFI_ERROR(Status)){
                Status = pGamingRelatedSubSmiFunc->SubFunction(pOemSwSmiCpuState);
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
    
    @param[in] EFI_HANDLE       ImageHandle,
    @param[in] EFI_SYSTEM_TABLE *SystemTable

    @retval EFI_STATUS    
                   
    
**/
EFI_STATUS InSmmFunction(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    EFI_STATUS      Status;
    EFI_HANDLE      Handle = NULL;
    EFI_OEM_SWSMI_DISPATCH_PROTOCOL  *pOemSwSmiDispatchProtocol = NULL;
    EFI_OEM_SWSMI_DISPATCH_CONTEXT BiosSwSmiContext = { \
                                       LENOVO_GAMING_RELATED_SW_SMI_VALUE,
                                       OemSwSmiValueWidthDword ,
                                       GamingRelatedSwSmiHandler};
    
    
    InitAmiSmmLib( ImageHandle, SystemTable );
    
    Status = pSmst->SmmLocateProtocol( \
                        &gEfiOemSwSmiDispatchProtocolGuid, NULL, &pOemSwSmiDispatchProtocol);
    if(EFI_ERROR(Status))  return Status;
    
    //register Swsmi
    Status = pOemSwSmiDispatchProtocol->Register(
            pOemSwSmiDispatchProtocol,
            &BiosSwSmiContext,
            &Handle
    );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM][Gaming] OemSwSmi Register SMI(0x%x) = %r \n", BiosSwSmiContext.OemSwSmiValue, Status));
    
    return Status;
}


EFI_STATUS BiosSwSmi534D0B40EntryPoint(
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
