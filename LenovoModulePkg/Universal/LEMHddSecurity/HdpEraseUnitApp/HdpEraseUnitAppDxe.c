//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\Lenovo\OEMEM\HddSecurity\HdpEraseApp\HdpEraseApp.c   2012/12/1 15:17:18 DerekLun $
//
// $Revision: 1 $
//
// $Date:2012/12/1 15:17:35  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Lenovo\OEMEM\HddSecurity\HdpEraseApp\HdpEraseApp.c $
//
// 1. 2012/12/1 15:17:56	DerekLun
//   Support Lenovo HDP Erase Application Feature
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: HdpEraseApp.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <efi.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <LEMHddSecurity.h>
#include <Protocol\LegacyBiosExt.h>
#include <Protocol\PciIo.h>
#include <Protocol\PciRootBridgeIo.h>
#include <protocol\BlockIo.h>
//#include <Protocol\PDiskInfo.h>
//#include <Protocol\PIDEController.h>
#include <HdpEraseUnitAppDxe.H>
#include <Protocol\DevicePath.h>
#if defined RsdpPlus_SUPPORT && RsdpPlus_SUPPORT == 1
#include <Protocol\ManageShadowProtocol.h>
#endif
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <Protocol\LEMDiskRelatedProtocol.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:  FreeBuffer
    Description:This routine will release the memroy
        
    @param[in]void * Address
    
    @retval   
    
**/
void
FreeBuffer(
	IN	void * Address
)
{
	if(Address)
		pBS->FreePool(Address);
		
	return;
}
 
/**
    Procedure:  CopyTableToHighMemory
    Description:This function will allocate and copy data to high memory.
        
    @param[in]void * HdsTable - point to the hds info table.
    
    @retval   EFI_STATUS
    
**/
EFI_STATUS
CopyTableToHighMemory(
	IN	void * HdsTable
)
{
	EFI_STATUS	Status =EFI_SUCCESS;
	LNV_HDPS_TABLE_ADDRESS	HdsAddrStructure ;
	EFI_LEGACY_BIOS_PROTOCOL *LegacyBiosProtocol=NULL;
#if defined RsdpPlus_SUPPORT && RsdpPlus_SUPPORT == 1	
	MANAGE_SHADOW_RAM_PROTOCOL	*ManageShadowRamProtocol =NULL;
//	EFI_GUID EfiLegacyBiosProtocolGuid = EFI_LEGACY_BIOS_PROTOCOL_GUID;
	EFI_GUID gManageShadowRamProtocolGuid = MANAGE_SHADOW_RAM_PROTOCOL_GUID;
#endif
	void * LegacyRegionAddress =NULL , *HighAddr = NULL;
    UINT8	String[] = {'_','L','N','V','H','D','S','_'};
#if defined RsdpPlus_SUPPORT && RsdpPlus_SUPPORT == 1   
    BOOLEAN                     ExitToSetupFlag;
    UINTN                       DataSize;
#endif
    
#if defined RsdpPlus_SUPPORT && RsdpPlus_SUPPORT == 1 
    DataSize = sizeof(ExitToSetupFlag);
    Status = pRS->GetVariable(
                 L"Exitflag",
                 &gManageShadowRamProtocolGuid,
                 NULL,
                 &DataSize,
                 &ExitToSetupFlag);
    if(!EFI_ERROR(Status)) return EFI_ALREADY_STARTED;
#endif
    
	MemSet((UINT8*)&HdsAddrStructure,sizeof(LNV_HDPS_TABLE_ADDRESS),0x00);
    MemCpy((UINT8*)HdsAddrStructure.Signature,(UINT8*)String,sizeof(String));

    //Allocate the runtime data address to store hds info table.
    Status = pBS->AllocatePool(EfiRuntimeServicesData,sizeof(LNV_HDPS_TABLE),&HighAddr);
    if(EFI_ERROR(Status))   return  Status;

    //Copy data to high memory 
    MemCpy((UINT8*)HighAddr,(UINT8*)HdsTable,sizeof(LNV_HDPS_TABLE));

    //record high address to F000, tool will find it.
    HdsAddrStructure.HDPTableAddr = (UINT64)HighAddr; 

	Status = pBS->LocateProtocol(&gEfiLegacyBiosProtocolGuid,
                                 NULL,
                                &LegacyBiosProtocol);
    
    if(!EFI_ERROR(Status)){	//CSM ON
    	
        Status = LegacyBiosProtocol->GetLegacyRegion(LegacyBiosProtocol,
                                   (UINTN)sizeof(LNV_HDPS_TABLE_ADDRESS),
                                   F0000_BIT |E0000_BIT,
                                   0x10,
                                   &LegacyRegionAddress);
        if(EFI_ERROR(Status)) return Status;
    
        Status = LegacyBiosProtocol->CopyLegacyRegion(LegacyBiosProtocol,
                                    (UINTN) sizeof(LNV_HDPS_TABLE_ADDRESS),
                                    LegacyRegionAddress,
                                    (VOID *) &HdsAddrStructure);
    } else {    //CSM off
#if defined RsdpPlus_SUPPORT && RsdpPlus_SUPPORT == 1
    	Status = pBS->LocateProtocol(&gManageShadowRamProtocolGuid,NULL,&ManageShadowRamProtocol);
        if(EFI_ERROR(Status))	return	Status;

    	Status = ManageShadowRamProtocol->HeapToF000((UINT8*)&HdsAddrStructure,16,(UINTN)sizeof(LNV_HDPS_TABLE_ADDRESS),NULL);
        if(EFI_ERROR(Status))	{
    		Status = ManageShadowRamProtocol->HeapToE000((UINT8*)&HdsAddrStructure,16,(UINTN) sizeof(LNV_HDPS_TABLE_ADDRESS),NULL);
		}
#endif
    }

    return	Status;
}
 
