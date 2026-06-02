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

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <EFI.h>
#include <token.h>
#include "minisetup.h"
#include <Protocol\PasswordEncodeProtocol.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <minisetupext.h>
#include "ExBootSequenceCommon.h"
#include "ExBootSequenceGuid.h"
#include <Protocol\CollectBootInfoProtocol.h>
#include <CollectBootInfo.h>
#include "ExBootItemDispatcher.h"

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------
extern VOID* AllocateDefaultPool(IN UINTN Size);
extern BOOLEAN InFastBootPath();
extern VOID SetFastBootVarBbsPopupCalled();
extern COLLECT_BOOT_INFO_PROTOCOL *gCollectBootInfoProtocol;
extern EX_BOOT_ITEM_DISPATCHER_PROTOCOL *gExBootItemDispatcherProtocol;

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
    DmpBootOrder

    @param UINT16 *BootOrder
    @param UINTN   Size
    
    @retval 
    
**/
VOID
DmpBootOrder(UINT16 *BootOrder, UINTN Size)
{
    UINT16 i = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] BootOrder \n"));
    LEM_DEBUG (( DEBUG_VERBOSE , "\n"));
    
    LEM_DEBUG (( DEBUG_VERBOSE , "\n"));
    for(i = 0; i < Size/sizeof(UINT16); i++) {
        LEM_DEBUG (( DEBUG_VERBOSE , "%04x  ",BootOrder[i]));
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "\n"));
    
}

/**
    SwitchBootOrder

    @param UINT16 **BootOrder
    @param UINTN    Size
    @param UINT16   Boot
    @param UINT16   Index
    
    @retval 
    
**/
VOID
SwitchBootOrder(UINT16 **BootOrder, UINTN Size, UINT16 Boot, UINT16 Index)
{
    UINT16 i = 0;
    UINT16 SwapIndex = 0xffff;
    UINT16 SwapBuffer = 0xffff;
    
    
    if((*BootOrder)[Index] == Boot) 
        return;
    
    for(i = 0; i < Size/sizeof(UINT16); i++) {
        if(Boot == (*BootOrder)[i]) {
            SwapIndex = i;
            SwapBuffer = (*BootOrder)[Index];
            (*BootOrder)[Index] = Boot;
            (*BootOrder)[SwapIndex] = SwapBuffer;
            break;
        }
    }
    
    return;
}

/**
    DeacticveBootOption

    @param UINT16   Boot
    
    @retval 
    
**/
VOID
DeacticveBootOption(UINT16 Boot)
{
    UINT16 i = 0;
    
    
    for(i = 0; i < gBootOptionCount; i++) {
        
        if(Boot == gBootData[i].Option) {
            gBootData[i].Active &= ~(LOAD_OPTION_ACTIVE);
        }
    }
    
}

/**
    ActicveBootOption

    @param UINT16   Boot
    
    @retval 
    
**/
VOID
ActicveBootOption(UINT16 Boot)
{
    UINT16 i = 0;
    
    
    for(i = 0; i < gBootOptionCount; i++) {
        
        if(Boot == gBootData[i].Option) {
            gBootData[i].Active |= (LOAD_OPTION_ACTIVE);
        }
    }
}

