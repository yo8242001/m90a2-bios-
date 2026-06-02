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
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                                All Rights Reserved                       **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                             Phone: 86-10-58868888                        **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:Core\EM\TCG\LEMPPSet\LEMPPSet.c   2013/09/17 13:09:12 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/09/17  13:09:12$
//******************************************************************************
// Revision History
// ----------------
// 1. 2013/03/26        Cliff
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LEMPPSet.c
//
// Description: 
//              Set Physical Presence flag 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include "AmiTcg\TCGMisc.h"
#include "setup.h"
#include "EFI.h"
#include "Include\GenericVar.h"
#include <Protocol/SmmVariable.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <AmiDxeLib.h>
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_STATUS TcgSetVariableWithNewAttributes(
    IN CHAR16 *Name, IN EFI_GUID *Guid, IN UINT32 Attributes,
    IN UINTN DataSize, IN VOID *Data
);

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
typedef struct {
    UINT8           TPM2PPRequestForClear;
}OLDTPM20FLAG;  

///
/// Setting which save the configuration
///
GLOBAL_REMOVE_IF_UNREFERENCED   SETUP_DATA      SetupData ;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
  The handler will be invoke when signal ReadyToBoot event and it is used to
  synchronize NoPpi and NoProvision.

  The input is standard and not used currently.

  @return EFI_STATUS Return the status by call function directly.
**/
EFI_STATUS
EFIAPI
SmmPhyPrese20Handler (
    IN CONST EFI_GUID     *Protocol,
    IN VOID               *Interface,
    IN EFI_HANDLE         Handle
)
{
/**  
It is old interface and it is replaced by new interface.
EFI_STATUS SetPhysiecalpresence20( IN EFI_HANDLE         ImageHandle,
                                 IN EFI_SYSTEM_TABLE   *SystemTable)  
**/
    EFI_GUID                                        gSetupGuid = SETUP_GUID;
    EFI_STATUS                                      Status = EFI_SUCCESS;    
    OLDTPM20FLAG                                    OldFlagData; 
    UINTN                                           Size = sizeof(PERSISTENT_BIOS_TPM_FLAGS);
    UINTN                                           VariableSize1 = sizeof(OLDTPM20FLAG);
    UINTN                                           VariableSize2 = sizeof(SETUP_DATA);
    PERSISTENT_BIOS_TPM_FLAGS                       TpmNvflags;
    UINT8                                           SetTPMNvFlag = 0,SetOldFlag = 0;
    UINT32                                          VarAttribute;
    EFI_SMM_VARIABLE_PROTOCOL                       *SmmVariable ;

    Status = pSmst->SmmLocateProtocol (
                    &gEfiSmmVariableProtocolGuid ,
                    NULL ,
                    (VOID**)&SmmVariable
                );
    LEM_DEBUG (( DEBUG_VERBOSE , "SmmLocate SmmVariable %r\n" , Status )) ;
    if ( EFI_ERROR(Status) ) return Status ;

    Status = SmmVariable->SmmGetVariable( L"Setup", &gSetupGuid, &VarAttribute, &VariableSize2, &SetupData );
    if(EFI_ERROR(Status)) return Status;
    
    Status = SmmVariable->SmmGetVariable( L"TPMPERBIOSFLAGS", \
                               &FlagsStatusguid, \
                               NULL, \
                               &Size, \
                               &TpmNvflags ); 
    if(EFI_ERROR(Status)) return Status;

    Status = SmmVariable->SmmGetVariable(
                             L"OldTPM20FlagData",
                             &gLenovoGlobalVariableGuid,
                             NULL,
                             &VariableSize1,
                             &OldFlagData);
    if(EFI_ERROR(Status)){
        OldFlagData.TPM2PPRequestForClear = 0xFF;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "Setup TPMPPRequestForClear = %x\n" , SetupData.TPMPPRequestForClear )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "OldTPM20FlagData TPMPPRequestForClear = %x\n" , OldFlagData.TPM2PPRequestForClear )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "TpmNvflags NoPpiClear = %x\n" , TpmNvflags.NoPpiClear )) ;
    if((OldFlagData.TPM2PPRequestForClear != SetupData.TPM2PPRequestForClear)){
        TpmNvflags.NoPpiClear = !(SetupData.TPM2PPRequestForClear);
        SetTPMNvFlag = 1;     
        OldFlagData.TPM2PPRequestForClear = SetupData.TPM2PPRequestForClear;
        SetOldFlag = 1;
    }else{
        if(SetupData.TPM2PPRequestForClear == TpmNvflags.NoPpiClear){
            SetupData.TPM2PPRequestForClear = !(TpmNvflags.NoPpiClear);
            OldFlagData.TPM2PPRequestForClear = SetupData.TPM2PPRequestForClear;
            SetOldFlag = 1;

                Status = SmmVariable->SmmSetVariable(
                                 L"Setup",                       
                                 &gSetupGuid,                    
                                 VarAttribute,
                                 VariableSize2,                  
                                 &SetupData );
        }
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "SetTPMNvFlag = %x\n" , SetTPMNvFlag )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "SetOldFlag = %x\n" , SetOldFlag )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "[After]Setup TPM2PPRequestForClear = %x\n" , SetupData.TPM2PPRequestForClear )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "[After]OldTPM20FlagData TPM2PPRequestForClear = %x\n" , OldFlagData.TPM2PPRequestForClear )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "[After]TpmNvflags NoPpiClear = %x\n" , TpmNvflags.NoPpiClear )) ;
    if(SetOldFlag){
        Status = SmmVariable->SmmSetVariable(
                                L"OldTPM20FlagData",                 
                                &gLenovoGlobalVariableGuid,                     
                                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                VariableSize1,                  
                                &OldFlagData );
    }
    
    if(SetTPMNvFlag){
            Status = SmmVariable->SmmSetVariable(L"TPMPERBIOSFLAGS",
                                  &FlagsStatusguid,
                                  EFI_VARIABLE_NON_VOLATILE
                                  | EFI_VARIABLE_BOOTSERVICE_ACCESS |
                                  EFI_VARIABLE_RUNTIME_ACCESS,
                                  sizeof (PERSISTENT_BIOS_TPM_FLAGS),
                                  &TpmNvflags );
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "Set TPMPERBIOSFLAGS %r\n" , Status )) ;
   return Status;
}            

