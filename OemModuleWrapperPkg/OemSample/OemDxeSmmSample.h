//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

UINT32 SMM_FLASH_GET_SIZE(
);

UINT32 SMM_FLASH_GET_ERASE_SIZE(
);

EFI_STATUS SMM_FLASH_GET_NAME(
   OUT  CHAR8   *String
);

EFI_STATUS SMM_FLASH_READ(
   IN   UINT8   *Dest,
   IN   UINTN   Src,
   IN   UINTN   Length
);

EFI_STATUS SMM_FLASH_PROGRAM(
   IN   UINTN   Dest,
   IN   UINT8   *Src,
   IN   UINTN   Length
);

EFI_STATUS SMM_FLASH_ERASE(
   IN   UINTN   Dest,
   IN   UINTN   Length
);

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

