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
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\Universal\SwSmi\BiosSwSmi\534D0240\RWAssetIdEeprom.c   2013/12/16 10:28:09  DerekLun $
//
// $Revision: 1 $
//
// $Date:2013/12/16 10:28:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log: \Universal\SwSmi\BiosSwSmi\534D0240\RWAssetIdEeprom.c $
//
// 1. 2013/12/16 10:28:22	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: RWAssetIdEeprom.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <AmiSmm.h>
#include <AssetIDLib.h>
#include <AMIVfr.h>
#include <Protocol\SmmBase.h>
#include <Protocol\SmmSwDispatch.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Library\OEMEMLib.h>
#include <Protocol\AssetIDProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include "SwSmi534D0240.h"
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
#include <Library\AmiBufferValidationLib.h>
#endif

#ifndef MFG_PHYS_REQ_MESSAGEID
#define MFG_PHYS_REQ_MESSAGEID 0x42
#endif
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_LENOVO_ASSETID_PROTOCOL  *gAssetIdSmmProtocol;
extern EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL  *gEfiLenovoPasswordEncodeSmmProtocol;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:   RWAssetIdEeprom
    Description: This SMI is used to read data from EEPROM or write data to EEPROM.
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
            
**/
EFI_STATUS
RWAssetIdEeprom(
    IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
    )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT8                       i = 0, IsWrite, Offset, BlockNumber, ByteCount, BlockAttribute;
    UINT8                       *pBufferInput = NULL;
    EFI_GUID                    gAMITSESetupGuid = AMITSESETUP_GUID;
    AMITSESETUP                 AMITSESetupVar;
    UINTN                       VariableSize;
    UINT16                      CRC16Value = 0;
    UINT8                       CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH];
    ASSETID_MAILBOX_BLOCK_STRUC         *BufferInput = NULL;
    UINT8                               BufferLen = sizeof(ASSETID_MAILBOX_BLOCK_STRUC);
    MAILBOX_MFGPP_PACKET_OLD            *MfgPPMailBoxOld = NULL;
    ASSETID_MAILBOX_BLOCK_STRUC_HEADR   *MailBoxHdr = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] RWAssetIdEeprom entry \n" )) ;
    
    IsWrite = (UINT8)((pOemSwSmiCpuState->RegECX)&0x000000FF); //Read or Write
    ByteCount = (UINT8)(((pOemSwSmiCpuState->RegECX)>>8)&0x000000FF); //Number of bytes to read/write
    Offset = (UINT8)(((pOemSwSmiCpuState->RegECX)>>16)&0x000000FF); //Address of byte within the block to read/write
    BlockNumber = (UINT8)(((pOemSwSmiCpuState->RegECX)>>24)&0x000000FF); //Block number to read/write
    
    pBufferInput = (UINT8*)(pOemSwSmiCpuState->RegESI);
    
    if(((IsWrite != 0) && (IsWrite != 1)) || \
        (ByteCount > 0x80) || \
        (Offset > 0x7f) || \
        ((Offset + ByteCount) > 0x80) || \
        (BlockNumber > ASSETID_BLOCK_7))
    {
            Status = EFI_INVALID_PARAMETER;
            pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
            return Status;
    }
    
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
    Status = AmiValidateMemoryBuffer((VOID*)pBufferInput, ByteCount);
    if (EFI_ERROR(Status)){
        pOemSwSmiCpuState->RegEAX |= BIT2 ;
        return EFI_SECURITY_VIOLATION;
    }
