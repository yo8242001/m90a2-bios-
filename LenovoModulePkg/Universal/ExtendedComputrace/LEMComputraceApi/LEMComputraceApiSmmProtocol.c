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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "LEMComputraceApi.h"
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
extern
EFI_STATUS
EFIAPI
OverrideCptFlashProtocol (
      IN CONST EFI_GUID  *Protocol,
      IN VOID            *Interface,
      IN EFI_HANDLE      Handle
);

extern
EFI_STATUS
EFIAPI
CptSmmCommunicationHandler(
  IN EFI_HANDLE DispatchHandle, IN CONST VOID *Context,
  IN OUT VOID *CommBuffer, IN OUT UINTN *CommBufferSize
);

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    InSmmFunction

    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
InSmmFunction(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  Handle = NULL;
    EFI_HANDLE                  CommunicationHandle = NULL;
    LEM_COMPUTRACE_PROTOCOL     *ComputraceProtocol = NULL;
    AMI_FLASH_PROTOCOL          *AmiFlashProtocol = NULL;
    VOID                        *Registration;
    UINT32                      BootMode = 0;
    
    
    InitAmiSmmLib( ImageHandle, SystemTable );
    
    LEM_DEBUG ((DEBUG_VERBOSE, "[LEM] LEMComputraceApiSmmEntry \n"));
    
    BootMode = GetLEMBootMode();
    if(BootMode == BOOT_ON_FLASH_UPDATE || BootMode == BOOT_IN_RECOVERY_MODE)
    {
        LEM_DEBUG ((DEBUG_VERBOSE, "  BootMode %x \n",BootMode));
        return Status;
    }
    
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, sizeof(LEM_COMPUTRACE_PROTOCOL), &ComputraceProtocol);
    if(EFI_ERROR(Status)) return Status;
    //init memory buffer
    MemSet(ComputraceProtocol, sizeof(LEM_COMPUTRACE_PROTOCOL), 0);
    
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, sizeof(AMI_FLASH_PROTOCOL), &(ComputraceProtocol->FlashProtocol));
    if(EFI_ERROR(Status)) return Status;
    MemSet(ComputraceProtocol->FlashProtocol, sizeof(AMI_FLASH_PROTOCOL), 0);
    
    ComputraceProtocol->PermanentlyRemoval = CptPermanentlyRemovalSmm;
    ComputraceProtocol->IsCptPerDisInRom = IsCptPerDisInRom;
    ComputraceProtocol->CptSmmSwUnRegister = CptSmmSwUnRegisterSmm;
    ComputraceProtocol->GetVariableIsPerDis = CptGetVariableIsPerDis;
    ComputraceProtocol->SetVariableToPerDis = CptSetVariableToPerDis;
//    ComputraceProtocol->ChkMtpCmpDisable = CptChkMtpCmpDisable;
//    ComputraceProtocol->SetMtpCmpDisable = CptSetMtpCmpDisable;
    ComputraceProtocol->GetCptCurrentStatus = GetCptCurrentStatus;
    ComputraceProtocol->CptAutomaticDisabling = CptAutomaticDisablingSmm;
    
    Status = pSmst->SmmInstallProtocolInterface (
                &Handle,
                &gLEMComputraceSmmProtocolGuid,
                EFI_NATIVE_INTERFACE,
                ComputraceProtocol
            );
    LEM_DEBUG(( DEBUG_INFO , "[LEM] InstallProtocolInterface gLEMComputraceSmmProtocolGuid = %r \n",Status));
    
    Status = pSmst->SmmLocateProtocol (&gAmiSmmFlashProtocolGuid, NULL, &AmiFlashProtocol);
    if (!EFI_ERROR(Status)) {
        OverrideCptFlashProtocol(NULL, NULL, NULL);
    } else {
        Status = pSmst->SmmRegisterProtocolNotify(
                            &gAmiSmmFlashProtocolGuid,
                            OverrideCptFlashProtocol,
                            &Registration);
        ASSERT_EFI_ERROR(Status);
    }
    
    Status = pSmst->SmiHandlerRegister(CptSmmCommunicationHandler, &gLEMComputraceSmmCommunicationGuid, &CommunicationHandle);
    
    return Status;
}

/**
    LEM ComputraceApi Smm Entry

    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMComputraceApiSmmEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    InitAmiLib(ImageHandle, SystemTable);
    
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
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
