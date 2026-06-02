//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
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
// $Header:\LenovoPkg\Universal\LEMHddSecurity\HDDPasswordChecking\HDDPasswordChecking.c   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMHddSecurity\HDDPasswordChecking\HDDPasswordChecking.c $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: HDDPasswordChecking.c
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
#include "HDDPasswordChecking.h"
#include <Protocol\LEMPostFlagProtocol.h>
#include <Pi\PiBootMode.h>
#include <Library\LEMBSPLib.h>
#include <CollectBootInfo.h>
#include <Protocol\CollectBootInfoProtocol.h>
#include <Protocol\LEMFingerPrintProtocol.h>
#include <Protocol\LEMKeyboardLayoutProtocol.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------        
BOOLEAN
PromoteUIUnlockHDD(
  IN  UINT8                     PrintedPortNum,
  IN  LEM_HDD_SECURITY_CONFIG   *SecurityConfig,
  IN  LEM_HDD_SECURITY_PROTOCOL *IDEPasswordSecurity,
  IN  IDENTIFY_DATA             *IdentifyData      
);

BOOLEAN
PromoteUICheckHDDByNvramHdp(
        IN  UINT8                     PrintedPortNum,
        IN  LEM_HDD_SECURITY_CONFIG   *SecurityConfig,
        IN  IDENTIFY_DATA             *IdentifyData
);

BOOLEAN
UnlockHDDWithUSEROrMASTERHDP(
        IN  LEM_HDD_SECURITY_PROTOCOL   *IDEPasswordSecurity,
        IN  UINT8                       PrintedPortNum,
        IN UINT8                        HddPasswordType,
        IN UINT8                        *HashedBuffer,
        IN IDENTIFY_DATA                *IdentifyData
);
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL     *PasswordEncodeProtocol = NULL;
//LEM_PASSWORD_STORE_PROTOCOL           *LemPasswordStoreProtocol = NULL;
UINT8                                   *gRecordPortBuffer = NULL;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:  ReadCmpSmileReq
    Description:  
        
    @param[in]  
    
    @retval EFI_STATUS
    
**/
#if     defined(CMP_SUPPORT) && (CMP_SUPPORT==1)
UINT8 ReadCmpSmileReq()
{
    UINT8        CmpSmileReq = 0;    
    //EFI_GUID    gEfiGlobalVariableGuid     = EFI_GLOBAL_VARIABLE;
    
      VariableSize = sizeof(UINT8);
      Status = pRS->GetVariable(
              L"CmpSmileReq", 
              &gLenovoGlobalVariableGuid, 
              NULL, 
              &VariableSize, 
              &CmpSmileReq
              );
      if(!EFI_ERROR(Status) && (CmpSmileReq == 1))    return CmpSmileReq;
    
    return 0;            
}
#endif

/**
    Procedure:  SignalEndOfHddPasswordUnlockEvent
    Description:  
        
    @param[in]  
    
    @retval EFI_STATUS
    
**/
VOID SignalEndOfHddPasswordUnlockEvent()
{
    EFI_HANDLE  Handle = NULL;
    pBS->InstallProtocolInterface (
        &Handle, &gEndOfHddPasswordUnlockEventGuid, EFI_NATIVE_INTERFACE,NULL
    );
    pBS->UninstallProtocolInterface (
        Handle, &gEndOfHddPasswordUnlockEventGuid, NULL
    );    
}
 
