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
// $Header:\LenovoPkg\Universal\FingerPrint\FingerPrintLib.c   2013/02/07 13:23:16 lucifer $
//
// $Revision: 1 $
//
// $Date: 2013/02/07 13:23:16
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\FingerPrint\FingerPrintLib.c $
//
// 1. 2013/02/07 13:23:16    lucifer
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: FingerPrintLib.c
//
// Description: 
//        
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include <DXE.h>
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Uefi\UefiBaseType.h>
#include <Library\OEMEMLib.h>
#include <Protocol\AmiKeycode.h>
#include <Protocol\UgaDraw.h>
#include <Protocol\GraphicsOutput.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <FingerPrintVar.h>
#include <Protocol\FingerPrintPBAProtocol.h>
#include <Protocol\LEMFingerPrintProtocol.h>
#include <Protocol\LEMErrorMessage.h>


#define FINGER_PRINT_ONE_SWIPE_TIMEOUT    40    //second
#define FINGER_PRINT_MAX_SWIPE_COUNT      3

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern FINGER_PRINT_PBA_PROTOCOL   *gFingerPrintPBAProtocol;
extern LEM_FINGER_PRINT_PROTOCOL   *gFingerPrintProtocol;
FINGER_PRINT_HDD_MAP        *gFpPrintHdpMap = NULL;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
EFI_STATUS 
FPSecurityUnlockPassword(
  IN  PASSWORD_POST_STATUS PostStatus,
  IN  UINT8   PrintedPortNum,
  IN  UINT8   HashPolicy,
  IN  LEM_HDD_SECURITY_PROTOCOL *IDEPasswordSecurity,
  IN  UINT8   *Serial_Number_10,
  IN  UINT8   *Password,
  IN  UINT32  PasswordSize,
  IN  UINT8   Hdd_Password_Rev_92,
  IN  UINT8   HddPasswordType
);
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
UINT32 FingerprintIndex = 0xFFFFFFFF;  // Each Fingerprint in Fingerprint device will have a special Index

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:  BSAllocateZeroPool
    Description: 
    
    @param[in]UINTN  Size
    
    @retval   
**/
static 
VOID* BSAllocateZeroPool(
  IN UINTN  Size
)
{
    VOID  *Buffer = NULL;
    EFI_STATUS  Status;
  
    Status = pBS->AllocatePool(EfiBootServicesData, Size, &Buffer);  
    if(EFI_ERROR(Status)) return NULL;
    
    MemSet(  Buffer, Size, 0x00);
    return Buffer; 
}
 
/**
    Procedure:  BSClearAndFreePool
    Description: 
    
    @param[in]UINTN  Size
    @param[in]VOID   *Buffer,
    
    @retval   
**/
static 
VOID BSClearAndFreePool(
  IN VOID   *Buffer,
  IN UINTN  Size
)
{
    MemSet( Buffer, Size, 0x00);
    pBS->FreePool(Buffer);  
}
 
/**
    Procedure:  LogHddSecurityError
    Description: 
    
    @param[in] 
    
    @retval   
**/
VOID LogHddSecurityError()
{
    UINT8   SysPwdInvalidError = 1;

    pRS->SetVariable(L"SysPwdInvalidError",
                     &gLenovoGlobalVariableGuid,
                     EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                     sizeof(UINT8),
                     &SysPwdInvalidError
                     );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]LogHddSecurityError\n"));
}
 
/**
    Procedure:  InitFPHDPMap
    Description: 
    
    @param[in] 
    
    @retval   
**/
VOID
InitFPHDPMap(
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       MapSize = sizeof(FINGER_PRINT_HDD_MAP);
    
    
    if(gFpPrintHdpMap != NULL) return;
    
    Status = pBS->AllocatePool(EfiBootServicesData, MapSize, &gFpPrintHdpMap);
    if(EFI_ERROR(Status)) return;
    MemSet( (VOID*)gFpPrintHdpMap, MapSize, 0 );
    
    Status = pRS->GetVariable(L"FP_HDP_MAP_VAR", &gLenovoGlobalSmiFlashSaveVarGuid, NULL, &MapSize, gFpPrintHdpMap);
    if(EFI_ERROR(Status)){
        Status = pRS->SetVariable(L"FP_HDP_MAP_VAR",
                &gLenovoGlobalSmiFlashSaveVarGuid,
                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                MapSize, gFpPrintHdpMap);
    }
    
    return;
}
 
