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
// $Header:\LenovoPkg\Universal\LEMDeviceGuard\DeviceGuardBootOptionFilter.c
//
// $Revision: 1 $
//
// $Date:2012/11/1 10:17:01  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMDeviceGuard\DeviceGuardBootOptionFilter.c
// 
// 1. 2015/06/25 11:00:11 
//   Initial Version.
// 
// 2. 2015/09/09 11:00:11
//   EIP234549: Can boot to SATA DVD ROM when Set "Windows 10 Device Guard" to Enabled
//
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: DeviceGuardBootOptionFilter.c
//
// Description: 
//		
//
//<AMI_FHDR_END>
//**********************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <token.h>
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Dxe.h>
#include <BootOptions.h>
#include <Protocol/DevicePath.h>
#include <Protocol\PciIo.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Pci.h>

#include <Protocol\UsbIo.h>
#include <Protocol\BlockIo.h>
#include <Protocol\LEMDiskRelatedProtocol.h>	//LEM_D20150909_FL_EIP234549
#if Win8UseDevice_SUPPORT
#include "LenovoModulePkg\Universal\Win8UseDevice\Win8UseDevice.h"
#endif


//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------
#define EFI_END_ENTIRE_DEVICE_PATH            0x7f
#define EFI_END_ENTIRE_DEVICE_PATH_SUBTYPE    0xff

#define EfiDevicePathType(a)                  (((a)->Type) & 0x7f)
#define EfiIsDevicePathEndType(a)             (EfiDevicePathType (a) == 0x7f)

#define EfiIsDevicePathEndSubType(a)          ((a)->SubType == EFI_END_ENTIRE_DEVICE_PATH_SUBTYPE)
#define EfiIsDevicePathEndInstanceSubType(a)  ((a)->SubType == EFI_END_INSTANCE_DEVICE_PATH)

#define IsDevicePathEnd(a)                 (EfiIsDevicePathEndType (a) && EfiIsDevicePathEndSubType (a))
#define EfiIsDevicePathEndInstance(a)         (EfiIsDevicePathEndType (a) && EfiIsDevicePathEndInstanceSubType (a))

#define DevicePathNodeLength(a)     ( ((a)->Length[0]) | ((a)->Length[1] << 8) )

#define NextDevicePathNode(a)       ( (EFI_DEVICE_PATH_PROTOCOL *) ( ((UINT8 *) (a)) + DevicePathNodeLength(a)))

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------
 
