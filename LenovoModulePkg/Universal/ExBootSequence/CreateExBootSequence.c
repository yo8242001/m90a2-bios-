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
// $Header:\LenovoPkg\Universal\ExBootSequence\CreateExBootSequence.c $
//
// $Revision: 1 $
//
// $Date: 2018/04/23 11:20:49 IvanHu $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ExBootSequence\CreateExBootSequence.c $
//
// 1. 2018/04/23 11:20:49 IvanHu $
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: CreateExBootSequence.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <token.h>
#include <Setup.h>
#include "minisetup.h"
#include <setupdata.h>
#include <build\autoid.h>
#include <GenericVar.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <Protocol\CollectBootInfoProtocol.h>
#include <CollectBootInfo.h>
#include <minisetupext.h>
#include "ExBootSequenceCommon.h"
#include "ExBootSequenceGuid.h"
#include "ExBootItemDispatcher.h"

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------
extern VOID* AllocateDefaultPool(IN UINTN Size);
extern BOOLEAN InFastBootPath();

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------
EX_BOOT_SEQUENCE_ITEM *TempExBootSequenceItem = NULL;
//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------
COLLECT_BOOT_INFO_PROTOCOL *gCollectBootInfoProtocol = NULL;
EX_BOOT_ITEM_DISPATCHER_PROTOCOL *gExBootItemDispatcherProtocol = NULL;
EFI_GUID gExBootItemDispatcherProtocolGuid = EX_BOOT_ITEM_DISPATCHER_PROTOCOL_GUID;

UINT8 DeviceIndex = 0;
extern UINT16 gExOrderedListVisibleItemCount ; // EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324.  +
//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------

/**
    DumpVariavle

    @param EX_BOOT_SEQUENCE_ITEM  *Buffer,
    @param UINTN                   Count,
    
    @retval 
    
**/
VOID
DumpVariavle(EX_BOOT_SEQUENCE_ITEM *Buffer, UINTN Count)
{
    UINT8 i = 0;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "\n \n[Lenovo Boot Sequence]  dumpvariable \n \n"));
    LEM_DEBUG (( DEBUG_VERBOSE , "----------------------------------------\n"));
    LEM_DEBUG (( DEBUG_VERBOSE , "i   Type   Index   Pre    Post    Option \n"));
    for(i = 0; i < Count; i++)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  %x    %x    %02x  %02x  %02x   %04x \n",
                                        i,
                                              Buffer[i].ItemType,
                                                    Buffer[i].ItemLinked.Index,
                                                          Buffer[i].PreIndex,
                                                                Buffer[i].PostIndex,
                                                                       Buffer[i].OptionNum));
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "----------------------------------------\n"));
    
    return ; 
}