/**
    Procedure:  NVSetFPHDPMap
    Description: 
    
    @param[in] 
    
    @retval   
**/
VOID
NVSetFPHDPMap(
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       MapSize = sizeof(FINGER_PRINT_HDD_MAP);
    
    
    if(gFpPrintHdpMap == NULL) return;
    
    Status = pRS->SetVariable(L"FP_HDP_MAP_VAR",
                    &gLenovoGlobalSmiFlashSaveVarGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                    MapSize, gFpPrintHdpMap);
    
    return;
}
 
/**
    Procedure:  GetPBAPasswordHDPID
    Description: 
    
    @param[in] UINT8   *Serial_Number_10,
    @param[in][out]UINT8   *HDDPasswordID
    
    @retval   EFI_STATUS
**/
EFI_STATUS
GetPBAPasswordHDPID(
  IN  UINT8   *Serial_Number_10,
  IN OUT UINT8   *HDDPasswordID
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    if(gFpPrintHdpMap == NULL) return EFI_NOT_READY;
    
    if(!MemCmp(gFpPrintHdpMap->Record[0].Serial_Number_10, Serial_Number_10, 20)){
        *HDDPasswordID = HDD_PASSWORD1_ID;
        return EFI_SUCCESS;
    }
    if(!MemCmp(gFpPrintHdpMap->Record[1].Serial_Number_10, Serial_Number_10, 20)){
        *HDDPasswordID = HDD_PASSWORD2_ID;
        return EFI_SUCCESS;
    }
    if(!MemCmp(gFpPrintHdpMap->Record[2].Serial_Number_10, Serial_Number_10, 20)){
        *HDDPasswordID = HDD_PASSWORD3_ID;
        return EFI_SUCCESS;
    }
    
    if(gFpPrintHdpMap->Record[0].Present == 0){
        *HDDPasswordID = HDD_PASSWORD1_ID;
        return EFI_SUCCESS;
    }
    if(gFpPrintHdpMap->Record[1].Present == 0){
        *HDDPasswordID = HDD_PASSWORD2_ID;
        return EFI_SUCCESS;
    }
    if(gFpPrintHdpMap->Record[2].Present == 0){
        *HDDPasswordID = HDD_PASSWORD3_ID;
        return EFI_SUCCESS;
    }
    
    return EFI_OUT_OF_RESOURCES;
}
 
