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
// $Header:\Universal\SetupCheckSum\SetupCheckSumHook.c   2013/10/30 16:23:49  DerekLun $
//
// $Revision: 1 $
//
// $Date: 2013/10/30 16:24:04 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\SetupCheckSum\SetupCheckSumHook.c $
//
// 1. 2013/10/30 16:24:17	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SetupCheckSumHook.c
//
// Description: 
//		This file will be called by setvaraible, and udpate "setup" var checksum.
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include "token.h"
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <SetupCheckSumHook.h>
#include <GenericVar.h>
#include <Library\OEMEMLib.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
//extern NVRAM_MAILBOX NvRamMailboxBuffer;
extern BOOLEAN IsNvramRuntime();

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
    Procedure:   UpdateSetupChecksum
    Description: This Hook  will calculate the checksum of 'Setup' in bios phase.
    
    @param IN CHAR16 *VariableName,
    @param IN EFI_GUID *VendorGuid,
    @param IN UINT32 Attributes,
    @param IN UINTN DataSize,
    @param IN VOID *Data
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
UpdateSetupChecksum(
    IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid,
    IN UINT32 Attributes, IN UINTN DataSize, IN VOID *Data
){
    EFI_GUID    gEfiSetupGuid = SETUP_GUID;
    UINT16      SetupChecksum = 0;
    UINT32      VarAttribute;
    
    //Check the variable name,L"Setup".
    if(
//        (Wcscmp(VariableName,L"Setup")) ||
        (DataSize != sizeof(SETUP_DATA)) ||
        (MemCmp(VendorGuid,&gEfiSetupGuid,sizeof(EFI_GUID))) ||
        (!(Attributes & EFI_VARIABLE_NON_VOLATILE))
      ) {
        goto normal_run;
    }
    
    //Only cal variable L"Setup".
//    if(MAX_VAR_COUNT != 1) {
//        goto normal_run;
 //   }
    
    //Do not cal setup checksum in runtime!!!
    //- if(NvRamMailbox->SwitchToRuntime) {
    //if(NvRamMailboxBuffer.SwitchToRuntime){
    //    goto normal_run;
    //}
    
//    if(IsNvramRuntime() && !pSmst) goto normal_run;
    
    //Caculate the checksum
    SetupChecksum = CalculateChecksumWord(Data,DataSize);
    
    //Update last checksume
    VarAttribute = EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE;
    DxeSetVariable( LemSetupCheckSum, &gLenovoGlobalVariableGuid, VarAttribute, sizeof(UINT16), &SetupChecksum);
    
normal_run:
    return EFI_UNSUPPORTED; //DO NOT affect set L"Setup" variable!!!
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