/**
  Entry for SMM, it will only run in SMM.

  @param[in] ImageHandle Pointer to the location in which the image is placed.
  @param[in] SystemTable Pointer to the location in which the system table is placed.

  @return EFI_STATUS when fail, it will return the function status directly.
**/
EFI_STATUS
PhyPre20EntrySmm (
    IN EFI_HANDLE         ImageHandle ,
    IN EFI_SYSTEM_TABLE   *SystemTable
)
{
    EFI_STATUS  Status ;
    VOID        *SmmReadyToBoot = NULL ;

    Status = pSmst->SmmRegisterProtocolNotify (
                                &gEdkiiSmmReadyToBootProtocolGuid ,
                                SmmPhyPrese20Handler ,
                                &SmmReadyToBoot
                                ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "Register Physical Presence 20 %r\n" , Status )) ;

    return Status ;
}

/**
  The entry point for the component.

  @param[in] ImageHandle Pointer to the location in which the image is placed.
  @param[in] SystemTable Pointer to the location in which the system table is placed.
**/
EFI_STATUS
EFIAPI
PhyPre20Entry (
    IN EFI_HANDLE         ImageHandle ,
    IN EFI_SYSTEM_TABLE   *SystemTable
)
{
    return InitSmmHandler ( ImageHandle , SystemTable ,
                PhyPre20EntrySmm , NULL ) ;
}
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                                All Rights Reserved                       **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                             Phone: 86-10-58868888                        **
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
              
