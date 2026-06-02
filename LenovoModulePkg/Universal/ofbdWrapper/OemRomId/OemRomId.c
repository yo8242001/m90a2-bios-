//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************
//*****************************************************************************

/** @file
  Oem Rom ID Check protocol is for Flash utility to send customer defined 
  specific ROM ID for BIOS to ID version checking uses. 

  BIOS should provide inserted ROM file's specific ROM ID location and then 
  check it, when ID is given by Flash Utility after OFBD_EXT_TBL_END.
  Moreover, Flash utility will have corresponding action, either stop flashing BIOS.
**/

//---------------------------------------------------------------------------
// Include Files
//---------------------------------------------------------------------------

#include <Efi.h>
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "OemRomId.h"
#include "../Ofbd.h"
//Lenovo_eModule_Files_Override Start
#include <Setup.h>
#include <LEMRomIDFFS.h>
#include <Library\OEMEMLib.h>
#include <Protocol\LEMRomLayoutProtocol.h>
#include <OfbdFuncInc.h>
#include <Protocol\SmmServiceProtocol.h>
#include <Library\ManufactureLib.h>
#include <Library\LEMComputraceLib.h>
#include <Library\LEMBoardIdsLib.h>


extern BOOLEAN OFBD_TC_CFG_A_Flag;
//Lenovo_eModule_Files_Override End

/**
   	Ofbd (Oem Rom Id Get handle)
	
	This function is used to request Afu to get the fixed address data of Rom file for BIOS to know.
	
	@param pOFBDHdr - Ofbd header.

  	@return EFI_STATUS
  	@retval EFI_SUCCESS Function executed successfully
*/ 

EFI_STATUS
OFBDORIGetHandle( 
    IN OUT OFBD_HDR *pOFBDHdr)
{
    EFI_STATUS Status = EFI_SUCCESS;
//Lenovo_eModule_Files_Override Start
    UINTN                       DataAddr = 0, DataSize = 0;
    UINT32                      BiosVersionOffset = 0;
//Lenovo_eModule_Files_Override End
    
#if OEM_ROM_ID_SAMPLE_TEST
//Lenovo_eModule_Files_Override Start
    UINT32 LenovoOemRomIdSize = sizeof(CONVERT_TO_STRING(OEM_ROM_ID)) - 1;
//Lenovo_eModule_Files_Override End
    
	OFBD_TC_53_ORI_STRUCT *ORIStructPtr;   
	ORIStructPtr = (OFBD_TC_53_ORI_STRUCT *)((UINT8 *)pOFBDHdr + sizeof(OFBD_HDR) + sizeof(OFBD_EXT_HDR)); 
	ORIStructPtr->dwRetSts = OFBD_TC_ORI_REQ + OFBD_TC_ORI_ROM;
	
//Lenovo_eModule_Files_Override--	ORIStructPtr->ddStartAddrLow = OEM_ROM_ID_Address;
//Lenovo_eModule_Files_Override Start

//Fixed FLASH_SIZE 32MB, AFU tool report file size does not match error START
//CastlePeakWS
//#if defined FLASH_SIZE && FLASH_SIZE == 0x2000000
//	ORIStructPtr->ddStartAddrLow = OEM_ROM_ID_Address;
//#else
	ORIStructPtr->ddStartAddrLow = FLASH_SIZE -1-(0xffffffff-OEM_ROM_ID_Address);
//#endif
//Fixed FLASH_SIZE 32MB, AFU tool report file size does not match error END

	Status = GetFFSDataAddress(gLEMRomIdFFSGuid, FV_MAIN_BASE, &DataAddr, &DataSize);
	LEM_DEBUG (( DEBUG_VERBOSE, "[OFBD][Oem Rom Id] GetFFSDataAddress Status = %r \n",Status));
    if(EFI_ERROR(Status)){
        LEM_ROM_LAYOUT_PROTOCOL     *gLemRomLayoutProtocol = NULL;
        UINTN                       MaxRomAreaNum,i;
        EFI_PHYSICAL_ADDRESS        Address;
        
        Status = pSmst->SmmLocateProtocol (&gSmmLemRomLayoutProtocolGuid, NULL, &gLemRomLayoutProtocol);
        if(EFI_ERROR(Status)) goto AmiRomLayout;
        
        Status = gLemRomLayoutProtocol->LemGetMaximumRomAreaNumber(&MaxRomAreaNum);
        if(EFI_ERROR(Status)) goto AmiRomLayout;
        
        for(i=0; i<MaxRomAreaNum; i++)
        {
            Status = gLemRomLayoutProtocol->LemGetRomAreaAddressByIndex(i, &Address);
            if(EFI_ERROR(Status)) continue;
            
            Status = GetFFSDataAddress(gLEMRomIdFFSGuid, (UINTN)Address, &DataAddr, &DataSize);
            if(!EFI_ERROR(Status)) break;
        }
        
        if(i == MaxRomAreaNum)
        {
            goto AmiRomLayout;
        }
        
        Status = gLemRomLayoutProtocol->LemGetEntryOffsetByRomAreaAddress(Address, &BiosVersionOffset);
        if(!EFI_ERROR(Status))
        {
            ORIStructPtr->ddStartAddrLow = (UINT32)DataAddr - (UINT32)Address + (UINT32)BiosVersionOffset;
            LEM_DEBUG (( DEBUG_VERBOSE, "OemRomId OFBDORIGetHandle ddStartAddrLow = %x\n",ORIStructPtr->ddStartAddrLow));
        }
    }
    
AmiRomLayout:
	ORIStructPtr->ddSize = LenovoOemRomIdSize;
//Lenovo_eModule_Files_Override End
//Lenovo_eModule_Files_Override--	ORIStructPtr->ddSize = OEM_ROM_ID_SIZE;
#endif

    return(Status);
}

