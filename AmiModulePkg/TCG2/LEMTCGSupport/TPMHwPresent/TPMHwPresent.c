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
// $Header:AmiModulePkg\TCG2\LEMTCGSupport\TPMHwPresent\TPMHwPresent.c  
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:AmiModulePkg\TCG2\LEMTCGSupport\TPMHwPresent\TPMHwPresent.c $
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: TpmHWPresent.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <Setup.h>
#include <AMIVfr.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AmiTcg\TpmLib.h>
#include <AmiTcg\TcgMisc.h>
#include <AmiTcg\TcgCommon12.h>
#include <TPMHwPresent.h>
#include <Guid/EventGroup.h>
#include <AmiTcg\Tpm20.h>
#include <AmiTcg\TrEEProtocol.h>
#include <Library/BaseMemoryLib.h>
#if (OA2RomHole_SUPPORT)
#include <OA2RomHoleData.h>
#include <Protocol\RomHoleReplacementProtocol.h>
#endif
#include <GenericVar.h>
//EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security >>++
#include <Library\LEMBSPLib.h>
#include <SetupVariable.h>
#include <Library\PttHeciLib.h>
//EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security <<++
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_STATUS
dTPMSwitchTofTPM();

extern EFI_STATUS
fTPMSwitchTodTPM();

extern BOOLEAN HwDetectTcmCard() ;

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

VOID ClearTPMSwitchFlag(){
    EFI_STATUS          Status = EFI_SUCCESS;
    
    Status = pRS->SetVariable (
                    L"TPMSwitchCommandVariable",
                    &gLenovoGlobalVariableGuid,
                    0,
                    0,
                    NULL);
    return;
}
//---------------------------------------------------------------------------
//
// Name:  CheckTPMHwPresentHook
//
// Description: 
//
// Input:       
//
// Output:      
//
//---------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID CheckTPMHwPresentHook(
        IN EFI_EVENT  Event,
        IN VOID       *Context
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT8               TpmOnBoard = 0xff;
    SETUP_DATA          SetupData;
    UINTN               VariableSize = sizeof(SETUP_DATA);
    UINT32              VarAttribute,VarAttribute1,SetupVarAttr;//M930N_CN_20190121_IG_TPMSwitch_EIP452088
    EFI_GUID            gSetupGuid = SETUP_GUID;
    EFI_PHYSICAL_ADDRESS TPM_Base = (EFI_PHYSICAL_ADDRESS)PORT_TPM_IOMEMBASE;
    TPMDefaultSettingStruct   TPMDefaultSetting = {0,0};
    UINTN               VarSize;
    Tpm20DeviceHob      *Tpm20Device = NULL;
    DISABLE_TPM20_TYPE_HOB  *DisableTPM20Hob = NULL;
    EFI_GUID                gLEMisableTPM20TypeHobGuid = LEM_DISABLE_TPM20_TYPE_HOB_GUID;
    BOOLEAN             TPMResetFlag = FALSE;
    BOOLEAN             SaveSetupFlag = FALSE;
    UINT8               KillTPMFlag = 0;
#if (LEN_TCG_SUPPORT  && OA2RomHole_SUPPORT )
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
#endif
    TpmSwitchCommandVariableSturct     TpmSwitchVar;
//EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security >>++
	UINT8               BoardId = 0;
//EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security <<++
#if (EzFmpFwUpdOpt_SUPPORT)
    UINT8                           PowerLossFlag = 0;
    
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(
                        L"TPMFWUpgardePowerLossFlag",
                        &gLenovoGlobalVariableGuid,
                        NULL,
                        &VarSize,
                        &PowerLossFlag
                        );
    if( !EFI_ERROR(Status) && PowerLossFlag == 1) return;
