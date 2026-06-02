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
OemOaHandle.c

This function is used for OEM can receive the OA data, and then decide what to do.

*/

//---------------------------------------------------------------------------
// Include Files
//---------------------------------------------------------------------------

#include <Efi.h>
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "OemOaHandle.h"
#include "../Ofbd.h"
//Lenovo_eModule_Files_Override Start
#include <OfbdFuncInc.h>
#include <Protocol\RomHoleReplacementProtocol.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <OA2RomHoleData.h>
#include <LogoRomHoleData.h>
#include <Protocol\SmramRomHoleK0Protocol.h>
#include <Library\SHA1Lib.h>
#include <GenericVar.h>
#include <Library\OEMEMLib.h>
//Lenovo_eModule_Files_Override End

//#define CONVERT_TO_STRING(a) #a
#define STR(a) CONVERT_TO_STRING(a)
//UINT8 *OemOADataBuffer = NULL;
//UINT8 OemOADataSize = 0;

//Lenovo_eModule_Files_Override Start
#if OEMCMD_WRAPPER_SUPPORT
extern UINT32   LEM_OEM_CMD_TYPE;
#else
UINT32   LEM_OEM_CMD_TYPE = RomHoleReplaceMentInvalid;
#endif

SMRAM_ROMHOLE_K0_BUFFER   *Smram_RomHole_K0_Buffer = NULL;

#define EFI_DEFAULT_BMP_LOGO_GUID \
  {0x7BB28B99,0x61BB,0x11d5,0x9A,0x5D,0x00,0x90,0x27,0x3F,0xC1,0x4D}

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:   CalculateChangeLogoChecksum
    Description: This routine will return the checksum of change logo ffs
    
    @param[in] 
    
    @retval   UINT8

**/
UINT8
CalculateChangeLogoChecksum(
)
{
    EFI_STATUS  Status;
    UINT8   CLogoCheckSum=0;
    EFI_GUID    ChangelogoGuid=EFI_DEFAULT_BMP_LOGO_GUID;
    UINTN   FFSADD=0,FFSSIZE=0;
        
    Status=GetFFSDataAddress(ChangelogoGuid,FV_MAIN_BASE,&FFSADD,&FFSSIZE);
    if(EFI_ERROR(Status)) return CLogoCheckSum;
    
    FFSADD -= sizeof(EFI_FFS_FILE_HEADER);
        
    CLogoCheckSum=~((EFI_FFS_FILE_HEADER*)FFSADD)->IntegrityCheck.Checksum.File;
    return  CLogoCheckSum;
}
 
/**
    Procedure:   IsMarkerAllZero
    Description: Check if the current value all is zero.
    
    @param[in]LE_SLP20_ROMHOLE_DATA * RomHoleData_K0
    
    @retval   Boolean

**/
BOOLEAN
IsMarkerAllZero(
    IN LE_SLP20_ROMHOLE_DATA * RomHoleData_K0
)
{
    WINDOWS_MARKER_STRUCTURE    MarkFileTemp;
    UINT8                       NumTemp[8] = {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF};
    BOOLEAN                     AllisZero = FALSE;
    UINT32                      ii;

    //if all zero data file in rom hole, we can update marker file once even if we set SysManuSettingWord.MFGDone flag
     MemCpy((UINT8*)&MarkFileTemp,(UINT8*)RomHoleData_K0,sizeof(WINDOWS_MARKER_STRUCTURE));
     MemCpy((UINT8*)NumTemp,(UINT8*)RomHoleData_K0->Random_Number,8);
     
     if (NumTemp[0] != 0xFF) {
        Sha1Decodefile(NumTemp,(UINT8*)&MarkFileTemp, sizeof(WINDOWS_MARKER_STRUCTURE));
        for(ii=0; ii<sizeof(WINDOWS_MARKER_STRUCTURE); ii++) {
                if(((UINT8*)&MarkFileTemp)[ii] != 0) break;
        }
        if(ii == sizeof(WINDOWS_MARKER_STRUCTURE)) AllisZero = TRUE;
    }
    
    return  AllisZero;
}
 