//Lenovo_eModule_Files_Override Start
#if defined LEMSecureFlash_SUPPORT && LEMSecureFlash_SUPPORT==1
BOOLEAN
CheckRollBackSupport(
)
{
    EFI_STATUS      Status;
    EFI_GUID        gSetupGuid = SETUP_GUID;
    SETUP_DATA      gSetupData;
    UINTN           mSetupDataSize;
    
    mSetupDataSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable ( L"Setup",
                    &gSetupGuid,
                    NULL,
                    &mSetupDataSize,
                    &gSetupData);
    
    if(EFI_ERROR(Status))
    {
        LEM_DEBUG (( DEBUG_VERBOSE, " EFI_ERROR  Status ------\n"));
        return	TRUE; //enable downgrade
    }
    
    return (gSetupData.SecureRollBackPrevention ? FALSE : TRUE);
}
#endif
//Lenovo_eModule_Files_Override End

/**
   	Ofbd (Oem Rom Id Check handle)
		
	This function is used to check the data get from Afu.
	
	@param pOFBDHdr - Ofbd header.

  	@return EFI_STATUS
  	@retval EFI_SUCCESS Function executed successfully
*/ 
EFI_STATUS
OFBDORICheckHandle(
    IN OUT OFBD_HDR *pOFBDHdr)
{
    EFI_STATUS Status = EFI_SUCCESS;

#if OEM_ROM_ID_SAMPLE_TEST
	UINT8 *pOFBDTblEnd;
    char *DisOemStrOK = "Sample Message: OEM ROM ID Check OK";
//Lenovo_eModule_Files_Override--    char *DisOemStrFail = "Sample Message: OEM ROM ID Check Fail";
//Lenovo_eModule_Files_Override Start
    char        *DisOemStrFail = "Error Message: BIOS ROM file is older than BIOS ROM image or project ID unmatch";//EIP147396 20131225 Ken+
    CHAR8       *ProjectVer = CONVERT_TO_STRING(OEM_ROM_ID_MAJOR);
    
#if defined LEM_COMPUTRACE_API_SUPPORT && LEM_COMPUTRACE_API_SUPPORT
    CHAR8       *cPerdiscptControlVer = CONVERT_TO_STRING(PERDISCPT_CONTROL_VERSION);
    UINT16       wPerdiscptControlVer = 0;
#endif
#if defined LEMSecureFlash_SUPPORT && LEMSecureFlash_SUPPORT==1
    CHAR8       *LenovoVer = CONVERT_TO_STRING(Lenovo_VERSION);
#else
    CHAR8       *LenovoVer = CONVERT_TO_STRING(OEM_ROM_ID_SUB);
#endif
    UINT8       ProjectVerSize = sizeof(CONVERT_TO_STRING(OEM_ROM_ID_MAJOR)) - 1;
    
#if defined LEMSecureFlash_SUPPORT && LEMSecureFlash_SUPPORT==1
    UINT16      LenovoVersion = 0;
    UINT16      LenovoVersion1 = 0;
    UINT8       Temp = 0;
#endif
//Lenovo_eModule_Files_Override End
//Lenovo_eModule_Files_Override--    UINT32 OIDLengthMajMin = 0x0c; // hard coded 
    
	pOFBDTblEnd = (UINT8 *)((UINT8 *)pOFBDHdr + gOFBD_Size);
    
	LEM_DEBUG (( DEBUG_VERBOSE, "[OFBD][Oem Rom Id] OFBDORICheckHandle \n"));
	
//Lenovo_eModule_Files_Override--	if(*(UINT32 *)(pOFBDTblEnd + OIDLengthMajMin) >= OEM_ROM_ID_SUB)
    if(MemCmp(pOFBDTblEnd, ProjectVer, ProjectVerSize))  //Lenovo_eModule_Files_Override++
    {
//Lenovo_eModule_Files_Override--		pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
        pOFBDHdr->OFBD_RS |= OFBD_RS_ERR_OUT + OFBD_RS_DIS_OEMSTR;  //Lenovo_eModule_Files_Override++
		//pOFBDHdr->OFBD_RS |= 0;	//comparison passed and do nothing
//Lenovo_eModule_Files_Override--		Strcpy((char *)pOFBDTblEnd, DisOemStrOK);
        Strcpy((char *)pOFBDTblEnd, DisOemStrFail);  //Lenovo_eModule_Files_Override++
	}
	else
	{
//Lenovo_eModule_Files_Override Start
#if defined LEMSecureFlash_SUPPORT && LEMSecureFlash_SUPPORT==1
        if(OFBD_TC_CFG_A_Flag){
            OFBD_TC_CFG_A_Flag = FALSE;
            pOFBDHdr->OFBD_RS |= 0;
            return EFI_SUCCESS;
        }
        
        if(!CheckMfgDone())
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] MFGDone not set, Allow rollback flash BIOS \n"));
            goto Exit;
        }
        
        //
        //for bidde downgrade the bios version
        //
        LenovoVersion = (UINT16)*LenovoVer;
        
        LenovoVersion <<= 8;
        Temp = (UINT8)*(LenovoVer+1);
        LenovoVersion += (UINT16)Temp;
        
