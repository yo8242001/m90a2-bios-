//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiIpmiInterfaceBin.c

**/


#include <AmiDxeLib.h>
#include <Token.h>
#include "Library/BaseMemoryLib.h"
#include "Library/MemoryAllocationLib.h"
#include "AmiPldmInterfaces.h"
#if IPMI_SUPPORT
#include <Protocol/IpmiUsbTransportProtocol.h>
#endif
#if IPMI2_SUPPORT
#include <Protocol/IpmiTransportProtocol.h>
#endif

extern EFI_BOOT_SERVICES *gBS;
extern VOID EFIAPI InstallPldmInterface(EFI_EVENT Event, VOID *Context);

/**
    This procedure sends the OEM IPMI Command and provide the output.

    @param  IN       UINT8 NetFunction
    @param  IN       UINT8 Lun
    @param  IN       UINT8 Command
    @param  IN       UINT8 CommandDataSize
    @param  IN       UINT8 *CommandData
	@param  IN       UINT8 *ResponseData
    @param  IN       UINT8 *ResponseDataSize
    @param  IN       UINT8 *CommandCompletionCode
	
	@param  OUT        EFI_STATUS

**/
EFI_STATUS ExecuteBMCOemIpmiCommand(
    UINT8 NetFunction, UINT8 Lun, UINT8 Command,
    UINT8 *CommandData, UINT32 CommandDataSize,
    UINT8 **ResponseData, UINT32 *ResponseDataSize, UINT8 *CommandCompletionCode
)
{
#if IPMI_SUPPORT
    IPMI_USB_TRANSPORT      *pIpmiUsbTransportService;
#elif IPMI2_SUPPORT
    EFI_IPMI_TRANSPORT      *pIpmiTransport;
#endif
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8 *pTempResponse;
    UINT32 TempSize;

    if(ResponseDataSize == NULL)
        TempSize = 0;
    else
        TempSize = *ResponseDataSize;

    //Locate the IPMI USB Protocol
#if IPMI_SUPPORT
    Status = gBS->LocateProtocol (&gEfiDxeIpmiUsbTransportProtocolGuid, NULL, (void **)&pIpmiUsbTransportService);
#elif IPMI2_SUPPORT
    Status = gBS->LocateProtocol (
                    &gEfiDxeIpmiTransportProtocolGuid,
                    NULL,
                    (VOID **)&pIpmiTransport );
#endif
    DEBUG((DEBUG_ERROR, "\n ExecuteBMCOemIpmiCommand LocateProtocol Status: %r", Status));

    if (EFI_SUCCESS == Status)
    {
        DEBUG((DEBUG_ERROR, "\n ExecuteBMCOemIpmiCommand TempSize: %x", TempSize));
        pTempResponse = (UINT8*)AllocatePool(TempSize);

        if (NULL == pTempResponse)
        {
            DEBUG((DEBUG_ERROR, "\n ExecuteBMCOemIpmiCommand pTempResponse EFI_OUT_OF_RESOURCES"));
            return EFI_BUFFER_TOO_SMALL;
        }
        else
        {
#if IPMI_SUPPORT
            Status = pIpmiUsbTransportService->SendOemIpmiCommand(pIpmiUsbTransportService, NetFunction, Lun, Command,
                     CommandData, CommandDataSize, pTempResponse, &TempSize);
            DEBUG((DEBUG_ERROR, "\n ExecuteBMCOemIpmiCommand(): SendOemIpmiCommand Status: %r, CC: %x", Status, pIpmiUsbTransportService->CommandCompletionCode));
            *CommandCompletionCode = pIpmiUsbTransportService->CommandCompletionCode;
#elif IPMI2_SUPPORT 

            Status = pIpmiTransport->SendIpmiCommandEx (pIpmiTransport, NetFunction, Lun, Command,CommandData,
                                                       CommandDataSize, pTempResponse, &TempSize,CommandCompletionCode, AmiSysInterfaceUsb );
            DEBUG((DEBUG_ERROR, "\n ExecuteBMCOemIpmiCommand(): SendOemIpmiCommandEx Status: %r, CC: %x", Status, *CommandCompletionCode)); 
#endif            
            if ( EFI_BUFFER_TOO_SMALL == Status)
            { 
                if(pTempResponse != NULL) {
                    FreePool (pTempResponse);
                 pTempResponse =  NULL;
                }

                pTempResponse = (UINT8*)AllocatePool(TempSize);

                if (NULL == pTempResponse)
                {
                    DEBUG((DEBUG_ERROR, "\n ExecuteBMCOemIpmiCommand pTempResponse EFI_OUT_OF_RESOURCES"));
                    Status = EFI_BUFFER_TOO_SMALL;
                }
                else
                {
#if IPMI_SUPPORT
                    Status = pIpmiUsbTransportService->SendOemIpmiCommand(pIpmiUsbTransportService, NetFunction, Lun, Command,
                             CommandData, CommandDataSize, pTempResponse, &TempSize);
                    DEBUG((DEBUG_ERROR, "\n ExecuteBMCOemIpmiCommand(): SendOemIpmiCommand Status 1: %r, CC: %x", Status, pIpmiUsbTransportService->CommandCompletionCode));
                    *CommandCompletionCode = pIpmiUsbTransportService->CommandCompletionCode;
#elif IPMI2_SUPPORT
                    Status = pIpmiTransport->SendIpmiCommandEx (pIpmiTransport, NetFunction, Lun, Command,CommandData,
                                                               CommandDataSize, pTempResponse, &TempSize,CommandCompletionCode, AmiSysInterfaceUsb );
                    DEBUG((DEBUG_ERROR, "\n ExecuteBMCOemIpmiCommand(): SendOemIpmiCommandEx Status: %r, CC: %x", Status, *CommandCompletionCode));
#endif
                }
            }

            if ( EFI_SUCCESS == Status )
            {
                if (0 != TempSize)
                {
                    *ResponseDataSize = TempSize;
                    *ResponseData = (UINT8*)AllocatePool(TempSize);

                    if (NULL == *ResponseData)
                    {
                        DEBUG((DEBUG_ERROR, "\n ExecuteBMCOemIpmiCommand EFI_OUT_OF_RESOURCES"));
                        Status = EFI_BUFFER_TOO_SMALL;
                    }
                    else
                    {
                        CopyMem(*ResponseData, pTempResponse, *ResponseDataSize);
                    }
                }
                else
                {
                    *ResponseDataSize = 0;
                }
            }

            if (pTempResponse)
            {
                FreePool(pTempResponse);
            }
        }
    }

    return Status;
}

