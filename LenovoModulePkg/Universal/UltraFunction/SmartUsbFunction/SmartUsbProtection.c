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
//
// $Header:\LenovoPkg\Universal\UltraFunction\SmartUsbFunction\SmartUSBProtection.c  2014/09/24 14:24:15    IvanGu $
//
// $Revision: 1 $
//
// $Date: 2014/09/24 14:24:15  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\UltraFunction\SmartUsbFunction\SmartUSBProtection.c $
//
// 2. 2017/01/04 14:06:32    IvanHu $
//
// 1. 2014/09/24 14:24:15    IvanGu $
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:        SmartUSBProtection.c
//
// Description: replace USB Mass Read/Write function
//              
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Token.h"
#include <AmiDxeLib.h>
#include "Efi.h"
#include <Setup.h>
#include <Protocol\AmiUsbController.h>
#include <Usb\Rt\UsbMass.h>
#include <Library\LEMNvramLib.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
AMI_NVRAM_CONTROL_PROTOCOL *NvramControl = NULL;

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
    Procedure: ReplaceUSBMassAPIWrite
    Description: 
    
    @param  
            
    @retval  
     
**/
VOID
ReplaceUSBMassAPIWrite (
    URP_STRUC  *Urp
)
{
//  Urp->bRetValue = USB_ATA_WRITE_PROTECT_ERR;
    Urp->RetValue = USB_ATA_WRITE_PROTECT_ERR;//Lenovo_eModule_Files_Override
    
    return;
}
 
/**
    Procedure: ReplaceUSBMassAPIRead
    Description: 
    
    @param  
            
    @retval  
     
**/
VOID
ReplaceUSBMassAPIRead (
    URP_STRUC  *Urp
)
{
//  Urp->bRetValue = USB_ATA_READ_ERR;
    Urp->RetValue = USB_ATA_READ_ERR;//Lenovo_eModule_Files_Override
    
    return;
}
 
/**
    Procedure: InSmmFunction
    Description: 
    
    @param  
            
    @retval  
     
**/
EFI_STATUS 
InSmmFunction(
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
)
{
    AMI_USB_SMM_PROTOCOL    *UsbApi;
    EFI_STATUS              Status = EFI_SUCCESS;
    SETUP_DATA              gUsbSetupData;
    UINTN                   VariableSize=0;
    EFI_GUID                gEfiSetupGuid = SETUP_GUID;
    
    InitAmiSmmLib(ImageHandle, SystemTable);
    
    // for some variable which no runtime attribute.
    NvramControl = GetSmstConfigurationTable(&AmiNvramControlProtocolGuid);
    if(NvramControl) NvramControl->ShowBootTimeVariables(TRUE);
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup", 
                              &gEfiSetupGuid, 
                              NULL,
                              &VariableSize, 
                              &gUsbSetupData);
    if(!EFI_ERROR(Status))
    {
        Status = pSmst->SmmLocateProtocol(&gAmiUsbSmmProtocolGuid,
                                          NULL,
                                          &UsbApi);  
    }
    if(!EFI_ERROR(Status))
    {
        if( gUsbSetupData.UsbMassAccessProtection == 2)//No Access
        {
            UsbApi->UsbMassApiTable[3] = ReplaceUSBMassAPIRead;
            UsbApi->UsbMassApiTable[4] = ReplaceUSBMassAPIWrite;
            UsbApi->UsbMassApiTable[12] = ReplaceUSBMassAPIRead;
            UsbApi->UsbMassApiTable[13] = ReplaceUSBMassAPIWrite;
        }
        else if(gUsbSetupData.UsbMassAccessProtection == 1)//Read Only
        {
            UsbApi->UsbMassApiTable[3] = ReplaceUSBMassAPIRead;
            UsbApi->UsbMassApiTable[4] = ReplaceUSBMassAPIWrite;
            UsbApi->UsbMassApiTable[12] = ReplaceUSBMassAPIRead;
            UsbApi->UsbMassApiTable[13] = ReplaceUSBMassAPIWrite;       
        }
    }
    
    if(NvramControl) NvramControl->ShowBootTimeVariables(FALSE);
    
    return EFI_SUCCESS;
}
 
/**
    Procedure: SmartUsbProtectionEntry
    Description: 
    
    @param  
            
    @retval  
     
**/
EFI_STATUS SmartUsbProtectionEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    InitAmiLib(ImageHandle, SystemTable);
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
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
