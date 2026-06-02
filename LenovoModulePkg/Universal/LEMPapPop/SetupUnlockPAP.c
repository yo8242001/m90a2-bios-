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
// $Header:\LenovoPkg\Universal\PostUnlockPOP\PostUnlockPOP.c   2013/5/6 11:19:26 ivanhu $
//
// $Revision: 1 $
//
// $Date:2013/5/6 11:19:29  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\PostUnlockPOP\PostUnlockPOP.c $
//
// 1. 2013/5/6 11:19:38 ivanhu $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: PostUnlockPOP.c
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
#include <Library\OEMEMLib.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <Protocol\LEMFingerPrintProtocol.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <Protocol\LEMFingerPrintProtocol.h>

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------
extern EFI_GUID gAmiTseAdminPasswordValidGuid;
extern EFI_GUID gAmiTseUserPasswordValidGuid;
//LEM_D20150508_CZ_Fpimprove Start
#if defined FINGER_PRINT_TSE_LIB && FINGER_PRINT_TSE_LIB == 1
extern VOID FingerPrintTSEEntry();
#endif
//LEM_D20150508_CZ_Fpimprove End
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
    Procedure:   HandleUnlockPOP
    Description: 
    
    @param[in] 
    
    @retval  
 
**/
VOID
HandleUnlockPAP()
{
    EFI_STATUS    Status;
    UINTN         VarSize = 0;
    UINT32        Size = 0;
    BOOLEAN       IsPAPMatch = FALSE;
    BOOLEAN       IsPOPMatch = FALSE;
    BOOLEAN       HavePAP = FALSE;
    BOOLEAN       HavePOP = FALSE;
    BOOLEAN       SkipCheckPAP = FALSE;
    CHAR16        ZeroPassword[SETUP_PASSWORD_LENGTH];
    AMITSESETUP   AMITSESetupVar;
    LEM_FINGER_PRINT_PROTOCOL     *FingerPrintProtocol = NULL;
        
    VarSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable( L"AMITSESetup",
        &gAmiTseSetupVarGuid,
        NULL,
        &VarSize,
        &AMITSESetupVar
    );
    if(EFI_ERROR(Status)) return;
    
    MemSet( (VOID*)ZeroPassword , sizeof(ZeroPassword), 0x00);
    
    // see if system have user password
    if(MemCmp( (VOID*)AMITSESetupVar.AdminPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) HavePAP = TRUE;
    if(MemCmp( (VOID*)AMITSESetupVar.UserPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) HavePOP = TRUE;
    
    if(HavePAP || HavePOP){
    	SkipCheckPAP = FALSE; 	
    } else {
    	SkipCheckPAP = TRUE;
    }
           
        if(!SkipCheckPAP){
            // begin to check
            LEM_DEBUG (( DEBUG_VERBOSE, "[IH]UnlockPAPEvent\n" ));
            
            // 1. call and check FP  device
            Status = pBS->LocateProtocol(&gLEMFingerPrintProtocolGuid,NULL, &FingerPrintProtocol);
            LEM_DEBUG (( DEBUG_VERBOSE, "[IH]UnlockPAPEvent FingerPrintProtocol = %r\n", Status));
            ///
            if(!EFI_ERROR(Status)){
                if(FingerPrintProtocol->AuthenticationRunCount==0){
                	
                    Status = FingerPrintProtocol->FingerPrintAuthenticate();
                    LEM_DEBUG (( DEBUG_VERBOSE, "[IH]UnlockPAPEvent FingerPrintAuthenticate = %r\n", Status));
                }
                // if have swiped a valid fingerprint
                if(FingerPrintProtocol->AuthenticateStatus == FP_SWIPE_AUTHENTICATE_PASS){
                    if(FingerPrintProtocol->SuervisorPasswordLength == LEM_PASSWORD_LENGTH \
                        && !MemCmp( (VOID*)AMITSESetupVar.AdminPassword, (VOID*)FingerPrintProtocol->SuervisorPassword, LEM_PASSWORD_LENGTH) )
                    {
                    	
                        IsPAPMatch = TRUE;
                    }
                    if(FingerPrintProtocol->PowerOnPasswordLength == LEM_PASSWORD_LENGTH \
                        && !MemCmp( (VOID*)AMITSESetupVar.UserPassword, (VOID*)FingerPrintProtocol->PowerOnPassword, LEM_PASSWORD_LENGTH) )
                    {
                    
                        IsPOPMatch = TRUE;
                    }
                    if(!(IsPAPMatch && IsPOPMatch)){
                    	
                        // if swipe the FP but found User password in FP device is not correct , prompt link UI
                        FingerPrintProtocol->LinkSystemPasswordUI();  
                    }
                }
            }
            if(IsPAPMatch || IsPOPMatch){
                LEMEfiLibNamedEventSignal (&gAmiTseAdminPasswordValidGuid);                
                return;
            }
        }
        return;
}

/**
    Setup Unlock PAP Entry
    
    @param VOID
    
    @retval VOID
    
**/
VOID
SetupUnlockPAPEntry(VOID)
{
    EFI_STATUS                    Status = EFI_SUCCESS;
    LEM_FINGER_PRINT_PROTOCOL     *FingerPrintProtocol = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SetupUnlockPAPEntry \n"  )) ;
    
    // unlock user password
    HandleUnlockPAP();  
//LEM_D20150508_CZ_Fpimprove Start    
#if defined FINGER_PRINT_TSE_LIB && FINGER_PRINT_TSE_LIB == 1
    FingerPrintTSEEntry();
#endif
//LEM_D20150508_CZ_Fpimprove End    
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
