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
// $Header:\LenovoPkg\Universal\AssetID\AssetIDOnRecovery\AssetIDOnRecoveryModeDxe.c   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\AssetID\AssetIDOnRecovery\AssetIDOnRecoveryModeDxe.c $
//
// 2. 2016/09/29 16:00:00 IvanHu $
//
// 1. 2012/12/4 11:00:11 lucifer $
//    Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: AssetIDOnRecoveryModeDxe.c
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
#include <AmiVfr.h>
#include <AssetIDLib.h>
#include <Protocol\AssetIDProtocol.h>
#include <Library\OEMEMLib.h>
#include <GenericVar.h>
#include <LEMCommonDef.h>
#include <SysMgmtPsw.h>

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
    Procedure:    RecoveryClearPAPPOP
    Description:   
        
    @param VOID
    
    @retval VOID
    
**/
VOID RecoveryClearPAPPOP()
{
    EFI_STATUS    Status;
    UINT16        CRC16Value = 0;
    UINTN         VariableSize = 0;
    AMITSESETUP   AMITSESetupVar;
    UINT32        Attributes = 0;
    ASSETID_SECURITY_BLOCK_STRUC    *Buffer = NULL;
    EFI_LENOVO_ASSETID_PROTOCOL     *pLenovoAssetIDProtocol = NULL;

    //locate protocols
    Status = pBS->LocateProtocol (&gAssetIDProtocolGuid, NULL, &pLenovoAssetIDProtocol);
    if(EFI_ERROR(Status)) return;
    
    //read block6
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(ASSETID_SECURITY_BLOCK_STRUC), &Buffer);
    if(EFI_ERROR(Status)) return;
    
    MemSet((UINT8 *)Buffer, sizeof(ASSETID_SECURITY_BLOCK_STRUC), 0); 

    Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, 0, sizeof(ASSETID_SECURITY_BLOCK_STRUC), (UINT8 *)Buffer);
    if(!EFI_ERROR(Status)) 
    {
        //clear pap&pop in assetID
        if ( SmpAllowPhyResetSuperPsw() )
            MemSet(Buffer->PAPHashData, ASSETID_PW_LENGTH, 0); 
        MemSet(Buffer->POPHashData, ASSETID_PW_LENGTH, 0); 
        MemSet(Buffer->SmpHashData, ASSETID_PW_LENGTH, 0); 
        
        //clear pap&pop in AMITSESetup variable
        VariableSize = sizeof(AMITSESETUP);
        Status = pRS->GetVariable(L"AMITSESetup",
                                  &gAmiTseSetupVarGuid,
                                  &Attributes,
                                  &VariableSize,
                                  &AMITSESetupVar);
        if(!EFI_ERROR(Status)) 
        {
            if ( SmpAllowPhyResetSuperPsw() )
                MemSet(AMITSESetupVar.AdminPassword, SETUP_PASSWORD_LENGTH * sizeof(UINT16), 0);
            MemSet(AMITSESetupVar.UserPassword,  SETUP_PASSWORD_LENGTH * sizeof(UINT16), 0);
            #if LEM_SMP_SUPPORT
            MemSet(AMITSESetupVar.SystemPassword,  SETUP_PASSWORD_LENGTH * sizeof(UINT16), 0);
            #endif
            
        } 
        else 
        {
            Attributes = EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_RUNTIME_ACCESS;     //L"AMITSESetup"
            MemSet((VOID *)&AMITSESetupVar, sizeof(AMITSESETUP), 0);
        }

        VariableSize = sizeof(AMITSESETUP);
        Status = pRS->SetVariable(L"AMITSESetup",
                                  &gAmiTseSetupVarGuid,
                                  Attributes,
                                  VariableSize,
                                  &AMITSESetupVar);

        LenovoCRC16((UINT8 *)Buffer, (UINT32)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC,Reserved), &CRC16Value);
        Buffer->CRC16 = CRC16Value;

        Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, 0, sizeof(ASSETID_SECURITY_BLOCK_STRUC), (UINT8 *)Buffer);
        
        // clear the flag
        RtcWriteLib(ASSETID_ON_RECOVERY_FLAG_REG, 0x00);
    }
    
    return;
}

