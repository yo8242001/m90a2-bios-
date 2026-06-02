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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AMIVfr.h>
#include <GenericVar.h>
#include <Setup.h>
#include <SetupVariable.h>


//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------

/**
    This function set the SetupData depending on the input value.
  
    @param[in] Value8  The value should be input.
           origin  text :   IN UINT8  Value8,
                            IN BOOLEAN EnterSetup

    @retval EFI_STATUS      
**/
EFI_STATUS
LEMDeviceGuardTseLinkage(
  IN UINT8  Value8
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    CPU_SETUP                   *CpuSetupData = NULL;
    SA_SETUP                    *SaSetupData = NULL;
    UINTN                       CpuSetupVarSize = sizeof(CPU_SETUP);
    UINTN                       SaSetupVarSize = sizeof(SA_SETUP);
    
    
    //AllocatePool
    Status = pBS->AllocatePool(EfiBootServicesData, CpuSetupVarSize, &CpuSetupData);
    if(EFI_ERROR(Status)) goto Exit;
    
    Status = pBS->AllocatePool(EfiBootServicesData, SaSetupVarSize, &SaSetupData);
    if(EFI_ERROR(Status)) goto Exit;
    
    //Get
    Status = HiiLibGetBrowserData(&CpuSetupVarSize, CpuSetupData, &gCpuSetupVariableGuid, L"CpuSetup" );
    if(EFI_ERROR(Status)) goto Exit;
    
    Status = HiiLibGetBrowserData(&SaSetupVarSize, SaSetupData, &gSaSetupVariableGuid, L"SaSetup" );
    if(EFI_ERROR(Status)) goto Exit;
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    
    //CSM Support                 gray out
    //Intel VT-x, AMD-V           Enabled and gray out
    //Intel VT-d, AMD-Vi          Enabled and gray out
    
    switch(Value8){
    case 1/*Enabled*/:
        CpuSetupData->VT = 1;
        SaSetupData->EnableVtd = 1;
        break;
            
    case 0/*Disabled*/:
        break;
    
    default:
        break;
    }
    
    //Set
    Status = HiiLibSetBrowserData(CpuSetupVarSize, CpuSetupData, &gCpuSetupVariableGuid, L"CpuSetup");
    if(EFI_ERROR(Status)) goto Exit;
    
    Status = HiiLibSetBrowserData(SaSetupVarSize, SaSetupData, &gSaSetupVariableGuid, L"SaSetup");
    if(EFI_ERROR(Status)) goto Exit;
    
    //FreePool
    if(CpuSetupData)
        pBS->FreePool(CpuSetupData);
    
    if(SaSetupData)
        pBS->FreePool(SaSetupData);
    
Exit:
    return EFI_UNSUPPORTED; //DO NOT MODIFY !!!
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
//**                     (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                               All Rights Reserved                           **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                            Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
