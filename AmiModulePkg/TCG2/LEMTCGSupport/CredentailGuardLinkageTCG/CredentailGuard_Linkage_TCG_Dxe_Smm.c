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
// $Header:\AmiModulePkg\TCG2\LEMTCGSupport\CredentailGuardLinkageTCG\CredentailGuard_Linkage_TCG_Dxe_Smm.c  2012/12/4 11:00:11  $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\AmiModulePkg\TCG2\LEMTCGSupport\CredentailGuardLinkageTCG\CredentailGuard_Linkage_TCG_Dxe_Smm.c $
//
// 1. 2015/08/06 11:00:11  $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: CredentailGuard_Linkage_TCG_Dxe_Smm.c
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

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
// Procedure:   CredentailGuard_Linkage_Dxe_Smm_TCGItems
//
// Description: 
//
// Input:       IN UINT8  Value8,
//              IN BOOLEAN EnterSetup
//
// Output:      void
//
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
CredentailGuard_Linkage_Dxe_Smm_TCGItems(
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
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] LinkageAllocatePool = %r \n" , Status )) ;
    if(EFI_ERROR(Status)) goto Exit;
    
    //Get
    Status = pRS->GetVariable (L"Setup", &SetupGuid, &SetupAttributes, &SetupVarSize, SetupData);
    if(EFI_ERROR(Status)) goto Exit;
    
    switch(Value8){
    case 1/*Enabled*/:
        if(SetupData->TpmHWPresent == 1){
            if(SetupData->TpmEnable == 0) SetupData->TpmEnable = 2;
        }else if(SetupData->TpmHWPresent == 2 || SetupData->TpmHWPresent == 3){
            if(SetupData->TpmSupport == 0) SetupData->TpmSupport = 1;
        }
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
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] LinkageFreePool = %r \n" , Status )) ;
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
