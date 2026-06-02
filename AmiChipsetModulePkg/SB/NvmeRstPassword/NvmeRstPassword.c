//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file NvmeRstPassword
	Nvme password implemnetation for Intel Rst driver
**/

//---------------------------------------------------------------------------
#include<Token.h>
#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
#include <Protocol/AmiHddSecurityInit.h>
#include <Include/NvmeRstPwdIncludes.h>
#include <Library/UefiBootServicesTableLib.h>
#include <IndustryStandard/Nvme.h>
#include <Protocol/DevicePath.h>
#include <Library/DevicePathLib.h>

EFI_GUID    gRstStatusProtocolGuid = RST_STATUS_PROTOCOL_GUID;
EFI_GUID    gAmiRstPasswordDeviceProtocolGuid = NVME_RST_PASSWORD_PROTOCOL_GUID;

//---------------------------------------------------------------------------
AMI_HDD_SECURITY_INIT_PROTOCOL      *gNvmeSecurityInitProtocol = NULL;
AMI_HDD_SECURITY_INIT_PROTOCOL      *gNvmeTcgStorageSecurityInitProtocol = NULL;

EFI_STATUS 
EFIAPI
NvmeRstPwdSupported (
    IN  EFI_DRIVER_BINDING_PROTOCOL *This,
    IN  EFI_HANDLE                  Controller,
    IN  EFI_DEVICE_PATH_PROTOCOL    *RemainingDevicePath
);

EFI_STATUS 
EFIAPI
NvmeRstPwdStart (
    IN  EFI_DRIVER_BINDING_PROTOCOL *This,
    IN  EFI_HANDLE                  Controller,
    IN  EFI_DEVICE_PATH_PROTOCOL    *RemainingDevicePath
);

EFI_STATUS 
EFIAPI
NvmeRstPwdStop (
    IN  EFI_DRIVER_BINDING_PROTOCOL *This,
    IN  EFI_HANDLE                  Controller,
    IN  UINTN                       NumberOfChildren,
    IN  EFI_HANDLE                  *ChildHandleBuffer
);

EFI_DRIVER_BINDING_PROTOCOL gNvmeRstPwdDrverBinding = {
    NvmeRstPwdSupported, 
    NvmeRstPwdStart,     
    NvmeRstPwdStop,      
    1,  // version
    NULL,                    // ImageHandle
    NULL                     // DriverBindingHandle
};

/** @internal
    Function coverts Nvme Model number into Unicodestring.

    @param NvmeController

    @retval EFI_STATUS
    @endinternal
**/
EFI_STATUS
GetNvmeUnicodeStringName (
    NVME_RST_INTERFACE              *NvmeController,
    NVME_ADMIN_CONTROLLER_DATA      *IdentifyControllerData
)
{
    EFI_STATUS                  Status=EFI_SUCCESS;
    UINT16                      DeviceName[41];
    CHAR8                       Language[] = "en-US";
    EFI_UNICODE_STRING_TABLE    *tempUnicodeTable;
    UINT32                      Index;
    
    gBS->SetMem(DeviceName, sizeof(DeviceName), 0);

    for (Index = 0; Index < 40; Index ++) {
        DeviceName[Index] = ((UINT8 *)IdentifyControllerData->Mn)[Index];
    }

    DeviceName[40] = 0; // Word
    
    // Remove the spaces from the end of the device name
    for (Index = 39; Index > 0; Index-- ) {
        
        if (DeviceName[Index] != 0x20) { 
             break;
        }
        DeviceName[Index] = 0;
    }

    Status = gBS->AllocatePool ( EfiBootServicesData,
                                 sizeof (EFI_UNICODE_STRING_TABLE) * 2,
                                 (VOID**)&tempUnicodeTable
                                 );

    if (EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return Status;
    }

    gBS->SetMem(tempUnicodeTable, sizeof(EFI_UNICODE_STRING_TABLE) * 2, 0);

    Status = gBS->AllocatePool ( EfiBootServicesData,
                                 sizeof (Language),
                                (VOID**)&tempUnicodeTable[0].Language
                                );

    if (EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return Status;
    }

    Status = gBS->AllocatePool ( EfiBootServicesData,
                                 sizeof (DeviceName),
                                 (VOID**)&tempUnicodeTable[0].UnicodeString
                                 );

    if (EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return Status;
    }

    gBS->CopyMem(tempUnicodeTable[0].Language, &Language, sizeof(Language)); 
    gBS->CopyMem(tempUnicodeTable[0].UnicodeString, DeviceName, sizeof (DeviceName)); 
    tempUnicodeTable[1].Language = NULL;
    tempUnicodeTable[1].UnicodeString = NULL;
    NvmeController->UDeviceName = tempUnicodeTable;

    return Status;
}

