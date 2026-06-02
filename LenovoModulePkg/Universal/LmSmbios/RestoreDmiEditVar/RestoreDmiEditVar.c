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

//******************************************************************************
// $Header:\LenovoPkg\Universal\LmSmbios\RestoreDmiEditVar\RestoreDmiEditVar.c   2014/11/20 $
//
// $Revision: 1 $
//
// $Date:
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LmSmbios\RestoreDmiEditVar\RestoreDmiEditVar.c $
//
// 1. Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: RestoreDmiEditVar.c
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
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Flash.h>
#include <Library\OEMEMLib.h>
#include <GenericVar.h>
#include <Protocol/AmiSmbios.h>
#include <Library\LEMNvramLib.h>
#include <Library\LEMPOSTFlagLib.h>

#if defined OFBDWrapper_SUPPORT && OFBDWrapper_SUPPORT == 1
#include <AmiModulePkg\Ofbd\Ofbd.h>
#endif

#if (SMBIOS_DMIEDIT_DATA_LOC == 2) && (SMBIOS_PRESERVE_NVRAM == 1)

static AMI_NVRAM_CONTROL_PROTOCOL *NvramControl;
#define DefaultVariableSize     100

#pragma pack(1)
typedef struct {
    CHAR16      *BootVarName;
    EFI_GUID    Guid;
    UINT32      Attrib;
    UINTN       Size;
    UINT8       *Data;
    VOID        *NextData;
} SAVED_VAR;
#pragma pack()

static SAVED_VAR   *gRestoreVarList = NULL;
#endif


#if (SMBIOS_DMIEDIT_DATA_LOC == 2) && (SMBIOS_PRESERVE_NVRAM == 1)

/**
    Procedure:   PreserveVariables
    Description:  
        
    @param void                          
    
    @retval void
    
**/
static VOID PreserveVariables(VOID)
{
    UINTN               VarNameSize = 2, VariableSize, Result;
    CHAR16              *VarName = NULL, *OldVarName = NULL;
    UINT8               *VariableData, *pData;
    UINT32              VariableAttr;
    EFI_GUID            VarGuid;
    EFI_STATUS          Status;
    SAVED_VAR           *pLastVar = NULL;

    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] PreserveVariables \n" )) ;
    
    Status = pSmst->SmmAllocatePool (
        EfiRuntimeServicesData,
        VarNameSize, &VarName
    );

    if(EFI_ERROR(Status))
        return;
    
    // for some variable which no runtime attribute.
    NvramControl = GetSmstConfigurationTable(&AmiNvramControlProtocolGuid);
    if(NvramControl!=NULL)
        NvramControl->ShowBootTimeVariables(TRUE);
    
    // Get frist variable
    VarName[0] = 0;
    do{
        if(VarNameSize != 0)
            Status = pRS->GetNextVariableName (&VarNameSize,
                        VarName, &VarGuid);
        else
            Status = EFI_BUFFER_TOO_SMALL;

        if(Status == EFI_BUFFER_TOO_SMALL)
        {
            // If VarNameSize is 0, VarName is not existed.
            if(VarNameSize != 0)
            {
                // Keep the old variable name for next search
                OldVarName = VarName;
            }

            // Avoid dead loop
            VarNameSize = DefaultVariableSize;

            Status = pSmst->SmmAllocatePool (
                          EfiRuntimeServicesData,
                          VarNameSize, &VarName);

            if(EFI_ERROR(Status))
                goto _PreserveDmiEditVariablesExit;

            MemCpy(VarName, OldVarName, VarNameSize);

            continue;
        }
        else if(!EFI_ERROR(Status))
        {
            // Check gAmiSmbiosNvramGuid.
            Result = guidcmp(&gAmiSmbiosNvramGuid, &VarGuid);

            if (Result != 0)
            {
                // Make sure every time, it gets a buffer too small,
                // don't waste this buffer
                VarNameSize = DefaultVariableSize;
                continue;
            }

            VariableSize = 0;
            Status = pRS->GetVariable(VarName, &VarGuid,
                                      &VariableAttr, &VariableSize, NULL);

            if(Status != EFI_BUFFER_TOO_SMALL)
                continue;

            Status = pSmst->SmmAllocatePool (
                          EfiRuntimeServicesData,
                          VariableSize, &VariableData);

            if(EFI_ERROR(Status))
                continue;

            Status = pRS->GetVariable(VarName, &VarGuid, \
                            &VariableAttr, &VariableSize, \
                            VariableData);

            if(EFI_ERROR(Status))
            {
                pSmst->SmmFreePool(VariableData);
                continue;
            }
            
            // Store variable in Link list
            Status = pSmst->SmmAllocatePool (
                          EfiRuntimeServicesData,
                          sizeof(SAVED_VAR), &pData);

            if(EFI_ERROR(Status))
                continue;

            Status = pSmst->SmmAllocatePool (
                          EfiRuntimeServicesData,
                          VarNameSize, &OldVarName);

            if(EFI_ERROR(Status))
                continue;

            MemCpy(OldVarName, VarName, VarNameSize);
            // Free the bigger Varname
            pSmst->SmmFreePool(VarName);

            MemCpy(&((SAVED_VAR*)pData)->Guid, &VarGuid, sizeof(EFI_GUID));

            ((SAVED_VAR*)pData)->BootVarName = OldVarName;
            ((SAVED_VAR*)pData)->Attrib = VariableAttr;
            ((SAVED_VAR*)pData)->Size = VariableSize;
            ((SAVED_VAR*)pData)->Data = VariableData;
            ((SAVED_VAR*)pData)->NextData = NULL;

            // Init Variable List
            if (gRestoreVarList == NULL) {
                gRestoreVarList = (SAVED_VAR*)pData;
                pLastVar = NULL;
            }    
            if (pLastVar != NULL) pLastVar->NextData = (VOID*)pData;
            pLastVar = (SAVED_VAR*)pData;

            // Make sure every time, it gets a buffer too small,
            // make it allocate new buffer for name
            VarNameSize = 0;
        }
        else break;
    }while(Status != EFI_NOT_FOUND);
    
