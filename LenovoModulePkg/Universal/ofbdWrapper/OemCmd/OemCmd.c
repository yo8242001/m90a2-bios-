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
OemCmd.c

By OEMCMD module, OEM engineers define customized commands to extend AFU functions. 
AFU sends OEM defined commands to BIOS if user issued /oemcmd:<command> or 
/cmd:{command}. Then BIOS reacts by these customized commands.

*/

//---------------------------------------------------------------------------
// Include Files
//---------------------------------------------------------------------------
#include <Efi.h>
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "OemCmd.h"
#include "../Ofbd.h"
//Lenovo_eModule_Files_Override Start
#include <OfbdFuncInc.h>
#include <Protocol\RomHoleReplacementProtocol.h>
//Lenovo_eModule_Files_Override End

#define STR(a) CONVERT_TO_STRING(a)

UINT32   LEM_OEM_CMD_TYPE = RomHoleReplaceMentInvalid;    //Lenovo_eModule_Files_Override++

/**
    Ofbd (Oem Command handle)

	Oem Command Support protocol is for Flash Utility to send specific command 
	
	parameters to BIOS for customer special purpose.
	
    @param pOFBDHdr - Ofbd header.

    @return EFI_STATUS
    @retval EFI_SUCCESS Function executed successfully
*/ 