/** @internal
    Function Get NvmeIdentifyData

    @param NvmeDevice
    @param NamespaceId
    @param Buffer

    @retval EFI_STATUS
    @endinternal
**/
EFI_STATUS
GetNvmeIdentifyData (
  IN  EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL    *NvmeDevice,
  IN  UINT32                                NamespaceId,
  OUT VOID                                  *Buffer
  )
{
    EFI_STATUS                                Status;
    EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET  NvmeCommandPacket;
    EFI_NVM_EXPRESS_COMMAND                   NvmeCmd;
    EFI_NVM_EXPRESS_COMPLETION                NvmeCompletion;
    
    // Clear the Global gNvmeCommandPacket structure to Zero
    gBS->SetMem( &NvmeCommandPacket, sizeof(EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET), 0 );
    
    // Clear Global Nvm Express Admin Command to Zero
    gBS->SetMem(&NvmeCmd, sizeof(EFI_NVM_EXPRESS_COMMAND), 0);
    
    // Clear Global Nvm Express completion structure to Zero
    gBS->SetMem(&NvmeCompletion, sizeof(EFI_NVM_EXPRESS_COMPLETION), 0);
    NvmeCmd.Cdw0.Opcode = 0x06;
    
    NvmeCmd.Nsid                     = NamespaceId;
    NvmeCommandPacket.NvmeCmd        = &NvmeCmd;
    NvmeCommandPacket.NvmeCompletion = &NvmeCompletion;
    NvmeCommandPacket.TransferBuffer = Buffer;
    NvmeCommandPacket.TransferLength = sizeof (NVME_ADMIN_CONTROLLER_DATA);
    NvmeCommandPacket.CommandTimeout = NVME_COMMAND_TIMEOUT * 10000000;   // Timeout in 100ns Unit
    NvmeCommandPacket.QueueType      = 0;              // 0 - Admin Command type, 1- I/O command type 
    //
    // Set bit 0 (Cns bit) to 1 to identify a controller
    //
    NvmeCmd.Cdw10                	= 1;
    NvmeCmd.Flags                	= CDW10_VALID;
    
    Status = NvmeDevice->PassThru (NvmeDevice, NamespaceId, &NvmeCommandPacket, NULL);
    
    return Status;
}
/** @internal
    Function to match PortNumber from device path instance with NameSpaceId

    @param DevicePath 
    @param NamespaceId

    @retval TRUE    - DevicePath instance matched with NameSpaceId
    @retval FALSE   - DevicePath instance not matched with NameSpaceId
    @endinternal
**/
BOOLEAN
IsDevPathMatchWithNamespaceId(
    IN  NVME_RST_INTERFACE        *NvmeDeviceInterface,
    IN  EFI_DEVICE_PATH_PROTOCOL  *DevicePath,
    IN  UINT32                    NamespaceId
)
{
    EFI_DEVICE_PATH_PROTOCOL    *DpNode;
    SATA_DEVICE_PATH            *SataDpNode;
    UINT16                       Index = 0;
	
    //Get sata device path node
    for( DpNode = DevicePath; !IsDevicePathEnd(DpNode); DpNode = NextDevicePathNode(DpNode)) {
        if( (DevicePathType(DpNode) == MESSAGING_DEVICE_PATH) &&
            (DevicePathSubType(DpNode) == MSG_SATA_DP)) {
            break;
        }
    }
    

    if (IsDevicePathEnd(DpNode))
        return FALSE;

    SataDpNode = (SATA_DEVICE_PATH*)DpNode;
    
    // Finds NameSpaceId from virtual port number for RST re mapping enabled case.
	// 1 << x = HBAPortNumber; NameSpaceId = x + 1; 
    while (SataDpNode->HBAPortNumber >> Index) {
        Index++;
    }

    if (NamespaceId == Index) {
        NvmeDeviceInterface->HBAPortNumber = SataDpNode->HBAPortNumber;
        NvmeDeviceInterface->PortMultiplierPortNumber = SataDpNode->PortMultiplierPortNumber;
        return TRUE;
    }
    return FALSE;
}

