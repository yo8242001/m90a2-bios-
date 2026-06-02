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
//
// $Header:\LenovoPkg\Universal\FingerPrint\FingerPrintSWSmi\FingerPrintSWSmi.c  2012/8/31 10:00:15    lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\FingerPrint\FingerPrintSWSmi\FingerPrintSWSmi.c $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:        FingerPrintSWSmi.C
//
// Description: Provide functions to get the information about integrated
//              fingerprint readers
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <Efi.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <GenericVar.h>
#include <FingerPrintVar.h>
#include <AmiSmm.h>
#include <Protocol\SmmBase.h>
#include <Protocol\SmmSwDispatch2.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Library\OEMEMLib.h>
#include <Protocol\FingerPrintPBAProtocol.h>
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#define NoPAP          BIT0             // no PAP installed
#define NoPOP          0x00040000       // no POP installed 
#define POPNotEntered  0x00080000       // POP has not been entered              
#define PAPNotEntered  0x00020000       // PAP has been not entered              

#define FPRINTINFO_EXTERNAL     BIT0     // External reader support                   
#define FPRINTINFO_PRIORITY     BIT1     // Reader priority                           
#define FPRINTINFO_SECURETBX    BIT2     // SecureTBX support                         
#define FPRINTINFO_VENDORUNIQE  BIT3     //Vendor Unique support

#define LANGUAGE_US         0x55530000   // English


//FPDevState
#define FP_DEV_INIT_STATE   0      // Fingerprint reader exists 
#define FPRINT_MODEL        BIT0   // Fingerprint model                         
#define FP_EXIST            BIT1   // Fingerprint reader exists 
#define FPRINT_PBA          BIT2   // Preboot authentication is enabled
#define FPRINT_MODE         BIT3   // High security mode is selected 
#define FP_AUTHENTICATED    BIT4   // A user is authenticated by a fingerprint
#define FP_CLEAR_FP         BIT5   // clear finger print
#define FP_RESOURCE_LOADED  BIT31  // indicate resources for Fingerprint have loaded. 

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:   FingerPrintSwSmiHandler
    Description:  dispatch finger print SW SMI 
     
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState

    @retval  EFI_STATUS

**/
EFI_STATUS 
FingerPrintSwSmiHandler(
        IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    EFI_STATUS    Status;
    SETUP_DATA    SetupData;
    UINTN         VariableSize = 0;
    EFI_GUID      gSetupGuid = SETUP_GUID;    
    AMITSESETUP   AMITSESetupVar;
    FINGER_PRINT_VAR    FpVar;
    UINT8              *TempBuffer = NULL;
    UINT8              Eaxflag = 0;
    TEMP_LATE_HASH     TemplateHash;
    switch(pOemSwSmiCpuState->RegEAX)
    {
        case UPEK_FPSwSmiValue1:      
            pOemSwSmiCpuState->RegEAX =0;  //assumed PBA is disabled and finger print not exist
            VariableSize = sizeof(FINGER_PRINT_VAR);
            Status = pRS->GetVariable(
                                L"FingerprintVar",
                                &gLenovoGlobalVariableGuid,
                                NULL,
                                &VariableSize,
                                &FpVar
                                );
            if(EFI_ERROR(Status)) break;
            if(FpVar.Present == 1) pOemSwSmiCpuState->RegEAX|= FP_EXIST + FPRINT_MODEL;  //assumed PBA is disabled and finger print not exist
                
            VariableSize=sizeof(SETUP_DATA);
            Status = pRS->GetVariable (
                        L"Setup",
                        &gSetupGuid,
                        NULL, 
                        &VariableSize,
                        &SetupData
                        ); 
            if (EFI_ERROR(Status)) break;

            if(SetupData.FingerPrintEn) pOemSwSmiCpuState->RegEAX|=FPRINT_PBA;  //PBA is enabled
            
            break;

        case UPEK_FPSwSmiValue2:      
            pOemSwSmiCpuState->RegEAX = LANGUAGE_US+FPRINTINFO_VENDORUNIQE
                + FPRINTINFO_SECURETBX + FPRINTINFO_PRIORITY + FPRINTINFO_EXTERNAL;    //bit0=1:external reader support; bit1=1:external first then internal; bit2=1:Advanced mode support, bit 16-30 Language
                  //zdf            pCpuSaveState[Cpu].Ia32SaveState.ECX =0x2;            //version support
            break;

        case UPEK_FPSwSmiValue3:
            pOemSwSmiCpuState->RegEAX = POPNotEntered+PAPNotEntered; //assume PAP POP is installed and function is supported;

            VariableSize = sizeof(AMITSESETUP);
            Status = pRS->GetVariable (
                    L"AMITSESetup",
                    &gAmiTseSetupVarGuid,
                    NULL,
                    &VariableSize,
                    &AMITSESetupVar
                    );
            if(EFI_ERROR(Status)) break;
    
            if (CmpBufferData(AMITSESetupVar.UserPassword,LEM_PASSWORD_LENGTH,0))  pOemSwSmiCpuState->RegEAX |= NoPOP;        // system has not setted pop
            if (CmpBufferData(AMITSESetupVar.AdminPassword,LEM_PASSWORD_LENGTH,0)) pOemSwSmiCpuState->RegEAX |= NoPAP;        // system has not setted pap
            break;
        case UPEK_FPSwSmiValue4:
            pOemSwSmiCpuState->RegECX = 0;
            VariableSize = sizeof(UINT8);
            Status = pRS->GetVariable(
                                      L"Eaxflag",
                                      &gLenovoGlobalVariableGuid,
//                                      &gEfiGlobalVariableGuid,
                                      NULL,
                                      &VariableSize,
                                      &Eaxflag
                                      );

            if(!EFI_ERROR(Status) && Eaxflag !=0){
                pOemSwSmiCpuState->RegEAX = 0;
                break;
            }

            VariableSize = sizeof(TEMP_LATE_HASH);
            Status = pRS->GetVariable (
                                       L"TemplateHash",
                                       &gLenovoGlobalVariableGuid,
//                                       &gEfiGlobalVariableGuid,
                                       NULL,
                                       &VariableSize,
                                       &TemplateHash
                                       );
            TempBuffer = (UINT8*)pOemSwSmiCpuState->RegEBX;
            if (!EFI_ERROR(Status)){
                pOemSwSmiCpuState->RegEAX = 0;
                pOemSwSmiCpuState->RegECX = 0;					
                pOemSwSmiCpuState->RegEAX |= TemplateHash.Authenticated + FP_EXIST;
                MemCpy((UINT8*)TempBuffer,TemplateHash.Password,TemplateHash.Passwordlength);				
                pOemSwSmiCpuState->RegECX |= TemplateHash.Passwordlength;	
                Eaxflag = 1;
                VariableSize = sizeof(UINT8);
                Status = pRS->SetVariable(	
                                          L"Eaxflag",
                                          &gLenovoGlobalVariableGuid,
//                                          &gEfiGlobalVariableGuid,
                                          EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                          VariableSize,
                                          &Eaxflag
                                          );
            }
            break;
        default:
            break;
    }
    
    return Status;
}
 
