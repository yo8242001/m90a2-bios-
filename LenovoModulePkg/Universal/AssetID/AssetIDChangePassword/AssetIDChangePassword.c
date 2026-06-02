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
// $Header:\LenovoPkg\Universal\AssetID\AssetIDChangePassword\AssetIDChangePassword.c   2012/12/24 14:17:02 $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\AssetID\AssetIDChangePassword\AssetIDChangePassword.c $
//
// 2. 2016/11/07 17:17:13  IvanHu $
//   
// 1. 2012/12/24 14:17:02
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: AssetIDChangePassword.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <efi.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <ACPI.h>
#include <GenericVar.h>
#include <AMIVfr.h>
#include "minisetup.h"
#include <Include\AssetIDLib.h>
#include <Protocol\AssetIDProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <LEMCommonDef.h>
#include <Library\OEMEMLib.h>
#include <SysMgmtPsw.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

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
    Procedure:    IsPAPOrPOPExist
    Description:  This routine will check PAP or POP is exist or not
        
    @param VOID
    
    @retval BOOLEAN
    
**/
BOOLEAN
IsPAPOrPOPExist()
{
    EFI_STATUS    Status;
    UINTN         VariableSize;
    CHAR16        ZeroPassword[SETUP_PASSWORD_LENGTH+1];
    AMITSESETUP   AMITSESetupVar;

    VariableSize = sizeof(AMITSESETUP);
    Status = gRT->GetVariable(L"AMITSESetup",
                              &gAmiTseSetupVarGuid,
                              NULL,
                              &VariableSize,
                              &AMITSESetupVar);
    if(EFI_ERROR(Status)) return TRUE;

    MemSet(ZeroPassword, sizeof(ZeroPassword), 0);
    if(!MemCmp(ZeroPassword, &AMITSESetupVar.AdminPassword[0], SETUP_PASSWORD_LENGTH * sizeof(CHAR16) ) \
       && !MemCmp(ZeroPassword, &AMITSESetupVar.UserPassword[0], SETUP_PASSWORD_LENGTH * sizeof(CHAR16)))
    {    
       return FALSE;
    }

    return TRUE;
}