/**
    Procedure:  CopyTableToRuntimeMemory
    Description:This function will allocate and copy data to runtime memory.
        
    @param[in]void * HdsTable - point to the hds info table.
    
    @retval   EFI_STATUS
    
**/
EFI_STATUS
CopyTableToRuntimeMemory(
	IN	void * HdsTable
)
{
	EFI_STATUS	Status =EFI_SUCCESS;
	EFI_LEGACY_BIOS_PROTOCOL *LegacyBiosProtocol=NULL;
#if defined RsdpPlus_SUPPORT && RsdpPlus_SUPPORT == 1   
	MANAGE_SHADOW_RAM_PROTOCOL	*ManageShadowRamProtocol =NULL;
//	EFI_GUID EfiLegacyBiosProtocolGuid = EFI_LEGACY_BIOS_PROTOCOL_GUID;
	EFI_GUID gManageShadowRamProtocolGuid = MANAGE_SHADOW_RAM_PROTOCOL_GUID;
#endif
	void * LegacyRegionAddress =NULL;
#if defined RsdpPlus_SUPPORT && RsdpPlus_SUPPORT == 1 
    BOOLEAN                     ExitToSetupFlag;
    UINTN                       DataSize;
#endif
    
#if defined RsdpPlus_SUPPORT && RsdpPlus_SUPPORT == 1 
    DataSize = sizeof(ExitToSetupFlag);
    Status = pRS->GetVariable(
                 L"Exitflag",
                 &gManageShadowRamProtocolGuid,
                 NULL,
                 &DataSize,
                 &ExitToSetupFlag);
    if(!EFI_ERROR(Status)) return EFI_ALREADY_STARTED;
#endif
    
	Status = pBS->LocateProtocol(&gEfiLegacyBiosProtocolGuid,
                                 NULL,
                                &LegacyBiosProtocol);
    
    if(!EFI_ERROR(Status)){	//CSM ON
    	
        Status = LegacyBiosProtocol->GetLegacyRegion(LegacyBiosProtocol,
                                            (UINTN)sizeof(LNV_HDPS_TABLE),
                                            F0000_BIT |E0000_BIT,
                                            0x10,
                                            &LegacyRegionAddress);
        
        LEM_DEBUG (( DEBUG_VERBOSE, "CopyTableToRuntimeMemory get legacy region status is %r \n",Status));
    
        if(EFI_ERROR(Status))        return Status;
    
        Status = LegacyBiosProtocol->CopyLegacyRegion(LegacyBiosProtocol,
                                            (UINTN) sizeof(LNV_HDPS_TABLE),
                                            LegacyRegionAddress,
                                            (VOID *) HdsTable);
    } else {    //CSM off
#if defined RsdpPlus_SUPPORT && RsdpPlus_SUPPORT == 1   
    	Status = pBS->LocateProtocol(&gManageShadowRamProtocolGuid,NULL,&ManageShadowRamProtocol);
        if(EFI_ERROR(Status))	return	Status;

    	Status = ManageShadowRamProtocol->HeapToF000((UINT8*)HdsTable,16,(UINTN)sizeof(LNV_HDPS_TABLE),NULL);
        if(EFI_ERROR(Status))	{
    		Status = ManageShadowRamProtocol->HeapToE000((UINT8*)HdsTable,16,(UINTN) sizeof(LNV_HDPS_TABLE),NULL);
		}
#endif 
    }
    
    return	Status;

}
 
