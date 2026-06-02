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
// $Header:\LenovoPkg\Universal\FingerPrint\FingerPrintTSELib\FingerPrintTSELib.c   2013/5/6 11:19:26 luciferli $
//
// $Revision: 1 $
//
// $Date:2013/5/6 11:19:29  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\FingerPrint\FingerPrintTSELib\FingerPrintTSELib.c $
//
// 1. 2013/5/6 11:19:38 luciferli $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: FingerPrintTSELib.c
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
#include <PwdLib.h>
#include <Setup.h>   //LEM_D20140123_IH_SetupCheckPassword
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <Protocol\LEMFingerPrintProtocol.h>

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------
extern UINT32 gPasswordType;

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------


//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------
 
/**
    Procedure:  FingerPrintTSEEntry
    Description:   
    
    @param 
    
    @retval 
**/
VOID FingerPrintTSEEntry()
{
    EFI_STATUS     Status = EFI_SUCCESS;
    UINTN          VariableSize = 0;
    CHAR16         ZeroPassword[SETUP_PASSWORD_LENGTH];
    BOOLEAN        HavePAP = FALSE;
    BOOLEAN        HavePOP = FALSE;
    AMITSESETUP    AMITSESetupVar;
    LEM_FINGER_PRINT_PROTOCOL    *FingerPrintProtocol = NULL;
//LEM_D20140123_IH_SetupCheckPassword >>>	
    SYSTEM_ACCESS       SystemAccessVar;
    EFI_GUID            gSysAccessGuid = SYSTEM_ACCESS_GUID;
//LEM_D20140123_IH_SetupCheckPassword <<<        
    
    
    Status = pBS->LocateProtocol(&gLEMFingerPrintProtocolGuid,NULL, &FingerPrintProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH]FingerPrintTSELib FingerPrintProtocol = %r\n", Status));
    if(EFI_ERROR(Status))  return;

    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable(
        L"AMITSESetup",
        &gAmiTseSetupVarGuid,
        NULL,
        &VariableSize,
        &AMITSESetupVar
    );
    if(EFI_ERROR(Status)) return;
    
    MemSet( (VOID*)ZeroPassword , sizeof(ZeroPassword), 0x00);
    
    if(MemCmp( (VOID*)AMITSESetupVar.AdminPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) HavePAP = TRUE;
    if(MemCmp( (VOID*)AMITSESetupVar.UserPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) HavePOP = TRUE;
    if(HavePOP && FingerPrintProtocol->PowerOnPasswordLength == LEM_PASSWORD_LENGTH \
          && !MemCmp( (VOID*)AMITSESetupVar.UserPassword, (VOID*)FingerPrintProtocol->PowerOnPassword, LEM_PASSWORD_LENGTH))
    {

        gPasswordType = AMI_PASSWORD_USER;
        if(!HavePAP){
            gPasswordType = AMI_PASSWORD_ADMIN;
        }
    }
    
    if(HavePAP && FingerPrintProtocol->SuervisorPasswordLength == LEM_PASSWORD_LENGTH \
          && !MemCmp( (VOID*)AMITSESetupVar.AdminPassword, (VOID*)FingerPrintProtocol->SuervisorPassword, LEM_PASSWORD_LENGTH))
    {
        
        gPasswordType = AMI_PASSWORD_ADMIN;
    }
//LEM_D20140123_IH_SetupCheckPassword >>>  
    VariableSize = sizeof(SYSTEM_ACCESS);
        
    if (gPasswordType == AMI_PASSWORD_ADMIN) SystemAccessVar.Access = SYSTEM_PASSWORD_ADMIN;  
    if (gPasswordType == AMI_PASSWORD_USER) SystemAccessVar.Access = SYSTEM_PASSWORD_USER;
    
    Status = pRS->SetVariable(
                         L"SystemAccess",
                         &gSysAccessGuid,
                         EFI_VARIABLE_BOOTSERVICE_ACCESS,
                         VariableSize,
                         &SystemAccessVar
                                     );
    LEM_DEBUG (( DEBUG_VERBOSE, "\n[IH]SystemAccess %x %x\n",SystemAccessVar.Access,Status ));
//LEM_D20140123_IH_SetupCheckPassword <<<   
   

    
    return;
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