/**
    AddExBootSequence

    @param EX_BOOT_SEQUENCE_ITEM  *ExSeqBuffer
    @param EX_BOOT_ITEM_STRUCT    *ExItemBuffer
    @param UINT16                  MaxCount
    
    @retval 
    
**/
EFI_STATUS
AddExBootSequence(EX_BOOT_SEQUENCE_ITEM *ExSeqBuffer, EX_BOOT_ITEM_STRUCT *ExItemBuffer, UINT16 MaxCount)
{
    UINT8 PreIndex = 0xff;
    UINT8 EndIndex = 0xff;
    UINT8 CurrentIndex = 0;
    
    for(CurrentIndex = 0; CurrentIndex < MaxCount; CurrentIndex++) {
        if((&ExSeqBuffer[CurrentIndex])->ItemType == 0xff)
            break;
    }

    if(ExItemBuffer->IsUefi) {
        (&ExSeqBuffer[CurrentIndex])->Status = EX_UEFI_ITEM;
        (&ExSeqBuffer[CurrentIndex])->Block = EX_UEFI_BLOCK;
    }else {
        (&ExSeqBuffer[CurrentIndex])->Status = EX_LEGACY_ITEM;
        (&ExSeqBuffer[CurrentIndex])->Block = EX_LEGACY_BLOCK;
    }
    
    if(!ExItemBuffer->IsActive) {
        (&ExSeqBuffer[CurrentIndex])->Block = EX_EXCLUDE_BLOCK;
    }
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. >> +
    if((&ExSeqBuffer[CurrentIndex])->Status == EX_LEGACY_ITEM || 
       (&ExSeqBuffer[CurrentIndex])->Status == EX_UEFI_ITEM ||
       (&ExSeqBuffer[CurrentIndex])->Block == EX_EXCLUDE_BLOCK){
        gExOrderedListVisibleItemCount++;      
    }
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. << +
   
    (&ExSeqBuffer[CurrentIndex])->ItemType = ExItemBuffer->Type;
    (&ExSeqBuffer[CurrentIndex])->ItemLinked.Index = ExItemBuffer->Index;
    (&ExSeqBuffer[CurrentIndex])->OptionNum = ExItemBuffer->BootNumber;
    
    if((&ExSeqBuffer[CurrentIndex])->Block == EX_UEFI_BLOCK) {
        EndIndex = 0x1;
        PreIndex = (&ExSeqBuffer[EndIndex])->PreIndex;
    }else if((&ExSeqBuffer[CurrentIndex])->Block == EX_LEGACY_BLOCK) {
        EndIndex = 0x3;
        PreIndex = (&ExSeqBuffer[EndIndex])->PreIndex;
    }else {
        EndIndex = 0x5;
        PreIndex = (&ExSeqBuffer[EndIndex])->PreIndex;

    }
    
    (&ExSeqBuffer[PreIndex])->PostIndex = CurrentIndex;
    (&ExSeqBuffer[CurrentIndex])->PostIndex = EndIndex;
    
    (&ExSeqBuffer[EndIndex])->PreIndex = CurrentIndex;
    (&ExSeqBuffer[CurrentIndex])->PreIndex = PreIndex; 
    
    DumpVariavle(ExSeqBuffer, MaxCount);
    
    return EFI_SUCCESS;
}

/**
    CreatExBootSequenceVar

    @param EX_BOOT_SEQUENCE_ITEM **ReturnBuffer,
    @param UINTN                  *ReturnSize
    
    @retval 
    
**/
EFI_STATUS
CreatExBootSequenceVar(EX_BOOT_SEQUENCE_ITEM **ReturnBuffer, UINTN *ReturnSize)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINT8 i = 0;
    UINTN BootOrderSize = 0;
    UINT16 *BootOrder = NULL;
    UINTN BootOrderCount = 0;
    EX_BOOT_ITEM_STRUCT *ItemBuffer = NULL;
    EX_BOOT_SEQUENCE_ITEM *SeqBuffer = NULL;
    UINTN SeqCount = 0;
    UINTN SeqSize = 0;
#if (defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1) || (defined VmdVrocWrapper_SUPPORT && VmdVrocWrapper_SUPPORT == 1)
    VMD_PRESENT_VAR VMDPresent;
#endif
    
    
#if (defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1) || (defined VmdVrocWrapper_SUPPORT && VmdVrocWrapper_SUPPORT == 1)
    MemSet(&VMDPresent, sizeof(VMD_PRESENT_VAR), 0x00);
#endif
    
    if(gExBootItemDispatcherProtocol == NULL) {
        Status = pBS->LocateProtocol(&gExBootItemDispatcherProtocolGuid, NULL, &gExBootItemDispatcherProtocol);
    }
    
    BootOrder = VarGetNvramName(L"BootOrder", &gEfiGlobalVariableGuid, NULL, &BootOrderSize);
    BootOrderCount = (BootOrderSize/sizeof(UINT16));
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. >> +
    //Init
    gExOrderedListVisibleItemCount = (UINT16)(gDefaultExBootSequence_TableSize/sizeof(EX_BOOT_SEQUENCE_ITEM));
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. << +
    
    SeqCount = BootOrderCount + gDefaultExBootSequence_TableSize/sizeof(EX_BOOT_SEQUENCE_ITEM);
    SeqSize = SeqCount * sizeof(EX_BOOT_SEQUENCE_ITEM);
    SeqBuffer = AllocateDefaultPool(SeqSize);
    
    pBS->CopyMem(SeqBuffer, gDefaultExBootSequence_Table, gDefaultExBootSequence_TableSize);

    for(i = 0; i < BootOrderCount; i++) {
        
        Status = gExBootItemDispatcherProtocol->GetExBootItem(BootOrder[i], &ItemBuffer);
        if(!EFI_ERROR(Status)) {
            Status = AddExBootSequence(SeqBuffer, ItemBuffer, (UINT16)SeqSize/sizeof(EX_BOOT_SEQUENCE_ITEM));
            
#if (defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1) || (defined VmdVrocWrapper_SUPPORT && VmdVrocWrapper_SUPPORT == 1)
            if(ItemBuffer->Type == EX_VMD_DEVICE) VMDPresent.Present[ItemBuffer->Index] = 1;
#endif
        }
    }

