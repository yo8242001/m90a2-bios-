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
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Universal\AssetID\AssetIDDxe\AssetIDDxe.c   2015/9/15 13:20:11 IvanHu $
//
// $Revision: 1 $
//
// $Date:2015/9/15 13:20:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\AssetID\AssetIDDxe\AssetIDDxe.c $
//
// 2. 2016/11/10 14:26:46   IvanHu $
//
// 1. 2016/09/29 16:00:00   $
//    Initial Version.
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: AssetIDDxe.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AMIVfr.h>
#include <AssetIDLib.h>
#include <GenericVar.h>
#include <LEMTseEsa.h>
#include <LEMCommonDef.h>
#include <Setup.h>
#include <Library\LEMNvramLib.h>
#include <Library\OEMEMLib.h>
#include <Protocol\AssetIDProtocol.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_LENOVO_ASSETID_PROTOCOL *pLenovoAssetIDProtocol = NULL;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:    CalAndUpdateSecurityBlockCrc
    Description:  Calculate and Update scurity block Crc
        
    @param VOID
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CalAndUpdateSecurityBlockCrc()
{
    EFI_STATUS      Status;
    UINT8           SecurityData[ASSETID_SECURITY_BLOCK_SIZE] = {0};
    UINT16          pBeforeCrc16, pAfterCrc16;

    
    LEM_DEBUG (( DEBUG_VERBOSE, "[assetid] CalAndUpdateSecurityBlockCrc entry \n"));
    //Read Whole Security Data From AssetID 
    Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, 0, ASSETID_SECURITY_BLOCK_SIZE, (UINT8 *)&SecurityData);
    
    //Store Original CRC 
    pBeforeCrc16 = (((UINT16)SecurityData[ASSETID_SECURITY_BLOCK_SIZE-1])<<8) + (UINT16)SecurityData[ASSETID_SECURITY_BLOCK_SIZE-2];

    Status = LenovoCRC16(SecurityData, (UINT32)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC,Reserved), &pAfterCrc16);

    LEM_DEBUG (( DEBUG_VERBOSE, "  pBeforeCrc16 = %x pAfterCrc16 = %x \n",pBeforeCrc16,pAfterCrc16));
    
    if(!EFI_ERROR(Status) && (pBeforeCrc16 != pAfterCrc16)) 
    {
        Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, (UINT8)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC, CRC16), ASSETID_WORD_SIZE, (UINT8 *)&pAfterCrc16);
        if(EFI_ERROR(Status)) return Status;
    }
    
    return Status;
}