/**
    Installs Security protocol on new Device Handle and added child for PCI IO protocol.

    @param This 
    @param ControllerHandle 
    @param NvmePassthruProtocol 

    @retval EFI_STATUS

**/
EFI_STATUS
InstallSecurityProtocol (
    IN  EFI_DRIVER_BINDING_PROTOCOL           *This,
    IN  EFI_HANDLE                            ControllerHandle,
    IN  EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL    *NvmePassthruProtocol
) 
{
    EFI_STATUS                              Status;   
    UINT32                                  NamespaceId;
    VOID                                    *AmiHddSecurityEndProtocol = NULL;    
    EFI_PCI_IO_PROTOCOL                     *PciIo = NULL;
    NVME_RST_INTERFACE                      *NvmeDeviceInterface = NULL;
    NVME_ADMIN_CONTROLLER_DATA              *ControllerData;
    EFI_OPEN_PROTOCOL_INFORMATION_ENTRY     *OpenInfoBuffer;
    UINTN                                   EntryCount;
    UINTN                                   OpenInfoIndex;
    EFI_HANDLE                              DeviceHandle;
    EFI_DEVICE_PATH_PROTOCOL                *DevicePath;
    
    // Getting the detected NamespaceId for the each of drive
    // Due to the fact that RAID Driver expects other value of NamespaceId parameter than AHCI driver,
    // need to send the Identify Controller command twice - once with the NamespaceId retrieved
    // using GetNextNamespace. If it fails we need to set NamespaceId = 0.      
    
    Status = gBS->HandleProtocol (
                            ControllerHandle,
                            &gEfiPciIoProtocolGuid,
                            (VOID **)&PciIo
                            );
    if(EFI_ERROR(Status)) {
        return Status;
    }
    
    NamespaceId = 0xFFFFFFFF;
    while (TRUE) {
        
        Status = NvmePassthruProtocol->GetNextNamespace (NvmePassthruProtocol, &NamespaceId);          

        if (EFI_ERROR (Status)) {
            DEBUG ((DEBUG_INFO, "NamespaceId = %x Status = %r \n",NamespaceId, Status));
            
            //If Namespace is not found, return Success
            if(Status == EFI_NOT_FOUND) 
                Status = EFI_SUCCESS;
            
            return Status;
        }
        
        Status = gBS->AllocatePool (
                             EfiBootServicesData,
                             sizeof(NVME_RST_INTERFACE),
                             (VOID**)&NvmeDeviceInterface);
        
        if (EFI_ERROR (Status)) {
            DEBUG ((DEBUG_INFO, "Memory Allocation failed!!! Status = %r \n", Status));
            ASSERT_EFI_ERROR(Status); 
            return Status;
        }
    
        ZeroMem (NvmeDeviceInterface, sizeof(NVME_RST_INTERFACE));              
    
        // Get the IdentifyData
        Status = gBS->AllocatePool (
                               EfiBootServicesData,
                               sizeof (NVME_ADMIN_CONTROLLER_DATA),
                               (VOID**)&ControllerData
                               );
        if (EFI_ERROR (Status)) {
            DEBUG ((DEBUG_INFO, "Memory Allocation failed!!! Status = %r \n", Status));
            ASSERT_EFI_ERROR(Status); 
            return Status;
        }
        
        ZeroMem (ControllerData, sizeof(NVME_ADMIN_CONTROLLER_DATA));
               
        Status = GetNvmeIdentifyData (NvmePassthruProtocol, NamespaceId, (VOID *)ControllerData);                       
    
        if (EFI_ERROR (Status)) {
            gBS->FreePool(ControllerData);
            gBS->FreePool(NvmeDeviceInterface);
            continue;
        }
        
        DeviceHandle = NULL;
        Status = gBS->InstallMultipleProtocolInterfaces (
                                                   &DeviceHandle,
                                                   &gAmiRstPasswordDeviceProtocolGuid,
                                                   NvmeDeviceInterface,
                                                   NULL
                                                   );
        if (EFI_ERROR (Status)) {
            gBS->FreePool(ControllerData);
            gBS->FreePool(NvmeDeviceInterface);
            continue;
        }
        
        // Open PCI IO protocol by CHILD
        Status = gBS->OpenProtocol (
                                ControllerHandle,
                                &gEfiPciIoProtocolGuid,
                                (VOID **)&PciIo,
                                This->DriverBindingHandle,     
                                DeviceHandle,   
                                EFI_OPEN_PROTOCOL_BY_CHILD_CONTROLLER);
        
        if (EFI_ERROR (Status)) {
            gBS->UninstallProtocolInterface (
                                        DeviceHandle, 
                                        &gAmiRstPasswordDeviceProtocolGuid, 
                                        NULL);
            gBS->FreePool(NvmeDeviceInterface);
            gBS->FreePool(ControllerData);
            continue;
        }
        
        DEBUG ((DEBUG_INFO, "NamespaceId = %x\n",NamespaceId));
        DEBUG ((DEBUG_INFO, "Optional Admin Command Support = %x\n",ControllerData->Oacs));        
        DEBUG ((DEBUG_INFO, "PCI Vendor ID = %x\n",ControllerData->Vid));                 
        DEBUG ((DEBUG_INFO, "PCI sub-system vendor ID = %x\n",ControllerData->Ssvid));                                          
        NvmeDeviceInterface->Signature = RST_PWD_SIGNATURE;
        NvmeDeviceInterface->RstControlled = TRUE;                    //use this flag in smm driver
        NvmeDeviceInterface->RstControllerHandle = ControllerHandle;  
        NvmeDeviceInterface->ControllerHandle = DeviceHandle;    
        NvmeDeviceInterface->PciIO = PciIo;
        NvmeDeviceInterface->EfiNvmExpressPassThru = NvmePassthruProtocol;
        NvmeDeviceInterface->RstNamespaceId = NamespaceId;              
        NvmeDeviceInterface->OACS = ControllerData->Oacs;
        GetNvmeUnicodeStringName(NvmeDeviceInterface, ControllerData);
        
        Status = gBS->OpenProtocolInformation (
                                  ControllerHandle,
                                  &gEfiPciIoProtocolGuid,
                                  &OpenInfoBuffer,
                                  &EntryCount);  
                    
        if(EFI_ERROR(Status)) {
            gBS->UninstallProtocolInterface (
                                        DeviceHandle, 
                                        &gAmiRstPasswordDeviceProtocolGuid, 
                                        NULL);
            gBS->FreePool(NvmeDeviceInterface);
            gBS->FreePool(ControllerData);
            continue;
        }
        for (OpenInfoIndex = 0; OpenInfoIndex < EntryCount; OpenInfoIndex++) {
            if ((OpenInfoBuffer[OpenInfoIndex].Attributes & EFI_OPEN_PROTOCOL_BY_CHILD_CONTROLLER) != 0) {           
                Status = gBS->HandleProtocol (
                                        OpenInfoBuffer[OpenInfoIndex].ControllerHandle,
                                        &gEfiDevicePathProtocolGuid,
                                        (VOID *) &DevicePath);
                if(EFI_ERROR(Status)) {
                    continue;
                }
                    //Save BlockIo handle for reconnecting after device unlock
                if (IsDevPathMatchWithNamespaceId(NvmeDeviceInterface, DevicePath, NamespaceId)) {
                    NvmeDeviceInterface->RstDeviceHandle = OpenInfoBuffer[OpenInfoIndex].ControllerHandle;
                    Status = gBS->HandleProtocol (
                                  NvmeDeviceInterface->RstDeviceHandle,
                                  &gEfiStorageSecurityCommandProtocolGuid,
                                  (VOID **) &(NvmeDeviceInterface->EfiStorageSecInterface));
                    if(!EFI_ERROR(Status)) {
                        break;
                    }
                }
            }
        }

        //Lenovo_eModule_Files_Override Start
        {
            NVME_ADMIN_CONTROLLER_DATA               *LnvControllerData;
            
            
            // Get the IdentifyData
            Status = gBS->AllocatePool (EfiBootServicesData,
                                   sizeof (NVME_ADMIN_CONTROLLER_DATA),
                                   (VOID**)&LnvControllerData
                                   );
            if(!EFI_ERROR(Status))
            {
                gBS->SetMem(LnvControllerData, sizeof(NVME_ADMIN_CONTROLLER_DATA), 0);
                
                gBS->CopyMem((UINT8 *)LnvControllerData, (UINT8 *)ControllerData, sizeof(NVME_ADMIN_CONTROLLER_DATA));
                
                NvmeDeviceInterface->IdentifyData = LnvControllerData;
                LEM_DEBUG ((DEBUG_INFO, "  init NvmeDeviceInterface.IdentifyData \n"));
            }
        }
        //Lenovo_eModule_Files_Override End 
        
        // For Raid driver password , need to set SELECT_SAT3_OPAL_SECURITY_PROTOCOL = 0.
        // Install HDDSecurity protocol for NVMe device that supports ATA security Protocol
        if(gNvmeSecurityInitProtocol == NULL) {
            gBS->LocateProtocol(&gAmiHddSecurityInitProtocolGuid,
                                 NULL,
                                (VOID **) &gNvmeSecurityInitProtocol);   
        }
        if( gNvmeSecurityInitProtocol != NULL) {
            Status = gNvmeSecurityInitProtocol->InstallSecurityInterface(NvmeDeviceInterface, AmiStorageInterfaceNvme ); 
        }
        
        // If install SAT3 security interface fail/unsupported then install Tcg security
        if (EFI_ERROR (Status) || (gNvmeSecurityInitProtocol == NULL)) {
		
            if(gNvmeTcgStorageSecurityInitProtocol == NULL) {
                Status = gBS->LocateProtocol(&gAmiTcgStorageSecurityInitProtocolGuid,
                                               NULL,
                                              (VOID **)&gNvmeTcgStorageSecurityInitProtocol);
											  
				if(EFI_ERROR(Status)) {
		            gBS->UninstallProtocolInterface (
		                                        DeviceHandle, 
		                                        &gAmiRstPasswordDeviceProtocolGuid, 
		                                        NULL);
		            gBS->FreePool(NvmeDeviceInterface);
					gBS->FreePool(ControllerData);
					continue;
				}
            }

                                
            if ( NvmeDeviceInterface->EfiStorageSecInterface != NULL) {
                Status = gNvmeTcgStorageSecurityInitProtocol->InstallSecurityInterface(NvmeDeviceInterface, AmiStorageInterfaceNvme);
            } else {
                gBS->UninstallProtocolInterface (
                                            DeviceHandle, 
                                            &gAmiRstPasswordDeviceProtocolGuid, 
                                            NULL);
                gBS->FreePool(NvmeDeviceInterface);
                gBS->FreePool(ControllerData);
                continue;
            }
        }
    
        // If one of security interface installed successfully , invoke TSE to verify password
        if (!EFI_ERROR (Status)) {   
            Status = gBS->HandleProtocol ( 
                                    DeviceHandle, 
                                    &gAmiHddSecurityEndProtocolGuid, 
                                    &AmiHddSecurityEndProtocol
                                    );
      
            if(!EFI_ERROR(Status)) { 
                // Protocol already installed on the Controller handle.
                // UnInstall and Install back the protocol interface to Notify the Password verification 
                Status = gBS->UninstallProtocolInterface (
                                                  DeviceHandle, 
                                                  &gAmiHddSecurityEndProtocolGuid, 
                                                  NULL);
                ASSERT_EFI_ERROR(Status);
            }
            // This will notify AMITSE to invoke the HDD password Screen
            Status = gBS->InstallProtocolInterface (
                                             &DeviceHandle, 
                                             &gAmiHddSecurityEndProtocolGuid, 
                                             EFI_NATIVE_INTERFACE,
                                             NULL
                                             );
        }     
    }
	if(ControllerData) {
		gBS->FreePool(ControllerData);
    }
    return Status;
}
/**

    Checks whether it is a Nvme RST controller or not. 
    If 'yes', return SUCCESS else ERROR

    @param This 
    @param Controller 
    @param RemainingDevicePath 

    @retval EFI_STATUS

                  

**/