/**
    Procedure:   FindSmramRomholeK0Buffer
    Description: This function will locate the smm k0 buffer.
    
    @param[in] 
    
    @retval EFI_STATUS

**/
EFI_STATUS
FindSmramRomholeK0Buffer()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    if(Smram_RomHole_K0_Buffer != NULL) return  Status;;
        
    Status = pSmst->SmmLocateProtocol( \
                        &gSmramRomHoleK0ProtocolGuid, NULL, &Smram_RomHole_K0_Buffer);
    
    return  Status;
}
 
/**
    Procedure:   ClearOA2OA3EncodeFlag
    Description:  
    
    @param[in] 
    
    @retval EFI_STATUS

**/
EFI_STATUS
ClearOA2OA3EncodeFlag()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    if(Smram_RomHole_K0_Buffer != NULL){ 
        Status = pSmst->SmmLocateProtocol(&gSmramRomHoleK0ProtocolGuid, NULL, &Smram_RomHole_K0_Buffer);
        if(EFI_ERROR(Status)) return Status;
    }                        
    LEM_DEBUG (( DEBUG_VERBOSE, "[LenovoSmiFlash]LibBeforeDisableFlashWrite\n"));
    
    Smram_RomHole_K0_Buffer->EncodeFlag = 0;
    Smram_RomHole_K0_Buffer->OA3Flag = 0;
   
    return  EFI_SUCCESS;
}
 
/**
    Procedure:   OFBDOemOADataHandle
    Description:  OFBD Oem OA Data Handle
    
    @param[in][out] OFBD_HDR *pOFBDHdr,
    @param[in] ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplaceProtocol,
    @param[in] UINT8 *DataPtr ,
    @param[in] UINT32 *LEM_OEM_CMD_TYPE
    
    @retval EFI_STATUS

**/
EFI_STATUS
CheckOA2OA3Access(IN OUT OFBD_HDR *pOFBDHdr,
		    IN ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplaceProtocol,
		    IN UINT8 *DataPtr ,
		    IN UINT32 *LEM_OEM_CMD_TYPE)
{
    //call ResetOAX.efi first can bypass the forbidden
    
    char *DisCommandOA2 = "Error Message: MFG DONE has been set and /OA2 is forbidden!!!";
    char *DisCommandOA3 = "Error Message: MFG DONE  has been set and /OA3 is forbidden!!!";
    char *OAUpdateError = "Error Message: MFG DONE has been set and OA Update is forbidden!!!";
    SYSTEM_MANUFACTURER_SETTING     SysManuSettingAddr;
    VOID                            *RomHoleReplaceBuff = NULL;
    UINTN                           RomHoleReplaceSize = 0;
    UINT8                           *pOFBDTblEnd;
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    pOFBDTblEnd = (UINT8 *)((UINT8 *)pOFBDHdr + (pOFBDHdr->OFBD_Size));
    
    Status = gRomHoleReplaceProtocol->GetSysManuSetting(&SysManuSettingAddr);
    
    if(*LEM_OEM_CMD_TYPE == RomHoleReplaceMentReset || *LEM_OEM_CMD_TYPE == RomHoleReplaceMentResetLogo){
        if(SysManuSettingAddr.MFGDone){                       
            pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
            Strcpy((char *)pOFBDTblEnd, OAUpdateError);
            return EFI_DEVICE_ERROR; 
        }
    }
    
    if(*LEM_OEM_CMD_TYPE == RomHoleReplaceMentOA2 || *LEM_OEM_CMD_TYPE == RomHoleReplaceMentOA3){
        Status = FindSmramRomholeK0Buffer();
	    if(EFI_ERROR(Status)){
	        pOFBDHdr->OFBD_RS |=  OFBD_RS_DIS_OEMSTR;
	        Strcpy((char *)pOFBDTblEnd, OAUpdateError);                   
            return EFI_DEVICE_ERROR;
	    }
        if(Smram_RomHole_K0_Buffer->EncodeFlag != 1 && Smram_RomHole_K0_Buffer->OA3Flag != 1){
            pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
	    Strcpy((char *)pOFBDTblEnd, OAUpdateError);
	    return  EFI_DEVICE_ERROR;
        }
    }
    
    if(*LEM_OEM_CMD_TYPE == RomHoleReplaceMentOA2){
        if(Smram_RomHole_K0_Buffer->EncodeFlag != 1){
            pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
            Strcpy((char *)pOFBDTblEnd, OAUpdateError);
            return  EFI_DEVICE_ERROR;
        }
        
        Status = gRomHoleReplaceProtocol->GetRomHoleReplacement(RomHoleReplaceMentOA2, &RomHoleReplaceSize, &RomHoleReplaceBuff);
        MemCpy((UINT8 *)(&((LE_SLP20_ROMHOLE_DATA*)RomHoleReplaceBuff)->WinMarker), DataPtr, sizeof(WINDOWS_MARKER_STRUCTURE));
        
        if(SysManuSettingAddr.MFGDone){
            if( (Smram_RomHole_K0_Buffer->SLP20MarkerFlag != 1) && (IsMarkerAllZero(RomHoleReplaceBuff)!=TRUE) ) { 
                pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
                Strcpy((char *)pOFBDTblEnd, DisCommandOA2);
                
                if(RomHoleReplaceBuff)
                {
                    pSmst->SmmFreePool(RomHoleReplaceBuff);
                }
                return  EFI_DEVICE_ERROR;
            }
        }
        
        if(RomHoleReplaceBuff)
        {
            pSmst->SmmFreePool(RomHoleReplaceBuff);
        }
    }
    if(*LEM_OEM_CMD_TYPE == RomHoleReplaceMentOA3){
        if(Smram_RomHole_K0_Buffer->OA3Flag != 1){
            pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
	    Strcpy((char *)pOFBDTblEnd, OAUpdateError);
	    return  EFI_DEVICE_ERROR;
        }
        if(SysManuSettingAddr.MFGDone){                       
            if( Smram_RomHole_K0_Buffer->OA3BackDoorFlag != 1 ) {
                pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
	        Strcpy((char *)pOFBDTblEnd, DisCommandOA3);
                return EFI_DEVICE_ERROR; 
            }
        }
    }
    
    if(*LEM_OEM_CMD_TYPE == RomHoleReplaceMentOA2 || *LEM_OEM_CMD_TYPE == RomHoleReplaceMentOA3){
        Status = ClearOA2OA3EncodeFlag();
    }
    
    return  Status; 
    
}
 