/**
    Procedure:    UpdateDataFromTSE
    Description:   
        
    @param VOID
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
UpdateDataFromTSE(VOID)
{
    EFI_STATUS          Status = EFI_SUCCESS;    
    UINTN               VariableSize;
    UINT8               PAPOffset,POPOffset;
    BOOLEAN             PAPUpdate = FALSE, POPUpdate = FALSE;
    AMITSESETUP	        AMITSESetupVar;
    ASSETID_SECURITY_BLOCK_STRUC    SecurityCrcBlock;
    
    //1. Get AMITSESetup Variable
    MemSet(&AMITSESetupVar, sizeof(AMITSESETUP), 0x00);
	VariableSize = sizeof(AMITSESETUP);
	Status = pRS->GetVariable(L"AMITSESetup",
	                          &gAmiTseSetupVarGuid,
	                          NULL,
	                          &VariableSize,
	                          &AMITSESetupVar);
	if(EFI_ERROR(Status)) return Status;
	
    //Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, ASSETID_SECURITY_BLOCK_SIZE-2, ASSETID_WORD_SIZE, (UINT8*)&CrcValue);
    //if(EFI_ERROR(Status)) return Status;
	
    //2. Read PAP and POP from AssetID Memory
    PAPOffset = (UINT8)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC,PAPHashData[0]);
    POPOffset = (UINT8)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC,POPHashData[0]);
    
    Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, PAPOffset, ASSETID_PW_LENGTH, (UINT8 *)&SecurityCrcBlock.PAPHashData);
    if(EFI_ERROR(Status)) return Status;
    	
    Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, POPOffset, ASSETID_PW_LENGTH, (UINT8 *)&SecurityCrcBlock.POPHashData);
    if(EFI_ERROR(Status)) return Status;
    
    //3. Compare and Copy PAP and POP to AssetID buffer
    if(MemCmp((VOID *)&SecurityCrcBlock.PAPHashData[0], (VOID *)&AMITSESetupVar.AdminPassword[0], ASSETID_PW_LENGTH))
    {
        MemCpy((VOID *)&SecurityCrcBlock.PAPHashData[0], (VOID *)&AMITSESetupVar.AdminPassword[0], ASSETID_PW_LENGTH);    //first 7 byte
        PAPUpdate = TRUE;
    }
    if(MemCmp((VOID *)&SecurityCrcBlock.POPHashData[0], (VOID *)&AMITSESetupVar.UserPassword[0], ASSETID_PW_LENGTH)) 
    {
        MemCpy((VOID *)&SecurityCrcBlock.POPHashData[0], (VOID *)&AMITSESetupVar.UserPassword[0], ASSETID_PW_LENGTH);    //first 7 byte
        POPUpdate = TRUE;
    }

    //4. Save PAP to AssetID
    if(PAPUpdate) 
    	Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, PAPOffset, ASSETID_PW_LENGTH, (UINT8 *)&SecurityCrcBlock.PAPHashData[0]);
   
    //5. Save POP to AssetID
    if(POPUpdate) 
    	Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, POPOffset, ASSETID_PW_LENGTH, (UINT8 *)&SecurityCrcBlock.POPHashData[0]);
    
    //6. Calculate and Update CRC If Need
    if(PAPUpdate || POPUpdate)
    {
    	Status = CalAndUpdateSecurityBlockCrc();	
    }
    
    return Status;
}

/**
    Procedure:    CheckMailboxBlockCrc
    Description:  Check Block 7 CRC or Reset Block7
        
    @param VOID
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CheckMailboxBlockCrc(VOID)
{
    EFI_STATUS          Status = EFI_SUCCESS;   
    UINTN               VariableSize;
    UINT8               CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2 + ASSETID_PW_LENGTH];
    UINT8               MessageIDTemp = 0;
    UINT8               TempBuffer[ASSETID_MAILBOX_BLOCK_SIZE];
    UINT8               InvalidMailBoxFlag = 0;
    UINT16              CRC16Value = 0;
    EFI_GUID            gAMITSESetupGuid = AMITSESETUP_GUID;
    AMITSESETUP         AMITSESetupVar;
    ASSETID_MAILBOX_BLOCK_STRUC    MailBoxPacket;
    UINT8               *bTemp8 = NULL;
    UINT8               i = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[assetid] CheckMailboxBlockCrc entry \n"));
    
    //check Message ID
    Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_MAILBOX_BLOCK, 0, ASSETID_BYTE_SIZE, &MessageIDTemp);
    if(EFI_ERROR(Status) || (MessageIDTemp == 0x00) || (MessageIDTemp == 0xff)) return Status;        
    
    //Read all Mail Box
    MemSet(&MailBoxPacket, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), 0);
    Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_MAILBOX_BLOCK, 0, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), (UINT8 *)&MailBoxPacket);
    if(!EFI_ERROR(Status))
    {
        bTemp8 = (UINT8 *)&MailBoxPacket;
        for(i = 0; i < sizeof(ASSETID_MAILBOX_BLOCK_STRUC); i++)
        {
            if((i != 0) && (i % 16 == 0)) LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
            LEM_DEBUG (( DEBUG_VERBOSE, "%02X ",bTemp8[i]));
        }
        
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  MailBoxPacket MessageID = %x \n",MailBoxPacket.MailboxCommon.MessageID));
    LEM_DEBUG (( DEBUG_VERBOSE, "  MailBoxPacket ValidationCRC = %x \n",MailBoxPacket.MailboxCommon.ValidationCRC));
    
    //check CRC first
    MemSet(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE-2 + ASSETID_PW_LENGTH , 0x00);
    MemCpy(CRCBuffer, &MailBoxPacket, ASSETID_MAILBOX_BLOCK_SIZE-2);        

    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable(L"AMITSESetup",
                              &gAMITSESetupGuid,
                              NULL,
                              &VariableSize,
                              &AMITSESetupVar);
    
    if(!EFI_ERROR(Status) && (AMITSESetupVar.AdminPassword[0] != 0)) 
    {
        MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2], AMITSESetupVar.AdminPassword, ASSETID_PW_LENGTH);
    } 
    else if(!EFI_ERROR(Status) && (AMITSESetupVar.UserPassword[0] != 0)) 
    {
        MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2], AMITSESetupVar.UserPassword, ASSETID_PW_LENGTH);
    } 
    else 
    {
        MemSet(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2], ASSETID_PW_LENGTH, 0x00);
    }

    LenovoCRC16(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE-2 + ASSETID_PW_LENGTH, &CRC16Value);
    LEM_DEBUG (( DEBUG_VERBOSE, "  CRC16Value = %x \n",CRC16Value));
    
    //check mailbox CRC value,and the request statue is not status now!!!
    if(MailBoxPacket.MailboxCommon.ValidationCRC != CRC16Value) 
    {
        InvalidMailBoxFlag = 1; 
        VariableSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"InvalidMailBox",
                                  &gLenovoGlobalVariableGuid,
                                  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                                  VariableSize,
                                  &InvalidMailBoxFlag);
        LEM_DEBUG (( DEBUG_VERBOSE, "  InvalidMailBox \n"));
        
        //clear mailbox
        MemSet(TempBuffer, ASSETID_MAILBOX_BLOCK_SIZE, 0x0);
        Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_MAILBOX_BLOCK, 0, ASSETID_MAILBOX_BLOCK_SIZE, TempBuffer);
    }
    
    return Status;
}

/**
    Procedure:    CheckSecurityBlockCrc
    Description:  Check Block 6 CRC or Reset Block6
        
    @param VOID
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CheckSecurityBlockCrc(VOID)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINTN               VarSize;   
    UINT8               TempBuffer[ASSETID_SECURITY_BLOCK_SIZE] = {0};
    UINT8               SysSecuritycrcErrorFlag = 0;
    UINT16              PreviousCrc = 0,CalculativeCrc = 0;
    UINT8               i = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[assetid] CheckSecurityBlockCrc entry \n"));
    
    MemSet(TempBuffer, ASSETID_SECURITY_BLOCK_SIZE, 0);   
    
    Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, 0, ASSETID_SECURITY_BLOCK_SIZE, TempBuffer);
    if(!EFI_ERROR(Status))
    {
        for(i = 0; i < ASSETID_SECURITY_BLOCK_SIZE; i++)
        {
            if((i != 0) && (i % 16 == 0)) LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
            LEM_DEBUG (( DEBUG_VERBOSE, "%02X ",TempBuffer[i]));
        }
        
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
    }
    else
    {
        return Status;
    }
    
    Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, (UINT8)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC, CRC16), ASSETID_WORD_SIZE, (UINT8 *)&PreviousCrc);
    if(PreviousCrc == 0xffff) return Status;
    
    Status = LenovoCRC16(TempBuffer, (UINT32)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC,Reserved), &CalculativeCrc);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  PreviousCrc = %x CalculativeCrc = %x \n",PreviousCrc,CalculativeCrc));
    
    if(PreviousCrc != CalculativeCrc ) 
    {   	
        SysSecuritycrcErrorFlag = 1;   
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"SysSecuritycrcError",
                                  &gLenovoGlobalVariableGuid,
                                  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                                  VarSize,
                                  &SysSecuritycrcErrorFlag); 

        MemSet(TempBuffer, ASSETID_SECURITY_BLOCK_SIZE, 0x0);
        Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, 0, ASSETID_SECURITY_BLOCK_SIZE, TempBuffer);
    }
    
    return Status;
}

/**
    Procedure:    CheckAssetIDStatusFirst
    Description:  Check Block 6 CRC or Reset Block6
        
    @param VOID
    
    @retval VOID
    
**/
EFI_STATUS
CheckAssetIDStatusFirst()
{
	EFI_STATUS    Status = EFI_SUCCESS;
    UINTN         VarSize;  
    UINT8         AssetIDBadsStatusErrorFlag = 0;

    Status = pLenovoAssetIDProtocol->CheckAssetIDStatus();
      
    if(EFI_ERROR(Status))
    {
    	AssetIDBadsStatusErrorFlag = 1;   
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"AssetIDBadStatusError",
                                  &gLenovoGlobalVariableGuid,
                                  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                  VarSize,
                                  &AssetIDBadsStatusErrorFlag); 
        return Status;
    }
    
    return Status;
}

/**
    Procedure:    AssetIDDxeMain
    Description:  
        
    @param VOID
    
    @retval EFI_STATUS
    
**/
EFI_STATUS AssetIDDxeMain()
{
    EFI_STATUS    Status = EFI_SUCCESS;
    
    
    //1. Check status locate protocols
    Status = pBS->LocateProtocol (&gAssetIDProtocolGuid, NULL, &pLenovoAssetIDProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    //2. Check status
    Status = CheckAssetIDStatusFirst();
    
    //3. Check block6
    Status = CheckSecurityBlockCrc();
    
    //4. Check block7
    Status = CheckMailboxBlockCrc();
    
    //5. Update Tse
    Status = UpdateDataFromTSE();
    
    return Status;
}

/**
    Procedure:    AssetIDDxeEntry
    Description:  Entry point
        
    @param[in]EFI_HANDLE       ImageHandle,
    @param[in]EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS AssetIDDxeEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = AssetIDDxeMain();
    
    return Status;
}
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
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

