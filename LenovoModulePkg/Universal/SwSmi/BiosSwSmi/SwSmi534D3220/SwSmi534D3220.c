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
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\Universal\SwSmi\BiosSwSmi\534D3220\SwSmi534D3220.c   2013/8/6 13:45:19  DerekLun $
//
// $Revision: 1 $
//
// $Date: 2013/8/6 13:45:31  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\SwSmi\BiosSwSmi\534D3220\SwSmi534D3220.c $
// 
// 1. 2013/8/6 13:45:40	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SwSmi534D3220.c
//
// Description: 
//		simple description of this file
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
#include <Protocol\FlashProtocol.h>
#include <OA2RomHoleData.h>
#include <Library\OEMEMLib.h>
#include <Protocol\LEMFlashUpdateSmmProtocol.h>
#include <Protocol\RomHoleReplacementProtocol.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <SwSmi534D3220Elinks.h>
//LEM_D201800516_CZ_CusPSWMode Start
#include <Setup.h>
//LEM_D201800516_CZ_CusPSWMode End

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
typedef EFI_STATUS (SWSMI_534D3220_SET_ROMHOLE_SET)(
  EFI_RUNTIME_SERVICES   *pRS,
  SYSTEM_MANUFACTURER_SETTING   OrgSystemManufacturerSetting,
  SYSTEM_MANUFACTURER_SETTING   ModSystemManufacturerSetting
);
extern SWSMI_534D3220_SET_ROMHOLE_SET SWSMI_534D3220_SET_ROMHOLE_SET_LIST EndOfSmi534D3220SetRomholeSetList;
SWSMI_534D3220_SET_ROMHOLE_SET* SwSmi534D3220SetRomholeSetElinkList[] =
    {SWSMI_534D3220_SET_ROMHOLE_SET_LIST NULL};


typedef EFI_STATUS (SWSMI_534D3220_AFTER_MTP_UPDATE_SS)(
  SYSTEM_MANUFACTURER_SETTING   CurSystemManufacturerSetting
);
extern SWSMI_534D3220_AFTER_MTP_UPDATE_SS SWSMI_534D3220_AFTER_MTP_UPDATE_SS_LIST EndOfSmi534D3220AfterMtpUpdateSSList;
SWSMI_534D3220_AFTER_MTP_UPDATE_SS* SwSmi534D3220AfterMtpUpdateSSList[] =
    {SWSMI_534D3220_AFTER_MTP_UPDATE_SS_LIST NULL};

#define SWAP_SYSMANUSETTING_HILOWORD   1    //1: function enable 
                                            //0: function disable

//LEM_D201800516_CZ_CusPSWMode Start

/**
    Procedure:   ClearCustomerPSWMode
    Description: Custom Password Mode_v0.31.xlsx
                    Special notice
                    2. Clearing MFG done require to reset the PAP mode to normal mode.
    
    @param EFI_RUNTIME_SERVICES    *pRS,
    @param SYSTEM_MANUFACTURER_SETTING     OrgSystemManufacturerSetting
    @param SYSTEM_MANUFACTURER_SETTING     ModSystemManufacturerSetting
    
    @retval void
                   
    
**/
EFI_STATUS
ClearCustomerPSWMode(
    EFI_RUNTIME_SERVICES    *pRS,
    SYSTEM_MANUFACTURER_SETTING     OrgSystemManufacturerSetting,
    SYSTEM_MANUFACTURER_SETTING     ModSystemManufacturerSetting
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    SETUP_DATA          gSetupData;
    EFI_GUID            gEfiSetupGuid = SETUP_GUID;
    UINTN               VariableSize = 0;
    UINT32              Attributes = 0;
    UINT8               original = OrgSystemManufacturerSetting.MFGDone;
    UINT8               modify  = ModSystemManufacturerSetting.MFGDone;
    LEM_PASSWORD_SMM_READ_PROTOCOL *LenovoPswSmmReadProtocol = NULL;
    
    
    if(original == 1 && modify == 0){ //Clear MFG
        VariableSize = sizeof(SETUP_DATA);
        Status = pRS->GetVariable(L"Setup",
                                  &gEfiSetupGuid,
                                  &Attributes,
                                  &VariableSize,
                                  &gSetupData);
        if(EFI_ERROR(Status)) return Status;
        
        gSetupData.CustomPasswordMode = 0; //Set to normal mode
        gSetupData.MaxPasswordRetry = 2; //Set to default value
        gSetupData.PasswordChangeTime = 1; //Set to default value
        Status = pRS->SetVariable(L"Setup",
                                  &gEfiSetupGuid,
                                  Attributes,
                                  VariableSize,
                                  &gSetupData);        
        
        Status = pSmst->SmmLocateProtocol (&gLemPasswordSmmStoreProtocolGuid, NULL, &LenovoPswSmmReadProtocol);
        if(!EFI_ERROR(Status)){
            LenovoPswSmmReadProtocol->PAPMaximumRetryCount = 3;
            LenovoPswSmmReadProtocol->PAPRetryCount = 0;
            LenovoPswSmmReadProtocol->POPMaximumRetryCount = 3;
            LenovoPswSmmReadProtocol->POPRetryCount = 3;
        }
    }
    
    return EFI_SUCCESS;
}
//LEM_D201800516_CZ_CusPSWMode End

