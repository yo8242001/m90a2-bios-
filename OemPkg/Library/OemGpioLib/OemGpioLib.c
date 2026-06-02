//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//
// $Header: $
//
// $Revision: $
//
// $Date: $
//
//*****************************************************************************

/** @file OemGpioLib.c
    This file contains Oem GPIO setting

**/
#include <Efi.h>
#include <Pei.h>
#include <token.h>
#include <AmiLib.h>
#include <AmiCspLib.h>
#include <AmiPeiLib.h>
#include <Ppi/CspLibPpi.h>
#include <AmiSbGpio.h>     // for GPIO table
#include <OemGpioLib.h>     // for GPIO table



EFI_STATUS GetcustoemrGpioTable(
        IN  UINT16                   BoardId,
        OUT GPIO_INIT_CONFIG         **GpioTable,
        OUT UINTN                    *TableSize
)
{
    *GpioTable = mOemGpioTableRklSUdimmDdr4 ;
    *TableSize = sizeof(mOemGpioTableRklSUdimmDdr4) / sizeof(GPIO_INIT_CONFIG) ;
    
    return EFI_SUCCESS;
}


//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

