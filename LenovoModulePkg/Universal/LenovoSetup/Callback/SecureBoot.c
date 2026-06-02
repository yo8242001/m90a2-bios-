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
// $Header:\LenovoPkg\Universal\LEMSetupCallback\LemSecureBootCallback.c   
//
// $Revision: 1 $
//
// $Date: 2013/10/17 13:38:16
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMSetupCallback\LemSecureBootCallback.c $
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LemSecureBootCallback.c
//
// Description: 
//        
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <Setup.h>
#include <AmiDxeLib.h>
#include "SetupStrTokens.h"
#include <Protocol\AMIPostMgr.h>
#include <Protocol\SetupItemLinkageProtocol.h>
#include <AutoId.h>
#include <Guid\NetworkStackSetup.h> //EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)++

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
 
extern EFI_STATUS ForceSetupModeCallback(EFI_HII_HANDLE HiiHandle, UINT16 Class, UINT16 SubClass, UINT16 Key);
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static  EFI_GUID    mSetupItemLinkageTseProtocolGuid = SETUP_ITEM_LINKAGE_TSE_PROTOCOL_GUID;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    LemSecureBootCallBack
    
    @param EFI_HII_HANDLE HiiHandle, 
    @param UINT16 Class, 
    @param UINT16 SubClass, 
    @param UINT16 Key
    
    @retval EFI_STATUS
    
**/
EFI_STATUS LemSecureBootCallBack(
    IN EFI_HII_HANDLE HiiHandle, 
    IN UINT16 Class, 
    IN UINT16 SubClass, 
    IN UINT16 Key
)
{
    EFI_STATUS	                    Status = EFI_SUCCESS;
    CALLBACK_PARAMETERS             *Callback;
    SETUP_ITEM_LINKAGE_PROTOCOL     *SetupItemLinkageProtocol = NULL;
    

    Callback = GetCallbackParameters();
    
    if(!Callback )  return EFI_UNSUPPORTED;
       
    if(Key == LEM_SECURE_BOOT_SUPPORT_CHANGE_KEY){
	if((Callback->Action !=EFI_BROWSER_ACTION_CHANGED) && (Callback->Action != EFI_BROWSER_ACTION_CHANGING)) return EFI_UNSUPPORTED;
        Status = pBS->LocateProtocol(&mSetupItemLinkageTseProtocolGuid, NULL, &SetupItemLinkageProtocol);
//-        if(!EFI_ERROR(Status) && (Callback->Value->u8 == 1)){
        if(!EFI_ERROR(Status)){
            SetupItemLinkageProtocol->SecureBootLinkage(Callback->Value->u8);
        }
    }else{
        switch(Key) {
            case  LEM_KEY_PROVISION_CHANGE_KEY:
                  Key = KEY_PROVISION_CHANGE_KEY;                  
                  break;
            case  LEM_FORCE_SETUP_KEY:
                  Key = FORCE_SETUP_KEY;                  
                  break;
            case  LEM_FORCE_DEFAULT_KEY:
                  Key = FORCE_DEFAULT_KEY;                 
                  break;
            default :
                  break;                                            
        }
        Status = ForceSetupModeCallback(HiiHandle,Class,SubClass,Key); 
    }   
    
    return Status;	
}

//LEM_D20180110_CZ_SecureBootLink Start

/**
    LemSecureBootLinkCallBack
    
    @param EFI_HII_HANDLE HiiHandle, 
    @param UINT16 Class, 
    @param UINT16 SubClass, 
    @param UINT16 Key
    
    @retval EFI_STATUS
    
**/
//EIP596097 [USI][Lenovo-AIO][M90a2] In EDU Mode, "Https Boot" function not ready.>>* 
//EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)>>*
//EIP573593 [USI][Lenovo-AIO][M90a-2][Internal] Integrate CloudBootMenu module>>*
EFI_STATUS LemSecureBootLinkCallBack(
    IN EFI_HII_HANDLE HiiHandle, 
    IN UINT16 Class, 
    IN UINT16 SubClass, 
    IN UINT16 Key
)
{

    EFI_STATUS Status;
    CALLBACK_PARAMETERS           *Callback = NULL;
    SETUP_ITEM_LINKAGE_PROTOCOL     *SetupItemLinkageProtocol   = NULL ;
    //Lenovo_Innovation >>>
    //NETWORK_STACK           NetworkStackData;
    //UINTN                   NetworkStackSize = sizeof(NETWORK_STACK);
    //EFI_GUID                NetworkGuid = NETWORK_STACK_GUID;
    UINTN                   SetupVarSize = sizeof(SETUP_DATA);
    EFI_GUID                SetupGuid = SETUP_GUID;
    SETUP_DATA              SetupData;
    
    Callback = GetCallbackParameters();

    if(Callback->Action == EFI_BROWSER_ACTION_CHANGED){
        if(Callback->Value->u8 == 0)
        {
            Status = HiiLibGetBrowserData(&SetupVarSize, &SetupData, &SetupGuid, L"Setup");
            if(!EFI_ERROR(Status)){
                //Lenovo_Innovation-  SetupData.HttpsBoot = 0;
                SetupData.CLOUD_BOOT_SUPPORT = 0;
                SetupData.CustomHttpsBoot = 0;
                SetupData.WinVdiHttpsBoot = 0;
                HiiLibSetBrowserData(SetupVarSize, &SetupData, &SetupGuid, L"Setup");
            }
            
            
            //Status = HiiLibGetBrowserData(&NetworkStackSize, &NetworkStackData, &NetworkGuid, L"NetworkStackVar");
            //if(!EFI_ERROR(Status)){
            //    NetworkStackData.Ipv4Http = 0;
            //    NetworkStackData.Ipv6Http = 0;
            //    HiiLibSetBrowserData(NetworkStackSize, &NetworkStackData, &NetworkGuid, L"NetworkStackVar"); 
            //}          
        }
    }    
    //Lenovo_Innovation <<<   
    Status = pBS->LocateProtocol (&gSetupItemLinkageTseProtocolGuid, NULL, (VOID **) &SetupItemLinkageProtocol) ;
    ASSERT_EFI_ERROR (Status) ;
    if ( EFI_ERROR(Status) ) return Status ;
  
    if(Key != LEM_SECURE_BOOT_CHANGE_KEY) return EFI_SUCCESS;
    
    //Lenovo_Innovation- Callback = GetCallbackParameters();
    if(Callback->Action == EFI_BROWSER_ACTION_CHANGED || Callback->Action == EFI_BROWSER_ACTION_CHANGING){
        Status = SetupItemLinkageProtocol->SecureBootLinkage ( Callback->Value->u8 ) ;
        if(EFI_ERROR(Status))   return  Status;             
    }
    if (Callback->Action == EFI_BROWSER_ACTION_FORM_OPEN
            || Callback->Action == EFI_BROWSER_ACTION_RETRIEVE
            || Callback->Action == EFI_BROWSER_ACTION_FORM_CLOSE
            || Callback->Action == EFI_BROWSER_ACTION_CHANGING)
        return EFI_SUCCESS;
    else
        return EFI_UNSUPPORTED;

}
//EIP573593 [USI][Lenovo-AIO][M90a-2][Internal] Integrate CloudBootMenu module<<*
//EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)<<*
//EIP596097 [USI][Lenovo-AIO][M90a2] In EDU Mode, "Https Boot" function not ready.<<* 
//LEM_D20180110_CZ_SecureBootLink End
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