#if defined LEM_COMPUTRACE_API_SUPPORT && LEM_COMPUTRACE_API_SUPPORT
        wPerdiscptControlVer = (UINT16)*cPerdiscptControlVer;
        wPerdiscptControlVer <<= 8;
        Temp = (UINT8)*(cPerdiscptControlVer+1);
        wPerdiscptControlVer += (UINT16)Temp;
#endif
        
        LenovoVersion1 = (UINT16)*(pOFBDTblEnd+ProjectVerSize);
        
        LenovoVersion1 <<= 8;
        Temp = (UINT8)*(pOFBDTblEnd+ProjectVerSize+1);
        LenovoVersion1 += (UINT16)Temp;

        //LenovoVersion is the version of board
        //LenovoVersion1 is the version of flashed .cap 
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] Current BIOS Ver %x, Target BIOS Ver %x \n",
                                              LenovoVersion, LenovoVersion1));
#if defined LEM_COMPUTRACE_API_SUPPORT && LEM_COMPUTRACE_API_SUPPORT
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] Control Ver %x \n",
                                              wPerdiscptControlVer));
#endif
        
        //Lenovo BIOS Setup Layout Multi-Language V3.3_20190805.xlsx
        //Security\Secure Roll Back Prevention
        //Help Message
        //  Flash BIOS to a previous  or current version is not allowed.
        if(LenovoVersion >= LenovoVersion1)
        {
//Lenovo_eModule_Files_Override End
            //
            //check if the roll back enable
            //
            if(!CheckRollBackSupport())	
            {
                LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] setup item rollback prevention, Block rollback flash BIOS band error \n"));
                goto Error;
            }
            
