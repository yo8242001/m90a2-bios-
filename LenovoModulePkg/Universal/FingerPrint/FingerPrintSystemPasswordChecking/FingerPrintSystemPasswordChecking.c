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
// $Header:\LenovoPkg\Universal\FingerPrint\FingerPrintSystemPasswordChecking\FingerPrintSystemPasswordChecking.c   2013/5/6 11:19:26 luciferli $
//
// $Revision: 1 $
//
// $Date:2013/5/6 11:19:29  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\FingerPrint\FingerPrintSystemPasswordChecking\FingerPrintSystemPasswordChecking.c $
//
// 1. 2013/5/6 11:19:38 luciferli $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: FingerPrintSystemPasswordChecking.c
//
// Description: 
//       
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AMIVfr.h>
#include <GenericVar.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <Protocol\LEMFingerPrintProtocol.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Protocol\CollectBootInfoProtocol.h>
#include <CollectBootInfo.h>
#include <Protocol\AmiHddSecurity.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
/*
extern EFI_STATUS 
FingerprintPromotUILinkSystemPassword(
  IN BOOLEAN                      RequireLinkPAP,
  IN BOOLEAN                      RequireLinkPOP
);
*/
static EFI_GUID   gCollectBootInfoProtocolGuid = COLLECT_BOOT_INFO_PROTOCOL_GUID;
static EFI_GUID   gAmiHddSecurityProtocolGuid = AMI_HDD_SECURITY_PROTOCOL_GUID;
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
    Procedure:  IsPAPExist
    Description:  
    
    @param 
    
    @retval BOOLEAN
**/
BOOLEAN 
IsPAPExist()
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINTN         VariableSize = 0;
    CHAR16        ZeroPassword[SETUP_PASSWORD_LENGTH];
    AMITSESETUP   AMITSESetupVar;
    
    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable(
        L"AMITSESetup",
        &gAmiTseSetupVarGuid,
        NULL,
        &VariableSize,
        &AMITSESetupVar
    );
    if(EFI_ERROR(Status)) return FALSE;
    
    MemSet( (VOID*)ZeroPassword , sizeof(ZeroPassword), 0x00);
    
    if(MemCmp( (VOID*)AMITSESetupVar.AdminPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) return TRUE;
    
    return FALSE;    
}
 
/**
    Procedure:  IsPOPExist
    Description:  
    
    @param 
    
    @retval BOOLEAN
**/
BOOLEAN 
IsPOPExist()
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINTN         VariableSize = 0;
    CHAR16        ZeroPassword[SETUP_PASSWORD_LENGTH];
    AMITSESETUP   AMITSESetupVar;
    
    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable(
        L"AMITSESetup",
        &gAmiTseSetupVarGuid,
        NULL,
        &VariableSize,
        &AMITSESetupVar
    );
    if(EFI_ERROR(Status)) return FALSE;
    
    MemSet( (VOID*)ZeroPassword , sizeof(ZeroPassword), 0x00);
    
    if(MemCmp( (VOID*)AMITSESetupVar.UserPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) return TRUE;
    
    return FALSE;     
}
 
/**
    Procedure:  IsHDPExist
    Description:  
    
    @param 
    
    @retval BOOLEAN
**/
BOOLEAN 
IsHDPExist()
{
    EFI_STATUS                         Status = EFI_SUCCESS;
    UINT8                               TotalPortNums = 0;
    UINT8                               PrintedPortNum = 0;
    UINT8                               ActualPortNum = 0;
    UINT8                               i = 0;
    BOOLEAN                            HaveHDP = FALSE;
    LEM_HDD_SECURITY_CONFIG          SecurityConfig;
    LEM_DISK_RELATED_PROTOCOL        *LemDiskRelatedPortocol = NULL;
    LEM_SATA_PORT_OVERRIDE_PROTOCOL  *LemHddPortOverrideProtocol = NULL;
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverrideProtocolGuid,NULL, &LemHddPortOverrideProtocol);
    if(EFI_ERROR(Status))  return FALSE;
    
    //Get the total port numbers.
    Status = LemHddPortOverrideProtocol->ReadSataPortNums(&TotalPortNums);
    if(EFI_ERROR(Status))  return FALSE;
    
    Status = pBS->LocateProtocol(&gEfiLEMDiskRelatedProtocolGuid,NULL, &LemDiskRelatedPortocol);
    if(EFI_ERROR(Status))  return FALSE;    
    
    for(i=0; i<TotalPortNums; i++){
        Status = LemHddPortOverrideProtocol->ReadSataPortNumByIndex(0,(UINT8)i,&PrintedPortNum,&ActualPortNum);
        if(EFI_ERROR(Status))   continue;
        
        Status = LemDiskRelatedPortocol->GetLemHddSecurityConfig(PrintedPortNum, &SecurityConfig,FALSE);
        if(EFI_ERROR(Status))   continue;
        
        if(!SecurityConfig.Present) continue;
        if(!SecurityConfig.Supported) continue;
        if( SecurityConfig.Enabled == TRUE) {
            HaveHDP = TRUE;
            break;
        }
    }
    
    return HaveHDP;
}
 
