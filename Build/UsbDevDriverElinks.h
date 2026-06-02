EFI_STATUS UsbBusInit(
    EFI_HANDLE  ImageHandle,
    EFI_HANDLE  ServiceHandle);
EFI_STATUS UsbHidInit(
    EFI_HANDLE  ImageHandle,
    EFI_HANDLE  ServiceHandle);
EFI_STATUS UsbMassInit(
    EFI_HANDLE  ImageHandle,
    EFI_HANDLE  ServiceHandle);

#define USB_DEV_EFI_DRIVER UsbBusInit,UsbHidInit,UsbMassInit,

VOID USBHIDFillDriverEntries(DEV_DRIVER *DevDriver);
VOID USBMassFillDriverEntries(DEV_DRIVER *DevDriver);

#define USB_DEV_DELAYED_DRIVER USBHIDFillDriverEntries,USBMassFillDriverEntries,

VOID USBHubFillDriverEntries(DEV_DRIVER *DevDriver);
VOID BusFillDriverEntries(DEV_DRIVER *DevDriver);
VOID USBHIDFillDriverEntries(DEV_DRIVER *DevDriver);
VOID USBMassFillDriverEntries(DEV_DRIVER *DevDriver);

#define USB_DEV_DRIVER USBHubFillDriverEntries,BusFillDriverEntries,USBHIDFillDriverEntries,USBMassFillDriverEntries,


#define KBD_BUFFER_CHECK_ELINK_LIST 


#define USB_HID_TYPE_CHECK_ELINK_LIST 


#define USB_HID_BUFFER_CHECK_ELINK_LIST 


#define EHCI_GET_ROOT_HUB_PORT_SPEED_ELINK_LIST 