#if defined LEM_COMPUTRACE_API_SUPPORT && LEM_COMPUTRACE_API_SUPPORT
            //PRC BRD ID Or Computrace module not exist
            if(!(
                IsLenovoPrcBoardId()
                || GetPerDisCptInRom()
                )
              )
            {
                LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] PRC BRD ID Or Computrace module not exist, Allow rollback flash BIOS \n"));
                goto Exit;
            }
            
            //LenovoVersion is the version of board - Current BIOS Ver
            //LenovoVersion1 is the version of flashed .cap - Target BIOS Ver
            if(!((LenovoVersion >= wPerdiscptControlVer) &&
                 (LenovoVersion1 < wPerdiscptControlVer)
                 )
            )
            {
                LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] Allow rollback flash BIOS \n"));
                goto Exit;
            }
            else
            {
                LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] Block rollback flash BIOS band error \n"));
                goto Error;
            }
#endif
        }
#endif
Exit:
        pOFBDHdr->OFBD_RS |= 0;	//comparison passed and do nothing
        return  EFI_SUCCESS;
        
//can not update to previous version
Error:
        pOFBDHdr->OFBD_RS |= OFBD_RS_ERR_OUT + OFBD_RS_DIS_OEMSTR;
        //pOFBDHdr->OFBD_RS |= 0;   //comparison failed and do nothing
        Strcpy((char *)pOFBDTblEnd, DisOemStrFail);
        return  EFI_SUCCESS;
//Lenovo_eModule_Files_Override Start
        pOFBDHdr->OFBD_RS |= 0;	//comparison passed and do nothing
    }
#endif
//Lenovo_eModule_Files_Override End

    return(Status);
}

/**
   	This function is Ofbd Oem Rom Id Check function entry point

	@param Buffer - Ofbd header.
  	@param pOFBDDataHandled - handle value returns
  	
	@retval	0xFF means Function executed successfully
	@retval	0xFE means Function error occured
*/ 

VOID OEMROMIDEntry (
    IN VOID             *Buffer,
    IN OUT UINT8        *pOFBDDataHandled )
{
    OFBD_HDR *pOFBDHdr;
    OFBD_EXT_HDR *pOFBDExtHdr; 
    VOID *pOFBDTblEnd;
    OFBD_TC_53_ORI_STRUCT *ORIStructPtr;    

//Lenovo_eModule_Files_Override--    if(*pOFBDDataHandled == 0)
    if(1)//in case CRB use OFBD_FS_ORI too    //Lenovo_eModule_Files_Override++
    {
        pOFBDHdr = (OFBD_HDR *)Buffer;
        pOFBDExtHdr = (OFBD_EXT_HDR *)((UINT8 *)Buffer + sizeof(OFBD_HDR));
        ORIStructPtr = (OFBD_TC_53_ORI_STRUCT *)((UINT8 *)pOFBDExtHdr + sizeof(OFBD_EXT_HDR)); 
        pOFBDTblEnd = (VOID *)((UINT8 *)Buffer + gOFBD_Size);    

        //LEM_DEBUG (( DEBUG_VERBOSE, "pOFBDHdr address is:%x ------\n",pOFBDHdr));
        //LEM_DEBUG (( DEBUG_VERBOSE, "pOFBDTblEnd address is:%x ------\n",*(UINT64 *)((UINT8 *)pOFBDTblEnd -sizeof(OFBD_END))));
        
        if(pOFBDHdr->OFBD_FS & OFBD_FS_ORI)
        {   
            //Check Type Code ID
            if(pOFBDExtHdr->TypeCodeID == OFBD_EXT_TC_ORI)
            {  
                //IoWrite32(0x300, *(UINT32 *)((UINT8 *)pOFBDTblEnd -4)); //debug
				if(ORIStructPtr->dwGetCkSts == OFBD_TC_ORI_GET)
				{
					if(OFBDORIGetHandle(pOFBDHdr) == EFI_SUCCESS)
					{
						//OEM ROM ID Data Handled.
                    	*pOFBDDataHandled = 0xFF;      
                    	return;
                	}
				}
				else if(ORIStructPtr->dwGetCkSts == OFBD_TC_ORI_CHECK)
				{
					if(OFBDORICheckHandle(pOFBDHdr) == EFI_SUCCESS)
					{
						//OEM ROM ID Data Handled.
                    	*pOFBDDataHandled = 0xFF;      
                    	return;
                	}
				}
                /*//Not OEM ROM ID Data.
                *pOFBDDataHandled = 0;          
                return;*/
            } 
            //else
           //{
                 //Error occured
                *pOFBDDataHandled = 0xFE;          
                return;
            //}
        }  
    }

    return;
}

//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************
//*****************************************************************************