#endif
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] CheckTPMHwPresentHook start \n" )) ;
    
    Status=pRS->GetVariable(L"Setup", &gSetupGuid, &SetupVarAttr, &VariableSize, &SetupData);//M930N_CN_20190121_IG_TPMSwitch_EIP452088
    
    if(EFI_ERROR(Status))   return;
    LEM_DEBUG (( DEBUG_VERBOSE , "  TpmSupport = %x, TpmHWPresent = %x \n",SetupData.TpmSupport, SetupData.TpmHWPresent )) ;
    
    if(IsTcmSupportType())
    {
        TpmOnBoard = 0xff;//TCM
        goto Exit;
    }
    else if ( HwDetectTcmCard() )
    {
        // this path will only run when fTPM is present in platform, so don't need worry about that it will always run
        // and have the side effect.
        LEM_DEBUG (( DEBUG_VERBOSE , "[LDTCM] Detect the TCM card and disable the fTPM\n" )) ;
        TpmOnBoard = 0xff ;//TCM
        fTPMSwitchTodTPM () ;
        goto Exit ;
    }

    Tpm20Device = Tpm20LocateATcgHob ( pST->NumberOfTableEntries,
                                       pST->ConfigurationTable,
                                       &gTpm20HobGuid ) ;

    if(Tpm20Device != NULL)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "Locate Tpm20Supporthob Success!\nTpm20DeviceState = %x\n" , Tpm20Device->Tpm20DeviceState )) ;
        if(Tpm20Device->Tpm20DeviceState == 1)
        {
            if(isTpm20CrbPresent()) 
            {
                TpmOnBoard = 2;//fTPM
                goto CheckLC;
            }else{
                TpmOnBoard = 3;//dTPM2.0
                goto CheckLC;
            }
        }
        
        Status = Tpm20IsTpmPresent ( (TPM_1_2_REGISTERS_PTR)(UINTN) TPM_Base ) ;
        if(!EFI_ERROR(Status)){
            TpmOnBoard = 1;//dTPM1.2
        }   
        
        goto CheckLC;   //goto Exit;
    }

#if FTpmPlatformProfile == 1
        if(SetupData.fTPMSwitch == 0){
            TpmOnBoard = 2;//AMD PSP fTPM
            goto CheckLC;
        }
#endif

    DisableTPM20Hob = Tpm20LocateATcgHob( pST->NumberOfTableEntries,
                                     pST->ConfigurationTable,
                                     &gLEMisableTPM20TypeHobGuid);
    if(DisableTPM20Hob != NULL)
    {
        TRACE((-1,"Locate DisableTPM20Hob Success!\nDisableTPM20HobState = %x\n",DisableTPM20Hob->TPM20Type));
#if FTpmPlatformProfile == 0
        if(DisableTPM20Hob->TPM20Type == 2){
            TpmOnBoard = 2;//Intel PTT fTPM
            goto CheckLC;
        }  
#endif
        if(DisableTPM20Hob->TPM20Type == 3){
            TpmOnBoard = 3;//dTPM2.0
            goto CheckLC;
        }   
    }
    
    Status = Tpm20IsTpmPresent((TPM_1_2_REGISTERS_PTR)( UINTN ) TPM_Base );
    if(!EFI_ERROR(Status)){
        TpmOnBoard = 1;//dTPM1.2
    }   
    goto CheckLC;   //goto Exit;
 
CheckLC:
//If it's LC product,kill tpm chip 
#if (LEN_TCG_SUPPORT  && OA2RomHole_SUPPORT )
        Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, (void **)&gRomHoleReplacementProtocol);
        if(EFI_ERROR(Status)) return;
        
        Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
        //If the Bit 2 of Lenovo Manufacturing Settings is set, BIOS should permanently disable TPM2.0 and TPM1.2 function
        if((!EFI_ERROR(Status)) && (SysManuSetting.reserved0 == 1)){
            LEM_DEBUG (( DEBUG_VERBOSE , "  Bit 2 of Lenovo Manufacturing Settings is set, permanently disable TPM \n" )) ;
            if(SetupData.TpmSupport != 0) {
                SetupData.TpmSupport = 0;   //CRB Advanced\Trusted Computing\"Security Device Support"
                TPMResetFlag = TRUE;
                LEM_DEBUG (( DEBUG_VERBOSE , "  set TpmSupport to disabled, ResetSystem \n" )) ;
            }
            TpmOnBoard = 0xff;//
            KillTPMFlag = 1;
        }
#endif