/**
    Procedure:  FreezeHDD
    Description:  Freeze HDD security.
        
    @param[in]  LEM_HDD_SECURITY_PROTOCOL   *IDEPasswordSecurity 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
FreezeHDD(
  IN LEM_HDD_SECURITY_PROTOCOL   *IDEPasswordSecurity        
)
{
    EFI_STATUS  Status = EFI_SUCCESS;

    if(1)   return  EFI_SUCCESS;   //KEEP FOR FURTHER USE.

    Status = IDEPasswordSecurity->SecurityFreezeLock((LEM_HDD_IDE_SECURITY_PROTOCOL *)IDEPasswordSecurity);
    return Status;
}
 
/**
    Procedure:  ThisPortHaveHandled
    Description: Skip the hdd which don't belong to this controller.
        
    @param[in]UINT8  TotalPortNums, 
    @param[in]UINT8  PrintPort
    
    @retval EFI_STATUS
    
**/
BOOLEAN
ThisPortHaveHandled(
    IN  UINT8  TotalPortNums, 
    IN  UINT8  PrintPort
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8  Index = 0;
  
    for(Index=0; Index<TotalPortNums; Index++)
        if(gRecordPortBuffer[Index] == PrintPort)  break;
    
    if(Index>=TotalPortNums)  return    FALSE;
    
    return  TRUE;
}

/**
    Procedure:  InterlinkUnlockHddPassword
    Description: 
        
    @param[in]UINT8  PrintedPortNum
    @param[in]LEM_HDD_SECURITY_PROTOCOL *HddSecurity,
    @param[in]IDENTIFY_DATA             *IdentifyData
    
    @retval BOOLEAN: IsHDDUnlocked
    
**/
BOOLEAN
InterlinkUnlockHddPassword(
  IN  UINT8                     PrintedPortNum,
  IN  LEM_HDD_SECURITY_PROTOCOL *HddSecurity,
  IN  IDENTIFY_DATA             *IdentifyData
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_PASSWORD_STORE_PROTOCOL *gPasswordStoreProtocol = NULL;
    UINT32                      PswSize = 0;
    UINT8                       *Psw = NULL;
    UINT8                       MasterOrUser = USER_HDP;
    BOOLEAN                     IsHDDUnlocked = FALSE;
    
    
    Status = pBS->LocateProtocol(&gLemPasswordStoreProtocolGuid, NULL, (VOID **)&gPasswordStoreProtocol);
    Status = gPasswordStoreProtocol->ReadPreviousStoragePassword(
                    &PswSize, &Psw, &MasterOrUser);
    if(!EFI_ERROR(Status)){
        IsHDDUnlocked = UnlockHDDWithUSEROrMASTERHDP(HddSecurity, PrintedPortNum, MasterOrUser, Psw, IdentifyData);
    }
    
    return IsHDDUnlocked;
}
 
/**
    Procedure:  HDDPasswordChecking
    Description: 
        
    @param[in] 
    
    @retval  
    
**/
VOID HDDPasswordChecking(EFI_HANDLE *HandleBuffer, UINTN NumHandles)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    UINT8                               TotalPortNums = 0;
    UINT8                               PrintedPortNum = 0;
    UINT8                               ActualPortNum = 0;
    UINT8                               i = 0;
    BOOLEAN                             IsHDDUnlocked = FALSE;
    LEM_HDD_SECURITY_CONFIG             SecurityConfig;
    IDENTIFY_DATA                       IdentifyData;
    LEM_HDD_SECURITY_PROTOCOL            *IDEPasswordSecurity = NULL;    
    LEM_DISK_RELATED_PROTOCOL           *LemDiskRelatedPortocol = NULL;
    EFI_CONSOLE_CONTROL_PROTOCOL        *ConsoleControl = NULL;
    LEM_SATA_PORT_OVERRIDE_PROTOCOL     *LemHddPortOverrideProtocol = NULL;
    EFI_BOOT_MODE                       BootMode = GetBootMode();
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]HDDPasswordChecking\n"));

    //Skip HDP Promote if FlashUpdate/Recovery Mode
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
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverrideProtocolGuid,NULL, &LemHddPortOverrideProtocol);
    if(EFI_ERROR(Status))  return ;
    
    //Get the total port numbers.
    Status = LemHddPortOverrideProtocol->ReadSataPortNums(&TotalPortNums);
    if(EFI_ERROR(Status))  return ;
    
    Status = pBS->LocateProtocol(&gEfiLEMDiskRelatedProtocolGuid,NULL, &LemDiskRelatedPortocol);
    if(EFI_ERROR(Status))  return ;
    
