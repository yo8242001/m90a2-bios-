//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

//**********************************************************************
// $Header: /Alaska/Tools/template.c 6     1/13/10 2:13p Felixp $
//
// $Revision: 6 $
//
// $Date: 1/13/10 2:13p $
//**********************************************************************
// Revision History
// ----------------
// $Log: /Alaska/Tools/template.c $
// 
// 6     1/13/10 2:13p Felixp
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:  <This File's Name>
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************

#include <AmiDxeLib.h>
#include <Token.h>
#include <Setup.h>
#include "SetupStrTokens.h"
#include <Protocol\SetupItemLinkageProtocol.h>
#include <AutoId.h>
#include <Library/HiiLib.h>

static EFI_GUID         EfiSetupGuid = SETUP_GUID;

/**
    PasswordItemsChangeCallback
         Make the options 'Set Strong Password'&'Set Password Minimum Length'
       take effect at once when they had been modified.
    
    @param EFI_HII_HANDLE HiiHandle, 
    @param UINT16 Class, 
    @param UINT16 SubClass, 
    @param UINT16 Key
    
    @retval EFI_UNSUPPORTED  No changes had been modified.
    @retval EFI_INVALID_PARAMETER  
    @retval EFI_SUCCESS   If no one else use it,return EFI_SUCCESS.
**/
EFI_STATUS PasswordItemsChangeCallback(
    IN EFI_HII_HANDLE HiiHandle, 
    IN UINT16 Class, 
    IN UINT16 SubClass, 
    IN UINT16 Key
)
{
    EFI_STATUS              Status;
    UINT32                  Attributes = 0;
    CALLBACK_PARAMETERS     *Callback = NULL;
    SETUP_DATA              PwdSetupData ;
    SETUP_DATA              SetupData;
    UINTN                   Size = sizeof(SETUP_DATA);
    
    
    Callback = GetCallbackParameters();
    if(!Callback ) return EFI_UNSUPPORTED;
    if(Callback->Action != EFI_BROWSER_ACTION_CHANGING) return EFI_UNSUPPORTED;
    
    LEM_DEBUG (( DEBUG_VERBOSE ,"[LEM]  PasswordItemsChangeCallback Entry  \n" )) ;
    
    //HiiGetBrowserData will get the wrong data after restart and modify the option 
    //first time from enable to disable .
    Status = HiiLibGetBrowserData(&Size, &PwdSetupData, &EfiSetupGuid, L"Setup" );
    /*Status = HiiGetBrowserData(
               &EfiSetupGuid, L"Setup",
               Size, &PwdSetupData
               );*/
    if (EFI_ERROR(Status)) return EFI_INVALID_PARAMETER;
    
    Status = pRS->GetVariable(L"Setup",
               &EfiSetupGuid, &Attributes,
               &Size, &SetupData);
    if (EFI_ERROR(Status)) return EFI_INVALID_PARAMETER;
    LEM_DEBUG (( DEBUG_VERBOSE ,"[LEM]  GetVariable Status = %r, SetupData->SetStrongPassword = %x \n",Status,SetupData.SetStrongPassword )) ;
    
    switch(Key)
    {
        case LEM_STRONG_PASSWORD_CHANGE_KEY:
        //the same
        if(PwdSetupData.SetStrongPassword == Callback->Value->u8) return EFI_INVALID_PARAMETER;
        
        PwdSetupData.SetStrongPassword = Callback->Value->u8;
        SetupData.SetStrongPassword = Callback->Value->u8;
        break;
        
        case LEM_MINIMUM_PSW_LENGTH_CHANGE_KEY:
        //the same
        if(PwdSetupData.SetMinimumPasswordLength == Callback->Value->u8) return EFI_INVALID_PARAMETER;
        
        PwdSetupData.SetMinimumPasswordLength = Callback->Value->u8;
        SetupData.SetMinimumPasswordLength = Callback->Value->u8;
        break;
        
    default:
        break;
    }
    
    Status = pRS->SetVariable(L"Setup",
                &EfiSetupGuid, Attributes, 
                Size, &SetupData);
    LEM_DEBUG (( DEBUG_VERBOSE ,"[Lem]  SetVariable status = %r \n",Status )) ;
    
    //Solve the problem of setup interface could not display correctly when modify an option.
    //Also change the function from HiiSet to HiiLibSet
    Status = HiiLibSetBrowserData(Size, &PwdSetupData, &EfiSetupGuid, L"Setup");
    /*Status = HiiSetBrowserData(
                    &EfiSetupGuid, L"Setup",
                    Size, &PwdSetupData, NULL
                    );*/
    
    return EFI_SUCCESS;
}


//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
