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
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\SetupItemLinkageProtocol.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_STATUS
CSMSupportLinkage(
  IN UINT8  Value8
);

EFI_STATUS
SecureBootLinkage(
  IN UINT8  Value8
);

EFI_STATUS
OSOptimizedDefaultsLinkage(
  IN UINT8  Value8
);

EFI_STATUS
DeviceGuardLinkage(
  IN UINT8  Value8
);

EFI_STATUS
CredentialGuardLinkage(
  IN UINT8  Value8
);

EFI_STATUS
ComputraceActionLinkage(
  IN UINT8  Value8
);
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
    SetupItemLinkageDxeEntry
        
    @param EFI_HANDLE       ImageHandle,
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SetupItemLinkageDxeEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  Handle = NULL;
    SETUP_ITEM_LINKAGE_PROTOCOL    *SetupItemLinkageProtocol = NULL;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(SETUP_ITEM_LINKAGE_PROTOCOL), &SetupItemLinkageProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    SetupItemLinkageProtocol->CSMSupportLinkage = CSMSupportLinkage;
    SetupItemLinkageProtocol->SecureBootLinkage = SecureBootLinkage;
    SetupItemLinkageProtocol->OSOptimizedDefaultsLinkage = OSOptimizedDefaultsLinkage;
    SetupItemLinkageProtocol->DeviceGuardLinkage = DeviceGuardLinkage;
    SetupItemLinkageProtocol->CredentialGuardLinkage = CredentialGuardLinkage;
    
    Status = pBS->InstallProtocolInterface (
                &Handle,
                &gSetupItemLinkageDxeProtocolGuid,
                EFI_NATIVE_INTERFACE,
                SetupItemLinkageProtocol
            );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] InstallProtocolInterface gSetupItemLinkageDxeProtocolGuid = %r \n",Status));
    
    return Status;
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