/**
    Procedure:  PBAPasswordUnlockPassword
    Description: 
    
    @param[in] PASSWORD_POST_STATUS PostStatus,
    @param[in]UINT8   PrintedPortNum,
    @param[in]LEM_HDD_SECURITY_PROTOCOL *IDEPasswordSecurity,
    @param[in]UINT8   *Serial_Number_10,
    @param[in]UINT8   Hdd_Password_Rev_92
    
    @retval   EFI_STATUS
**/
EFI_STATUS PBAPasswordUnlockPassword(
  IN  PASSWORD_POST_STATUS PostStatus,
  IN  UINT8   PrintedPortNum,
  IN  LEM_HDD_SECURITY_PROTOCOL *IDEPasswordSecurity,
  IN  UINT8   *Serial_Number_10,
  IN  UINT8   Hdd_Password_Rev_92
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      PasswordSize = 0;
    UINT8                       *Password = NULL;
    UINT8                       HashPolicy = PASSWORD_SINGLE_HASHED;
    UINT8                       HddPasswordType = USER_HDP;
    UINT8                       RecordIndex = 0xff;
    
    
    if(!gFingerPrintProtocol) return EFI_NOT_READY;
    if(gFpPrintHdpMap == NULL) return EFI_NOT_READY;
    
    if(gFingerPrintProtocol->HDDPassword1Length == 0 &&
       gFingerPrintProtocol->HDDPassword2Length == 0 &&
       gFingerPrintProtocol->HDDPassword3Length == 0){
        return EFI_NOT_FOUND;
    }
    
    if(!MemCmp(gFpPrintHdpMap->Record[0].Serial_Number_10, Serial_Number_10, 20)){
        if(gFingerPrintProtocol->HDDPassword1Length){
            PasswordSize = gFingerPrintProtocol->HDDPassword1Length;
            Password = gFingerPrintProtocol->HDDPassword1;
            RecordIndex = 0;
        }
    }
    if(!MemCmp(gFpPrintHdpMap->Record[1].Serial_Number_10, Serial_Number_10, 20)){
        if(gFingerPrintProtocol->HDDPassword2Length){
            PasswordSize = gFingerPrintProtocol->HDDPassword2Length;
            Password = gFingerPrintProtocol->HDDPassword2;
            RecordIndex = 1;
        }
    }
    if(!MemCmp(gFpPrintHdpMap->Record[2].Serial_Number_10, Serial_Number_10, 20)){
        if(gFingerPrintProtocol->HDDPassword3Length){
            PasswordSize = gFingerPrintProtocol->HDDPassword3Length;
            Password = gFingerPrintProtocol->HDDPassword3;
            RecordIndex = 2;
        }
    }
    
    if(Password == NULL) return EFI_NOT_FOUND;
    if(RecordIndex == 0xff) return EFI_NOT_FOUND;
    
    Status = FPSecurityUnlockPassword(
                PostStatus, PrintedPortNum, HashPolicy, IDEPasswordSecurity, Serial_Number_10,
                Password, PasswordSize, Hdd_Password_Rev_92,
                gFpPrintHdpMap->Record[RecordIndex].HddPasswordType);
    if(EFI_ERROR(Status)){
        MemSet(&gFpPrintHdpMap->Record[RecordIndex].Present, sizeof(FP_HDD_MAP_RECORD), 0);
        NVSetFPHDPMap();
    }
    
    return Status;
}
 
/**
    Procedure:  NVSaveFPHDPMap
    Description: 
    
    @param[in]UINT8   HddPasswordType,
    @param[in]UINT8   *Serial_Number_10,
    @param[in]UINT8   HDDPasswordID
     
    @retval   EFI_STATUS
**/
EFI_STATUS
NVSaveFPHDPMap(
  IN  UINT8   HddPasswordType,
  IN  UINT8   *Serial_Number_10,
  IN  UINT8   HDDPasswordID
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       MapSize = sizeof(FINGER_PRINT_HDD_MAP);
    UINT8                       HDDIndex = 0xff;
    
    if(gFpPrintHdpMap == NULL) return EFI_NOT_READY;
    
    HDDIndex = HDDPasswordID - HDD_PASSWORD1_ID;
    if(HDDIndex > 2) return EFI_INVALID_PARAMETER;
    
    gFpPrintHdpMap->Record[HDDIndex].Present = 1;
    gFpPrintHdpMap->Record[HDDIndex].HddPasswordType = HddPasswordType;
    MemCpy(gFpPrintHdpMap->Record[HDDIndex].Serial_Number_10, Serial_Number_10, 20);
    
    NVSetFPHDPMap();
    
    return Status;
}

VOID 
ClearGraphicsScreen (
 VOID
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   UgaBlt = {0,0,0,0};
    UINT32                          HorizontalResolution = 0;
    UINT32                          VerticalResolution = 0;
    EFI_GRAPHICS_OUTPUT_PROTOCOL    *pGOP = NULL;
    
    
    Status =  pBS->LocateProtocol(&gEfiGraphicsOutputProtocolGuid, NULL, (void **)&pGOP);
    if(EFI_ERROR(Status)){
        pGOP = NULL;
        return;
    }
    
    HorizontalResolution = pGOP->Mode->Info->HorizontalResolution;
    VerticalResolution = pGOP->Mode->Info->VerticalResolution;
    
    pGOP->Blt (
        pGOP,
        &UgaBlt,
        EfiBltVideoFill,
        0, 0,
        0, 0,
        HorizontalResolution, VerticalResolution,
        0 );
    
    return;
}
 
