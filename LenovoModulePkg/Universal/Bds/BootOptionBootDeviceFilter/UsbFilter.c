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

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <Token.h>
#include <Efi.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\DevicePath.h>
#include <Library\DevicePathLib.h>
#include <Protocol\UsbIo.h>
#include <BootOptions.h>
#include <Pci.h>
#include <GenericVar.h>


//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------


/**
    GetLEMUsbFilterFlag

    @param UINT8 *LEMUsbFilterFlag
    
    @retval 
    
**/
void
GetLEMUsbFilterFlag(
    IN OUT UINT8 *LEMUsbFilterFlag
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT8                   bUsbBoot = 0;   //0 - Enable USB Boot function; 1 - Disable USB Boot function
    UINT32                  Attributes = 0;
    UINTN                   DataSize = sizeof(UINT8);
    
    
    Status = pRS->GetVariable( LEMConfigureUsbBootMailBoxVarName,
                      &gLenovoGlobalVariableGuid,
                      &Attributes,
                      &DataSize,
                      &bUsbBoot
                  );
    if(!EFI_ERROR(Status))  //it could be EFI_NOT_FOUND
    {
        //clear mailbox
        Status = pRS->SetVariable( LEMConfigureUsbBootMailBoxVarName,
                          &gLenovoGlobalVariableGuid,
                          Attributes,
                          0,
                          NULL 
                       );
        
        //update mailbox request to POST flag
        Status = pRS->SetVariable( LEMConfigureUsbBootVarName,
                &gLenovoGlobalVariableGuid,
                VARATTRIBUTES_NV_BS,
                DataSize,
                &bUsbBoot 
            );
    }
    
    //if no mailbox, get original POST flag
    Status = pRS->GetVariable( LEMConfigureUsbBootVarName,
                      &gLenovoGlobalVariableGuid,
                      &Attributes,
                      &DataSize,
                      &bUsbBoot
                  );
    
    *LEMUsbFilterFlag = bUsbBoot;
    
    return;
 }

/**
    Usb Filter

    @param BOOT_DEVICE *Device
    
    @retval BOOLEAN
    TRUE - boot option will be removed from boot list
    FALSE - boot option won't be removed from boot list
    
**/
BOOLEAN
LEMUsbFilter(
    IN BOOT_DEVICE *Device,
    IN UINT8 LEMUsbFilterFlag
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    BBS_TABLE               *BbsTable = NULL;
    EFI_USB_IO_PROTOCOL     *UsbIo = NULL;
    EFI_DEVICE_PATH_PROTOCOL *DevicePath = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  LEMUsbFilter entry LEMUsbFilterFlag %x \n",LEMUsbFilterFlag));
    
    if(LEMUsbFilterFlag)
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "  Need Filter Usb !!! \n"));
        
        //legacy
        if(Device->BbsEntry)
        {
            BbsTable = (BBS_TABLE *)Device->BbsEntry;
            
            if(
               //BbsTable->Class == &&
               BbsTable->SubClass == PCI_CL_SER_BUS_SCL_USB
              )
            {
                LEM_DEBUG (( DEBUG_VERBOSE, "  legacy Usb device found \n"));
                return TRUE;
            }
        }
        else
        {
            Status = pBS->HandleProtocol (Device->DeviceHandle, &gEfiUsbIoProtocolGuid, &UsbIo);
            if(!EFI_ERROR(Status))
            {
                LEM_DEBUG (( DEBUG_VERBOSE, "  efi Usb device found through UsbIoProtocol \n"));
                return TRUE;
            }
            
            Status = pBS->HandleProtocol (Device->DeviceHandle, &gEfiDevicePathProtocolGuid, &DevicePath );
            if(!EFI_ERROR(Status))
            {
                while(!(IsDevicePathEndType(DevicePath)))
                {
                    if((DevicePath->Type == MESSAGING_DEVICE_PATH) && (DevicePath->SubType == MSG_USB_DP))
                    {
                        LEM_DEBUG (( DEBUG_VERBOSE, "  efi Usb device found through USB DevicePath \n"));
                        return TRUE;
                    }
                    
                    DevicePath = NextDevicePathNode(DevicePath);
                }
            }
        }
    }
    
    return FALSE;
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
