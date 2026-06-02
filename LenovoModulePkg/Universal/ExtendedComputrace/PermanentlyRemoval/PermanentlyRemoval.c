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
ComputracePermanentlyRemoval(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_COMPUTRACE_PROTOCOL     *ComputraceProtocol = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] ComputracePermanentlyRemoval entry \n"));
    //already done
    if(GetPerDisCptInRom()) return;
    
    Status = pBS->LocateProtocol (&gLEMComputraceDxeProtocolGuid, NULL, &ComputraceProtocol);
    if(EFI_ERROR(Status)) return;
    
    //setup item not "Permanently Disabled", return
    if(!ComputraceProtocol->GetVariableIsPerDis(ComputraceProtocol)) return;
    
    Status = ComputraceProtocol->PermanentlyRemoval(ComputraceProtocol);
    LEM_DEBUG (( DEBUG_INFO, "[LEM] PermanentlyRemoval %r \n",Status));
    
//    Status = ComputraceProtocol->SetMtpCmpDisable(ComputraceProtocol);
//    LEM_DEBUG (( DEBUG_INFO, "[LEM] SetMtpCmpDisable %r \n",Status));
    
    return;
}

/**
     Bds CptPermanentlyRemoval

    @param EFI_EVENT Event
    @param VOID *Context
    
    @retval
    
**/
VOID LEMBdsCptPermanentlyRemoval(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    LEM_COMPUTRACE_PROTOCOL     *ComputraceProtocol = NULL;
    UINT8                   bIsAutoPerDisCpt = 0;
    UINT8                   bIsCptPerDisInRom = 0;
    UINT8                   bIsCptPerDisInSetup = 0;
//    UINT8                   bChkMtpCmpDisable = 0;  //SMS bit 10 set ?
    UINT8                   CurrentStatus = CPT_CURRENT_STATUS_NOT_ACTIVATED;
    
    UINT8                   IsCptFvAllFfinRom = 0; //EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. +
    
    if(Event) pBS->CloseEvent( Event );
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] LEMBdsCptPermanentlyRemoval \n"));
    
    Status = pBS->LocateProtocol (&gLEMComputraceDxeProtocolGuid, NULL, &ComputraceProtocol);
    if(EFI_ERROR(Status)) return;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  ComputraceProtocol->AutoPerDisCpt = %x \n",
            ComputraceProtocol->AutoPerDisCpt));
    
    //current status
    bIsCptPerDisInRom = GetPerDisCptInRom();
//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. >> ++       
    ComputraceProtocol->IsCptPerDisInRom(ComputraceProtocol, &IsCptFvAllFfinRom);
    LEM_DEBUG (( DEBUG_VERBOSE, "  IsCptFvAllFfinRom = %x \n",IsCptFvAllFfinRom));
//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. << ++   
    
    ComputraceProtocol->GetCptCurrentStatus(ComputraceProtocol, &CurrentStatus);
    LEM_DEBUG (( DEBUG_VERBOSE, "  CurrentStatus = %x \n",CurrentStatus));
    
//        bChkMtpCmpDisable = ComputraceProtocol->ChkMtpCmpDisable(ComputraceProtocol);
    bIsCptPerDisInSetup = ComputraceProtocol->GetVariableIsPerDis(ComputraceProtocol);
    
    if( ComputraceProtocol->AutoPerDisCpt )
    {
        bIsAutoPerDisCpt = 1;
    }
    LEM_DEBUG (( DEBUG_VERBOSE, "  ComputraceProtocol->AutoPerDisCpt %x, bIsAutoPerDisCpt %x \n",
            ComputraceProtocol->AutoPerDisCpt, bIsAutoPerDisCpt));
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  bIsCptPerDisInRom = %x, bIsCptPerDisInSetup = %x \n",
            bIsCptPerDisInRom, bIsCptPerDisInSetup));
    
    if(IsLenovoPrcBoardId())
    {
        LEM_DEBUG (( DEBUG_INFO, "[LEM] IsLenovoPrcBrdId \n"));
        bIsAutoPerDisCpt = 1;
    }
    
    if(bIsCptPerDisInRom || bIsCptPerDisInSetup || bIsAutoPerDisCpt)
    {
//            if( !bChkMtpCmpDisable )
//            {
//                Status = ComputraceProtocol->SetMtpCmpDisable(ComputraceProtocol);
//                LEM_DEBUG (( DEBUG_INFO, "  SetMtpCmpDisable %r \n",Status));
//            }
        
        if( !bIsCptPerDisInSetup )
        {
            Status = ComputraceProtocol->SetVariableToPerDis(ComputraceProtocol);
            LEM_DEBUG (( DEBUG_INFO, "  SetVariableToPerDis %r \n",Status));
        }
        
        if( !bIsCptPerDisInRom )
        {
            Status = ComputraceProtocol->PermanentlyRemoval(ComputraceProtocol);
            LEM_DEBUG (( DEBUG_INFO, "  PermanentlyRemoval %r \n",Status));
        }
 //EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. >> ++   
        //Fix the condition that the computrace FV may be restored accidentally.
        //The LEMPerDisCptInRomVar is set to 1 but the FV data is not FF in fact.
        if( bIsCptPerDisInRom && !IsCptFvAllFfinRom  )
        {
            SetPerDisCptInRom(0) ;
            Status = ComputraceProtocol->PermanentlyRemoval(ComputraceProtocol);
            LEM_DEBUG (( DEBUG_INFO, "  Do the removal when Variable clear but FV not %r \n",Status));
        }
 //EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. << ++   
        Status = ComputraceProtocol->CptSmmSwUnRegister(ComputraceProtocol);
        LEM_DEBUG (( DEBUG_INFO, "  CptSmmSwUnRegister %r \n",Status));
        
        //activated
        if(CurrentStatus == CPT_CURRENT_STATUS_ACTIVATED)
        {
            Status = ComputraceProtocol->CptAutomaticDisabling(ComputraceProtocol);
            LEM_DEBUG (( DEBUG_INFO, "  CptAutomaticDisabling %r \n",Status));
        }
    }
}

/**
    cpt Permanently Removal Entry Point

    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
PermanentlyRemovalEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT32                  LEMBootMode = 0xFFFFFFFF;
    EFI_EVENT               Event;
    VOID                    *pRegistration;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] PermanentlyRemovalEntryPoint \n"));
    
    LEMBootMode = GetLEMBootMode();
    LEM_DEBUG (( DEBUG_INFO, "  LEMBootMode %x \n",LEMBootMode));
    if( (LEMBootMode == BOOT_ON_FLASH_UPDATE) ||
        (LEMBootMode == BOOT_IN_RECOVERY_MODE)
       ) return Status;
    
    //setup F10
    //Status = pBS->CreateEvent(
    //                  EVT_NOTIFY_SIGNAL,
    //                  TPL_CALLBACK,
    //                  ComputracePermanentlyRemoval,
    //                  NULL,
    //                  &Event);
    //LEM_DEBUG (( DEBUG_VERBOSE, "  CreateEvent %r \n",Status));
    //if(!EFI_ERROR(Status))
    //{
    //    Status = pBS->RegisterProtocolNotify(
    //                      &gLemTseSetupSaveAndResetEventGuid,
    //                      Event,
    //                      &pRegistration);
    //    LEM_DEBUG (( DEBUG_VERBOSE, "  RegisterProtocolNotify %r \n",Status));
    //}
    
    Status = RegisterProtocolCallback(
            &gBdsAllDriversConnectedProtocolGuid,
            LEMBdsCptPermanentlyRemoval,
            NULL, &Event, &pRegistration
    );
    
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
