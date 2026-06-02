//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file I2cInitializeDxe.c
    Initialize the I2c host controller device path and install the AMI_I2C_DEVICE_POLICY_PROTOCOL

**/

#include <PiDxe.h>
#include <Protocol/DevicePath.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DevicePathLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
#include <Protocol/AmiI2cDevicePolicy.h>
#include <AmiI2c.h>

//
// I2c device path
//
AMI_I2C_HOST_DEVICE_PATH_EX gVendorNode =
{
    {
        {
            {
                HARDWARE_DEVICE_PATH, HW_VENDOR_DP,
                {sizeof(AMI_I2C_HOST_DEVICE_PATH)}
            },
            AMI_I2C_HOST_DEVICE_PATH_GUID
        },
        0,
        FALSE
    },

    {
        END_DEVICE_PATH_TYPE, END_ENTIRE_DEVICE_PATH_SUBTYPE,
        {sizeof(EFI_DEVICE_PATH_PROTOCOL)}
    }
};


/**

    Add an I2c device

    @param[in]  This                  AMI_I2C_DEVICE_POLICY_PROTOCOL
    @param[in]  DeviceGuid            The I2c device guid.
    @param[in]  ControllerIndex       The I2c device is under which controller index.
    @param[in]  BusConfiguration      The I2c device bus speed configuration.
    @param[in]  SlaveAddress          I2c slave address.
    @param[in]  HidAddress            An hid address
    @param[in]  GetI2cIntFn           I2C devcie interrupt callback function.
    @param[in]  I2cDevResetFn         I2C device reset callback function.

    @retval EFI_SUCCESS               Add the device to the list successfully.
    @retval EFI_INVALID_PARAMETER     The DeviceGuid is invalid.
    @retval EFI_OUT_OF_RESOURCES      Failed to allocate the resource for new devcie.

**/
EFI_STATUS
EFIAPI
AmiAddI2cDevice(
    IN      AMI_I2C_DEVICE_POLICY_PROTOCOL  *This,
    IN      EFI_GUID                        *DeviceGuid,
    IN      UINT32                          ControllerIndex,
    IN      UINT32                          BusConfiguration,
    IN      UINT32                          SlaveAddress,
    IN      UINT16                          HidAddress,
    IN      GET_I2C_INTRRUPT_STATUS         GetI2cIntFn,
    IN      I2C_DEVICE_RESET                I2cDevResetFn
    )
{
    AMI_I2C_DEVICE          *NewDevice;
    AMI_I2C_DEVICE          *AmiI2cDevice;
    LIST_ENTRY              *I2cDevList, *Node;
    UINT32                  DeviceIndex;

    if (DeviceGuid == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    I2cDevList = &This->I2cDeviceList;
    DeviceIndex = 1;
    for (Node = GetFirstNode(I2cDevList); !IsNull(I2cDevList, Node); Node = GetNextNode (I2cDevList, Node)) {
        AmiI2cDevice = AMI_I2C_DEV_FROM_THIS (Node, ListNode);
        //
        // To get the match controller.
        //
        if (AmiI2cDevice->I2cControllerIndex == ControllerIndex) {
            //
            // Ensure the device is not in list
            //
            if (CompareGuid(&AmiI2cDevice->DeviceGuid, DeviceGuid)) {
                return EFI_INVALID_PARAMETER;
            }
            //
            // To get the maximum device index under this controller.
            //
            if (AmiI2cDevice->I2cDevice.DeviceIndex >= DeviceIndex) {
                DeviceIndex = AmiI2cDevice->I2cDevice.DeviceIndex + 1;
            }
        }
    }

    NewDevice = AllocateZeroPool (sizeof (AMI_I2C_DEVICE));
    if (NewDevice == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    NewDevice->Signature                      = AMI_I2C_DEV_SIGNATURE;
    NewDevice->I2cDevice.DeviceGuid           = &NewDevice->DeviceGuid;
    NewDevice->I2cDevice.DeviceIndex          = DeviceIndex;
    NewDevice->I2cDevice.HardwareRevision     = 1;
    NewDevice->I2cDevice.I2cBusConfiguration  = BusConfiguration;
    NewDevice->I2cDevice.SlaveAddressCount    = 1;
    CopyGuid (&NewDevice->DeviceGuid, DeviceGuid);
    NewDevice->I2cDevice.SlaveAddressArray    = &NewDevice->I2cSlaveAddr;
    NewDevice->I2cControllerIndex             = ControllerIndex;
    NewDevice->HidAddress                     = HidAddress;
    NewDevice->I2cSlaveAddr                   = SlaveAddress;
    NewDevice->GetI2cInterruptStatus          = GetI2cIntFn;
    NewDevice->I2cDeviceReset                 = I2cDevResetFn;

    InsertTailList (&This->I2cDeviceList, &NewDevice->ListNode);

    return EFI_SUCCESS;
}


/**

    Remove I2c device

    @param[in]  This                  AMI_I2C_DEVICE_POLICY_PROTOCOL
    @param[in]  DeviceGuid            The I2c device guid.

    @retval EFI_SUCCESS               Add the device to the list successfully.
    @retval EFI_NOT_FOUND             The specific device can not found.

**/
EFI_STATUS
EFIAPI
AmiRemoveI2cDevice(
    IN      AMI_I2C_DEVICE_POLICY_PROTOCOL  *This,
    IN      EFI_GUID                        *DeviceGuid
    )
{
    LIST_ENTRY              *I2cDevList;
    LIST_ENTRY              *Node;
    AMI_I2C_DEVICE          *AmiI2cDevice;
    BOOLEAN                 FoundDevice = FALSE;

    I2cDevList = &This->I2cDeviceList;
    for (Node = GetFirstNode(I2cDevList); !IsNull(I2cDevList, Node); Node = GetNextNode (I2cDevList, Node)) {
        AmiI2cDevice = AMI_I2C_DEV_FROM_THIS (Node, ListNode);
        if (CompareGuid (DeviceGuid, &AmiI2cDevice->DeviceGuid)) {
            FoundDevice = TRUE;
            break;
        }
    }

    if (FoundDevice == FALSE) {
        return EFI_NOT_FOUND;
    }

    RemoveEntryList(&AmiI2cDevice->ListNode);
    FreePool (AmiI2cDevice);
    return EFI_SUCCESS;
}

/**

    Get I2c device by specific guid.

    @param[in]  This                  I2c device policy protocol
    @param[in]  DeviceGuid            I2c Devcie guid
    @param[in out]  I2cDevice         A pointer to pointed EFI_I2C_DEVICE instance.


    @retval EFI_SUCCESS               Get the I2c devcie successfully.
    @retval EFI_NOT_FOUND             Can not find the match I2c device by Device guid.

**/
EFI_STATUS
EFIAPI
AmiGetI2cDevice (
    IN      AMI_I2C_DEVICE_POLICY_PROTOCOL  *This,
    IN      EFI_GUID                        *DeviceGuid,
    IN OUT  EFI_I2C_DEVICE                  **I2cDevice
    )
{
    EFI_STATUS              Status = EFI_NOT_FOUND;
    AMI_I2C_DEVICE          *AmiI2cDevice;
    LIST_ENTRY              *I2cDevList, *Node;

    I2cDevList = &This->I2cDeviceList;
    for (Node = GetFirstNode(I2cDevList); !IsNull(I2cDevList, Node); Node = GetNextNode (I2cDevList, Node)) {
        AmiI2cDevice = AMI_I2C_DEV_FROM_THIS (Node, ListNode);
        if (CompareGuid (&AmiI2cDevice->DeviceGuid, DeviceGuid)) {
            *I2cDevice = &AmiI2cDevice->I2cDevice;
            Status = EFI_SUCCESS;
            break;
        }
    }

    return Status;
}

/**
    This function is the entry point for initiailize the I2C host controller device path
    and produced the AMI_I2C_DEVICE_POLICY_PROTOCOL.

    device path..

    @param ImageHandle     Image handle for this driver
    @param SystemTable     Pointer to the EFI system table.

    @retval return EFI_SUCCESS

**/
EFI_STATUS
EFIAPI
I2cInitializeDxeEntryPoint (
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
    )
{
    EFI_STATUS                      Status;
    UINTN                           I2cBusFreq;
    UINTN                           I2cBusConfiguration;
    UINTN                           Index;
    UINTN                           HandleCount = 0;
    EFI_HANDLE                      *HandleBuffer = NULL;
    EFI_HANDLE                      PolicyHandle = NULL;
    AMI_I2C_HC_OPERATION_PROTOCOL   *I2cHcOperationProtocol;
    AMI_I2C_HOST_DEVICE_PATH_EX     *I2cHostContext = NULL;
    AMI_I2C_DEVICE_POLICY_PROTOCOL  *I2cDevicePolicyProtocol = NULL;
    AMI_I2C_LOCATION_INFO           I2cLocInfo;

    Status = gBS->LocateHandleBuffer (
            ByProtocol,
            &gAmiI2cHcOperationProtocolGuid,
            NULL,
            &HandleCount,
            &HandleBuffer
            );

    DEBUG ((DEBUG_INFO, "Find AMI_I2C_HC_OPERATION_PROTOCOL Count = %x\n", HandleCount));

    if (EFI_ERROR (Status)) {
        return Status;
    }

    //
    // Build Host controller handle
    //
    for (Index = 0; Index < HandleCount; Index++) {
        Status = gBS->HandleProtocol (
                HandleBuffer[Index],
                &gAmiI2cHcOperationProtocolGuid,
                (VOID **) &I2cHcOperationProtocol
                );
        if (!EFI_ERROR (Status)) {
            I2cHcOperationProtocol->GetConfiguration (I2cHcOperationProtocol, &I2cBusFreq);
            switch (I2cBusFreq) {
                case I2C_HC_100KHZ:
                    I2cBusConfiguration = 0;
                    break;

                case I2C_HC_400KHZ:
                    I2cBusConfiguration = 1;
                    break;

                case I2C_HC_1MHZ:
                    I2cBusConfiguration = 2;
                    break;
            }

            DEBUG ((DEBUG_INFO, "I2c Host Freq = %d, I2cBusConfiguration = %d\n", I2cBusFreq, I2cBusConfiguration));

            I2cHostContext = AllocateZeroPool (sizeof (AMI_I2C_HOST_DEVICE_PATH_EX));
            if (I2cHostContext == NULL) {
                FreePool (HandleBuffer);
                return EFI_OUT_OF_RESOURCES;
            }

            gVendorNode.I2cHostDevicePath.I2cBusConfiguration = I2cBusConfiguration;
            if (I2cHcOperationProtocol->Version >= AMI_I2C_HC_VERSION_2) {
                Status = I2cHcOperationProtocol->GetInfo (I2cHcOperationProtocol, &I2cLocInfo);
                if (EFI_ERROR(Status)) {
                    continue;
                }
                gVendorNode.I2cHostDevicePath.I2cControllerIndex  = I2cLocInfo.HcIndex;
            } else {
                gVendorNode.I2cHostDevicePath.I2cControllerIndex  = Index;
            }
            CopyMem(I2cHostContext, &gVendorNode, sizeof (AMI_I2C_HOST_DEVICE_PATH_EX));

            // Install I2c device path.
            Status = gBS->InstallProtocolInterface (
                    &HandleBuffer[Index],
                    &gEfiDevicePathProtocolGuid,
                    EFI_NATIVE_INTERFACE,
                    I2cHostContext
                    );
            DEBUG ((DEBUG_INFO, "Install I2c Hc device path: Index = %x, Status = %r, Handle = %x\n", Index, Status,HandleBuffer[Index]));
            if (EFI_ERROR (Status)) {
                FreePool (I2cHostContext);
                FreePool (HandleBuffer);
                return Status;
            }
        }
    }

    if (HandleBuffer) {
        FreePool (HandleBuffer);
    }


    I2cDevicePolicyProtocol = AllocateZeroPool (sizeof (AMI_I2C_DEVICE_POLICY_PROTOCOL));
    if (I2cDevicePolicyProtocol == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    I2cDevicePolicyProtocol->AddI2cDevice    = AmiAddI2cDevice;
    I2cDevicePolicyProtocol->RemoveI2cDevice = AmiRemoveI2cDevice;
    I2cDevicePolicyProtocol->GetI2cDevice    = AmiGetI2cDevice;
    InitializeListHead(&I2cDevicePolicyProtocol->I2cDeviceList);

    Status = gBS->InstallProtocolInterface (
                 &PolicyHandle,
                 &gAmiI2cDevicePolicyProtocolGuid,
                 EFI_NATIVE_INTERFACE,
                 (VOID *) I2cDevicePolicyProtocol
                 );

    return Status;
}

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