/**
    Procedure:  CreateRuntimeTableEvent
    Description:This Event will create the runtime table for app referrence.
        
    @param[in]EFI_EVENT Event, 
    @param[in]VOID *Context
    
    @retval   EFI_STATUS
    
**/
EFI_STATUS
CreateRuntimeTableEvent( 
	IN EFI_EVENT Event, 
	IN VOID *Context
	)
{
	EFI_STATUS	Status = EFI_SUCCESS;
	LNV_HDPS_TABLE	HdsTable={0};
	UINT8	String[] = {'_','L','N','V','H','D','S','_'};
	UINT8	i=0,TotalPortNums = 0,PortIndex=0,PrintedPortNum=0,ActualPortNum=0;
	UINT8	HardDiskName[40]={0x00};
	LEM_HDD_SECURITY_CONFIG          SecurityConfig;
	IDENTIFY_DATA   * IdentifyDriveInfo=NULL;
    LEM_SATA_PORT_OVERRIDE_PROTOCOL   *LemHddPortOverrideProtocol = NULL;
    LEM_DISK_RELATED_PROTOCOL         *LemDiskRelatedPortocol = NULL;

    LEM_DEBUG (( DEBUG_VERBOSE, "CreateRuntimeTableEvent \n"));
    
    Status = pBS->CloseEvent (Event);
    
	MemSet((UINT8*)&HdsTable,sizeof(LNV_HDPS_TABLE),0x00);
	
	//
	//Create the signature
	//
	MemCpy((UINT8*)HdsTable.Signature,(UINT8*)String,sizeof(String));
	HdsTable.StrucSize = sizeof(LNV_HDPS_TABLE);
	
    if(LemHddPortOverrideProtocol == NULL){
         Status = pBS->LocateProtocol(&gEfiLEMSataPortOverrideProtocolGuid,NULL, &LemHddPortOverrideProtocol);
         if(EFI_ERROR(Status))  goto Exit;
    }

    if(LemDiskRelatedPortocol == NULL){
         Status = pBS->LocateProtocol(&gEfiLEMDiskRelatedProtocolGuid,NULL, &LemDiskRelatedPortocol);
        if(EFI_ERROR(Status))  goto Exit;
    }

    Status = LemHddPortOverrideProtocol->ReadSataPortNums(&TotalPortNums);
    if(EFI_ERROR(Status))  goto Exit;

	//will be overrided by actual number
	HdsTable.NumberOfHdd = TotalPortNums;

	//fill the setup display port number

    Status = pBS->AllocatePool(EfiBootServicesData, sizeof (IDENTIFY_DATA), &IdentifyDriveInfo);
    if(EFI_ERROR(Status)) goto Exit;

    LEM_DEBUG (( DEBUG_VERBOSE, "CreateRuntimeTableEvent total port numbers is %x \n",TotalPortNums));

    
    for(PortIndex=0; PortIndex<TotalPortNums; PortIndex++){
        
        Status = LemHddPortOverrideProtocol->ReadSataPortNumByIndex(0,PortIndex,&PrintedPortNum,&ActualPortNum);
        if(EFI_ERROR(Status))   continue;
        
        LEM_DEBUG (( DEBUG_VERBOSE, "CreateRuntimeTableEvent total PrintedPortNum is %x \n",PrintedPortNum));

        HdsTable.HDS_INFO[PortIndex].ActualHardDiskPortNumber = PrintedPortNum;
		HdsTable.HDS_INFO[PortIndex].SetupDisplayedHardDiskPortNumber = PrintedPortNum;
        //get the identify info, if null then no device present.
		
        MemSet((void*)IdentifyDriveInfo, sizeof(IDENTIFY_DATA), 0x00);
        Status = LemDiskRelatedPortocol->GetLemDiskIdentifyData(PrintedPortNum, IdentifyDriveInfo);
        if(EFI_ERROR(Status))   continue;
        if(IdentifyDriveInfo->General_Config_0 & EFI_ATAPI_DEVICE_IDENTIFY_DATA) continue; //not record cdrom
         
        HdsTable.HDS_INFO[PortIndex].Present =1;  //Identify this port has device
   
         //record the hdd name
		for (i = 0; i < 40; i += 2) {
    		HardDiskName[i] = IdentifyDriveInfo->Model_Number_27[i+1];
    		HardDiskName[i+1] =IdentifyDriveInfo->Model_Number_27[i];
    	}
    	
		LEM_DEBUG (( DEBUG_VERBOSE, "CreateRuntimeTableEvent 11 \n"));

    	//Copy the hdd name
		MemCpy((UINT8*)HdsTable.HDS_INFO[PortIndex].HardDiskName,(UINT8*)HardDiskName, sizeof(HardDiskName));

		LEM_DEBUG (( DEBUG_VERBOSE, "CreateRuntimeTableEvent 11 name is %s\n",HdsTable.HDS_INFO[PrintedPortNum].HardDiskName));

	    //Copy the serial numbers
	    MemCpy((UINT8*)HdsTable.HDS_INFO[PortIndex].HardDiskSerialNumber,(UINT8*)IdentifyDriveInfo->Serial_Number_10,20);

	    LEM_DEBUG (( DEBUG_VERBOSE, "CreateRuntimeTableEvent 12 name is %s\n",HdsTable.HDS_INFO[PrintedPortNum].HardDiskSerialNumber));

        //record the device security state.
        Status = pBS->LocateProtocol(&gEfiLEMDiskRelatedProtocolGuid,NULL, &LemDiskRelatedPortocol);
        if(EFI_ERROR(Status))  continue;    

        Status = LemDiskRelatedPortocol->GetLemHddSecurityConfig(PrintedPortNum, &SecurityConfig, FALSE);
        if(EFI_ERROR(Status))   continue;
            
        HdsTable.HDS_INFO[PortIndex].HardDiskPasswordStatus = (UINT8)SecurityConfig.UserPasswordStatus; 
        LEM_DEBUG (( DEBUG_VERBOSE, "CreateRuntimeTableEvent 13 name is %x\n",HdsTable.HDS_INFO[PrintedPortNum].HardDiskPasswordStatus));

    }

    FreeBuffer(IdentifyDriveInfo);
    
    #if HDP_ERASE_APP_USE_HIGH_MEMORY
        Status = CopyTableToHighMemory((void*)&HdsTable);
    #else
    	Status = CopyTableToRuntimeMemory((void*)&HdsTable);
    #endif

Exit:
	return  Status;
}
/**
    Procedure:  nohddpresent
    Description:This function will get the hdd number.
    Notes:     NO CALLS SHOULD BE MADE TO ANYTHING IN THIS COMPONENT  
     
    @param[in] 
    
    @retval    
    
**/
/*
BOOLEAN
nohddpresent()
{
	EFI_STATUS					Status;
	UINT8						SubClassCode =0;
    UINTN       				HandleCount ,Index,i;
  	UINT32              		IdeChannel = 0,IdeDevice=0,SataPortIndex=0 ,BufferSize=0;
    EFI_HANDLE  				*HandleBuffer =NULL;
	EFI_DISK_INFO_PROTOCOL	    *DiskInfo = NULL;
    EFI_DEVICE_PATH_PROTOCOL    *DevicePath =NULL;
    EFI_DEVICE_PATH_PROTOCOL    *DevicePathNode =NULL;
    PCI_DEVICE_PATH             *PciDevicePath=NULL;
    IDENTIFY_DATA               *IdentifyDriveInfo = NULL;
    EFI_GUID 		gEfiDiskInfoProtocolGuid = EFI_DISK_INFO_PROTOCOL_GUID;
    EFI_GUID        gEfiDevicePathProtocolGuid = EFI_DEVICE_PATH_PROTOCOL_GUID;


	//get the hdd numbers
    Status = pBS->LocateHandleBuffer (
                          ByProtocol,
                          &gEfiDiskInfoProtocolGuid,
                          NULL,
                          &HandleCount,
                          &HandleBuffer
                          );
    if (EFI_ERROR(Status) || HandleCount == 0) return TRUE; //no hdd disk present

	HddNumbers = (UINT8)HandleCount;

//	ISAHCIMODE = TRUE;
 
	for (Index = 0; Index < HandleCount; Index++) {

        Status = pBS->HandleProtocol (
                    HandleBuffer[Index],
                    &gEfiDevicePathProtocolGuid,
                    (VOID *) &DevicePath
                    );
        if(EFI_ERROR(Status))	continue;

        DevicePathNode = DevicePath;
        while (!isEndNode (DevicePathNode)) {
            if ((DevicePathNode->Type == HARDWARE_DEVICE_PATH) && 
                (DevicePathNode->SubType == HW_PCI_DP)) {
                PciDevicePath = (PCI_DEVICE_PATH *) DevicePathNode;
                break;
            }

            DevicePathNode = NEXT_NODE (DevicePathNode);
        }

        if (PciDevicePath == NULL) continue;


		//Get the Controller mode

		SubClassCode = GetControllerMode(PciDevicePath);
		if(SubClassCode == SCC_RAID_CONTROLLER )	continue;

        Status = pBS->HandleProtocol (
                            HandleBuffer[Index],
                            &gEfiDiskInfoProtocolGuid,
                            &DiskInfo
                            );
        if(EFI_ERROR(Status))	continue;

        Status = DiskInfo->WhichIde(DiskInfo,&IdeChannel,&IdeDevice);
        if(EFI_ERROR(Status)) continue; 

		BufferSize = sizeof(IDENTIFY_DATA);
    	Status = pBS->AllocatePool(EfiBootServicesData, BufferSize, &IdentifyDriveInfo);
		if(EFI_ERROR(Status))	continue;
			
		MemSet(IdentifyDriveInfo,BufferSize,0x00);

		Status = DiskInfo->Identify(DiskInfo,IdentifyDriveInfo,&BufferSize);
		if(EFI_ERROR(Status)){
			FreeBuffer(IdentifyDriveInfo);	
			continue;
		}

		//Don't record the atapi device
		if(IdentifyDriveInfo->General_Config_0 & BIT15){ 
			IS_CDROM[Index] = 1;
			FreeBuffer(IdentifyDriveInfo);	
			continue;	
		}
		
		//
		//Get the serial number
		//
		MemCpy(HDPSInfo[Index].HardDiskSerialNumber,IdentifyDriveInfo->Serial_Number_10,20);

		//record the hdd name
		for (i = 0; i < 40; i += 2) {
    		HDPSInfo[Index].HardDiskName[i] = IdentifyDriveInfo->Model_Number_27[i+1];
    		HDPSInfo[Index].HardDiskName[i+1] =IdentifyDriveInfo->Model_Number_27[i];
    	}

		if(SubClassCode ==SCC_AHCI_CONTROLLER)
		{
			//init the port numbers
			HDPSInfo[Index].ActualHardDiskPortNumber = IdeChannel;
		}
		else //IDE mode
		{
        	SataPortIndex = (IdeChannel * 2) + IdeDevice;                                                               
        	if (SataPortIndex == 1 || SataPortIndex == 2)   // SINDX ¡V Serial ATA Index (D31:F2)
            	SataPortIndex ^= 3;                            // Port 0 = Primary Master
                                                          // Port 2 = Primary Slave
                                                          // Port 1 = Secondary Master
                                                          // Port 3 = Secondary Slave            
        	if (PciDevicePath->Function == L_SATA1_FUN)    //Port 4, 5 in SATA2
            	SataPortIndex += 4; 

			HDPSInfo[Index].ActualHardDiskPortNumber = SataPortIndex;
		}
		
		FreeBuffer(IdentifyDriveInfo);	
	}
	return	FALSE;
}
*/
//LEM_D20150707_FL_LEMHeapDxeToSmm- Start
//LEM_D20140704_CZ_OSHDDErase Start
//-EFI_STATUS
//-LenovoPswSmmReadProtocolHandlerSmi( IN EFI_EVENT Event, IN VOID *Context)	
//-{
	
