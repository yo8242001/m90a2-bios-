//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

//**********************************************************************
// $Header: /Alaska/Tools/template.c 6     1/13/10 2:13p Felixp $
//
// $Revision: 6 $
//
// $Date: 1/13/10 2:13p $
//**********************************************************************
// Revision History
// ----------------
// $Log: /Alaska/Tools/template.c $
// 
// 6     1/13/10 2:13p Felixp
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:  NVMePasswordCheck.c
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AMIVfr.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Protocol\AmiKeycode.h>
#include <Protocol\ConsoleControl.h>
#include <Protocol\PciIo.h>
#include <protocol\BlockIo.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <Protocol\LEMHddPasswordStringProtocol.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include "NVMePasswordCheck.h"
#include <Protocol\LEMPostFlagProtocol.h>
#include <Pi\PiBootMode.h>
#include <Library\LEMBSPLib.h>

#include <Protocol\LEMHddPasswordStringProtocol.h>
#include <Protocol\LEMPasswordStoreProtocol.h>

#include "LenovoModulePkg\Universal\LEMNvmeSecurity\LEMNVMeDynamicSetup\LEMNVMeDynamicSetup.h"
#include "NVMePasswordCheck.h"
#include <Protocol\AmiHddSecurity.h>

#include <Protocol\CollectBootInfoProtocol.h>
#include <CollectBootInfo.h>

#include <LenovoModulePkg\Universal\LEMNvmeSecurity\NvmeSecuritySetup\NvmeSecuritySetup.h>
#include <Protocol\LEMFingerPrintProtocol.h>
#include <Protocol\LEMKeyboardLayoutProtocol.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------        
BOOLEAN PromoteUIUnlockNVMe(
  IN  UINT8                             PcieSlot,
  IN  UINT8                             PcieNvmeIndex,
  IN  UINT8                             Hdd_Password_Rev_92,
  IN  AMI_HDD_SECURITY_PROTOCOL         *IDEPasswordSecurity,
  IN  IDENTIFY_CONTROLLER_DATA          *IdentifyData
);

BOOLEAN UnlockNVMeWithUSEROrADMINHDP(
        IN  LEM_HDD_SECURITY_PROTOCOL   *IDEPasswordSecurity,
        IN  UINT8                       PCIeSlotNum,
        IN UINT8                        HddPasswordType,
        IN UINT8                        *HashedBuffer,
        IN IDENTIFY_CONTROLLER_DATA     *IdentifyData,
        IN UINT8                        Hdd_Password_Rev_92
);
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL   *NvmePasswordEncodeProtocol = NULL;
LEM_SATA_PORT_OVERRIDE2_PROTOCOL      *sLEMSataPortOverride2Protocol = NULL;
LEM_DISK_RELATED2_PROTOCOL            *sLEMDiskRelated2Protocol = NULL;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:  SignalEndOfHddPasswordUnlockEvent
    Description:  call back function to in NVMe security setup.
    
    @param[in] VOID 
    
    @retval   
    
**/
static VOID SignalEndOfHddPasswordUnlockEvent()
{
    EFI_HANDLE  Handle = NULL;
    
    
    pBS->InstallProtocolInterface (
        &Handle, &gEndOfHddPasswordUnlockEventGuid, EFI_NATIVE_INTERFACE,NULL
    );
    pBS->UninstallProtocolInterface (
        Handle, &gEndOfHddPasswordUnlockEventGuid, NULL
    );
    
    return;
}

/**
    Procedure:  FingerPrintUnlockNVMePassword
    Description: Get all FingerPrint and try everyone to unlock the NVMe.
    
    @param[in] UINT8                             PCIeSlotNum,
    @param[in] UINT8                             Hdd_Password_Rev_92,
    @param[in] LEM_HDD_SECURITY_PROTOCOL         *IDEPasswordSecurity,
    @param[in] IDENTIFY_CONTROLLER_DATA          *NVMeIdentifyData
    
    @retval   TRUE:  M.2 is unlocked.
              FALSE: M.2 unlock fail.
    
**/
BOOLEAN
FingerPrintUnlockNVMePassword(
  IN  UINT8                             PCIeSlotNum,
  IN  UINT8                             Hdd_Password_Rev_92,
  IN  LEM_HDD_SECURITY_PROTOCOL         *IDEPasswordSecurity,
  IN  IDENTIFY_CONTROLLER_DATA          *NVMeIdentifyData
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_FINGER_PRINT_PROTOCOL   *FingerPrintProtocol = NULL;
    
    
    //If FingerPrint connected
    Status = pBS->LocateProtocol(&gLEMFingerPrintProtocolGuid, NULL, (VOID **)&FingerPrintProtocol);
    if(!EFI_ERROR(Status)){
        Status = FingerPrintProtocol->FingerPrintAuthenticate();
        if(FingerPrintProtocol->AuthenticateStatus == FP_SWIPE_AUTHENTICATE_PASS){
            Status = FingerPrintProtocol->FingerPrintSecurityUnlockStorage(
                    PASSWORD_POST_STATUS_POST_NVMEP, PCIeSlotNum, IDEPasswordSecurity,
                    NVMeIdentifyData->SerialNumber, Hdd_Password_Rev_92);
            
            if(!EFI_ERROR(Status)) return TRUE;
        }
    }
    
    return FALSE;
}
 