#if (defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1) || (defined VmdVrocWrapper_SUPPORT && VmdVrocWrapper_SUPPORT == 1)
    Status = pRS->SetVariable( sVMDPresentVarName,
                               &gLenovoGlobalVariableGuid,
                               EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                               sizeof(VMD_PRESENT_VAR),
                               &VMDPresent
                               );
#endif
    
    
    *ReturnSize = SeqSize;
    *ReturnBuffer = SeqBuffer;

    return Status;
}

/**
    CreateExBootOrder

    @param UINT8 Mode
    
    @retval 
    
**/
EFI_STATUS
CreateExBootOrder(UINT8 Mode)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINT8 i = 0, j = 0;
    UINTN BootOrderSize = 0;
    UINT16 *BootOrder = NULL;
    UINTN BootOrderCount = 0;
    UINTN MaxCount = 0;
    UINTN MaxSize = 0;
    UINTN ExBootOrderSize = 0;
    UINT16 *ExBootOrder = NULL;
    UINTN ExBootOrderCount = 0;
    UINTN Size = 0;
    PCIE_PORT_PRESENT_VAR       PciePortPresent;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] CreateExBootOrder entry "));
    
    if(gExBootItemDispatcherProtocol == NULL) {
        Status = pBS->LocateProtocol(&gExBootItemDispatcherProtocolGuid, NULL, &gExBootItemDispatcherProtocol);
    }
    BootOrder = VarGetNvramName(L"BootOrder", &gEfiGlobalVariableGuid, NULL, &BootOrderSize);
    BootOrderCount = (BootOrderSize/sizeof(UINT16));
    
    MaxCount = BootOrderCount;
    MaxSize = MaxCount * sizeof(UINT16);
    ExBootOrder = AllocateDefaultPool(MaxSize);
    
    //pBS->CopyMem(SeqBuffer, gDefaultExBootSequence_Table, gDefaultExBootSequence_TableSize);
    
    LEM_DEBUG (( DEBUG_VERBOSE , "\n"));
    for(i = 0; i < BootOrderCount+6; i++)
    {
        if(i == 0)
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] EX_BOOT_SEQUENCE_ITEM[  ] ItemType OptionNum \n"));
            LEM_DEBUG (( DEBUG_VERBOSE , "                                     [%02d]   %x       %x \n",
                                                                                 i,     TempExBootSequenceItem[i].ItemType,
                                                                                                 TempExBootSequenceItem[i].OptionNum));
        }
        
        if(TempExBootSequenceItem[i].Block == EX_EXCLUDE_BLOCK) continue;
        
        if(Mode == EX_NETWORK_OPTION && TempExBootSequenceItem[i].ItemType == EX_NETWORK_DEVICE) {//Network
            if(DeviceIndex == 0){//Disabled
                ExBootOrder[j++] = TempExBootSequenceItem[i].OptionNum;
            }else if(TempExBootSequenceItem[i].ItemLinked.Index == DeviceIndex){
                ExBootOrder[j++] = TempExBootSequenceItem[i].OptionNum;
            }
        }
        
        if(Mode == EX_SATA_OPTION && TempExBootSequenceItem[i].ItemType == EX_SATA_DEVICE) {//SATA
            if(DeviceIndex == 0){//Disabled
                ExBootOrder[j++] = TempExBootSequenceItem[i].OptionNum;
            }else if(TempExBootSequenceItem[i].ItemLinked.Index == DeviceIndex){
                ExBootOrder[j++] = TempExBootSequenceItem[i].OptionNum;
            }
        }
        
        if((Mode == EX_PCIE_DRIVE_OPTION || Mode == EX_M2_DRIVE_OPTION) && TempExBootSequenceItem[i].ItemType == EX_PCIE_SLOT_DEVICE ) {//M.2 & PCIE SLOT
            if(DeviceIndex == 0){//Disabled
                Size = sizeof(PCIE_PORT_PRESENT_VAR);
                Status = pRS->GetVariable( sPciePortPresentVarName, \
                                           &gLenovoGlobalVariableGuid, \
                                           NULL, \
                                           &Size ,\
                                           &PciePortPresent
                                           );
                if(!EFI_ERROR(Status)) {
                    if( Mode == EX_M2_DRIVE_OPTION && PciePortPresent.Port[TempExBootSequenceItem[i].ItemLinked.Index].M2Slot ) ExBootOrder[j++] = TempExBootSequenceItem[i].OptionNum;
                    if( Mode == EX_PCIE_DRIVE_OPTION && !PciePortPresent.Port[TempExBootSequenceItem[i].ItemLinked.Index].M2Slot ) ExBootOrder[j++] = TempExBootSequenceItem[i].OptionNum;
                }else ExBootOrder[j++] = TempExBootSequenceItem[i].OptionNum;
            }else if(TempExBootSequenceItem[i].ItemLinked.Index == DeviceIndex){
                 ExBootOrder[j++] = TempExBootSequenceItem[i].OptionNum;
            }
        }
        
