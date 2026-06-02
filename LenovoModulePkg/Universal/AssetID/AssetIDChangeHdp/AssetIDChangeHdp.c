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

//******************************************************************************
// $Header:\LenovoPkg\Universal\AssetID\AssetIDChangeHdp\AssetIDChangeHdp.c   2017/02/20 14:17:02 $
//
// $Revision: 1 $
//
// $Date:2017/02/20 14:17:02  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\AssetID\AssetIDChangeHdp\AssetIDChangeHdp.c $
//  
// 1. 2017/02/20 14:17:02
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: AssetIDChangeHdp.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <AmiDxeLib.h>
#include <Token.h>
#include <ACPI.h>
#include <AMIVfr.h>
#include <LEMCommonDef.h>
#include <AssetIDLib.h>
#include <Protocol\AssetIDProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
//LEM_D20151110_CZ_WMICreatMasterHDP Start
#include <Library\OEMEMLib.h>
//LEM_D20151110_CZ_WMICreatMasterHDP End
#include <Protocol\CollectBootInfoProtocol.h>
#include <CollectBootInfo.h>
#include <LenovoModulePkg\Universal\LEMNvmeSecurity\NVMePasswordCheck\NVMePasswordCheck.h>
#include <Protocol\AmiHddSecurity.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
LEM_DISK_RELATED_PROTOCOL               *pLemDiskRelatedPortocol = NULL;
EFI_LENOVO_ASSETID_PROTOCOL             *pLenovoAssetIDProtocol = NULL;
EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL     *pEfiLenovoPasswordEncode = NULL;

#define DVDROM_DEVICE     0x85

extern EFI_GUID   gAmiHddSecurityProtocolGuid;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
static LEM_NVMESLOT_INDEX *NVMeDeviceSlot = NULL;

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
void
ClearMailBoxData()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       TempBuffer[ASSETID_MAILBOX_BLOCK_SIZE];
    
    MemSet(TempBuffer, ASSETID_MAILBOX_BLOCK_SIZE, 0x0);
    Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_MAILBOX_BLOCK, 0, ASSETID_MAILBOX_BLOCK_SIZE, TempBuffer);  
}

/**
    Procedure:    ChgLNVHddIdentifyDataVar
    Description:  When No SATA Device in MB ,clear LNVHddIdentifyData Var
        
    @param  VOID
    
    @retval VOID
    
**/
void
ChgLNVHddIdentifyDataVar(
    IN IDENTIFY_DATA       *IdentifyData,
    IN UINT8               HDDPasswordType,
    IN UINT8               *HashedBuffer,
    IN UINT8               HashedBufferLength
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_HDP_BACKUP_TO_NVRAM_PROTOCOL    *LemHdpBackupToNvramProtocol = NULL;
    
    Status = pBS->LocateProtocol(&gLemHdpBackupToNvramProtocolGuid, NULL, &LemHdpBackupToNvramProtocol);
    if(EFI_ERROR(Status)) return;
    
    Status = LemHdpBackupToNvramProtocol->SaveHdpToNvram(IdentifyData->Serial_Number_10, HDDPasswordType, HashedBufferLength, HashedBuffer);
    
    return;
}

/**
    Procedure:    ChgLNVHddIdentifyDataVar
    Description:  When No NVMe Device in MB ,clear LNVHddIdentifyData Var
        
    @param[in]IDENTIFY_CONTROLLER_DATA       *IdentifyData,
    @param[in]UINT8               HDDPasswordType,
    @param[in]UINT8               *HashedBuffer,
    @param[in]UINT8               HashedBufferLength
    
    @retval VOID
    
**/
void
NVMeChgLNVIdentifyDataVar(
        IN IDENTIFY_CONTROLLER_DATA       *IdentifyData,
        IN UINT8               HDDPasswordType,
        IN UINT8               *HashedBuffer,
        IN UINT8               HashedBufferLength
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_HDP_BACKUP_TO_NVRAM_PROTOCOL    *LemHdpBackupToNvramProtocol = NULL;
    
    Status = pBS->LocateProtocol(&gLemHdpBackupToNvramProtocolGuid, NULL, &LemHdpBackupToNvramProtocol);
    if(EFI_ERROR(Status)) return;
    
    Status = LemHdpBackupToNvramProtocol->SaveHdpToNvram(IdentifyData->SerialNumber, HDDPasswordType, HashedBufferLength, HashedBuffer);
    return;
}

