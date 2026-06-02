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
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "minisetup.h"
#include "Win8UseDevice.h"

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
BOOT_DATA *BootGetBootData( UINT16 Option );
VOID *VarGetNvramName( CHAR16 *name, EFI_GUID *guid, UINT32 *attributes, UINTN *size );

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    find the 1st usb boot option and boot..

    @param 
    
    @retval UINT16
        BootOption Number
    
**/
UINT16
GetUsbBootOption()
{
	UINT16	i;
	UINTN Size =0, size1=0;
	UINT16  *pBootOrder=NULL;
    EFI_DEVICE_PATH_PROTOCOL  *Dp = NULL; 
	BOOT_DATA *pBootData =NULL;
	CHAR16	*string = GENERIC_USB_STRING;
	
	size1 = (Wcslen(string) + 1) * sizeof(CHAR16);
	Size =0 ;
	
	pBootOrder = (UINT16 *)VarGetNvramName( L"BootOrder", &gEfiGlobalVariableGuid, NULL, &Size );
	
	Size = Size /sizeof(UINT16);

	for ( i = 0; i < Size; i++)
	{
		pBootData = BootGetBootData(pBootOrder[i]);

		if(pBootData == NULL || !(pBootData->Active & LOAD_OPTION_ACTIVE))
                continue;

        if (MemCmp(pBootData->Name, string, size1) == 0)
            continue;

		Dp = pBootData->DevicePath;
		if(Dp == NULL)	continue;

		//find the 1st valid boot option
		while ( !EfiIsDevicePathEnd( Dp ))
		{        
		    if ((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_USB_DP))
		        return pBootOrder[i]; 

			Dp = NextDevicePathNode( Dp );  

		}
	}
		return	0xfe;
}

/**
    find the 1st cd/dvd boot option and boot..

    @param 
    
    @retval UINT16
        BootOption Number
    
**/
UINT16
GetCdDvdBootOption()
{
	UINTN        i=0, StringLen=0, BootOrderNum =0;
	UINT16       *pBootOrder = NULL;
	BOOT_DATA    *pBootData = NULL;
	CHAR16	     *string = CD_DVD_STRING;
    EFI_DEVICE_PATH_PROTOCOL  *Dp = NULL; 


	StringLen = (Wcslen(string) + 1) * sizeof(CHAR16);
	pBootOrder = (UINT16 *)VarGetNvramName( L"BootOrder", &gEfiGlobalVariableGuid, NULL, &BootOrderNum );
	
	BootOrderNum = BootOrderNum /sizeof(UINT16);

	for ( i = 0; i < BootOrderNum; i++)
	{
		pBootData = BootGetBootData(pBootOrder[i]);

		if(pBootData == NULL || !(pBootData->Active & LOAD_OPTION_ACTIVE))
            continue;
            
        if (MemCmp(pBootData->Name, string, StringLen) == 0)
            continue;
            
		Dp = pBootData->DevicePath;
		if(Dp == NULL)	continue;

		//find the 1st valid boot option
		while ( !EfiIsDevicePathEnd( Dp ))
		{        
		    if ((Dp->Type == MEDIA_DEVICE_PATH) && (Dp->SubType == MEDIA_CDROM_DP))
		        return pBootOrder[i]; 

			Dp = NextDevicePathNode( Dp );  
		}
	}
	return	0xfe;
}

/**
  Check the BootNext, judge if it is the generic boot option and convert it to
  boot.

  @return EFI_STATUS The status about the converter.

  @retval EFI_NOT_FOUND If found no BootData.

**/
EFI_STATUS
Win8UseDeviceBoot (
    IN  UINT16 *OptionNumber
)
{
    EFI_STATUS  Status              = EFI_SUCCESS ;
    UINT16      Number              = 0xfe ;
    UINTN       StringSize          = 0 ;
    BOOT_DATA   *pBootData          = NULL ;
    CHAR16      *stringGenericUsb   = GENERIC_USB_STRING ;
    CHAR16      *stringCdDvd        = CD_DVD_STRING ;

    pBootData = BootGetBootData ( *OptionNumber ) ;
    if ( !pBootData )
    {
        LEM_DEBUG (( DEBUG_WARN , "Can't get the BootData\n" )) ;
        return EFI_NOT_FOUND ;
    }

    if ( WIN8_Use_Generic_USB_Support == 1 )
    {
        StringSize = (Wcslen(stringGenericUsb) + 1) * sizeof(CHAR16) ;
        if ( MemCmp(pBootData->Name, stringGenericUsb, StringSize) == 0 )
        {
            //boot next is generic usb device
            Number = GetUsbBootOption() ;
            *OptionNumber = Number ;
            return Status ;
        }
    }

    if ( WIN8_Use_Generic_CDDVD_Support == 1 )
    {
        StringSize = (Wcslen(stringCdDvd) + 1) * sizeof(CHAR16) ;
        if ( MemCmp(pBootData->Name, stringCdDvd, StringSize) == 0 )
        {
            //boot next is CD/DVD Device
            Number = GetCdDvdBootOption() ;
            *OptionNumber = Number ;
            return Status ;
        }
    }

    if ( !(pBootData->Active & LOAD_OPTION_ACTIVE) )
        *OptionNumber = 0xfe ;

    return Status ;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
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