/**
    Procedure:  FingerPrintAuthenticate
    Description: 
    
    @param[in] 
     
    @retval   EFI_STATUS
**/
EFI_STATUS FingerPrintAuthenticate(
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_TIME                    TimeBeforeSwipe;
    EFI_TIME                    TimeAfterSwipe;
    UINTN                       TimeGap;
    UINTN                       i;
    EFI_TPL                     OldTPL;
    UINT32                      AuthenticateStatus = FP_SWIPE_AUTHENTICATE_PASS;
    LENOVO_FP_PBA_PASSWORD      *PBAPassword = NULL;
    LENOVO_FP_PBA_PASSWORD      *PBAPasswordPtr = NULL;
    LENOVO_FP_PBA_PASSWORD      *PBAPasswordForSMI = NULL;
    UINT8                       *TempPassword = NULL;
    UINT8                       Count;
    UINT8                       Datalength = 0;
    TEMP_LATE_HASH              TemplateHash;
    UINT8                       Eaxflag = 0;
    UINTN                       VariableSize;
    
    
// LEM_SK_D20150713_CannotShowLenovoLogo >>>
    LEM_POST_FLAG_PROTOCOL     *PostFlagProtocol = NULL;
// LEM_SK_D20150713_CannotShowLenovoLogo <<<
    
    if(!gFingerPrintPBAProtocol) return EFI_NOT_FOUND;
    if(!gFingerPrintProtocol) return EFI_NOT_FOUND;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]FingerPrintAuthenticate Start\n"));
    
    // if already run , do not run it again
    if(gFingerPrintProtocol->AuthenticationRunCount > 0){
        return EFI_ALREADY_STARTED;
    }
    
