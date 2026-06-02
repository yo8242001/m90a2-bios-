//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************

/** @file
  Include empty functions for compiling, it is meaningless.

**/

/**
  Empty function, just for link OEMEMLib
  
  @param    Empty1  Empty input parameter, just for stack balance.
  @param    Empty2  Empty input parameter, just for stack balance.

  @return   EFI_STATUS
  @retval   must return the EFI_UNSUPPORTED which mean this function is for compile
            rather than actual function.

  @note
            please never invoke the SysMgmtPswMatch in this driver.
**/
EFI_STATUS
WMIPasswordEncode (
    VOID    *Empty1 ,
    VOID    *Empty2
)
{
    return EFI_UNSUPPORTED ;
}