EFI_STATUS
EFIAPI
NvmeRstPwdSupported (
    IN  EFI_DRIVER_BINDING_PROTOCOL      *This,
    IN  EFI_HANDLE                       Controller,
    IN  EFI_DEVICE_PATH_PROTOCOL         *RemainingDevicePath
) 
{
    EFI_STATUS                              Status;
    EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL      *NvmePassthruProtocol;
    VOID                                    *RstStatusProtocol;    

    // Open gEfiNvmExpressPassThruProtocolGuid BY_DRIVER to get notification 
    // for EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL Reinstallation/Uninstallation.
    //
    Status = gBS->OpenProtocol( Controller,
                                &gEfiNvmExpressPassThruProtocolGuid,
                                (VOID **)&NvmePassthruProtocol,
                                This->DriverBindingHandle,
                                Controller,
                                EFI_OPEN_PROTOCOL_BY_DRIVER);
    if (EFI_ERROR (Status)) {
        return Status;
    }
    
    gBS->CloseProtocol (Controller,
                        &gEfiNvmExpressPassThruProtocolGuid,
                        This->DriverBindingHandle,
                        Controller );
    
    // Check if gAmiNvmeControllerProtocolGuid is installed on the controller
    Status = gBS->OpenProtocol( Controller,
                                &gAmiNvmeControllerProtocolGuid,
                                NULL,
                                This->DriverBindingHandle,
                                Controller,
                                EFI_OPEN_PROTOCOL_TEST_PROTOCOL);

    if(!EFI_ERROR(Status)){
        return EFI_UNSUPPORTED;
    }
    
    // Find RstStatusProtocol to determine RST is run or not
    Status = gBS->LocateProtocol (
                    &gRstStatusProtocolGuid,
                    NULL,
                    (VOID **)&RstStatusProtocol
                    );
    
    if (EFI_ERROR (Status)) {
        return EFI_UNSUPPORTED;
    }
    return EFI_SUCCESS;
}
/**
    Installs HddSecurity or TcgStorageSecurity protocol for 
    NVMe devices handled by RST driver.
        
    @param This 
    @param Controller 
    @param RemainingDevicePath 

    @retval 
        EFI_STATUS

**/
EFI_STATUS 
EFIAPI
NvmeRstPwdStart (
    IN  EFI_DRIVER_BINDING_PROTOCOL      *This,
    IN  EFI_HANDLE                       Controller,
    IN  EFI_DEVICE_PATH_PROTOCOL         *RemainingDevicePath
){
    EFI_STATUS                              Status;
    EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL      *NvmePassthruProtocol;
    
    // Open gEfiNvmExpressPassThruProtocolGuid BY_DRIVER to get notification 
    // for EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL Reinstallation/Uninstallation.
    //
    Status = gBS->OpenProtocol( Controller,
                                &gEfiNvmExpressPassThruProtocolGuid,
                                (VOID **)&NvmePassthruProtocol,
                                This->DriverBindingHandle,
                                Controller,
                                EFI_OPEN_PROTOCOL_BY_DRIVER);
    if (EFI_ERROR (Status)) {
        return Status;
    }
    
    Status = InstallSecurityProtocol(This, Controller, NvmePassthruProtocol);
    
    if(EFI_ERROR(Status)) {
        gBS->CloseProtocol (Controller,
                            &gEfiNvmExpressPassThruProtocolGuid,
                            This->DriverBindingHandle,
                            Controller );
    }
    
    return Status;
}

