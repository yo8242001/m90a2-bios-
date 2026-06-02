//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**       5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093       **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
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
// Name:	SetupChecksumCallBack.C
//
// Description:	
//
// Add Event Log Function
//<AMI_FHDR_END>
//**********************************************************************
#include "token.h"
#include <Setup.h>
#include <AmiDxeLib.h>
#include "GenericVar.h"
#include <Setup.h>
#include <Library/OEMEMLib.h>
#include <NetworkSetup.h>
#include "AmiNetworkPkg/Include/Guid/NetworkStackSetup.h"

#if defined AMI_SECUREBOOTPKG_MODULE_REVISION
#include "AmiSecureBootPkg\Include\SecureBoot.h"
#else
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
#include "AmiModulePkg\SecureBoot\SecureBoot.h"
#endif
#endif

EFI_GUID gSetupGuid            = SETUP_GUID;
EFI_GUID NetworkStackSetupGuid = NETWORK_STACK_GUID ;
EFI_GUID SecureBootGuid        = SECURITY_FORM_SET_GUID;
EFI_GUID PostStaticSetupGuid   = POST_STATIC_SETUP_GUID;

extern EFI_RUNTIME_SERVICES *gRT;


VOID ReCalculateLastSetupChecksum(VOID)
{
    EFI_STATUS          Status = EFI_SUCCESS;  
    SETUP_DATA          SetupData;
    NETWORK_STACK       NetworkData;
    SECURE_BOOT_SETUP_VAR  SecureBootSetupData;
    POST_STATIC_SETUP   PostStaticSetupData ;
    UINTN               VariableSize = 0;
    UINT16              SetupChecksum = 0;
    UINT16              SetupItemChecksum = 0;
    UINT32              Attributes;
    UINTN               Index;
    UINT8               *pVarBuffer = NULL;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] ReCalculateLastSetupChecksum \n"  )) ;
    
    VariableSize = sizeof(SETUP_DATA);
    Status = gRT->GetVariable(L"Setup", &gSetupGuid, NULL, &VariableSize, &SetupData); 
    if(EFI_ERROR(Status)) return;
    pVarBuffer = (UINT8*)&SetupData;
    for(Index = 0;Index < VariableSize;Index++, pVarBuffer++)
        SetupChecksum += (*pVarBuffer);

    VariableSize = sizeof(NETWORK_STACK);
    Status = gRT->GetVariable(L"NetworkStackVar", &NetworkStackSetupGuid, NULL, &VariableSize, &NetworkData); 
    if(EFI_ERROR(Status)) return;
    pVarBuffer = (UINT8*)&NetworkData;
    for(Index = 0;Index < VariableSize;Index++, pVarBuffer++)
        SetupChecksum += (*pVarBuffer);
    
    VariableSize = sizeof(SECURE_BOOT_SETUP_VAR);
    Status = gRT->GetVariable(L"SecureBootSetup", &SecureBootGuid, NULL, &VariableSize, &SecureBootSetupData); 
    if(EFI_ERROR(Status)) return;
    pVarBuffer = (UINT8*)&SecureBootSetupData;
    for(Index = 0;Index < VariableSize;Index++, pVarBuffer++)
        SetupChecksum += (*pVarBuffer);
    
    VariableSize = sizeof(POST_STATIC_SETUP);
    Status = gRT->GetVariable(L"PostStaticSetup", &PostStaticSetupGuid, NULL, &VariableSize, &PostStaticSetupData); 
    if(!EFI_ERROR(Status)){
        pVarBuffer = (UINT8*)&PostStaticSetupData;
        for(Index = 0;Index < VariableSize;Index++, pVarBuffer++)
            SetupChecksum += (*pVarBuffer);
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] ReCalculateLastSetupChecksum GetVariable Success \n" )) ;
    
    Attributes = EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS;
    Status = gRT->SetVariable( LEMLastSetupDataCheckSumVarName, &gLenovoGlobalVariableGuid, Attributes, sizeof(UINT16), &SetupChecksum);
    
    return;
}

VOID
SetupChecksumCallBack()
{
    EFI_STATUS          Status = EFI_SUCCESS;  
    SETUP_DATA          SetupData;
    NETWORK_STACK       NetworkData;
    SECURE_BOOT_SETUP_VAR  SecureBootSetupData;
    POST_STATIC_SETUP   PostStaticSetupData ;
    UINTN               VariableSize = 0;
    UINT16              SetupChecksum = 0;
    UINT16              LastCheckSum = 0;
    UINT8               BIOSSetupDataChangedFlag;
//    UINT32              Attributes;
    UINTN               Index;
    UINT8               *pVarBuffer = NULL;
    
    VariableSize = sizeof(SETUP_DATA);
    Status = gRT->GetVariable(L"Setup", &gSetupGuid, NULL, &VariableSize, &SetupData); 
    if(EFI_ERROR(Status)) return;
    pVarBuffer = (UINT8*)&SetupData;
    for(Index = 0;Index < VariableSize;Index++, pVarBuffer++)
        SetupChecksum += (*pVarBuffer);
    
    VariableSize = sizeof(NETWORK_STACK);
    Status = gRT->GetVariable(L"NetworkStackVar", &NetworkStackSetupGuid, NULL, &VariableSize, &NetworkData); 
    if(EFI_ERROR(Status)) return;
    pVarBuffer = (UINT8*)&NetworkData;
    for(Index = 0;Index < VariableSize;Index++, pVarBuffer++)
        SetupChecksum += (*pVarBuffer);
    
    VariableSize = sizeof(SECURE_BOOT_SETUP_VAR);
    Status = gRT->GetVariable(L"SecureBootSetup", &SecureBootGuid, NULL, &VariableSize, &SecureBootSetupData); 
    if(EFI_ERROR(Status)) return;
    pVarBuffer = (UINT8*)&SecureBootSetupData;
    for(Index = 0;Index < VariableSize;Index++, pVarBuffer++)
        SetupChecksum += (*pVarBuffer);
    
    VariableSize = sizeof(POST_STATIC_SETUP);
    Status = gRT->GetVariable(L"PostStaticSetup", &PostStaticSetupGuid, NULL, &VariableSize, &PostStaticSetupData); 
    if(!EFI_ERROR(Status)){
        pVarBuffer = (UINT8*)&PostStaticSetupData;
        for(Index = 0;Index < VariableSize;Index++, pVarBuffer++)
            SetupChecksum += (*pVarBuffer);
    }
    
    VariableSize = sizeof(UINT16);
    Status = gRT->GetVariable(LEMLastSetupDataCheckSumVarName, &gLenovoGlobalVariableGuid, NULL, &VariableSize, &LastCheckSum); 
    if(!EFI_ERROR(Status)){
        if( LastCheckSum != SetupChecksum ) {
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SetupChecksumCallBack: Setup Item Changed\n" )) ;
            BIOSSetupDataChangedFlag = 0x01;
            gRT->SetVariable(
                    LEMSetUpdataChangedVarName,
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                    sizeof(UINT8),
                    &BIOSSetupDataChangedFlag
                );
        }
    }
    
//    if( (Status == EFI_NOT_FOUND) || ( LastCheckSum != SetupChecksum ){
//        Attributes = EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS;
//        Status = gRT->SetVariable( LEMLastSetupDataCheckSumVarName, &gLenovoGlobalVariableGuid, Attributes, sizeof(UINT16), &SetupChecksum);
//    }
    
    return;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**       5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093       **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
