//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**        5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093         **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//

/** @file LEMDrawQuietBootLogoLib.c
    This file provides worker functions to support DmiArrayVar protection feature

**/

#include <Token.h>
#include <AmiDxeLib.h>
#include <GenericVar.h> 
#include <Library/BaseMemoryLib.h>

/*static */void sha256_init(struct sha256_state *md);
/*static */int sha256_process(struct sha256_state *md, const unsigned char *in,
              unsigned long inlen);
/*static */int sha256_done(struct sha256_state *md, unsigned char *out);

//Lenovo_Innovation_DisplayLogo_MOD-S
EFI_STATUS
LEMDrawQuietBootLogoSetVariable(
    IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid,
    IN UINT32 Attributes, IN UINTN DataSize, IN VOID *Data
){
    EFI_STATUS                  Status = EFI_SUCCESS; 
    EFI_GUID                    gLnvOemLogoDataGuid = LNV_OEMLOGO_DATA_GUID;
    EFI_GUID                    gLnvOemLogoSecurityGuid = LNV_OEMLOGO_SECURITY_GUID;
    LNV_OEMLOGO_SECURITY        LnvOemLogoSecurity;
    UINTN                       LnvOemLogoSecuritySize=sizeof(LNV_OEMLOGO_SECURITY);
    
    if (!Wcscmp(VariableName, L"LnvOemLogoData") &&
        !guidcmp(VendorGuid, &gLnvOemLogoDataGuid) && 
        DataSize){
            UINT8                         Sha256Context[200];
            UINT8                         HashOutput [32];
            

            Status = pRS->GetVariable ( L"LnvSecData", 
                                         &gLnvOemLogoSecurityGuid, 
                                         NULL,
                                         &LnvOemLogoSecuritySize, 
                                         &LnvOemLogoSecurity );

            sha256_init ((VOID*)Sha256Context);
            sha256_process ((VOID*)Sha256Context, (VOID*)&(LnvOemLogoSecurity.BiosHashKey), sizeof(LnvOemLogoSecurity.BiosHashKey)/sizeof(UINT8));
            sha256_done ((VOID*)Sha256Context,  HashOutput);
            
            if (MemCmp(LnvOemLogoSecurity.AppConfirmKey, HashOutput, sizeof(HashOutput))){
                return EFI_SUCCESS;
            }
            
            //Clear AppConfirmKey
            ZeroMem (LnvOemLogoSecurity.AppConfirmKey, sizeof(LnvOemLogoSecurity.AppConfirmKey));
            
            Status = pRS->SetVariable (L"LnvSecData", 
                                    &gLnvOemLogoSecurityGuid, 
                                    EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                                    LnvOemLogoSecuritySize, 
                                    &LnvOemLogoSecurity);
    }

    return  EFI_UNSUPPORTED;
}
//Lenovo_Innovation_DisplayLogo_MOD-E

//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**        5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093         **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