Exit:
    if(SetupData.TpmHWPresent != 0){
        //EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security >>++
		//EIP577927 [USI][Lenovo-AIO][M90a2] TCG is emputy after remove CMOS Battery 2 min. >>*
		//Add M930Z-2 case(SetupData.OemBoardID == 3)
		if ( ((TpmOnBoard != 2) && (SysManuSetting.reserved0 != 1))&& ((SetupData.OemBoardID == 2) || (SetupData.OemBoardID == 3) || (SetupData.OemBoardID == 4) || (SysManuSetting.TPM_type == 1)) ){  
		//EIP577927 [USI][Lenovo-AIO][M90a2] TCG is empty after remove CMOS Battery 2 min. <<*
        //EIP585238 [Lenovo][USI][M90a-2] M838z-2 abnormal reboot issue >>*
            Status = dTPMSwitchTofTPM();
            if(!EFI_ERROR(Status)) // Skip if dTPMSwitchTofTPM retrun error
            {
				SaveSetupFlag = TRUE;
				TPMResetFlag = TRUE; 
				TpmOnBoard = 2;
				SetupData.TpmHWPresent = 2;
				SetupData.TpmSupport = 1;
				SetupData.TpmEnable = 1;
				SetupData.TpmOperation = 0;  
				SetupData.TPM2PPRequestForClear = TPM2_PP4C_DEFAULT_VALUE;
				ClearTPMSwitchFlag();
            }
        //EIP585238 [Lenovo][USI][M90a-2] M838z-2 abnormal reboot issue <<*
        } 
		if (SetupData.TpmDeviceSelectionHidden != SysManuSetting.TPM_type){
            SetupData.TpmDeviceSelectionHidden = SysManuSetting.TPM_type;
            SaveSetupFlag = TRUE;
        }        
		//EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security <<++
        if(SetupData.TpmHWPresent != TpmOnBoard)
        {
            SetupData.TpmHWPresent = TpmOnBoard;
            SaveSetupFlag = TRUE;
            if(TpmOnBoard == 1){//Switch to dTPM1.2,load default setting
                SetupData.TpmSupport = 1;
                LEM_DEBUG (( DEBUG_VERBOSE , "  switch to dTPM1.2 \n" )) ;
                SetupData.TpmEnable = 2;
                SetupData.TpmOperation = 0; 
                SetupData.TPMPPRequestForProvisioning = 0;
                SetupData.TPMPPRequestForClear = 1;
                TPMResetFlag = TRUE;
            }
            if(TpmOnBoard == 2 || TpmOnBoard == 3){//Switch to dTPM2.0 or fTPM,load default setting
                    SetupData.TpmSupport = 1;
                    LEM_DEBUG (( DEBUG_VERBOSE , "  switch to dTPM2.0 or fTPM \n" )) ;
                    SetupData.TpmEnable = 1;
                    SetupData.TpmOperation = 0;
                    SetupData.TPM2PPRequestForClear = TPM2_PP4C_DEFAULT_VALUE;
                    TPMResetFlag = TRUE;
            }
        }
        
        VarSize = sizeof(TpmSwitchCommandVariableSturct);
        Status = pRS->GetVariable (
                    L"TPMSwitchCommandVariable",
                    &gLenovoGlobalVariableGuid,
                    &VarAttribute1,
                    &VarSize,
                    &TpmSwitchVar
                    );
        LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable TPMSwitchCommandVariable %r \n",Status )) ;
        if(!EFI_ERROR(Status) && TpmSwitchVar.TriggerSMIFlag == TRUE){
            LEM_DEBUG (( DEBUG_VERBOSE , "  TriggerSMIFlag \n" )) ;
            if(TpmSwitchVar.TCGSecurityDevice != TpmOnBoard){//need to switch TPM chip
                if(TpmOnBoard == 1){//dTPM1.2 on board
                    if(TpmSwitchVar.HwSwitchFlag == 2){//switch to fTPM
                        Status = dTPMSwitchTofTPM();
                        if(EFI_ERROR(Status)) ClearTPMSwitchFlag();
						//EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security >>++
                        //return;
						TPMResetFlag = TRUE;
						//EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security <<++
                    }
#if (EzFmpFwUpdOpt_SUPPORT)
                    if(TpmSwitchVar.FwSwitchFlag == 2){//upgrade to dTPM2.0
                        if(TPMResetFlag)
                        {
                            LEM_DEBUG (( DEBUG_VERBOSE , "  TpmSupport = %x \n",SetupData.TpmSupport )) ;
                            Status = pRS->SetVariable( L"Setup",&gSetupGuid, SetupVarAttr, VariableSize, &SetupData);//M930N_CN_20190121_IG_TPMSwitch_EIP452088
                            LEM_DEBUG (( DEBUG_VERBOSE , "  EzFmpFwUpdOpt SetVariable Setup %r \n", Status )) ;
                        }
                        
                        //EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security >>++
						//return;
						TPMResetFlag = TRUE;
						//EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security <<++
                    }
#endif
                }
                if(TpmOnBoard == 2){//fTPM on board
                    if(TpmSwitchVar.HwSwitchFlag == 1){
                        Status = fTPMSwitchTodTPM();//Switch to dTPM
                        if(EFI_ERROR(Status)) ClearTPMSwitchFlag();
                        //EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security >>++
						//return;
						TPMResetFlag = TRUE;
						//EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security <<++
                    }
                }
                if(TpmOnBoard == 3){//dTPM2.0 on board
                    if(TpmSwitchVar.HwSwitchFlag == 2){//switch to fTPM
                        Status = dTPMSwitchTofTPM();
                        if(EFI_ERROR(Status)) ClearTPMSwitchFlag();
                        //EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security >>++
						//return;
						TPMResetFlag = TRUE;
						//EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security <<++
                    }
#if (EzFmpFwUpdOpt_SUPPORT)
                    if(TpmSwitchVar.FwSwitchFlag == 1){//downgrade to dTPM1.2
                        if(TPMResetFlag) 
                        {
                            LEM_DEBUG (( DEBUG_VERBOSE , "  TpmSupport = %x \n",SetupData.TpmSupport )) ;
                            Status = pRS->SetVariable( L"Setup",&gSetupGuid, SetupVarAttr, VariableSize, &SetupData);//M930N_CN_20190121_IG_TPMSwitch_EIP452088
                            LEM_DEBUG (( DEBUG_VERBOSE , "  EzFmpFwUpdOpt SetVariable Setup %r \n", Status )) ;
                        }
                        
                        //EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security >>++
						//return;
						TPMResetFlag = TRUE;
						//EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security <<++
                    }
#endif
                }
                
                //clear SMI Trigger Flag
                ClearTPMSwitchFlag(); 
            }else{
                if(TpmOnBoard == 1){//Switch to dTPM1.2 by SMI
                    SetupData.TpmEnable = TpmSwitchVar.SecurityChipStatus;
                    TPMResetFlag = TRUE;
                }
                if(TpmOnBoard == 2 || TpmOnBoard == 3){//Switch to dTPM2.0 or fTPM  by SMI
                    SetupData.TpmSupport = TpmSwitchVar.SecurityChipStatus;
                    LEM_DEBUG (( DEBUG_VERBOSE , "  switch to dTPM2.0 or fTPM, TpmSupport = %x \n",SetupData.TpmSupport )) ;
                    TPMResetFlag = TRUE;
                }
                
                //clear SMI Trigger Flag
                ClearTPMSwitchFlag();
            }
        }
    }else{//SetupData.TpmHWPresent == 0,first power on
        SetupData.TpmHWPresent = TpmOnBoard;
        Status = pRS->SetVariable( L"Setup",&gSetupGuid, SetupVarAttr, VariableSize, &SetupData);//M930N_CN_20190121_IG_TPMSwitch_EIP452088
        LEM_DEBUG (( DEBUG_VERBOSE , "  first power on, SetVariable Setup %r \n", Status )) ;
		//EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security >>++
        BoardId = SetupData.OemBoardID;
        if ( (TpmOnBoard == 2) && ((BoardId == 0) || (BoardId == 1)) ){
            TPMResetFlag = TRUE; 
            SaveSetupFlag = TRUE;
            SetupData.TpmHWPresent = 3;
            SetupData.TpmEnable = 1;
            SetupData.TpmOperation = 0;  
            SetupData.TPMPPRequestForClear = !NO_PPI_CLEAR_DEFAULT;
                        
            Status = fTPMSwitchTodTPM();
        }else if ( (TpmOnBoard == 3) && ((BoardId == 2) || (BoardId == 4)) ){		
            TPMResetFlag = TRUE; 
            SaveSetupFlag = TRUE;
            SetupData.TpmHWPresent = 2;
            SetupData.TpmEnable = 1;
            SetupData.TpmOperation = 0;  
            SetupData.TPMPPRequestForClear = !NO_PPI_CLEAR_DEFAULT;
                        
            Status = dTPMSwitchTofTPM();
        }
		//EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security <<++
    }
 
    VarSize = sizeof(TPMDefaultSettingStruct);
    Status = pRS->GetVariable (
                    L"TpmDefaultSetting",
                    &gLenovoGlobalVariableGuid,
                    &VarAttribute,
                    &VarSize,
                    &TPMDefaultSetting
                    );
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable TpmDefaultSetting %r \n",Status )) ;
    if(Status == EFI_NOT_FOUND){
        TPMDefaultSetting.DefaultTpmHWPresent = TpmOnBoard;
        TPMDefaultSetting.KillTPMFlag = KillTPMFlag;
        Status = pRS->SetVariable (
                            L"TpmDefaultSetting",
                            &gLenovoGlobalVariableGuid,
                            EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                            VarSize,
                            &TPMDefaultSetting);
        if(EFI_ERROR(Status)) return;
    }else if((!EFI_ERROR(Status))&&((TPMDefaultSetting.DefaultTpmHWPresent != TpmOnBoard) || (TPMDefaultSetting.KillTPMFlag != KillTPMFlag))){
                TPMDefaultSetting.DefaultTpmHWPresent = TpmOnBoard;
                TPMDefaultSetting.KillTPMFlag = KillTPMFlag;
                Status = pRS->SetVariable (
                                    L"TpmDefaultSetting",
                                    &gLenovoGlobalVariableGuid,
                                    VarAttribute,
                                    VarSize,
                                    &TPMDefaultSetting);
                LEM_DEBUG (( DEBUG_VERBOSE , "  Update Variable TpmDefaultSetting %r \n",Status )) ;
                if(EFI_ERROR(Status)) return;       
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "  DefaultTpmHWPresent %x,KillTPMFlag %x \n",TPMDefaultSetting.DefaultTpmHWPresent, TPMDefaultSetting.KillTPMFlag )) ;

    if(TPMResetFlag || SaveSetupFlag){
        Status = pRS->SetVariable( L"Setup",&gSetupGuid, SetupVarAttr, VariableSize, &SetupData);//M930N_CN_20190121_IG_TPMSwitch_EIP452088
        LEM_DEBUG (( DEBUG_VERBOSE , "  SetVariable Setup %r, TpmSupport %x \n", Status, SetupData.TpmSupport )) ;
        if(EFI_ERROR(Status)) return;
    }
    
    if(TPMResetFlag)
    {
        VariableSize = sizeof(SETUP_DATA);
        Status=pRS->GetVariable(L"Setup", &gSetupGuid, &SetupVarAttr, &VariableSize, &SetupData);//M930N_CN_20190121_IG_TPMSwitch_EIP452088
        LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable Setup %r, TpmSupport %x \n", Status, SetupData.TpmSupport )) ;
        
        LEM_DEBUG (( DEBUG_VERBOSE , "  ResetSystem EfiResetCold \n" )) ;
        pRS->ResetSystem( EfiResetCold, 0, 0, NULL );
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] CheckTPMHwPresentHook end \n" )) ;
    return;
}
//---------------------------------------------------------------------------
//
// Name:  CheckTPMHwPresentEntry
//
// Description: Entry
//
// Input:       None
//
// Output:      EFI_STATUS
//
//---------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS CheckTPMHwPresentEntry(
    IN EFI_HANDLE          ImageHandle,
    IN EFI_SYSTEM_TABLE    *SystemTable
)
{
    EFI_STATUS      Status = EFI_SUCCESS;   
    EFI_EVENT       Event;
    EFI_BOOT_MODE   BootMode;
    
    InitAmiLib(ImageHandle,SystemTable);
    
    BootMode = GetBootMode();
    
    if(BootMode == BOOT_IN_RECOVERY_MODE || BootMode == BOOT_ON_FLASH_UPDATE) return Status;

    //
    // Register End of DXE event 
    //
    Status = pBS->CreateEventEx (
                    EFI_EVENT_NOTIFY_SIGNAL,
                    EFI_TPL_CALLBACK,
                    CheckTPMHwPresentHook,
                    NULL,
                    &gEfiEndOfDxeEventGroupGuid,
                    &Event
                    );
   
    return Status;
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