/**
    Procedure:   ClearRomHoleData
    Description:  Clear Rom Hole Varibale
    
    @param[in]ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplaceProtocol
    
    @retval EFI_STATUS

**/
EFI_STATUS
ClearRomHoleData( IN ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplaceProtocol){
    EFI_STATUS Status = EFI_SUCCESS;
    
    Status = gRomHoleReplaceProtocol->ResetRomHoleReplacement(RomHoleReplaceMentOA2);
    if(EFI_ERROR(Status)) return Status;
    
    Status = gRomHoleReplaceProtocol->ResetRomHoleReplacement(RomHoleReplaceMentOA3);    
    if(EFI_ERROR(Status)) return Status;
    
    Status = gRomHoleReplaceProtocol->ResetRomHoleReplacement(RomHoleReplaceMentLogo);
    if(EFI_ERROR(Status)) return Status;
    
    return EFI_SUCCESS;
}
//Lenovo_eModule_Files_Override End
    
/**
   	Ofbd (Oem OA Data handle)
	
	This function is used for BIOS can to check or modify the OA 3 binary data, 
	before Afu to flash it.
	
	@param pOFBDHdr - Ofbd header.

  	@return EFI_STATUS
  	@retval EFI_SUCCESS Function executed successfully
*/ 

EFI_STATUS
OFBDOemOADataHandle( 
    IN OUT OFBD_HDR *pOFBDHdr)
{
    EFI_STATUS Status = EFI_SUCCESS;

#if OEM_OA_DATA_HANDLE_SAMPLE_TEST

//Lenovo_eModule_Files_Override--    char *TestOemOAStr = " [DBG] OA function is called !!";
    
    UINT8 *pOFBDTblEnd;
    OFBD_TC_5A_OA_HANDLE_STRUCT *OAStructPtr;
//Lenovo_eModule_Files_Override Start
    char *TestOemOAStr = "INVALID BIN FILE !!!";
    char *UpdateRomholeDone = "Updating RomHole Block ...... done";
    UINT8 *DataPtr = NULL;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplaceProtocol = NULL;
    VOID                        *RomHoleReplaceBuff = NULL;
    UINTN                       RomHoleReplaceSize = 0,iii = 0;
    LE_SLP20_ROMHOLE_DATA       *Slp2RomholeData = NULL;
    UINT32                      RomHoleReplaceFlag = 0;
    LEM_POST_FLAG_PROTOCOL      *SmmPostFlagProtocol = NULL;
    UINT8                       LogoCheckSum=0;
//Lenovo_eModule_Files_Override End
    
    pOFBDTblEnd = (UINT8 *)((UINT8 *)pOFBDHdr + gOFBD_Size);
    OAStructPtr = (OFBD_TC_5A_OA_HANDLE_STRUCT *)((UINT8 *)pOFBDHdr + sizeof(OFBD_HDR) + sizeof(OFBD_EXT_HDR)); 
    DataPtr = (UINT8*)OAStructPtr->ddOADataBuffer;    //Lenovo_eModule_Files_Override
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[OFBD][Oem Oa Data] OFBDOemOADataHandle \n"));
    
#if defined LEM_DEBUG_ENABLE && LEM_DEBUG_ENABLE == 1
    {
        UINT16  bTemp8 = 0;
        
        LEM_DEBUG (( DEBUG_VERBOSE, "  OFBD_TC_5A_OA_HANDLE_STRUCT dwOADataSize = %x \n",OAStructPtr->dwOADataSize));
        LEM_DEBUG (( DEBUG_VERBOSE, "  OFBD_TC_5A_OA_HANDLE_STRUCT ddOADataBuffer \n"));
        for(bTemp8 = 0; bTemp8 < ((OAStructPtr->dwOADataSize < 0x40) ? OAStructPtr->dwOADataSize : 0x40 ); bTemp8++)
        {
            if(bTemp8 && (bTemp8%16 == 0)) LEM_DEBUG (( DEBUG_VERBOSE, "  \n"));
            LEM_DEBUG (( DEBUG_VERBOSE, "%02x ",DataPtr[bTemp8]));
        }
        LEM_DEBUG (( DEBUG_VERBOSE, "  \n"));
    }
#endif
    
    //
    // Please add your code here +>>>
    //
//Lenovo_eModule_Files_Override--  Start
/*
    if (OAStructPtr->dbOASts == OFBD_TC_OA_UPDATE_NOTIFY)
    {
        //
        //  Please set the dwRetSts for utility to know the process is success or fail
        //
            
        //
        //  Case 1: OA Data is invalid
        //
        
        //      OAStructPtr->dwRetSts = OFBD_RS_OA_DATA_IS_INVALID;
        

        //
        //  Case 2: OA Data has been modified, tell the utility use the new data to update
        //
        
        //      OAStructPtr->dwRetSts = OFBD_RS_OA_DATA_IS_MODIFIED;
        
        
        //
        //  Case 3: BIOS has updated the OA, so tell the utility doesn't to update
        //
        
        //      OAStructPtr->dwRetSts = OFBD_RS_OA_UPDATE_SKIPPED;
        
        
        //
        //  Case 4: BIOS doesn't allow the OA update, tell the utility stop the flash procedure
        //
        
        //      OAStructPtr->dwRetSts = OFBD_RS_OA_UPDATE_DECLINED;
                
        
        //
        //  Case X: OEM want to use their error code definition for /A update command status
        //
        
        
        //      Step 1: Set Bit 15 to 1
        //
        //      OAStructPtr->dwRetSts = OFBD_RS_OA_USE_OEM_ERROR_ID;
        //
        //      Step 2: Use dbErrorID field for utility return OEM specific error code
        //
        //      OAStructPtr->dbErrorID = 0~255;
        
        
        //   
        //  Tell the utility to show the OEM message, if needed. +>>>
        //
        pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
        Strcpy((char *)pOFBDTblEnd, TestOemOAStr);
        //
        // <<<+
        //
    
    }
*/
//Lenovo_eModule_Files_Override--  End
    
//Lenovo_eModule_Files_Override Start
    pOFBDHdr->OFBD_RS = OFBD_RS_SUPPORT;
    
    Status = pSmst->SmmLocateProtocol(&gRomHoleReplacementSmmProtocolGuid, NULL, &gRomHoleReplaceProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , "[OFBD] Locate RomHoleReplace = %r \n",Status));
    if(EFI_ERROR(Status)) gRomHoleReplaceProtocol = NULL;
    
    Status = pSmst->SmmLocateProtocol(&gEfiLEMPostFlagSmmProtocolGuid, NULL, &SmmPostFlagProtocol);
    if(EFI_ERROR(Status)) SmmPostFlagProtocol = NULL;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[OFBD] OFBDOemOADataHandle LEM_OEM_CMD_TYPE = %x \n",LEM_OEM_CMD_TYPE));
    
    if(gRomHoleReplaceProtocol && LEM_OEM_CMD_TYPE != RomHoleReplaceMentInvalid)
    {
        switch(LEM_OEM_CMD_TYPE){
            case RomHoleReplaceMentOA2:
            case RomHoleReplaceMentOA2Backup:
            case RomHoleReplaceMentOA3:
            case RomHoleReplaceMentLogo:
                Status = gRomHoleReplaceProtocol->GetRomHoleReplacement(LEM_OEM_CMD_TYPE, &RomHoleReplaceSize, &RomHoleReplaceBuff);
                break;
                
            case RomHoleReplaceMentLogoCN:
                Status = gRomHoleReplaceProtocol->GetRomHoleReplacement(RomHoleReplaceMentLogo, &RomHoleReplaceSize, &RomHoleReplaceBuff);
                break;
        }
        
        Status = CheckOA2OA3Access(pOFBDHdr,gRomHoleReplaceProtocol,DataPtr,&LEM_OEM_CMD_TYPE);
        LEM_DEBUG (( DEBUG_VERBOSE , "[OFBD] GetRomHoleReplacement = %r,RomHoleReplaceSize = %x \n",Status,RomHoleReplaceSize));
        if(!EFI_ERROR(Status))
        {
            switch(LEM_OEM_CMD_TYPE){
                case RomHoleReplaceMentOA2:
                    if(OAStructPtr->dwOADataSize != sizeof(WINDOWS_MARKER_STRUCTURE))
                        Status = EFI_INVALID_PARAMETER;
                    else{
                        MemCpy((UINT8 *)(&((LE_SLP20_ROMHOLE_DATA*)RomHoleReplaceBuff)->WinMarker), DataPtr, OAStructPtr->dwOADataSize);
                    }
                    break;
                
                case RomHoleReplaceMentOA3:
                    if(OAStructPtr->dwOADataSize != RomHoleReplaceSize)
                        Status = EFI_INVALID_PARAMETER;
                    else{
                        MemCpy((UINT8 *)RomHoleReplaceBuff, DataPtr, OAStructPtr->dwOADataSize);
                    }
                    break;
                
                case RomHoleReplaceMentLogo:
                case RomHoleReplaceMentLogoCN:
                    if(OAStructPtr->dwOADataSize > RomHoleReplaceSize)
                        Status = EFI_INVALID_PARAMETER;
                    else{
                        MemCpy((UINT8 *)RomHoleReplaceBuff, DataPtr, OAStructPtr->dwOADataSize);
                    }
                    
//                   if(LEM_OEM_CMD_TYPE == RomHoleReplaceMentLogoCN)
//                        ((OEM_LOGO_ROMHOLE_STRUCTURE*)RomHoleReplaceBuff)->OemLogoRomHoleCheckSum.LogoType = 1;
//                   else
//                        ((OEM_LOGO_ROMHOLE_STRUCTURE*)RomHoleReplaceBuff)->OemLogoRomHoleCheckSum.LogoType = 0xFF;
                    break;
                
                case RomHoleReplaceMentReset:
                    Status = ClearRomHoleData(gRomHoleReplaceProtocol);               
                    break;
                
                case RomHoleReplaceMentResetLogo:
                    Status = gRomHoleReplaceProtocol->ResetRomHoleReplacement(RomHoleReplaceMentLogo);
                    break;
            }
            
            LEM_DEBUG (( DEBUG_VERBOSE , "[OFBD] before SetRomHoleReplacement = %r \n",Status));
            if(EFI_ERROR(Status))
            {
                pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
                Strcpy((char *)pOFBDTblEnd, TestOemOAStr);
                
                OAStructPtr->dwRetSts = OFBD_RS_OA_USE_OEM_ERROR_ID;
                OAStructPtr->dbErrorID = 0xD0 ; // Error: OA key data is invalid.
                
                if(RomHoleReplaceBuff)
                {
                    pSmst->SmmFreePool(RomHoleReplaceBuff);
                }
                
                return EFI_SUCCESS;
            }
            
            if(LEM_OEM_CMD_TYPE == RomHoleReplaceMentOA2)
            {
                Slp2RomholeData = (LE_SLP20_ROMHOLE_DATA *)RomHoleReplaceBuff;
                
                //encode here, and will decode when install SLIC table
                if(Slp2RomholeData->Random_Number[0] != 0xff)
                    Sha1Decodefile(Slp2RomholeData->Random_Number, (UINT8 *)(&Slp2RomholeData->WinMarker), sizeof(WINDOWS_MARKER_STRUCTURE));
            }
            
            if(LEM_OEM_CMD_TYPE == RomHoleReplaceMentLogo || LEM_OEM_CMD_TYPE == RomHoleReplaceMentLogoCN){
                LogoCheckSum = CalculateChangeLogoChecksum();
                ((OEM_LOGO_ROMHOLE_STRUCTURE*)RomHoleReplaceBuff)->OemLogoRomHoleCheckSum.CCheckSum = LogoCheckSum;
            }
            
            //for(iii=0;iii<RomHoleReplaceSize;iii++){
            //    if(iii!=0 &&iii%16 == 0)LEM_DEBUG (( DEBUG_VERBOSE , "\n"));
            //    LEM_DEBUG (( DEBUG_VERBOSE , "%02x ",((UINT8 *)RomHoleReplaceBuff)[iii]));
            //}
            
            switch(LEM_OEM_CMD_TYPE){
                case RomHoleReplaceMentOA2:
                case RomHoleReplaceMentOA2Backup:
                case RomHoleReplaceMentOA3:
                case RomHoleReplaceMentLogo:
                    Status = gRomHoleReplaceProtocol->SetRomHoleReplacement(LEM_OEM_CMD_TYPE, RomHoleReplaceSize, RomHoleReplaceBuff);
                    break;
                    
                case RomHoleReplaceMentLogoCN:
                    Status = gRomHoleReplaceProtocol->SetRomHoleReplacement(RomHoleReplaceMentLogo, RomHoleReplaceSize, RomHoleReplaceBuff);
                    break;
            }
            if(SmmPostFlagProtocol){
                POST_FLAG_READ_MARCO(SmmPostFlagProtocol, RomHoleReplaceFlag, sizeof(UINT32), &RomHoleReplaceFlag);
                
                RomHoleReplaceFlag |= LEM_OEM_CMD_TYPE;
                if(RomHoleReplaceMentReset == LEM_OEM_CMD_TYPE){
                    RomHoleReplaceFlag = RomHoleReplaceFlag|RomHoleReplaceMentOA2|RomHoleReplaceMentOA3|RomHoleReplaceMentLogo;
                }
                if(RomHoleReplaceMentResetLogo == LEM_OEM_CMD_TYPE){
                    RomHoleReplaceFlag = RomHoleReplaceFlag|RomHoleReplaceMentLogo;
                }
                if(RomHoleReplaceMentLogoCN == LEM_OEM_CMD_TYPE){
                    RomHoleReplaceFlag = RomHoleReplaceFlag|RomHoleReplaceMentLogo; 
                }
                
                POST_FLAG_WRITE_MARCO(SmmPostFlagProtocol, RomHoleReplaceFlag, sizeof(UINT32), &RomHoleReplaceFlag);
            }
            LEM_DEBUG (( DEBUG_VERBOSE , "[OFBD] SetRomHoleReplacement = %r \n",Status));
            
            if(LEM_OEM_CMD_TYPE == RomHoleReplaceMentLogo || LEM_OEM_CMD_TYPE == RomHoleReplaceMentLogoCN){
                UINT8  RomHoleFlag = 0x55;
                UINTN   DataSize = sizeof(UINT8);
                
                if(!EFI_ERROR(Status))RomHoleFlag = 0xaa;
                
                Status = pRS->SetVariable(LogoUpdateSuccessfullyVarName,
                                      &gLenovoGlobalVariableGuid,
                                      VARATTRIBUTES_NV_BS_RS,
                                      DataSize,
                                      &RomHoleFlag
                                    );
            }
        }
    }
    
    if(LEM_OEM_CMD_TYPE == RomHoleReplaceMentInvalid)
        OAStructPtr->dwRetSts = OFBD_RS_OA_DATA_IS_MODIFIED;
    else
        OAStructPtr->dwRetSts = OFBD_RS_OA_UPDATE_DECLINED;
    
    switch(LEM_OEM_CMD_TYPE){
        case RomHoleReplaceMentOA2:
        case RomHoleReplaceMentOA3:
        case RomHoleReplaceMentLogo:
        case RomHoleReplaceMentLogoCN:
        case RomHoleReplaceMentReset:
        case RomHoleReplaceMentResetLogo:
            if((pOFBDHdr->OFBD_RS & OFBD_RS_DIS_OEMSTR) != OFBD_RS_DIS_OEMSTR){   //Already OEMSTR exist
                Strcpy((char *)pOFBDTblEnd, UpdateRomholeDone);
                pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;
            }
            break;
            
        default:
            break;
    }
    
    OAStructPtr->dwRetSts = OFBD_RS_OA_USE_OEM_ERROR_ID;
    OAStructPtr->dbErrorID = 0;
    pOFBDHdr->OFBD_RS |= OFBD_RS_SUPPORT;
