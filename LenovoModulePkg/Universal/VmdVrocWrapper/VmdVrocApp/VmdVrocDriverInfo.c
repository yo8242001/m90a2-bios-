
#include "VmdVrocDriverInfo.h"

/**
  Application entry point.

  Arguments:
    ImageHandle    The image handle.
    SystemTable    The system table.

  Retruns:
    EFI_OUT_OF_RESOURCES   There is not enough pool memory to allocate.
    EFI_INVALID_PARAMETER  One of the parameters passed to EFI
                           functions has invalid value.
    EFI_NOT_FOUND          No instance of VROC device info protocol was found.
    EFI_SUCCESS            NVMe devices data was printed to console.
**/
EFI_STATUS EFIAPI VmdVrocDriverInfo(
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
)
{
    EFI_HANDLE                  *pHandleBuf = NULL;
    UINTN                       nHandles    = 0;
    UINTN                       nIdx        = 0;
    EFI_STATUS                  nStatus     = EFI_SUCCESS;
    VROC_DEVICE_INFO_PROTOCOL   *result     = NULL;
    EFI_BOOT_SERVICES           *gBS        = SystemTable->BootServices;
    
    Print(L"Searching for VROC_DEVICE_INFO_PROTOCOL instances...\n");
    
    nStatus = gBS->LocateHandleBuffer(
                                ByProtocol,
                                &gEfiVROCDeviceInfoProtocolGuid,
                                NULL,
                                &nHandles,
                                &pHandleBuf
                                );

    if (nStatus == EFI_OUT_OF_RESOURCES)
    {
        Print(L"ERROR: There is not enough pool memory to store the matching results.\n");
        return nStatus;
    }

    if (nStatus == EFI_INVALID_PARAMETER)
    {
        Print(L"ERROR: One of the parameters has an invalid value.\n");
        return nStatus;
    }
    
    if (nStatus == EFI_NOT_FOUND)
    {
        Print(L"No instance of VROC device info protocol was found.\n");
        return nStatus;
    }
    
    Print(L"Found %d instances.\n\n", nHandles);
    
    for (nIdx = 0; nIdx < nHandles; nIdx++)
    {
        if (pHandleBuf[nIdx])
        {
            Print(L"[%d] Opening VROC_DEVICE_INFO_PROTOCOL.\n", nIdx);
            
            nStatus = gBS->OpenProtocol(
                                pHandleBuf[nIdx],
                                &gEfiVROCDeviceInfoProtocolGuid,
                                (void**)&result,
                                ImageHandle,
                                NULL,
                                EFI_OPEN_PROTOCOL_BY_HANDLE_PROTOCOL
                                );
            
            if (nStatus == EFI_INVALID_PARAMETER)
            {
                Print(L"[%d] ERROR: One of the parameters has an invalid value.\n", nIdx);
                continue;
            }
            
            if (nStatus == EFI_ACCESS_DENIED || nStatus == EFI_ALREADY_STARTED)
            {
                Print(L"[%d] ERROR: Already opened with BY_DRIVER or EXCLUSIVE attribute.\n", nIdx);
                continue;
            }
            
            if (result)
            {
                UINT64 sizeInBytes = result->TotalBlocks * result->BlockSize;
                
                Print(L"VROC_DEVICE_INFO_PROTOCOL Add = %08x\n",result);
                Print(L"[%d] %s - %s\n",
                    nIdx,
                    result->ModelNumber,
                    result->SerialNumber
                );
                
                Print(L"         VMD Controller: %d\n",      result->VmdControllerNumber);
                Print(L"          Socket Number: %d\n",      result->SocketNumber);
                Print(L"            Slot Number: %d\n",      result->SlotNumber);
                Print(L"              Root Port: %d\n",      result->RootPortNumber);
                Print(L"       Root Port Offset: %d\n",      result->RootPortOffset);
                Print(L"PCI Bus:Device.Function: %02x:%02x.%x\n",
                                                             result->BusNumber,
                                                             result->DeviceNumber,
                                                             result->FunctionNumber);
                Print(L"           Total Blocks: %ld\n",     result->TotalBlocks);
                Print(L"             Block Size: %d\n",      result->BlockSize);
                Print(L"          Size in Bytes: %ld\n",     sizeInBytes);
                Print(L"            RAID Member: %s\n",      result->RaidDeviceMember ? "TRUE" : "FALSE");
                
            }
            else
            {
                Print(L"[%d] ERROR: No interface returned.\n", nIdx);
            }
            
            Print(L"[%d] Closing VROC_DEVICE_INFO_PROTOCOL.\n\n", nIdx);
            
            gBS->CloseProtocol(
                        pHandleBuf[nIdx],
                        &gEfiVROCDeviceInfoProtocolGuid,
                        ImageHandle,
                        NULL
                        );
            
        }
    }
    
    gBS->FreePool(pHandleBuf);
    
    return EFI_SUCCESS;
}
