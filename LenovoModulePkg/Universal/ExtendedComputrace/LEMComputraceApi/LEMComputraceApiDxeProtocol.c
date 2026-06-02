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
#include <Protocol\AssetIDProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include "LEMComputraceApi.h"
#include <Library\LEMComputraceLib.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
#define BDS_CONNECT_DRIVERS_PROTOCOL_GUID \
    { 0x3aa83745, 0x9454, 0x4f7a, { 0xa7, 0xc0, 0x90, 0xdb, 0xd0, 0x2f, 0xab, 0x8e } }

EFI_GUID BdsConnectDriversProtocolGuid = BDS_CONNECT_DRIVERS_PROTOCOL_GUID;

EFI_LENOVO_ASSETID_PROTOCOL *pLenovoAssetIDProtocol = NULL;
EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL  *pLenovoPasswordEncodeProtocol = NULL;
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
extern
VOID
OverrideCptFlashProtocol(
    IN EFI_EVENT Event,
    IN VOID *Context
);

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    LEM ComputraceApi Dxe Entry

    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMComputraceApiDxeEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  Handle = NULL;
    LEM_COMPUTRACE_PROTOCOL     *ComputraceProtocol = NULL;
    AMI_FLASH_PROTOCOL          *AmiFlashProtocol = NULL;
    EFI_EVENT                   Event;
    VOID                        *Registration;
    BOOLEAN                     IsCptPerDisInRomFlag = FALSE;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    LEM_DEBUG ((DEBUG_VERBOSE, "[LEM] LEMComputraceApiDxeEntry \n"));
    
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_COMPUTRACE_PROTOCOL), &ComputraceProtocol);
    if(EFI_ERROR(Status)) return Status;
    //init memory buffer
    pBS->SetMem(ComputraceProtocol, sizeof(LEM_COMPUTRACE_PROTOCOL), 0);
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(AMI_FLASH_PROTOCOL), &(ComputraceProtocol->FlashProtocol));
    if(EFI_ERROR(Status)) return Status;
    pBS->SetMem(ComputraceProtocol->FlashProtocol, sizeof(AMI_FLASH_PROTOCOL), 0);
    
    ComputraceProtocol->PermanentlyRemoval = CptPermanentlyRemovalDxe;
    ComputraceProtocol->IsCptPerDisInRom = IsCptPerDisInRom;
    ComputraceProtocol->CptSmmSwUnRegister = CptSmmSwUnRegisterDxe;
    ComputraceProtocol->GetVariableIsPerDis = CptGetVariableIsPerDis;
    ComputraceProtocol->SetVariableToPerDis = CptSetVariableToPerDis;
//    ComputraceProtocol->ChkMtpCmpDisable = CptChkMtpCmpDisable;
//    ComputraceProtocol->SetMtpCmpDisable = CptSetMtpCmpDisable;
    ComputraceProtocol->GetCptCurrentStatus = GetCptCurrentStatus;
    ComputraceProtocol->CptAutomaticDisabling = CptAutomaticDisablingDxe;
    
    //0: default
    //1 : Auto Permanently Disable Computrace.
    //    project can modify to TRUE by specific BoardId
    ComputraceProtocol->AutoPerDisCpt = 0;
    
    
    if(GetPerDisCptInRom()) ComputraceProtocol->AutoPerDisCpt = 1;
    
    //"LNV_PRODUCT_CONSUMER" = "1"
#if defined LNV_PRODUCT_TYPE && LNV_PRODUCT_TYPE == 1
    //consumer
    ComputraceProtocol->AutoPerDisCpt = 1;
    LEM_DEBUG ((DEBUG_VERBOSE, "  consumer set AutoPerDisCpt to 1 \n"));
#endif
    
    LEM_DEBUG(( DEBUG_INFO , "  AutoPerDisCpt = %x \n",ComputraceProtocol->AutoPerDisCpt));
    
    Status = pBS->InstallProtocolInterface (
                &Handle,
                &gLEMComputraceDxeProtocolGuid,
                EFI_NATIVE_INTERFACE,
                ComputraceProtocol
            );
    LEM_DEBUG(( DEBUG_INFO , "  InstallProtocolInterface gLEMComputraceDxeProtocolGuid = %r \n",Status));
    
    //in the sub-function, update PostFlag PerDisCptInRom, which used in cpt SwSmi register
    Status = ComputraceProtocol->IsCptPerDisInRom(ComputraceProtocol, &IsCptPerDisInRomFlag);
    
    CptRegisterProtocolNotify(BdsConnectDriversProtocolGuid);
    
    Status = pBS->LocateProtocol(&gAmiFlashProtocolGuid, NULL, (VOID **)&AmiFlashProtocol);
    if(!EFI_ERROR(Status)){
        OverrideCptFlashProtocol(NULL, NULL);
    }else{
        RegisterProtocolCallback(&gAmiFlashProtocolGuid, OverrideCptFlashProtocol, NULL, &Event, &Registration);
    }
    
    Status = pBS->LocateProtocol (&gAssetIDProtocolGuid, NULL, &pLenovoAssetIDProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE, "  locate gAssetIDProtocolGuid %r \n",Status));
    
    Status = pBS->LocateProtocol (&gEfiLenovoPasswordEncodeProtocolGuid, NULL, &pLenovoPasswordEncodeProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE, "  locate gEfiLenovoPasswordEncodeProtocolGuid %r \n",Status));
    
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