/**
    Procedure:  IsNVMePSWExist
    Description:  To check whether all of PCIe NVMe SSDs have their passwords or not.
    
    @param 
    
    @retval BOOLEAN
**/
BOOLEAN 
IsNVMePSWExist(VOID)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    BOOLEAN                             HaveNVMePSW = FALSE;
    UINT16                              SecurityStatus = 0;
    AMI_HDD_SECURITY_PROTOCOL           *AMIHddSecurityProtocol = NULL;
    LEM_SATA_PORT_OVERRIDE2_PROTOCOL    *sLEMSataPortOverride2Protocol = NULL;
    UINT8                               MaxPcieNvmeNum = 0, i = 0, j = 0;
    LEM_DISK_RELATED2_PROTOCOL          *sLEMDiskRelated2Protocol = NULL;
    UINT8                               *PcieSlotBuff = NULL;
    UINT8                               PcieSlotSize = 0;
    
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &sLEMSataPortOverride2Protocol);
    if(EFI_ERROR(Status)) return FALSE;
    Status = pBS->LocateProtocol(&gEfiLEMDiskRelated2ProtocolGuid, NULL, &sLEMDiskRelated2Protocol);
    if(EFI_ERROR(Status)) return FALSE;
    
    Status = sLEMSataPortOverride2Protocol->ReadPcieSlotPrintedBuffer(sLEMSataPortOverride2Protocol, &PcieSlotBuff, &PcieSlotSize);
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] IsNVMePSWExist ReadPcieSlotPrintedBuffer %r PcieSlotSize %x \n",Status,PcieSlotSize));
    if(!EFI_ERROR(Status)){
        for(i=0; i<PcieSlotSize; i++){
            Status = sLEMSataPortOverride2Protocol->ReadMaxPcieNvmeNum(sLEMSataPortOverride2Protocol, PcieSlotBuff[i], &MaxPcieNvmeNum);
            LEM_DEBUG (( DEBUG_INFO, "[LSPO] ReadMaxPcieNvmeNum %r MaxPcieNvmeNum %x \n",Status,MaxPcieNvmeNum));
            
            //no pcie nvme device present
            if(MaxPcieNvmeNum == 0) continue;
            
            //show pcie nvme ModelNumber
            for(j=0; j<MaxPcieNvmeNum; j++){
                
                Status = sLEMDiskRelated2Protocol->GetPcieNvmeSecurityProtocol(PcieSlotBuff[i], j, &AMIHddSecurityProtocol);
                LEM_DEBUG (( DEBUG_INFO, "[LSPO] GetPcieNvmeIdentifyData Slot %x NvmeIndex %x %r \n",PcieSlotBuff[i],j,Status));
                if(EFI_ERROR(Status)) continue;
                
                Status = AMIHddSecurityProtocol->ReturnSecurityStatus(AMIHddSecurityProtocol, &SecurityStatus);
                if(!EFI_ERROR(Status)){
                    if(!(SecurityStatus & BIT0)) continue;//Supported
                    if(SecurityStatus & BIT1){            //Enabled
                        HaveNVMePSW = TRUE;
                        break;
                    }
                }
            }
        }
    }
    
    return HaveNVMePSW;
}
 