_PreserveDmiEditVariablesExit:
    if(NvramControl!=NULL)
        NvramControl->ShowBootTimeVariables(FALSE);
}

/**
    Procedure:   RestoreVariables
    Description:  
        
    @param void                          
    
    @retval void
    
**/
static VOID RestoreVariables (VOID)
{
    SAVED_VAR           *TempPoint;
    EFI_STATUS          Status;

    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] RestoreVariables \n" )) ;
    
    if(NvramControl!=NULL)
            NvramControl->ShowBootTimeVariables(TRUE);
    
    while (gRestoreVarList != NULL) {
    
        if (gRestoreVarList != NULL) {
            TempPoint = gRestoreVarList;
            gRestoreVarList = TempPoint->NextData;
        } else return;          // This condition should not happen.

        Status = pRS->SetVariable (  TempPoint->BootVarName,
                                     &TempPoint->Guid,
                                     TempPoint->Attrib,
                                     TempPoint->Size,
                                     TempPoint->Data );
        pSmst->SmmFreePool(TempPoint->BootVarName);
        pSmst->SmmFreePool(TempPoint->Data);
        pSmst->SmmFreePool(TempPoint);
    }
    
    if(NvramControl!=NULL)
            NvramControl->ShowBootTimeVariables(FALSE);
    
    gRestoreVarList = NULL; //init to NULL
}
#endif

//WFU_20150528_1 +
BOOLEAN CheckWFUFlag()
{
#if SUPPORT_ESRT
    EFI_STATUS   	Status;
    UINTN        	VariableSize = 0;
    UINT8        	WFUFlag =0;
//    SETUP_DATA   SetupData;
//    EFI_GUID     gSetupGuid  = SETUP_GUID;
	extern EFI_GUID gAmiGlobalVariableGuid;
                                              
            VariableSize = sizeof(UINT8);
            Status = pRS->GetVariable(L"WinFWUpdate",
                                &gAmiGlobalVariableGuid,
                                NULL,
                                &VariableSize,
                                &WFUFlag
                                );  
	if ((!EFI_ERROR(Status)) && (WFUFlag == 1)) return TRUE;
#endif
	return FALSE;
}

/**
    Procedure:   PreserveDmiEditVariables
    Description:  Preserve all variables that GUID is gAmiSmbiosNvramGuid.
        
    @param void                          
    
    @retval void
    
**/
VOID PreserveDmiEditVariables(VOID)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT32                  Command = 0;
    UINTN                   DataSize;
    UINT32                  LEMBootMode = 0;
    BOOLEAN                 NeedPreserveDmiEditVar = FALSE;
    
    
    LEMBootMode = GetLEMBootMode();
    LEM_DEBUG (( DEBUG_INFO , "[LEM] PreserveDmiEditVariables LEMBootMode %x \n",LEMBootMode )) ;
    
//WFU_20150528_1 +
// Need to keep dmi data when do Windows UEFI Firmware Update
    if(LEMBootMode == BOOT_ON_FLASH_UPDATE && CheckWFUFlag())
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] WFU PreserveVariables \n" )) ;
#if (SMBIOS_DMIEDIT_DATA_LOC == 2) && (SMBIOS_PRESERVE_NVRAM == 1)
	    PreserveVariables();
            return;
#endif
    }    
//WFU_20150528_1 -

    if(LEMBootMode == BOOT_IN_RECOVERY_MODE) NeedPreserveDmiEditVar = TRUE;
    if(LEMBootMode == BOOT_ON_FLASH_UPDATE){
        DataSize = sizeof(UINT32);
        Status = pRS->GetVariable ( LemAfudosCommandVarName,
                                &gLenovoGlobalVariableGuid,
                                NULL,
                                &DataSize,
                                &Command);
        LEM_DEBUG (( DEBUG_INFO , "[LEM] GetVar AfudosCommandFlag Command %x \n",Command)) ;
        if(EFI_ERROR(Status)) NeedPreserveDmiEditVar = FALSE;
        else{
#if defined OFBDWrapper_SUPPORT && OFBDWrapper_SUPPORT == 1
            //Afu tool /N && /R
            if((Command & OFBD_TC_CFG_N) && (Command & OFBD_TC_CFG_R)) NeedPreserveDmiEditVar = TRUE;
#endif
        }
    }
    
    if(NeedPreserveDmiEditVar){
#if (SMBIOS_DMIEDIT_DATA_LOC == 2) && (SMBIOS_PRESERVE_NVRAM == 1)
        PreserveVariables();
#endif
    }
    
    return;
}

/**
    Procedure:   RestoreDmiEditVariables
    Description:  Restore all variables that GUID is gAmiSmbiosNvramGuid.

    @param void                          
    
    @retval void
    
**/
VOID RestoreDmiEditVariables (VOID)
{
#if (SMBIOS_DMIEDIT_DATA_LOC == 2) && (SMBIOS_PRESERVE_NVRAM == 1)
    RestoreVariables();
#endif
    
    return;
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
