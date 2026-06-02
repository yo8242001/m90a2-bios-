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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <AssetIDLib.h>
#include <Library\OEMEMLib.h>
#include "AssetIDProtocol.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
#ifndef CHANGE_PASSWORD_MESSAGEID
#define CHANGE_PASSWORD_MESSAGEID   0x10
#endif

#ifndef CHANGE_HDP_MESSAGEID
#define CHANGE_HDP_MESSAGEID    0xfe
#endif

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

// Function Definitions
//------------------------------------------------------------------------------

/**
    Register Password Update Protocol Notify

    @param[in]  BlockNumber    Specify the block number, only support 6 and 7
                             currently.
    @param[in]  RegisterOffset Specify the offset reside in the block.
    @param[out] WriteValue     Point to the buffer which write the value to 
                             the AssetID.
    
    @retval void
    
**/
void
RegisterPasswordUpdateProtocolNotify(
    IN  UINT8   Block ,
    IN  UINT8   Offset ,
    IN  UINT8   Length ,
    IN  UINT8   *Data
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_EVENT                       Event = NULL;
    VOID                            *pRegistration =  NULL;
    ASSETID_MAILBOX_BLOCK_STRUC     *MailBox = NULL;
    UINT8                           PswUpd = 0; //not modify the default value
    UINT8                           ZeroPassword[ASSETID_PW_LENGTH];
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM][AssetID] RegisterPasswordUpdateProtocolNotify Smm start \n"));
    
    MemSet( (VOID*)ZeroPassword , sizeof(ZeroPassword), 0x00);
    
    if(Block == ASSETID_BLOCK_7)
    {
        if( Length == sizeof(ASSETID_MAILBOX_BLOCK_STRUC) )
        {
            MailBox = (ASSETID_MAILBOX_BLOCK_STRUC *)Data;
            
            if(MailBox->MailboxPassword.MessageId == CHANGE_PASSWORD_MESSAGEID)
            {
                if(MemCmp( (VOID*)MailBox->MailboxPassword.NewAdminPass, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) PswUpd = 1;
                if(MemCmp( (VOID*)MailBox->MailboxPassword.NewPop, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) PswUpd = 1;
        #if LEM_SMP_SUPPORT
                if(MemCmp( (VOID*)MailBox->MailboxPassword.NewSmp, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) PswUpd = 1;
        #endif
            }
            
            if(MailBox->MailboxHdp.MessageId == CHANGE_HDP_MESSAGEID)
            {
                if(MemCmp( (VOID*)MailBox->MailboxHdp.NewMhdp, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) PswUpd = 1;
                if(MemCmp( (VOID*)MailBox->MailboxHdp.NewUhdp, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) PswUpd = 1;
            }
        }
        
        if(PswUpd)
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "  MailBox Update Password \n"));
            LEMEfiLibNamedEventSignal(&gLenovoPasswordUpdateGuid);
        }
    }
    
    return;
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
