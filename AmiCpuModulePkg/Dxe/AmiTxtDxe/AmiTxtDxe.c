//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************


/** @file AmiTxtDxe.c
    Creat Ami txt information protocol and define Tpm Nvram.

**/

#include "AmiTxtDxe.h"
#include "Txt.h"

AMI_TXT_INFO_PROTOCOL gAmiTxtInfoProtocol = {0};
AMI_TXT_INFO_DATA     gAmiTxtInfoData = {0};

EFI_GUID gAmiTxtInfoProtocolGuid    = AMI_TXT_INFO_PROTOCOL_GUID;

EFI_GUID gSetupGuid = SETUP_GUID;

#if defined SinitAcm_SUPPORT && SinitAcm_SUPPORT == 1
/**
    This routine copy SINIT ACM to SINIT meory for BIOS-Base SINI 
    AC Module implementation.
 
    @param Event Event that was triggered
    @param Context Point to calling context

    @retval VOID
**/

VOID
EFIAPI
EventUpdateSinitAcmToMemory (
    IN EFI_EVENT      Event,
    IN VOID           *Context
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    EFI_HANDLE      *FvHandle;
    UINTN           Number, i, SinitacmSize = 0;
    UINT32          Authentication, TxtMemBase;
    VOID            *pSinitacmPtr = NULL;
    EFI_FIRMWARE_VOLUME2_PROTOCOL	*Fv;
	EFI_FV_FILETYPE               	FileType;
	EFI_FV_FILE_ATTRIBUTES        	FileAttributes;

    gBS->CloseEvent (Event);
    Status = gBS->LocateHandleBuffer (ByProtocol, \
                                      &gEfiFirmwareVolume2ProtocolGuid, \
                                      NULL, \
                                      &Number, \
                                      &FvHandle);
    if (EFI_ERROR(Status)) return;

    for (i = 0; i < Number; i++) {
        Status = gBS->HandleProtocol (\
                    FvHandle[i], &gEfiFirmwareVolume2ProtocolGuid, (VOID **)&Fv);
        if (EFI_ERROR(Status)) continue;
        
        // Read SINIT AC module from Firmware Volume
        SinitacmSize = 0;        
        pSinitacmPtr = NULL;
									
		Status = Fv->ReadFile (
                    Fv,
                    &gSinitModuleGuid,
                    &pSinitacmPtr,
                    &SinitacmSize,
                    &FileType,
                    &FileAttributes,
                    &Authentication
                    );
		
        if (!EFI_ERROR(Status)) {    
            // SINIT Memory Base = TXT Public Space + 270h
            TxtMemBase = *(UINT32*)0xfed30270;
            // copy SINIT ACM to SINIT memory
            gBS->CopyMem ((VOID*)(UINTN)TxtMemBase, pSinitacmPtr, SinitacmSize);
            // BiosToOS Region Base = TXT Public Space + 300h
            TxtMemBase = *(UINT32*)0xfed30300;
            // Update SINIT ACM size to BiosToOS region
            *(UINT32*)(UINTN)(TxtMemBase + 12) = (UINT32)SinitacmSize; 
            gBS->FreePool (pSinitacmPtr);
            break;
        }
    }
    gBS->FreePool (FvHandle);
}
#endif
/**
    Get Txt information

    @param VOID

    @retval VOID
**/

EFI_STATUS GetTxtInfo (
	IN AMI_TXT_INFO_PROTOCOL  *AMI_TXT_INFO_PROTOCOL,
    OUT VOID                    **AmiTxtInfoData
){
    *AmiTxtInfoData = (VOID*)(&gAmiTxtInfoData);
    return 0;
}

/**
    Initialize Txt information

    @param VOID

    @retval VOID
**/

