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
// $Header: \LenovoPkg\Universal\AMTAutoProvision\534D3320.c     09/02/06 3:54p $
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
// Name: 534D3320.c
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
#include <Protocol\SmmSwDispatch2.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <AMIVfr.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Library\OEMEMLib.h>
#include <GenericVar.h>
#include <Protocol\AssetIDProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
#include <Library\AmiBufferValidationLib.h>
#endif


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_LENOVO_ASSETID_PROTOCOL  *gAssetIdSmmProtocol = NULL;
EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL  *gEfiLenovoPasswordEncodeSmmProtocol = NULL;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

/**
    Procedure:    LenovoSetMFGPhysPresPacket
    Description:  Register SwSmi
        
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LenovoSetMFGPhysPresPacket(
    IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
	UINTN                   i = 0;
    UINT8                   *InputBuffer;
    UINTN                   VariableSize;
    UINT32                  CpuDS, CpuESI,CpuEDI;
    UINT8                   PWBuffer[LEM_PASSWORD_LENGTH]; 
    UINT16                  CRC16Value = 0;
    UINT8                   BlockAttribute;  
    UINT8                   CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH]; 
    CHAR16                  Temp[SETUP_PASSWORD_LENGTH]; //because default length is 128 bytes (ASCII type), So SETUP_PASSWORD_LENGTH<=128/2
    AMITSESETUP             AMITSESetupVar;
    ASSETID_MAILBOX_BLOCK_STRUC   MailBoxStruct;
    
    //check MAILBOX Status; if lock, return;
    BlockAttribute = ASSETID_ATTRIBUTE_LOCK;
	Status = gAssetIdSmmProtocol->GetAssetIDAttribute(ASSETID_BLOCK_7, &BlockAttribute);
	if(EFI_ERROR(Status) || BlockAttribute == ASSETID_ATTRIBUTE_LOCK)
	{	
	    pOemSwSmiCpuState->RegEAX = BIT31; //Error bit
        return EFI_UNSUPPORTED;
	}

    //Get PAP
    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable (L"AMITSESetup",
                               &gAmiTseSetupVarGuid,
                               NULL,
                               &VariableSize,
                               &AMITSESetupVar);
    
    if(!EFI_ERROR(Status) && CmpBufferData(AMITSESetupVar.AdminPassword,LEM_PASSWORD_LENGTH,0) == FALSE)
    {
        CpuESI = pOemSwSmiCpuState->RegESI;
        CpuDS = pOemSwSmiCpuState->RegDS;
        CpuEDI = pOemSwSmiCpuState->RegEDI;
        
        InputBuffer =  (UINT8*)CpuESI;
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
        Status = AmiValidateMemoryBuffer((VOID*)InputBuffer, sizeof(CHAR16)*SETUP_PASSWORD_LENGTH);
        if (EFI_ERROR(Status)){
            pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT31);
            return EFI_SECURITY_VIOLATION;
        }
#endif
        //InputBuffer length is 128 bytes (ASCII type)!!!(use SETUP_PASSWORD_LENGTH 64 )
        MemSet(Temp, sizeof(CHAR16)*SETUP_PASSWORD_LENGTH, 0 ); 
        for(i=0;i<SETUP_PASSWORD_LENGTH;i++)
            MemCpy(&(Temp[i]),&(InputBuffer[i]),1);
        
        //use Lenovo SMM TABLE!
        MemSet(PWBuffer, LEM_PASSWORD_LENGTH, 0);
        Status = gEfiLenovoPasswordEncodeSmmProtocol->EfiLenovoPapPopEncode(Temp, sizeof(CHAR16)*SETUP_PASSWORD_LENGTH, PWBuffer, LEM_PASSWORD_LENGTH);
        if(!EFI_ERROR(Status)) 
        {
            MemSet(Temp, sizeof(CHAR16)*SETUP_PASSWORD_LENGTH, 0 ); 
            MemCpy(Temp, PWBuffer, (sizeof(CHAR16)*SETUP_PASSWORD_LENGTH < LEM_PASSWORD_LENGTH) ? sizeof(CHAR16)*SETUP_PASSWORD_LENGTH : LEM_PASSWORD_LENGTH);
        }
        
        //check the input PAP is right?
        if(MemCmp(Temp, AMITSESetupVar.AdminPassword, LEM_PASSWORD_LENGTH))
        {
            pOemSwSmiCpuState->RegEAX = BIT31; //Error bit           
            return EFI_DEVICE_ERROR;
        }
    } 
    else
    {
        MemSet(PWBuffer,LEM_PASSWORD_LENGTH,0);        
    }
    
    //FILL MAILBOX data
    MemSet(&MailBoxStruct,sizeof(ASSETID_MAILBOX_BLOCK_STRUC),0);
    MailBoxStruct.MFGPPPacket.MessageID = MFG_PHYS_REQ_MESSAGEID;//0x42    
    MailBoxStruct.MFGPPPacket.C2_Misc = (CpuEDI & BIT0);
    MemCpy(MailBoxStruct.MFGPPPacket.Cur_PAP, PWBuffer, LEM_PASSWORD_LENGTH);
    
	//check CRC first
    MemSet(CRCBuffer,ASSETID_MAILBOX_BLOCK_SIZE - 2 + LEM_PASSWORD_LENGTH,0x00);
    MemCpy(CRCBuffer,&MailBoxStruct,ASSETID_MAILBOX_BLOCK_SIZE - 2);        
    
	VariableSize = sizeof(AMITSESETUP);
	Status = pRS->GetVariable(L"AMITSESetup",
	                          &gAmiTseSetupVarGuid,
	                          NULL,
	                          &VariableSize,
	                          &AMITSESetupVar);
	
    if(!EFI_ERROR(Status) && CmpBufferData(AMITSESetupVar.AdminPassword,LEM_PASSWORD_LENGTH,0) == FALSE) {
        MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], AMITSESetupVar.AdminPassword,ASSETID_PW_LENGTH);
    } else if ((!EFI_ERROR(Status) && CmpBufferData(AMITSESetupVar.UserPassword,LEM_PASSWORD_LENGTH,0) == FALSE)) {
        MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], AMITSESetupVar.UserPassword,ASSETID_PW_LENGTH);
    } else {
        MemSet(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], ASSETID_PW_LENGTH,0x00);
    }
    
    gEfiLenovoPasswordEncodeSmmProtocol->ComputeBufferCRC(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH, &CRC16Value); 
    
    MailBoxStruct.MFGPPPacket.ValidationCRC = CRC16Value;
    
    Status = gAssetIdSmmProtocol->WriteAssetIDData(ASSETID_BLOCK_7, 0, ASSETID_MAILBOX_BLOCK_SIZE, (UINT8*)&MailBoxStruct);
    if(EFI_ERROR(Status))
    {
        pOemSwSmiCpuState->RegEAX = BIT31; //Error bit             
        return EFI_DEVICE_ERROR;
    }
    
    //Set MAILBOX status lock.
    BlockAttribute = ASSETID_ATTRIBUTE_LOCK;
	Status = gAssetIdSmmProtocol->SetAssetIDAttribute(ASSETID_BLOCK_7,&BlockAttribute);
    //if(!EFI_ERROR(Status)) {
	//    Status = gAssetIdSmmProtocol->SetAssetIDAttribute(ASSETID_BLOCK_7);
    //    Status = gAssetIdSmmProtocol->SetAssetIDAttribute(ASSETID_BLOCK_7,&BlockAttribute);
    //}
	if(EFI_ERROR(Status) || BlockAttribute != ASSETID_ATTRIBUTE_LOCK)
	{	
	    pOemSwSmiCpuState->RegEAX = BIT31; //Error bit
        return EFI_DEVICE_ERROR;
	}
	
	pOemSwSmiCpuState->RegEAX = 0;
    return EFI_SUCCESS;
}

/**
    Procedure:    InSmmFunction
    Description:  In SMM Function for SmiFlash SMM driver.
        
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
InSmmFunction(
  EFI_HANDLE        ImageHandle, 
  EFI_SYSTEM_TABLE  *SystemTable
)
{
	EFI_STATUS	        Status = EFI_SUCCESS;
	EFI_HANDLE	        Handle;
	EFI_OEM_SWSMI_DISPATCH_PROTOCOL     *pOemSwSmiDispatchProtocol = NULL;
    EFI_OEM_SWSMI_DISPATCH_CONTEXT      BiosSwSmiContext = { \
                                            SetMFGPPFlag_SW_SMI_VALUE,
                                            OemSwSmiValueWidthDword ,
                                            LenovoSetMFGPhysPresPacket};
    
	Status = InitAmiSmmLib( ImageHandle, SystemTable );
	
	Status = pSmst->SmmLocateProtocol(&gEfiOemSwSmiDispatchProtocolGuid, NULL, &pOemSwSmiDispatchProtocol);
	if(EFI_ERROR(Status)) return Status;
	
	Status = pSmst->SmmLocateProtocol(&gAssetIDSmmProtocolGuid, NULL, &gAssetIdSmmProtocol);
	if(EFI_ERROR(Status)) return Status;
	
    Status = pSmst->SmmLocateProtocol(&gEfiLenovoPasswordEncodeSmmProtocolGuid, NULL, &gEfiLenovoPasswordEncodeSmmProtocol);
    if(EFI_ERROR(Status)) return Status;
	
    //register Swsmi
    Status = pOemSwSmiDispatchProtocol->Register(pOemSwSmiDispatchProtocol,
                                                 &BiosSwSmiContext,
                                                 &Handle);
    
    return Status;
}

/**
    Procedure:    BiosSwSmi534D3320EntryPoint
    Description:   
        
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS BiosSwSmi534D3320EntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{
    InitAmiLib(ImageHandle,SystemTable);

    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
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