/**
    Procedure:  GetNotDisplayMessageVar
    Description:  To check whether all of PCIe NVMe SSDs have their passwords or not.
    
    @param 
    
    @retval FALSE: need to show message ; TURE:  not show message
**/
BOOLEAN GetNotDisplayFPMessageVar()
{
    EFI_STATUS    Status ;
    BOOLEAN  FingerPrintMessageNotShow = FALSE;
    UINTN    Size = sizeof(BOOLEAN);
    
    //Set variable "FPNOMSG", so the message will not displayed again.
    Status = pRS->GetVariable(L"FPNOMSG",
                &gLenovoGlobalVariableGuid ,
                NULL,
                &Size,
                &FingerPrintMessageNotShow);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]GetVariable FingerPrintMessageNotShow=%r, %x\n", Status, FingerPrintMessageNotShow));
    if(EFI_ERROR(Status)) return FALSE;
    
    return FingerPrintMessageNotShow;
}
 
/**
    Procedure:  SetNotDisplayMessageVar
    Description:   
    
    @param 
    
    @retval 
**/
VOID SetNotDisplayFPMessageVar()
{
    BOOLEAN  FingerPrintMessageNotShow = TRUE;
    
    //Set variable "FPNOMSG", so the message will not displayed again.
    pRS->SetVariable(L"FPNOMSG",
            &gLenovoGlobalVariableGuid ,
            EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
            sizeof(UINT8),
            &FingerPrintMessageNotShow);
}
 
/**
    Procedure:  ResetNotDisplayMessageVar
    Description:   
    
    @param 
    
    @retval 
**/
VOID ResetNotDisplayFPMessageVar()
{
    BOOLEAN  FingerPrintMessageNotShow = FALSE;
    
    //reset variable "FPNOMSG", so the message can be displayed again.
    pRS->SetVariable(L"FPNOMSG",
            &gLenovoGlobalVariableGuid ,
            EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
            sizeof(UINT8),
            &FingerPrintMessageNotShow);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ResetNotDisplayFPMessageVar\n"));
}
 
/**
    Procedure:  FingerPrintSystemPasswordChecking
    Description:   
    
    @param 
    
    @retval 
**/
VOID
FingerPrintSystemPasswordChecking()
{
    EFI_STATUS    Status = EFI_SUCCESS;
    BOOLEAN       HavePAP = FALSE;
    BOOLEAN       HavePOP = FALSE;
    BOOLEAN       HaveHDP = FALSE;
    BOOLEAN       HaveNVMePSW = FALSE;
    BOOLEAN       FingerPrintMessageNotShow = FALSE;
    LEM_FINGER_PRINT_PROTOCOL     *FingerPrintProtocol = NULL;
    LEM_PASSWORD_STORE_PROTOCOL   *LemPasswordStoreProtocol = NULL;
    
    
    Status = pBS->LocateProtocol(&gLEMFingerPrintProtocolGuid,NULL, &FingerPrintProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]FingerPrintOnAllDriversConnected FingerPrintProtocol = %r\n", Status));
    if(EFI_ERROR(Status)) goto Exit;
    
    Status = pBS->LocateProtocol(&gLemPasswordStoreProtocolGuid, NULL, (VOID **)&LemPasswordStoreProtocol); 
    
    HavePAP     = IsPAPExist();
    HavePOP     = IsPOPExist();
    HaveHDP     = IsHDPExist();
    HaveNVMePSW = IsNVMePSWExist();
    
#if 0
    /*
     * Don't need link password here ,as lenovo request must link psw when need.
     */
    // if FPLinkUI called for Link HDP, also see if need to Link PAP/POP
    if(FingerPrintProtocol->AuthenticateStatus == FP_SWIPE_AUTHENTICATE_PASS){
        // if have system passowrd, check if need to do link with PAP/POP
        if(HavePAP || HavePOP){
            FingerPrintProtocol->LinkSystemPasswordUI();  
        }
    }
#endif
    
    if(!HavePAP && !HavePOP && !HaveHDP && !HaveNVMePSW){
        if(GetNotDisplayFPMessageVar() == FALSE){
            // if no any password, display the authentication message
            FingerPrintProtocol->DisplayAuthenticationMessage();
        }
    }
    else {
        ResetNotDisplayFPMessageVar();
    }

    // at last  ,check if Figerprint Authentication is called successful for input finger
    if(FingerPrintProtocol->AuthenticateStatus == FP_SWIPE_AUTHENTICATE_PASS){
        // HDP save to SMRAM ??
        //
        // TBD
        //

    }
    
Exit:
    return ;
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