/**
    SetExBootOrderHook

    @param NULL
    
    @retval 
    
**/
VOID
SetExBootOrderHook(VOID)
{
    EFI_STATUS Status = EFI_SUCCESS;
    LEM_POST_FLAG_PROTOCOL *PostFlagProtocol = NULL;
    UINT8 Current = 0;
    EX_BOOT_SEQUENCE_ITEM *ExBootSequenceItem = NULL;
    UINTN ExBootSequenceSize = 0;
    UINT16 *BootOrder = NULL;
    UINT32 Attribute = 0;
    UINTN BootOrderSize=0;
    UINT16 Count = 0;
    UINT16 Index = 0;
    UINT16 Location = 0;
    UINT16 i = 0;
    UINT16 Offset = 0;
    UINT8 *ExcludeExBootItem = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] SetExBootOrderHook \n"));
    
    if(InFastBootPath()) return;
    
    ExBootSequenceItem = VarGetNvramName(ExPrimaryBootSequenceVarName, &gExBootManagerGuid, NULL, &ExBootSequenceSize);
    
    if(ExBootSequenceItem == NULL) return;
    
    BootOrder = VarGetNvramName(L"BootOrder", &gEfiGlobalVariableGuid, &Attribute, &BootOrderSize);
    
    //ExbootOrder = AllocateDefaultPool(BootOrderSize);
    DmpBootOrder(BootOrder, BootOrderSize);
    
    ExcludeExBootItem = AllocateDefaultPool(50*sizeof(STORE_EX_BOOT_ITEM) + 1);
    
    ExcludeExBootItem[0] = IsLEMManufacturingMode();
    
    for(Count = 0; Count < ExBootSequenceSize/sizeof(EX_BOOT_SEQUENCE_ITEM); Count++) {
        
        if((&ExBootSequenceItem[Index])->ItemType == EX_BLANK_SUBTITLE) {
            
            if((&ExBootSequenceItem[Index])->ItemLinked.Junction == 0xff)
                break;
            
            Index = (&ExBootSequenceItem[Index])->ItemLinked.Junction;
            
            continue;
        }else {
            Index = (&ExBootSequenceItem[Index])->PostIndex;
        }
        
        LEM_DEBUG (( DEBUG_VERBOSE , "  (&ExBootSequenceItem[Index])->ItemType %x %x\n",Index,(&ExBootSequenceItem[Index])->ItemType));
        LEM_DEBUG (( DEBUG_VERBOSE , "  (&ExBootSequenceItem[Index])->OptionNum %x %x\n",Index,(&ExBootSequenceItem[Index])->OptionNum));
        LEM_DEBUG (( DEBUG_VERBOSE , "\n"));
        
        if((&ExBootSequenceItem[Index])->OptionNum != 0xffff) {
            SwitchBootOrder(&BootOrder, BootOrderSize, (&ExBootSequenceItem[Index])->OptionNum, Location++);
        }
        
        if((&ExBootSequenceItem[Index])->Block == EX_EXCLUDE_BLOCK) {
            DeacticveBootOption((&ExBootSequenceItem[Index])->OptionNum);
            ((STORE_EX_BOOT_ITEM*)(ExcludeExBootItem + 1))[Offset].Type = (&ExBootSequenceItem[Index])->ItemType;
            ((STORE_EX_BOOT_ITEM*)(ExcludeExBootItem + 1))[Offset].Index = (&ExBootSequenceItem[Index])->ItemLinked.Index;
            ((STORE_EX_BOOT_ITEM*)(ExcludeExBootItem + 1))[Offset].BootOption = (&ExBootSequenceItem[Index])->OptionNum;
            Offset++;
        } else {
            ActicveBootOption((&ExBootSequenceItem[Index])->OptionNum);
        }
    }
    DmpBootOrder(BootOrder, BootOrderSize);
    Status = VarSetNvramName(L"BootOrder", &gEfiGlobalVariableGuid, Attribute, BootOrder, BootOrderSize);
    
    //If all boot options of one device are in exclude list, this device will be recorded into "ExExcludeBootOption" variable; If the boot options of one device are both in exclude list and uefi list,  those options in exclude list will be recorded into "ExExcludeBootOption" variable.
    for(i = 0; i < Offset; i++){
        for(Count = 0; Count < ExBootSequenceSize/sizeof(EX_BOOT_SEQUENCE_ITEM); Count++) {
            if(((STORE_EX_BOOT_ITEM*)(ExcludeExBootItem + 1))[i].Type == (&ExBootSequenceItem[Count])->ItemType && ((STORE_EX_BOOT_ITEM*)(ExcludeExBootItem + 1))[i].Index == (&ExBootSequenceItem[Count])->ItemLinked.Index){
                if((&ExBootSequenceItem[Count])->Block != EX_EXCLUDE_BLOCK) break;
            }
        }
        if(Count == ExBootSequenceSize/sizeof(EX_BOOT_SEQUENCE_ITEM)) ((STORE_EX_BOOT_ITEM*)(ExcludeExBootItem + 1))[i].BootOption = 0xffff;
    }

    Status = VarSetNvramName(ExExcludeBootOptionVarName,
                             &gExBootManagerGuid,
                             EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                             ExcludeExBootItem,
                             (Offset + 1) * sizeof(STORE_EX_BOOT_ITEM) + 1);
    LEM_DEBUG (( DEBUG_VERBOSE , "  VarSetNvramName ExExcludeBootOption %r \n", Status));
    
    MemFreePointer((VOID**) &ExcludeExBootItem);

    //Save boot options
    for(i = 0; i < gBootOptionCount; i++) {
        
        CHAR16 *VarName = L"BootXXXX";
        BOOT_OPTION *pOption;
        UINTN OptionSize;
        
        OptionSize = 0; 
        pOption = NULL;
        SPrint(VarName, sizeof(CHAR16) * (EfiStrLen(VarName )+1), gBootFormarSpecifier, gBootData[i].Option);
        pOption = (BOOT_OPTION *)VarGetNvramName(VarName, &gEfiGlobalVariableGuid, NULL, &OptionSize);
        
        pOption->Active = gBootData[i].Active;
        Status = VarSetNvramName(VarName,
                        &gEfiGlobalVariableGuid,
                        EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                        pOption,
                        OptionSize);
        LEM_DEBUG (( DEBUG_VERBOSE , "  Set BootXXXX Option %x Active %x \n",gBootData[i].Option, gBootData[i].Active));
        MemFreePointer((VOID **)&pOption);
    }
    
    return;
}