//Lenovo_eModule_Files_Override End
    
    //
    // Please add your code here <<<+
    //
    
#endif  // #ifdef OEM_OA_DATA_HANDLE_SAMPLE_TEST
    
    if(RomHoleReplaceBuff)
    {
        pSmst->SmmFreePool(RomHoleReplaceBuff);
    }
    
//Lenovo_eModule_Files_Override--    return(Status);
    return EFI_SUCCESS;    //Lenovo_eModule_Files_Override
}

/**
   	This function is Ofbd Oem OA Data function entry point

	@param Buffer - Ofbd header.
  	@param pOFBDDataHandled - handle value returns
  	
	@retval	0xFF means Function executed successfully
	@retval	0xFE means Function error occured
*/ 

VOID OemOAHandleEntry (
    IN VOID             *Buffer,
    IN OUT UINT8        *pOFBDDataHandled )
{
    OFBD_HDR *pOFBDHdr;
    OFBD_EXT_HDR *pOFBDExtHdr; 
    VOID *pOFBDTblEnd;
    OFBD_TC_5A_OA_HANDLE_STRUCT *OAStructPtr;  

//Lenovo_eModule_Files_Override--	if(*pOFBDDataHandled == 0)
    if(1)//in case CRB use OFBD_FS_OA too    //Lenovo_eModule_Files_Override++
    {
        pOFBDHdr = (OFBD_HDR *)Buffer;
        pOFBDExtHdr = (OFBD_EXT_HDR *)((UINT8 *)Buffer + sizeof(OFBD_HDR));
        OAStructPtr = (OFBD_TC_5A_OA_HANDLE_STRUCT *)((UINT8 *)pOFBDExtHdr + sizeof(OFBD_EXT_HDR)); 
        pOFBDTblEnd = (VOID *)((UINT8 *)Buffer + gOFBD_Size);    
        
        if(pOFBDHdr->OFBD_FS & OFBD_FS_OA)
        {   
            //Check Type Code ID
            if(pOFBDExtHdr->TypeCodeID == OFBD_EXT_TC_OA_HANDLE)
            {  
                if(OFBDOemOADataHandle(pOFBDHdr) == EFI_SUCCESS)
                {
                    //Oem OA Data Handled.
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
