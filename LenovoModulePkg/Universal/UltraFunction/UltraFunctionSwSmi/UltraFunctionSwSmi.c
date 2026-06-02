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
//
// $Header:\LenovoPkg\Universal\UltraFunction\UltraFunctionSwSmi\UltraFunctionSwSmi.c 2017/0104 17:23:31  IvanHu $
//
// $Revision: 1 $
//
// $Date: 2014/03/27 14:24:15  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\UltraFunction\UltraFunctionSwSmi\UltraFunctionSwSmi.c
// 2. 2017/0104 17:23:31  IvanHu
//
// $Log:\LenovoPkg\Universal\Computrace\LuftSwSmi\LuftSwSmi.c $
//
// 1. 2014/03/27 14:24:15    Cliff $
//   Initial Version.
 
/**
    Name:        UltraFunctionSwSmi.C
    
    Description: Provide functions to get or set the information about LUFT  
     
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <Efi.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <GenericVar.h>
#include <AmiSmm.h>
#include <Protocol\SmmBase.h>
#include <Protocol\SmmSwDispatch2.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Library\OEMEMLib.h>
#include <Protocol/UsbPolicy.h>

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
    Procedure: UltraFunctionSwSmiHandler
    Description: dispatch LUFT function SW SMI 
                
    @param  
            
    @retval EFI_STATUS
     
**/
EFI_STATUS 
UltraFunctionSwSmiHandler(
    IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINTN         VariableSize = 0;
    UINT8         Data = 0;
    UINT8         CpuBL = 0;
    UINT32        DStatus = 0;
    SETUP_DATA    gUsbSetupData;
    EFI_GUID      gSetupGuid = SETUP_GUID;

    
    Data = (UINT8)(pOemSwSmiCpuState->RegEAX >> 8);   
    CpuBL = (UINT8)(pOemSwSmiCpuState->RegEBX & 0xFF);

    switch(Data)
    {
        case 0x0A:

            pOemSwSmiCpuState->RegEAX =0;
            VariableSize=sizeof(UINT32);
            Status = pRS->GetVariable( L"Sub1LastRun",
                                       &gLenovoGlobalVariableGuid,
                                       NULL,
                                       &VariableSize,
                                       &DStatus 
                                     );
            if(EFI_ERROR(Status)) DStatus = 0;
            
            if (CpuBL == 0x00){
                VariableSize=sizeof(SETUP_DATA);
                Status = pRS->GetVariable( L"Setup",
                                           &gSetupGuid,
                                           NULL, 
                                           &VariableSize,
                                           &gUsbSetupData
                                         );
                if (EFI_ERROR(Status)){
                    pOemSwSmiCpuState->RegEAX = BIT30;
                    return Status;
                }

                if (gUsbSetupData.UsbMassAccessProtection == 0x00){//Disable Mode
                    pOemSwSmiCpuState->RegEAX &= ~(BIT3);   //BIT3
                }
                else if (gUsbSetupData.UsbMassAccessProtection == 0x01){ //Read Only Mode
                    pOemSwSmiCpuState->RegEAX |= (BIT3|BIT4);   //BIT3 BIT4  //LUFT_V3 SPEC 
                }
                else if (gUsbSetupData.UsbMassAccessProtection == 0x02){    //Inaccessible mode
                    pOemSwSmiCpuState->RegEAX |= (BIT3|BIT5);   //BIT3    //LUFT_V3 SPEC 
                }
                else {
                    //return error.
                    pOemSwSmiCpuState->RegEAX |= BIT2;
                    return Status;
                }
            }
            else if (CpuBL == 0x01){//Sub-1:  Record the Driver running success status;
/*
                DStatus |= BIT0;
                Status = pRS->SetVariable (L"Sub1LastRun",
                                             &gLenovoGlobalVariableGuid,
                                              EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                               VariableSize,
                                               &DStatus
                                          );

                if (EFI_ERROR(Status)){
                    pOemSwSmiCpuState->RegEAX = BIT30;
                    return;
                }
*/
                return Status;
            }
            else if (CpuBL == 0x02){    //Sub-2:  Record the Driver close normally status;
                //DStatus |= BIT1;
                DStatus |= BIT0;    //LUFT_V3 swsmi spec change 
                VariableSize=sizeof(UINT32);
                Status = pRS->SetVariable (L"Sub1LastRun",
                                           &gLenovoGlobalVariableGuid,
                                           EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                           VariableSize,
                                           &DStatus
                                          );

                if (EFI_ERROR(Status)){
                    pOemSwSmiCpuState->RegEAX = BIT30;
                    return Status;
                }
            }
            else if (CpuBL == 0x03){    //Sub-3:  Record the Driver running as Read only mode;
/*
                //DStatus |= BIT2;
                DStatus |= BIT0;    //LUFT_V3 swsmi spec change 
                Status = pRS->SetVariable (L"Sub1LastRun",
                                           &gLenovoGlobalVariableGuid,
                                           EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                           VariableSize,
                                           &DStatus
                                          );
                if (EFI_ERROR(Status)){
                    pOemSwSmiCpuState->RegEAX = BIT30;
                    return;
                }
*/
                return Status;
            }
            else if (CpuBL == 0x04){    //Sub-4:  Record the Driver running as Inaccessible mode;
/*
                //DStatus |= BIT3;
                DStatus |= BIT0;    //LUFT_V3 swsmi spec change 
                Status = pRS->SetVariable (L"Sub1LastRun",
                                            &gLenovoGlobalVariableGuid,
                                            EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                            VariableSize,
                                            &DStatus
                                          );
                if (EFI_ERROR(Status)){
                    pOemSwSmiCpuState->RegEAX = BIT30;
                    return;
                }
*/
                return Status;
            }
            else if (CpuBL == 0x05){    //Sub-5:  Record the Driver will to uninstall by self;
/*
                //DStatus |= BIT4;
                DStatus |= BIT0;    //LUFT_V3 swsmi spec change 
                Status = pRS->SetVariable (L"Sub1LastRun",
                                           &gLenovoGlobalVariableGuid,
                                           EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                           VariableSize,
                                           &DStatus
                                           );
                if (EFI_ERROR(Status)){
                    pOemSwSmiCpuState->RegEAX = BIT30;
                    return;
                }
*/
                return Status;
            }
            else if (CpuBL == 0x06){    //Sub-6:  Record the Driver uninstall success;
/*
                //DStatus |= BIT5;
                DStatus |= BIT0;    //LUFT_V3 swsmi spec change 
                Status = pRS->SetVariable (L"Sub1LastRun",
                                           &gLenovoGlobalVariableGuid,
                                           EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                           VariableSize,
                                           &DStatus
                                          );
            if (EFI_ERROR(Status)){
                pOemSwSmiCpuState->RegEAX = BIT30;
                return;
            }
*/
                return Status;
            }
            else {
                //return error.
                pOemSwSmiCpuState->RegEAX |= BIT2;
                return Status;
            }

            break;

        default:
            pOemSwSmiCpuState->RegEAX |= BIT31;
            break;
    }
    return Status;
}
 
