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
// $Header:\LEMBootMode\LEMBootModeFlagDxe.c  2014/11/14 11:00:11  $
//
// $Revision: 1 $
//
// $Date:2014/11/14 11:00:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LEMBootMode\LEMBootModeFlagDxe.c $
//
// 1. 2014/11/14 11:00:11 $
//   Initial Version.
 
/**
     Name: LEMBootModeFlagDxe.c
     
     Description: 
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <AmiHobs.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>

#include <LEMBootMode.h>
#include <Library/HobLib.h>
#include <Library\LEMPOSTFlagLib.h>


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
    UpdateLEMBootMode

    @param UINT32      *LEMBootMode

    @return void
*/ 
void
UpdateLEMBootMode(
    IN OUT UINT32      *LEMBootMode
)
{
    VOID                    *HobStart = NULL;
    EFI_HOB_UEFI_CAPSULE    *Hob = NULL;
    EFI_CAPSULE_HEADER      *Capsule = NULL;
    BOOLEAN                 ImageHobFound = FALSE;
    
    
    HobStart = GetHobList ();
    if (HobStart == NULL)
        return;
    
    do {
        Hob = (EFI_HOB_UEFI_CAPSULE *) GetNextHob (EFI_HOB_TYPE_UEFI_CAPSULE, HobStart);
        if(Hob != NULL) {
            ImageHobFound = TRUE;
            break;
        }
        HobStart = Hob;
    } while(HobStart != NULL);
    
    if(ImageHobFound == TRUE)
    {
        *LEMBootMode = BOOT_ON_FLASH_UPDATE;
        LEM_DEBUG ((DEBUG_VERBOSE, "  update LEMBootMode to BOOT_ON_FLASH_UPDATE \n"));
    }
    
    return;
}
 
/**
     Procedure:   LEMBootModeFlagDxeEntryPoint
     Description: Entry point for LEM Boot Mode Flag .
     
     @param IN EFI_HANDLE       ImageHandle,
     @param IN EFI_SYSTEM_TABLE *SystemTable
     
     @retval    
**/
EFI_STATUS
LEMBootModeFlagDxeEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT32      OrgLEMBootMode = 0xFFFFFFFF;
    UINTN       VarSize = sizeof(UINT32);
    UINT32      dLEMBootMode = 0xFFFFFFFF;
    EFI_HANDLE  Handle = NULL;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    LEM_DEBUG ((DEBUG_VERBOSE, "[LEM] LEMBootModeFlagDxeEntryPoint \n"));
    
    dLEMBootMode = GetLEMBootMode();
    LEM_DEBUG ((DEBUG_VERBOSE, "  dLEMBootMode = %x \n",dLEMBootMode));
    UpdateLEMBootMode(&dLEMBootMode);
    
    Status = pRS->GetVariable(LEMBootModeVarName,
            &gLenovoGlobalVariableGuid,
            NULL,
            &VarSize,
            &OrgLEMBootMode
           );
    if(!EFI_ERROR(Status)){
        //DEL
        pRS->SetVariable(LEMBootModeVarName, &gLenovoGlobalVariableGuid, VARATTRIBUTES_NV_BS_RS, 0, NULL);
    }
    
    if(dLEMBootMode != BOOT_ON_FLASH_UPDATE && dLEMBootMode != BOOT_IN_RECOVERY_MODE)
    {
        Status = pBS->InstallProtocolInterface (
                          &Handle, &gLEMNonCapsuleRecoveryBootmodeGuid, EFI_NATIVE_INTERFACE, NULL
                      );
        LEM_DEBUG ((DEBUG_VERBOSE, "  Install gLEMNoneCapsuleRecoveryBootmodeGuid %r \n",Status));
    }
    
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