// LEM_SK_D20150713_CannotShowLenovoLogo >>>
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(!EFI_ERROR(Status)) SetInvaldBgrtStatusFlag(PostFlagProtocol);   // Not seamless boot ,need to invalid BGRT status flag
// LEM_SK_D20150713_CannotShowLenovoLogo <<<
    
    // record the run count
    gFingerPrintProtocol->AuthenticationRunCount++;
    
    // assume Authenticate is OK on start
    //AuthenticateStatus = FP_SWIPE_AUTHENTICATE_PASS;
    
    OldTPL = pBS->RaiseTPL(TPL_HIGH_LEVEL);
    pBS->RestoreTPL (TPL_APPLICATION);
    pRS->GetTime (&TimeBeforeSwipe, NULL);
    Status = gFingerPrintPBAProtocol->Authenticate(
                        gFingerPrintPBAProtocol,
                        FINGER_PRINT_ONE_SWIPE_TIMEOUT,
                        FINGER_PRINT_MAX_SWIPE_COUNT,
                        REQ_LANG_US,
                        0,
                        TRUE,
                        &FingerprintIndex,  
                        &PBAPassword
                        );
    
    ClearGraphicsScreen();
    pST->ConOut->ClearScreen( pST->ConOut );
    
    pRS->GetTime (&TimeAfterSwipe, NULL);
    pBS->RaiseTPL (OldTPL);
    
    // check if the time is out , need also consider the specific situation such as: 59min30sec to 00min:20sec.
    if(TimeAfterSwipe.Minute >= TimeBeforeSwipe.Minute){
        if(TimeAfterSwipe.Second >= TimeBeforeSwipe.Second){
            TimeGap = (TimeAfterSwipe.Minute-TimeBeforeSwipe.Minute)*60 + (TimeAfterSwipe.Second - TimeBeforeSwipe.Second);
        }else{
            TimeGap = (TimeAfterSwipe.Minute-TimeBeforeSwipe.Minute)*60 + (60-TimeBeforeSwipe.Second) + TimeAfterSwipe.Second;
        }
    }
    else {
        if(TimeAfterSwipe.Second >= TimeBeforeSwipe.Second){
            TimeGap = ((60-TimeBeforeSwipe.Minute)+TimeAfterSwipe.Minute)*60 + (TimeAfterSwipe.Second - TimeBeforeSwipe.Second);
        }else{
            TimeGap = ((60-TimeBeforeSwipe.Minute)+TimeAfterSwipe.Minute)*60 - (TimeBeforeSwipe.Second-TimeAfterSwipe.Second);
        }
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]Authenticate=%r\n",Status));
    
    // fill the AuthenticateStatus
    if(EFI_ERROR(Status)){
        if(Status == EFI_ABORTED)
        {
            AuthenticateStatus = FP_SWIPE_ESC_PRESSED;
        }
        else if(Status == EFI_ACCESS_DENIED)
        {
            if(TimeGap > FINGER_PRINT_ONE_SWIPE_TIMEOUT*FINGER_PRINT_MAX_SWIPE_COUNT)
            {
                AuthenticateStatus = FP_SWIPE_TIMEOUT; // change status to TIMEOUT
            }
            else 
            {
                AuthenticateStatus = FP_SWIPE_ACCESS_DENIED;   // the swipe finger is not match with any one fingerprint that stored in FP device.
                LogHddSecurityError();
            }
        }
        else {
            AuthenticateStatus = FP_SWIPE_UNKNOW_ERROR;
        }
    }
    else {
        AuthenticateStatus = FP_SWIPE_AUTHENTICATE_PASS;
    }
    
    // record AuthenticateStatus for later usage
    gFingerPrintProtocol->AuthenticateStatus = AuthenticateStatus;
    
    // if any error when do Authenticate, return back the status
    if ( AuthenticateStatus != FP_SWIPE_AUTHENTICATE_PASS){
        if(PBAPassword)pBS->FreePool(PBAPassword);
        return Status;
    }
    
    //
    // Authenticate Fine!  We got the password buffer , save the passwords to global buffer
    //
    PBAPasswordPtr = PBAPassword;
    while (PBAPasswordPtr != NULL)
    {
        switch (PBAPasswordPtr->Identifier)
        {
            case POWER_ON_PASSWORD_ID:
                gFingerPrintProtocol->PowerOnPassword = BSAllocateZeroPool(PBAPasswordPtr->Length);
                if(!gFingerPrintProtocol->PowerOnPassword) break;
                MemCpy((VOID*)gFingerPrintProtocol->PowerOnPassword , PBAPasswordPtr->Password, PBAPasswordPtr->Length);
                gFingerPrintProtocol->PowerOnPasswordLength = PBAPasswordPtr->Length;
                LEM_DEBUG (( DEBUG_VERBOSE, "[LL]Power On Password Length =%x\n",gFingerPrintProtocol->PowerOnPasswordLength));
                LEM_DEBUG (( DEBUG_VERBOSE, "[LL]Power On Password is: "));
                for (i=0; i<gFingerPrintProtocol->PowerOnPasswordLength; i++)
                {
                    LEM_DEBUG (( DEBUG_VERBOSE, "%x",gFingerPrintProtocol->PowerOnPassword[i]));
                }
                LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
                
                BSClearAndFreePool(PBAPasswordPtr->Password, PBAPasswordPtr->Length);

                break;
                
            case SUPERVISOR_PASSWORD_ID:
                gFingerPrintProtocol->SuervisorPassword = BSAllocateZeroPool(PBAPasswordPtr->Length);
                if(!gFingerPrintProtocol->SuervisorPassword) break;
                MemCpy((VOID*)gFingerPrintProtocol->SuervisorPassword , PBAPasswordPtr->Password, PBAPasswordPtr->Length);
                gFingerPrintProtocol->SuervisorPasswordLength = PBAPasswordPtr->Length;
                LEM_DEBUG (( DEBUG_VERBOSE, "[LL]Suervisor Password Length =%x\n",gFingerPrintProtocol->SuervisorPasswordLength));
                LEM_DEBUG (( DEBUG_VERBOSE, "[LL]Suervisor Password is: "));
                for (i=0; i<gFingerPrintProtocol->SuervisorPasswordLength; i++)
                {
                    LEM_DEBUG (( DEBUG_VERBOSE, "%x",gFingerPrintProtocol->SuervisorPassword[i]));
                }
                LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
                
                BSClearAndFreePool(PBAPasswordPtr->Password, PBAPasswordPtr->Length);

                break;
                
            case HDD_PASSWORD1_ID:
                gFingerPrintProtocol->HDDPassword1 = BSAllocateZeroPool(PBAPasswordPtr->Length);
                if(!gFingerPrintProtocol->HDDPassword1) break;
                MemCpy((VOID*)gFingerPrintProtocol->HDDPassword1 , PBAPasswordPtr->Password, PBAPasswordPtr->Length);
                gFingerPrintProtocol->HDDPassword1Length = PBAPasswordPtr->Length;
                LEM_DEBUG (( DEBUG_VERBOSE, "[LL]HDD1 Password Length =%x\n",gFingerPrintProtocol->HDDPassword1Length));
                LEM_DEBUG (( DEBUG_VERBOSE, "[LL]HDD1 Password is: "));
                for (i=0; i<gFingerPrintProtocol->HDDPassword1Length; i++)
                {
                    LEM_DEBUG (( DEBUG_VERBOSE, "%x",gFingerPrintProtocol->HDDPassword1[i]));
                }
                LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
                
                BSClearAndFreePool(PBAPasswordPtr->Password, PBAPasswordPtr->Length);
                
                break;
                
            case HDD_PASSWORD2_ID:
                gFingerPrintProtocol->HDDPassword2 = BSAllocateZeroPool(PBAPasswordPtr->Length);
                if(!gFingerPrintProtocol->HDDPassword2) break;
                MemCpy((VOID*)gFingerPrintProtocol->HDDPassword2 , PBAPasswordPtr->Password, PBAPasswordPtr->Length);
                gFingerPrintProtocol->HDDPassword2Length = PBAPasswordPtr->Length;
                LEM_DEBUG (( DEBUG_VERBOSE, "[LL]HDD2 Password Length =%x\n",gFingerPrintProtocol->HDDPassword2Length));
                LEM_DEBUG (( DEBUG_VERBOSE, "[LL]HDD2 Password is: "));
                for (i=0; i<gFingerPrintProtocol->HDDPassword2Length; i++)
                {
                    LEM_DEBUG (( DEBUG_VERBOSE, "%x",gFingerPrintProtocol->HDDPassword2[i]));
                }
                LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
                
                BSClearAndFreePool(PBAPasswordPtr->Password, PBAPasswordPtr->Length);
                
                break;
                
            case HDD_PASSWORD3_ID:
                gFingerPrintProtocol->HDDPassword3 = BSAllocateZeroPool(PBAPasswordPtr->Length);
                if(!gFingerPrintProtocol->HDDPassword3) break;
                MemCpy((VOID*)gFingerPrintProtocol->HDDPassword3 , PBAPasswordPtr->Password, PBAPasswordPtr->Length);
                gFingerPrintProtocol->HDDPassword3Length = PBAPasswordPtr->Length;
                LEM_DEBUG (( DEBUG_VERBOSE, "[LL]HDD3 Password Length =%x\n",gFingerPrintProtocol->HDDPassword3Length));
                LEM_DEBUG (( DEBUG_VERBOSE, "[LL]HDD3 Password is: "));
                for (i=0; i<gFingerPrintProtocol->HDDPassword3Length; i++)
                {
                    LEM_DEBUG (( DEBUG_VERBOSE, "%x",gFingerPrintProtocol->HDDPassword3[i]));
                }
                LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
                
                BSClearAndFreePool(PBAPasswordPtr->Password, PBAPasswordPtr->Length);
                
                break;
             
            case TEMPLATE_HASH:
                 Datalength = PBAPasswordPtr->Length;
                 Status = pBS->AllocatePool(EfiRuntimeServicesData, Datalength, &TempPassword);
                 for(Count=0; Count<Datalength; Count++)
                 {  
//LEM_D20150429__CZ_FPSSO_Issue Start
//                     TempPassword[Count] = PBAPassword->Password[Count];
					 TempPassword[Count] = PBAPasswordPtr->Password[Count];	
//LEM_D20150429__CZ_FPSSO_Issue End						  			 			                      	   
                 }
                 TemplateHash.Authenticated = 1;
                 TemplateHash.Passwordlength = Datalength;
                 TemplateHash.Password = TempPassword;
                 VariableSize = sizeof(TEMP_LATE_HASH);
                 Status = pRS->SetVariable(               	
                                          L"TemplateHash",  
                                          &gLenovoGlobalVariableGuid,
//                                          &gEfiGlobalVariableGuid,                	
                                          EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                          VariableSize,                	
                                          &TemplateHash );
                 Eaxflag = 0;
                 VariableSize = sizeof(UINT8);
                 Status = pRS->SetVariable(   
                                          L"Eaxflag",
                                          &gLenovoGlobalVariableGuid,
//                                          &gEfiGlobalVariableGuid,
                                          EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                          VariableSize,
                                          &Eaxflag
                                          );
             default:
                break;
        }
        PBAPasswordPtr = PBAPasswordPtr->NextPassword;
    }
    
    if(PBAPassword) pBS->FreePool(PBAPassword);
    
    return Status;
}
 