EFI_STATUS
OFBDOEMCMDHandle( 
    IN OUT OFBD_HDR *pOFBDHdr)
{
    EFI_STATUS Status = EFI_SUCCESS;

#if OEM_CMD_CHECKING_SAMPLE_TEST

	UINT8 *pOFBDTblEnd;
	UINT8 *pCMDBufferStr;
	UINT32 ddCMDLength = 0;
	char *DisOemBFStr = "Sample Message: OEM CMD Before Flash Run is OK !!";
	char *DisOemAFStr = "Sample Message: OEM CMD After Flash Run is OK !!";
	char *DisOemBEStr = "Sample Message: OEM CMD Before End Run is OK !!";
	char *DisOemSFStr = "Sample Message: OEM CMD Start to Flash Run is OK !!";
	
//Lenovo_eModule_Files_Override Start
	char *OemBFOA2Str   = "OA2 Before Flash Run is OK !!";
	char *OemBFOA3Str   = "OA3 Before Flash Run is OK !!";
	char *OemBFLogoStr  = "Logo Before Flash Run is OK !!";
	
    char *OemCmdOa2   = "OA2";
    char *OemCmdOa3   = "OA3";
    char *OemCmdLogo  = "LOGO";
    char *OemCmdLogoCN  = "LOGO:CN";
    char *Resethole  = "RESETHOLE";
    char *ResetLogo  = "RESETLOGO";
    
    char *OemCmdStrPtr  = NULL ;    // modify
    //    char OemCmdBuff[16];
//Lenovo_eModule_Files_Override End
    
	OFBD_TC_57_OEM_CMD_STRUCT *OCStructPtr;   
	
	pOFBDTblEnd = (UINT8 *)((UINT8 *)pOFBDHdr + gOFBD_Size);
	OCStructPtr = (OFBD_TC_57_OEM_CMD_STRUCT *)((UINT8 *)pOFBDHdr + sizeof(OFBD_HDR) + sizeof(OFBD_EXT_HDR)); 
	
	LEM_DEBUG (( DEBUG_VERBOSE , "[OFBD][Oem Cmd] OFBDOEMCMDHandle \n"));
	
	//
	// OEM add start here >>>+
	//
	
	//--------------------------------------------------------------------------------------
	//
	// OEM Notice : 
	//
	// case 1:
	// 		OCStructPtr->ddCMD is parse by AFU, according "/OEMCMD:x" to given Hex value.
	//
	// case 2:
	// 		OCStructPtr->ddCMD is "/CMD:{xxx}" command string offset.
	// 		OCStructPtr->ddReserve is command string length.
	//
	//--------------------------------------------------------------------------------------

	// IoWrite32(0x1080, OCStructPtr->ddCMD); //debug
	
	//------------------------------------------------------------------------------------------
	// Case 1
	//------------------------------------------------------------------------------------------
	
	// 01. Before Flash
	if (OCStructPtr->dwFlaSts == OFBD_TC_OEM_CMD_BF) {	 
		//--------------------------------------------------------------------------------------
		//
		// OEM Command sample definition:
		//
		//--------------------------------------------------------------------------------------
		// Bit 0  : Restart
		// Bit 1  : Shutdown
		// Bit 2  : Wait
		// ...
		// Bit 5 : No Check AC adapter
		// Bit 6 : OEM function 01
		// Bit 7 : OEM function 02
		// ...
		// 
		// 01. /OEMCMD:1	, OCStructPtr->ddCMD = 0x1  (Hex). ("Restart")
		// 02. /OEMCMD:5	, OCStructPtr->ddCMD = 0x5  (Hex). ("Restart" + "Wait")
		// 03. /OEMCMD:11	, OCStructPtr->ddCMD = 0x11 (Hex). ("No Check AC adapter" + "Restart")
		// 04. /OEMCMD:A2	, OCStructPtr->ddCMD = 0xA2 (Hex). ("OEM function 02" + "No Check AC adapter" + "Shutdown")
		// 05. /OEMCMD:123	, OCStructPtr->ddCMD = 0x123(Hex). ...
		// 06. /OEMCMD:AABB	, OCStructPtr->ddCMD = 0xAABB(Hex). ...
		//--------------------------------------------------------------------------------------
		
		//
		// OCStructPtr->ddCMD
		// 
		
		// Check Bit 0
		if (OCStructPtr->ddCMD & 0x1) {
			// Restart code
		}
		
		// Check Bit 1
		if (OCStructPtr->ddCMD >> 1 & 0x1) {
			// Shutdown code
		}
		
		// Check Bit 2
		if (OCStructPtr->ddCMD >> 2 & 0x1) {
			// Wait code
		}
		
		// Check Bit 5
		if (OCStructPtr->ddCMD >> 5 & 0x1) {
			// No Check AC adapter code
		}
		
		// Check Bit 7
		if (OCStructPtr->ddCMD >> 7 & 0x1) {
			// OEM function 02 code
		}
		
		// << debug >>	
		// set oem string flag for AFU to know
	    pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
	    // copy the oem string ptr for AFU
	    Strcpy((char *)pOFBDTblEnd, DisOemBFStr);
	    
	    
	// 02. After Flash
	} else if (OCStructPtr->dwFlaSts == OFBD_TC_OEM_CMD_AF) {
		
		// 
		// Display OEM String Usage +>>>
		// 
		
		// set oem string flag for AFU to know
	    pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
	    // copy the oem string ptr for AFU
	    Strcpy((char *)pOFBDTblEnd, DisOemAFStr);
	    
	    //
	    // Display OEM String Usage <<<+
	    //
	    
	// 03. Before End
	} else if (OCStructPtr->dwFlaSts == OFBD_TC_OEM_CMD_BE) {
	
		// OEM add ...
		
		// << debug >>
		// set oem string flag for AFU to know
	    pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
	    // copy the oem string ptr for AFU
	    Strcpy((char *)pOFBDTblEnd, DisOemBEStr);
	    
	} else if (OCStructPtr->dwFlaSts == OFBD_TC_OEM_CMD_SF) {
                // << debug >>	
		// set oem string flag for AFU to know
	    pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
	    // copy the oem string ptr for AFU
	    Strcpy((char *)pOFBDTblEnd, DisOemSFStr);
	    
    }
			   
	//------------------------------------------------------------------------------------------
	// Case 2
	//------------------------------------------------------------------------------------------
	// 05. Before Flash
	if (OCStructPtr->dwFlaSts == OFBD_TC_OEM_CMD_BUF) {	 
		//--------------------------------------------------------------------------------------
		//
		// OEM Command sample definition:
		//
		//--------------------------------------------------------------------------------------
		// 
		// 01. /CMD:{123}	    , OCStructPtr->ddCMD = 0x400(Hex), OCStructPtr->ddReserve = 3 (Bytes)
		// 02. /CMD:{Reset}	    , OCStructPtr->ddCMD = 0x400(Hex), OCStructPtr->ddReserve = 5 (Bytes)
		// 03. /CMD:{NoVer}     , OCStructPtr->ddCMD = 0x400(Hex), OCStructPtr->ddReserve = 5 (Bytes)
		// 04. /CMD:{NoAC}	    , OCStructPtr->ddCMD = 0x400(Hex), OCStructPtr->ddReserve = 4 (Bytes)
		// 05. /CMD:{Battery}	, OCStructPtr->ddCMD = 0x400(Hex), OCStructPtr->ddReserve = 7 (Bytes)
		// 06. /CMD:{NoAc Battery NoVer}	, OCStructPtr->ddCMD = 0x400(Hex), OCStructPtr->ddReserve = 18 (Bytes)
		//--------------------------------------------------------------------------------------
		
		//
		// Get Command String Offset
		// 
		pCMDBufferStr = (UINT8 *)((UINT8 *)pOFBDHdr + (OCStructPtr->ddCMD));
		
		ddCMDLength = OCStructPtr->ddReserve; // modify 
		Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, (ddCMDLength + 1), (VOID**)&OemCmdStrPtr);
		if(EFI_ERROR(Status)) return Status;
		//OemCmdStrPtr = AllocatePool(ddCMDLength + 1); //modify
		//= AsciiStrLen(pCMDBufferStr);
		 
//Lenovo_eModule_Files_Override Start
		//MemSet(OemCmdBuff, sizeof(OemCmdBuff), 0); //modify 
		//MemCpy(OemCmdBuff, pCMDBufferStr, OCStructPtr->ddReserve);
		//Strupr(OemCmdBuff);
		MemSet(OemCmdStrPtr, (ddCMDLength + 1), 0);
		MemCpy(OemCmdStrPtr, pCMDBufferStr, ddCMDLength);
		//AsciiStrCpy(OemCmdStrPtr,pCMDBufferStr);
		Strupr(OemCmdStrPtr);
		
		
		LEM_OEM_CMD_TYPE = RomHoleReplaceMentInvalid;
		
#if defined SLIC_TABLE_SUPPORT && SLIC_TABLE_SUPPORT
		//if(!MemCmp(OemCmdBuff, OemCmdOa2, Strlen(OemCmdOa2))) //modify
		//    LEM_OEM_CMD_TYPE = RomHoleReplaceMentOA2;
		if(!AsciiStrCmp(OemCmdStrPtr,OemCmdOa2))
		    LEM_OEM_CMD_TYPE = RomHoleReplaceMentOA2;
		
#endif
		//if(!MemCmp(OemCmdBuff, OemCmdOa3, Strlen(OemCmdOa3)))
		//    LEM_OEM_CMD_TYPE = RomHoleReplaceMentOA3;
		if(!AsciiStrCmp(OemCmdStrPtr,OemCmdOa3))
		    LEM_OEM_CMD_TYPE = RomHoleReplaceMentOA3;
		//if(!MemCmp(OemCmdBuff, OemCmdLogo, Strlen(OemCmdLogo)))
		//    LEM_OEM_CMD_TYPE = RomHoleReplaceMentLogo;
		if(!AsciiStrCmp(OemCmdStrPtr,OemCmdLogo))
		    LEM_OEM_CMD_TYPE = RomHoleReplaceMentLogo;
		//if(!MemCmp(OemCmdBuff, Resethole, Strlen(Resethole)))
		//    LEM_OEM_CMD_TYPE = RomHoleReplaceMentReset;
		if(!AsciiStrCmp(OemCmdStrPtr,Resethole))
		    LEM_OEM_CMD_TYPE = RomHoleReplaceMentReset;
		//if(!MemCmp(OemCmdBuff, ResetLogo, Strlen(ResetLogo)))
        //    LEM_OEM_CMD_TYPE = RomHoleReplaceMentResetLogo;
		if(!AsciiStrCmp(OemCmdStrPtr,ResetLogo))
		    LEM_OEM_CMD_TYPE = RomHoleReplaceMentResetLogo;
        //if(!MemCmp(OemCmdBuff, OemCmdLogoCN, Strlen(OemCmdLogoCN)))
        //    LEM_OEM_CMD_TYPE = RomHoleReplaceMentLogoCN;
		if(!AsciiStrCmp(OemCmdStrPtr,OemCmdLogoCN))
		    LEM_OEM_CMD_TYPE = RomHoleReplaceMentLogoCN;
//Lenovo_eModule_Files_Override End

        LEM_DEBUG (( DEBUG_VERBOSE , "[OFBD] LEM_OEM_CMD_TYPE = %x \n",LEM_OEM_CMD_TYPE));
		
		//
		// Get Command String Length
		//
		
		//ddCMDLength = OCStructPtr->ddReserve;//  modify  (turn it up )
		
		// << debug >>	
		// set oem string flag for AFU to know
//Lenovo_eModule_Files_Override--	    pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
	    pOFBDHdr->OFBD_RS |= OFBD_RS_SUPPORT;    //Lenovo_eModule_Files_Override++
	    // copy the oem string ptr for AFU
//Lenovo_eModule_Files_Override--	    Strcpy((char *)pOFBDTblEnd, DisOemBFStr);
	    
	    
	// 06. After Flash
	} else if (OCStructPtr->dwFlaSts == OFBD_TC_OEM_CMD_BUF_AF) {
		
		// 
		// Display OEM String Usage +>>>
		// 
		
		// set oem string flag for AFU to know
//Lenovo_eModule_Files_Override--	    pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
	    pOFBDHdr->OFBD_RS |= OFBD_RS_SUPPORT;    //Lenovo_eModule_Files_Override++
	    // copy the oem string ptr for AFU
//Lenovo_eModule_Files_Override--	    Strcpy((char *)pOFBDTblEnd, DisOemAFStr);
	    
	    //
	    // Display OEM String Usage <<<+
	    //
	    
	// 07. Before End
	} else if (OCStructPtr->dwFlaSts == OFBD_TC_OEM_CMD_BUF_BE) {
	
		// OEM add ...
		
		// << debug >>
		// set oem string flag for AFU to know
//Lenovo_eModule_Files_Override--	    pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
	    pOFBDHdr->OFBD_RS |= OFBD_RS_SUPPORT;    //Lenovo_eModule_Files_Override++
	    // copy the oem string ptr for AFU
//Lenovo_eModule_Files_Override--	    Strcpy((char *)pOFBDTblEnd, DisOemBEStr);
	    
	} else if (OCStructPtr->dwFlaSts == OFBD_TC_OEM_CMD_BUF_SF) {
                // << debug >>	
		// set oem string flag for AFU to know
//Lenovo_eModule_Files_Override--	    pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
	    pOFBDHdr->OFBD_RS |= OFBD_RS_SUPPORT;    //Lenovo_eModule_Files_Override++
	    // copy the oem string ptr for AFU
//Lenovo_eModule_Files_Override--	    Strcpy((char *)pOFBDTblEnd, DisOemSFStr);
	    
    }
    
	//
	// OEM add start here <<<+
	//
		
	// Setting Return Status is '1' for AFU to know OFBD has supported OEM CMD module.
