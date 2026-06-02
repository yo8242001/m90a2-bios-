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
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Universal\UltraFunction\SmartUSBProtection\SmartUSBProtectionUSBFilter.c $
//
// $Revision: 1 $
//
// $Date:2012/11/1 10:17:01  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\UltraFunction\SmartUSBProtection\SmartUSBProtectionUSBFilter.c $
//
// 2. 2017/01/04 14:28:45  IvanHu $
//
// 1. 2015/06/25 11:00:11 $
//   Initial Version.
 
/**
   Name: SmartUSBProtectionUSBFilter.c

   Description:  
     
**/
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
#include <Setup.h>
#include <GenericVar.h>
#include <Protocol\UsbIo.h>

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
    Procedure: SmartUSBProtectionUSBFilter
    Description: SETUP_DATA.UsbMassAccessProtection in DOS/Shell 
                "Read Only" works as same as "No Access"
                
    @param  IN BOOT_DEVICE *Device - pointer to boot device
            
    @retval  TRUE - boot option will be removed from boot list
             FALSE - boot option won't be removed from boot list
     
**/
BOOLEAN SmartUsbFilter( 
    IN BOOT_DEVICE  *Device 
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_USB_IO_PROTOCOL         *UsbIo = NULL;
    EFI_DEVICE_PATH_PROTOCOL    *DevPath = NULL;
    EFI_GUID                    pSetupGuid = SETUP_GUID;
    UINTN                       VarSize = 0;
    SETUP_DATA                  SetupData;
    
    VarSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup", &pSetupGuid, NULL, &VarSize, &SetupData);
    if(EFI_ERROR(Status)) return FALSE;
    
    switch(SetupData.UsbMassAccessProtection)
    {
        case 0:     //Disabled
            return FALSE;   //Skip Filter
        case 1:     //Read Only
        case 2:     //No Access
            break;
        default:
            break;
    }
    
    Status = pBS->HandleProtocol(Device->DeviceHandle, &gEfiUsbIoProtocolGuid, &UsbIo);
    if(!EFI_ERROR(Status)) return TRUE;     //Filter USB Device
    
    Status = pBS->HandleProtocol(Device->DeviceHandle, &gEfiDevicePathProtocolGuid, &DevPath);
    if (EFI_ERROR(Status)) return FALSE;
    
    while(!(IsDevicePathEnd(DevPath)))
    {
        if((DevPath->Type == MESSAGING_DEVICE_PATH) && (DevPath->SubType == MSG_USB_DP)) return TRUE;   //Filter USB Device
        DevPath = NextDevicePathNode(DevPath);
    }
    
    return FALSE;
}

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