/**
    PriorOptionBootProcess

    @param NULL
    
    @retval 
    
**/
VOID PriorOptionBootProcess(VOID)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINTN         OrderSize = 0;
    UINT32        Attribute = 0;
    UINTN         Count = 0;
    UINT8         i = 0, j = 0;
    UINT16        *ExBootOrder = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Ex Boot Sequence] PriorOptionBootProcess entry \n"));
    
    ExBootOrder = VarGetNvramName( ExBootOrderVarName, &gExBootManagerGuid, &Attribute, &OrderSize);
    if(ExBootOrder == NULL) return;
    Count = OrderSize / sizeof (UINT16);

    for(i = 0; i < Count && ExBootOrder[i] != 0xffff; i++) {
        
        for(j = 0; j < gBootOptionCount; j++) {
            
            LEM_DEBUG (( DEBUG_VERBOSE , "  ExBootOrder[i] %x \n",ExBootOrder[i]));
               if(gBootData[j].Option == ExBootOrder[i]) {
                   Status = BootLaunchBootNow(j, POPUP_MENU_SHOW_ALL_BBS_DEVICES);
               }
        }
    }
   
    return;
}

/**
    Procedure:   ExBbsBoot
    Description:  
    
    @param  
    
    @retval 
**/
VOID ExBbsBoot(VOID)
{
    SetFastBootVarBbsPopupCalled();
    
    return; //Bbs Popup boot fail ,follow BOOT_FLOW_CONDITION_NORMAL
}

