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
// $Header:\LenovoPkg\Universal\ExBootSequence\MegerExBootItem.c $
//
// $Revision: 1 $
//
// $Date: 2018/04/23 11:20:49 IvanHu $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ExBootSequence\MegerExBootItem.c $
//
// 1. 2018/04/23 11:20:49 IvanHu
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: MegerExBootItem.c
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
#include <Protocol\CollectBootInfoProtocol.h>
#include <CollectBootInfo.h>
#include <minisetupext.h>
#include "ExBootSequenceCommon.h"
#include "ExBootSequenceGuid.h"
#include "ExBootItemDispatcher.h"
#include "DefaultExcludeDeviceElinks.h" //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003++

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------
#pragma pack(1)
typedef struct _EXCLUDE_BOOTOPTION_LINK{
    DLINK       Link;
    UINT16      BootOption;
}EXCLUDE_BOOTOPTION_LINK;
#pragma pack()
//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------
extern COLLECT_BOOT_INFO_PROTOCOL *gCollectBootInfoProtocol;
extern EX_BOOT_ITEM_DISPATCHER_PROTOCOL *gExBootItemDispatcherProtocol;
extern EFI_GUID gExBootItemDispatcherProtocolGuid;

extern VOID* AllocateDefaultPool(IN UINTN Size);

extern BOOLEAN InFastBootPath();

extern VOID KeepBootOrderAfterFlashUpdate();

DLIST ExcludeBootoptionListStruct;
DLIST *gExcludeBootoptionList = &ExcludeBootoptionListStruct;
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
UINT8 *gExExcludeBootItemVar = NULL;

DEFAULT_EXCLUDE_DEVICE_STURCT   
gDefaultExcludeDeviceList[] = 
{
        DEFAULT_EXCLUDE_DEVICE_LIST
        {0xff,0xff}
};
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
/**
    SetDefaultExcludeList

    @param NULL
    
    @retval 
    
**/
VOID SetDefaultExcludeList()
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINTN VarSize = 0;
    UINTN DevCount = 0;
    UINT16 *BootOrder = NULL;
    UINTN BootOrderSize = 0;
    UINT16 Type = 0xff, Index = 0xff;
    UINT8 i = 0;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Ex Boot Sequence] SetDefaultExcludeList \n"));
   
    gExExcludeBootItemVar = VarGetNvramName(ExExcludeBootOptionVarName, &gExBootManagerGuid, NULL, &VarSize);
    //If variable not exist, it means first boot after flash update;if variable exists but first byte is changed, it means Manufacturing Mode change to User mode
    if(gExExcludeBootItemVar == NULL || (gExExcludeBootItemVar && gExExcludeBootItemVar[0] != IsLEMManufacturingMode())) {
        DevCount = sizeof(gDefaultExcludeDeviceList)/sizeof(DEFAULT_EXCLUDE_DEVICE_STURCT);
        VarSize = DevCount*sizeof(STORE_EX_BOOT_ITEM) + 1;
        Status = pBS->AllocatePool(EfiBootServicesData, VarSize, &(VOID*)gExExcludeBootItemVar);
        pBS->SetMem((VOID*)gExExcludeBootItemVar, VarSize, 0xff);
        gExExcludeBootItemVar[0] = IsLEMManufacturingMode();//First byte for ManufacturingMode Flag
        for(i = 0; i < DevCount; i++){
            ((STORE_EX_BOOT_ITEM*)(gExExcludeBootItemVar + 1))[i].Type = gDefaultExcludeDeviceList[i].DeviceType;
            ((STORE_EX_BOOT_ITEM*)(gExExcludeBootItemVar + 1))[i].Index = gDefaultExcludeDeviceList[i].Index;
            ((STORE_EX_BOOT_ITEM*)(gExExcludeBootItemVar + 1))[i].BootOption = 0xffff;
        }
        
        Status = VarSetNvramName(ExExcludeBootOptionVarName,
                                 &gExBootManagerGuid,
                                 EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                                 gExExcludeBootItemVar,
                                 VarSize);
        
        return;
    }
}

