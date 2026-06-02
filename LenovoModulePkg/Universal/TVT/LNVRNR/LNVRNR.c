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
// $Header:$
//
// $Revision: 00 $
//
// $Date: 12/01/2010 1:55p $
//*************************************************************************
// Revision History
// ----------------
// $Log: /Lenovo\OEMEM\LNVTVT\LNVRNR\LNVRNR.c $
// 
// 1     12/01/2010 1:55p Jakesenwang
//
//*************************************************************************
//<AMI_FHDR_START>
//
// Name: LNVRNR.c
//
// Description:	
//
//<AMI_FHDR_END>
//*************************************************************************
#include "Token.h"
#include "AmiDxeLib.h"
#include "GenericVar.h"
#include <Protocol/LegacyBios.h>
#include <Protocol/SimpleTextOut.h>
#include <Protocol/SimpleTextIn.h>
#include <Protocol/SimpleTextInEx.h>
#include <Protocol/ConsoleControl.h>
#include <LenovoModulePkg/Universal/TVT/LNVTVT/LNVTVT.h>
#include "LNVRNR.h"


//LEM_D20141111_CZ_Seamlessbootissue Start
//[Add]LEM_D20120910_DL_INVALIDBGRT Start
//EFI_STATUS
//SetInvaldBgrtStatusFlag();
//[Add]LEM_D20120910_DL_INVALIDBGRT End
//LEM_D20141111_CZ_Seamlessbootissue End

AMI_SMBIOS_PROTOCOL *mSmbiosProtocol;

TvtKeyActionStruc	TvtHkAct;

//==========================================================

VOID
RnRGetCmosFlag(UINT8 *pVal)
{
	UINT8	*pCfgAddr = NULL;
//-	UINT8	OldCfgVal;
	UINT8	bankSel = TVT_CMOS_ADDR_PORT;

	// enable cmos bank 2
//-	pCfgAddr = (UINT8 *)(SB_RCBA + 0x3400);
//-	OldCfgVal = *pCfgAddr;
//-	*pCfgAddr |= 0x04;

//	IoWrite8(CMOS_IO_EXT_INDEX, CMOS_RNR_OFFSET);	// write back to cmos, clear in ready to boot
//	*pVal = IoRead8(CMOS_IO_EXT_INDEX+1);
	if(CMOS_RNR_OFFSET >= 0x80)	bankSel = TVT_CMOS_IO_EXT_INDEX;
	IoWrite8(bankSel, CMOS_RNR_OFFSET);	// write back to cmos, clear in ready to boot
	*pVal = IoRead8(bankSel+1);

//-	*pCfgAddr = OldCfgVal;
	
}

VOID
RnRSetCmosFlag(UINT8 val)
{
	UINT8	*pCfgAddr = NULL;
//-	UINT8	OldCfgVal;
	UINT8	bankSel = TVT_CMOS_ADDR_PORT;
	
	// enable cmos bank 2
//-	pCfgAddr = (UINT8 *)(SB_RCBA + 0x3400);
//-	OldCfgVal = *pCfgAddr;
//-	*pCfgAddr |= 0x04;

//	IoWrite8(CMOS_IO_EXT_INDEX, CMOS_RNR_OFFSET);	// write back to cmos, clear in ready to boot
//	IoWrite8(CMOS_IO_EXT_INDEX+1, val);
	if(CMOS_RNR_OFFSET >= 0x80)	bankSel = TVT_CMOS_IO_EXT_INDEX;
	IoWrite8(bankSel, CMOS_RNR_OFFSET);	// write back to cmos, clear in ready to boot
	IoWrite8(bankSel+1, val);
	
//-	*pCfgAddr = OldCfgVal;
	
}

//LEM_D2012_JW_AdjustTVT >>>
void ClearRNRFlagBootFromStartupMenu()
{
	EFI_STATUS      Status;
	UINT16          i, j;
	UINT16	        HddCount;
	HDD_INFO        *HddInfo;
	UINT16          BbsCount;
	BBS_TABLE       *BbsTable;

	EFI_LEGACY_BIOS_PROTOCOL *LegacyBios=NULL;
	UINT8			bankSel = TVT_CMOS_ADDR_PORT;

	Status = pBS->LocateProtocol( &gEfiLegacyBiosProtocolGuid, NULL, &LegacyBios );

	if(!EFI_ERROR(Status))
		Status = LegacyBios->GetBbsInfo(LegacyBios, &HddCount, &HddInfo, &BbsCount, &BbsTable);
	if(!EFI_ERROR(Status))
	{
		for(j=0; j<BbsCount; j++)
		{
			for(i=0; i<BbsCount; i++)
			{
				if(BbsTable[i].BootPriority == BBS_IGNORE_ENTRY) continue;
				if(BbsTable[i].BootPriority == BBS_DO_NOT_BOOT_FROM) continue;
				if(BbsTable[i].BootPriority!=j) continue;
				if ((BbsTable[i].BootPriority == 0) && (BbsTable[i].DeviceType != BBS_EMBED_NETWORK)){
					if(CMOS_RNR_OFFSET >= 0x80)	bankSel = TVT_CMOS_IO_EXT_INDEX;
					IoWrite8(bankSel, CMOS_RNR_OFFSET);
					IoWrite8(bankSel+1, 0);
					return;
				}

			}				
		}
	}

	return;
}
//LEM_D2012_JW_AdjustTVT <<<

