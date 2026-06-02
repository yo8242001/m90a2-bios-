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

//**********************************************************************
// $Header: /Aptio/Projects/Venice(LENOVO)/IbexPeak/Lenovo/AMTAutoProvision/AMTAutoProvision.c 1     09/02/06 3:54p Charlschen $
//
// $Revision: 1 $
//
// $Date: 09/02/06 3:54p $
//**********************************************************************//
// Revision History
// ----------------
// $Log: $
//**********************************************************************
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: AMTAutoProvision.c
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <AssetIDLib.h>
#include <Protocol\Smbios.h>
#include <Protocol\AmiSmbios.h>
#include <Protocol\SmbiosGetFlashDataProtocol.h>
#include <Protocol\LegacyRegion2.h>
#include <OA2RomHoleData.h>
#include <AMIVfr.h>
#include <Protocol\AssetIDProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <Library\OEMEMLib.h>
#include <LEMCommonDef.h>
#include <GenericVar.h>
#include <Protocol\RomHoleReplacementProtocol.h>
#include <Library\LnvSmbiosLib.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_LENOVO_ASSETID_PROTOCOL             *mLenovoAssetIDProtocol;
EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL     *mEfiLenovoPasswordEncode;

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
static UINT8    mMFGPPFlag = 0x00;
static UINT8    IsSendEndofPostMsg = 1/*TRUE*/;  //DO NOT MODIFY THE DEFAULT VALUE !!!

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#define Tvt_Signature       "TVT-Enablement"

/**
    Procedure:    ClearSMIMebxResetFlag
    Description:  Init L"SMIMebxResetFlag" variable to 0x00 
        
    @param[in]EFI_EVENT     Event
    @param[in]VOID          *Context
    
    @retval VOID
    
**/
VOID ClearSMIMebxResetFlag(
	IN EFI_EVENT	Event,
	IN VOID			*Context
)
{
    EFI_STATUS		Status = EFI_SUCCESS;
//	UINT8			SMIMebxResetFlag = 0x00;
//	UINTN       	VariableSize = 0x00;

    LEM_DEBUG (( DEBUG_VERBOSE, "ClearSMIMebxResetFlag START...\n"));

	if(Event) pBS->CloseEvent(Event);
	
//	VariableSize = sizeof(UINT8);
//	SMIMebxResetFlag = 0x00;

//    Status = pRS->SetVariable (
//                    L"SMIMebxResetFlag",
//                    &gLenovoGlobalVariableGuid,
//                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
//                    VariableSize,
//                    &SMIMebxResetFlag
//                );

	LEM_DEBUG (( DEBUG_VERBOSE, "ClearSMIMebxResetFlag END...\n"));
	return;
}

/**
    Procedure:    UpdateTVTSmbiosType131Flag
    Description:  Get Smbios Type N Memory Address
        
    @param[in]EFI_EVENT     Event
    @param[in]VOID          *Context
    
    @retval VOID
    
**/
VOID UpdateTVTSmbiosType131Flag(
	IN EFI_EVENT	Event,
	IN VOID			*Context
)
{
    EFI_STATUS                      Status;
    EFI_LEGACY_REGION2_PROTOCOL     *LegacyRegion= NULL;
    AMI_SMBIOS_PROTOCOL             *mAmiSmbiosProtocol = NULL;
    SMBIOS_TABLE_ENTRY_POINT	    *SmbiosTableEntryPoint = NULL;
    UINT8                           *SrcBuffer, *StructureFoundPtr, *DataPtr;
    UINT8                           *SmbiosDataTable = NULL;
    UINT8                           *TVTSmbiosType131Address = NULL;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "UpdateTVTSmbiosType131Flag START...\n"));
	
	if(Event) pBS->CloseEvent(Event);
	
    if (!LEMIsCsmOff()){
    	Status = pBS->LocateProtocol (&gEfiLegacyRegion2ProtocolGuid, NULL, &LegacyRegion);
    	//ASSERT_EFI_ERROR(Status);   //<---- Debug mode hang in here.
	}
	
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, (VOID **)&mAmiSmbiosProtocol);
    ASSERT_EFI_ERROR(Status);
    if(LegacyRegion != NULL){
	    Status = LegacyRegion->UnLock (LegacyRegion, 0xE0000, 0x20000, NULL);
    }
    SmbiosTableEntryPoint = mAmiSmbiosProtocol->SmbiosGetTableEntryPoint();
    if(SmbiosTableEntryPoint == NULL)
    {
        ASSERT(FALSE); return;
    }
	SmbiosDataTable = (UINT8*)SmbiosTableEntryPoint->TableAddress;

    // update SMBIOS TVT value (type 83)
	SrcBuffer = SmbiosDataTable;
    while(LnvFindStructureType(&SrcBuffer, &StructureFoundPtr, 0x83, 1)) { 
        DataPtr = StructureFoundPtr;
        DataPtr += ((SMBIOS_STRUCTURE_HEADER*)DataPtr)->Length;
        //check first string !!!
        if(!MemCmp(DataPtr,Tvt_Signature,sizeof(Tvt_Signature))) 
        {
            TVTSmbiosType131Address = StructureFoundPtr;
            break; 
        }
    }

    if(TVTSmbiosType131Address)
    {
        if(IsSendEndofPostMsg)
            TVTSmbiosType131Address[5] |= BIT1;
        if(mMFGPPFlag)
            TVTSmbiosType131Address[5] |= BIT0;
    }
    if(LegacyRegion != NULL){
         LegacyRegion->Lock (LegacyRegion, 0xE0000, 0x20000, NULL);
     }
    LEM_DEBUG (( DEBUG_VERBOSE, "UpdateTVTSmbiosType131Flag END...\n"));
    return;
}