/**
    CheckExcludeList

    @param NULL
    
    @retval 
    
**/
VOID CheckExcludeList(VOID* Data)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINT8         Index = 0;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Ex Boot Sequence] CheckExcludeList \n"));

    if(gExExcludeBootItemVar == NULL){
        ((EX_BOOT_ITEM_STRUCT*)Data)->IsActive = TRUE;
        return;
    }
    
    while(((STORE_EX_BOOT_ITEM*)(gExExcludeBootItemVar+1))[Index].Type != 0xff 
            &&  ((STORE_EX_BOOT_ITEM*)(gExExcludeBootItemVar+1))[Index].Index != 0xff){
        if(((EX_BOOT_ITEM_STRUCT*)Data)->Type == ((STORE_EX_BOOT_ITEM*)(gExExcludeBootItemVar+1))[Index].Type 
                && ((EX_BOOT_ITEM_STRUCT*)Data)->Index == ((STORE_EX_BOOT_ITEM*)(gExExcludeBootItemVar+1))[Index].Index){
            if(((STORE_EX_BOOT_ITEM*)(gExExcludeBootItemVar+1))[Index].BootOption == 0xffff){//If BootOption of ExExcludeBootOption list is 0xffff, it means all boot options of the device should be placed in exclude list.
                ((EX_BOOT_ITEM_STRUCT*)Data)->IsActive = FALSE;
                return;
            }else if(((EX_BOOT_ITEM_STRUCT*)Data)->BootNumber == ((STORE_EX_BOOT_ITEM*)(gExExcludeBootItemVar+1))[Index].BootOption){
                ((EX_BOOT_ITEM_STRUCT*)Data)->IsActive = FALSE;
                return;
            }
        }
        Index++;
    }
    
    ((EX_BOOT_ITEM_STRUCT*)Data)->IsActive = TRUE;
    
    return;
}

