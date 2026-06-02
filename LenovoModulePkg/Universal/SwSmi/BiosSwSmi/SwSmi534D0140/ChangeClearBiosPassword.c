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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <AmiSmm.h>
#include <Setup.h>
#include <GenericVar.h>
#include <AMIVfr.h>
#include <Protocol\SmmBase.h>
#include <Protocol\SmmSwDispatch.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Include\AssetIDLib.h>
#include <Library\OEMEMLib.h>
#include <Protocol\AssetIDProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
#include <Library\AmiBufferValidationLib.h>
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
    Procedure:   ChangeClearBiosPassword
    Description: Change or clear bios password

    @param[in][out]EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
    
    @retval EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
            
**/
EFI_STATUS
ChangeClearBiosPassword(
    IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
//#if defined AssetIDChangePassword_SUPPORT && AssetIDChangePassword_SUPPORT == 1
    UINT8                       BlockAttribute; 
    UINT8                       ReqType = 0;
    UINT8                       CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2 + PW_ASSETID_LENGTH]; 
    UINTN                       i;
    UINTN                       VariableSize;
    UINT16                      CRC16Value = 0;
    UINT32                      Attributes = 0;
    UINT32                      CpuESI; 
    EFI_GUID                    gAMITSESetupGuid = AMITSESETUP_GUID;
    AMITSESETUP                 AMITSESetupVar;
    ASSETID_MAILBOX_BLOCK_STRUC MailBoxStruct;
    ASSETID_MAILBOX_BLOCK_STRUC *pMailBoxStructTemp = NULL;
    SETUP_DATA                  SetupData;
    EFI_GUID                    gSetupGuid = SETUP_GUID;
    BOOLEAN                     MailBoxUpdatePapPopOneCycle = FALSE;
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
    UINT8                       *DataBuffer = NULL;

    CpuESI = pOemSwSmiCpuState->RegESI;
    DataBuffer = (UINT8*)CpuESI;
    Status = AmiValidateMemoryBuffer((VOID*)DataBuffer, sizeof(ASSETID_MAILBOX_BLOCK_STRUC));
    if (EFI_ERROR(Status)){
        pOemSwSmiCpuState->RegEAX |= BIT2 ;
        return EFI_SECURITY_VIOLATION;
    }
