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
// $Header:\\Lenovo\OEMEM\ReqPapBeforePopUp\ReqPapBeforePopUp.c   2013/7/15 17:56:14    DerekLun $
//
// $Revision: 1.0 $
//
// $Date:2013/7/15 17:56:25  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\\Lenovo\OEMEM\ReqPapBeforePopUp\ReqPapBeforePopUp.c $
//
// 1. 2013/7/15 17:56:32	DerekLun
// 
/**
    Name: ReqPapBeforePopUp.c
    Description: 
 
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <Dxe.h>
#include <Token.h>
#include <Setup.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
VOID PapCheckSystemPassword( );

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
    Procedure:   CheckPapBeforePopupMenu
    
    When the setup items 'Require Administrator password before 
    F12 menu' was enabled , password need to be checked .
    This routine is the main process to check pap before popup menu.
    
    @param[in] NULL 
    
    @retval    EFI_SUCCESS Setup variable could be got successfully 
 
**/
EFI_STATUS 
CheckPapBeforePopupMenu()
{
    EFI_STATUS   Status;
    SETUP_DATA   SetupData;
    EFI_GUID     gSetupGuid  = SETUP_GUID;
    UINTN        VariableSize;
    UINT16       PcdLnvRequirePswAtReadyToBoot = 0; //EIP612571 +
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(
                L"Setup",
                &gSetupGuid,
                NULL,
                &VariableSize,
                &SetupData
                );

    
    //if(MemCmp( (VOID*)AMITSESetupVar.AdminPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) LnvPswInstalled |= LEM_ADMINISTRATOR_PASSWORD;
    
    if(EFI_ERROR(Status) || !SetupData.ReqPapBeforePopupMenu)   return  Status;
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] Require pap before Pop up Menu \n" ));
//EIP612571 [Lenovo][USI][M90a-2] Add "Issue Related to BIOS Password At Boot Device List" patch  >>+	
    PcdLnvRequirePswAtReadyToBoot |= BIT0 ;
    PcdSet16(LnvRequirePswAtReadyToBootEnterMebx, PcdLnvRequirePswAtReadyToBoot);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] PcdLnvRequirePswAtReadyToBoot = %x \n" , PcdLnvRequirePswAtReadyToBoot));
//EIP612571 [Lenovo][USI][M90a-2] Add "Issue Related to BIOS Password At Boot Device List" patch  <<+
	
    PapCheckSystemPassword();
//EIP612571 [Lenovo][USI][M90a-2] Add "Issue Related to BIOS Password At Boot Device List" patch  >>+
    PcdLnvRequirePswAtReadyToBoot = PcdGet16(LnvRequirePswAtReadyToBootEnterMebx);
    PcdLnvRequirePswAtReadyToBoot &= ~BIT0 ;
    PcdSet16(LnvRequirePswAtReadyToBootEnterMebx, PcdLnvRequirePswAtReadyToBoot);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] PcdLnvRequirePswAtReadyToBoot = %x \n" , PcdLnvRequirePswAtReadyToBoot));
//EIP612571 [Lenovo][USI][M90a-2] Add "Issue Related to BIOS Password At Boot Device List" patch  <<+
    return  Status;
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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************