//Lenovo_eModule_Files_Override Start
	if(LEM_OEM_CMD_TYPE == RomHoleReplaceMentInvalid)
	    OCStructPtr->dwRetSts = 0; /*Successfully*/
	else
//Lenovo_eModule_Files_Override End
	OCStructPtr->dwRetSts = 1;

#endif

    return(Status);
}

/**
   	This function is Ofbd Oem Command Checking function entry point

	@param Buffer - Ofbd header.
  	@param pOFBDDataHandled - handle value returns
  	
	@retval	0xFF means Function executed successfully
	@retval	0xFE means Function error occured
*/ 

VOID OEMCMDEntry (
    IN VOID             *Buffer,
    IN OUT UINT8        *pOFBDDataHandled )
{
	OFBD_HDR *pOFBDHdr;
	OFBD_EXT_HDR *pOFBDExtHdr; 
	VOID *pOFBDTblEnd;
	OFBD_TC_57_OEM_CMD_STRUCT *OCStructPtr;    

//Lenovo_eModule_Files_Override--	if(*pOFBDDataHandled == 0)
    if(1)//in case CRB use OFBD_FS_OEM_CMD too    //Lenovo_eModule_Files_Override++
	{
		pOFBDHdr = (OFBD_HDR *)Buffer;
		pOFBDExtHdr = (OFBD_EXT_HDR *)((UINT8 *)Buffer + sizeof(OFBD_HDR));
		OCStructPtr = (OFBD_TC_57_OEM_CMD_STRUCT *)((UINT8 *)pOFBDExtHdr + sizeof(OFBD_EXT_HDR)); 
		pOFBDTblEnd = (VOID *)((UINT8 *)Buffer + gOFBD_Size);    
		
		if(pOFBDHdr->OFBD_FS & OFBD_FS_OEM_CMD)
		{   
			//Check Type Code ID
			if(pOFBDExtHdr->TypeCodeID == OFBD_EXT_TC_OEM_CMD)
			{  
				if(OFBDOEMCMDHandle(pOFBDHdr) == EFI_SUCCESS)
				{
					//OEM CMD CHECKING Data Handled.
					*pOFBDDataHandled = 0xFF;      
					return;
				}
			} 
			//Error occured
			*pOFBDDataHandled = 0xFE;          
			return;
		}  
	}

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