/**
     Procedure:   LemDeviceGuardBootOptionFilter
     Description: This function filters available boot options 
     
     @param IN BOOT_DEVICE *Device - pointer to boot device
     
     @retval TRUE - boot option will be removed from boot list
             FALSE - boot option won't be removed from boot list
**/
BOOLEAN LemDeviceGuardBootOptionFilter( 
    IN BOOT_DEVICE *Device 
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    
    EFI_USB_IO_PROTOCOL     *UsbIo = NULL;
    EFI_BLOCK_IO_PROTOCOL   *BlockIo = NULL;

    EFI_DEVICE_PATH_PROTOCOL *DevPath = NULL;
    
    EFI_PCI_IO_PROTOCOL     *PciIo = NULL;
    UINTN                   SegNum = 0, BusNum = 0, DevNum = 0, FuncNum = 0;
    
    EFI_GUID                pSetupGuid = SETUP_GUID;
    UINTN                   VarSize = 0;
    SETUP_DATA              SetupData;
    
//LEM_D20150909_FL_EIP234549 Start
    EFI_DISK_INFO_PROTOCOL  *DiskInfo = NULL;
    IDENTIFY_DATA           *IdentifyData = NULL;
    UINT32                  BufferSize = 0;    
//LEM_D20150909_FL_EIP234549 End   
    
    VarSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup", &pSetupGuid, NULL, &VarSize, &SetupData);
    if(EFI_ERROR(Status)) return FALSE;
    if(!SetupData.LEMDeviceGuard) return FALSE; //if LEMDeviceGuard Disabled ;Skip Filter
    
    Status = pBS->HandleProtocol (Device->DeviceHandle, &gEfiUsbIoProtocolGuid, &UsbIo);
    if(!EFI_ERROR(Status)) return TRUE;     //Filter USB Device
    
    Status = pBS->HandleProtocol (Device->DeviceHandle, &gEfiBlockIoProtocolGuid, &BlockIo);
    if(EFI_ERROR(Status)) return TRUE;
    
    Status = pBS->HandleProtocol (Device->DeviceHandle, &gEfiDevicePathProtocolGuid, &DevPath );
    if (EFI_ERROR(Status)) return FALSE;
    while(!(IsDevicePathEnd(DevPath)))
    {
        if((DevPath->Type == MESSAGING_DEVICE_PATH) && (DevPath->SubType == MSG_USB_DP)) return TRUE;   //Filter USB Device
        if((DevPath->Type == MEDIA_DEVICE_PATH) && (DevPath->SubType == MEDIA_CDROM_DP)) return TRUE;   //Filter ODD    //LEM_D20150909_FL_EIP234549
        
        DevPath = NextDevicePathNode(DevPath);
    }
    
    Status = pBS->HandleProtocol (Device->DeviceHandle, &gEfiPciIoProtocolGuid, &PciIo);
    if(!EFI_ERROR(Status)){
        Status = PciIo->GetLocation (PciIo, &SegNum, &BusNum, &DevNum, &FuncNum);
        if(!EFI_ERROR(Status)){
            //Filter Ext HDD
            if(BusNum > 0) return TRUE; //Onboard HDD ;Bus must equal to 0x0
        }
    }
    
//LEM_D20150909_FL_EIP234549 Start
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof (IDENTIFY_DATA), &IdentifyData);
    if(!EFI_ERROR(Status))  {
    	
    	pBS->SetMem(IdentifyData, sizeof (IDENTIFY_DATA), 0);
        BufferSize = sizeof (IDENTIFY_DATA);
        
    	Status = pBS->HandleProtocol (Device->DeviceHandle, &gEfiDiskInfoProtocolGuid, &DiskInfo);
    	if (!EFI_ERROR(Status)){
        	Status = DiskInfo->Identify (DiskInfo, IdentifyData, &BufferSize);
        	if(!EFI_ERROR(Status))
        		if (IdentifyData->General_Config_0 & EFI_ATAPI_DEVICE_IDENTIFY_DATA) 
        			return TRUE;
    	}
    }
    pBS->FreePool (IdentifyData);
//LEM_D20150909_FL_EIP234549 End
    
    return FALSE;
}
 
/**
     Procedure:   LemDeviceGuardProcessBootOptions
     Description: Only Windows is boot-able but not others(EHEL) after enable Device Guard
     
     @param  
     
     @retval  
**/
#define WINDOWS_BOOT_MANAGER_STRING           L"Windows Boot Manager"
VOID LemDeviceGuardProcessBootOptions(){
    EFI_STATUS              Status = EFI_SUCCESS;
    SETUP_DATA              SetupData;
    EFI_GUID                pSetupGuid = SETUP_GUID;
    UINTN                   VarSize = 0;
    DLINK                   *Link;
    BOOT_OPTION             *Option;
    
    
    VarSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup", &pSetupGuid, NULL, &VarSize, &SetupData);
    if(EFI_ERROR(Status)) return;
    if(!SetupData.LEMDeviceGuard) return; //if LEMDeviceGuard Disabled ;Skip
    
    FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option){
#if Win8UseDevice_SUPPORT
        if(!MemCmp(Option->Description, CD_DVD_STRING, ((Wcslen(CD_DVD_STRING) + 1) * sizeof(CHAR16)))
        || !MemCmp(Option->Description, GENERIC_USB_STRING, ((Wcslen(GENERIC_USB_STRING) + 1) * sizeof(CHAR16))))
            continue;
#endif
        if(MemCmp(Option->Description, WINDOWS_BOOT_MANAGER_STRING, ((Wcslen(WINDOWS_BOOT_MANAGER_STRING) + 1) * sizeof(CHAR16)))
          )
            DeleteBootOption(BootOptionList,Option);
    }
    
    return;
}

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