void LenovoRescueRecovery(IN EFI_EVENT Event, IN VOID *Context)
{
	EFI_STATUS	Status;
	UINT32  	BDAAddress;
	UINT8  		*data;
	UINTN		Size;
	
	//start the lenovo rescue and recovery program here ...
	//set F11 key press flag to BDA
	Size = sizeof(TvtKeyActionStruc);
	pBS->SetMem(&TvtHkAct, Size, 0);
	Status = pRS->GetVariable(L"TvtHkAction",&gLenovoGlobalVariableGuid, NULL, &Size, &TvtHkAct);
	if(!EFI_ERROR(Status) && TvtHkAct.KeyF11.EnHK && (*(TvtHkAct.KeyF11.pFnKey)))
	{
	    BDAAddress = 0x4d0;
		data = (UINT8*)(BDAAddress);
		*data = 0x01;
	}

//LEM_D2012_JW_AdjustTVT >>>
	// clear the Ap flag here
//-	RnRSetCmosFlag(0);	// bennie test (20100929)
	ClearRNRFlagBootFromStartupMenu();
//LEM_D2012_JW_AdjustTVT <<<
	
	return;
}

/**
    Procedure:  RnRCreateDmiType131
    Description:  TVT RnR SMBIOS Structure type 131
                   
    @param[in] 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
RnRCreateDmiType131()
{
	EFI_STATUS					Status;
	EFI_MISC_OEM_TYPE_0x83		Data83;


	//Clear all data
	pBS->SetMem (&Data83, sizeof(EFI_MISC_OEM_TYPE_0x83), 0);
	//fill
	Data83.Header.Type = 0x83;
	Data83.Header.Length = 0x16;
	Data83.Header.Handle = 0;
	Data83.TvtStruc[15] = 0x80;
	Data83.TvtVer = 1;
	Data83.DescString = 1;
    
	pBS->CopyMem (Data83.DescStringAscii, Tvt_Signature, sizeof (Tvt_Signature)-1);

	Status = mSmbiosProtocol->SmbiosAddStructure((UINT8 *)&Data83, sizeof(EFI_MISC_OEM_TYPE_0x83)); 

	return Status;
}
 
/**
    Procedure:  LNVRNR_EntryPoint
    Description:  LNV RNR Entry Point 1. save the boot menu information to 
                   
    @param[in] EFI_HANDLE         ImageHandle,
    @param[in] EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/

EFI_STATUS LNVRNR_EntryPoint(
    IN EFI_HANDLE         ImageHandle,
    IN EFI_SYSTEM_TABLE   *SystemTable )
{
    EFI_STATUS  Status = EFI_SUCCESS;

	UINT8		RnRApRam;
	EFI_EVENT	gEvtReadyToBoot;
    
    InitAmiLib(ImageHandle, SystemTable);
    
    // lenovo common service
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &mSmbiosProtocol);
	if(EFI_ERROR(Status))
	{
	    LEM_DEBUG (( DEBUG_VERBOSE, "RnR:Local gAmiSmbiosProtocolGuid Protocol Fail--"));
		goto Exit;
	}

	LEM_DEBUG (( DEBUG_VERBOSE, "RnR:Local gAmiSmbiosProtocolGuid Protocol Success--"));
	
	RnRCreateDmiType131();

#if	RNR_USE_CMOS
{
	UINT8 	*pCfgAddr = NULL;
	UINT8 	u8Tmp;

	RnRApRam = 0;
	RnRGetCmosFlag(&u8Tmp);
	
	if(u8Tmp == 0x01)
	{
		RnRApRam = 1;
	}
}		
#else	//RNR_USE_CMOS

{
	UINTN		Size; 		
	UINT8		RnRApNvs;
	
	Size = sizeof(UINT8);
	Status = pRS->GetVariable(L"RnRApNvs", &gLenovoGlobalVariableGuid, NULL, &Size, &RnRApRam);
	if(EFI_ERROR(Status))		RnRApRam = 0;
	else
	{
		RnRApNvs = 0;
		Status = pRS->SetVariable(
			L"RnRApNvs",
			&gLenovoGlobalVariableGuid,
			EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
			sizeof(UINT8),
			&RnRApNvs
			);
	}

}
#endif //RNR_USE_CMOS

	if(RnRApRam == 1)
	{
		Status = pRS->SetVariable(
				L"RnRApRam",
				&gLenovoGlobalVariableGuid,
				EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
				sizeof(UINT8),
				&RnRApRam
				);
		
		Status = CreateReadyToBootEvent(
				TPL_CALLBACK,
				LenovoRescueRecovery,
				NULL,
				&gEvtReadyToBoot
				);

    }
    
Exit:
    return Status;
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