/**
    Procedure:    CheckMFGPhysicalPresenceFlag
    Description:  Check MFG Physical Presence FLAG!
        
    @param[in]UINT8   *MiscFlag
    
    @retval VOID
    
**/
VOID
CheckMFGPhysicalPresenceFlag(
    UINT8   *MiscFlag
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT8                       TempBuffer[ASSETID_SECURITY_BLOCK_SIZE];

    MemSet(TempBuffer, ASSETID_SECURITY_BLOCK_SIZE, 0);
    Status = mLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, 0, ASSETID_SECURITY_BLOCK_SIZE, TempBuffer);
    if(!EFI_ERROR(Status))
        *MiscFlag = TempBuffer[LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC,MiscFlag)] & BIT0;

    return;
}

/**
    Procedure:    SetMFGPhysicalPresenceFlag
    Description:  Check MFG Physical Presence FLAG!
        
    @param UINT8   *SetMFGPPFlag
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SetMFGPhysicalPresenceFlag(
  UINT8 *SetMFGPPFlag     
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT8                       BlockAttribute = ASSETID_ATTRIBUTE_RW, BlockAttributeTemp = ASSETID_ATTRIBUTE_RW;
    UINT8                       TempBuffer[ASSETID_SECURITY_BLOCK_SIZE];
    UINT16                      CRC16Value = 0;
    UINT8                       MFGPPFlagTemp = 0;

    //check MFG Physical Presence?
    Status = mLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, (UINT8)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC,MiscFlag), ASSETID_BYTE_SIZE, &MFGPPFlagTemp); 
    MFGPPFlagTemp &= ~BIT0;
    MFGPPFlagTemp |= (*SetMFGPPFlag & BIT0);
    Status = mLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, (UINT8)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC,MiscFlag), ASSETID_BYTE_SIZE, &MFGPPFlagTemp); 
    
    //fill NEW CRC
    Status = mLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK,0,ASSETID_SECURITY_BLOCK_SIZE,TempBuffer);
    if(!EFI_ERROR(Status))
    {
        mEfiLenovoPasswordEncode->ComputeBufferCRC(TempBuffer, (UINT32)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC,Reserved), &CRC16Value); 
        Status = mLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, (UINT8)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC, CRC16), ASSETID_WORD_SIZE, (UINT8*)&CRC16Value);
    }

    return Status;    
}

/**
    Procedure:    ChangeMFGPPFlagFromMailBox
    Description:  Change MFGPhysicalPresence Flag From MailBox
        
    @param  UINT8   *MiscFlag
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ChangeMFGPPFlagByMailBox(
    UINT8 *MiscFlag
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT8                           TempBuffer[ASSETID_BLOCK_7];
    ASSETID_MAILBOX_BLOCK_STRUC     MailBoxBlock7;
    
    //Read all Mail Box
    MemSet(&MailBoxBlock7,sizeof(ASSETID_MAILBOX_BLOCK_STRUC),0);
    Status = mLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_BLOCK_7, 0, sizeof(ASSETID_MAILBOX_BLOCK_STRUC),(UINT8*)&MailBoxBlock7);

    //check mailbox MessageID!!!    
    if(MailBoxBlock7.MFGPPPacket.MessageID != MFG_PHYS_REQ_MESSAGEID) return EFI_DEVICE_ERROR;
    
    if(MailBoxBlock7.MFGPPPacket.C2_Misc != *MiscFlag)
    {
        //Set MiscFlag !!!
        Status = SetMFGPhysicalPresenceFlag(&MailBoxBlock7.MFGPPPacket.C2_Misc);
        if(!EFI_ERROR(Status)) *MiscFlag = MailBoxBlock7.MFGPPPacket.C2_Misc;
    }
    
    //clear mailbox
    MemSet(TempBuffer, ASSETID_BLOCK_7, 0);
    Status = mLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_BLOCK_7, 0, ASSETID_MAILBOX_BLOCK_SIZE, TempBuffer);

    return Status;
}

/**
    Procedure:    AMTAutoProvisionEntryPoint
    Description:  Main Entry Point of AMTAutoProvision Module
        
    @param[in]EFI_HANDLE        ImageHandle,
    @param[in]EFI_SYSTEM_TABLE  *SystemTable
    
    @retval EFI_STATUS
    
    Notes: Here is the control flow of this function:
**/
EFI_STATUS
AMTAutoProvisionEntryPoint(
    IN EFI_HANDLE        ImageHandle,
    IN EFI_SYSTEM_TABLE  *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_EVENT                   gReadToBootEvent;
    UINTN                       VariableSize = 0;
    UINT8                       mEndofPostSetFlag = 0x01;
    UINT8                       MFG_Done = 0;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
    
	InitAmiLib(ImageHandle, SystemTable);

    Status = pBS->LocateProtocol (&gAssetIDProtocolGuid, NULL, &mLenovoAssetIDProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol (&gEfiLenovoPasswordEncodeProtocolGuid, NULL, &mEfiLenovoPasswordEncode);
    if(EFI_ERROR(Status)) return Status;
    
    //Clear SMI Mebx reset flag in ready to boot.   
    Status = CreateReadyToBootEvent(
                        TPL_CALLBACK,
                        ClearSMIMebxResetFlag,
                        NULL,
                        &gReadToBootEvent
                        );

    //Create event for boot script
    Status = CreateReadyToBootEvent(
                        TPL_CALLBACK,
                        UpdateTVTSmbiosType131Flag,
                        NULL,
                        &gReadToBootEvent
                        );
    ASSERT_EFI_ERROR(Status);
    
    CheckMFGPhysicalPresenceFlag(&mMFGPPFlag);
    
    //Modify MFG Physical Presence Flag in Block 6 according to mailbox(block 7).
    Status = ChangeMFGPPFlagByMailBox(&mMFGPPFlag);
    
    //Check end-of-post Falg!
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"EndofPostSet",
                        &gLenovoGlobalVariableGuid,
                        NULL,
                        &VariableSize,
                        &mEndofPostSetFlag
                    );
    if(EFI_ERROR(Status)) {
        mEndofPostSetFlag = 0x01;
        VariableSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"EndofPostSet",
                            &gLenovoGlobalVariableGuid,
                            EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                            VariableSize,
                            &mEndofPostSetFlag
                        );
    }
     
    //Second,check SysManuSettingWord.MFGDone.
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(!EFI_ERROR(Status)){
        Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
        if(!EFI_ERROR(Status)){
            MFG_Done = SysManuSetting.MFGDone;
        }
    }
    
    //Lenovo AMT Auto-Provision Spec 
    //.3 BIOS Support during POST
    if(MFG_Done){
        if(mMFGPPFlag){
            if(mEndofPostSetFlag == 0)
                IsSendEndofPostMsg = 0/*FALSE*/;
        }
    }else{
        if(mEndofPostSetFlag == 0)
            IsSendEndofPostMsg = 0/*FALSE*/;
    }
    
    VariableSize = sizeof(UINT8);
    Status = pRS->SetVariable(
                        L"SendEndofPostMsgIsTrue",
                        &gLenovoGlobalVariableGuid,
                        EFI_VARIABLE_BOOTSERVICE_ACCESS,
                        VariableSize,
                        &IsSendEndofPostMsg
                    );
    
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