/**
    Procedure: InSmmFunction
    Description:InSmmFunction
                
    @param  EFI_HANDLE         ImageHandle
    @param  EFI_SYSTEM_TABLE   SystemTable
            
    @retval EFI_STATUS
     
**/
EFI_STATUS
InSmmFunction(
    EFI_HANDLE  ImageHandle,
    EFI_SYSTEM_TABLE  *SystemTable
)
{
    EFI_STATUS                      Status;
    EFI_HANDLE                      Handle;
    EFI_OEM_SWSMI_DISPATCH_PROTOCOL  *pOemSwSmiDispatch = NULL;
    EFI_OEM_SWSMI_DISPATCH_CONTEXT   BiosSwSmiContext = {\
                                                         ULTRA_FUNCTION_SW_SMI_VALUE,
                                                         OemSwSmiValueWidthDword ,
                                                         UltraFunctionSwSmiHandler};
    
    InitAmiSmmLib( ImageHandle, SystemTable );

    Status = pSmst->SmmLocateProtocol(&gEfiOemSwSmiDispatchProtocolGuid, NULL, &pOemSwSmiDispatch);

    //ASSERT_EFI_ERROR(Status);

    //register Swsmi
    Status = pOemSwSmiDispatch->Register(pOemSwSmiDispatch, &BiosSwSmiContext, &Handle);
    
    //ASSERT_EFI_ERROR(Status);
    
    return Status;
}
 
/**
    Procedure: UltraFunctionSwSmiEntry
    Description:InSmmFunction
                
    @param  EFI_HANDLE         ImageHandle
    @param  EFI_SYSTEM_TABLE   SystemTable
            
    @retval EFI_STATUS
    Notes:
    Here is the control flow of this function:
     
**/
EFI_STATUS UltraFunctionSwSmiEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{
    EFI_STATUS  Status=EFI_SUCCESS;
    
    InitAmiLib(ImageHandle,SystemTable);

    Status = InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);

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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