//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
/**
    MegerExBootItem

    @param UINT16      BootOption,
    @param UINT8       Type,
    @param UINT8       Index,
    @param BOOLEAN     Active,

    
    @retval 
    
**/
VOID
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>**
//MegerExBootItem(UINT16 BootOption, UINT8 Type, UINT8 Index , BOOLEAN Active)
MegerExBootItem(UINT16 BootOption, UINT8 Type, UINT8 Index )
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<**
{
    EFI_STATUS Status = EFI_SUCCESS;
    EX_BOOT_ITEM_STRUCT *Buffer = NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL;
    UINTN Size = 0;
    //BOOLEAN tActive = Active; //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003--
    LEM_PCIE_NAME_STRUCT            *Temp = NULL;
    UINT8 i = 0;
    
    //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>**
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] MegerExBootItem entry, BootOption %04x \n", BootOption));
    //LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] MegerExBootItem entry, BootOption %04x tActive %x \n", BootOption, tActive));
    //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<**
    if(gCollectBootInfoProtocol == NULL) {
        Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
    }
    if(gExBootItemDispatcherProtocol == NULL) {
        Status = pBS->LocateProtocol(&gExBootItemDispatcherProtocolGuid, NULL, &gExBootItemDispatcherProtocol);
    }
    Buffer = AllocateDefaultPool(sizeof(EX_BOOT_ITEM_STRUCT));
    
    Status = gCollectBootInfoProtocol->GetBootInfoByBootOption(BootOption, &pNode);
    if(EFI_ERROR(Status))
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  ERROR !, GetBootInfoByBootOption %r \n", Status));
    }
    
    Buffer->TypeString = NULL;
    
    if(Type < LEM_PCIESlot31) {
        Index = Type;
        Type = EX_PCIE_SLOT_DEVICE;
        for(i=0;;i++)
        {
            Status = gCollectBootInfoProtocol->GetBootInfoByType(LEM_SlotName,i,&Temp);
            if(EFI_ERROR(Status)) break;
    
            if(Temp->Slot == Index){
                Size = Wcslen(Temp->Name);
                Status = pBS->AllocatePool(EfiBootServicesData, Size*sizeof(CHAR16), &(Buffer->TypeString));  
                pBS->SetMem(Buffer->TypeString, Size*sizeof(CHAR16), 0);
                pBS->CopyMem(Buffer->TypeString, Temp->Name, (Size-1) * sizeof(CHAR16));
                break;
            }
        }
    }else {
        switch(Type) {
            case LEM_USBKey:
                Type = EX_USB_STORAGE_DEVICE;
                Index++;
                break;
            case LEM_USBFloppy:
                Type = EX_USB_STORAGE_DEVICE;
                Index++;
                break;
            case LEM_USBHarddisk:
                Type = EX_USB_STORAGE_DEVICE;
                Index++;
                break;
            case LEM_USBCdrom:
                Type = EX_USB_CD_DEVICE;
                Index++;
                break;
                
            case LEM_Network:
                Type = EX_NETWORK_DEVICE;
                Index++;
                break;
                
            case LEM_Sata:
                Type = EX_SATA_DEVICE;
                break;
                
            case LEM_VMD:
                Type = EX_VMD_DEVICE;
                Index++;
                break;
                
            default:
                Type = 0xff;
                Index = 0xff;
                break;
        }
    }
    
    //Automatic/Manufacturing Boot Options
    //TODO
    
    if(Type == 0xff) return;
    
    Buffer->Type = Type;
    Buffer->Index = Index;
    Buffer->BootNumber = BootOption;
    
    Size = Wcslen(pNode->Description);

    Buffer->String = AllocateDefaultPool((Size+1) * sizeof(UINT16));
    pBS->CopyMem(Buffer->String, pNode->Description, (Size+1) * sizeof(CHAR16));
    if(pNode->BbsIndex != 0xffff) {
        Buffer->IsUefi = FALSE;
    }else {
        Buffer->IsUefi = TRUE;
    }
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>--
/*
    if(tActive) {
        Buffer->IsActive = TRUE;
    }else {
        Buffer->IsActive = FALSE;
    }
*/
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<--
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
    CheckExcludeList(Buffer);
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++	
    //Buffer->IsUefi = FALSE;
    Status = gExBootItemDispatcherProtocol->AddExBootItem(Buffer);
}

/**
    ResetUsbDeviceIndex

    @param NULL
    
    @retval 
    
**/
VOID
ResetUsbDeviceIndex()
{
    EFI_STATUS Status;
    UINT8 i,j;
    UINT16 LoopType = 0xff, LoopIndex = 0xff, MaxIndex = 0 , OrderedIndex = 0;
    UINT16 TempBootNumber[10] = {0xff};
    LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL;

    if(gCollectBootInfoProtocol == NULL) {
        Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
        if(EFI_ERROR(Status)) return ;
    }
    
    for(LoopType = LEM_USBKey; LoopType <= LEM_USBCdrom; LoopType++) {
        
        OrderedIndex = 0;
        MaxIndex = 0;
        
        Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LoopType, &MaxIndex); 
        if(EFI_ERROR(Status)) continue;
        
        for(LoopIndex = 0; LoopIndex < MaxIndex; LoopIndex++) {
            
            Status = gCollectBootInfoProtocol->GetBootInfoByType(LoopType, LoopIndex, &pNode); 
            if(EFI_ERROR(Status)) break;
            TempBootNumber[LoopIndex] = pNode->BootOptionNumber;
        }
        
        for(i = 0; i < gBootOptionCount; i++) {
            
            for(j=0;j<MaxIndex;j++) {
                
                if(gBootData[i].Option == TempBootNumber[j]) {
                    
                    Status = gCollectBootInfoProtocol->UpdateIndexByBootNumber(TempBootNumber[j],OrderedIndex);
                    TempBootNumber[j] = 0xff;
                    OrderedIndex++;
                    break;
                }
            }
            if(OrderedIndex >= MaxIndex) break;
        }
    }
    
    return ;
}

