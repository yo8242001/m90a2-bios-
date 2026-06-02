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
DefCfg.c

OFBD Default Command Configuration provides BIOS an opportunity to override 
end user issued command in AFU. For example, BIOS could disable /k command 
even user issued it in AFU, or automatically enable /b when /p is issued.

Please reference OFBDDEFCFGHandle for more details.

*/

//---------------------------------------------------------------------------
// Include Files
//---------------------------------------------------------------------------

#include <Efi.h>
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "DefCfg.h"
#include "../Ofbd.h"
//Lenovo_eModule_Files_Override Start
#include <GenericVar.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <OfbdFuncInc.h>
#include <Protocol\SmmVariable.h>
//Lenovo_eModule_Files_Override End

//#define CONVERT_TO_STRING(a) #a
#define STR(a) CONVERT_TO_STRING(a)

extern EFI_GUID gAmiSmbiosNvramGuid;

//Lenovo_eModule_Files_Override Start
BOOLEAN OFBD_TC_CFG_A_Flag = FALSE;

EFI_STATUS
LenovoStyleOAUpdateConfig(
    IN  UINT8 * pOFBDTblEnd,
    IN  OFBD_TC_51_DC_STRUCT * DCStructPtr,
    IN OUT OFBD_HDR *pOFBDHdr
);

EFI_STATUS
RecordLogoRomHoleUpdateFlag(
    IN  UINT8 * pOFBDTblEnd,
    IN  OFBD_TC_51_DC_STRUCT * DCStructPtr,
    IN OUT OFBD_HDR *pOFBDHdr
);

EFI_STATUS
CheckIfCapsuleSupportPrxProtect(
    IN  UINT8 * pOFBDTblEnd,
    IN  OFBD_TC_51_DC_STRUCT * DCStructPtr,
    IN OUT OFBD_HDR *pOFBDHdr
);

EFI_STATUS
MFGDoneRuntimeFlashforbidden(
    IN  UINT8 * pOFBDTblEnd,
    IN  OFBD_TC_51_DC_STRUCT * DCStructPtr,
    IN OUT OFBD_HDR *pOFBDHdr
);

#if Lenovo_OemDataRegion_SUPPORT
EFI_STATUS
OemDataRegionConfig(
    IN  UINT8 * pOFBDTblEnd,
    IN  OFBD_TC_51_DC_STRUCT * DCStructPtr,
    IN OUT OFBD_HDR *pOFBDHdr
);
#endif
 
/**
    Procedure:   ClearLastCheckSumVar
    Description: 
    
    @param[in] VOID 

    @retval   

**/
VOID ClearLastCheckSumVar()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT16                          SetupChecksum = 0;
    UINTN                           VariableSize = sizeof(UINT16);
    
    
    Status = pRS->GetVariable( LemSetupCheckSum,
            &gLenovoGlobalVariableGuid,
            NULL,
            &VariableSize,
            &SetupChecksum);
    if(!EFI_ERROR(Status)){
        Status = pRS->SetVariable(
                LemSetupCheckSum,
                &gLenovoGlobalVariableGuid,
                VARATTRIBUTES_NV_BS_RS,
                0,
                NULL
                );
    }
    
    return;
}
//Lenovo_eModule_Files_Override End

#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT == 1
/**
    Procedure:   SetAmiCapsuleUpdateOnEspVar
    Description: Due to OS security, Afu tool cannot set L"AmiCapsuleUpdateOnEsp" variable by Windows Startup Script, so we set it on OFBD.
     
    @param void
    @retval EFI_STATUS

**/
#define OFBD_TC_CFG_CAPSULE0    BIT27
#define AFU_CAPSULE_UPDATE_ON_DISK_GUID \
    {0x974231d5, 0xed4b, 0x44d1, 0x88, 0x70, 0xce, 0x51, 0x5c, 0xc1, 0x4d, 0x68}

EFI_STATUS
SetAmiCapsuleUpdateOnEspVar()
{
    EFI_STATUS                        Status = EFI_SUCCESS;
    UINTN                             VarSize = 0;
    UINT8                             AfuCapsuleUpdateOnDisk = 0;
    EFI_GUID                          AfuCapsuleUpdateOnDiskGuid = AFU_CAPSULE_UPDATE_ON_DISK_GUID;
    EFI_SMM_VARIABLE_PROTOCOL         *SmmVariable = NULL;
    
    Status = pSmst->SmmLocateProtocol(&gEfiSmmVariableProtocolGuid,NULL,(VOID**)&SmmVariable);
    if(EFI_ERROR(Status)) {
       return Status;
    }
    
    VarSize = sizeof(UINT8);
    AfuCapsuleUpdateOnDisk = TRUE;
    Status = SmmVariable->SmmSetVariable(L"AmiCapsuleUpdateOnEsp",
                              &AfuCapsuleUpdateOnDiskGuid, 
                              VARATTRIBUTES_NV_BS_RS, 
                              VarSize, 
                              &AfuCapsuleUpdateOnDisk
                              );
							  
    LEM_DEBUG (( DEBUG_VERBOSE , "[OFBD] Afu capsule:0 command on OS %r\n",Status));
    return Status;
}
#endif