#endif
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] ChangeClearBiosPassword entry \n" )) ;
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable (L"Setup", &gSetupGuid, NULL, &VariableSize, &SetupData);
    if(EFI_ERROR(Status))
    {
        pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30); //Error bit
        goto _ChangeClearBiosPasswordErrorExit;
    }
    
    Status = gAssetIdSmmProtocol->CheckAssetIDStatus();
    LEM_DEBUG (( DEBUG_VERBOSE , "  CheckAssetIDStatus %r \n",Status )) ;
    if(EFI_ERROR(Status) || (SetupData.PasswordChangeTime && SetupData.CustomPasswordMode))
    {
        //FILL data from app
        MemSet(&MailBoxStruct, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), 0);
        CpuESI = pOemSwSmiCpuState->RegESI;
        MemCpy(&MailBoxStruct, (UINT8*)CpuESI, sizeof(ASSETID_MAILBOX_BLOCK_STRUC));
        
        ReqType = MailBoxStruct.MailboxPassword.ReqType & (~0x80); //mask bit 7 ,it is use for user set new password and need to popup a post windows
        LEM_DEBUG (( DEBUG_VERBOSE , "  Runtime block7 ReqType is %x \n",ReqType));
        LEM_DEBUG (( DEBUG_VERBOSE , "  MailBoxStruct.MessageId is %x \n",MailBoxStruct.MailboxPassword.MessageId));
        
        //check input parements: MessageId and ReqType.
        if((MailBoxStruct.MailboxPassword.MessageId != 
#if defined AssetIDChangePassword_SUPPORT && AssetIDChangePassword_SUPPORT == 1
            CHANGE_PASSWORD_MESSAGEID
#else
            0x10
#endif
            ) || ((ReqType != 0x01) && (ReqType != 0x02) && (ReqType != 0x03)))
        {
            pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30); //Error bit
            goto _ChangeClearBiosPasswordErrorExit;
        }
        
        VariableSize = sizeof(AMITSESETUP);
        Status = pRS->GetVariable(L"AMITSESetup",
                                  &gAMITSESetupGuid,
                                  &Attributes,
                                  &VariableSize,
                                  &AMITSESetupVar);
        LEM_DEBUG (( DEBUG_VERBOSE , "  Status of GetVariable AMITSESetup 1 is %r \n",Status));
        if(EFI_ERROR(Status))
        {
            pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30); //Error bit
            goto _ChangeClearBiosPasswordErrorExit;
        }
        else
        {
            if(!(EFI_ERROR(Status)) && ((ReqType & 0x01) == 0x01))
            {
                MemCpy(AMITSESetupVar.AdminPassword, MailBoxStruct.MailboxPassword.NewAdminPass, ASSETID_PW_LENGTH);
            }
            
            if(!(EFI_ERROR(Status)) && ((ReqType & 0x02) == 0x02)) 
            {        
                MemCpy(AMITSESetupVar.UserPassword, MailBoxStruct.MailboxPassword.NewPop, ASSETID_PW_LENGTH);
            }
        }
        
        Status = pRS->SetVariable(L"AMITSESetup",
                                  &gAMITSESetupGuid,
                                  Attributes,
                                  VariableSize,
                                  &AMITSESetupVar);
        LEM_DEBUG (( DEBUG_VERBOSE , "  Status of GetVariable AMITSESetup 2 is %r \n",Status));
        
        if(EFI_ERROR(Status))
        {
            pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30); //Error bit
        }
        goto _ChangeClearBiosPasswordErrorExit;
    }
    
    //Get current MailBox
    Status = gAssetIdSmmProtocol->ReadAssetIDData(ASSETID_BLOCK_7, 0, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), (UINT8 *)&MailBoxStruct);
    //is CHANGE_PASSWORD_MESSAGEID
    if(!EFI_ERROR(Status))
    {
        if( (MailBoxStruct.SwsmiPackage.MessageID) ==
                
    #if defined AssetIDChangePassword_SUPPORT && AssetIDChangePassword_SUPPORT == 1
                CHANGE_PASSWORD_MESSAGEID
    #else
                0x10
    #endif
        )
        {
            MailBoxUpdatePapPopOneCycle = TRUE;
            
            BlockAttribute = ASSETID_ATTRIBUTE_RW;
            Status = gAssetIdSmmProtocol->SetAssetIDAttribute(ASSETID_BLOCK_7, &BlockAttribute);
            LEM_DEBUG (( DEBUG_VERBOSE , "[SR TOOL] MailBoxUpdatePapPopOneCycle, Set AssetID MailBox attributes to RW %r \n" ,Status )) ;
        }
    }
    
    //check MAILBOX Status; if lock, return;
    BlockAttribute = ASSETID_ATTRIBUTE_LOCK;
    Status = gAssetIdSmmProtocol->GetAssetIDAttribute(ASSETID_BLOCK_7, &BlockAttribute);
    LEM_DEBUG (( DEBUG_VERBOSE , "[SR TOOL] The AssetID MailBox attributes is %a \n" ,
            (BlockAttribute==ASSETID_ATTRIBUTE_LOCK)?"Lock":
            (BlockAttribute==ASSETID_ATTRIBUTE_RW)?"RW":"RO" )) ;
    if(EFI_ERROR(Status) || BlockAttribute != ASSETID_ATTRIBUTE_RW)
    {
        pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30); //Error bit
        goto _ChangeClearBiosPasswordErrorExit;
    }
    
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), &pMailBoxStructTemp);
    if(EFI_ERROR(Status))
    {
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30); //Error bit   
        goto _ChangeClearBiosPasswordErrorExit;
    }
    
    //init MAILBOX data
    if(MailBoxUpdatePapPopOneCycle == FALSE)
    {
        MemSet(&MailBoxStruct, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), 0);
    }
    
    CpuESI = pOemSwSmiCpuState->RegESI;
    MemCpy((UINT8*)pMailBoxStructTemp, (UINT8*)CpuESI, sizeof(ASSETID_MAILBOX_BLOCK_STRUC));
    
    ReqType = pMailBoxStructTemp->MailboxPassword.ReqType & (~0x80); //mask bit 7 ,it is use for user set new password and need to popup a post windows
    
    //check input parements: MessageId and ReqType.
    if ((pMailBoxStructTemp->MailboxPassword.MessageId != 
#if defined AssetIDChangePassword_SUPPORT && AssetIDChangePassword_SUPPORT == 1
            CHANGE_PASSWORD_MESSAGEID
#else
            0x10
#endif
            ) ||  \
    ((ReqType != 0x01) && (ReqType != 0x02) && (ReqType != 0x03)))
    {
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30); //Error bit  
        goto _ChangeClearBiosPasswordErrorExit;
    }
    
    //check input parements: reserved data.
    for(i=0;i<ASSETID_PASSWORD_RESERVED_SIZE;i++) 
    {
        if(pMailBoxStructTemp->MailboxPassword.Reserved[i] != 0x00) 
        {
            pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30); //Error bit   
            goto _ChangeClearBiosPasswordErrorExit;
        }
    }
    
    
    MailBoxStruct.MailboxPassword.MessageId = pMailBoxStructTemp->MailboxPassword.MessageId;
    MailBoxStruct.MailboxPassword.ReqType |= pMailBoxStructTemp->MailboxPassword.ReqType;   //Update Pap Pop at one Cycle
    LEM_DEBUG (( DEBUG_VERBOSE , "  MessageId %x, ReqType %x \n",MailBoxStruct.MailboxPassword.MessageId, MailBoxStruct.MailboxPassword.ReqType));
    
    //Bit 0 = 1 if change Administrator password.
    if(ReqType & BIT0) 
    {
        MemCpy(MailBoxStruct.MailboxPassword.NewAdminPass, pMailBoxStructTemp->MailboxPassword.NewAdminPass, ASSETID_PW_LENGTH);
    }
    
    //Bit 1 = 1 if change Power-On password        
    if(ReqType & BIT1)
    {
        MemCpy(MailBoxStruct.MailboxPassword.NewPop, pMailBoxStructTemp->MailboxPassword.NewPop, ASSETID_PW_LENGTH);
    }
    
    //check CRC first
    MemSet(CRCBuffer,ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH,0x00);
    MemCpy(CRCBuffer,&MailBoxStruct,ASSETID_MAILBOX_BLOCK_SIZE - 2);
    
    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable(L"AMITSESetup",
                              &gAMITSESetupGuid,
                              NULL,
                              &VariableSize,
                              &AMITSESetupVar);
    
    if(!EFI_ERROR(Status) && CmpBufferData(AMITSESetupVar.AdminPassword,LEM_PASSWORD_LENGTH,0) == FALSE) {
        MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], AMITSESetupVar.AdminPassword,PW_ASSETID_LENGTH);
    } else if ((!EFI_ERROR(Status) && CmpBufferData(AMITSESetupVar.UserPassword,LEM_PASSWORD_LENGTH,0) == FALSE)) {
        MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], AMITSESetupVar.UserPassword,PW_ASSETID_LENGTH);
    } else {
        MemSet(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], PW_ASSETID_LENGTH,0x00);
    }
    
    gEfiLenovoPasswordEncodeSmmProtocol->ComputeBufferCRC(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE - 2 + PW_ASSETID_LENGTH, &CRC16Value); 
    MailBoxStruct.MailboxPassword.ValidationCRC = CRC16Value;
    
    Status = gAssetIdSmmProtocol->WriteAssetIDData(ASSETID_BLOCK_7, 0, ASSETID_MAILBOX_BLOCK_SIZE, (UINT8*)&MailBoxStruct);
    LEM_DEBUG (( DEBUG_VERBOSE , "  WriteAssetIDData Status %r \n",Status));
    if(EFI_ERROR(Status))
    {
        pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30); //Error bit 
        goto _ChangeClearBiosPasswordErrorExit;
    }
    
    //Set MAILBOX status lock.
    BlockAttribute = ASSETID_ATTRIBUTE_LOCK;
    Status = gAssetIdSmmProtocol->SetAssetIDAttribute(ASSETID_BLOCK_7, &BlockAttribute);
    LEM_DEBUG (( DEBUG_VERBOSE , "  SetAssetIDAttribute BlockAttribute %x %r \n",BlockAttribute, Status));
    if(!EFI_ERROR(Status)) {
    //    Status = gAssetIdSmmProtocol->LockBlockStickyBit(ASSETID_BLOCK_7);
        Status = gAssetIdSmmProtocol->GetAssetIDAttribute(ASSETID_BLOCK_7,&BlockAttribute);
    }
    if(EFI_ERROR(Status) || BlockAttribute != ASSETID_ATTRIBUTE_LOCK)
    {
        pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30); //Error bit      
        goto _ChangeClearBiosPasswordErrorExit;
    }
    
