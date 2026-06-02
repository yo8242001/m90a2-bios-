//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiPldmDriver.c
    Exports and Imports the Pldm Tables from Setup from file system and vice versa.
	Provides AMISCE driver Inerfaces for Export,Import,SaveUserDefaults and Restore User Defaults.
**/

#include "AmiLib.h"
#include "Efi.h"
#include "PldmApi.h"
#include "AmiPldmInterfaces.h"
#include "Protocol/LoadedImage.h"
#include "Token.h"
#include "AmiDxeLib.h"
#include "Library/BaseMemoryLib.h"
#include "AmiPldmInterfaceDriver.h"

extern EFI_BOOT_SERVICES *gBS;
extern EFI_SYSTEM_TABLE *gST;
extern EFI_RUNTIME_SERVICES    *gRT;
EFI_HANDLE gImageHandle;

AMIPLDM_INTERFACE_PROTOCOL gAmiPldmInterfaceProtocol;
EFI_GUID AmiPldmInterfaceProtocolGuid = AMIPLDM_BMC_DRIVER_PROTOCOL_GUID;


/**
    This Function is to Install PldmInterface Protocol

    @param  IN    EFI_EVENT Event 
    @param  IN    VOID *Context        
    @retval OUT   VOID  

**/
VOID
EFIAPI InstallPldmInterface(
        EFI_EVENT Event, 
        VOID *Context
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    EFI_GUID LoadedImageProtocolGuid = EFI_LOADED_IMAGE_PROTOCOL_GUID;
    EFI_LOADED_IMAGE_PROTOCOL *LoadedImageProtocol = NULL; 
    EFI_TPL OldTpl = TPL_APPLICATION; 

    if (NULL != Event) {
        gBS->CloseEvent (Event);    
        DEBUG((DEBUG_ERROR,"\n InstallPldmInterface Event closed\n")); 
    }
    
    OldTpl = gBS->RaiseTPL (TPL_HIGH_LEVEL); //Changing callback TPL to application
    gBS->RestoreTPL (TPL_APPLICATION);
    
    Status = gBS->HandleProtocol( gImageHandle, &LoadedImageProtocolGuid, (void **)&LoadedImageProtocol );

    if ( Status == EFI_SUCCESS )
    {
        LoadedImageProtocol->Unload = PldmInterfaceUnload;

        gAmiPldmInterfaceProtocol.Revision = PLDM_INTERFACE_REVISION;
        //gAmiPldmInterfaceProtocol.GetHiiData = PldmGetHiiData;
        gAmiPldmInterfaceProtocol.SetPldmMode = PldmSetPldmMode;
        gAmiPldmInterfaceProtocol.CreatePldmTables = PldmCreatePldmTables;
        gAmiPldmInterfaceProtocol.CreatePldmByHiiHandle = PldmCreatePldmByHiiHandle;
        gAmiPldmInterfaceProtocol.ImportPldmTables = PldmImportPldmTables;
        gAmiPldmInterfaceProtocol.ImportPldmByHiiHandle = PldmImportPldmByHiiHandle;
        gAmiPldmInterfaceProtocol.SaveConfigurationInBmc = PldmSaveConfigurationInBmc;
        gAmiPldmInterfaceProtocol.RestoreConfigurationFromBmc = PldmRestoreConfigurationFromBmc;
        gAmiPldmInterfaceProtocol.SetTagsInBmc = PldmSetTagsInBmc;
        gAmiPldmInterfaceProtocol.GetTagsFromBmc = PldmGetTagsFromBmc;
        gAmiPldmInterfaceProtocol.SavePldmByCustomMethod = SavePldmByCustomMethod;
        gAmiPldmInterfaceProtocol.RestorePldmByCustomMethod = RestorePldmByCustomMethod;

        Status = gBS->InstallMultipleProtocolInterfaces(&gImageHandle, &AmiPldmInterfaceProtocolGuid, (void *)&gAmiPldmInterfaceProtocol, NULL);

        if ( Status != EFI_SUCCESS )
        {
            DEBUG((DEBUG_ERROR, "\nAmiPldmInterfaceProtocol Install Failed.\n" ));
        }
    }
    else
    {
        DEBUG((DEBUG_ERROR, "\nHandleProtocol Failed.\n" ));
    }
    
    gBS->RaiseTPL (TPL_HIGH_LEVEL);
    gBS->RestoreTPL (OldTpl);  
}


/**
    Entry Point of the application
     
    @param IN EFI_HANDLE ImageHandle 
    @param IN EFI_SYSTEM_TABLE *SystemTable

    @retval EFI_STATUS 
     
**/
EFI_STATUS AmiPldmInterfaceDriverEntryPoint(
	EFI_HANDLE ImageHandle,
	EFI_SYSTEM_TABLE *SystemTable
)
{
	EFI_STATUS Status = EFI_SUCCESS;

	InitAmiLib(ImageHandle,SystemTable);	
	gImageHandle = ImageHandle;
	
	Status = IpmiPresence();    

    if(!EFI_ERROR(Status))
    {
        InstallPldmInterface(NULL,NULL);
    }
    else
    {
        RegisterIpmiNotify();
    }
	return Status;
}


/**
    Unloads Driver from Memory
     
    @param IN EFI_HANDLE ImageHandle

    @retval EFI_STATUS 
     
**/
EFI_STATUS PldmInterfaceUnload ( EFI_HANDLE ImageHandle )
{
	EFI_STATUS RetVal = (EFI_STATUS) - 1;
	UINTN Count = 0;
	UINTN NoOfHandles = 0;
	EFI_HANDLE *HandleBuffer = NULL;

	RetVal = gST->BootServices->LocateHandleBuffer( AllHandles, NULL, NULL, &NoOfHandles, (EFI_HANDLE**)&HandleBuffer );

	if ( RetVal == EFI_SUCCESS )
	{
		for ( Count = 0; Count < NoOfHandles; Count++ )
		{
			RetVal = gST->BootServices->DisconnectController( HandleBuffer[Count], ImageHandle, NULL );

			if (RetVal != EFI_SUCCESS)
			{
				//TRACE((//TRACE_ALWAYS, "\n\rDisconnectController Failed.\n\r"));
			}
		}

		RetVal = gST->BootServices->FreePool(HandleBuffer);

		if (RetVal != EFI_SUCCESS)
		{
			//TRACE((//TRACE_ALWAYS, "\n\rMemory Free Failed.\n\r"));
		}
	}
	else
	{
		DEBUG((DEBUG_ERROR, "\n\rLocateHandleBuffer Failed .\n\r"));
	}

	RetVal = gBS->UninstallMultipleProtocolInterfaces( ImageHandle, &AmiPldmInterfaceProtocolGuid, (void *)&gAmiPldmInterfaceProtocol, NULL);

	if (RetVal != EFI_SUCCESS)
	{
		DEBUG((DEBUG_ERROR, "\n\rUninstallProtocolInterface Failed.\n\r" ));
	}

	return EFI_SUCCESS;
}