/**
    Uninstall all devices installed in start procedure.

    @param This 
    @param Controller 
    @param NumberOfChildren 
    @param ChildHandleBuffer 

    @retval EFI_STATUS

**/
EFI_STATUS 
EFIAPI
NvmeRstPwdStop (
    IN  EFI_DRIVER_BINDING_PROTOCOL *This,
    IN  EFI_HANDLE                  Controller,
    IN  UINTN                       NumberOfChildren,
    IN  EFI_HANDLE                  *ChildHandleBuffer
 ) {
    EFI_STATUS                         Status;
    NVME_RST_INTERFACE                 *NvmeRstInterface = NULL;
    UINTN                              Index = 0;
    
    // Check if gEfiNvmExpressPassThruProtocolGuid is installed on the device
    Status = gBS->OpenProtocol( Controller,
                        &gEfiNvmExpressPassThruProtocolGuid,
                        NULL,
                        This->DriverBindingHandle,
                        Controller,
                        EFI_OPEN_PROTOCOL_TEST_PROTOCOL);
    
    if (EFI_ERROR(Status)) {
        return EFI_DEVICE_ERROR;
    }
    
    while (NumberOfChildren) {
        
        // Does the child handle have the RSTPasswordDeviceProtocol instance
        Status = gBS->OpenProtocol(
                        ChildHandleBuffer[Index],
                        &gAmiRstPasswordDeviceProtocolGuid,
                        (VOID **)&NvmeRstInterface,
                        This->DriverBindingHandle,     
                        Controller,
                        EFI_OPEN_PROTOCOL_GET_PROTOCOL);
        
        
        if (EFI_ERROR(Status)) {
            return EFI_DEVICE_ERROR;
        }
        
        // Before un-installing HDD security check whether it is installed or not
        Status = gBS->OpenProtocol( ChildHandleBuffer[Index],
                                   &gAmiHddSecurityProtocolGuid,
                                   NULL,
                                   This->DriverBindingHandle,
                                   Controller, 
                                   EFI_OPEN_PROTOCOL_TEST_PROTOCOL
                                  );

        if ( Status == EFI_SUCCESS ) {
            if( gNvmeSecurityInitProtocol != NULL) {         
                gNvmeSecurityInitProtocol->StopSecurityModeSupport( 
                                                        NvmeRstInterface,  
                                                        AmiStorageInterfaceNvme);
            }
        }

        // Before un-installing TCGStoragesecurity check whether it is installed or not
        Status = gBS->OpenProtocol( ChildHandleBuffer[Index],
                                   &gAmiTcgStorageSecurityProtocolGuid,
                                   NULL,
                                   This->DriverBindingHandle,
                                   Controller,
                                   EFI_OPEN_PROTOCOL_TEST_PROTOCOL);

        if ( Status == EFI_SUCCESS ) {
            if( gNvmeTcgStorageSecurityInitProtocol != NULL) {
                gNvmeTcgStorageSecurityInitProtocol->StopSecurityModeSupport( 
                                                                  NvmeRstInterface, 
                                                                  AmiStorageInterfaceNvme);
            }
        }

        Status = gBS->UninstallMultipleProtocolInterfaces (
                                                   ChildHandleBuffer[Index],
                                                   &gAmiRstPasswordDeviceProtocolGuid,
                                                   NvmeRstInterface,
                                                   NULL);
												   
        if (EFI_ERROR(Status)) {
            return EFI_DEVICE_ERROR;
        }
        Index++;
        NumberOfChildren --;
        
        if (NvmeRstInterface->UDeviceName) {
            gBS->FreePool (NvmeRstInterface->UDeviceName->Language);
            gBS->FreePool (NvmeRstInterface->UDeviceName->UnicodeString);
            gBS->FreePool (NvmeRstInterface->UDeviceName);
        }
        gBS->FreePool(NvmeRstInterface);
    }
    
    Status = gBS->CloseProtocol ( 
                            Controller,
                            &gEfiNvmExpressPassThruProtocolGuid,
                            This->DriverBindingHandle,
                            Controller);
    return Status;
}
/** @internal
    
    Function NvmeRstPasswordEntryPoint

    @param ImageHandle
    @param *SystemTable
    
    @retval EFI_STATUS
    @endinternal
**/

EFI_STATUS
EFIAPI
NvmeRstPasswordEntryPoint (
    IN  EFI_HANDLE        ImageHandle,
    IN  EFI_SYSTEM_TABLE  *SystemTable
)
{
    EFI_STATUS Status;
   
    gNvmeRstPwdDrverBinding.DriverBindingHandle = ImageHandle;
    gNvmeRstPwdDrverBinding.ImageHandle = ImageHandle;
    
    
    Status = gBS->InstallMultipleProtocolInterfaces(
                                    &gNvmeRstPwdDrverBinding.DriverBindingHandle,
                                    &gEfiDriverBindingProtocolGuid, &gNvmeRstPwdDrverBinding,
                                    NULL);
    return Status;
    
}

