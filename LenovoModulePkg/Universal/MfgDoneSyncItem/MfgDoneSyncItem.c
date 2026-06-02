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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include "token.h"
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <SetupVariable.h>
#include <Protocol\PciIo.h>
#include <Protocol\PciRootBridgeIo.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <LEMBootMode.h>
#include <Include\OA2RomHoleData.h>
#include <Library\OEMEMLib.h>
#include <Protocol\RomHoleReplacementProtocol.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
#if defined WARM_RESET_FALG_EFISHELL_SUPPORT && WARM_RESET_FALG_EFISHELL_SUPPORT
VOID HookResetService(
    IN EFI_EVENT Event,
    IN VOID *Context
);
#endif
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
/*
#ifndef HECI_BUS
#define HECI_BUS                0
#endif

#ifndef HECI_DEV
#define HECI_DEV                22
#endif

#ifndef HECI_FUN
#define HECI_FUN                0x00
#endif

#ifndef MEI1_HFS
#define MEI1_HFS                0x40
#endif

#ifndef EFI_PCI_CFG_ADDRESS
#define EFI_PCI_CFG_ADDRESS(bus,dev,func,reg)   \
 ((UINT64) ( (((UINTN)bus) << 24)+(((UINTN)dev) << 16) + (((UINTN)func) << 8) + ((UINTN)reg)))& 0x00000000ffffffff
#endif

#pragma pack(push,1)
//define struct 
//according to \Intel\CannonLakePlatSamplePkg\Setup\MeSetup.h
//ME_INFO_SETUP_DATA
typedef struct {
  UINT8  MeFirmwareInfo;
  UINT32 MeMajor;
  UINT32 MeMinor;
  UINT32 MeHotFix;
  UINT32 MeBuildNo;
} ME_INFO_DATA;
#pragma pack(pop)
*/
/**
    check Me version by L"MeInfoSetup" variable if ALL Zero

    @param 
    
    @retval BOOLEAN
    
**/
/*
BOOLEAN
MeVersionAllZeros()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_GUID                    gMeInfoSetpuDataGuid = {0x78259433, 0x7b6d, 0x4db3, {0x9a, 0xe8, 0x36, 0xc4, 0xc2, 0xc3, 0xa1, 0x7d}};
    UINTN                       VarSize = 0;
    UINT8                       *MeInfoSetup;
    ME_INFO_DATA                *MeInfoData;
    
    
    Status = pRS->GetVariable(L"MeInfoSetup", &gMeInfoSetpuDataGuid, NULL, &VarSize, NULL);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] get MeInfoSetup = %r \n",Status));
    if(Status != EFI_BUFFER_TOO_SMALL) goto Exit;
    
    Status = pBS->AllocatePool(EfiBootServicesData, VarSize, &MeInfoSetup);
    if(EFI_ERROR(Status)) goto Exit;
    
    pBS->SetMem (MeInfoSetup, VarSize, 0);
    Status = pRS->GetVariable(L"MeInfoSetup", &gMeInfoSetpuDataGuid, NULL, &VarSize, MeInfoSetup);
    if(EFI_ERROR(Status)) goto Exit;
    
    MeInfoData = (ME_INFO_DATA *)MeInfoSetup;
    
    //If ME is disabled, ME version will shows invalid value 0.0.0.0
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] MeMajor %x, MeMinor %x, MeHotFix %x, MeBuildNo %x \n",
            MeInfoData->MeMajor, MeInfoData->MeMinor, MeInfoData->MeHotFix, MeInfoData->MeBuildNo));
    if((MeInfoData->MeMajor == 0) && (MeInfoData->MeMinor == 0) && (MeInfoData->MeHotFix == 0)&& (MeInfoData->MeBuildNo == 0))
        return TRUE;
    
Exit:
    return FALSE;       //return FALSE as default
}
*/
/**
    This function will check if Manufacture Mode.
    if it is, fpt /f bios.rom /bios should not be locked

    @param 
    
    @retval BOOLEAN
        TRUE: Manufacture; FALSE: end user
    
**/
BOOLEAN
InManufactureMode(
)
{
    EFI_STATUS              Status;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
    EFI_GUID                        gRomHoleReplacementProtocolGuid = ROMHOLE_REPLACEMENT_PROTOCOL_GUID;
//    EFI_PCI_ROOT_BRIDGE_IO_PROTOCOL *pPciRootBridgeIo = NULL;
//    UINT32                          DidVid = 0;
//    UINT32                          HFSTS1 = 0;
    
    
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(!EFI_ERROR(Status)){
        Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
        //MFGDone Set
        if(SysManuSetting.MFGDone == 1) return FALSE;
    }
/*
    Status = pBS->LocateProtocol(&gEfiPciRootBridgeIoProtocolGuid, NULL, &pPciRootBridgeIo);
    if(EFI_ERROR(Status)) return TRUE;
    
    Status = pPciRootBridgeIo->Pci.Read(pPciRootBridgeIo,
                        EfiPciIoWidthUint32,
                        EFI_PCI_CFG_ADDRESS(HECI_BUS, HECI_DEV, HECI_FUN, 0),
                        1,(VOID*)&DidVid);
    if(EFI_ERROR(Status)) return TRUE;
    //ME_DIS
    if(DidVid == 0xffffffff) return TRUE;
    if(MeVersionAllZeros()) return TRUE;    //Me Disabled
    
    Status = pPciRootBridgeIo->Pci.Read(pPciRootBridgeIo,
                        EfiPciIoWidthUint32,
                        EFI_PCI_CFG_ADDRESS(HECI_BUS, HECI_DEV, HECI_FUN, MEI1_HFS),
                        1,(VOID*)&HFSTS1);
    if(EFI_ERROR(Status)) return TRUE;
    //ME LOCK
    if(!(HFSTS1 & 0x10)) return FALSE;
*/
    return TRUE;
}

