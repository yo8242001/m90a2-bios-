#include <Token.h>
#include <Setup.h>
#include <AmiDxeLib.h>
#include <Protocol\AMIPostMgr.h>
#include <AutoId.h>
#include <HiiLib.h>
#include <minisetup.h>
#include <Protocol\FormBrowser2.h>
#include <Include\GenericVar.h>
/**
*
*
**/
/*
VOID
OemSgxCallback (VOID)
{      
    EFI_STATUS                      Status                      = EFI_SUCCESS ;
    CHAR16                          StrTitle[50], StrMessage[200] ;
    static EFI_GUID                 AmiPostManagerProtocolGuid  = AMI_POST_MANAGER_PROTOCOL_GUID;
    AMI_POST_MANAGER_PROTOCOL       *gAmiPostManagerProtocol    = NULL;
    UINT8                           MsgBoxSel                   = 0;
    AMI_POST_MGR_KEY                OutKey ;
    UINTN                           StringSize ;
    //-EFI_GUID                        SetupGuid                   = SETUP_GUID ;
    //-UINT32                          SetupAttributes             = 0 ;
    //-SETUP_DATA                      SetupData ;
    //-UINTN                           SetupVarSize                = sizeof(SETUP_DATA);
    
    pBS->SetMem(StrTitle, sizeof(StrTitle), L'\0');
    pBS->SetMem(StrMessage, sizeof(StrMessage), L'\0');
    
    Status = pBS->LocateProtocol(&AmiPostManagerProtocolGuid, NULL, &gAmiPostManagerProtocol);
    if ( !EFI_ERROR(Status) )
    {
        StringSize = sizeof(StrTitle);
        Status = HiiLibGetString(gHiiHandle, STRING_TOKEN(INTEL_SGX_CHG_OWNER_EPOCH_WARNING), &StringSize, StrTitle);
            
        StringSize = sizeof(StrMessage);
        Status = HiiLibGetString(gHiiHandle, STRING_TOKEN(INTEL_SGX_CHG_OWNER_EPOCH_ENTER), &StringSize, StrMessage);
        
        MsgBoxSel= MSGBOX_NO;
        Status = gAmiPostManagerProtocol->DisplayMsgBoxEx (
                    StrTitle,
                    StrMessage,
                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_YESNO,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                ) ;
        if ( !EFI_ERROR(Status) )
        {
            if( MsgBoxSel == MSGBOX_NO || MsgBoxSel == MSGBOX_CANCEL ) return ;
        }
        //-Status = HiiLibGetBrowserData(&SetupVarSize, &SetupData, &SetupGuid, L"Setup");
        //-if ( !EFI_ERROR(Status) ) SetupData.EpochUpdate = 1 ;
        //-Status = HiiLibSetBrowserData(SetupVarSize, &SetupData, &SetupGuid, L"Setup");
    }
    
    return ;  
}
*/
