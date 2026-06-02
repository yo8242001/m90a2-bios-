//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.          **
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
BatteryCheck.c

This function is used for OEM can decided AFU flash behavior, when AC/Battery 
is under warning status and can output the OEM String message to the flash utility.

*/

//---------------------------------------------------------------------------
// Include Files
//---------------------------------------------------------------------------

#include <Efi.h>
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "BatteryCheck.h"
#include "../Ofbd.h"
//Lenovo_eModule_Files_Override Start
#include <Library\LEMBSPLib.h>
#include <OfbdFuncInc.h>
//Lenovo_eModule_Files_Override End

//#define CONVERT_TO_STRING(a) #a
#define STR(a) CONVERT_TO_STRING(a)


/**
   	Ofbd (Oem AC/Battery Check handle)
	
	This function is used for OEM can implement their AC/Battery check rule in 
	here and then request the Afu to stop the flash procedure or display the 
	error message when necessary.
	
	@param pOFBDHdr - Ofbd header.

  	@return EFI_STATUS
  	@retval EFI_SUCCESS Function executed successfully
*/ 

EFI_STATUS
OFBDBatteryCheck( 
    IN OUT OFBD_HDR *pOFBDHdr)
{
    EFI_STATUS Status = EFI_SUCCESS;

#if BATTERYCHECK_SAMPLE_TEST

	UINT8 *pOFBDTblEnd;
//Lenovo_eModule_Files_Override--	OFBD_TC_5B_AC_BATTERY_STRUCT *AC_BatteryPtr;

//Lenovo_eModule_Files_Override--	char *ErrorMsg_1 = "AC adapter is not connected.For an update, the AC adapter has to be connected.";
//Lenovo_eModule_Files_Override--	char *ErrorMsg_2 = "There is no installed battery or the remaining charge level of the battery is lower than 60%%.Check your battery.";
//Lenovo_eModule_Files_Override--	char *ErrorMsg_3 = "There is no installed battery or the remaining charge level of the battery is lower than 30%%.Check your battery.";
//Lenovo_eModule_Files_Override--	char *ErrorMsg_4 = "No support this version of flash Common Interface.";
//Lenovo_eModule_Files_Override Start
	BOOLEAN     ACBatteryLow = FALSE;
//    char        *LowBatteryWar = "Battery capacity is less than 10 Percentage, Please plug in AC adaptor.";
    char        *LowBatteryWar = "Battery capacity is less than 10%%, Please plug in AC adaptor.";
//Lenovo_eModule_Files_Override End
    
	pOFBDTblEnd = (UINT8 *)((UINT8 *)pOFBDHdr + gOFBD_Size);
//Lenovo_eModule_Files_Override--	AC_BatteryPtr = (OFBD_TC_5B_AC_BATTERY_STRUCT *)((UINT8 *)pOFBDHdr + sizeof(OFBD_HDR) + sizeof(OFBD_EXT_HDR)); 

//Lenovo_eModule_Files_Override--	switch(AC_BatteryPtr->dbGetSts)
//Lenovo_eModule_Files_Override--	{
	//
    // Please add your code here +>>>
    //
//Lenovo_eModule_Files_Override--		case OFBD_TC_AC_BAT_INFO_REQ:
			/*
			//+>>>if AC/Battery has an issue please add your message here
				Strcpy (pOFBDTblEnd , ErrorMsg_1);
            	pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
 				AC_BatteryPtr->dbRetSts |= OFBD_RS_AC_BAT_ERR ;
			//<<<
			*/
//Lenovo_eModule_Files_Override--				AC_BatteryPtr->dbRetSts |= OFBD_RS_AC_BAT_OK;
//Lenovo_eModule_Files_Override--		break;

//Lenovo_eModule_Files_Override--		default:
//Lenovo_eModule_Files_Override--			AC_BatteryPtr->dbRetSts |= OFBD_RS_AC_BAT_OK;
//Lenovo_eModule_Files_Override--		break;
	//
    // Please add your code here <<<+
    //

//Lenovo_eModule_Files_Override--	}

//Lenovo_eModule_Files_Override Start
	Status = CheckACBatteryLowHOOK(&ACBatteryLow);
	if(ACBatteryLow){
	    pOFBDHdr->OFBD_RS |= OFBD_RS_ERR_OUT + OFBD_RS_DIS_OEMSTR;
        Strcpy (pOFBDTblEnd, LowBatteryWar);
	}
//Lenovo_eModule_Files_Override End
  
#endif  // #ifdef BATTERYCHECK_SAMPLE_TEST

//Lenovo_eModule_Files_Override--    return(Status);
    return EFI_SUCCESS;    //Lenovo_eModule_Files_Override
}

/**
   	This function is Ofbd Battery Check Header function entry point

	@param Buffer - Ofbd header.
  	@param pOFBDDataHandled - handle value returns
  	
	@retval	0xFF means Function executed successfully
	@retval	0xFE means Function error occured
*/ 

VOID BatteryCheckEntry (
    IN VOID             *Buffer,
    IN OUT UINT8        *pOFBDDataHandled )
{
	OFBD_HDR *pOFBDHdr;
	OFBD_EXT_HDR *pOFBDExtHdr; 
	VOID *pOFBDTblEnd;

//Lenovo_eModule_Files_Override--	if(*pOFBDDataHandled == 0)
//Lenovo_eModule_Files_Override--	{
		pOFBDHdr = (OFBD_HDR *)Buffer;
		pOFBDExtHdr = (OFBD_EXT_HDR *)((UINT8 *)Buffer + sizeof(OFBD_HDR));
		pOFBDTblEnd = (VOID *)((UINT8 *)Buffer + gOFBD_Size);    
		
//Lenovo_eModule_Files_Override--		if(pOFBDHdr->OFBD_FS & OFBD_FS_AC_BAT)
	    if(pOFBDHdr->OFBD_FS & OFBD_FS_ORI)    //Lenovo_eModule_Files_Override
		{   
			//Check Type Code ID
//Lenovo_eModule_Files_Override--			if(pOFBDExtHdr->TypeCodeID == OFBD_EXT_TC_AC_BAT)
//Lenovo_eModule_Files_Override--			{  
				if(OFBDBatteryCheck(pOFBDHdr) == EFI_SUCCESS)
				{
					//Battery Check Handled.
//Lenovo_eModule_Files_Override--					*pOFBDDataHandled = 0xFF;      
					return;
				}
//Lenovo_eModule_Files_Override--			} 
			//Error occured
//Lenovo_eModule_Files_Override--			*pOFBDDataHandled = 0xFE;          
//Lenovo_eModule_Files_Override--			return;
		}  
//Lenovo_eModule_Files_Override--	}

    return;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