VOID InitAmiTxtInfo() 
{
    EFI_STATUS   Status;
    VOID         *HobList;
    TXT_INFO_HOB *TxtInfoHob = NULL;
    UINT32       RegEax, RegEbx, RegEcx, RegEdx;    
	UINT32		 *TxtErrCode  = (UINT32*)(UINTN)(TXT_PUBLIC_BASE + 0x0030);

	HobList = GetHobList ();
    if (!HobList) return;    
    
    //Find RC Txt Info Hob.
    TxtInfoHob = GetNextGuidHob (&gTxtInfoHobGuid, HobList);
    if (TxtInfoHob == NULL) return;     

	//Initialize AmiTxtInfoProtocol
	gAmiTxtInfoProtocol.ProtocolVer = AMI_TXT_INFO_PROTOCOL_VERSION;
	gAmiTxtInfoProtocol.GetTxtInfo = GetTxtInfo;	
    
    //Initialize AMI TXT info data from HOB created by Intel Txt RC
    gAmiTxtInfoData.ChipsetIsTxtCapable = (TxtInfoHob->Data.ChipsetIsTxtCapable) ? TRUE : FALSE;
    
    //Initializing ChipsetIsProduction default value
    gAmiTxtInfoData.ChipsetIsProduction = (*(UINT32 *)(UINTN)(TXT_PUBLIC_BASE + 0x200) & BIT31) ? TRUE : FALSE;
    
    //Check ACM is production or not
    if ( TxtInfoHob->Data.BiosAcmBase != 0)
    	gAmiTxtInfoData.BiosAcmIsProduction = (((ACM_HEADER*)((UINTN)TxtInfoHob->Data.BiosAcmBase))->ModuleID & BIT31) ? FALSE : TRUE;
    
    //CPUID funciton 1 ECX[6], Secure Mode Extensions check
    AsmCpuid(1, &RegEax, &RegEbx, &RegEcx, &RegEdx);
    gAmiTxtInfoData.CpuIsTxtCapable = (RegEcx & BIT6) ? TRUE : FALSE;
    
    //TXT.CRASH register, TXT_PUBLIC_BASE + 0x30
    gAmiTxtInfoData.TxtErrCode = *TxtErrCode;
    
    Status = gBS->InstallProtocolInterface(
                    &gImageHandle,
                    &gAmiTxtInfoProtocolGuid,
                    EFI_NATIVE_INTERFACE,
                    &gAmiTxtInfoProtocol
                );   

	if (EFI_ERROR(Status))
		DEBUG ((DEBUG_ERROR, "AmiTXTDxe : Install Protocol error, Status = %x\n", Status));
}
/**
    DXE Entry Point for Ami TXT Driver.
 
    @param ImageHandle Image handle of the loaded driver
    @param EFI_SYSTEM_TABLE SystemTable - Pointer to the System Table 

    @retval EFI_STATUS Return EFI status
**/

EFI_STATUS
EFIAPI
AmiTxtDxeEntry (
  IN EFI_HANDLE             ImageHandle,
  IN EFI_SYSTEM_TABLE       *SystemTable
)
{
    InitAmiTxtInfo();

#if defined SinitAcm_SUPPORT && SinitAcm_SUPPORT == 1
	{
        // BIOS-Based SINIT AC module support.
		EFI_STATUS		Status;
        EFI_EVENT       SinitEvent;
        UINTN			VariableSize;
        CPU_SETUP       CpuSetup;
        UINT8       	*TpmBaseAddr = (UINT8*)0xfed40000;

		VariableSize = sizeof(CPU_SETUP);
        Status = gRT->GetVariable(
                          L"CpuSetup",
                          &gCpuSetupVariableGuid,
                          NULL,
                          &VariableSize,
                          &CpuSetup);
        ASSERT_EFI_ERROR (Status);
		//If TPM device is present and Txt is enabled
		if ( (!EFI_ERROR(Status)) && (CpuSetup.Txt != 0) && (*TpmBaseAddr != 0xff) ) { 
		    EfiCreateEventReadyToBootEx(TPL_CALLBACK, \
	                               EventUpdateSinitAcmToMemory, \
	                               NULL, \
	                               &SinitEvent );
		}
	}	                                    
#endif	
	
    return EFI_SUCCESS;
}

