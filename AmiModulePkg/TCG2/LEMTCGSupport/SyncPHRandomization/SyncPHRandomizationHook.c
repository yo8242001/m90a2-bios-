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
// $Header:AmiModulePkg\TCG2\LEMTCGSupport\TPMHwPresent\TPMHwPresent.c  
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:AmiModulePkg\TCG2\LEMTCGSupport\TPMHwPresent\TPMHwPresent.c $
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: TpmHWPresent.c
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
#include <Setup.h>
#include <AMIVfr.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Library/BaseMemoryLib.h>
#include <GenericVar.h>
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//VOID STrace(CHAR8 *sFormat,...);
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
VOID SyncPHRandomizationSetupItemHook(){
    EFI_STATUS          Status = EFI_SUCCESS;
    UINTN               VarSize;
    UINT8               Temp = 0;
    SETUP_DATA          SetupData;
    UINT32              Attribute = 0;
    EFI_GUID            gSetupGuid = SETUP_GUID;
    
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable (
                L"TPMChangePHRandomization",
                &gLenovoGlobalVariableGuid,
                NULL,
                &VarSize,
                &Temp
                );
    if(EFI_ERROR(Status)) return;
    
    VarSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable (L"Setup",&gSetupGuid,&Attribute,&VarSize,&SetupData);
    if(EFI_ERROR(Status)) return;

    if(SetupData.PhRandomization == Temp){
        if(Temp == 0) SetupData.PhRandomization = 1;
        if(Temp == 1) SetupData.PhRandomization = 0;
        Status = pRS->SetVariable (L"Setup", &gSetupGuid,Attribute,VarSize,&SetupData);
        if(EFI_ERROR(Status)) return;
    }
    
    Status = pRS->SetVariable (
                    L"TPMChangePHRandomization",
                    &gLenovoGlobalVariableGuid,
                    0,
                    0,
                    NULL);

    return;
}
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