/**
    Procedure:  InterlinkUnlockNVMePassword
    Description: Get all FingerPrint and try everyone to unlock the NVMe.
    
    @param[in] UINT8                     PCIeSlotNum,
    @param[in] UINT8                     Hdd_Password_Rev_92,
    @param[in] LEM_HDD_SECURITY_PROTOCOL *HddSecurity,
    @param[in] IDENTIFY_CONTROLLER_DATA  *IdentifyData
    
    @retval   BOOLEAN
    
**/
BOOLEAN
InterlinkUnlockNVMePassword(
  IN  UINT8                     PCIeSlotNum,
  IN  UINT8                     Hdd_Password_Rev_92,
  IN  LEM_HDD_SECURITY_PROTOCOL *HddSecurity,
  IN  IDENTIFY_CONTROLLER_DATA  *IdentifyData
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_PASSWORD_STORE_PROTOCOL *gPasswordStoreProtocol = NULL;
    UINT32                      PswSize = 0;
    UINT8                       *Psw = NULL;
    UINT8                       MasterOrUser = USER_HDP;
    BOOLEAN                     IsNVMeUnlocked = FALSE;
    UINT8                       i;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LHS] InterlinkUnlockNVMePassword\n"));
    Status = pBS->LocateProtocol(&gLemPasswordStoreProtocolGuid, NULL, (VOID **)&gPasswordStoreProtocol);
    Status = gPasswordStoreProtocol->ReadPreviousStoragePassword(
                    &PswSize, &Psw, &MasterOrUser);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LHS] Status = %r\n",Status));
    if(!EFI_ERROR(Status)){
        LEM_DEBUG (( DEBUG_VERBOSE, "PswSize = %x,MasterOrUser = %x\n",PswSize,MasterOrUser));
        LEM_DEBUG (( DEBUG_VERBOSE, "Psw = \n"));
        for(i = 0; i < PswSize; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",*(Psw + i)));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
        IsNVMeUnlocked = UnlockNVMeWithUSEROrADMINHDP(
                            HddSecurity, PCIeSlotNum, MasterOrUser,
                            Psw, IdentifyData, Hdd_Password_Rev_92);
    }
    LEM_DEBUG (( DEBUG_VERBOSE, "[LHS] IsNVMeUnlocked = %x\n",IsNVMeUnlocked));
    return IsNVMeUnlocked;
}