/**
    Ofbd (default command configuration handle)

	Default Configure protocol is for BIOS can to adjust Afu tool flash command configuration.
	
    @param pOFBDHdr - Ofbd header.

    @return EFI_STATUS
    @retval EFI_SUCCESS Function executed successfully
*/ 

EFI_STATUS
OFBDDEFCFGHandle( 
    IN OUT OFBD_HDR *pOFBDHdr)
{
    EFI_STATUS Status = EFI_SUCCESS;

#if DEF_CFG_SAMPLE_TEST

	UINT8 *pOFBDTblEnd;
	OFBD_TC_51_DC_STRUCT *DCStructPtr;
//Lenovo_eModule_Files_Override--	OFBD_TC_51_DC_EXT_STRUCT *DCExtStructPtr;
//Lenovo_eModule_Files_Override--	UINT32 ExtAddr;
//Lenovo_eModule_Files_Override Start
    UINT32	Command;
    UINTN   DataSize;
    LEM_POST_FLAG_PROTOCOL      *SmmPostFlagProtocol = NULL;
//Lenovo_eModule_Files_Override End
    
	pOFBDTblEnd = (UINT8 *)((UINT8 *)pOFBDHdr + gOFBD_Size);
	DCStructPtr = (OFBD_TC_51_DC_STRUCT *)((UINT8 *)pOFBDHdr + sizeof(OFBD_HDR) + sizeof(OFBD_EXT_HDR)); 
//Lenovo_eModule_Files_Override-- Start
/*
	DCExtStructPtr = (OFBD_TC_51_DC_EXT_STRUCT *)((UINT8 *)pOFBDHdr + gOFBD_Size - sizeof(OFBD_END));
	ExtAddr = *(UINT32 *)((UINT8 *)pOFBDTblEnd - sizeof(OFBD_END));
	if (ExtAddr == OFBD_EXT_TBL_END)
	    DCExtStructPtr = NULL;
	
	#if (SMBIOS_DMIEDIT_DATA_LOC == 2)
		if (((DCStructPtr->ddRetSts & OFBD_TC_CFG_N) && (DCStructPtr->ddRetSts & OFBD_TC_CFG_R) && (DCStructPtr->ddRetSts & OFBD_TC_CFG_CAPSULE)) ||
		    ((DCStructPtr->ddRetSts & OFBD_TC_CFG_N) && (DCStructPtr->ddRetSts & OFBD_TC_CFG_R) && (DCStructPtr->ddRetSts & OFBD_TC_CFG_RECOVERY)))
		{
			UINT32	PreserveSmbiosNvram;
			// Set PreserveSmbiosNvram
			Status = pRS->SetVariable (
				L"PreserveSmbiosNvramVar",
				&gAmiSmbiosNvramGuid,
				EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE,
				 sizeof (UINT8),
				&PreserveSmbiosNvram
				);
			if (EFI_ERROR (Status)) {
				LEM_DEBUG (( DEBUG_VERBOSE, "Can't SetVariable of PreserveSmbiosNvramVar Status=%r\n",Status));
			} 
		}
	#endif
*/
//Lenovo_eModule_Files_Override-- End
//Lenovo_eModule_Files_Override Start
    Command = DCStructPtr->ddRetSts;
    DataSize = sizeof(UINT32);
    Status = pRS->SetVariable(LemAfudosCommandVarName, \
                              &gLenovoGlobalVariableGuid, \
                              VARATTRIBUTES_NV_BS_RS,\
                              DataSize, \
                              &Command );
    LEM_DEBUG (( DEBUG_VERBOSE , "[OFBD][AFU Default Command] set AfudosCommandFlag = %r, Command %x \n",Status,Command));
    
    Status = pSmst->SmmLocateProtocol(&gEfiLEMPostFlagSmmProtocolGuid, NULL, &SmmPostFlagProtocol);
    if(!EFI_ERROR(Status)){
        POST_FLAG_WRITE_MARCO(SmmPostFlagProtocol, LEMAfudosCommandFlag, sizeof(UINT32), &Command);
    }
    
    Command &= ~OFBD_TC_CFG_REBOOT;
    Command &= ~OFBD_TC_CFG_SHUTDOWN;
    Command &= ~OFBD_TC_CFG_Q ;
    if(Command == OFBD_TC_CFG_A) OFBD_TC_CFG_A_Flag = TRUE;
    
#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT == 1
    // Afu capsule:0 command on OS
    if(Command & OFBD_TC_CFG_CAPSULE0){
        SetAmiCapsuleUpdateOnEspVar();
    }
#endif
    
    ClearLastCheckSumVar();
    
    Status = LenovoStyleOAUpdateConfig(pOFBDTblEnd, DCStructPtr,pOFBDHdr);
//LEM_D20140905_IG_CombineOA2andOA3Backdoor Start
    if(EFI_ERROR(Status)) return Status;
//LEM_D20140905_IG_CombineOA2andOA3Backdoor End

//    Status = RecordLogoRomHoleUpdateFlag(pOFBDTblEnd, DCStructPtr,pOFBDHdr);
//    if(EFI_ERROR(Status)) return Status;

//LEM_D20150414_IH_ASSETIDReplacement>>>
#if LEMSetFlashProtectedRange_SUPPORT
    Status = CheckIfCapsuleSupportPrxProtect(pOFBDTblEnd, DCStructPtr,pOFBDHdr);
    if(EFI_ERROR(Status)) return Status;
#endif
//LEM_D20150414_IH_ASSETIDReplacement<<<
    
    Status = MFGDoneRuntimeFlashforbidden(pOFBDTblEnd, DCStructPtr,pOFBDHdr);
    if(EFI_ERROR(Status)) return Status;
    
#if Lenovo_OemDataRegion_SUPPORT
    OemDataRegionConfig(pOFBDTblEnd, DCStructPtr,pOFBDHdr);
    //if(EFI_ERROR(Status)) return Status;
#endif
//Lenovo_eModule_Files_Override End
//Lenovo_eModule_Files_Override-- Start
/*
	//
	// OEM add
	//
	
	// Sample : always cancel /K command
	if (DCStructPtr->ddRetSts & OFBD_TC_CFG_K)
	{
		DCStructPtr->ddExtCfg |= OFBD_TC_CFG_K;
	}
	
	// Sample : add new /B command when /P has issued
	if (DCStructPtr->ddRetSts & OFBD_TC_CFG_P)
	{
		DCStructPtr->ddRetSts |= OFBD_TC_CFG_B;
	}
	
	// Sample : For /Ln or /Kn command status setting
	if (DCExtStructPtr)
	{
		OFBD_TC_51_DC_EXT_STRUCT *NStructPtr = DCExtStructPtr;
		
		do
		{
			// Check current struct	is Ln command or not
			if (NStructPtr->ddIndexCfg == OFBD_TC_CFG_LN)
			{
				// Sample : add new /L1 command when /L0 command is issued
				if (NStructPtr->ddExtCfg & BIT00)
				{
					NStructPtr->ddExtCfg |=	BIT01;
				}
			}
			
			// Check current struct is Kn command or not
			if (NStructPtr->ddIndexCfg == OFBD_TC_CFG_KN)
			{
				// Sample : always cancel /K0 command
				if (NStructPtr->ddExtCfg & BIT00)
				{
					NStructPtr->ddIgnCfg |=	BIT00;
				}
			}
			// Ponit to next structure
			NStructPtr++;
			ExtAddr	= *(UINT32 *)NStructPtr;
		}while(ExtAddr && ExtAddr != 0xFFFFFFFF);
	}
*/
//Lenovo_eModule_Files_Override-- End
#endif

    return(Status);
}

