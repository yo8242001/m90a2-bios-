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
// $Header:\LenovoPkg\Universal\LEMDeviceGuard\Sample\LEMDeviceGuardSample.c  2017/07/01 11:00:11  $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMDeviceGuard\Sample\LEMDeviceGuardSample.c $
//
// 1. 2017/07/01 11:00:11  $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LEMDeviceGuardSample.c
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
#include <AMIVfr.h>
#include <GenericVar.h>
#include <Setup.h>


//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------
EFI_STATUS
LinkageAllocatePool(
  IN  UINTN                        Size,
  OUT VOID                         **Buffer
);

EFI_STATUS
LinkageFreePool(
  IN  VOID                         *Buffer
);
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
LEMDeviceGuardDxeSmmLinkage(
  IN UINT8  Value8
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    SETUP_DATA                  *SetupData = NULL;
    UINTN                       SetupVarSize= sizeof(SETUP_DATA);
    UINT32                      SetupAttributes;
    EFI_GUID                    SetupGuid = SETUP_GUID;
    
    
    //AllocatePool
    Status = LinkageAllocatePool(SetupVarSize, &SetupData);
    if(EFI_ERROR(Status)) goto Exit;
    
    //Get
    Status = pRS->GetVariable (L"Setup", &SetupGuid, &SetupAttributes, &SetupVarSize, SetupData);
    if(EFI_ERROR(Status)) goto Exit;
    
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    
    //CSM Support                 gray out
    //Intel VT-x, AMD-V           Enabled and gray out
    //Intel VT-d, AMD-Vi          Enabled and gray out
    
    //Just Sample code Base on SkyLake Project 1ASOHxx
    switch(Value8){
    case 1/*Enabled*/:
        //SetupData->VT = 1;
        //SetupData->EnableVtd = 1;
        SetupData->SVM_MODE = 1;
        break;
            
    case 0/*Disabled*/:
        break;
    
    default:
        break;
    }
    
    
    //Set
    Status = pRS->SetVariable (L"Setup", &SetupGuid, SetupAttributes, SetupVarSize, SetupData);
    if(EFI_ERROR(Status)) goto Exit;
    
    //FreePool
    if(SetupData){
        Status = LinkageFreePool(SetupData);
    }
    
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