// CMP_ASD_AHGUI start
#if    defined(CMP_SUPPORT) && (CMP_SUPPORT==1)
    if(ReadCmpSmileReq()==1) return ;
#endif
// CMP_ASD_AHGUI end    
    
    if(gRecordPortBuffer == NULL){
        Status = pBS->AllocatePool( EfiBootServicesData,TotalPortNums*sizeof(UINT8), &gRecordPortBuffer );
        MemSet(gRecordPortBuffer, TotalPortNums*sizeof(UINT8), 0xff); 
    }
    
    Status = pBS->LocateProtocol(&gEfiLenovoPasswordEncodeProtocolGuid, NULL, (VOID **)&PasswordEncodeProtocol); 
    
    LEM_DEBUG (( DEBUG_VERBOSE, "TotalPortNums=%x\n", TotalPortNums));
    
    for(i = 0; i < TotalPortNums; i ++){
        IsHDDUnlocked = FALSE;  //Re-init
        
        Status = LemHddPortOverrideProtocol->ReadSataPortNumByIndex(0,(UINT8)i,&PrintedPortNum,&ActualPortNum);
        if(EFI_ERROR(Status))   continue;
        
        //Need to check if this port is belong to this controller.
        if(ThisPortHaveHandled(TotalPortNums,PrintedPortNum))   continue;
        
        Status = LemDiskRelatedPortocol->GetLemSecurityProtocolInterface(PrintedPortNum, &IDEPasswordSecurity);
        if(EFI_ERROR(Status))   continue;
        
        Status = LemDiskRelatedPortocol->GetLemHddSecurityConfig(PrintedPortNum, &SecurityConfig, TRUE);
        if(EFI_ERROR(Status))   continue;
        
        gRecordPortBuffer[i] = PrintedPortNum;
        
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]PrintedPortNum %x,Present %x,Supported %x,Enabled %x,Frozen %x,Locked %x\n",
        PrintedPortNum, SecurityConfig.Present, SecurityConfig.Supported, SecurityConfig.Enabled, SecurityConfig.Frozen, SecurityConfig.Locked));
        
        if(!SecurityConfig.Present) continue;
        if(!SecurityConfig.Supported) continue;
        if(!SecurityConfig.Enabled){
            FreezeHDD(IDEPasswordSecurity);
            continue;
        }
        
        if ( SecurityConfig.Frozen) continue;

        if ( SecurityConfig.Locked) {
            Status = LemDiskRelatedPortocol->GetLemDiskIdentifyData(PrintedPortNum, &IdentifyData );
            if(EFI_ERROR(Status))  continue;
            
            //Interlink Unlock
            IsHDDUnlocked = InterlinkUnlockHddPassword(PrintedPortNum, IDEPasswordSecurity, &IdentifyData);
            if(IsHDDUnlocked) continue;
            
            LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]AutoUnlockHDD[%x] = %x \n", i, IsHDDUnlocked));
            
            if(!IsHDDUnlocked){
//                Status = pBS->LocateProtocol (&gEfiConsoleControlProtocolGuid, NULL, &ConsoleControl); 
//                LEM_DEBUG (( DEBUG_VERBOSE, "[HDP] LocateProtocol gEfiConsoleControlProtocolGuid %r \n",Status));
//                if(EFI_ERROR(Status)) break;
                
                IsHDDUnlocked = PromoteUIUnlockHDD(PrintedPortNum, &SecurityConfig, IDEPasswordSecurity , &IdentifyData );
                LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]PromoteUIUnlockHDD[%x]=%x\n",i, IsHDDUnlocked));
            }
            FreezeHDD(IDEPasswordSecurity);
        }
    }
    SignalEndOfHddPasswordUnlockEvent();
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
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
