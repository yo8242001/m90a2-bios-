//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2018, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
// $Archive: $
//
// $Author: $
//
// $Revision: $
//
// $Date: $
//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//

#include <Setup.h>
#include <AmiDxeLib.h>
extern EFI_RUNTIME_SERVICES 	*pRS;

EFI_STATUS TseEsaSwitchCallback(EFI_HII_HANDLE HiiHandle, UINT16 Class, UINT16 SubClass, UINT16 Key)
{
    EFI_STATUS Status=EFI_SUCCESS;
    CALLBACK_PARAMETERS *Callback = NULL;
    
    Callback = GetCallbackParameters();
    if (Callback->Action == EFI_BROWSER_ACTION_DEFAULT_STANDARD)
    {
        EFI_GUID    SetupGuid = SETUP_GUID;
        UINTN       TseEsaSwitchSize;
        UINT8       TseEsaSwitch;
        
        pRS->GetVariable(L"TseEsaSwitch", &SetupGuid, NULL, &TseEsaSwitchSize, &TseEsaSwitch);

        Callback->Value->u8 = TseEsaSwitch;
        return EFI_SUCCESS;
    }
    return EFI_SUCCESS;
}


//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**     5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
