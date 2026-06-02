//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header: \Lenovo\OEMEM\OemExBootOrder\ExBootOptionFilter.c  2013/3/28 13:51:14 DerekLun $
//
// $Revision: 1 $
//
// $Date:2013/3/28 13:51:44  $
//******************************************************************************
// Revision History
// ----------------
// $Log: \Lenovo\OEMEM\OemExBootOrder\ExBootOptionFilter.c $
//
// 1. 2013/3/28 13:51:59	DerekLun
//   Initial Version.    
//
/**
     Name: ExBootOptionFilter.c
      
     Description: 
        This file will filtrate the device.
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <AmiDxeLib.h>
#include <BootOptions.h>
//#include <EdkiiCommon.h>
#include <Protocol/DevicePath.h>
#include <Protocol/SimpleFileSystem.h>
#include <Setup.h>   //USBBootSupport
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
#define EFI_END_ENTIRE_DEVICE_PATH            0x7f
#define EFI_END_ENTIRE_DEVICE_PATH_SUBTYPE    0xff

#define EfiDevicePathType(a)                  (((a)->Type) & 0x7f)
#define EfiIsDevicePathEndType(a)             (EfiDevicePathType (a) == 0x7f)

#define EfiIsDevicePathEndSubType(a)          ((a)->SubType == EFI_END_ENTIRE_DEVICE_PATH_SUBTYPE)
#define EfiIsDevicePathEndInstanceSubType(a)  ((a)->SubType == EFI_END_INSTANCE_DEVICE_PATH)

#define IsDevicePathEnd(a)                 (EfiIsDevicePathEndType (a) && EfiIsDevicePathEndSubType (a))
#define EfiIsDevicePathEndInstance(a)         (EfiIsDevicePathEndType (a) && EfiIsDevicePathEndInstanceSubType (a))

#define DevicePathNodeLength(a)     ( ((a)->Length[0]) | ((a)->Length[1] << 8) )

#define NextDevicePathNode(a)       ( (EFI_DEVICE_PATH_PROTOCOL *) ( ((UINT8 *) (a)) + DevicePathNodeLength(a)))

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

CHAR16  * OsFilePath[]=  {\
    L"\\EFI\\BOOT\\BOOTX64.EFI",  \
    L"\\EFI\\Microsoft\\Boot\\bootmgfw.efi", \
    L"\\EFI\\Ubuntu\\grubx64.efi", \
    L"\\EFI\\Redhat\\elilo.efi", \
    L"\\EFI\\Suse\\elilo.efi", \
    L"\\EFI\\REDHAT\\GRUB.EFI", \
    NULL
};
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

BOOLEAN ThisDevIsUnbootable(
	IN	EFI_SIMPLE_FILE_SYSTEM_PROTOCOL * SimpleFileSystem
)
{
	EFI_STATUS	Status;
	UINT8	i;
	EFI_FILE_PROTOCOL	*pRootFile=NULL;
    EFI_FILE_PROTOCOL   *pFile=NULL;
//USBBootSupport ->>   
    EFI_GUID            pSetupGuid = SETUP_GUID;
    UINTN               VarSize = 0;
    SETUP_DATA          SetupData;
	
    VarSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup", &pSetupGuid, NULL, &VarSize, &SetupData);
    if(EFI_ERROR(Status)) return FALSE;
    
    if(!SetupData.ReservedSetupData_Byte_0) return TRUE;
//<<--USBBootSupport    
	Status = SimpleFileSystem->OpenVolume(SimpleFileSystem,&pRootFile);
	if (EFI_ERROR (Status)) return	TRUE;

	for(i=0; OsFilePath[i]; i++){
	    LEM_DEBUG (( DEBUG_VERBOSE, "  FiltrateUsbDevIfNOTBootable i is %x \n",i));

		Status = pRootFile->Open(pRootFile,&pFile,(CHAR16*)OsFilePath[i],EFI_FILE_MODE_READ,0);
		if (!EFI_ERROR (Status))	break;
	}
	if(pFile)pFile->Close(pFile);                   //must close 
	if(pRootFile)pRootFile->Close(pRootFile);
    
    if(OsFilePath[i])	return	FALSE;
    
    return TRUE;
}
 
/**
     Procedure:   FiltrateUsbDevIfNOTBootable
     Description: FiltrateUsbDevIfNOTBootable
     
     @param  IN BOOT_DEVICE *Device 
     
     @retval  BOOLEAN
**/
BOOLEAN FiltrateUsbDevIfNOTBootable( 
    IN BOOT_DEVICE *Device 
)
{
    EFI_STATUS Status;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL  *SimpleFileSystem = NULL;
    EFI_DEVICE_PATH_PROTOCOL *DevPath =NULL;

    if(Device->BbsIndex != INVALID_BBS_INDEX) return  FALSE;

    Status = pBS->HandleProtocol (
                Device->DeviceHandle,
                &gEfiSimpleFileSystemProtocolGuid,
                &SimpleFileSystem );
    if (EFI_ERROR(Status)) return FALSE;      

    Status = pBS->HandleProtocol( 
                Device->DeviceHandle, 
                &gEfiDevicePathProtocolGuid, 
                &DevPath );
    if (EFI_ERROR(Status)) return FALSE;  //Don;t know how to handle, if no device path.

    while( !(IsDevicePathEnd(DevPath)) )
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "  FiltrateUsbDevIfNOTBootable %x,%x \n",DevPath->Type,DevPath->SubType));

        if((MESSAGING_DEVICE_PATH == DevPath->Type) &&(DevPath->SubType==MSG_USB_DP))	break;
        	
		DevPath = NextDevicePathNode(DevPath);
    }
    
    if(IsDevicePathEnd(DevPath))	return	FALSE; //not usb key
    
    //Check if the usb dev is bootable.
    
    return (ThisDevIsUnbootable(SimpleFileSystem));
}
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
