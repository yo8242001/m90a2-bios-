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
// $Header:\LenovoPkg\Universal\uefiDMBM\EDUDxe.c   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\uefiDMBM\EDUDxe.c $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: EDUDxe.c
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
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Library\LEMNvramLib.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Protocol\VariableWrite.h>
#include "uefiDMBM.h"
#include "EDUDxe.h"
//#include "Library\SbCspLib.h"
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_GUID gEfiSetupGuid = SETUP_GUID;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:  GetSetEDUCsmCtrl
    Description:  if EDUCsmCtrl is not exist or ResetEDUCsmCtrl is true, 
                  init EDUCsmCtrl value.
                  if EDUCsmCtrl exist and equal 1,disable some BIOS setup items
        
    @param[in]BOOLEAN  ResetEDUCsmCtrl
    
    @retval EFI_STATUS
    
**/
#if defined CSM_SUPPORT && (CSM_SUPPORT==1)
EFI_STATUS GetSetEDUCsmCtrl(
    IN BOOLEAN  ResetEDUCsmCtrl
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    SETUP_DATA  gSetupData;
    UINT8       EDUCSMCtrl = 0;
    //UINT8       CsmLaunchPolicy = 0;
    UINTN       VariableSize;
    UINT32      SetupAttr = 0;
    //UINT8       CsmItemGrayOut;
    EFI_GUID    guidHobList = HOB_LIST_GUID;
    EFI_GUID    AmiNvramHobGuid = NVRAM_HOB_GUID;
    NVRAM_HOB   *NvramHob = (NVRAM_HOB*)GetEfiConfigurationTable(pST,&guidHobList);

    if (!NvramHob) return EFI_NOT_FOUND;
    
    if (EFI_ERROR(FindNextHobByGuid((EFI_GUID*)&AmiNvramHobGuid, &NvramHob)))
        return EFI_NOT_FOUND;

    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(
            L"Setup",
            &gEfiSetupGuid,
            &SetupAttr,
            &VariableSize,
            &gSetupData
            );
    if(EFI_ERROR(Status))    return    Status;

    //check if EDUCSMCtrl variable is present 
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable(
            L"EDUCSMCtrl",
            &gLenovoDmVariableGuid,
            NULL,
            &VariableSize,
            &EDUCSMCtrl
            );

    //if EDUCsmCtrl is not exist or ResetEDUCsmCtrl is true
    if(EFI_ERROR(Status) || ResetEDUCsmCtrl){
        EDUCSMCtrl = 0;
        VariableSize = sizeof(UINT8);
        Status = pRS->SetVariable(
                        L"EDUCSMCtrl",
                        &gLenovoDmVariableGuid,
                        EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                        VariableSize,
                        &EDUCSMCtrl);
        return    Status;
    } 
    
    //disable some BIOS setup items ,if EDUCSMCtrl == 1
    if(EDUCSMCtrl == 1){
        //todo
//EIP576580 [USI][Lenovo-AIO][M90a2] Windows Modern Standby Item default not link Board ID >>*
		gSetupData.EnableDptf 		= 0;
		gSetupData.LowPowerS0Idle 	= 0;

		VariableSize = sizeof(SETUP_DATA);
        Status = pRS->SetVariable(
                        L"Setup",
                        &gEfiSetupGuid,
                        SetupAttr,
                        VariableSize,
                        &gSetupData);
//EIP576580 [USI][Lenovo-AIO][M90a2] Windows Modern Standby Item default not link Board ID <<*
        return Status;
    }
    
    return Status;
}
#endif
 
/**
    Procedure:  UpdateEDUCsmCtrl
    Description:  
        
    @param[in]BOOLEAN  ResetEDUCsmCtrl
    
    @retval VOID
    
**/
VOID UpdateEDUCsmCtrl(IN EFI_EVENT Event, IN VOID *Context)
{
#if defined CSM_SUPPORT && (CSM_SUPPORT==1)    
    EFI_STATUS  Status = EFI_SUCCESS;
    BOOLEAN  ResetEDUCsmCtrl = FALSE;
    UINTN    VariableSize = sizeof(UINT8);
    UINT8    EDUSetupFlag = LRS_EDU_NO_SETUPMODE;

    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable(
            L"EDUSetup",
            &gLenovoDmVariableGuid,
            NULL,
            &VariableSize,
            &EDUSetupFlag
            );
//    if( EFI_ERROR(Status) || EDUSetupFlag == LRS_EDU_NO_SETUPMODE ) ResetEDUCsmCtrl = TRUE;

    GetSetEDUCsmCtrl(ResetEDUCsmCtrl);

    if(Event) pBS->CloseEvent(Event);
#endif    
}

/**
    Procedure:  EDUDxeEntry
    Description:  This routine will verify the flag which set by Application or
                   hotkey pressed by user during POST to decide if need to boot from
                   Lenovo recovery system on ReadyToBoot Event
                   
    @param[in]EFI_HANDLE       ImageHandle,
    @param[in]EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS EDUDxeEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
#if defined CSM_SUPPORT && (CSM_SUPPORT==1)
    EFI_EVENT    Event=NULL;
    VOID         *Reg = NULL;
    EFI_GUID     gVariableWriteProtocolGuid = EFI_VARIABLE_WRITE_ARCH_PROTOCOL_GUID;
    VOID        *gEfiVariableWriteProtocol;//LEM_D20140327_ZJ_EDUCSMCtrlCan'tChangeWhenCsmChange
#endif
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
#if defined CSM_SUPPORT && (CSM_SUPPORT==1)
//LEM_D20140327_ZJ_EDUCSMCtrlCan'tChangeWhenCsmChange -Start
    Status = pBS->LocateProtocol (&gVariableWriteProtocolGuid, NULL, (VOID **)&gEfiVariableWriteProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] [EDUDxeEntry] LocateProtocol VariableWrite = %r \n",Status));
    if(!EFI_ERROR(Status)) UpdateEDUCsmCtrl(NULL, NULL);
//LEM_D20140327_ZJ_EDUCSMCtrlCan'tChangeWhenCsmChange -End
    else Status = RegisterProtocolCallback(&gVariableWriteProtocolGuid,UpdateEDUCsmCtrl,NULL,&Event,&Reg);
#endif
    
    return Status;    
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