/**
    Procedure:    GetNVMeDevice
    Description:  When No NVMe Device in MB ,clear LNVHddIdentifyData Var
        
    @param  VOID
    
    @retval VOID
    
**/
#if NVMe_SUPPORT
LEM_NVMESLOT_INDEX*
GetNVMeDevice()
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    UINT8                               NVMEIndex = 0;
    UINT16                              IndexOffset = 0;
    UINT16                              SecurityStatus = 0;
    UINT32                              NvmePasswordFlags = 0;
    EFI_HANDLE                          Controller;
    //UINT16                              MasterPwdIdentifier = 0;
    IDENTIFY_CONTROLLER_DATA            *NVMeIdentifyData = NULL;
    EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL  *NvmExpressPassthruProtocol = NULL;
    AMI_HDD_SECURITY_PROTOCOL           *HddSecurityProtocol = NULL;
    LEM_SATA_PORT_OVERRIDE2_PROTOCOL    *sLEMSataPortOverride2Protocol = NULL;
    UINT8                               MaxPcieNvmeNum = 0, i = 0, j = 0;
    LEM_DISK_RELATED2_PROTOCOL          *sLEMDiskRelated2Protocol = NULL;
    UINT8                               *PcieSlotBuff = NULL;
    UINT8                               PcieSlotSize = 0;
    //NVME_SECURITY_RECEIVE_BUFFER        *SecReceiveBuffer = NULL;
    UINT8                               Hdd_Password_Rev_92 = 0;
    
    LEM_DEBUG (( DEBUG_INFO, "[Lem] GetNVMeDevice Entry \n" )); //EIP577869+
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof (LEM_NVMESLOT_INDEX), &NVMeDeviceSlot);
    if(EFI_ERROR(Status)) return NULL;
    
    MemSet(NVMeDeviceSlot, sizeof(LEM_NVMESLOT_INDEX), 0x0);//Initialization
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &sLEMSataPortOverride2Protocol);
    if(EFI_ERROR(Status)) return NULL;
    Status = pBS->LocateProtocol(&gEfiLEMDiskRelated2ProtocolGuid, NULL, &sLEMDiskRelated2Protocol);
    if(EFI_ERROR(Status)) return NULL;
    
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
                
                Status = sLEMDiskRelated2Protocol->GetPcieNvmeIdentifyData(PcieSlotBuff[i], j, &NVMeIdentifyData);
                LEM_DEBUG (( DEBUG_INFO, "[LSPO] GetPcieNvmeIdentifyData Slot %x NvmeIndex %x %r \n",PcieSlotBuff[i],j,Status));
                if(EFI_ERROR(Status)) continue;
                
                Status = sLEMDiskRelated2Protocol->GetPcieNvmeSecurityProtocol(PcieSlotBuff[i], j, &HddSecurityProtocol);
                LEM_DEBUG (( DEBUG_INFO, "[LSPO] GetPcieNvmeSecurityProtocol Slot %x NvmeIndex %x %r \n",PcieSlotBuff[i],j,Status));
                if(EFI_ERROR(Status)) continue;
                
                Status = sLEMDiskRelated2Protocol->GetPcieNvmeDevHandle(PcieSlotBuff[i], j, &Controller);
                LEM_DEBUG (( DEBUG_INFO, "[lem] GetPcieNvmeDevHandle status %r \n",Status)); //EIP577869+
                if(EFI_ERROR(Status)) continue;
                
                //Status = sLEMDiskRelated2Protocol->GetPcieNvmeSecReceiveBuffer(PcieSlotBuff[i], j, &SecReceiveBuffer);
                //if(EFI_ERROR(Status)) continue;
                
                NVMEIndex               = PcieSlotBuff[i];
                
                Status = HddSecurityProtocol ->ReturnSecurityStatus(HddSecurityProtocol, &SecurityStatus);
                if(!EFI_ERROR(Status)){
                    NVMeDeviceSlot->NVMeSecurityStatus[NVMEIndex] = SecurityStatus;
                }
                
                Status = HddSecurityProtocol ->ReturnIdePasswordFlags(HddSecurityProtocol, &NvmePasswordFlags);
                if(!EFI_ERROR(Status)){
                    NVMeDeviceSlot->NVMePasswordFlags[NVMEIndex] = NvmePasswordFlags;
                }
                
                //MasterPwdIdentifier     = SecReceiveBuffer->MasterPwdIdentifier;
                if(NvmePasswordFlags & 0x00010000){
                    Hdd_Password_Rev_92 = Rev92_USER_MASTER;
                }else if(NvmePasswordFlags & 0x00020000){
                    Hdd_Password_Rev_92 = Rev92_USER;
                }
                
                //NVMeSlotIndex.NVMeSlotNumber[NVMEIndex]     = PcieDeviceExtendInfo->WhichPcieSlot.SlotNum;
                //NVMeSlotIndex.NVMeSlotIndex[NVMEIndex]      = NVMEIndex;
                NVMeDeviceSlot->NVMeSlotHandle[NVMEIndex]         = Controller;
                //NVMeDeviceSlot->MasterPwdIdentifier[NVMEIndex]    = MasterPwdIdentifier;
                NVMeDeviceSlot->NVMeIdentifyData[NVMEIndex]       = NVMeIdentifyData;
                //NVMEIndex ++;
            }
        }
    }
    
//debug +
//    for(IndexOffset = 0;IndexOffset < 7;IndexOffset ++){
//        LEM_DEBUG (( DEBUG_VERBOSE, "[xx] NVMeSlotHandle[%x] = %x\n",IndexOffset,NVMeDeviceSlot->NVMeSlotHandle[IndexOffset] ));
//    }
//debug -
    return NVMeDeviceSlot;
}
#endif