#if (defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1) || (defined VmdVrocWrapper_SUPPORT && VmdVrocWrapper_SUPPORT == 1)       
        if(Mode == EX_VMD_DRIVE_OPTION && TempExBootSequenceItem[i].ItemType == EX_VMD_DEVICE) {//VMD Drive
            if(DeviceIndex == 0){//Disabled
                ExBootOrder[j++] = TempExBootSequenceItem[i].OptionNum;
            }else if(TempExBootSequenceItem[i].ItemLinked.Index == DeviceIndex){
                ExBootOrder[j++] = TempExBootSequenceItem[i].OptionNum;
            }
        }
#endif
        
        if(Mode == EX_USB_HDD_OPTION && TempExBootSequenceItem[i].ItemType == EX_USB_STORAGE_DEVICE) {
            ExBootOrder[j++] = TempExBootSequenceItem[i].OptionNum;
        }
        
        if(Mode == EX_USB_CDROM_OPTION && TempExBootSequenceItem[i].ItemType == EX_USB_CD_DEVICE) {
            ExBootOrder[j++] = TempExBootSequenceItem[i].OptionNum;
        }
    }
    
    ExBootOrderSize = j * sizeof(UINT16);
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] ExBootOrder %x %x ",ExBootOrder[0],ExBootOrder[1]));
    Status = VarSetNvramName(ExBootOrderVarName,
                             &gExBootManagerGuid,
                             EFI_VARIABLE_BOOTSERVICE_ACCESS,
                             ExBootOrder,
                             ExBootOrderSize);
    
    return Status;
}