//-    EFI_STATUS	Status = EFI_SUCCESS;

//-    IoWrite32(SW_SMI_IO_ADDRESS, PSWSMM_SW_SMI_VALUE); //MoveTheHdpToSmmRam		//LEM_FL_D201500619_DwordSmi
    
//-    return	Status;	
//-}
//LEM_D20140704_CZ_OSHDDErase End
//LEM_D20150707_FL_LEMHeapDxeToSmm- End

/**
    Procedure:  InstallAmiSlpSupport
    Description:This function is the entry point for Example PEIM.
    Notes:     NO CALLS SHOULD BE MADE TO ANYTHING IN THIS COMPONENT
     
    @param[in] ImageHandle  Image handle
    @param[in] *SystemTable Pointer to the system table
    
    @retval    EFI_STATUS
    
**/
EFI_STATUS
HdpEraseUnitAppDxeEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable)
{

	EFI_STATUS	Status =EFI_SUCCESS;
	EFI_EVENT	gEvtReadyToBoot;


    InitAmiLib (ImageHandle, SystemTable);
	
	//
	//1. Check the hdd number, if 0, then return
	//
//	if(nohddpresent())	return	Status;

	//
	//Create the runtime table
	//
	
 	Status = CreateReadyToBootEvent(
 		TPL_CALLBACK,
 		CreateRuntimeTableEvent,
 		NULL,
		&gEvtReadyToBoot
 		);
	if(EFI_ERROR(Status))	return	Status;
//LEM_D20150707_FL_LEMHeapDxeToSmm- Start
//LEM_D20140704_CZ_OSHDDErase Start	
//-	Status = CreateReadyToBootEvent(
//-		 TPL_CALLBACK,
//-		 LenovoPswSmmReadProtocolHandlerSmi,
//-		 NULL,
//-		 &gEvtReadyToBoot
//-		 );
//-	if(EFI_ERROR(Status))	return	Status;
//LEM_D20140704_CZ_OSHDDErase End	
//LEM_D20150707_FL_LEMHeapDxeToSmm- End
	return	Status;
}
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