#endif
    
    //Get block protection status.
    Status = gAssetIdSmmProtocol->GetAssetIDAttribute(BlockNumber, &BlockAttribute);
    if(EFI_ERROR(Status)) 
    {
        Status = EFI_DEVICE_ERROR;
        pOemSwSmiCpuState->RegEAX |= (BIT4 | BIT30);
        return Status;
    }
    else if(BlockAttribute == ASSETID_ATTRIBUTE_LOCK)
    {
        Status = EFI_DEVICE_ERROR;
        pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
        return Status; //block locked
    }
    
    //check read or write
    if((IsWrite == 0) && (BlockAttribute != ASSETID_ATTRIBUTE_LOCK))
    {
        //read
        MemSet(pBufferInput,ByteCount,0x00);
        
        Status = gAssetIdSmmProtocol->ReadAssetIDData(BlockNumber, Offset, ByteCount ,pBufferInput);
        
    }
    else if((IsWrite == 1) && (BlockAttribute == ASSETID_ATTRIBUTE_RW))
    {
        //write 
        if(BlockNumber == ASSETID_BLOCK_7)
        {
#if defined(LEM_DEBUG_ENABLE) && LEM_DEBUG_ENABLE
            LEM_DEBUG (( DEBUG_VERBOSE , "  Write MailBox, tool input buffer \n")) ;
            for(i = 0; i < ByteCount; i++)
            {
                if(i && (i%16 == 0) ) LEM_DEBUG (( DEBUG_VERBOSE , "\n" )) ;
                LEM_DEBUG (( DEBUG_VERBOSE , "%02x ",pBufferInput[i] )) ;
            }
            LEM_DEBUG (( DEBUG_VERBOSE , "\n" )) ;
#endif
            
            LEM_DEBUG (( DEBUG_VERBOSE , "Old MfgPP Size = %x , ByteCount = %x \n", sizeof(MAILBOX_MFGPP_PACKET_OLD), ByteCount)) ;//40 //40

            Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, BufferLen, &BufferInput);
            if(EFI_ERROR(Status))
            {
                pOemSwSmiCpuState->RegEAX |= 0x80000000;
                return Status;
            }
            MemSet(BufferInput, BufferLen, 0x00);
            
            MailBoxHdr = (ASSETID_MAILBOX_BLOCK_STRUC_HEADR *)pBufferInput;
            if(MailBoxHdr->MessageID == MFG_PHYS_REQ_MESSAGEID)
            {
                if(ByteCount == sizeof(MAILBOX_MFGPP_PACKET_OLD))
                {
                    MfgPPMailBoxOld = (MAILBOX_MFGPP_PACKET_OLD *)pBufferInput;
                }
            }
            
            if(ByteCount == BufferLen)
            {
                LEM_DEBUG (( DEBUG_VERBOSE , " input buffer equal to ASSETID_MAILBOX_BLOCK_STRUC \n" ));
                MemCpy(BufferInput, pBufferInput, ByteCount);
            }
            else
            {
                LEM_DEBUG (( DEBUG_VERBOSE , "input buffer not equal to ASSETID_MAILBOX_BLOCK_STRUC \n" )) ;
                LEM_DEBUG (( DEBUG_VERBOSE , "MessageID = %x \n",MailBoxHdr->MessageID )) ;
                
                if(MfgPPMailBoxOld != NULL)
                {
                    BufferInput->MFGPPPacket.MessageID = MfgPPMailBoxOld->MessageID;//
                    BufferInput->MFGPPPacket.C2_Misc = MfgPPMailBoxOld->C2_Misc;
                }
                else
                {
                    LEM_DEBUG (( DEBUG_VERBOSE , "  others  \n" )) ;
                    MemCpy(BufferInput, pBufferInput, ByteCount);
                }
            }
            
            MemSet(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH, 0x00);
            MemCpy(CRCBuffer,(UINT8*)BufferInput, (ByteCount >= ASSETID_MAILBOX_BLOCK_SIZE) ? (ASSETID_MAILBOX_BLOCK_SIZE - 2) : ByteCount);
            
            VariableSize = sizeof(AMITSESETUP);
            Status = pRS->GetVariable( L"AMITSESetup",
                              &gAMITSESetupGuid,
                              NULL,
                              &VariableSize,
                              &AMITSESetupVar );
            if(!EFI_ERROR(Status) && CmpBufferData(AMITSESetupVar.AdminPassword,ASSETID_PW_LENGTH,0) == FALSE)
            {
                MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], AMITSESetupVar.AdminPassword,ASSETID_PW_LENGTH);
            }
            else if ((!EFI_ERROR(Status) && CmpBufferData(AMITSESetupVar.UserPassword,ASSETID_PW_LENGTH,0) == FALSE))
            {
                MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], AMITSESetupVar.UserPassword,ASSETID_PW_LENGTH);
            }
            else
            {
                MemSet(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], ASSETID_PW_LENGTH,0x00);
            }

            gEfiLenovoPasswordEncodeSmmProtocol->ComputeBufferCRC(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH, &CRC16Value);
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] CRC16Value = %x \n" ,CRC16Value));//C49C
            
            BufferInput->MailboxCommon.ValidationCRC = CRC16Value;
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] ValidationCRC = %x \n" ,BufferInput->MailboxCommon.ValidationCRC ));
        }
        
#if defined(LEM_DEBUG_ENABLE) && LEM_DEBUG_ENABLE
            LEM_DEBUG (( DEBUG_VERBOSE , "  proceed WriteAssetIDData \n")) ;
            for(i = 0; i < BufferLen; i++)
            {
                if(i && (i%16 == 0) ) LEM_DEBUG (( DEBUG_VERBOSE , "\n" )) ;
                LEM_DEBUG (( DEBUG_VERBOSE , "%02x ",BufferInput[i] )) ;
            }
            LEM_DEBUG (( DEBUG_VERBOSE , "\n" )) ;
#endif
        Status = gAssetIdSmmProtocol->WriteAssetIDData(BlockNumber, Offset, BufferLen, (UINT8*)BufferInput);
    }
    
    if(EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= 0x80000000;
    
    return Status;
}



//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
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