/**
    SetDefaultFirstBootDevice

    @param NULL
    
    @retval 
    
**/
VOID 
SetDefaultFirstBootDevice(VOID)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINTN BootOrderSize = 0;
    UINT32 Attribute=0;
    UINT16 *BootOrder = NULL;
    UINT16 *FixedBootOrder = NULL;
    UINTN BootOrderCount = 0;
    EX_BOOT_ITEM_STRUCT *ItemBuffer = NULL;
    UINT8 i = 0,j = 0, k = 0, DevIndex = 1;
    UINT16 Temp = 0;
    EX_BOOT_SEQUENCE_ITEM *ExBootSequenceItem = NULL;
    UINTN ExBootSequenceSize = 0;
    EX_BOOT_SEQUENCE_ITEM *BackupExBootSequenceItem = NULL;
    UINTN BackupExBootSequenceSize = 0;
    EFI_BOOT_MODE BootMode;
    
    BootMode = GetBootMode();
    
    if((BootMode == BOOT_ON_FLASH_UPDATE)||(BootMode == BOOT_IN_RECOVERY_MODE)) return;
    
    if(InFastBootPath()) return;
    
    ExBootSequenceItem = VarGetNvramName(ExPrimaryBootSequenceVarName, &gExBootManagerGuid, NULL, &ExBootSequenceSize);
    BackupExBootSequenceItem = VarGetNvramName(L"BackupExPrimaryBootSequence", &gLenovoGlobalVariableGuid, NULL, &BackupExBootSequenceSize);
    
    if(ExBootSequenceItem != NULL || BackupExBootSequenceItem != NULL) return;
    
    if(gExBootItemDispatcherProtocol == NULL) {
        Status = pBS->LocateProtocol(&gExBootItemDispatcherProtocolGuid, NULL, &gExBootItemDispatcherProtocol);
    }
    
    BootOrder = VarGetNvramName(L"BootOrder", &gEfiGlobalVariableGuid, &Attribute, &BootOrderSize);
    BootOrderCount = (BootOrderSize/sizeof(UINT16));

    while (1){
        if(DevIndex > MAX_NETWORK_NUMBER) break;
        
        for(i = 0; i < BootOrderCount; i++) {          
            Status = gExBootItemDispatcherProtocol->GetExBootItem(BootOrder[i], &ItemBuffer);
            if(!EFI_ERROR(Status)) {
                if(ItemBuffer->Type == EX_NETWORK_DEVICE && ItemBuffer->Index == DevIndex && ItemBuffer->IsActive){
                    FixedBootOrder[j++] = ItemBuffer->BootNumber;
                }
            }
        }
        
        DevIndex++;
    }

    for(k = 0; k < j; k++){
        for(i = 0; i < BootOrderCount; i++) {    
            if(BootOrder[i] == FixedBootOrder[k]){
                Temp = BootOrder[k];
                BootOrder[k] = FixedBootOrder[k];
                BootOrder[i] = Temp;
            }
        }
    }
    
    Status = VarSetNvramName( L"BootOrder", &gEfiGlobalVariableGuid, Attribute, BootOrder, BootOrderSize);
}

/**
    CreateExBootSequence

    @param UINTN   Num
    @param CHAR16 *VarName
    
    @retval 
    
**/
EFI_STATUS 
CreateExBootSequence(UINTN Num, CHAR16 *VarName)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    EX_BOOT_SEQUENCE_ITEM *ExBootSequenceItem = NULL;
    UINTN ExBootSequenceSize = 0;
    EX_BOOT_SEQUENCE_ITEM *SaveExBootSequenceItem = NULL;
    UINTN SaveExBootSequenceSize = 0;
    
    
    ExBootSequenceItem = VarGetNvramName(VarName, &gExBootManagerGuid, NULL, &ExBootSequenceSize);
    
    Status = CreatExBootSequenceVar(&SaveExBootSequenceItem, &SaveExBootSequenceSize);
    
    pBS->CopyMem(TempExBootSequenceItem, SaveExBootSequenceItem, SaveExBootSequenceSize);

    Status = VarSetNvramName(VarName,
                             &gExBootManagerGuid,
                             EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                             SaveExBootSequenceItem,
                             SaveExBootSequenceSize);
    
    return Status;
}