//EIP577869 update OpalPasswordSupport minimum patch >>*
/**
    Procedure:    CreatUserAndAdminNVMePassword
    Description:  Change NVMe By AssetID MailBox
    
    @param[in]ASSETID_MAILBOX_BLOCK_STRUC   MailBoxInput,
    @param[in]LEM_NVMESLOT_INDEX           *NVMeDeviceSlot
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CreatUserAndAdminNVMePassword(
  IN ASSETID_MAILBOX_BLOCK_STRUC   MailBoxInput,
  IN LEM_NVMESLOT_INDEX           *NVMeDeviceSlot
){
    
    EFI_STATUS                      Status = EFI_SUCCESS;
    AMI_HDD_SECURITY_PROTOCOL       *NVMeSecurity = NULL;
    IDENTIFY_CONTROLLER_DATA        *IdentifyDriveInfo = NULL;
    UINT8                           NVMeSlotNum = MailBoxInput.MailboxHdp.HddMask - MAILBOX_HDDMASK_NVMEOFFSET;
    UINT16                          SecurityStatus = 0, Control = 0xffff;
    UINT8                           SerialNumber[20];
    UINT8                           TempEncoded[32],RevisionCode,OpalBuffer[66];
    UINT8                           BufferAdmin[33];  
    
    if((NVMeDeviceSlot == NULL) || (NVMeDeviceSlot->NVMeSlotHandle[NVMeSlotNum] == 0)) return EFI_DEVICE_ERROR;
    
    Status = pBS->HandleProtocol(NVMeDeviceSlot->NVMeSlotHandle[NVMeSlotNum], &gAmiHddSecurityProtocolGuid, &NVMeSecurity);
    if(EFI_ERROR(Status)) goto _Exit;
    
    if(!((NVMeDeviceSlot->NVMeSecurityStatus[NVMeSlotNum]) & SECURITY_STATUS_SUPPORTED))
    {
        goto _Exit;
    }

    if((NVMeDeviceSlot->NVMeSecurityStatus[NVMeSlotNum]) & SECURITY_STATUS_FROZEN) 
    {
        //do full reset.
        IoWrite8(0xcf9,0x0e);
        EFI_DEADLOOP();
    }
    
    //Copy serial number
    IdentifyDriveInfo = NVMeDeviceSlot->NVMeIdentifyData[NVMeSlotNum];
    MemCpy(SerialNumber, IdentifyDriveInfo->SerialNumber, 20);
    //
    // update User + Admin
    //
    // now hash master string
    MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
    RevisionCode = 0x00;
    Control = 0x0001;
    Status = pEfiLenovoPasswordEncode->EfiLenovoHdpEncode(MailBoxInput.MailboxHdp.NewMhdp,
                                                          ASSETID_PW_LENGTH,
                                                          SerialNumber,
                                                          TempEncoded,
                                                          ASSETID_PW_LENGTH);
    
    MemSet(BufferAdmin, sizeof(BufferAdmin), 0x00); // init all 32 bytes buffer to zero , NVMePasswordSecurity need a 32 bytes buffer
    MemCpy(BufferAdmin,(VOID*)TempEncoded,PW_ASSETID_LENGTH); 
    //enable input buffer.
    Status = NVMeSecurity->SecuritySetPassword((AMI_HDD_SECURITY_PROTOCOL *)NVMeSecurity,
                                              Control,
                                              //TempEncoded,
                                              BufferAdmin,
                                              RevisionCode);
    if(EFI_ERROR(Status))  goto _Exit; 
    
    NVMeChgLNVIdentifyDataVar(IdentifyDriveInfo, ADMIN_NVME_HDP, MailBoxInput.MailboxHdp.NewMhdp, ASSETID_PW_LENGTH);

    //enable input buffer.
    MemSet(OpalBuffer, (VALID_HASH_RESULT_LENGTH + 1)*2, 0x00);
    MemCpy(OpalBuffer, TempEncoded, VALID_HASH_RESULT_LENGTH);
    MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
    RevisionCode = 0x00;
    Control = 0x0000;
    Status = pEfiLenovoPasswordEncode->EfiLenovoHdpEncode(MailBoxInput.MailboxHdp.NewUhdp,
                                                          ASSETID_PW_LENGTH,
                                                          SerialNumber,
                                                          TempEncoded,
                                                          ASSETID_PW_LENGTH);
    
    MemCpy((OpalBuffer + VALID_HASH_RESULT_LENGTH + 1), TempEncoded, VALID_HASH_RESULT_LENGTH);
    
    Status = NVMeSecurity->SecuritySetPassword((AMI_HDD_SECURITY_PROTOCOL *)NVMeSecurity,
                                              Control,
                                              OpalBuffer,
                                              RevisionCode);
    if(EFI_ERROR(Status))  goto _Exit; 
    NVMeChgLNVIdentifyDataVar(IdentifyDriveInfo, USER_NVME_HDP, MailBoxInput.MailboxHdp.NewUhdp, ASSETID_PW_LENGTH);

    return Status;
_Exit:
    ClearMailBoxData();
    
    return  Status;
}

/**
    Procedure:    ChangeNVMePassword
    Description:  Change ChangeNVMePassword By AssetID MailBox
    
    @param[in]ASSETID_MAILBOX_BLOCK_STRUC   MailBoxInput,
    @param[in]LEM_NVMESLOT_INDEX           *NVMeDeviceSlot
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ChangeNVMePassword(
  IN ASSETID_MAILBOX_BLOCK_STRUC   MailBoxInput,
  IN LEM_NVMESLOT_INDEX            *NVMeDeviceSlot
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    AMI_HDD_SECURITY_PROTOCOL       *NVMeSecurity = NULL;
    UINTN                           i = 0, j = 0;
    IDENTIFY_CONTROLLER_DATA        *IdentifyDriveInfo = NULL;
    UINT8                           NVMePciESlotNum = MailBoxInput.MailboxHdp.HddMask - MAILBOX_HDDMASK_NVMEOFFSET;
    UINT16                          SecurityStatus = 0, Control = 0xffff;
    UINT8                           SerialNumber[20];
    BOOLEAN                         NeedUnlock = FALSE, NeedDisable = FALSE;
    UINT8                           TempEncoded[32],RevisionCode,OpalBuffer[66];    
    UINT8                           HDPReqType = MailBoxInput.MailboxHdp.ReqType;
    UINT8                           BufferInput[PW_ASSETID_LENGTH +1];
    
    AMI_NVME_CONTROLLER_PROTOCOL    *gAmiNvmeControllerProtocol = NULL;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  ChangeNVMePassword Entry  \n"));
    if((NVMeDeviceSlot == NULL) || (NVMeDeviceSlot->NVMeSlotHandle[NVMePciESlotNum] == 0)) return EFI_DEVICE_ERROR;
    
    //Status = pBS->HandleProtocol(NVMeDeviceSlot->NVMeSlotHandle[NVMePciESlotNum], &gAmiTcgStorageSecurityProtocolGuid, &NVMeSecurity);
    Status = pBS->HandleProtocol(NVMeDeviceSlot->NVMeSlotHandle[NVMePciESlotNum], &gAmiNvmeControllerProtocolGuid, &gAmiNvmeControllerProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE, "  HandleProtocol Status = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
    
    NVMeSecurity = (AMI_HDD_SECURITY_PROTOCOL*)gAmiNvmeControllerProtocol->SecurityInterface ;
    
    if(!((NVMeDeviceSlot->NVMeSecurityStatus[NVMePciESlotNum]) & SECURITY_STATUS_SUPPORTED))
    {
        LEM_DEBUG (( DEBUG_VERBOSE, " PciESlotNum = %x \n",NVMeDeviceSlot->NVMeSecurityStatus[NVMePciESlotNum]));
        goto Exit;
    }

    if((NVMeDeviceSlot->NVMeSecurityStatus[NVMePciESlotNum]) & SECURITY_STATUS_FROZEN) 
    {
        //do full reset.
        LEM_DEBUG (( DEBUG_VERBOSE, "[assetid][changehdp] Do cold reset\n"));
        IoWrite8(0xCF9,0x0E);
        EFI_DEADLOOP();
    }
    
    //COPY serial number
    IdentifyDriveInfo = NVMeDeviceSlot->NVMeIdentifyData[NVMePciESlotNum];
    MemCpy(SerialNumber, IdentifyDriveInfo->SerialNumber, 20);
    LEM_DEBUG (( DEBUG_VERBOSE, "  SerialNumber:%s \n",SerialNumber));

    //Check the HDD is LOCKED
    if(NVMeDeviceSlot->NVMeSecurityStatus[NVMePciESlotNum] & SECURITY_STATUS_ENABLED)
    {
        NeedUnlock = TRUE;
    }else{
        goto Exit;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  NeedUnlock:%x \n",NeedUnlock));
    if(NeedUnlock == TRUE)
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "  HDPReqType = %x \n",HDPReqType));
        if(HDPReqType & BIT00)
        {
            //enable input buffer.
            MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
            Control = 0x0001;
            Status = pEfiLenovoPasswordEncode->EfiLenovoHdpEncode(MailBoxInput.MailboxHdp.OldMhdp,
                                                                  ASSETID_PW_LENGTH,
                                                                  SerialNumber,
                                                                  TempEncoded,
                                                                  ASSETID_PW_LENGTH);
            
            MemSet(BufferInput, sizeof(BufferInput), 0x00);
            MemCpy(BufferInput,(VOID*)TempEncoded,PW_ASSETID_LENGTH); 
            
            Status = NVMeSecurity->SecurityUnlockPassword((AMI_HDD_SECURITY_PROTOCOL *)NVMeSecurity,
                                                         Control,
                                                         //TempEncoded);
                                                         BufferInput);
            LEM_DEBUG (( DEBUG_VERBOSE, "NeedUnlock MHDP1 :Status = %r \n",Status));
            if(!EFI_ERROR(Status)) NeedUnlock = FALSE;
        }
        if(HDPReqType & BIT01)
        {
            //enable input buffer.
            MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
            Control = 0x0001;
            Status = pEfiLenovoPasswordEncode->EfiLenovoHdpEncode(MailBoxInput.MailboxHdp.OldUhdp,
                                                                  ASSETID_PW_LENGTH,
                                                                  SerialNumber,
                                                                  TempEncoded,
                                                                  ASSETID_PW_LENGTH);
            
            MemSet(BufferInput, sizeof(BufferInput), 0x00); 
            MemCpy(BufferInput,(VOID*)TempEncoded,PW_ASSETID_LENGTH); 
            
            Status = NVMeSecurity->SecurityUnlockPassword((AMI_HDD_SECURITY_PROTOCOL *)NVMeSecurity,
                                                         Control,
                                                         //TempEncoded);
                                                         BufferInput);
            LEM_DEBUG (( DEBUG_VERBOSE, "NeedUnlock MHDP2 :Status = %r \n",Status));
            if(!EFI_ERROR(Status)) NeedUnlock = FALSE;
        }
    }
    if(NeedUnlock) goto Exit;
    
    //Bit 0 = 1 if change admin NVMe password
    if(MailBoxInput.MailboxHdp.ReqType & BIT00)
    {
        //Check the request clear Admin password.
        NeedDisable = TRUE;
        for(j=0;j<ASSETID_PW_LENGTH;j++) 
        {
            if(MailBoxInput.MailboxHdp.NewMhdp[j] != 0x00) {
                NeedDisable = FALSE;
                break;
            }
        }
        LEM_DEBUG (( DEBUG_VERBOSE, "NeedDisable MHDP : = %x \n",NeedDisable));
        if(NeedDisable == TRUE)
        {
            MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
            RevisionCode = 0x00;
            Control = 0x0001;
            
            Status = pEfiLenovoPasswordEncode->EfiLenovoHdpEncode(MailBoxInput.MailboxHdp.OldMhdp,
                                                                  ASSETID_PW_LENGTH,
                                                                  SerialNumber,
                                                                  TempEncoded,
                                                                  ASSETID_PW_LENGTH);
            MemSet(BufferInput, sizeof(BufferInput), 0x00); // init all 32 bytes buffer to zero , NVMePasswordSecurity need a 32 bytes buffer
            MemCpy(BufferInput,(VOID*)TempEncoded,PW_ASSETID_LENGTH); 
            
            Status = NVMeSecurity->SecurityDisablePassword((AMI_HDD_SECURITY_PROTOCOL *)NVMeSecurity,
                                                                  Control,
                                                                  //TempEncoded);
                                                                  BufferInput);

            
            MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
            NVMeChgLNVIdentifyDataVar(IdentifyDriveInfo, ADMIN_NVME_HDP, TempEncoded, VALID_HASH_RESULT_LENGTH);
            LEM_DEBUG (( DEBUG_VERBOSE, "  NeedUnlock, SecurityDisablePassword :Status = %x \n",Status));
        }
        else
        {
            //enable input buffer.
            MemSet(OpalBuffer, (VALID_HASH_RESULT_LENGTH + 1)*2, 0x00);
            MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
            RevisionCode = 0x00;
            Control = 0x0001;
            
            /*{
                UINT32  i = 0;
                UINT32  Strlen = 0; 
                UINT8   *BufferCopy = MailBoxInput.MailboxHdp.NewMhdp ;
                Strlen = (UINT32)AsciiStrLen((CHAR8 *)BufferCopy);
                LEM_DEBUG ((  DEBUG_INFO, "MailBoxInput.MailboxHdp.NewUhdp StrLen = %x ", Strlen) ) ;
                
                LEM_DEBUG (( DEBUG_VERBOSE, "[IG]HddPassword=\n"));
                for(i = 0; i < 32 ; i++) 
                {
                    LEM_DEBUG (( DEBUG_VERBOSE, "%x ",*BufferCopy));
                    BufferCopy ++ ;
                }
                LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
            }*/
            
            Status = pEfiLenovoPasswordEncode->EfiLenovoHdpEncode(MailBoxInput.MailboxHdp.OldMhdp,
                                                                  ASSETID_PW_LENGTH,
                                                                  SerialNumber,
                                                                  TempEncoded,
                                                                  ASSETID_PW_LENGTH);
            
            MemCpy(OpalBuffer, TempEncoded, VALID_HASH_RESULT_LENGTH);
            MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
            
            Status = pEfiLenovoPasswordEncode->EfiLenovoHdpEncode(MailBoxInput.MailboxHdp.NewMhdp,
                                                                  ASSETID_PW_LENGTH,
                                                                  SerialNumber,
                                                                  TempEncoded,
                                                                  ASSETID_PW_LENGTH);
            
            MemCpy((OpalBuffer + VALID_HASH_RESULT_LENGTH + 1), TempEncoded, VALID_HASH_RESULT_LENGTH);
            
            Status = NVMeSecurity->SecuritySetPassword((AMI_HDD_SECURITY_PROTOCOL *)NVMeSecurity,
                                                      Control,
                                                      OpalBuffer,
                                                      RevisionCode);

            NVMeChgLNVIdentifyDataVar(IdentifyDriveInfo, ADMIN_NVME_HDP, MailBoxInput.MailboxHdp.NewMhdp, ASSETID_PW_LENGTH);
            LEM_DEBUG (( DEBUG_VERBOSE, "  SecuritySetPassword NewMhdp :Status = %x RevisionCode:%x \n",Status,RevisionCode));
        }
    }

    if(NeedDisable == TRUE) goto Exit;

    //Bit 1 = 1 if change user NVMe password
    if(MailBoxInput.MailboxHdp.ReqType & BIT01)
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "  Change user NVMe password \n"));
        //Check the request is DISABLE password.
        NeedDisable = TRUE;
        for(j=0;j<ASSETID_PW_LENGTH;j++)
        {
            if(MailBoxInput.MailboxHdp.NewUhdp[j] != 0x00)
            {
                NeedDisable = FALSE;
                break;
            }
        }

        if(NeedDisable == TRUE)
        {
            MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
            Control = 0x0000;
            Status = pEfiLenovoPasswordEncode->EfiLenovoHdpEncode(MailBoxInput.MailboxHdp.OldUhdp,
                                                                  ASSETID_PW_LENGTH,
                                                                  SerialNumber,
                                                                  TempEncoded,
                                                                  ASSETID_PW_LENGTH);
            MemSet(BufferInput, sizeof(BufferInput), 0x00); 
            MemCpy(BufferInput,(VOID*)TempEncoded,PW_ASSETID_LENGTH); 
            Status = NVMeSecurity->SecurityDisablePassword((AMI_HDD_SECURITY_PROTOCOL *)NVMeSecurity,
                                                              Control,
                                                              //TempEncoded);
                                                              BufferInput);
            LEM_DEBUG (( DEBUG_VERBOSE, "  NeedDisable, SecurityDisablePassword :Status = %x \n",Status));
            MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
            NVMeChgLNVIdentifyDataVar(IdentifyDriveInfo, USER_NVME_HDP, TempEncoded, VALID_HASH_RESULT_LENGTH);
        } 
        else
        {
            //enable input buffer.
            MemSet(OpalBuffer, (VALID_HASH_RESULT_LENGTH + 1)*2, 0x00);
            MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
            RevisionCode = 0x00;
            Control = 0x0002;
            
            Status = pEfiLenovoPasswordEncode->EfiLenovoHdpEncode(MailBoxInput.MailboxHdp.OldUhdp,
                                                                  ASSETID_PW_LENGTH,
                                                                  SerialNumber,
                                                                  TempEncoded,
                                                                  ASSETID_PW_LENGTH);
            
            MemCpy(OpalBuffer, TempEncoded, VALID_HASH_RESULT_LENGTH);
            MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
            
            Status = pEfiLenovoPasswordEncode->EfiLenovoHdpEncode(MailBoxInput.MailboxHdp.NewUhdp,
                                                                  ASSETID_PW_LENGTH,
                                                                  SerialNumber,
                                                                  TempEncoded,
                                                                  ASSETID_PW_LENGTH);
            
            MemCpy((OpalBuffer + VALID_HASH_RESULT_LENGTH + 1), TempEncoded, VALID_HASH_RESULT_LENGTH);
            
            Status = NVMeSecurity->SecuritySetPassword((AMI_HDD_SECURITY_PROTOCOL *)NVMeSecurity,
                                                      Control,
                                                      OpalBuffer,
                                                      RevisionCode);
            
            NVMeChgLNVIdentifyDataVar(IdentifyDriveInfo, USER_NVME_HDP, MailBoxInput.MailboxHdp.NewUhdp, ASSETID_PW_LENGTH);

            LEM_DEBUG (( DEBUG_VERBOSE, "  NOT NeedDisable, SecuritySet User Password  :Status = %r RevisionCode:%x \n",Status,RevisionCode));
        }
    }
    
