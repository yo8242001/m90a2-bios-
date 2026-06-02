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
//**                     (C)Copyright 1984-2009  Lenovo Group                  **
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
// $Header:\Universal\LEMFlashUpdate\OAUpdateSupport\OASmiFlashLib.c   2013/02/07 13:23:16 lucifer $
//
// $Revision: 1 $
//
// $Date: 2013/02/07 13:23:16
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\LEMFlashUpdate\OAUpdateSupport\OASmiFlashLib.c  $
//
// 1. 2013/02/07 13:23:16    lucifer
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: OASmiFlashLib.c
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
#include <Protocol\smiflash.h>
#include <Setup.h>
#include <LEMCommonDef.h>
#include <OA2RomHoleData.h>
#include <GenericVar.h>
#include <Library\OEMEMLib.h>
#include "OASmiFlashLib.h"
#include <Protocol\LEMPostFlagProtocol.h>
#include <Protocol\RomHoleReplacementProtocol.h>
#include <Protocol\AmiSmiFlash.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
AMITSESETUP AmiTseData;
BOOLEAN     Marker;
UINT32      AmiTseSetupAttr = 0;
UINT8       gIsMFGDone = 0;
BOOLEAN     FlashWriteSMIDone = FALSE;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:   MFGDoneSet
    Description: MFGDone Set or not
    
    @param  
    
    @retval 