/**
    CurrentOptionsMode

    @param NULL
    
    @retval 
    
**/
UINT8 
CurrentOptionsMode()
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINT8 OptionsMode = 0xff;
    SETUP_DATA gSetupData;
    UINTN VariableSize;
    EFI_GUID gEfiSetupGuid = SETUP_GUID;
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup",
                              &gEfiSetupGuid,
                              NULL,
                              &VariableSize,
                              &gSetupData); 
    if(!EFI_ERROR(Status)) {
        if(IsLEMManufacturingMode()) {
            OptionsMode = gSetupData.ManufacturingBootOptions;
            LEM_DEBUG (( DEBUG_VERBOSE , "  ManufacturingBootOptions %x \n",gSetupData.ManufacturingBootOptions));
            switch(OptionsMode)
            {
                case EX_NETWORK_OPTION://Network
                    DeviceIndex = gSetupData.ManufacturingNetworkPriority;
                    break;
                    
                case EX_SATA_OPTION://SATA
                    DeviceIndex = gSetupData.ManufacturingSATAPriority;
                    break;
                    
                case EX_M2_DRIVE_OPTION://M.2 Drive
                    DeviceIndex = gSetupData.ManufacturingM2Priority;
                    break;
                    
                case EX_PCIE_DRIVE_OPTION://PCIe Drive
                    DeviceIndex = gSetupData.ManufacturingPCIEPriority;
                    break;
                    
#if (defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1) || (defined VmdVrocWrapper_SUPPORT && VmdVrocWrapper_SUPPORT == 1)                    
                case EX_VMD_DRIVE_OPTION://VMD Drive
                    DeviceIndex = gSetupData.ManufacturingVMDPriority;
                    break;
#endif                    
                    
                default:
                    break;
            }
        }else{
            OptionsMode = gSetupData.FirstBootDevice;
            LEM_DEBUG (( DEBUG_VERBOSE , "  FirstBootDevice %x \n",gSetupData.FirstBootDevice));
            switch(OptionsMode)
            {
                case EX_NETWORK_OPTION://Network
                    DeviceIndex = gSetupData.FirstNetworkDevice;
                    break;
                    
                case EX_SATA_OPTION://SATA
                    DeviceIndex = gSetupData.FirstSATADevice;
                    break;
                    
                case EX_M2_DRIVE_OPTION://M.2 Drive
                    DeviceIndex = gSetupData.FirstM2Device;
                    break;
                    
                case EX_PCIE_DRIVE_OPTION://PCIe Drive
                    DeviceIndex = gSetupData.FirstPCIEDevice;
                    break;

#if (defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1) || (defined VmdVrocWrapper_SUPPORT && VmdVrocWrapper_SUPPORT == 1)                    
                case EX_VMD_DRIVE_OPTION://VMD Drive
                    DeviceIndex = gSetupData.FirstVMDDevice;
                    break;    
#endif                    
                    
                default:
                    break;
            }
        }
    }
    
    return OptionsMode;
}

/**
    CreateExBootSequenceHook

    @param NULL
    
    @retval 
    
**/
VOID 
CreateExBootSequenceHook(VOID)
{   
    EFI_STATUS Status = EFI_SUCCESS;
    UINTN BootSequenceNumber = 0;
    CHAR16 ExVarName[50];
    UINT8 OptionsMode = 0xff;
    EFI_BOOT_MODE BootMode;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] CreateExBootSequenceHook entry \n"));
    
    BootMode = GetBootMode();
    
    if((BootMode == BOOT_ON_FLASH_UPDATE)||(BootMode == BOOT_IN_RECOVERY_MODE)) return;
    
    if(InFastBootPath()) return;
    
    for(BootSequenceNumber = 0; BootSequenceNumber < EX_BOOT_SEQUENCE_NUMBER; BootSequenceNumber++)
    {
        switch(BootSequenceNumber)
        {
            case EX_PRIMARY_SEQUENCE:
                EfiStrCpy(ExVarName, ExPrimaryBootSequenceVarName);
                break;
                
            //case EX_ERROR_SEQUENCE:
            //    EfiStrCpy(ExVarName, ExAutoMaticBootSequenceVarName);
            //    break;
            //case EX_AUTO_SEQUENCE:
            //    EfiStrCpy(ExVarName, ExErrorBootSequenceVarName);
            //    break;
            //case EX_MANUFACTURE_SEQUENCE:
            //    EfiStrCpy(ExVarName, ExManufactureBootSequenceVarName);
            //    break;
            
            default:
                return;
        }
        
        CreateExBootSequence(BootSequenceNumber, ExVarName);
    }
    
    OptionsMode = CurrentOptionsMode();
    if(OptionsMode != 0xff)
    {
        CreateExBootOrder(OptionsMode);
    }
    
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