/**
    KeepBootOrderAfterFlashUpdate

    @param NULL
    
    @retval 
    
**/
VOID KeepBootOrderAfterFlashUpdate()
{
    EFI_STATUS    Status = EFI_SUCCESS;
    EX_BOOT_SEQUENCE_ITEM *ExPrimaryBootSequenceItem = NULL;
    UINTN VarSize = 0;
    UINT8 Index = 0,Temp = 0,ItemIndex = 0;
    UINT16 *RestoreBootOrder = NULL;
    UINT8 i = 0, j = 0;
    BACKUP_EX_BOOT_SEQUENCE_ITEM   *BackUpExItem = NULL;
    UINT16 *BootOrder = NULL;
    UINTN BootOrderSize = 0;
    UINT32 Attribute=0;
    EX_BOOT_ITEM_STRUCT *ItemBuffer = NULL;
    EFI_BOOT_MODE BootMode;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Ex Boot Sequence] KeepBootOrderAfterFlashUpdate \n"));
    
    BootMode = GetBootMode();
    
    if((BootMode == BOOT_ON_FLASH_UPDATE)||(BootMode == BOOT_IN_RECOVERY_MODE)) return;
    
    (VOID*)ExPrimaryBootSequenceItem = VarGetNvramName(L"BuckupExPrimaryBootSequence", &gLenovoGlobalVariableGuid, NULL, &VarSize);
    
    if(ExPrimaryBootSequenceItem == NULL) return;
    
    if(gExBootItemDispatcherProtocol == NULL) return;

    for(i = 0; i < 6; i++) {
           if(ExPrimaryBootSequenceItem[i].ItemType == EX_UEFI_SUBTITLE) {
               Index = i;
               do{
                   Temp = ExPrimaryBootSequenceItem[Index].PostIndex;
                   
                   if(ExPrimaryBootSequenceItem[Temp].ItemType == EX_BLANK_SUBTITLE) break;
                   
                   BackUpExItem[ItemIndex].Type = ExPrimaryBootSequenceItem[Temp].ItemType;
                   BackUpExItem[ItemIndex].Index = ExPrimaryBootSequenceItem[Temp].ItemLinked.Index;
                   BackUpExItem[ItemIndex].BootOption = 0xffff;
                   BackUpExItem[ItemIndex].IsActive = TRUE;
                   ItemIndex++;
                   
                   Index = Temp;
                           
               }while(TRUE);
           }
           
           if(ExPrimaryBootSequenceItem[i].ItemType == EX_LEGACY_SUBTITLE) {
               Index = i;
               do{
                   Temp = ExPrimaryBootSequenceItem[Index].PostIndex;
                   
                   if(ExPrimaryBootSequenceItem[Temp].ItemType == EX_BLANK_SUBTITLE) break;
                   
                   BackUpExItem[ItemIndex].Type = ExPrimaryBootSequenceItem[Temp].ItemType;
                   BackUpExItem[ItemIndex].Index = ExPrimaryBootSequenceItem[Temp].ItemLinked.Index;
                   BackUpExItem[ItemIndex].BootOption = 0xffff;
                   BackUpExItem[ItemIndex].IsActive = TRUE;
                   ItemIndex++;
                   
                   Index = Temp;
                           
               }while(TRUE);
           }
           
           if(ExPrimaryBootSequenceItem[i].ItemType == EX_EXCLUDE_SUBTITLE) {
               Index = i;
               do{
                   Temp = ExPrimaryBootSequenceItem[Index].PostIndex;
                   
                   if(ExPrimaryBootSequenceItem[Temp].ItemType == EX_BLANK_SUBTITLE) break;
                   
                   BackUpExItem[ItemIndex].Type = ExPrimaryBootSequenceItem[Temp].ItemType;
                   BackUpExItem[ItemIndex].Index = ExPrimaryBootSequenceItem[Temp].ItemLinked.Index;
                   BackUpExItem[ItemIndex].BootOption = 0xffff;
                   BackUpExItem[ItemIndex].IsActive = FALSE;
                   ItemIndex++;
                   
                   Index = Temp;
                           
               }while(TRUE);
           }
           
           if(ExPrimaryBootSequenceItem[i].ItemLinked.Junction == 0xff && ExPrimaryBootSequenceItem[i].PostIndex == 0xff) break;
    }
    
    BootOrder = VarGetNvramName(L"BootOrder", &gEfiGlobalVariableGuid, &Attribute, &BootOrderSize);
    
    for(i = 0; i < BootOrderSize/sizeof(UINT16); i++){
        Status = gExBootItemDispatcherProtocol->GetExBootItem(BootOrder[i], &ItemBuffer);
        if(!EFI_ERROR(Status)) {
            for(j = 0; j < ItemIndex; j++){
                if(ItemBuffer->Type == BackUpExItem[j].Type && ItemBuffer->Index == BackUpExItem[j].Index){
                    if(BackUpExItem[j].BootOption == 0xffff){
                        BackUpExItem[j].BootOption = ItemBuffer->BootNumber;
                        ItemBuffer->IsActive = BackUpExItem[j].IsActive;
                        break;
                    }
                }
            }
            if(j == ItemIndex){
                BackUpExItem[ItemIndex].Type = ItemBuffer->Type;
                BackUpExItem[ItemIndex].Index = ItemBuffer->Index;
                BackUpExItem[ItemIndex].BootOption = ItemBuffer->BootNumber;
                BackUpExItem[ItemIndex].IsActive = ItemBuffer->IsActive;
                ItemIndex++;
            }

        }
    }
    
    Index = 0;
    for(i = 0; i < ItemIndex; i++){
        LEM_DEBUG (( DEBUG_VERBOSE , "[IG] Buckup Item Type = %x, Index = %x, BootOption = %x \n", BackUpExItem[i].Type, BackUpExItem[i].Index,  BackUpExItem[i].BootOption ));
        if(BackUpExItem[i].BootOption != 0xffff){
            BootOrder[Index++] = BackUpExItem[i].BootOption;
        }
    }

    Status = VarSetNvramName( L"BootOrder", &gEfiGlobalVariableGuid, Attribute, BootOrder, BootOrderSize);
    
    Status = VarSetNvramName( L"BuckupExPrimaryBootSequence", &gLenovoGlobalVariableGuid, 0, 0, 0);
}
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
/**
    ResetBackupBootOrderHook

    @param NULL
    
    @retval 
    
**/
VOID ResetBackupBootOrderHook()
{
    EFI_STATUS    Status = EFI_SUCCESS;
    EX_BOOT_SEQUENCE_ITEM *ExPrimaryBootSequenceItem = NULL;
    UINTN VarSize = 0;
    UINT8 Index = 0,ItemIndex = 0;
    UINT8 i = 0, j = 0;
    STORE_EX_BOOT_ITEM   *BackUpExItem = NULL;
    UINT16 *BootOrder = NULL;
    UINTN BootOrderSize = 0;
    UINT32 Attribute=0;
    EX_BOOT_ITEM_STRUCT *ItemBuffer = NULL;
    EFI_BOOT_MODE BootMode;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Ex Boot Sequence] ResetBackupBootOrderHook \n"));
    
    BootMode = GetBootMode();
    
    if((BootMode == BOOT_ON_FLASH_UPDATE)||(BootMode == BOOT_IN_RECOVERY_MODE)) return;
    
    if(InFastBootPath()) return;
    
    //According BackupExPrimaryBootSequence variable to reset boot order, WMI and bios update will create this variable to adjust or keep boot order 
    (VOID*)ExPrimaryBootSequenceItem = VarGetNvramName(L"BackupExPrimaryBootSequence", &gLenovoGlobalVariableGuid, NULL, &VarSize);
    
    if(ExPrimaryBootSequenceItem == NULL) return;
    
    if(gExBootItemDispatcherProtocol == NULL) return;
    
    BackUpExItem = AllocateDefaultPool(50*sizeof(STORE_EX_BOOT_ITEM));

    for(i = 0; i < 6; i++) {
           if(ExPrimaryBootSequenceItem[i].ItemType == EX_UEFI_SUBTITLE) {
               Index = i;
               do{
                   Index = ExPrimaryBootSequenceItem[Index].PostIndex;
                   
                   if(ExPrimaryBootSequenceItem[Index].ItemType == EX_BLANK_SUBTITLE) break;
                   
                   BackUpExItem[ItemIndex].Type = ExPrimaryBootSequenceItem[Index].ItemType;
                   BackUpExItem[ItemIndex].Index = ExPrimaryBootSequenceItem[Index].ItemLinked.Index;
                   BackUpExItem[ItemIndex].BootOption = 0xffff;
                   ItemIndex++;
                           
               }while(TRUE);
           }
           
           if(ExPrimaryBootSequenceItem[i].ItemType == EX_LEGACY_SUBTITLE) {
               Index = i;
               do{
                   Index = ExPrimaryBootSequenceItem[Index].PostIndex;
                   
                   if(ExPrimaryBootSequenceItem[Index].ItemType == EX_BLANK_SUBTITLE) break;
                   
                   BackUpExItem[ItemIndex].Type = ExPrimaryBootSequenceItem[Index].ItemType;
                   BackUpExItem[ItemIndex].Index = ExPrimaryBootSequenceItem[Index].ItemLinked.Index;
                   BackUpExItem[ItemIndex].BootOption = 0xffff;
                   ItemIndex++;
                           
               }while(TRUE);
           }
           
           if(ExPrimaryBootSequenceItem[i].ItemType == EX_EXCLUDE_SUBTITLE) {
               Index = i;
               do{
                   Index = ExPrimaryBootSequenceItem[Index].PostIndex;
                   
                   if(ExPrimaryBootSequenceItem[Index].ItemType == EX_BLANK_SUBTITLE) break;
                   
                   BackUpExItem[ItemIndex].Type = ExPrimaryBootSequenceItem[Index].ItemType;
                   BackUpExItem[ItemIndex].Index = ExPrimaryBootSequenceItem[Index].ItemLinked.Index;
                   BackUpExItem[ItemIndex].BootOption = 0xffff;
                   ItemIndex++;
                           
               }while(TRUE);
           }
           
           if(ExPrimaryBootSequenceItem[i].ItemLinked.Junction == 0xff && ExPrimaryBootSequenceItem[i].PostIndex == 0xff) break;
    }
    
    BootOrder = VarGetNvramName(L"BootOrder", &gEfiGlobalVariableGuid, &Attribute, &BootOrderSize);
    
    for(i = 0; i < BootOrderSize/sizeof(UINT16); i++){
        Status = gExBootItemDispatcherProtocol->GetExBootItem(BootOrder[i], &ItemBuffer);
        if(!EFI_ERROR(Status)) {
            for(j = 0; j < ItemIndex; j++){
                if(ItemBuffer->Type == BackUpExItem[j].Type && ItemBuffer->Index == BackUpExItem[j].Index){
                    if(BackUpExItem[j].BootOption == 0xffff){
                        BackUpExItem[j].BootOption = ItemBuffer->BootNumber;
                        break;
                    }
                }
            }
            if(j == ItemIndex){
                BackUpExItem[ItemIndex].Type = ItemBuffer->Type;
                BackUpExItem[ItemIndex].Index = ItemBuffer->Index;
                BackUpExItem[ItemIndex].BootOption = ItemBuffer->BootNumber;
                ItemIndex++;
            }

        }
    }
    
    Index = 0;
    for(i = 0; i < ItemIndex; i++){
        if(BackUpExItem[i].BootOption != 0xffff){
            BootOrder[Index++] = BackUpExItem[i].BootOption;
        }
    }

    Status = VarSetNvramName( L"BootOrder", &gEfiGlobalVariableGuid, Attribute, BootOrder, BootOrderSize);
    
    Status = VarSetNvramName( L"BackupExPrimaryBootSequence", &gLenovoGlobalVariableGuid, 0, 0, 0);
    
    MemFreePointer((VOID**) &BackUpExItem);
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