/**
    Procedure:    ChangePasswordByMailBox
    Description:  read passwrod mailbox and update password if needed; if new password
                  needed, will show a message box for user to confirm.
        
    @param  VOID
    
    @retval VOID
    
**/
VOID 
AssetIDChangePassword(void)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINT8         TempBuffer[ASSETID_SECURITY_BLOCK_SIZE]; 
    UINT8         ReqType = 0;
    UINT8         CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2 + LEM_PASSWORD_LENGTH];
    UINT16        Block7CRC16Value = 0, CRC16Value2 = 0, CRC16Value3 = 0;  
    UINTN         VariableSize;
    UINT32        AMITSESetupAttr = 0;
    AMITSESETUP   AMITSESetupVar;
    ASSETID_SECURITY_BLOCK_STRUC    SecurityBlock;
    ASSETID_MAILBOX_BLOCK_STRUC     MailBoxPassChgInput;
    EFI_LENOVO_ASSETID_PROTOCOL     *pLenovoAssetIDProtocol = NULL;
   
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] AssetIDChangePassword entry \n"));
    
    Status = gBS->LocateProtocol(&gAssetIDProtocolGuid, NULL, &pLenovoAssetIDProtocol);
    if(EFI_ERROR(Status)) return;
    
    //check MailBox ID firstly, to reduce the time
    Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_MAILBOX_BLOCK, 0, ASSETID_BYTE_SIZE, (UINT8 *)&MailBoxPassChgInput);
    if(EFI_ERROR(Status)) return;
    if(MailBoxPassChgInput.MailboxPassword.MessageId != CHANGE_PASSWORD_MESSAGEID) return;
     
    Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_MAILBOX_BLOCK, 0, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), (UINT8 *)&MailBoxPassChgInput); 
    if(EFI_ERROR(Status)) return;
    
    //check CRC first
    MemSet(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE-2 + LEM_PASSWORD_LENGTH, 0x00);
    MemCpy(CRCBuffer, &MailBoxPassChgInput, ASSETID_MAILBOX_BLOCK_SIZE-2);
    
    MemSet(&AMITSESetupVar, sizeof(AMITSESETUP), 0x00);
    VariableSize = sizeof(AMITSESETUP);
    Status = gRT->GetVariable(L"AMITSESetup",
	                          &gAmiTseSetupVarGuid,
	                          &AMITSESetupAttr,
	                          &VariableSize,
	                          &AMITSESetupVar);
	
    if(!EFI_ERROR(Status) && CmpBufferData(AMITSESetupVar.AdminPassword, LEM_PASSWORD_LENGTH, 0) == FALSE) 
    {
        MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2], AMITSESetupVar.AdminPassword, LEM_PASSWORD_LENGTH);
    } 
    else if((!EFI_ERROR(Status) && CmpBufferData(AMITSESetupVar.UserPassword, LEM_PASSWORD_LENGTH, 0) == FALSE))
    {
        MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2], AMITSESetupVar.UserPassword, LEM_PASSWORD_LENGTH);
    }
    else
    {
        MemSet(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2], LEM_PASSWORD_LENGTH, 0x00);
    }
    
    LenovoCRC16(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE-2 + LEM_PASSWORD_LENGTH, &Block7CRC16Value); 
    
    ReqType = MailBoxPassChgInput.MailboxPassword.ReqType;
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] ReqType = %x \n",ReqType));
    
    //Crc is very important
    LEM_DEBUG (( DEBUG_VERBOSE, "  MailBoxPassChgInput ValidationCRC %x \n",MailBoxPassChgInput.MailboxPassword.ValidationCRC));
    LEM_DEBUG (( DEBUG_VERBOSE, "  LenovoCRC16 Block7CRC16Value %x \n",Block7CRC16Value));
    
    //check mailbox CRC value,and the request statue is not status now!!!	
    if( ( Block7CRC16Value == MailBoxPassChgInput.MailboxPassword.ValidationCRC )
            && ( ((ReqType&0x03)!=0) || ((ReqType & WMI_SMP_MASK)==WMI_SET_SMP) ) )
    {
        //Read Security Block 6        
        MemSet(&SecurityBlock,LEM_PASSWORD_LENGTH,0x00);
        Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, 0, ASSETID_SECURITY_BLOCK_SIZE, (UINT8 *)&SecurityBlock);
        
        //Bit 0 = 1 if change Administrator password.
	    if(ReqType & BIT0) 
	    {
            //Change PAP in assetid security block 6.
            MemCpy(SecurityBlock.PAPHashData, MailBoxPassChgInput.MailboxPassword.NewAdminPass, LEM_PASSWORD_LENGTH);
            	        
	        Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, (UINT8)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC, PAPHashData), ASSETID_PW_LENGTH, &SecurityBlock.PAPHashData[0]);
		    
            //change PAP in variable.
            MemCpy(AMITSESetupVar.AdminPassword, MailBoxPassChgInput.MailboxPassword.NewAdminPass, LEM_PASSWORD_LENGTH);
            
            LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] change PAP \n"));
        }
        
        //Bit 1 = 1 if change Power-On password		
	    if(ReqType & BIT1)
	    {
            //Change PAP in assetid security block 6.
            MemCpy(SecurityBlock.POPHashData, MailBoxPassChgInput.MailboxPassword.NewPop, LEM_PASSWORD_LENGTH);
            
            Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, (UINT8)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC, POPHashData), ASSETID_PW_LENGTH, &SecurityBlock.POPHashData[0]);
            
            //change PAP in variable.
            MemCpy(AMITSESetupVar.UserPassword, MailBoxPassChgInput.MailboxPassword.NewPop, LEM_PASSWORD_LENGTH);
            
            LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] change POP \n"));
        }
        #if LEM_SMP_SUPPORT
	    if ( (ReqType & WMI_SMP_MASK) == WMI_SET_SMP )
	    {
	        DEBUG (( DEBUG_VERBOSE , "[SMP]The previous cycle has required to set SMP, set it now\n" )) ;
	        MemCpy ( SecurityBlock.SmpHashData , MailBoxPassChgInput.MailboxPassword.NewSmp , LEM_PASSWORD_LENGTH ) ;
	        Status = pLenovoAssetIDProtocol->WriteAssetIDData (
	                    ASSETID_SECURITY_BLOCK ,
	                    (UINT8)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC, SmpHashData) ,
	                    ASSETID_PW_LENGTH , 
	                    &SecurityBlock.SmpHashData[0] ) ;
	        DEBUG (( DEBUG_VERBOSE , "[SMP]Write AssetID block 6 return %r\n" , Status )) ;
	        MemCpy ( AMITSESetupVar.SystemPassword , MailBoxPassChgInput.MailboxPassword.NewSmp , LEM_PASSWORD_LENGTH ) ;
	        
	        LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] change SMP \n"));
	    }
        #endif
	    MemSet(TempBuffer, ASSETID_SECURITY_BLOCK_SIZE, 0);
	    Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, 0, ASSETID_SECURITY_BLOCK_SIZE, TempBuffer);
	    if(EFI_ERROR(Status)) return;
        
	    LenovoCRC16(TempBuffer, (UINT32)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC, Reserved), &CRC16Value3); 
        //fill the CRC.
        LenovoCRC16((UINT8*)&SecurityBlock, (UINT32)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC, Reserved), &CRC16Value2); 
        //Why have CRC16Value2 CRC16Value3 ? because it has a bug that CRC16Value2 != CRC16Value3 before.
        LEM_DEBUG (( DEBUG_VERBOSE, "  CRC16Value2 = %x CRC16Value3 = %x \n",CRC16Value2,CRC16Value3));
        SecurityBlock.CRC16 = CRC16Value3;
        
        Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, (UINT8)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC, CRC16), ASSETID_WORD_SIZE, (UINT8 *)&(SecurityBlock.CRC16));   
        LEM_DEBUG (( DEBUG_VERBOSE , "[SMP]Write AssetID block 6 with CRC update return %r\n" ,
                Status )) ;
        //Set new variable "AMITSESetup"
	    Status = gRT->SetVariable(L"AMITSESetup",
                                  &gAmiTseSetupVarGuid,
                                  AMITSESetupAttr,
                                  VariableSize,
                                  &AMITSESetupVar);
    }
   
    //Clear mailbox data
    MemSet(TempBuffer,ASSETID_MAILBOX_BLOCK_SIZE,0x0);
    Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_MAILBOX_BLOCK,0,ASSETID_MAILBOX_BLOCK_SIZE,TempBuffer);

	return;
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