/**
    Procedure:  ClearFPBufferByPBAPasswordID
    Description: 
    
    @param[in] UINT32  PBAPasswordID
     
    @retval      
**/
VOID ClearFPBufferByPBAPasswordID(
  IN UINT32  PBAPasswordID
)
{
    if(!gFingerPrintProtocol) return ;
    
    switch(PBAPasswordID){
        case POWER_ON_PASSWORD_ID: 
            if(gFingerPrintProtocol->PowerOnPassword && gFingerPrintProtocol->PowerOnPasswordLength!=0){
                MemSet( (VOID*)gFingerPrintProtocol->PowerOnPassword , gFingerPrintProtocol->PowerOnPasswordLength , 0x00);
                pBS->FreePool(gFingerPrintProtocol->PowerOnPassword);
            }
            break;
            
        case SUPERVISOR_PASSWORD_ID:    
            if(gFingerPrintProtocol->SuervisorPassword && gFingerPrintProtocol->SuervisorPasswordLength!=0){
                MemSet( (VOID*)gFingerPrintProtocol->SuervisorPassword , gFingerPrintProtocol->SuervisorPasswordLength , 0x00);
                pBS->FreePool(gFingerPrintProtocol->SuervisorPassword);
            }
            break;
            
        case HDD_PASSWORD1_ID:   
            if(gFingerPrintProtocol->HDDPassword1 && gFingerPrintProtocol->HDDPassword1Length!=0){
                MemSet( (VOID*)gFingerPrintProtocol->HDDPassword1 , gFingerPrintProtocol->HDDPassword1Length , 0x00);
                pBS->FreePool(gFingerPrintProtocol->HDDPassword1);
            }
            break;
            
        case HDD_PASSWORD2_ID:    
            if(gFingerPrintProtocol->HDDPassword2 && gFingerPrintProtocol->HDDPassword2Length!=0){
                MemSet( (VOID*)gFingerPrintProtocol->HDDPassword2 , gFingerPrintProtocol->HDDPassword2Length , 0x00);
                pBS->FreePool(gFingerPrintProtocol->HDDPassword2);
            }
            break;
            
        case HDD_PASSWORD3_ID:    
            if(gFingerPrintProtocol->HDDPassword3 && gFingerPrintProtocol->HDDPassword3Length!=0){
                MemSet( (VOID*)gFingerPrintProtocol->HDDPassword3 , gFingerPrintProtocol->HDDPassword3Length , 0x00);
                pBS->FreePool(gFingerPrintProtocol->HDDPassword3);
            }
            break;
            
        default: 
            break;
    }

    return;
}
 
