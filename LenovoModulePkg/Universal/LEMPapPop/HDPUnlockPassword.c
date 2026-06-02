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
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <LEMHddSecurity.h>
#include <Library\LEMBSPLib.h>
#include "PostUnlockPasswordLcl.h"


//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

 
//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------

/**
    HDP unlock Password
        If input HDP, use it to unlock Password
    
    @param IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPsw,
    @param IN UINT8 PasswordType
    @param IN AMITSESETUP *AMITSESetupVar
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
HDPUnlockPassword(
    IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPsw,
    IN UINT8 PasswordType,
    IN AMITSESETUP *AMITSESetupVar
)
{
    EFI_STATUS                              Status = EFI_SUCCESS;
    BOOLEAN                                 IsPasswordMatch = FALSE;
    UINT8                                   i = 0, HddPasswordType;
    UINT8                                   PrintedPortNum = 0;
    UINT8                                   ActualPortNum = 0;
    UINT8                                   TotalPortNums = 0;
    UINT32                                  PreviousUserPasswordSize = 0;
    UINT8                                   EncodedBuffer[LEM_PASSWORD_LENGTH];
    UINT8                                   *PreviousUserPassword = NULL;
    LEM_SATA_PORT_OVERRIDE_PROTOCOL         *LemHddPortOverrideProtocol = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  HDPUnlockPassword entry \n" ));
    
    if(PostUnlockPsw == NULL) return EFI_INVALID_PARAMETER;
    if(
       (PasswordType != LEM_ADMINISTRATOR_PASSWORD)
    && (PasswordType != LEM_POWER_ON_PASSWORD)
      ) return EFI_INVALID_PARAMETER;
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverrideProtocolGuid, NULL, (VOID **)&LemHddPortOverrideProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , "  Locate gEfiLEMSataPortOverrideProtocolGuid %r \n",Status ));
    if(EFI_ERROR(Status)) return Status;
    
    Status = LemHddPortOverrideProtocol->ReadSataPortNums(&TotalPortNums);
    LEM_DEBUG (( DEBUG_VERBOSE , "  ReadSataPortNums %r \n",Status ));
    if(EFI_ERROR(Status)) return Status;
    
//LEM_D20141118_FL_EIP191559 -Start
    for(i = 0;i < TotalPortNums;i++)
    {
        Status = LemHddPortOverrideProtocol->ReadSataPortNumByIndex(0, i, &PrintedPortNum, &ActualPortNum);
        if(EFI_ERROR(Status)) continue;
        
        for(HddPasswordType = USER_HDP; HddPasswordType < MAX_HDP_TYPE; HddPasswordType++)
        {
            PreviousUserPasswordSize = 0;
            Status = pLnvPasswordStoreProtocol->ReadHddPasswordByPrintPort(LEM_ATA_HARDDISK_PASSWORD, PrintedPortNum, HddPasswordType, &PreviousUserPasswordSize, PreviousUserPassword);
            if(Status != EFI_BUFFER_TOO_SMALL) continue;
            
            Status = pBS->AllocatePool(EfiBootServicesData, PreviousUserPasswordSize, &PreviousUserPassword);
            if(EFI_ERROR(Status)) break;
            MemSet(PreviousUserPassword, PreviousUserPasswordSize, 0x00 );
            
            Status = pLnvPasswordStoreProtocol->ReadHddPasswordByPrintPort(LEM_ATA_HARDDISK_PASSWORD, PrintedPortNum, HddPasswordType, &PreviousUserPasswordSize, PreviousUserPassword);
            if(!EFI_ERROR(Status))
            {
                if( (PreviousUserPasswordSize != 0) && (PreviousUserPassword != NULL) )
                {
                    MemSet((UINT8*)EncodedBuffer, sizeof(EncodedBuffer), 0x00);
                    Status = pLnvPasswordEncodeProtocol->EfiLenovoPapPopEncode2(PreviousUserPassword, PreviousUserPasswordSize, EncodedBuffer, LEM_PASSWORD_LENGTH);
                    if(!EFI_ERROR(Status))
                    {
                        //Lenovo Desktop Password Specification .docx
                        //User can login with SVP instead of POP wherever POP is required
                        if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->AdminPassword, LEM_PASSWORD_LENGTH)){
                            IsPasswordMatch = TRUE;
                            goto Exit;
                        }
                        
                        if( PasswordType == LEM_ADMINISTRATOR_PASSWORD )
                        {
                            if(PostUnlockPsw->PAP.POPEqualToPAP)
                            {
                                if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->UserPassword, LEM_PASSWORD_LENGTH)){
                                    IsPasswordMatch = TRUE;
                                    goto Exit;
                                }
                            }
                        }
                        
                        if( PasswordType == LEM_POWER_ON_PASSWORD )
                        {
                            if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->UserPassword, LEM_PASSWORD_LENGTH))
                            {
                                IsPasswordMatch = TRUE;
                                goto Exit;
                            }
                        }
                    }
                }
            }
        }
    }
//LEM_D20141118_FL_EIP191559 -End
    
Exit:
    MemSet((UINT8*)EncodedBuffer, sizeof(EncodedBuffer), 0x00);
    if(PreviousUserPassword) pBS->FreePool(PreviousUserPassword);
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  IsPasswordMatch = %x \n", IsPasswordMatch));
    if(IsPasswordMatch)
    {
        return EFI_SUCCESS;
    }
    
    //password not match
    return EFI_UNSUPPORTED;
}

/**
    NVMe Password Unlock Password
        If input NVMe password, use it to unlock Password
    
    @param IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPsw,
    @param IN UINT8 PasswordType
    @param IN AMITSESETUP *AMITSESetupVar
    
    @retval EFI_STATUS
    
**/
#if LEMNvmeSecurity_SUPPORT
EFI_STATUS 
NVMePasswordUnlockPassword(
    IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPsw,
    IN UINT8 PasswordType,
    IN AMITSESETUP *AMITSESetupVar
)
{
    EFI_STATUS                              Status = EFI_SUCCESS;
    BOOLEAN                                 IsPasswordMatch = FALSE;
    UINT8                                   NVMePCIeSlotNum = 0;
    UINT32                                  PreviousUserPasswordSize = 0;
    UINT8                                   NVMePasswordType = 0;
    UINT8                                   EncodedBuffer[LEM_PASSWORD_LENGTH];
    UINT8                                   *PreviousUserPassword = NULL;
    LEM_SATA_PORT_OVERRIDE2_PROTOCOL        *sLEMSataPortOverride2Protocol = NULL;
    UINT8                                   MaxPcieNvmeNum = 0, i = 0, j = 0;
    LEM_DISK_RELATED2_PROTOCOL              *sLEMDiskRelated2Protocol = NULL;
    UINT8                                   *PcieSlotBuff = NULL;
    UINT8                                   PcieSlotSize = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] NVMePasswordUnlockPOP \n" ));
    
    if(PostUnlockPsw == NULL) return EFI_INVALID_PARAMETER;
    if(
       (PasswordType != LEM_ADMINISTRATOR_PASSWORD)
    && (PasswordType != LEM_POWER_ON_PASSWORD)
      ) return EFI_INVALID_PARAMETER;
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &sLEMSataPortOverride2Protocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol(&gEfiLEMDiskRelated2ProtocolGuid, NULL, &sLEMDiskRelated2Protocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = sLEMSataPortOverride2Protocol->ReadPcieSlotPrintedBuffer(sLEMSataPortOverride2Protocol, &PcieSlotBuff, &PcieSlotSize);
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] GetNVMeSNFVMNCheckSum ReadPcieSlotPrintedBuffer %r PcieSlotSize %x \n",Status,PcieSlotSize));
    if(!EFI_ERROR(Status)){
        for(i=0; i<PcieSlotSize; i++){
            Status = sLEMSataPortOverride2Protocol->ReadMaxPcieNvmeNum(sLEMSataPortOverride2Protocol, PcieSlotBuff[i], &MaxPcieNvmeNum);
            LEM_DEBUG (( DEBUG_INFO, "[LSPO] ReadMaxPcieNvmeNum %r MaxPcieNvmeNum %x \n",Status,MaxPcieNvmeNum));
            //no pcie nvme device present
            if(MaxPcieNvmeNum == 0) continue;
            
            //show pcie nvme ModelNumber
            for(j=0; j<MaxPcieNvmeNum; j++){
                
                NVMePCIeSlotNum = PcieSlotBuff[i];
                for(NVMePasswordType = USER_HDP; NVMePasswordType < MAX_HDP_TYPE; NVMePasswordType ++){
                    PreviousUserPasswordSize = 0;
                    Status = pLnvPasswordStoreProtocol->ReadHddPasswordByPrintPort(LEM_NVME_HARDDISK_PASSWORD, NVMePCIeSlotNum, NVMePasswordType, &PreviousUserPasswordSize, PreviousUserPassword);
                    if(Status == EFI_NOT_FOUND) continue;
                
                    if(Status == EFI_BUFFER_TOO_SMALL){
                        Status = pBS->AllocatePool(EfiBootServicesData, PreviousUserPasswordSize, &PreviousUserPassword);
                        if(EFI_ERROR(Status)) break;
                        
                        MemSet(PreviousUserPassword, PreviousUserPasswordSize, 0x00);
                        Status = pLnvPasswordStoreProtocol->ReadHddPasswordByPrintPort(LEM_NVME_HARDDISK_PASSWORD, NVMePCIeSlotNum, NVMePasswordType, &PreviousUserPasswordSize, PreviousUserPassword);
                        LEM_DEBUG (( DEBUG_INFO, "[LSPO] ReadHddPasswordBPrintPort status =  %r \n",Status));
                        if(!EFI_ERROR(Status)){
                            if((PreviousUserPasswordSize!=0) && (PreviousUserPassword!=NULL)){
                                MemSet((UINT8*)EncodedBuffer, sizeof(EncodedBuffer), 0x00);
                                Status = pLnvPasswordEncodeProtocol->EfiLenovoPapPopEncode2(PreviousUserPassword, PreviousUserPasswordSize, EncodedBuffer, LEM_PASSWORD_LENGTH);
                                LEM_DEBUG (( DEBUG_INFO, "[LSPO] Lenovo password encode status =  %r \n",Status));
                                if(!EFI_ERROR(Status))
                                {
                                    //Lenovo Desktop Password Specification .docx
                                    //User can login with SVP instead of POP wherever POP is required
                                    if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->AdminPassword, LEM_PASSWORD_LENGTH)){
                                        IsPasswordMatch = TRUE;
                                        LEM_DEBUG (( DEBUG_INFO, "[LSPO] NVME password equal to PAP \n"));
                                        goto Exit;
                                    }
                                    
                                    LEM_DEBUG (( DEBUG_INFO, "[LSPO] Password type in NVME unlock POP = %x \n" , PasswordType ));
                                    if( PasswordType == LEM_ADMINISTRATOR_PASSWORD )
                                    {
                                        if(PostUnlockPsw->PAP.POPEqualToPAP)
                                        {
                                            if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->UserPassword, LEM_PASSWORD_LENGTH)){
                                                IsPasswordMatch = TRUE;
                                                LEM_DEBUG (( DEBUG_INFO, "[LSPO] NVME password POP equal to PAP \n"));
                                                goto Exit;
                                            }
                                        }
                                    }
                                    
                                    if( PasswordType == LEM_POWER_ON_PASSWORD )
                                    {
                                        if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->UserPassword, LEM_PASSWORD_LENGTH))
                                        {
                                            IsPasswordMatch = TRUE;
                                            goto Exit;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    
 Exit:
    MemSet((UINT8*)EncodedBuffer, sizeof(EncodedBuffer), 0x00);
    if(PreviousUserPassword) pBS->FreePool(PreviousUserPassword);
    
    LEM_DEBUG (( DEBUG_VERBOSE , "   IsPasswordMatch = %x \n", IsPasswordMatch));
    if(IsPasswordMatch)
    {
        return EFI_SUCCESS;
    }
    
    //password not match
    return EFI_UNSUPPORTED;
}
#endif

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