/**
   	This function is Ofbd Default Command Configuration function entry point

	@param Buffer - Ofbd header.
  	@param pOFBDDataHandled - handle value returns
  	
	@retval	0xFF means Function executed successfully
	@retval	0xFE means Function error occured
*/ 

VOID DEFCFGEntry (
    IN VOID             *Buffer,
    IN OUT UINT8        *pOFBDDataHandled )
{
	OFBD_HDR *pOFBDHdr;
	OFBD_EXT_HDR *pOFBDExtHdr; 
	VOID *pOFBDTblEnd;
	OFBD_TC_51_DC_STRUCT *DCStructPtr;  

	if(*pOFBDDataHandled == 0)
	{
		pOFBDHdr = (OFBD_HDR *)Buffer;
		pOFBDExtHdr = (OFBD_EXT_HDR *)((UINT8 *)Buffer + sizeof(OFBD_HDR));
		DCStructPtr = (OFBD_TC_51_DC_STRUCT *)((UINT8 *)pOFBDExtHdr + sizeof(OFBD_EXT_HDR)); 
		pOFBDTblEnd = (VOID *)((UINT8 *)Buffer + gOFBD_Size);    
		
		if(pOFBDHdr->OFBD_FS & OFBD_FS_CFG)
		{   
			//Check Type Code ID
			if(pOFBDExtHdr->TypeCodeID == OFBD_EXT_TC_AFUDEFCFG)
			{  
				if(OFBDDEFCFGHandle(pOFBDHdr) == EFI_SUCCESS)
				{
					//OEM Default Command Configuration Handled.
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
