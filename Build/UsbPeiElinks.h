EFI_STATUS XhciPeiUsbEntryPoint(
    IN EFI_FFS_FILE_HEADER *FfsHeader,
    IN EFI_PEI_SERVICES    **PeiServices );

#define USB_PEI_HOST_DRIVER XhciPeiUsbEntryPoint,