/**
    Procedure:  NVMePasswordCheck
    Description: 
    
    @param[in]EFI_HANDLE *HandleBuffer,
    @param[in]UINTN NumHandles
    
    @retval UINT16      *SecurityStatus
    @retval             Bit 0 : Security Supported
    @retval             Bit 1 : Security Enabled
    @retval             Bit 2 : Security Locked
    @retval             Bit 3 : Security Frozen
    @retval             Bit 4 : Security Count Expired
    @retval             Bit 5 : Enhanced Security Erase supported
    @retval             Bit 6 : Enhanced Security Erase supported
    @retval             Bit 8 : Security Level 0:High, 1:Maximum
**/
VOID NVMePasswordCheck(EFI_HANDLE *HandleBuffer, UINTN NumHandles)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    BOOLEAN                             IsNVMeUnlocked = FALSE;
    LEM_HDD_SECURITY_PROTOCOL           *NVMePasswordSecurity = NULL;
    EFI_CONSOLE_CONTROL_PROTOCOL        *ConsoleControl = NULL;
    EFI_BOOT_MODE                       BootMode;
    UINT8                               TypeIndex = 0;
    UINT16                              IndexOffset = 0;
    UINT16                              PcieSlotMaxIndex = 0;
    LEM_BOOT_DEVICE_INFO_STRUCT         *pNode = NULL;
    IDENTIFY_CONTROLLER_DATA            *NVMeIdentifyData = NULL;
    EFI_HANDLE                          ControllerHandle = NULL;
    UINT8                               NvmeNum = 0, i = 0;
    UINT32                              *NamespaceIds = NULL;
    LDR_NVME_STATUS                     *LdrNvmeStatus = 0;
    UINT8                               Slot = 0;
    UINT8                               PcieNvmeIndex = 0;
    AMI_HDD_SECURITY_FLAGS              SecurityConfig = 0;
    AMI_HDD_PASSWORD_FLAGS              IdePasswordFlags = 0;
    UINT8                               Hdd_Password_Rev_92 = 0;
    //NVME_SECURITY_RECEIVE_BUFFER        *SecReceiveBuffer = NULL;
    EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL *NvmePassThru = NULL;
    LSPO_PCIE_SLOT_NVME                 *PcieSlotNvme = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LHS] NVMePasswordCheck entry \n"));
    
    BootMode = GetBootMode();
    //Skip NVMe Check password if FlashUpdate & Recovery Mode
    if((BootMode == BOOT_ON_FLASH_UPDATE) || (BootMode == BOOT_IN_RECOVERY_MODE)) return;
    
    //
    // If PcdSkipHddPasswordPrompt is true, skip Hdd Password Prompt.
    //
    //if (PcdGetBool (PcdSkipHddPasswordPrompt)) {
    //  return;
    //}
    