**/
BOOLEAN
MFGDoneSet()
{
    EFI_STATUS                      Status = EFI_UNSUPPORTED;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
    
    
    Status = pSmst->SmmLocateProtocol (&gRomHoleReplacementSmmProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(!EFI_ERROR(Status))
    {
        Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
        if(!EFI_ERROR(Status))
        {
            return (BOOLEAN)(SysManuSetting.MFGDone);
        }
    }
    
    return FALSE;
}
 
/**
    Procedure:   PreserveSetupPassword
    Description: Save the Setup Password
    
    @param  
    
    @retval 
**/
VOID PreserveSetupPassword(VOID)
{
    UINTN       VariableSize;
    EFI_STATUS  Status;
        
    Marker = FALSE;
    
    gIsMFGDone = MFGDoneSet();
    //if(MFGDoneSet()) {
    
        VariableSize = sizeof(AMITSESETUP);
        Status = pRS->GetVariable ( L"AMITSESetup", \
                                &gAmiTseSetupVarGuid, \
                                &AmiTseSetupAttr, \
                                &VariableSize, \
                                &AmiTseData );
        LEM_DEBUG (( DEBUG_VERBOSE , "[LFPSW] PreserveSetupPassword Status is %r\n" , Status )) ;
        if ( !EFI_ERROR(Status) ) Marker = TRUE;
    //}
}
 
/**
    Procedure:   FlashWriteDone
    Description: Flash Write Flash SMI has been triggered
    
    @param  
    
    @retval 
**/
VOID FlashWriteDone(
        IN UINT8  SwSmiNum,
        IN UINT64 Buffer
)
{
    if(!gIsMFGDone){
        if(SwSmiNum == AMI_SMI_FLASH_WRITE_FLASH_SMI){
            if(!FlashWriteSMIDone) FlashWriteSMIDone = TRUE;
        }
    }
}
 
/**
    Procedure:   RestoreSetupPassword
    Description: Restore previous Password
    
    @param  
    
    @retval 
**/
VOID RestoreSetupPassword (VOID)
{
    UINTN       VariableSize = 0;
    EFI_STATUS  Status;
    AMITSESETUP TempAmiTseData;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LFPSW] Marker is %x\n" , Marker )) ;
    if ( !Marker ) {
        return;
    }
    
    //
    // Check Nvram is updated or not. If updated, restore only the password.
    // SilentBoot value will be restored to default value.
    //
    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable ( L"AMITSESetup", \
    	                        &gAmiTseSetupVarGuid, \
    	                        NULL, \
    	                        &VariableSize, \
    	                        &TempAmiTseData );

    if(Status == EFI_SUCCESS) {
        //
        // If the nvram is not modified exit without restoring the AMITSESETUP nvram variable.
        //
    	// Do not compare L"AMITSESetup" ,Bristol Platform need Force SetVariable else will clear PAP/POP
        //if (!MemCmp(&TempAmiTseData, &AmiTseData, sizeof(AMITSESETUP))){
        //    return;
        //}
    }
    
//-    if(!MFGDoneSet()) {
#if BiosGuard_SUPPORT && BiosGuard_SUPPORT == 1  
    if( !gIsMFGDone ){
#else
    if( !gIsMFGDone && FlashWriteSMIDone ){  
#endif 
        MemSet(&AmiTseData.AdminPassword[0], SETUP_PASSWORD_LENGTH * sizeof(UINT16), 0);
        MemSet(&AmiTseData.UserPassword[0],  SETUP_PASSWORD_LENGTH * sizeof(UINT16), 0);
        #if LEM_SMP_SUPPORT
        MemSet(&AmiTseData.SystemPassword[0], SETUP_PASSWORD_LENGTH * sizeof(UINT16), 0);
        #endif
        //FlashWriteSMIDone = FALSE;
        LEM_DEBUG (( DEBUG_VERBOSE , "[LFPSW] Clear password\n"  )) ;
    }
    
    AmiTseData.AMISilentBoot= DEFAULT_QUIET_BOOT;
    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->SetVariable (  L"AMITSESetup", \
                        &gAmiTseSetupVarGuid, \
                        AmiTseSetupAttr, \
                        VariableSize, \
                        &AmiTseData );
    LEM_DEBUG (( DEBUG_VERBOSE , "[LFPSW] SetVariable AMITSESetup Status is %r\n" , Status )) ;
}

//LEM_CZ_D20140522_EventLog_Add Start
#if defined ErrorLogSubFunction_SUPPORT && ErrorLogSubFunction_SUPPORT == 1
 
/**
    Procedure:   StoreBIOSUpdatedFlag
    Description: Store Bios Updated Flag 
    
    @param  
    
    @retval 
**/
VOID StoreBIOSUpdatedFlag (VOID)
{
//LEM_FL_D20150609_EventLogIssue Start
    EFI_STATUS  Status;
    UINT8       ModBIOSUpdateNVRAMFlag;
    UINT8       OrgBIOSUpdateNVRAMFlag;
    UINTN       VariableSize = sizeof(UINT8);
    LEM_POST_FLAG_PROTOCOL      *SmmPostFlagProtocol = NULL;
    UINT8       RtFlashPwdRtyEr;
    UINT8       DefRtFlashPwdRtyEr = POST_FLAG_DEFAULT_VALUE;
    
    Status = pSmst->SmmLocateProtocol(&gEfiLEMPostFlagSmmProtocolGuid, NULL, &SmmPostFlagProtocol);
    if(!EFI_ERROR(Status) && SmmPostFlagProtocol){
        POST_FLAG_READ_MARCO(SmmPostFlagProtocol, RtFlashPwdRtyEr, sizeof(UINT8), &RtFlashPwdRtyEr);
    }

    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] StoreBIOSUpdatedFlag %x \n",RtFlashPwdRtyEr));
    
    if(RtFlashPwdRtyEr == RuntimeFlashSysPwdRetryError) ModBIOSUpdateNVRAMFlag = 0x00;
    else ModBIOSUpdateNVRAMFlag = 0xAA;
    
    Status = pRS->GetVariable(
            LEMBIOSUpdatedVarName,
            &gLenovoGlobalVariableGuid,
            NULL,
            &VariableSize,
            &OrgBIOSUpdateNVRAMFlag
         );
    if(EFI_ERROR(Status) ||     //NVRAM be Update
       (!EFI_ERROR(Status) && OrgBIOSUpdateNVRAMFlag != ModBIOSUpdateNVRAMFlag)
      ){
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] StoreBIOSUpdatedFlag ModBIOSUpdateNVRAMFlag %x\n",ModBIOSUpdateNVRAMFlag));
        
        Status = pRS->SetVariable(
                LEMBIOSUpdatedVarName,
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                    sizeof(UINT8),
                    &ModBIOSUpdateNVRAMFlag
                );
    }
    
    if(SmmPostFlagProtocol && RtFlashPwdRtyEr != DefRtFlashPwdRtyEr){
        POST_FLAG_WRITE_MARCO(SmmPostFlagProtocol, RtFlashPwdRtyEr, sizeof(UINT8), &DefRtFlashPwdRtyEr);
    }
//LEM_FL_D20150609_EventLogIssue End
    return;
}
#endif
//LEM_CZ_D20140522_EventLog_Add End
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
