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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <token.h>
#include <Setup.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Library/LEMCSPLib.h>
#include <Protocol/UsbPolicy.h>

EFI_GUID            pUsbTimingPolicyProtocolGuid = USB_TIMING_POLICY_PROTOCOL_GUID;
EFI_GUID            gEfiSetupGuid = SETUP_GUID;

/**
    USBTimingExNotify

    @param EFI_EVENT    Event,
    @param VOID         *Context
    
    @retval VOID
    
**/
VOID
USBTimingExNotify (
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    USB_TIMING_POLICY   *UsbTimingPolicy = NULL;
    
    
    Status = pBS->LocateProtocol (&pUsbTimingPolicyProtocolGuid, NULL, (VOID **)&UsbTimingPolicy);
    if(EFI_ERROR(Status)) return;
    
    UsbTimingPolicy->EhciPortPowerOnDelay *= USB_TIMING_DELAY;
    UsbTimingPolicy->EhciPortConnect *= USB_TIMING_DELAY;
    UsbTimingPolicy->EhciPortReset *= USB_TIMING_DELAY;
    UsbTimingPolicy->OhciHcResetDelay *= USB_TIMING_DELAY;
    UsbTimingPolicy->OhciPortEnable *= USB_TIMING_DELAY;
    UsbTimingPolicy->OhciHcReset *= USB_TIMING_DELAY;
    UsbTimingPolicy->UhciGlobalReset *= USB_TIMING_DELAY;
    UsbTimingPolicy->UhciPortEnable *= USB_TIMING_DELAY;
    UsbTimingPolicy->HubPortConnect *= USB_TIMING_DELAY;
    UsbTimingPolicy->HubPortEnable *= USB_TIMING_DELAY;
    UsbTimingPolicy->MassDeviceComeUp *= USB_TIMING_DELAY;
    UsbTimingPolicy->RmhPowerOnDelay *= USB_TIMING_DELAY;
    if(Event) pBS->CloseEvent(Event);
    
    return;
}

/**
    Entry Point

    @param EFI_HANDLE        ImageHandle,
    @param EFI_SYSTEM_TABLE  *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
USBTimingEx_EntryPoint(
    IN EFI_HANDLE        ImageHandle,
    IN EFI_SYSTEM_TABLE  *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_EVENT                   USBTimingExEvent;
    VOID                        *USBTimingExRegistration;
    UINTN                       VariableSize = 0;    
    SETUP_DATA                  SetupData;
    void                        *UsbTimingPolicy;
    
    InitAmiLib(ImageHandle, SystemTable);
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup", &gEfiSetupGuid, NULL, &VariableSize, &SetupData);
    if (SetupData.UsbTimingEX == 0)  return Status;

    Status = pBS->LocateProtocol (&pUsbTimingPolicyProtocolGuid, NULL, (VOID **)&UsbTimingPolicy);
    
    if (EFI_ERROR(Status)) {
    Status = pBS->CreateEvent(
                    EVT_NOTIFY_SIGNAL,
                    TPL_CALLBACK,
                    (EFI_EVENT_NOTIFY)USBTimingExNotify,
                    NULL,
                    &USBTimingExEvent);
    
    Status = pBS->RegisterProtocolNotify(
                    &pUsbTimingPolicyProtocolGuid,
                    USBTimingExEvent,
                    &USBTimingExRegistration);
    } else {
        USBTimingExNotify(NULL, NULL);
    }
    return Status;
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
