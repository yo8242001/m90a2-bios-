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
// $Header:LenovoPkg\Universal\ErrorMessage\CheckFingerPrintError.c   2013/11/06 09:49:11 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/11/06 09:49:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\ErrorMessage\CheckFingerPrintError.c $
//
// 1. 2013/11/06 09:49:11 Cliff $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: CheckFingerPrintError.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

#include <token.h>
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\LEMErrorMessage.h>
#include <Setup.h>
#include <Include\LmTSECallback.h>
#include <Protocol\AmiUsbController.h>  
#include "AmiModulePkg\Usb\Rt\UsbDef.h"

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
    Procedure:   CheckFingerPrintError
    Description: If there are two finger print keyboard exit then return error. 
        
    @param [in]  UINT16 ErrorNumber               
    
    @retval VOID
    
**/
VOID CheckFingerPrintError(
   IN UINT16 ErrorNumber
)
{
    EFI_STATUS          Status;

    EFI_USB_PROTOCOL    *USBCfg;
    USB_GLOBAL_DATA     *fpUSBData;
    DEV_INFO            *USBDevInfo;
    UINT8               i, NumOfFingerPrint = 0;
    POST_ERROR_LEVEL    ErrorLevel;
    
    GetSetMatchedErrorLevelFromTable(ErrorNumber, TRUE, &ErrorLevel);

    Status = pBS->LocateProtocol(&gEfiUsbProtocolGuid, NULL, &USBCfg);
    if (EFI_ERROR(Status)) return ;

    fpUSBData = USBCfg->USBDataPtr;
    for (i=1; i<fpUSBData->MaxDevCount; i++) {
        USBDevInfo   = &fpUSBData->UsbDataList->DevInfoTable[i];
#if defined FINGER_PRINT_SUPPORT && FINGER_PRINT_SUPPORT == 1
        if(((USBDevInfo->DeviceType==6)&&(USBDevInfo->VendorId==EFI_UPEK_DEV_VENDOR_ID)&&(USBDevInfo->DeviceId==EFI_UPEK_DEV_DEVICE_ID)) || \
            ((USBDevInfo->DeviceType==6)&&(USBDevInfo->VendorId==EFI_UPEK_DEV_VENDOR_ID2)&&(USBDevInfo->DeviceId==EFI_UPEK_DEV_DEVICE_ID2)))
       
            NumOfFingerPrint++;
#endif //EFI_UPEK_FP_SUPPORT

    }
    if (NumOfFingerPrint > 1)
    {
        //report error!!!
        AddErrorMessageToList(ErrorNumber, ErrorLevel, NULL); //LEM_D20140916_ErrorLevel
#if ERROR_LOG_SUB_FUNCTION
        LenovoELogStatusCodeReportWorker(29);
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 29, 0, NULL, NULL); //bit 29 for Lenovo define
#endif              
    }
    return;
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