Exit:
    ClearMailBoxData();
    return  Status;
}
//EIP577869 update OpalPasswordSupport minimum patch <<*

/**
    Procedure:    CreatUserAndMastHddPassword
    Description:  Change HardDiskPassword By AssetID MailBox
    
    @param[in]ASSETID_MAILBOX_BLOCK_STRUC   MailBoxInput,
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CreatUserAndMastHddPassword(
  IN ASSETID_MAILBOX_BLOCK_STRUC  MailBoxInput
){
    
    EFI_STATUS                      Status = EFI_SUCCESS;
    LEM_HDD_SECURITY_PROTOCOL       *IdeSecurity;
    IDENTIFY_DATA                   *IdentifyDriveInfo = NULL;
    UINT8                           SataPortNum = MailBoxInput.MailboxHdp.HddMask;
    UINT16                          SecurityStatus = 0, Control = 0xffff;
    UINT8                           SerialNumber[20];
    UINT8                           TempEncoded[32],RevisionCode;

    Status = pLemDiskRelatedPortocol->GetLemSecurityProtocolInterface(SataPortNum ,&IdeSecurity);
    
    if(EFI_ERROR(Status)) goto CreatUserAndMastHddPasswordExit;
    
    if(IdentifyDriveInfo)  pBS->FreePool(IdentifyDriveInfo);
    IdentifyDriveInfo = NULL;
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof (IDENTIFY_DATA), &IdentifyDriveInfo);
    if(EFI_ERROR(Status)) goto CreatUserAndMastHddPasswordExit;
    
    pBS->SetMem(IdentifyDriveInfo, sizeof (IDENTIFY_DATA), 0);
    Status = pLemDiskRelatedPortocol->GetLemDiskIdentifyData(SataPortNum ,IdentifyDriveInfo);
    if(EFI_ERROR(Status)) goto CreatUserAndMastHddPasswordExit;

    if((((IdentifyDriveInfo->General_Config_0 & 0x9f00) >> 8) == CDROM_DEVICE) || \
            (((IdentifyDriveInfo->General_Config_0 & 0x9f00) >> 8) == DVDROM_DEVICE))
    {
        goto CreatUserAndMastHddPasswordExit;
    }

    //Get Security status
    Status = IdeSecurity->ReturnSecurityStatus((LEM_HDD_IDE_SECURITY_PROTOCOL *)IdeSecurity, &SecurityStatus);
    if(EFI_ERROR(Status) || !(SecurityStatus & SECURITY_STATUS_SUPPORTED)) 
    {
        goto CreatUserAndMastHddPasswordExit;
    }

    if(SecurityStatus & SECURITY_STATUS_FROZEN)
    {
        //Do full reset.
        IoWrite8(0xcf9,0x0e);
        EFI_DEADLOOP();
    }

    //Copy SerialNumber
    MemCpy(SerialNumber, IdentifyDriveInfo->Serial_Number_10, 20);
    //
    //Update User + Master
    //
    //Now hash master string
    MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
    RevisionCode = 0x02;
    Control = 0x0001;
    Status = pEfiLenovoPasswordEncode->EfiLenovoHdpEncode(MailBoxInput.MailboxHdp.NewMhdp,
                                                          ASSETID_PW_LENGTH,
                                                          SerialNumber,
                                                          TempEncoded,
                                                          ASSETID_PW_LENGTH);
    //enable input buffer.
    Status = IdeSecurity->SecuritySetPassword((LEM_HDD_IDE_SECURITY_PROTOCOL *)IdeSecurity,
                                              Control,
                                              TempEncoded,
                                              RevisionCode);
    if(EFI_ERROR(Status))  goto CreatUserAndMastHddPasswordExit;
    
    ChgLNVHddIdentifyDataVar(IdentifyDriveInfo, MASTER_HDP, MailBoxInput.MailboxHdp.NewMhdp, ASSETID_PW_LENGTH);

    //enable input buffer.
    MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
    RevisionCode = 0x01;
    Control = 0x0000;
    Status = pEfiLenovoPasswordEncode->EfiLenovoHdpEncode(MailBoxInput.MailboxHdp.NewUhdp,
                                                          ASSETID_PW_LENGTH,
                                                          SerialNumber,
                                                          TempEncoded,
                                                          ASSETID_PW_LENGTH);
    
    Status = IdeSecurity->SecuritySetPassword((LEM_HDD_IDE_SECURITY_PROTOCOL *)IdeSecurity,
                                              Control,
                                              TempEncoded,
                                              RevisionCode);
    if(EFI_ERROR(Status))  goto CreatUserAndMastHddPasswordExit; 
    ChgLNVHddIdentifyDataVar(IdentifyDriveInfo, USER_HDP, MailBoxInput.MailboxHdp.NewUhdp, ASSETID_PW_LENGTH);

    return Status;

CreatUserAndMastHddPasswordExit:
    ClearMailBoxData();
    
    return  Status;

}

/**
    Procedure:    ChangeHardDiskPassword
    Description:  Change HardDiskPassword By AssetID MailBox
    
    @param[in]ASSETID_MAILBOX_BLOCK_STRUC   MailBoxInput,
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ChangeHardDiskPassword(
  IN ASSETID_MAILBOX_BLOCK_STRUC  MailBoxInput
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    LEM_HDD_SECURITY_PROTOCOL		*IdeSecurity;
    UINTN				            i = 0, j = 0;
    IDENTIFY_DATA                   *IdentifyDriveInfo = NULL;
    UINT8                           SataPortNum = MailBoxInput.MailboxHdp.HddMask;
	UINT16			                SecurityStatus = 0, Control = 0xffff;
    UINT8                           SerialNumber[20];
    BOOLEAN                         NeedUnlock = FALSE, NeedDisable = FALSE;
    UINT8                           TempEncoded[32],RevisionCode;
    UINT8                           HDPReqType = MailBoxInput.MailboxHdp.ReqType;
    
    Status = pLemDiskRelatedPortocol->GetLemSecurityProtocolInterface(SataPortNum ,&IdeSecurity);
    if(EFI_ERROR(Status)) goto ChangeHardDiskPasswordExit;
    
    if (IdentifyDriveInfo)  pBS->FreePool(IdentifyDriveInfo);
    IdentifyDriveInfo = NULL;
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof (IDENTIFY_DATA), &IdentifyDriveInfo);
    if(EFI_ERROR(Status)) goto ChangeHardDiskPasswordExit;
    
    pBS->SetMem(IdentifyDriveInfo, sizeof (IDENTIFY_DATA), 0);
    Status = pLemDiskRelatedPortocol->GetLemDiskIdentifyData(SataPortNum ,IdentifyDriveInfo);
    if(EFI_ERROR(Status)) goto ChangeHardDiskPasswordExit;

    LEM_DEBUG (( DEBUG_VERBOSE, "ChangeHardDiskPassword General_Config_0:%x\n",IdentifyDriveInfo->General_Config_0));
    if ((((IdentifyDriveInfo->General_Config_0 & 0x9f00) >> 8) == CDROM_DEVICE) ||
            (((IdentifyDriveInfo->General_Config_0 & 0x9f00) >> 8) == DVDROM_DEVICE))
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "CDROM or DVDROM \n"));
        goto ChangeHardDiskPasswordExit;
    }

    //Get Security status
    Status = IdeSecurity->ReturnSecurityStatus((LEM_HDD_IDE_SECURITY_PROTOCOL *)IdeSecurity,
                                                &SecurityStatus);
    LEM_DEBUG (( DEBUG_VERBOSE, "IdeSecurity SecurityStatus = %r \n",Status));
    if(EFI_ERROR(Status) || !(SecurityStatus & SECURITY_STATUS_SUPPORTED)) 
    {
        //|| (SecurityStatus & SECURITY_STATUS_FROZEN))
        goto ChangeHardDiskPasswordExit;
    }

    if(SecurityStatus & SECURITY_STATUS_FROZEN)
    {
        //do full reset.
        IoWrite8(0xcf9,0x0e);
        EFI_DEADLOOP();
        LEM_DEBUG (( DEBUG_VERBOSE, "Need change HDP,but is SECURITY_STATUS_FROZEN,so do full reset......\n\n\n"));
    }

    //Copy seria number
    MemCpy(SerialNumber, IdentifyDriveInfo->Serial_Number_10, 20);
    LEM_DEBUG (( DEBUG_VERBOSE, "ChangeHardDiskPassword HDD now\n"));

    NeedUnlock = FALSE;
    NeedDisable = FALSE;

    //Check the hdd is LOCKED
    if(SecurityStatus & SECURITY_STATUS_ENABLED) NeedUnlock = TRUE;

    Status = EFI_SUCCESS;
    if(NeedUnlock == TRUE)
    {
        if(HDPReqType & BIT00)
        {
            //enable input buffer.
            MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
            Control = 0x0001;
            Status = pEfiLenovoPasswordEncode->EfiLenovoHdpEncode(MailBoxInput.MailboxHdp.OldMhdp,
                                                                  ASSETID_PW_LENGTH,
                                                                  SerialNumber,
                                                                  TempEncoded,
                                                                  ASSETID_PW_LENGTH);
            Status = IdeSecurity->SecurityUnlockPassword(
                                        (LEM_HDD_IDE_SECURITY_PROTOCOL *)IdeSecurity,
                                        Control,
                                        TempEncoded
                                        );
            LEM_DEBUG (( DEBUG_VERBOSE, "NeedUnlock MHDP :Status = %x \n",Status));
            if(!EFI_ERROR(Status)) NeedUnlock = FALSE;
        }
        
        if((HDPReqType & BIT01) && (NeedUnlock == TRUE))
        {
            //enable input buffer.
            MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
            Control = 0x0000;
            Status = pEfiLenovoPasswordEncode->EfiLenovoHdpEncode(MailBoxInput.MailboxHdp.OldUhdp,
                                                                  ASSETID_PW_LENGTH,
                                                                  SerialNumber,
                                                                  TempEncoded,
                                                                  ASSETID_PW_LENGTH);
            
            Status = IdeSecurity->SecurityUnlockPassword((LEM_HDD_IDE_SECURITY_PROTOCOL *)IdeSecurity,
                                                         Control,
                                                         TempEncoded);
            LEM_DEBUG (( DEBUG_VERBOSE, "NeedUnlock UHDP :Status = %x \n",Status));
        }
        NeedUnlock = TRUE;
    }
    if(EFI_ERROR(Status)) goto ChangeHardDiskPasswordExit;

    //Bit 1 = 1 if change user hard disk password
	if(MailBoxInput.MailboxHdp.ReqType & BIT01)
	{
        //Check the request is DISABLE password.
        NeedDisable = TRUE;
        for(j=0;j<ASSETID_PW_LENGTH;j++)
        {
            if(MailBoxInput.MailboxHdp.NewUhdp[j] != 0x00)
            {
                NeedDisable = FALSE;
                break;
            }
        }

        if(NeedDisable == TRUE) 
        {
            CHAR16 DisablePSW[]=L"TEMP";
            MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
            MemCpy((void *)TempEncoded, (void *)DisablePSW, sizeof(DisablePSW));      //Hdd only supports 32 byte password.
            RevisionCode = 0x00;
            Control = 0x0000;
            //set TEMP into it
            Status = IdeSecurity->SecuritySetPassword((LEM_HDD_IDE_SECURITY_PROTOCOL *)IdeSecurity,
                                                      Control,
                                                      TempEncoded,
                                                      RevisionCode);
            LEM_DEBUG (( DEBUG_VERBOSE, "NeedDisable, SecuritySetPassword TEMP1 :Status = %x \n",Status));
            if(!EFI_ERROR(Status))
            {
                // Second, disable it
                Status = IdeSecurity->SecurityDisablePassword((LEM_HDD_IDE_SECURITY_PROTOCOL *)IdeSecurity,
                                                              Control,
                                                              TempEncoded);
                LEM_DEBUG (( DEBUG_VERBOSE, "NeedDisable, SecurityDisablePassword :Status = %x \n",Status));

                MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
                ChgLNVHddIdentifyDataVar(IdentifyDriveInfo, USER_HDP, TempEncoded, VALID_HASH_RESULT_LENGTH);
            }
        } 
        else
        {
            //enable input buffer.
            MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
            RevisionCode = 0x01;
            Control = 0x0000;
            Status = pEfiLenovoPasswordEncode->EfiLenovoHdpEncode(MailBoxInput.MailboxHdp.NewUhdp,
                                                                  ASSETID_PW_LENGTH,
                                                                  SerialNumber,
                                                                  TempEncoded,
                                                                  ASSETID_PW_LENGTH);
            Status = IdeSecurity->SecuritySetPassword((LEM_HDD_IDE_SECURITY_PROTOCOL *)IdeSecurity,
                                                      Control,
                                                      TempEncoded,
                                                      RevisionCode);
            
            ChgLNVHddIdentifyDataVar(IdentifyDriveInfo, USER_HDP, MailBoxInput.MailboxHdp.NewUhdp, ASSETID_PW_LENGTH);

            LEM_DEBUG (( DEBUG_VERBOSE, "NOT NeedDisable, SecuritySetPassword NewUhdp :Status = %x RevisionCode:%x\n",Status,RevisionCode));
            if(NeedUnlock != TRUE) 
            {
                RevisionCode = 0x01;
                Control = 0x0001;
                Status = IdeSecurity->SecuritySetPassword((LEM_HDD_IDE_SECURITY_PROTOCOL *)IdeSecurity,
                                                          Control,
                                                          TempEncoded,
                                                          RevisionCode);
                LEM_DEBUG (( DEBUG_VERBOSE, "NOT NeedDisable;NOT NeedUnlock, SecuritySetPassword NewUhdp :Status = %x RevisionCode:%x\n",Status,RevisionCode));
            }
        }
    }

    if(NeedDisable == TRUE) goto ChangeHardDiskPasswordExit;

    //Bit 0 = 1 if change master hard disk password
    if(MailBoxInput.MailboxHdp.ReqType & BIT00)
    {
        //Check the request clear Master password.
        NeedDisable = TRUE;
        for(j=0;j<ASSETID_PW_LENGTH;j++)
        {
            if(MailBoxInput.MailboxHdp.NewMhdp[j] != 0x00)
            {
                NeedDisable = FALSE;
                break;
            }
        }
        if(NeedDisable == TRUE) 
        {
            if(NeedUnlock == TRUE) 
            {
                CHAR16 DisablePSW[] = L"TEMP";
                
                MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
                MemCpy((void *)TempEncoded, (void *)DisablePSW, sizeof(DisablePSW));//Hdd only supports 32 byte password.
                
                RevisionCode = 0x00;
                Control = 0x0001;
                //set TEMP into it
                Status = IdeSecurity->SecuritySetPassword((LEM_HDD_IDE_SECURITY_PROTOCOL *)IdeSecurity,
                                                          Control,
                                                          TempEncoded,
                                                          RevisionCode);
                LEM_DEBUG (( DEBUG_VERBOSE, "NeedUnlock, SecuritySetPassword TEMP2 :Status = %x RevisionCode:%x\n",Status,RevisionCode));
                if(!EFI_ERROR(Status))
                {
                    // Second, disable it
                    Status = IdeSecurity->SecurityDisablePassword((LEM_HDD_IDE_SECURITY_PROTOCOL *)IdeSecurity,
                                                                  Control,
                                                                  TempEncoded);

                    MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
                    ChgLNVHddIdentifyDataVar(IdentifyDriveInfo, MASTER_HDP, TempEncoded, VALID_HASH_RESULT_LENGTH);

                    LEM_DEBUG (( DEBUG_VERBOSE, "NeedUnlock, SecurityDisablePassword :Status = %x \n",Status));
                }
            }
        }
        else
        {
            //enable input buffer.
            MemSet(TempEncoded, VALID_HASH_RESULT_LENGTH, 0x00);
            
            RevisionCode = 0x02;
            Control = 0x0001;
            
            Status = pEfiLenovoPasswordEncode->EfiLenovoHdpEncode(MailBoxInput.MailboxHdp.NewMhdp,
                                                                  ASSETID_PW_LENGTH,
                                                                  SerialNumber,
                                                                  TempEncoded,
                                                                  ASSETID_PW_LENGTH);
            Status = IdeSecurity->SecuritySetPassword((LEM_HDD_IDE_SECURITY_PROTOCOL *)IdeSecurity,
                                                      Control,
                                                      TempEncoded,
                                                      RevisionCode);

            ChgLNVHddIdentifyDataVar(IdentifyDriveInfo, MASTER_HDP, MailBoxInput.MailboxHdp.NewMhdp, ASSETID_PW_LENGTH);

            LEM_DEBUG (( DEBUG_VERBOSE, "SecuritySetPassword NewMhdp :Status = %x RevisionCode:%x\n",Status,RevisionCode));
        }
    }

ChangeHardDiskPasswordExit:
    ClearMailBoxData();
    
    return  Status;
}

/**
    Procedure:    ChangeHdpByMailBox
    Description:  Change HardDiskPassword By AssetID MailBox
        
    @param[in]ASSETID_MAILBOX_BLOCK_STRUC  MailBoxInput
    
    @retval VOID
    
**/
EFI_STATUS
ChangeHdpByMailBox(
    IN ASSETID_MAILBOX_BLOCK_STRUC  MailBoxInput
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT8           CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2 + ASSETID_PW_LENGTH];
    UINT16          CRC16Value = 0;
    EFI_GUID        gAMITSESetupGuid = AMITSESETUP_GUID;
    AMITSESETUP     AMITSESetupVar;
    UINTN           VariableSize;
    CHAR16          ZeroPassword[SETUP_PASSWORD_LENGTH + 1];
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[assetid] ChangeHDPByMailBox entry \n"));
    
    MemSet(ZeroPassword, sizeof(ZeroPassword), 0 );

    //Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_MAILBOX_BLOCK, 0, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), (UINT8 *)&MailBoxInput); 
    //if(EFI_ERROR(Status)) return Status;    
    
    //if no password update ,return
    if((MemCmp(MailBoxInput.MailboxHdp.NewMhdp, MailBoxInput.MailboxHdp.OldMhdp, ASSETID_PW_LENGTH) || \
        MemCmp(MailBoxInput.MailboxHdp.NewUhdp, MailBoxInput.MailboxHdp.OldUhdp, ASSETID_PW_LENGTH)) && \
        (MailBoxInput.MailboxHdp.ReqType != 0))
    {   
        //Check CRC first
        MemSet(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE-2 + ASSETID_PW_LENGTH , 0x00);
        MemCpy(CRCBuffer, &MailBoxInput, ASSETID_MAILBOX_BLOCK_SIZE-2);        
                
        MemSet(&AMITSESetupVar,sizeof(AMITSESETUP),0x00);
        VariableSize = sizeof(AMITSESETUP);
        Status = pRS->GetVariable(L"AMITSESetup", &gAMITSESetupGuid, NULL, &VariableSize, &AMITSESetupVar);
        
        if(!EFI_ERROR(Status))
        {
            if(AMITSESetupVar.AdminPassword[0] != 0) 
            {
                MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], AMITSESetupVar.AdminPassword, ASSETID_PW_LENGTH);
            } 
            else if(AMITSESetupVar.UserPassword[0] != 0) 
            {
                MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], AMITSESetupVar.UserPassword, ASSETID_PW_LENGTH);
            } 
            else 
            {
                MemSet(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], ASSETID_PW_LENGTH, 0x00);
            }
            

            
            pEfiLenovoPasswordEncode->ComputeBufferCRC(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH, &CRC16Value);
            
            LEM_DEBUG (( DEBUG_VERBOSE, "  CRC16Value %x \n",CRC16Value));
            LEM_DEBUG (( DEBUG_VERBOSE, "  MailBoxInput.MailboxHdp.ValidationCRC %x \n",MailBoxInput.MailboxHdp.ValidationCRC));
            
            //Check mailbox CRC value,and the request statue is not status now!!!
            if(CRC16Value == MailBoxInput.MailboxHdp.ValidationCRC) 
            {
                if((MailBoxInput.MailboxHdp.ReqType == 3) && (CmpBufferData(MailBoxInput.MailboxHdp.OldMhdp, ASSETID_PW_LENGTH, 0)) && \
                    (CmpBufferData(MailBoxInput.MailboxHdp.OldUhdp, ASSETID_PW_LENGTH, 0)))     
                {
                    if(MailBoxInput.MailboxHdp.MessageId = CHANGE_HDP_MESSAGEID)
                    {
                        if((MailBoxInput.MailboxHdp.HddMask >= 0)&&(MailBoxInput.MailboxHdp.HddMask < MAILBOX_HDDMASK_NVMEOFFSET))
                        {
                            Status = CreatUserAndMastHddPassword(MailBoxInput);  
                            if(EFI_ERROR(Status)) return Status;
                        }
                        else
                        {
                            Status = CreatUserAndAdminNVMePassword(MailBoxInput, NVMeDeviceSlot); //EIP577869*
                            if(EFI_ERROR(Status)) return Status;
                        }
                    }
                } 
                else
                {
                    LEM_DEBUG (( DEBUG_VERBOSE, "  MailBoxInput.MailboxHdp.MessageId = %x \n",MailBoxInput.MailboxHdp.MessageId)); //EIP577869*
                    if(MailBoxInput.MailboxHdp.MessageId = CHANGE_HDP_MESSAGEID)
                    {
                        if((MailBoxInput.MailboxHdp.HddMask >= 0) && (MailBoxInput.MailboxHdp.HddMask < MAILBOX_HDDMASK_NVMEOFFSET))
                        {
                            Status = ChangeHardDiskPassword(MailBoxInput);
                            if(EFI_ERROR(Status)) return Status;
                        }
                        else
                        {
                            Status = ChangeNVMePassword(MailBoxInput, NVMeDeviceSlot);
                            LEM_DEBUG (( DEBUG_VERBOSE, "  ChangeNVMePassword Status = %r \n",Status)); //EIP577869*
                            if(EFI_ERROR(Status)) return Status;
                        }
                    }
                }  
            }
        }
    }

    ClearMailBoxData();
    
	return EFI_DEVICE_ERROR;
}