/**
    Procedure:   InSmmFunction
    Description: Install ACPI Software SMI Handlers.
     
    @param[in]EFI_HANDLE           ImageHandle
    @param[out]EFI_SYSTEM_TABLE    *SystemTable

    @retval  EFI_STATUS

**/
EFI_STATUS InSmmFunction(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    UINTN FingerPrintSwSmiContext[4] = {UPEK_FPSwSmiValue1,UPEK_FPSwSmiValue2,UPEK_FPSwSmiValue3,UPEK_FPSwSmiValue4};
    EFI_STATUS  Status;
    EFI_HANDLE  Handle;
    UINT8       i;
    EFI_OEM_SWSMI_DISPATCH_PROTOCOL *pOemSwSmiDispatchProtocol = NULL;
    EFI_OEM_SWSMI_DISPATCH_CONTEXT BiosSwSmiContext;
    
    InitAmiSmmLib( ImageHandle, SystemTable );

    Status = pSmst->SmmLocateProtocol( \
                            &gEfiOemSwSmiDispatchProtocolGuid, NULL, &pOemSwSmiDispatchProtocol);
    if(EFI_ERROR(Status))  return Status;

    for(i=0;i< 4;i++){
        BiosSwSmiContext.OemSwSmiValue = FingerPrintSwSmiContext[i];
        BiosSwSmiContext.SwSmiValueWidth = OemSwSmiValueWidthDword;
        BiosSwSmiContext.OemSwSmiHandler = FingerPrintSwSmiHandler;

        Status = pOemSwSmiDispatchProtocol->Register(
                pOemSwSmiDispatchProtocol,
                &BiosSwSmiContext,
                &Handle
        );
        LEM_DEBUG (( DEBUG_VERBOSE, "[FP]OEMSWSMI Register SMI %x = %r\n", BiosSwSmiContext.OemSwSmiValue, Status));
    }

    return Status;
}
 
/**
    Procedure:   FingerPrintSwSmiEntry
    Description:  
    Notes:
    Here is the control flow of this function:
    
    @param[in]EFI_HANDLE           ImageHandle
    @param[out]EFI_SYSTEM_TABLE    *SystemTable

    @retval  EFI_STATUS

**/
EFI_STATUS FingerPrintSwSmiEntry(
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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************