/**
    Entry Point

    @param EFI_HANDLE         ImageHandle,
    @param EFI_SYSTEM_TABLE   *SystemTable 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS MfgDoneSyncItem_EntryPoint(
  IN EFI_HANDLE         ImageHandle,
  IN EFI_SYSTEM_TABLE   *SystemTable 
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINTN                   VarSize = 0;
    PCH_SETUP               PchSetup = {0};
    UINT32                  Attributes = 0;
    UINT8                   LEMBiosLock = 0;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    UINT32                  LEMBootMode = 0xFFFFFFFF;
    UINT8                   MfgDoneFlag = 0;
    BOOLEAN                 ResetFlag = FALSE;
    
    InitAmiLib(ImageHandle, SystemTable);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] MfgDoneSyncItem_EntryPoint \n"));
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(!EFI_ERROR(Status) && PostFlagProtocol){
        POST_FLAG_READ_MARCO(PostFlagProtocol, LEMBootMode, sizeof(UINT32), &LEMBootMode);
        //if BOOT_ON_FLASH_UPDATE or BOOT_IN_RECOVERY_MODE NOW ,Do no any ResetSystem !!!
        if( LEMBootMode == BOOT_ON_FLASH_UPDATE || LEMBootMode == BOOT_IN_RECOVERY_MODE ) return EFI_SUCCESS;
    }

    VarSize = sizeof (PCH_SETUP);
    Status = pRS->GetVariable ( L"PchSetup",&gPchSetupVariableGuid,&Attributes,&VarSize,&PchSetup);
    if(!EFI_ERROR(Status)){
        
#if defined BIOS_LOCK_ENABLE
        LEMBiosLock = InManufactureMode() ? 0 : 1;
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]LEMBiosLock = %x ,PchBiosLock = %x\n",LEMBiosLock,PchSetup.PchBiosLock));
        if(LEMBiosLock != PchSetup.PchBiosLock){
            PchSetup.PchBiosLock = LEMBiosLock;
            ResetFlag = TRUE;
        }
#endif
        
#if defined L_Intel_Platform && L_Intel_Platform == 1
        MfgDoneFlag = InManufactureMode() ? 0 : 1;
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]FprrEnable = %x\n",PchSetup.FprrEnable));
        if(MfgDoneFlag != PchSetup.FprrEnable){
            PchSetup.FprrEnable = MfgDoneFlag;
            ResetFlag = TRUE;
        }
#endif
        
#if defined LnvBiosGuard_SUPPORT && LnvBiosGuard_SUPPORT ==1
        MfgDoneFlag = InManufactureMode() ? 0 : 1;
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]BiosGuard = %x\n",SetupData.BiosGuard));
        if(MfgDoneFlag != SetupData.BiosGuard){
            SetupData.BiosGuard = MfgDoneFlag;
            ResetFlag = TRUE;
        }
#endif
    }

    
    if(ResetFlag){
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]LEMBootMode = %x\n",LEMBootMode));
        
        Status = pRS->SetVariable(L"PchSetup", &gPchSetupVariableGuid, Attributes, sizeof(PCH_SETUP), &PchSetup);
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]Status = %r\n",Status));
        
        switch( LEMBootMode ){
            case BOOT_ON_S4_RESUME:
            case BOOT_ON_S5_RESUME:
                pRS->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);
                break;
                
            case BOOT_IN_WARMBOOT_MODE:
#if defined WARM_RESET_FALG_EFISHELL_SUPPORT && WARM_RESET_FALG_EFISHELL_SUPPORT
                HookResetService(NULL, NULL);
#endif
                pRS->ResetSystem(EfiResetWarm, EFI_SUCCESS, 0, NULL);
                break;
                
            default:
                pRS->ResetSystem(EfiResetWarm, EFI_SUCCESS, 0, NULL);
                break;
        }
        
        //ResetSystem required ,DeadLoop here
        EFI_DEADLOOP();
    }
    
    return EFI_SUCCESS;
}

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
