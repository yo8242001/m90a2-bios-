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
// $Header:\Universal\SetupCheckSum\SetupCheckSumPei.c   2013/8/26 15:22:46    DerekLun $
//
// $Revision: 1 $
//
// $Date:2013/8/26 15:22:52 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\SetupCheckSum\SetupCheckSumPei.c $
//
// 2. 2014/6/12 16:16:52  DerekLun
// [TAG]    LEM_D20140612_CAPSULE0162ERROR
// [Symptom]0162 error will show with command afudos /n /sp /capsule.
//
// 1. 2013/8/26 15:22:55	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SetupCheckSumPei.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include "token.h"
#include <AmiLib.h>
#include <AmiPeiLib.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Ppi\ReadOnlyVariable.h>
#include "Library\OEMEMLib.h"
#include <Ppi\LEMPostFlagPpi.h>
//LEM_D20140710_IG_BBRecoveryShow0162Error Start
#include <PEI.h>
//LEM_D20140710_IG_BBRecoveryShow0162Error End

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
    Procedure:   CalSetupCheckSumPeiEntry
    Description: The Entry Point of FFS, will calculate the setup checksum ,.
                 then record the error flag.
    
    @param IN EFI_FFS_FILE_HEADER       *FfsHeader,
    @param IN  EFI_PEI_SERVICES          **PeiServices
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CalSetupCheckSumPeiEntry(
  IN EFI_FFS_FILE_HEADER       *FfsHeader,
  IN EFI_PEI_SERVICES          **PeiServices
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    EFI_PEI_READ_ONLY_VARIABLE_PPI *ReadOnlyVariable = NULL;
    LEM_POST_FLAG_PPI  *LemPostFlagPpi = NULL;
    EFI_GUID            gEfiSetupGuid = SETUP_GUID;
    SETUP_DATA          SetupData;
    UINTN               VariableSize;
    UINT16              SetupChecksum = 0, LastCheckSum = 0;
    UINT8               SetupChecksumBad = 0xff;
//LEM_D20140710_IG_BBRecoveryShow0162Error Start
    EFI_BOOT_MODE       BootMode;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo POST Error][0162] CalSetupCheckSumPeiEntry \n" )) ;
    
    // If we already in recovery mode, just return
    Status = (*PeiServices)->GetBootMode(PeiServices, &BootMode);
    if(!EFI_ERROR(Status)){
        LEM_DEBUG (( DEBUG_VERBOSE , "  BootMode %x \n" ,BootMode )) ;
        if(BootMode == BOOT_IN_RECOVERY_MODE) return Status;
    }
//LEM_D20140710_IG_BBRecoveryShow0162Error End
    
    Status = (*PeiServices)->LocatePpi(
                 PeiServices,
                 &gEfiPeiReadOnlyVariablePpiGuid,
                 0,
                 NULL,
                 &ReadOnlyVariable
                );
    if(EFI_ERROR(Status)) return Status;
    
    VariableSize = sizeof(SETUP_DATA);
    Status = ReadOnlyVariable->PeiGetVariable( PeiServices, L"Setup",
                 &gEfiSetupGuid,
                 NULL,
                 &VariableSize,
                 &SetupData
             );
    if(EFI_ERROR(Status)) return Status;
    
    SetupChecksum = CalculateChecksumWord(&SetupData,VariableSize);
    
    VariableSize = sizeof(UINT16);
    Status = ReadOnlyVariable->PeiGetVariable( PeiServices, LemSetupCheckSum,
                 &gLenovoGlobalVariableGuid,
                 NULL,
                 &VariableSize,
                 &LastCheckSum
             );
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable LastCheckSum %r SetupChecksum %x, LastCheckSum %x \n",Status, SetupChecksum, LastCheckSum )) ;
    
    //if not found ,then it indicate this is 1st powern on after flash n, we need record the error.
    //show erro condition : 1, last checksum not found 2, checksum is not match.
//[Add]LEM_D20140612_CAPSULE0162ERROR Start    
    if(EFI_ERROR(Status)) return Status;
    
    if((SetupChecksum != LastCheckSum))
    {
//[Add]LEM_D20140612_CAPSULE0162ERROR End
        Status = (*PeiServices)->LocatePpi(
                 PeiServices,
                 &gEfiLemPostFlagPpiGuid,
                 0,
                 NULL,
                 &LemPostFlagPpi
                );
        if(EFI_ERROR(Status)) return Status;
        
        SetupChecksumBad = 0x55;
        POST_FLAG_WRITE_MARCO(LemPostFlagPpi, SetupChecksumBad, sizeof(UINT8), &SetupChecksumBad);
    }
    
    return Status;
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
