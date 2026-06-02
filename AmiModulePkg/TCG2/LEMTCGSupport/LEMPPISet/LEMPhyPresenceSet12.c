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
#include <Library/UefiLib.h>
#include <Library/BaseMemoryLib.h>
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
    UINT8           TPMPPRequestForProvisioning; 
    UINT8           TPMPPRequestForClear;
}OLDTPM12FLAG;  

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
SmmPhyPrese12Handler (
    IN CONST EFI_GUID     *Protocol,
    IN VOID               *Interface,
    IN EFI_HANDLE         Handle
)
{
/**
It is old interface and it is replaced by new interface.
EFI_STATUS SetPhysiecalpresence12( IN EFI_HANDLE         ImageHandle,
                                 IN EFI_SYSTEM_TABLE   *SystemTable)
**/
    EFI_GUID                                        gSetupGuid = SETUP_GUID;
    EFI_STATUS                                      Status = EFI_SUCCESS;    
    EFI_GUID                                        Oempolicyguid = AMI_BIOSPPI_FLAGS_MANAGEMENT_GUID;
    PERSISTENT_BIOS_TPM_FLAGS                       TpmNvflags;
    OLDTPM12FLAG                                    OldFlagData; 
    UINTN                                           VariableSize1 = sizeof(OLDTPM12FLAG);
    UINTN                                           VariableSize2 = sizeof(SETUP_DATA);
    UINT8                                           SetTPMNvFlag = 0,SetOldFlag = 0;
    UINT32                                          VarAttribute , PpiVarAttr ;
    UINTN                                           Size = sizeof(PERSISTENT_BIOS_TPM_FLAGS);
    EFI_SMM_VARIABLE_PROTOCOL                       *SmmVariable ;

#if USE_BIOSNVRAM_ONLY == 0
#error LENOVO Physical Presence Set 1.2 only support use NVRAM, please refer LEMPhyPresenceSet12.c file.
#endif

    Status = pSmst->SmmLocateProtocol (
                    &gEfiSmmVariableProtocolGuid ,
                    NULL ,
                    (VOID**)&SmmVariable
                );
    LEM_DEBUG (( DEBUG_VERBOSE , "SmmLocate SmmVariable %r\n" , Status )) ;
    if ( EFI_ERROR(Status) ) return Status ;

    Status = SmmVariable->SmmGetVariable ( L"INTERNALPERBIOSFLAGS" ,
                               &mAmiPpiInternalVarGuid , \
                               &PpiVarAttr , \
                               &Size, \
                               &TpmNvflags ) ;
    if(EFI_ERROR(Status)) return Status ;

    Status = SmmVariable->SmmGetVariable( L"Setup", &gSetupGuid, &VarAttribute, &VariableSize2, &SetupData );
    if(EFI_ERROR(Status)) return Status;

    Status = SmmVariable->SmmGetVariable(
                             L"OldTPM12FlagData",
                             &gLenovoGlobalVariableGuid,
                             NULL,
                             &VariableSize1,
                             &OldFlagData); 
    if(EFI_ERROR(Status)){
        OldFlagData.TPMPPRequestForProvisioning = 0xFF;
        OldFlagData.TPMPPRequestForClear = 0xFF;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "Setup TPMPPRequestForClear = %x\n" , SetupData.TPMPPRequestForClear )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "Setup TPMPPRequestForProvisioning = %x\n" , SetupData.TPMPPRequestForProvisioning )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "OldTPM20FlagData TPMPPRequestForClear = %x\n" , OldFlagData.TPMPPRequestForClear )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "OldTPM20FlagData TPMPPRequestForProvisioning = %x\n" , OldFlagData.TPMPPRequestForProvisioning )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "TpmNvflags NoPpiClear = %x\n" , TpmNvflags.NoPpiClear )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "TpmNvflags NoPpiProvision = %x\n" , TpmNvflags.NoPpiProvision )) ;
    if((OldFlagData.TPMPPRequestForProvisioning != SetupData.TPMPPRequestForProvisioning) || (OldFlagData.TPMPPRequestForClear != SetupData.TPMPPRequestForClear)){
        TpmNvflags.NoPpiProvision = !(SetupData.TPMPPRequestForProvisioning);
        TpmNvflags.NoPpiClear = !(SetupData.TPMPPRequestForClear);
        SetTPMNvFlag = 1;
        OldFlagData.TPMPPRequestForProvisioning = SetupData.TPMPPRequestForProvisioning;
        OldFlagData.TPMPPRequestForClear = SetupData.TPMPPRequestForClear;
        SetOldFlag = 1;
    }else{
        if(SetupData.TPMPPRequestForClear == TpmNvflags.NoPpiClear || TpmNvflags.NoPpiProvision == SetupData.TPMPPRequestForProvisioning){
            SetupData.TPMPPRequestForProvisioning  =   !(TpmNvflags.NoPpiProvision);
            SetupData.TPMPPRequestForClear         =   !(TpmNvflags.NoPpiClear);
            OldFlagData.TPMPPRequestForProvisioning = SetupData.TPMPPRequestForProvisioning;
            OldFlagData.TPMPPRequestForClear = SetupData.TPMPPRequestForClear;
            SetOldFlag = 1;

            SmmVariable->SmmSetVariable(
                                 L"Setup",                       
                                 &gSetupGuid,                    
                                 VarAttribute,
                                 VariableSize2,                  
                                 &SetupData );
        }
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "SetTPMNvFlag = %x\n" , SetTPMNvFlag )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "SetOldFlag = %x\n" , SetOldFlag )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "[After]Setup TPMPPRequestForClear = %x\n" , SetupData.TPMPPRequestForClear )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "[After]Setup TPMPPRequestForProvisioning = %x\n" , SetupData.TPMPPRequestForProvisioning )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "[After]OldTPM20FlagData TPMPPRequestForClear = %x\n" , OldFlagData.TPMPPRequestForClear )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "[After]OldTPM20FlagData TPMPPRequestForProvisioning = %x\n" , OldFlagData.TPMPPRequestForProvisioning )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "[After]TpmNvflags NoPpiClear = %x\n" , TpmNvflags.NoPpiClear )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "[After]TpmNvflags NoPpiProvision = %x\n" , TpmNvflags.NoPpiProvision )) ;
    
    if(SetOldFlag){
        Status = SmmVariable->SmmSetVariable(
                                L"OldTPM12FlagData",                 
                                &gLenovoGlobalVariableGuid,                     
                                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                VariableSize1,                  
                                &OldFlagData );
    }
    
    if(SetTPMNvFlag){
        Status = SmmVariable->SmmSetVariable ( L"INTERNALPERBIOSFLAGS" ,
                                &mAmiPpiInternalVarGuid ,
                                PpiVarAttr ,
                                sizeof (PERSISTENT_BIOS_TPM_FLAGS) ,
                                &TpmNvflags ) ;
    }
   
    return Status;
}