/**
    DefaultExcludeBootOption

    @param NULL
    
    @retval 
    
**/
VOID SetDefaultExcludeBootOption()
{
    EFI_STATUS    Status = EFI_SUCCESS;
    EX_BOOT_SEQUENCE_ITEM *ExBootSequenceItem = NULL;
    UINTN ExBootSequenceSize = 0;
    UINT16 *BootOrder = NULL;
    UINTN BootOrderSize = 0;
    UINT16 Type = 0xff, Index = 0xff;
    UINT8 i;
    EXCLUDE_BOOTOPTION_LINK *ExcludeBootoptionLink = NULL;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Ex Boot Sequence] SetDefaultExcludeBootOption \n"));
    
    //If variable not exist, it means first boot after flash update
    ExBootSequenceItem = VarGetNvramName(ExPrimaryBootSequenceVarName, &gExBootManagerGuid, NULL, &ExBootSequenceSize);
    
    if(ExBootSequenceItem != NULL) return;
    
    ExBootSequenceSize = 0;
    
    //If variable exist, need keep boot order after flash update
    ExBootSequenceItem = VarGetNvramName(L"BuckupExPrimaryBootSequence", &gLenovoGlobalVariableGuid, NULL, &ExBootSequenceSize);
    
    if(ExBootSequenceItem != NULL) return;
    
    BootOrder = VarGetNvramName(L"BootOrder", &gEfiGlobalVariableGuid, NULL, &BootOrderSize);
    
    if(gCollectBootInfoProtocol == NULL) return;
    
    for(i = 0; i < BootOrderSize/sizeof(UINT16); i++){
        Status = gCollectBootInfoProtocol->RetrunBootOptionType(BootOrder[i], &Type, &Index);
        LEM_DEBUG (( DEBUG_VERBOSE , "[IG] BootOption = %x, Type = %x, Index = %x \n",BootOrder[i],Type,Index));
        if(Type == LEM_Network && Index >= MaxIncludeNetworkNumber){
            Status = pBS->AllocatePool(EfiBootServicesData, sizeof(EXCLUDE_BOOTOPTION_LINK), &ExcludeBootoptionLink);
            LEM_DEBUG (( DEBUG_VERBOSE , "  Allocate ExcludeBootoptionLink %r \n",Status));
            if(EFI_ERROR(Status)) continue;
            
            ExcludeBootoptionLink->BootOption = BootOrder[i];
            DListAdd(gExcludeBootoptionList, &ExcludeBootoptionLink->Link);
        }
    } 
}