/**
    Procedure:    AssetIDOnRecoveryModeClearPAPPOP
    Description:   
        
    @param VOID
    
    @retval VOID
    
**/
VOID AssetIDOnRecoveryModeClearPAPPOP()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    BOOLEAN                     RecoveryOnLastBoot = FALSE;
    VOID                        *gHobList = NULL;
    EFI_GUID                    RecoveryModeHobGuid = GUID_ASSETID_ON_RECOVERY_HOB;
    ASSETID_RECOVERYMODE_HOB    *RecoveryModeHob = NULL;
//LEM_D20160119_IH_EIP252099 >>>
    EFI_BOOT_MODE               BootMode;
    UINT8                       RecoveryFlag = 0;
    UINT32                      Attributes = 0;
    UINTN                       VariableSize = sizeof(UINT8);
//LEM_D20160119_IH_EIP252099 <<<
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[assetid] AssetIDOnRecoveryModeClearPAPPOP start \n"));
    
    gHobList = GetEfiConfigurationTable(pST, &gEfiHobListGuid);
    if(gHobList) 
    {
        // Find ASSETID_RECOVERYMODE_HOB gHobList
        RecoveryModeHob = (ASSETID_RECOVERYMODE_HOB*)gHobList;
        while(!EFI_ERROR(Status = FindNextHobByType(EFI_HOB_TYPE_GUID_EXTENSION, &RecoveryModeHob)))
        {
            if(guidcmp(&RecoveryModeHob->Header.Name, &RecoveryModeHobGuid) == 0) 
            {
                RecoveryOnLastBoot = RecoveryModeHob->RecoveryOnLastBoot;
                break;
            }
        }
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  Get From Hob RecoveryOnLastBoot = %x \n",RecoveryOnLastBoot));
    
//LEM_D20160119_IH_EIP252099 >>>
    BootMode = GetBootMode();
    LEM_DEBUG (( DEBUG_VERBOSE, "  BootMode = %x \n",BootMode));
    if(BootMode == BOOT_IN_RECOVERY_MODE)
    {
        Attributes = EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_RUNTIME_ACCESS; 
        RecoveryFlag = 1;
        Status = pRS->SetVariable(L"LenovoRecoveryFlag",
                                  &gAssetIdRecoveryGuid,
                                  Attributes,
                                  VariableSize,
                                  &RecoveryFlag);  
    }
    else
    { 
        Status = pRS->GetVariable(L"LenovoRecoveryFlag",
                                  &gAssetIdRecoveryGuid,
                                  &Attributes,
                                  &VariableSize,
                                  &RecoveryFlag);
        
        if(RecoveryFlag && (!EFI_ERROR(Status)))
        {
            RecoveryOnLastBoot = TRUE;
            //clear RecoveryFlag
            RecoveryFlag = 0;
            Status = pRS->SetVariable(L"LenovoRecoveryFlag",
                                      &gAssetIdRecoveryGuid,
                                      Attributes,
                                      VariableSize,
                                      &RecoveryFlag);   
        }
    }
//LEM_D20160119_IH_EIP252099 <<<
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  ClearPAPPOP RecoveryOnLastBoot = %x \n",RecoveryOnLastBoot));
    if(RecoveryOnLastBoot)
    {
        RecoveryClearPAPPOP();
    }
    
    return;
}

/**
    Procedure:    AssetIDOnRecoveryModeDxeEntry
    Description:  
        
    @param[in]EFI_HANDLE       ImageHandle,
    @param[in]EFI_SYSTEM_TABLE *SystemTable
    
    @retval VOID
    
**/
EFI_STATUS
AssetIDOnRecoveryModeDxeEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS        Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    AssetIDOnRecoveryModeClearPAPPOP();
    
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
