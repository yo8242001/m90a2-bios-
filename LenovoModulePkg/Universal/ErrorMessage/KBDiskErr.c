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
// $Header:\LenovoPkg\Universal\ErrorMessage\KBDiskErr.c   2013/11/05 15:49:11 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/11/05 15:49:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ErrorMessage\KBDiskErr.c $
//
// 1. 2013/11/05 15:49:11 Cliff $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: KBDiskErr.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\SimpleTextin.h>
#include <Protocol\SimplePointer.h>
#include <Protocol/LegacyBios.h>
#include <Protocol\LEMErrorMessage.h>
#include "setup.h"
#include <Protocol\AMiUsbController.h>
#include <Protocol\DevicePath.h>
#include <AmiModulePkg\Usb\Rt\AmiUsb.h>
#include <AmiModulePkg\Usb\Rt\AmiDef.h>
#include <AmiModulePkg\Usb\Rt\UsbDef.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include "Library\OEMEMLib.h"
#include <Library\LEMBoardIdsLib.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
#pragma pack(1)
typedef struct _ACPI_PNPID {
    UINT32  Signature   :16;
    UINT32  PnpID       :16;
} ACPI_PNPID;
#pragma pack()
//
// KBC command/status/data IO ports
//
#define KBC_CMDSTS_PORT 0x64
#define KBC_DATA_PORT   0x60
//
// KBC status bits definition
//
#define KBC_OBF         0x01
#define KBC_IBF         0x02 
#define KBC_SYSFLAG     0x04 
#define KBC_CMD_DATA    0x08
#define KBC_INHIBIT_SW  0x10
#define KBC_AUX_OBF     0x20
#define KBC_TIMEOUT_ERR 0x40
#define KBC_PARITY_ERR  0x80

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:   ObFullRead
    Description: Full read OB.
        
    @param VOID
    
    @retval UNIT8
    
**/
UINT8 ObFullRead()
{
    for (;;) {
       if (IoRead8(KBC_CMDSTS_PORT) & KBC_OBF) {
            return IoRead8(KBC_DATA_PORT);
       }
    }
}

/**
    Procedure:   IbFree
    Description: Free IB. 
        
    @param VOID
    
    @retval VOID
    
**/
void IbFree()
{
    for (;;) {
        if (!(IoRead8(KBC_CMDSTS_PORT) & KBC_IBF)) {
            break;
        }
    }
}

/**
    Procedure:   CheckKBPresent
    Description: Check KB present. 
        
    @param VOID
    
    @retval VOID
    
**/
VOID CheckKBPresent(
    IN UINT16 ErrorNumber
)
{
    EFI_STATUS              Status;
    UINTN                   i,cnt;
    ACPI_HID_DEVICE_PATH    *siodp;
    ACPI_PNPID              *pnpid;
    EFI_HANDLE              *hbuff = NULL;
    EFI_DEVICE_PATH_PROTOCOL        *dp;
    BOOLEAN                  IsKBControllerNotFunctional = TRUE;
    EFI_TPL                  OriginalTPL;
    UINT8                   TempData=0;
    BOOLEAN                 BoardIdNEC = FALSE;
    POST_ERROR_LEVEL        ErrorLevel;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    
    GetSetMatchedErrorLevelFromTable(ErrorNumber, TRUE, &ErrorLevel);
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) PostFlagProtocol = NULL;
    
    BoardIdNEC = IsNecBoardId();
    
    //
    // Look for PS2 KB
    //
    Status = pBS->LocateHandleBuffer(ByProtocol,&gEfiSimpleTextInProtocolGuid, NULL, &cnt, &hbuff);

    if (EFI_ERROR(Status)) goto KBDCheckDone;

    for(i=0; i<cnt; i++){
        Status=pBS->HandleProtocol(hbuff[i],&gEfiDevicePathProtocolGuid,&dp);
        if(EFI_ERROR(Status)) continue;

        siodp=DPGetLastNode(dp);
        if(siodp->Header.Type!=ACPI_DEVICE_PATH
            || siodp->Header.SubType!=ACPI_DP
            || NODE_LENGTH(&siodp->Header) != ACPI_DEVICE_PATH_LENGTH) continue;

        pnpid=(ACPI_PNPID*)&siodp->HID;
        if (pnpid->PnpID == 0x0303) {

            IsKBControllerNotFunctional = FALSE;

            OriginalTPL=pBS->RaiseTPL(TPL_NOTIFY);

            IoRead8(KBC_DATA_PORT);

            // Send echo cmd.  If KB is present, 0xEE will be read in return
            IbFree();
            IoWrite8(KBC_DATA_PORT, 0xEE);
            // Read echo test result
            TempData=ObFullRead();
            pBS->RestoreTPL (OriginalTPL);

            if (TempData!= 0xEE) {
                if(BoardIdNEC==TRUE)
                {
                    AddErrorMessageToList(0x0211, 1, NULL); //Fatal Error!!! 
                }else{		
                    AddErrorMessageToList(ErrorNumber, ErrorLevel, NULL); //LEM_D20140916_ErrorLevel
                }
#if ERROR_LOG_SUB_FUNCTION
                LenovoELogStatusCodeReportWorker(9);
                LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 9, 0, NULL, NULL); //bit 9 for smbios error define
#endif
                ERROR_CODE(DXE_NO_CON_IN,EFI_ERROR_MAJOR);
            }
                  
            if(!(IoRead8(KBC_CMDSTS_PORT) & 0x10)) {
#if ERROR_LOG_SUB_FUNCTION
//                LenovoELogStatusCodeReportWorker(8);
//                LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 8, 0, NULL, NULL); //bit 8 for smbios error define
#endif
            }
        }
    }
    pBS->FreePool(hbuff);