_ChangeClearBiosPasswordErrorExit:
    
    if(pMailBoxStructTemp) pSmst->SmmFreePool(pMailBoxStructTemp);
    
    if(MailBoxUpdatePapPopOneCycle == TRUE)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[SR TOOL] WmiSetBiosPassword end \n" )) ;
        LEM_DEBUG (( DEBUG_VERBOSE , "[SR TOOL] Is MailBoxUpdatePapPopOneCycle \n" )) ;
        
        Status = gAssetIdSmmProtocol->GetAssetIDAttribute(ASSETID_BLOCK_7, &BlockAttribute);
        LEM_DEBUG (( DEBUG_VERBOSE , "[SR TOOL] The AssetID MailBox attributes is %a \n" ,
                (BlockAttribute==ASSETID_ATTRIBUTE_LOCK)?"Lock":
                (BlockAttribute==ASSETID_ATTRIBUTE_RW)?"RW":"RO" )) ;
        
        if(BlockAttribute != ASSETID_ATTRIBUTE_LOCK)
        {
            BlockAttribute = ASSETID_ATTRIBUTE_LOCK;
            Status = gAssetIdSmmProtocol->SetAssetIDAttribute(ASSETID_BLOCK_7, &BlockAttribute);
            LEM_DEBUG (( DEBUG_VERBOSE , "[SR TOOL] SetAssetIDAttribute ASSETID_ATTRIBUTE_LOCK %r \n" ,Status)) ;
        }
    }
    
//#endif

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