/**
    Procedure:  ClearFingerPrintCriticalBuffer
    Description: 
    
    @param[in] 
     
    @retval      
**/
VOID ClearFingerPrintCriticalBuffer()
{
    ClearFPBufferByPBAPasswordID(POWER_ON_PASSWORD_ID);
    ClearFPBufferByPBAPasswordID(SUPERVISOR_PASSWORD_ID);
    ClearFPBufferByPBAPasswordID(HDD_PASSWORD1_ID);
    ClearFPBufferByPBAPasswordID(HDD_PASSWORD2_ID);
    ClearFPBufferByPBAPasswordID(HDD_PASSWORD3_ID);
    return;
}
 
/**
    Procedure:  UpdateFPBufferByPBAPasswordID
    Description: 
    
    @param[in] UINT32  PBAPasswordID,
    @param[in] UINT32  Length,
    @param[in] UINT8   *Password
     
    @retval      
**/
VOID UpdateFPBufferByPBAPasswordID(
  IN  UINT32  PBAPasswordID,
  IN  UINT32  Length,
  IN  UINT8   *Password  
)
{
    UINT8   *NewPBABuffer = NULL;
    
    if(!gFingerPrintProtocol) return ;
    
    if(PBAPasswordID > HDD_PASSWORD3_ID) return;
    
    if(Length > 12 ){
        LEM_DEBUG (( DEBUG_VERBOSE, "[LL]ERROR! Finger Print MAX password lengh is 12!\n"));
    }
    
    ClearFPBufferByPBAPasswordID(PBAPasswordID);
    
    // copy the password
    NewPBABuffer = BSAllocateZeroPool(Length);
    if(!NewPBABuffer)  return;
    MemCpy( NewPBABuffer, Password, Length);
   
    switch(PBAPasswordID){
        case POWER_ON_PASSWORD_ID: 
            gFingerPrintProtocol->PowerOnPasswordLength = Length;
            gFingerPrintProtocol->PowerOnPassword = NewPBABuffer;
            break;
            
        case SUPERVISOR_PASSWORD_ID:
            gFingerPrintProtocol->SuervisorPasswordLength = Length;
            gFingerPrintProtocol->SuervisorPassword = NewPBABuffer;
            break;
            
        case HDD_PASSWORD1_ID:   
            gFingerPrintProtocol->HDDPassword1Length = Length;
            gFingerPrintProtocol->HDDPassword1 = NewPBABuffer;
            break;
            
        case HDD_PASSWORD2_ID:  
            gFingerPrintProtocol->HDDPassword2Length = Length;
            gFingerPrintProtocol->HDDPassword2 = NewPBABuffer;
            break;
            
        case HDD_PASSWORD3_ID:    
            gFingerPrintProtocol->HDDPassword3Length = Length;
            gFingerPrintProtocol->HDDPassword3 = NewPBABuffer;
            break;
            
        default: 
            break;
    }

    return;
}
 
