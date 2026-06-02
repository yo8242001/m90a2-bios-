//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file PldmSetupEntry.c
    Defines the callback function for PLDM BMC communication

**/

#include "Efi.h"
#include <AmiLib.h>
#include <Protocol/AMIPostMgr.h>
#include <Setup.h>
#include <Library/HiiLib.h>
#include "Library/MemoryAllocationLib.h"
#include "AmiPldmInterfaces.h"

AMI_POST_MANAGER_PROTOCOL* mPostMgr;
extern EFI_BOOT_SERVICES *pBS;

extern EFI_SYSTEM_TABLE         *pST;
extern EFI_BOOT_SERVICES        *pBS;
extern EFI_RUNTIME_SERVICES     *pRT;


/**
        Procedure    : SaveInBmc

        Description  : Creates the Pldm tables and saves the tables in BMC

        Parameter    : EFI_HII_HANDLE HiiHandle, UINT16 Class, UINT16 SubClass, UINT16 Key

        Return Value : EFI_STATUS

**/
EFI_STATUS SaveInBmc(EFI_HII_HANDLE HiiHandle, UINT16 Class, UINT16 SubClass, UINT16 Key)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    CALLBACK_PARAMETERS *Callback = (CALLBACK_PARAMETERS *)NULL;
    static EFI_GUID AmiPostManagerProtocolGuid = AMI_POST_MANAGER_PROTOCOL_GUID;
    PLDMTables GetPldmData;
    EFI_GUID  gAmiPldmBmcProtocolGuid = AMIPLDM_BMC_DRIVER_PROTOCOL_GUID;
    AMIPLDM_INTERFACE_PROTOCOL *AmiPldmInterfaceProtocol = NULL; 
    
    Callback = GetCallbackParameters();
    if(!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING)
        return EFI_UNSUPPORTED;
    
    if(mPostMgr == NULL)
    {
        Status = pBS->LocateProtocol(&AmiPostManagerProtocolGuid, NULL, (void **)&mPostMgr);
        if(EFI_ERROR(Status)) {
            return EFI_SUCCESS;
        }
    }
    
    Status =  pBS->LocateProtocol(&gAmiPldmBmcProtocolGuid, NULL, (void **)&AmiPldmInterfaceProtocol);
    if (Status == EFI_SUCCESS)
    {
        //Set the Cache mode to TRUE
        AmiPldmInterfaceProtocol->SetPldmMode(TRUE);
        
        //Create the Pldm tables
        Status = AmiPldmInterfaceProtocol->CreatePldmTables(&GetPldmData,TRUE);
        
        //Set the Cache mode to FALSE
        AmiPldmInterfaceProtocol->SetPldmMode(FALSE);
         
        if (Status == EFI_SUCCESS)
        {
            mPostMgr->DisplayMsgBox( L"Save",L"Create PLDM Success" , MSGBOX_TYPE_OK, NULL );
            
            //Save the Tables in BMC
            Status = AmiPldmInterfaceProtocol->SaveConfigurationInBmc(&GetPldmData);
            if(Status)
                mPostMgr->DisplayMsgBox( L"Save",L"Save in BMC failed" , MSGBOX_TYPE_OK, NULL );
            else
                mPostMgr->DisplayMsgBox( L"Save",L"Save in BMC Success" , MSGBOX_TYPE_OK, NULL );
        }
        else
        {
            mPostMgr->DisplayMsgBox( L"Save",L"Create PLDM Failed" , MSGBOX_TYPE_OK, NULL );
            return EFI_ABORTED;
        }
    }
    else
    {
        mPostMgr->DisplayMsgBox( L"Save",L"AmiPldmBmc Protocol Locate Failed" , MSGBOX_TYPE_OK, NULL );
    }
    
    return Status;
}

/**
        Procedure    : RestoreFromBmc

        Description  : Gets the Tables from BMC and Imports the tables

        Parameter    : EFI_HII_HANDLE HiiHandle, UINT16 Class, UINT16 SubClass, UINT16 Key

        Return Value : EFI_STATUS

**/
EFI_STATUS RestoreFromBmc(EFI_HII_HANDLE HiiHandle, UINT16 Class, UINT16 SubClass, UINT16 Key)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    CALLBACK_PARAMETERS *Callback = (CALLBACK_PARAMETERS *)NULL;
    static EFI_GUID AmiPostManagerProtocolGuid = AMI_POST_MANAGER_PROTOCOL_GUID;
    PLDMTables PldmData;
    EFI_GUID  gAmiPldmBmcProtocolGuid = AMIPLDM_BMC_DRIVER_PROTOCOL_GUID;
    AMIPLDM_INTERFACE_PROTOCOL *AmiPldmInterfaceProtocol = NULL; 
   
    Callback = GetCallbackParameters();
    if(!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING)
        return EFI_UNSUPPORTED;
    
    if(mPostMgr == NULL)
    {
        Status = pBS->LocateProtocol(&AmiPostManagerProtocolGuid, NULL, (void **)&mPostMgr);
        if(EFI_ERROR(Status)) {
            return EFI_SUCCESS;
        }
    }
    
    Status =  pBS->LocateProtocol(&gAmiPldmBmcProtocolGuid, NULL, (void **)&AmiPldmInterfaceProtocol);
    if (Status == EFI_SUCCESS)
    {
       
        //Get the Pldm tables data
        Status = AmiPldmInterfaceProtocol->RestoreConfigurationFromBmc(&PldmData);
         
        if (Status == EFI_SUCCESS)
        {
            mPostMgr->DisplayMsgBox( L"Restore",L"Restore from BMC Success" , MSGBOX_TYPE_OK, NULL );
            
            //Set the Cache mode to TRUE
            AmiPldmInterfaceProtocol->SetPldmMode(TRUE);
                   
            //Import the Pldm Tables
            Status = AmiPldmInterfaceProtocol->ImportPldmTables(&PldmData);   
            if(Status)
                mPostMgr->DisplayMsgBox( L"Restore",L"Restore PLDM failed" , MSGBOX_TYPE_OK, NULL );
            else
               mPostMgr->DisplayMsgBox( L"Restore",L"Restore PLDM Success" , MSGBOX_TYPE_OK, NULL );
            
            //Set the Cache mode to FALSE
            AmiPldmInterfaceProtocol->SetPldmMode(FALSE);
        }
        else
        {
            mPostMgr->DisplayMsgBox( L"Restore",L"Restore from BMC failed" , MSGBOX_TYPE_OK, NULL );
            return EFI_ABORTED;
        }
    }
    else
    {
        mPostMgr->DisplayMsgBox( L"Restore",L"AmiPldmBmc Protocol Locate Failed" , MSGBOX_TYPE_OK, NULL );
    }
    
    return Status;
}