KBDCheckDone:
    if(IsKBControllerNotFunctional) {
        if(BoardIdNEC==TRUE)
        {
            AddErrorMessageToList(0x0211, 1, NULL); //Fatal Error!!!
    	}else{
    	    AddErrorMessageToList(ErrorNumber, ErrorLevel, NULL); //LEM_D20140916_ErrorLevel
        }
#if ERROR_LOG_SUB_FUNCTION
        LenovoELogStatusCodeReportWorker(9);
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 9, 0, NULL, NULL); //bit 9 for smbios error define
#endif
        ERROR_CODE(DXE_NO_CON_IN,EFI_ERROR_MAJOR);
    }

    return ;
}

/**
    Procedure:   CheckUSBKBPresent
    Description: Check USB KB present. 
        
    @param VOID
    
    @retval VOID
    
**/
BOOLEAN CheckUSBKBPresent(VOID)
{
    EFI_STATUS                  Status          = EFI_SUCCESS; 
    BOOLEAN                     USBKBPresence = FALSE;
    EFI_GUID  gEfiUsbIoProtocolGuid = EFI_USB_IO_PROTOCOL_GUID;
    UINTN                       NoHandles, i, j = 0;
    EFI_HANDLE                  *HandleBuffer;
    EFI_USB_IO_PROTOCOL         *UsbIo;
    EFI_USB_INTERFACE_DESCRIPTOR    Interface;

    Status = pBS->LocateHandleBuffer (
            ByProtocol,
            &gEfiUsbIoProtocolGuid,
            NULL,
            &NoHandles,
            &HandleBuffer);
    ASSERT_EFI_ERROR(Status);

    for(i = 0; i < NoHandles; ++i)
    {
        Status = pBS->HandleProtocol(
                HandleBuffer[i],
                &gEfiUsbIoProtocolGuid,
                &UsbIo
                );
        ASSERT_EFI_ERROR(Status);

        Status = UsbIo->UsbGetInterfaceDescriptor (UsbIo, &Interface);
        ASSERT_EFI_ERROR(Status);

        if((Interface.InterfaceClass == 0x3)&&(Interface.InterfaceProtocol == 0x1)) j++;
    }

    if(j != 0) USBKBPresence = TRUE;    

    return USBKBPresence;
}

/**
    Procedure:   CheckUSBMousePresent
    Description: Check USB mouse present. 
        
    @param VOID
    
    @retval VOID
    
**/
BOOLEAN CheckUSBMousePresent(VOID)
{
    EFI_STATUS	        Status;
    EFI_USB_PROTOCOL    *pUsb;
    CONNECTED_USB_DEVICES_NUM    devs;
    BOOLEAN     USBMousePresence = FALSE;

    Status = pBS->LocateProtocol(&gEfiUsbProtocolGuid, NULL, &pUsb);
    if (EFI_ERROR(Status)) return USBMousePresence;

    pUsb->UsbReportDevices(&devs);
    if (devs.NumUsbMice != 0) USBMousePresence = TRUE;

    return USBMousePresence;
}

/**
    Procedure:   CheckKBDiskError
    Description: Error detection check if KB disk present. 
        
    @param VOID
    
    @retval VOID
    
**/
VOID CheckKBDiskError(
    IN UINT16 ErrorNumber
)
{
    EFI_STATUS      Status;
    UINTN           VariableSize;
    SETUP_DATA      gSetupData;
    EFI_GUID        gEfiSetupGuid = SETUP_GUID;

    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup",
        &gEfiSetupGuid,
        NULL,
        &VariableSize,
        &gSetupData
    );
    if (EFI_ERROR(Status)|| gSetupData.KbdError == 1) {
        return ;
    }

    if (gSetupData.KbdError == 0) {
        if (!CheckUSBKBPresent()) CheckKBPresent(ErrorNumber);
    }
    return ;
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