/**
    Procedure:  SavePasswordToFingerPrint
    Description: Save PAP, POP or HDP to Finger Print
    
    @param[in] UINT32  PBAPasswordID,
    @param[in] UINT32  Length,
    @param[in] UINT8   *Password
     
    @retval EFI_STATUS     
**/
EFI_STATUS  SavePasswordToFingerPrint(
    IN  UINT32 PBAPasswordID,  // PAP/POP/HDP1/2/3
    IN  UINT32 Length,
    IN  UINT8  *Password
)
{
    EFI_STATUS              Status;
    LENOVO_FP_PBA_PASSWORD  *PBAPassword = NULL;
    UINT8                   i = 0;

    if(!gFingerPrintPBAProtocol) return EFI_NOT_FOUND;
    if(!gFingerPrintProtocol) return EFI_NOT_FOUND;
    if(FingerprintIndex == 0xFFFFFFFF) return EFI_NOT_FOUND;
    if(!Password) return EFI_INVALID_PARAMETER;
    
    // Allocate a pool for the password package
    PBAPassword = BSAllocateZeroPool(sizeof(LENOVO_FP_PBA_PASSWORD));
    if(!PBAPassword)  return EFI_INVALID_PARAMETER;

    if(PBAPasswordID > HDD_PASSWORD3_ID) return EFI_INVALID_PARAMETER;
    
    PBAPassword->NextPassword = NULL;
    PBAPassword->Identifier = PBAPasswordID;
    PBAPassword->Length = Length;
    PBAPassword->Password = Password;
    
    if(Length > 12 ){
        LEM_DEBUG (( DEBUG_VERBOSE, "[LL]ERROR! Finger Print MAX password lengh is 12!\n"));
    }


    // save into FP device
    Status = gFingerPrintPBAProtocol->StorePassword (
                    gFingerPrintPBAProtocol,
                    FingerprintIndex,  // indicate the swiped finger index
                    PBAPassword
                    );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]StorePassword=%r\n", Status));

    // also update memory buffer
    UpdateFPBufferByPBAPasswordID(PBAPasswordID, Length, Password);
    
    // Free the pool
    BSClearAndFreePool(PBAPassword ,sizeof(LENOVO_FP_PBA_PASSWORD));

    return Status;
}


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
