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
//**********************************************************************
// $Header: $
//
// $Revision: $
//
// $Date: $
//**********************************************************************
// Revision History
// ----------------
// $Log: $
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:	EcSecureFlashSmm.c
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************
#include <Efi.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <Protocol\EcSecureFlashProtocol.h>


UINT8                       AuthoValue[EcAuthoValueSize];
 
/**
    Procedure:   EcSupportSecureFlash
    Description: Check Whether EC support Secure Flash

    @param  
    
    @retval  BOOLEAN 
    
**/
BOOLEAN
EcSupportSecureFlash(VOID)
{
//NEED OEM+ODM Porting!!!
//"OEM need to update them according to different platform."
    
    return TRUE;    //return TRUE for default!!!
}

/**
    Procedure:   EcSecureFlashDxeEntry
    Description: Entry Point for Lenovo Desktop EC Secure Flash

    @param  EFI_HANDLE          - ImageHandle
    @param  EFI_SYSTEM_TABLE*   - SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
EcSecureFlashDxeEntry (
  IN EFI_HANDLE             ImageHandle,
  IN EFI_SYSTEM_TABLE       *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT8                       AuthoValueFF[EcAuthoValueSize] = {0xFF};
    UINTN                       VariableSize;
    UINT8                       i = 0;
    EFI_GUID                    guidEcSecureAuthoValue = LENOVO_EC_SECURE_AUTHOVALUE_HOB_GUID;
    EFI_GUID                    gLenovoEcSecureFlashDxeProtocolGuid = LENOVO_EC_SECURE_FLASH_DXE_PROTOCOL_GUID;
    LENOVO_EC_SECURE_FLASH_PROTOCOL *LenovoEcSecureFlashDxeProtocol = NULL;
    EFI_HANDLE                  gEcSecureDxeHandle = NULL;
    EFI_GUID                    gHobListGuid = HOB_LIST_GUID;
    VOID                        *gHobList = NULL;
    EC_SECURE_AUTHOVALUE_HOB    *pEcSecureAuthoValueHob = NULL;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    if(!EcSupportSecureFlash()) return EFI_UNSUPPORTED;
    
    MemSet(AuthoValueFF, sizeof(AuthoValueFF), 0xFF);
    
    gHobList = GetEfiConfigurationTable(pST, &gHobListGuid);
    if (gHobList) {
        // Find ASSETID_RECOVERYMODE_HOB.
        pEcSecureAuthoValueHob = (EC_SECURE_AUTHOVALUE_HOB*)gHobList;
        while (!EFI_ERROR(Status = FindNextHobByType(EFI_HOB_TYPE_GUID_EXTENSION, &pEcSecureAuthoValueHob))) {
            if (guidcmp(&pEcSecureAuthoValueHob->Header.Name, &guidEcSecureAuthoValue)==0) {
                break;
            }
        }
    }
    if(EFI_ERROR(Status)) return Status;
    
    //Allocate pool for LENOVO_EC_SECURE_FLASH_PROTOCOL
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LENOVO_EC_SECURE_FLASH_PROTOCOL), &LenovoEcSecureFlashDxeProtocol);
    if(!EFI_ERROR(Status)){
        MemCpy(LenovoEcSecureFlashDxeProtocol->AuthoValue, pEcSecureAuthoValueHob->AuthoValue, sizeof(LenovoEcSecureFlashDxeProtocol->AuthoValue));
        
        Status = pBS->InstallProtocolInterface(
                &gEcSecureDxeHandle,
                &gLenovoEcSecureFlashDxeProtocolGuid,
                EFI_NATIVE_INTERFACE,
                LenovoEcSecureFlashDxeProtocol
            );
    }
    
    VariableSize = sizeof(pEcSecureAuthoValueHob->AuthoValue);
    if(MemCmp(pEcSecureAuthoValueHob->AuthoValue, AuthoValueFF, sizeof(AuthoValue))){
        
        Status = pRS->SetVariable ( L"EcSecFlashAuthoValue", 
                                    &gLenovoGlobalVariableGuid,
//                                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                                    VariableSize,
                                    pEcSecureAuthoValueHob->AuthoValue);
    }else{
        Status = pRS->GetVariable ( L"EcSecFlashAuthoValue", 
                                    &gLenovoGlobalVariableGuid,
                                    NULL,
                                    &VariableSize,
                                    pEcSecureAuthoValueHob->AuthoValue);
        if(Status == EFI_NOT_FOUND) return EFI_SUCCESS;
        
        Status = pRS->SetVariable (L"EcSecFlashAuthoValue",
                                   &gLenovoGlobalVariableGuid,
                                   0,
                                   0,
                                   NULL);
    }
    
    return Status;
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
