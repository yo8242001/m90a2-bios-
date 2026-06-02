//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <Library\OEMEMLib.h>
#include <GenericVar.h>
#include <Library\LEMPOSTFlagLib.h>
#include <Protocol\RomHoleReplacementProtocol.h>
#include <OA2RomHoleData.h>
#include <Protocol\LEMComputraceProtocol.h>
#include <Library\LEMComputraceLib.h>
#include <Library\LEMBoardIdsLib.h>


#ifndef BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID
#define BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID \
    {0xdbc9fd21, 0xfad8, 0x45b0, 0x9e, 0x78, 0x27, 0x15, 0x88, 0x67, 0xcc, 0x93}
#endif

EFI_GUID gBdsAllDriversConnectedProtocolGuid = BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID;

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
    Computrace Permanently Removal

    @param EFI_EVENT Event
    @param VOID *Context
    
    @retval
    
**/
VOID
SyncSetupComputrace(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    SETUP_DATA              gSetupData;
    UINTN                   VariableSize = 0;
    EFI_GUID                gEfiSetupGuid = SETUP_GUID;
    ABT_SETUP_DATA          AbtSetupData;
    UINT32                  AbtSetupAtt = 0;
    UINTN                   AbtVariableSize = 0;
 //   extern BOOLEAN    gVariableChanged;
    LEM_DEBUG (( DEBUG_VERBOSE , "SyncSetupComputrace come\n")) ;
  //  LEM_ABT_DEBUG (( DEBUG_VERBOSE , "SyncSetupComputrace gVariableChanged =%x\n",gVariableChanged )) ;
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup",
                              &gEfiSetupGuid,
                              NULL,
                              &VariableSize,
                              &gSetupData);
    LEM_DEBUG (( DEBUG_VERBOSE , "SyncSetupComputrace get Setup : %r\n",Status)) ;
    
    AbtVariableSize = sizeof(ABT_SETUP_DATA);
    Status = pRS->GetVariable( L"AbtSetup",
                              &gAbtSetupGuid,
                              &AbtSetupAtt,
                              &AbtVariableSize,
                              &AbtSetupData);
    LEM_DEBUG (( DEBUG_VERBOSE , "SyncSetupComputrace get AbtSetup : %r\n",Status)) ;
    if(!EFI_ERROR(Status)){
        AbtSetupData.Option=gSetupData.ComputraceAction;
        LEM_DEBUG (( DEBUG_VERBOSE , "[CHL] SyncSetupComputrace set AbtSetupData.Option = %x \n",AbtSetupData.Option)) ;
        Status = pRS->SetVariable( L"AbtSetup",
                &gAbtSetupGuid,
                AbtSetupAtt,
                AbtVariableSize,
                &AbtSetupData);
        LEM_DEBUG (( DEBUG_VERBOSE , "SyncSetupComputrace set AbtSetup : %r\n",Status)) ;
    }
    
    return;
}

/**
    cpt Permanently Removal Entry Point

    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SyncSetupCptEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT32                  LEMBootMode = 0xFFFFFFFF;
    EFI_EVENT               Event;
    VOID                    *pRegistration;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] SyncSetupCptEntryPoint\n"));
    
    LEMBootMode = GetLEMBootMode();
    LEM_DEBUG (( DEBUG_INFO, "  LEMBootMode %x \n",LEMBootMode));
    if( (LEMBootMode == BOOT_ON_FLASH_UPDATE) ||
        (LEMBootMode == BOOT_IN_RECOVERY_MODE)
       ) return Status;
    
    //setup F10
    Status = pBS->CreateEvent(
                      EVT_NOTIFY_SIGNAL,
                      TPL_CALLBACK,
                      SyncSetupComputrace,
                      NULL,
                      &Event);
    if(!EFI_ERROR(Status))
    {
        Status = pBS->RegisterProtocolNotify(
                          &gLemTseSetupSaveAndResetEventGuid,
                          Event,
                          &pRegistration);
    }
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] RegisterProtocolNotify: %r\n",Status));
    /*
    Status = RegisterProtocolCallback(
            &gBdsAllDriversConnectedProtocolGuid,
            LEMBdsCptPermanentlyRemoval,
            NULL, &Event, &pRegistration
    );
    */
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