/**
    MegerExBootItemHook

    @param NULL
    
    @retval 
    
**/
VOID 
MegerExBootItemHook(VOID)
{   
    EFI_STATUS Status = EFI_SUCCESS;
    UINT8 i = 0, j = 0;
    UINT16 *BootOrder = NULL;
    UINTN BootOrderSize = 0;
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>--
//    UINT16 *ExBootOrder = NULL;
//    UINTN ExBootOrderSize = 0;
    UINT16 Type = 0xff, Index = 0xff;
//    EX_BOOT_ITEM_STRUCT *Buffer = NULL;
//    CHAR16 *VarName = L"BootXXXX";
//    BOOT_OPTION *pOption;
//    UINTN OptionSize;
//    BOOLEAN Active = 0;
//    UINT32 Attribute = 0;
//    DLINK *Dlink;
//    EXCLUDE_BOOTOPTION_LINK *ExcludeBootoptionLink = NULL;
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<--
    EFI_BOOT_MODE BootMode;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] MegerExBootItemHook entry \n"));
    
    BootMode = GetBootMode();
    
    if((BootMode == BOOT_ON_FLASH_UPDATE)||(BootMode == BOOT_IN_RECOVERY_MODE)) return;
    
    if(InFastBootPath()) return;
    BootGetBootOptions(); //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003++
    
    DListInit(gExcludeBootoptionList);
    
    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
    if(EFI_ERROR(Status)) return;

    Status = pBS->LocateProtocol(&gExBootItemDispatcherProtocolGuid, NULL, &gExBootItemDispatcherProtocol);
    if(EFI_ERROR(Status)) return;

    ResetUsbDeviceIndex();
    
    SetDefaultExcludeList(); //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003++
    
    BootOrder = VarGetNvramName(L"BootOrder", &gEfiGlobalVariableGuid, NULL, &BootOrderSize);
    //ExBootOrder = VarGetNvramName(ExBootOrderVarName, &gExBootManagerGuid, NULL, &ExBootOrderSize);
    
    //record Exclude boot option
    for(i = 0; i < BootOrderSize/sizeof(UINT16); i++)
    {
     //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>--
	 /*
	    OptionSize = 0; 
        pOption = NULL;
        SPrint(VarName, sizeof(CHAR16) * (EfiStrLen(VarName )+1), gBootFormarSpecifier, BootOrder[i]);
        pOption = (BOOT_OPTION *)VarGetNvramName(VarName, &gEfiGlobalVariableGuid, NULL, &OptionSize);
        
        if((pOption->Active & LOAD_OPTION_ACTIVE) != LOAD_OPTION_ACTIVE)
        {
            Status = pBS->AllocatePool(EfiBootServicesData, sizeof(EXCLUDE_BOOTOPTION_LINK), &ExcludeBootoptionLink);
            LEM_DEBUG (( DEBUG_VERBOSE , "  Allocate ExcludeBootoptionLink %r \n",Status));
            if(EFI_ERROR(Status)) continue;
            
            ExcludeBootoptionLink->BootOption = BootOrder[i];
            DListAdd(gExcludeBootoptionList, &ExcludeBootoptionLink->Link);
        }
    }
    
    SetDefaultExcludeBootOption();
    
    for(i = 0; i < BootOrderSize/sizeof(UINT16); i++)
    {
        Status = gCollectBootInfoProtocol->RetrunBootOptionType(BootOrder[i], &Type, &Index);
        if(Status == EFI_SUCCESS) {
            
            Active = 1;
            for(Dlink = gExcludeBootoptionList->pHead; Dlink != NULL; Dlink = Dlink->pNext)
            {
                ExcludeBootoptionLink = OUTTER(Dlink, Link, EXCLUDE_BOOTOPTION_LINK);
                if(ExcludeBootoptionLink->BootOption == BootOrder[i]) {
                    Active = 0;
                }
            }
            
            if(Active) {
                MegerExBootItem(BootOrder[i], (UINT8)Type, (UINT8)Index, TRUE);
            } else{
                MegerExBootItem(BootOrder[i], (UINT8)Type, (UINT8)Index, FALSE);
            }
        }
		*/
		//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<--
        //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
		    Status = gCollectBootInfoProtocol->RetrunBootOptionType(BootOrder[i], &Type, &Index);
        if(!EFI_ERROR(Status)) {
            MegerExBootItem(BootOrder[i], (UINT8)Type, (UINT8)Index);
        }
		//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
	}
    
    //ExBootOrder = AllocateDefaultPool(ExBootOrderSize);
    //Status = VarSetNvramName(ExBootOrderVarName, &gExBootManagerGuid, Attribute, ExBootOrder, ExBootOrderSize);
    /*
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] check \n"));
    for(i = 0; i < BootOrderSize/sizeof(UINT16); i++) {
        Buffer = AllocateDefaultPool(sizeof(EX_BOOT_ITEM_STRUCT));
        LEM_DEBUG (( DEBUG_VERBOSE , "  Buffer %x ",Buffer));
        Status = gExBootItemDispatcherProtocol->GetExBootItem(BootOrder[i], &Buffer);
        LEM_DEBUG (( DEBUG_VERBOSE , "  Status %x ",Status));
        if(!EFI_ERROR(Status)) {
            LEM_DEBUG (( DEBUG_VERBOSE , "  Type %x Index %x ",Buffer->Type, Buffer->Index));
            LEM_DEBUG (( DEBUG_VERBOSE , "  Buffer->BootNumber %x  %S\n",Buffer->BootNumber,Buffer->String));
        }
    }
    */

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
