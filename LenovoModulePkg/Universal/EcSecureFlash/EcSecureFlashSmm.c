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
#include <AmiSmm.h>
#include <Protocol\SmmCpu.h>
#include <Protocol\SmmBase2.h>
#include <Protocol\SmmSwDispatch2.h>
#include <Protocol\EcSecureFlashProtocol.h>


BOOLEAN AuthorValueSendOnce = FALSE;    //MAKE SURE AuthoValue only send ONCE!!!
 
/**
    Procedure:   EcSupportSecureFlash
    Description: Check Whether EC support Secure Flash

    @param  
    
    @retval   
    
**/
BOOLEAN
EcSupportSecureFlash(VOID)
{
//NEED OEM+ODM Porting!!!
//"OEM need to update them according to different platform."

    return TRUE;	//return TRUE for default!!!
}
 
/**
    Procedure:   InSmmFunction
    Description: Initialize pointers and register SW SMI handlers for DMIEdit support.

    @param      IN EFI_HANDLE           ImageHandle,
                IN EFI_SYSTEM_TABLE     *SystemTable
    
    @retval   EFI_STATUS
    
**/
EFI_STATUS
InSmmFunction(
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
)
{
    EFI_STATUS                      Status = EFI_UNSUPPORTED;
    UINT8                           i = 0;
    EFI_GUID                        guidEcSecureAuthoValue = LENOVO_EC_SECURE_AUTHOVALUE_HOB_GUID;
    EFI_GUID                        gHobListGuid = HOB_LIST_GUID;
    VOID                            *gHobList = NULL;
    EC_SECURE_AUTHOVALUE_HOB        *pEcSecureAuthoValueHob = NULL;
    LENOVO_EC_SECURE_FLASH_PROTOCOL *LenovoEcSecureFlashSmmProtocol = NULL;
    EFI_HANDLE                      gEcSecureSupportHandle = NULL;
    EFI_GUID                        gLenovoEcSecureFlashSmmProtocolGuid = LENOVO_EC_SECURE_FLASH_SMM_PROTOCOL_GUID;
    UINT8                           AuthoValueFF[EcAuthoValueSize] = {0xFF};
    
    
    Status = InitAmiSmmLib( ImageHandle, SystemTable );
    LEM_DEBUG (( DEBUG_VERBOSE, "[FL]LDtEcSecureFlash InSmmFunction start.. \n"));
    
    if(!pSmst) return EFI_UNSUPPORTED;  //not in SMM
    //1.check if EC support secure flash
    if(!EcSupportSecureFlash()) return EFI_UNSUPPORTED;
    
    //4.stores the ephemeral authorization value in SMRAM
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
    for(i=0;i<EcAuthoValueSize;i++) {LEM_DEBUG (( DEBUG_VERBOSE, "%x ",pEcSecureAuthoValueHob->AuthoValue[i]));}
    
    //3.sends ephemeral authorization value to EC ,only sent once
    MemSet(AuthoValueFF, sizeof(AuthoValueFF), 0xFF);
    if(MemCmp(pEcSecureAuthoValueHob->AuthoValue, AuthoValueFF, sizeof(pEcSecureAuthoValueHob->AuthoValue))){
        if(!AuthorValueSendOnce){
#if defined ECCMD_SetEphemeralAuthorizationValue
            EcSecureWriteCommand(ECCMD_SetEphemeralAuthorizationValue);
#endif
            
            for(i = 0; i < EcAuthoValueSize; i++){
                EcSecureWriteData(pEcSecureAuthoValueHob->AuthoValue[i]);
            }
            
            AuthorValueSendOnce = TRUE;
        }
    }
    
    //Allocate pool for LENOVO_EC_SECURE_FLASH_PROTOCOL
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, sizeof(LENOVO_EC_SECURE_FLASH_PROTOCOL), &LenovoEcSecureFlashSmmProtocol);	
    if(EFI_ERROR(Status)) return EFI_UNSUPPORTED;
    MemCpy(LenovoEcSecureFlashSmmProtocol->AuthoValue, pEcSecureAuthoValueHob->AuthoValue, sizeof(LenovoEcSecureFlashSmmProtocol->AuthoValue));
    
    Status = pSmst->SmmInstallProtocolInterface(
                    &gEcSecureSupportHandle,
                    &gLenovoEcSecureFlashSmmProtocolGuid,
                    EFI_NATIVE_INTERFACE,
                    LenovoEcSecureFlashSmmProtocol
                );
    LEM_DEBUG (( DEBUG_VERBOSE, "[FL]LDtEcSecureFlash InSmmFunction end. SmmInstallProtocolInterface %r \n",Status));
    return EFI_SUCCESS;
}
 
/**
    Procedure:   EcSecureFlashSmmEntry
    Description: SMM Entry Point for Lenovo Desktop EC Secure Flash

    @param      IN EFI_HANDLE           ImageHandle,
                IN EFI_SYSTEM_TABLE     *SystemTable
    
    @retval   EFI_STATUS
    
**/
EFI_STATUS
EcSecureFlashSmmEntry (
  IN EFI_HANDLE             ImageHandle,
  IN EFI_SYSTEM_TABLE       *SystemTable
)
{
    EFI_STATUS	Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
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