/**
    Procedure:    AssetIDChangeHdp_EntryPoint
    Description:  Entry Point to Change Hdd password by MailBox Data
        
    @param[in]EFI_HANDLE *HandleBuffer
    @param[in]UINTN NumHandles
    
    @retval VOID
    
**/
VOID 
AssetIDChangeHdpEntryPoint(EFI_HANDLE *HandleBuffer, UINTN NumHandles)
{
    EFI_STATUS      Status = EFI_SUCCESS;   
    EFI_HANDLE      PrintedPortHandle = NULL;
    ASSETID_MAILBOX_BLOCK_STRUC   MailBoxInput;

    LEM_DEBUG (( DEBUG_VERBOSE, "[assetid] AssetIDChangeHdpEntryPoint entry \n"));
    
    Status = pBS->LocateProtocol(&gAssetIDProtocolGuid, NULL, &pLenovoAssetIDProtocol);
    if(!EFI_ERROR(Status))
    {
        Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_MAILBOX_BLOCK, 0, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), (UINT8 *)&MailBoxInput); 
        if(EFI_ERROR(Status)) return;
    }
    else
    {
        return;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  MessageId :%x \n",MailBoxInput.MailboxHdp.MessageId));
    if(MailBoxInput.MailboxHdp.MessageId != CHANGE_HDP_MESSAGEID)
    {
        return;
    }
    
    Status = pBS->LocateProtocol(&gEfiLenovoPasswordEncodeProtocolGuid,NULL,&pEfiLenovoPasswordEncode);
    if(EFI_ERROR(Status)) return;
    
    if((MailBoxInput.MailboxHdp.HddMask >= 0) && (MailBoxInput.MailboxHdp.HddMask < MAILBOX_HDDMASK_NVMEOFFSET))
    {
        Status = pBS->LocateProtocol(&gEfiLEMDiskRelatedProtocolGuid,NULL,&pLemDiskRelatedPortocol);
        if(EFI_ERROR(Status)) return;
        
        Status = pLemDiskRelatedPortocol->GetSataDevHandleByPort(MailBoxInput.MailboxHdp.HddMask ,&PrintedPortHandle);
        if(EFI_ERROR(Status) || !PrintedPortHandle)
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "  HDD HANDLE NULL, return here \n"));
            return;
        }
        
    }else{
        NVMeDeviceSlot = GetNVMeDevice();
    }
    
    Status = ChangeHdpByMailBox(MailBoxInput);
    
    return;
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