/**
    Procedure:   SetRomholeSetElinkList
    Description: 
    
    @param SYSTEM_MANUFACTURER_SETTING   OrgSystemManufacturerSetting
    @param SYSTEM_MANUFACTURER_SETTING   SetSystemManufacturerSetting
    
    @retval EFI_STATUS
                   
    
**/
EFI_STATUS
SetRomholeSetElinkList(
  SYSTEM_MANUFACTURER_SETTING   OrgSystemManufacturerSetting,
  SYSTEM_MANUFACTURER_SETTING   ModSystemManufacturerSetting
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;   //do not modify this default value
    UINTN                       i;
    
    for(i=0; Status == EFI_SUCCESS && SwSmi534D3220SetRomholeSetElinkList[i]; i++)
        Status = SwSmi534D3220SetRomholeSetElinkList[i](pRS, OrgSystemManufacturerSetting, ModSystemManufacturerSetting);
    
    return Status;
}

/**
    Procedure:   AfterMtpUpdateSSList
    Description: 
    
    @param SYSTEM_MANUFACTURER_SETTING   CurrentSystemManufacturerSetting
    
    @retval EFI_STATUS
                   
    
**/
EFI_STATUS
AfterMtpUpdateSSList(
  SYSTEM_MANUFACTURER_SETTING   CurrentSystemManufacturerSetting
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;   //do not modify this default value
    UINTN                       i;
    
    
    for(i=0; SwSmi534D3220AfterMtpUpdateSSList[i]; i++)
        Status = SwSmi534D3220AfterMtpUpdateSSList[i]( CurrentSystemManufacturerSetting );
    
    return Status;
}


#if defined Computrace_Version && Computrace_Version == 2
/**
    Procedure:   SetCptAutoDisableFlag
    Description: This function will Set the computrace AutoDisable Flag.
**/
VOID SetCptAutoDisableFlag(){
    UINT8                       CptAutoDisableFlag;
    UINTN                       CptAutoDisableSize = sizeof(UINT8);
    EFI_GUID                    CptAutoDisableGuid = {0xc94e6e1f, 0xa523, 0x43a1, 0x9a, 0x91, 0xa6, 0x59, 0x3e, 0xe, 0x8, 0x42};
    EFI_STATUS                  Status;
    
    CptAutoDisableFlag=0x01;
    Status = pRS->SetVariable(L"CptAutoDisableFlag", 
                              &CptAutoDisableGuid, 
                              EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                              CptAutoDisableSize, 
                              &CptAutoDisableFlag);
    LEM_ABT_DEBUG (( DEBUG_VERBOSE, "[LEM] SetAutoDisableFlag Status %r \n",Status));
}
#endif
 
/**
    Procedure:   GetSetSysManuSettingSwSmiHandle
    Description: This function will handle the mtp .
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
    
    @retval EFI_STATUS
                   
    
**/
EFI_STATUS
GetSetSysManuSettingSwSmiHandle(
    IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      PreviousEBX, CurrentEBX, PreviousECX;
    SYSTEM_MANUFACTURER_SETTING     *SysManuSettingAddr = NULL;
    LE_SLP20_ROMHOLE_DATA       *RomHoleData_K0 = NULL;
    UINTN                       DateSize = 0;
    
#if defined Computrace_Version && Computrace_Version == 2
    UINT32                      OrgMFGDone=0;
    UINT32                      ModMFGDone=1;
    
#endif
    PreviousEBX = pOemSwSmiCpuState->RegEBX;
    PreviousECX = pOemSwSmiCpuState->RegECX;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] GetSetSysManuSettingSwSmiHandle Start \n"));
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] PreviousECX is = %x, PreviousEBX is = %x \n",PreviousECX, PreviousEBX));
    
    if(gRomHoleReplacementProtocol == NULL){
        Status = pSmst->SmmLocateProtocol(&gRomHoleReplacementSmmProtocolGuid, NULL, &gRomHoleReplacementProtocol);
        if(EFI_ERROR(Status)) goto Exit;
    }
    
    Status = gRomHoleReplacementProtocol->GetRomHoleReplacement(RomHoleReplaceMentOA2, &DateSize, &RomHoleData_K0);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] GetRomHoleReplacement = %r, DateSize = %x \n",Status, DateSize));
    if(EFI_ERROR(Status)) goto Exit;
    
    SysManuSettingAddr = (SYSTEM_MANUFACTURER_SETTING *)(&RomHoleData_K0->SysManuSettingWord);