/**
  Entry for SMM, it will only run in SMM.

  @param[in] ImageHandle Pointer to the location in which the image is placed.
  @param[in] SystemTable Pointer to the location in which the system table is placed.

  @return EFI_STATUS when fail, it will return the function status directly.
**/
EFI_STATUS
PhyPre12EntrySmm (
    IN EFI_HANDLE         ImageHandle ,
    IN EFI_SYSTEM_TABLE   *SystemTable
)
{
    EFI_STATUS  Status ;
    VOID        *SmmReadyToBoot = NULL ;

    Status = pSmst->SmmRegisterProtocolNotify (
                                &gEdkiiSmmReadyToBootProtocolGuid ,
                                SmmPhyPrese12Handler ,
                                &SmmReadyToBoot
                                ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "Register Physical Presence 12 %r\n" , Status )) ;

    return Status ;
}

/**
  The entry point for the component.

  @param[in] ImageHandle Pointer to the location in which the image is placed.
  @param[in] SystemTable Pointer to the location in which the system table is placed.
**/
EFI_STATUS
EFIAPI
PhyPre12Entry (
    IN EFI_HANDLE         ImageHandle ,
    IN EFI_SYSTEM_TABLE   *SystemTable
)
{
    return InitSmmHandler ( ImageHandle , SystemTable ,
                PhyPre12EntrySmm , NULL ) ;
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
              