#if defined KeyboardLayouts_SUPPORT && KeyboardLayouts_SUPPORT == 1
{
    EFI_GUID            SetupGuid  = SETUP_GUID;
    BOOLEAN             KeyboardsPresent[MAX_KEYBOARD_LAYOUTS];
    UINTN               KeyboardsPresentSize = sizeof(KeyboardsPresent);
    LEM_KEYBOARD_LAYOUT_PROTOCOL *LEMKeyboardLayoutProtocol = NULL;
    BOOLEAN             KBDLayoutSupport = FALSE;
        
    Status = pBS->LocateProtocol(&gLenovoKeyboardLayoutProtocolGuid, NULL, &LEMKeyboardLayoutProtocol);
    if(!EFI_ERROR(Status)){

        KBDLayoutSupport = LEMKeyboardLayoutProtocol->LenovoKeyboardLayoutSupported(LEMKeyboardLayoutProtocol);
        
        if(KBDLayoutSupport){
            Status = pRS->GetVariable( L"KeyboardsPresent", \
                                       &SetupGuid, \
                                       NULL, \
                                       &KeyboardsPresentSize, \
                                       &KeyboardsPresent);
            if(Status == EFI_NOT_FOUND) return;
        }
    }
}
#endif
    
    ControllerHandle = HandleBuffer[0];
    
    Status = pBS->LocateProtocol(&gEfiLenovoPasswordEncodeProtocolGuid, NULL, (VOID **)&NvmePasswordEncodeProtocol); 
    if(EFI_ERROR(Status)) return;
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &sLEMSataPortOverride2Protocol);
    if(EFI_ERROR(Status)) return;
    
    Status = pBS->LocateProtocol(&gEfiLEMDiskRelated2ProtocolGuid, NULL, &sLEMDiskRelated2Protocol);
    if(EFI_ERROR(Status)) return;
    
    Status = sLEMDiskRelated2Protocol->GetNvmePassThruByHddSecEndHandle(ControllerHandle, &NvmePassThru, &NvmeNum, &NamespaceIds);
    LEM_DEBUG (( DEBUG_INFO, "[LHS] GetNvmePassThruByHddSecEndHandle %r NvmeNum %x \n",Status,NvmeNum));
    if(EFI_ERROR(Status)) return;
    
    for(i = 0; i < NvmeNum; i++){
        Status = sLEMDiskRelated2Protocol->GetPcieNvmeStatus(NvmePassThru, NamespaceIds[i], &LdrNvmeStatus);
        LEM_DEBUG (( DEBUG_INFO, "[LHS] GetPcieNvmeStatus %r LdrNvmeStatus %x \n",Status,*LdrNvmeStatus));
        if(EFI_ERROR(Status)) continue;
        if((*LdrNvmeStatus) & LDR_NVME_POST_PASSWORD_CHECKED) continue;
        
        Status = sLEMSataPortOverride2Protocol->ReadPcieNvmeDeviceByPassthru(sLEMSataPortOverride2Protocol, NvmePassThru, NamespaceIds[i], &PcieSlotNvme);
        LEM_DEBUG (( DEBUG_INFO, "[LHS] ReadPcieNvmeIndexByHandle %r \n",Status));
        if(EFI_ERROR(Status)) continue;
        Slot = PcieSlotNvme->LspoPcieSlot->Slot;
        PcieNvmeIndex = PcieSlotNvme->PsnIndex;
        LEM_DEBUG (( DEBUG_INFO, "[LHS] Slot %x PcieNvmeIndex %x \n",Slot,PcieNvmeIndex));
        
        Status = sLEMDiskRelated2Protocol->GetPcieNvmeSecurityProtocol(Slot, PcieNvmeIndex, &NVMePasswordSecurity);
        LEM_DEBUG (( DEBUG_INFO, "[LHS] GetPcieNvmeSecurityProtocol %r \n",Status));
        if(EFI_ERROR(Status)) continue;
        
        Status = NVMePasswordSecurity->ReturnSecurityStatus(NVMePasswordSecurity, &SecurityConfig);
        LEM_DEBUG (( DEBUG_INFO, "[LHS] ReturnSecurityStatus %r SecurityConfig %x \n",Status,SecurityConfig));
        if(EFI_ERROR(Status)) continue;
        
        Status = NVMePasswordSecurity->ReturnIdePasswordFlags(NVMePasswordSecurity, &IdePasswordFlags);
        if(EFI_ERROR(Status)) continue;
        
        Status = sLEMDiskRelated2Protocol->GetPcieNvmeIdentifyData(Slot, PcieNvmeIndex, &NVMeIdentifyData);
        if(EFI_ERROR(Status)) continue;
        
        //Status = sLEMDiskRelated2Protocol->GetPcieNvmeSecReceiveBuffer(Slot, PcieNvmeIndex, &SecReceiveBuffer);
        //if(EFI_ERROR(Status)) continue;
        //Hdd_Password_Rev_92 = (UINT8)(((SecReceiveBuffer->MasterPwdIdentifier>>8) | \
        //        (SecReceiveBuffer->MasterPwdIdentifier<<8)) & 0x0003);
        if(IdePasswordFlags & 0x00020000){
            Hdd_Password_Rev_92 = Rev92_USER_ADMIN;
        }else if(IdePasswordFlags & 0x00010000){
            Hdd_Password_Rev_92 = Rev92_ADMIN;
        }
        LEM_DEBUG (( DEBUG_INFO, "[LHS] Hdd_Password_Rev_92 = %x \n",Hdd_Password_Rev_92));
        
        if(!(SecurityConfig & SECURITY_STATUS_SUPPORTED)) continue;  //Supported
        if(!(SecurityConfig & SECURITY_STATUS_ENABLED)) continue;    //Enabled
        if(SecurityConfig & SECURITY_STATUS_FROZEN) continue;     //Frozen
        if(SecurityConfig & SECURITY_STATUS_LOCKED){           //Locked
            //Interlink Unlock
            IsNVMeUnlocked = InterlinkUnlockNVMePassword(Slot, Hdd_Password_Rev_92, NVMePasswordSecurity, NVMeIdentifyData);
            LEM_DEBUG (( DEBUG_INFO, "[LHS] InterlinkUnlockNVMePassword IsNVMeUnlocked %x \n",IsNVMeUnlocked));
            if(!IsNVMeUnlocked){
//                Status = pBS->LocateProtocol(&gEfiConsoleControlProtocolGuid, NULL, &ConsoleControl); 
//                LEM_DEBUG (( DEBUG_VERBOSE, "[NVMe] LocateProtocol gEfiConsoleControlProtocolGuid %r \n",Status));
//                if(EFI_ERROR(Status)) break;
                
                IsNVMeUnlocked = PromoteUIUnlockNVMe(Slot, PcieNvmeIndex, Hdd_Password_Rev_92, NVMePasswordSecurity, NVMeIdentifyData );
            }
        }
        
        (*LdrNvmeStatus) = (*LdrNvmeStatus) | LDR_NVME_POST_PASSWORD_CHECKED;
        LEM_DEBUG (( DEBUG_INFO, "[LHS] LdrNvmeStatus %x \n",*LdrNvmeStatus));
    }
    
    SignalEndOfHddPasswordUnlockEvent();
}
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