/**
    This Function Registers the event call back

    @param  *pProtocol         The numeric ID of the protocol for 
                               which the event is to be registered.
    @param  NotifyFunction     The pointer to the event's notification
                               function.
    @param  *pNotifyContext    The pointer to the notification function's 
                               context.
    @param  *pEvent            The pointer to the newly created event.
    @param  **ppRegistration   A pointer to a memory location to receive 
                               the registration value.

    @retval EFI_STATUS         return the status

**/

EFI_STATUS 
RegisterEventCallback (
    EFI_GUID            *pProtocol, 
    EFI_EVENT_NOTIFY    NotifyFunction,
    VOID                *pNotifyContext, 
    EFI_EVENT           *pEvent,
    VOID                **ppRegistration 
)
{
    EFI_STATUS Status;

    Status = gBS->CreateEvent(EVT_NOTIFY_SIGNAL, 
                              TPL_CALLBACK,
                              NotifyFunction, 
                              pNotifyContext, 
                              pEvent );

    if (EFI_ERROR(Status)) {
        return Status;
    }
     
    return gBS->RegisterProtocolNotify(pProtocol, *pEvent, ppRegistration);
}

/**
    Find Ipmi Presence
     
    @param void

    @retval EFI_STATUS
     
**/
EFI_STATUS IpmiPresence()
{
    EFI_STATUS Status = EFI_NOT_FOUND;
#if IPMI_SUPPORT
    IPMI_USB_TRANSPORT      *pIpmiUsbTransportService;
#elif IPMI2_SUPPORT
    EFI_IPMI_TRANSPORT      *pIpmiTransport;
#endif
    
#if defined IPMI_SUPPORT && IPMI_SUPPORT == 1
    Status = gBS->LocateProtocol (&gEfiDxeIpmiUsbTransportProtocolGuid, NULL, (VOID **)&pIpmiUsbTransportService);
#elif defined IPMI2_SUPPORT && IPMI2_SUPPORT == 1
    Status = gBS->LocateProtocol (&gEfiDxeIpmiTransportProtocolGuid, NULL, (VOID **)&pIpmiTransport);
#endif
    
    return Status;
}

/**
    Function to Register Ipmi Notify 
     
    @param void

    @retval UINT32
     
**/
VOID RegisterIpmiNotify ()
{
    EFI_EVENT  IpmiEvent = NULL;
    
#if defined IPMI_SUPPORT && IPMI_SUPPORT == 1
    RegisterEventCallback(&gEfiDxeIpmiUsbTransportProtocolGuid, InstallPldmInterface, NULL, &IpmiEvent, NULL);
#elif defined IPMI2_SUPPORT && IPMI2_SUPPORT == 1
    RegisterEventCallback(&gEfiDxeIpmiTransportProtocolGuid, InstallPldmInterface, NULL, &IpmiEvent, NULL);
#endif

}

/**
    Get Offset Size
     
    @param void

    @retval UINT32
     
**/
UINT32 GetOffset ()
{
    return  (sizeof(PLDM_CMD_BIOSTABLE_RESPONSE));
}

