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
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <Token.h>
#include <Efi.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\DevicePath.h>
#include <BootOptions.h>
#include "BootOptionBootDeviceFilter.h"


//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------
BOOLEAN LEMUsbFilter( 
    IN BOOT_DEVICE *Device,
    IN UINT8 LEMUsbFilterFlag 
);
//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------


/**
    BootOption BootDevice Filter

    @param BOOT_DEVICE *Device
    
    @retval BOOLEAN
    TRUE - boot option will be removed from boot list
    FALSE - boot option won't be removed from boot list
    
**/
BOOLEAN
LEMBootOptionBootDeviceFilter(
    IN BOOT_DEVICE *Device 
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT8                   LEMUsbFilterFlag = 0;   //1 - remove from boot list; 0 - won't be remove from boot list
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] LEMBootOptionBootDeviceFilter entry \n"));
    
    //Get Usb Filter Flag
    GetLEMUsbFilterFlag(&LEMUsbFilterFlag);
    
    //
    //add other Filter Flag
    //
    
    if(LEMUsbFilter(Device, LEMUsbFilterFlag)) return TRUE; //if need remove from boot list, return TRUE
    
    //
    //add other device filter
    //
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] boot option won't be removed from boot list \n"));
    return FALSE;
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