#if defined Computrace_Version && Computrace_Version == 2
    OrgMFGDone=SysManuSettingAddr->MFGDone;
#endif
    switch (PreviousECX)
    {
        case 0: //get rom hole set
            CurrentEBX = *(UINT32 *)SysManuSettingAddr;
#if SWAP_SYSMANUSETTING_HILOWORD
            CurrentEBX = ((CurrentEBX >> 16) & 0x0000ffff) + ((CurrentEBX <<16) & 0xffff0000);
#endif
            pOemSwSmiCpuState->RegEBX = CurrentEBX;
            pOemSwSmiCpuState->RegEAX = 0;
            break;
            
        case 1: //set rom hole set
#if SWAP_SYSMANUSETTING_HILOWORD
            PreviousEBX = ((PreviousEBX >> 16) & 0x0000ffff) + ((PreviousEBX <<16) & 0xffff0000);
#endif
            Status = SetRomholeSetElinkList(*SysManuSettingAddr, *(SYSTEM_MANUFACTURER_SETTING *)(&PreviousEBX));
            if(!EFI_ERROR(Status))
            {
                *(UINT32 *)SysManuSettingAddr = (UINT32)PreviousEBX;
                Status = gRomHoleReplacementProtocol->SetRomHoleReplacement(RomHoleReplaceMentOA2, DateSize, RomHoleData_K0);
                if(!EFI_ERROR(Status))
                {
                    AfterMtpUpdateSSList( *SysManuSettingAddr );    //CurrentSystemManufacturerSetting
                }
            }
            
            pOemSwSmiCpuState->RegEAX = 0;
            break;
            
        default :
            pOemSwSmiCpuState->RegEAX |= 0x01;
            break;
    }
    
    if(RomHoleData_K0 != NULL) {
        pSmst->SmmFreePool(RomHoleData_K0);
        RomHoleData_K0 = NULL;
    }
    
Exit:
    if(EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= BIT30;   //BIT30 = 1 if SMI failed
#if defined Computrace_Version && Computrace_Version == 2
    ModMFGDone=SysManuSettingAddr->MFGDone;
    if((OrgMFGDone==1)&&(ModMFGDone==0)){
        SetCptAutoDisableFlag();
    }
#endif
    return Status;
}


/**
    Procedure:   InSmmFunction
    Description: Smm Function.
    
    @param[in] EFI_HANDLE       ImageHandle,
    @param[in] EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
                   
    
**/
EFI_STATUS 
InSmmFunction	(
  EFI_HANDLE 		     ImageHandle, 
  EFI_SYSTEM_TABLE  	*SystemTable
)
{
    EFI_STATUS                      Status;
    EFI_HANDLE                      Handle;
    EFI_OEM_SWSMI_DISPATCH_PROTOCOL *pOemSwSmiDispatchProtocol = NULL;
    EFI_OEM_SWSMI_DISPATCH_CONTEXT BiosSwSmiContext = { \
                                           GetSetSysManuSetting_SW_SMI_VALUE,
                                           OemSwSmiValueWidthDword ,
                                           GetSetSysManuSettingSwSmiHandle};
    
    InitAmiSmmLib( ImageHandle, SystemTable );
    
    Status = pSmst->SmmLocateProtocol(&gEfiOemSwSmiDispatchProtocolGuid, NULL, &pOemSwSmiDispatchProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    //register Swsmi
    Status = pOemSwSmiDispatchProtocol->Register(
            pOemSwSmiDispatchProtocol,
            &BiosSwSmiContext,
            &Handle
    );
    
    return Status;
}


/**
    Procedure:   BiosSwSmi534D3220EntryPoint
    Description: The Entry point of SW SMI 534D3220.
    
    @param[in] EFI_HANDLE       ImageHandle,
    @param[in] EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
                   
    
**/
EFI_STATUS BiosSwSmi534D3220EntryPoint(
	IN EFI_HANDLE				ImageHandle,
	IN EFI_SYSTEM_TABLE	*SystemTable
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
