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
// $Header:\LenovoPkg\Universal\SwSmi\BiosSwSmi\534D0040\ChangeBootSequence.c   2012/12/7 11:00:11 DerekLun $
//
// $Revision: 1 $
//
// $Date:2012/12/7 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\SwSmi\BiosSwSmi\534D0040\ChangeBootSequence.c $
//
// 1. 2012/12/7 11:00:11 DerekLun $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ChangeBootSequence.c
//
// Description: 
//
//<AMI_FHDR_END>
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
#include <OemExBootOrderCommon.h>
#include <Protocol/SmmBase.h>
#include <Protocol/SmmSwDispatch.h>
#include <Protocol/OemSwSmiDispatchProtocol.h>
#include <..\..\ExBootSequence\ExBootSequenceGuid.h>
#include <..\..\ExBootSequence\ExBootSequenceCommon.h>
#include <Library\OEMEMLib.h>
#include <GenericVar.h>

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
    Procedure:   SwitchBootOrder
    Description: 
       
    @param UINT16 **BootOrder
    @param UINTN Size
    @param UINT16 Boot
    @param UINT16 Index
    
    @retval VOID
    
**/
VOID
ChangeItem(UINT16 **BootOrder, UINTN Size, UINT16 Boot, UINT16 Index)
{
    UINT16 i = 0;
    UINT16 SwapIndex = 0xffff;
    UINT16 SwapBuffer = 0xffff;
    
    if((*BootOrder)[Index] == Boot)  //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003**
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
    Procedure:   InsertItem
    Description: 
       
    @param EX_BOOT_SEQUENCE_ITEM *ExBootSequenceItem
    @param UINT8 Index
    @param UINT8 Insert
    
    @retval ExBootSequenceItem
    
**/
EX_BOOT_SEQUENCE_ITEM*
InsertItem(EX_BOOT_SEQUENCE_ITEM *ExBootSequenceItem, UINT8 Index, UINT8 Insert)
{
    UINT8 CIndex = Index, FIndex = 0, BIndex = 0;
    UINT8 CInsert = Insert, FInsert = 0, BInsert = 0;
    
    FIndex = (&ExBootSequenceItem[CIndex])->PreIndex;
    BIndex = (&ExBootSequenceItem[CIndex])->PostIndex;
    (&ExBootSequenceItem[FIndex])->PostIndex = BIndex;
    (&ExBootSequenceItem[BIndex])->PreIndex = FIndex;
    BInsert = (&ExBootSequenceItem[CInsert])->PostIndex;
    (&ExBootSequenceItem[CInsert])->PostIndex = CIndex;
    (&ExBootSequenceItem[CIndex])->PreIndex = CInsert;
    (&ExBootSequenceItem[CIndex])->PostIndex = BInsert;
    (&ExBootSequenceItem[BInsert])->PreIndex = CIndex;
    
    return ExBootSequenceItem;
}


/**
    Procedure:   AdjustBootOrder
    Description: 
       
    @param UINTN ExBootSequenceItemSize
    @param EX_BOOT_SEQUENCE_ITEM *ExBootSequenceItem
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
AdjustBootOrder(UINTN ExBootSequenceItemSize, EX_BOOT_SEQUENCE_ITEM *ExBootSequenceItem)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT16 Location = 0;
    UINT16 *BootOrder = NULL;
    UINT32 Attribute = 0;
    UINTN BootOrderSize = 0;
    UINT16 Count = 0;
    UINT16 Index = 0;
    
    Status = pRS->GetVariable(L"BootOrder", &gEfiGlobalVariableGuid, &Attribute, &BootOrderSize, BootOrder);
    
    if(Status != EFI_BUFFER_TOO_SMALL) {
        return  Status;
    }

    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, BootOrderSize, &BootOrder);

    if(EFI_ERROR(Status)) {
      return Status;
    }
    
    Status = pRS->GetVariable(L"BootOrder", &gEfiGlobalVariableGuid, &Attribute, &BootOrderSize, BootOrder);
    if(EFI_ERROR(Status)) 
        return Status;
    
    for(Count = 0; Count < ExBootSequenceItemSize/sizeof(EX_BOOT_SEQUENCE_ITEM); Count++) {
        
        LEM_DEBUG (( DEBUG_VERBOSE , "[IH](&ExBootSequenceItem[Index])->ItemType %x %x \n",Index,(&ExBootSequenceItem[Index])->ItemType));
        
        if((&ExBootSequenceItem[Index])->ItemType == EX_BLANK_SUBTITLE) {
            
            if((&ExBootSequenceItem[Index])->ItemLinked.Junction == 0xff)
                break;
            
            Index = (&ExBootSequenceItem[Index])->ItemLinked.Junction;
            
            continue;
        }else {
            Index = (&ExBootSequenceItem[Index])->PostIndex;
        }
        
        LEM_DEBUG (( DEBUG_VERBOSE , "[IH](&ExBootSequenceItem[Index])->ItemType %x %x \n",Index,(&ExBootSequenceItem[Index])->ItemType));
        LEM_DEBUG (( DEBUG_VERBOSE , "[IH](&ExBootSequenceItem[Index])->OptionNum %x %x \n",Index,(&ExBootSequenceItem[Index])->OptionNum));
        
        if((&ExBootSequenceItem[Index])->OptionNum != 0xffff) {
            ChangeItem(&BootOrder, BootOrderSize, (&ExBootSequenceItem[Index])->OptionNum, Location++);
        }
    }
    
    Status = pRS->SetVariable(L"BootOrder", &gEfiGlobalVariableGuid, Attribute, BootOrderSize, BootOrder); 
    return Status;
}

/**
    Procedure:   AdjustExBootSequence
    Description: This routine will change boot sequence.
       
    @param UINT32 ItemData
    @param UINTN ExBootSequenceItemSize
    @param EX_BOOT_SEQUENCE_ITEM *ExBootSequenceItem
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
AdjustExBootSequence(UINT32 ItemData, UINTN ExBootSequenceItemSize, EX_BOOT_SEQUENCE_ITEM *ExBootSequenceItem)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT32 ChangeDevType = 0,ChangeDevIndex = 0, ChangeDevTypeTemp = 0;
    EX_BOOT_SEQUENCE_ITEM *TempExBootSequenceItem = NULL;
    UINT8 i = 0, j = 0;
    UINT8 Index = 0;
    UINT8 Insert = 0;
    BOOLEAN DeviceFound = FALSE;	//EIP587045 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 1229. +
    
    ChangeDevType =  ItemData & 0xFFFFFFF0;   
    ChangeDevIndex = ItemData & 0xFFFFFF0F;
    
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, ExBootSequenceItemSize, &TempExBootSequenceItem);
    if(EFI_ERROR(Status)) return Status;
    MemCpy(TempExBootSequenceItem, ExBootSequenceItem, ExBootSequenceItemSize);
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[IH] Check ExBootSequenceItem \n"));
    LEM_DEBUG (( DEBUG_VERBOSE , "[IH] i                  pre   post \n"));
    for(i = 0; i < ExBootSequenceItemSize / sizeof(EX_BOOT_SEQUENCE_ITEM); i++) {
        LEM_DEBUG (( DEBUG_VERBOSE , "[IH]%x   %x    %x    %x    %x    %x \n",i,ExBootSequenceItem[i].ItemType, ExBootSequenceItem[i].ItemLinked.Index, ExBootSequenceItem[i].PreIndex, ExBootSequenceItem[i].PostIndex,ExBootSequenceItem[i].OptionNum));
    }
    
    switch (ChangeDevType) {
        case 0x10:
            ChangeDevTypeTemp = EX_SATA_DEVICE;
            break;
        case 0x50:
            ChangeDevTypeTemp = EX_USB_STORAGE_DEVICE;
            break;
        case 0x60:
            ChangeDevTypeTemp = EX_USB_CD_DEVICE;
            break;
        case 0x70:
            ChangeDevTypeTemp = EX_NETWORK_DEVICE;
            break;
        case 0xB0:
            ChangeDevTypeTemp = EX_PCIE_SLOT_DEVICE;
            break;
        case 0xD0:
            ChangeDevTypeTemp = EX_VMD_DEVICE;
            break;
        default: 
            return EFI_UNSUPPORTED;
    }

    for(i = 0; i < 6; i++) {
        if(ExBootSequenceItem[i].ItemType == EX_UEFI_SUBTITLE) {
            for(Index = i, Insert = i; ; ) {
               
                if(ExBootSequenceItem[Index].ItemType == ChangeDevTypeTemp && ExBootSequenceItem[Index].ItemLinked.Index == ChangeDevIndex) {
                    DeviceFound = TRUE;
                    ExBootSequenceItem = InsertItem(ExBootSequenceItem,Index,Insert);
                    Insert = Index;
                }
                Index = ExBootSequenceItem[Index].PostIndex;
                if(Index == 0xff) break;
            }
        }
        
        if(ExBootSequenceItem[i].ItemType == EX_LEGACY_SUBTITLE) {
            for(Index = i, Insert = i; ; ) {
               
                if(ExBootSequenceItem[Index].ItemType == ChangeDevTypeTemp && ExBootSequenceItem[Index].ItemLinked.Index == ChangeDevIndex) {
                    DeviceFound = TRUE;
                    ExBootSequenceItem = InsertItem(ExBootSequenceItem,Index,Insert);
                    Insert = Index;
                }
                Index = ExBootSequenceItem[Index].PostIndex;
                if(Index == 0xff) break;
            }
        }  
        
        if(ExBootSequenceItem[i].ItemType == EX_EXCLUDE_SUBTITLE) {
            for(Index = i; ; ) {
               
                if(ExBootSequenceItem[Index].ItemType == ChangeDevTypeTemp && ExBootSequenceItem[Index].ItemLinked.Index == ChangeDevIndex) {
                    DeviceFound = TRUE;
                }
                Index = ExBootSequenceItem[Index].PostIndex;
                if(Index == 0xff) break;
            }
        }  
        if(ExBootSequenceItem[i].ItemLinked.Junction == 0xff && ExBootSequenceItem[i].PostIndex == 0xff) break;
    }
    
    if(DeviceFound == FALSE) return EFI_UNSUPPORTED;
    
    return Status;
}
 

/**
    Procedure:   AdjustBootSequence
    Description: This routine will change boot sequence.
       
    @param UINT32 ItemData
    @param UINTN BootOrderItemSize
    @param BOOT_ORDER_ITEM *BootOrderItem
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
AdjustBootSequence(UINT32 ItemData, UINTN BootOrderItemSize, BOOT_ORDER_ITEM *BootOrderItem)
{
    EFI_STATUS  		Status = EFI_SUCCESS;
    UINT32      		ChangeDevType,ChangeDevIndex=0,ChangeDevTypeTemp;
	BOOT_ORDER_ITEM     * TempBootOrderItem =NULL ;
	UINTN				i=0,j=0 ;
	
    ChangeDevType =  ItemData & 0xFFFFFFF0;   
    ChangeDevIndex = ItemData & 0xFFFFFF0F;

    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, BootOrderItemSize, &TempBootOrderItem);//EIP148382_SRWIN&SRDOS_Problem Ken change
    if(EFI_ERROR(Status))   return  Status;

	switch (ChangeDevType) {
		//case 0x00:
			//FDD not support 
		//	break;

		case 0x10:
			if (ChangeDevIndex == 1) ChangeDevTypeTemp = OEM_SATA_PORT1;
			else if (ChangeDevIndex == 2) ChangeDevTypeTemp = OEM_SATA_PORT2;
			else if (ChangeDevIndex == 3) ChangeDevTypeTemp = OEM_SATA_PORT3;
			else if (ChangeDevIndex == 4) ChangeDevTypeTemp = OEM_SATA_PORT4;
			else if (ChangeDevIndex == 5) ChangeDevTypeTemp = OEM_SATA_PORT5;
			else if (ChangeDevIndex == 6) ChangeDevTypeTemp = OEM_SATA_PORT6;
			else if (ChangeDevIndex == 7) ChangeDevTypeTemp = OEM_SATA_PORT7;
			else if (ChangeDevIndex == 8) ChangeDevTypeTemp = OEM_SATA_PORT8;
			else if (ChangeDevIndex == 9) ChangeDevTypeTemp = OEM_SATA_PORT9;
			else if (ChangeDevIndex == 0x0A) ChangeDevTypeTemp = OEM_SATA_PORT10;
			
			for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp != BootOrderItem[i].Type) continue;
				TempBootOrderItem[j].Type = BootOrderItem[i].Type;
				TempBootOrderItem[j].Option = BootOrderItem[i].Option;
				TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
				TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
				TempBootOrderItem[j].Group = BootOrderItem[i].Group;
				TempBootOrderItem[j].Device = BootOrderItem[i].Device;
				TempBootOrderItem[j].Enable = 1;//BootOrderItem[i].Enable;
				TempBootOrderItem[j].Hidden = 0;//BootOrderItem[i].Hidden;
				TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
				TempBootOrderItem[j].Block = BootOrderItem[i].Block;
				TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
				j++;
			}

			for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp == BootOrderItem[i].Type) continue;
				TempBootOrderItem[j].Type = BootOrderItem[i].Type;
				TempBootOrderItem[j].Option = BootOrderItem[i].Option;
				TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
				TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
				TempBootOrderItem[j].Group = BootOrderItem[i].Group;
				TempBootOrderItem[j].Device = BootOrderItem[i].Device;
				TempBootOrderItem[j].Enable = BootOrderItem[i].Enable;
				TempBootOrderItem[j].Hidden = BootOrderItem[i].Hidden;
				TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
				TempBootOrderItem[j].Block = BootOrderItem[i].Block;
				TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
				j++;
			}

			break;

		//case 0x20:
			//SATA device by port, so it don't support ODD type.
		//	break;

#if defined LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT && LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT
		case 0x30:
			//USB FDD display by group
			ChangeDevTypeTemp = OEM_USB_FLOPPY;
			for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp != BootOrderItem[i].Type) continue;
				if ((BootOrderItem[i].Offset == 0)||(BootOrderItem[i].Offset == ChangeDevIndex)){
				    TempBootOrderItem[j].Type = BootOrderItem[i].Type;
				    TempBootOrderItem[j].Option = BootOrderItem[i].Option;
				    TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
					TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
					TempBootOrderItem[j].Group = BootOrderItem[i].Group;
					TempBootOrderItem[j].Device = BootOrderItem[i].Device;
					TempBootOrderItem[j].Enable = 1;//BootOrderItem[i].Enable;
					TempBootOrderItem[j].Hidden = 0;//BootOrderItem[i].Hidden;
					TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
					TempBootOrderItem[j].Block = BootOrderItem[i].Block;
					TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
					j++;
				}
			}

			for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp != BootOrderItem[i].Type) continue;
				if ((BootOrderItem[i].Offset == 0)||(BootOrderItem[i].Offset == ChangeDevIndex)) continue;
				TempBootOrderItem[j].Type = BootOrderItem[i].Type;
				TempBootOrderItem[j].Option = BootOrderItem[i].Option;
				TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
				TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
				TempBootOrderItem[j].Group = BootOrderItem[i].Group;
				TempBootOrderItem[j].Device = BootOrderItem[i].Device;
				TempBootOrderItem[j].Enable = 1;//BootOrderItem[i].Enable;
				TempBootOrderItem[j].Hidden = 0;//BootOrderItem[i].Hidden;
				TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
				TempBootOrderItem[j].Block = BootOrderItem[i].Block;
				TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
				j++;
			}

			for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp == BootOrderItem[i].Type) continue;
				TempBootOrderItem[j].Type = BootOrderItem[i].Type;
				TempBootOrderItem[j].Option = BootOrderItem[i].Option;
				TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
				TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
				TempBootOrderItem[j].Group = BootOrderItem[i].Group;
				TempBootOrderItem[j].Device = BootOrderItem[i].Device;
				TempBootOrderItem[j].Enable = BootOrderItem[i].Enable;
				TempBootOrderItem[j].Hidden = BootOrderItem[i].Hidden;
				TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
				TempBootOrderItem[j].Block = BootOrderItem[i].Block;
				TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
				j++;
			}			
			break;
#endif
			
#if defined LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT && LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT
		case 0x40:
			//USB Key display By group.
 			ChangeDevTypeTemp = OEM_USB_KEY;
			for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp != BootOrderItem[i].Type) continue;
				if ((BootOrderItem[i].Offset == 0)||(BootOrderItem[i].Offset == ChangeDevIndex)){
					TempBootOrderItem[j].Type = BootOrderItem[i].Type;
					TempBootOrderItem[j].Option = BootOrderItem[i].Option;
					TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
					TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
					TempBootOrderItem[j].Group = BootOrderItem[i].Group;
					TempBootOrderItem[j].Device = BootOrderItem[i].Device;
					TempBootOrderItem[j].Enable = 1;//BootOrderItem[i].Enable;
					TempBootOrderItem[j].Hidden = 0;//BootOrderItem[i].Hidden;
					TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
					TempBootOrderItem[j].Block = BootOrderItem[i].Block;
					TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
					j++;
				}
			}

			for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp != BootOrderItem[i].Type) continue;
				if ((BootOrderItem[i].Offset == 0)||(BootOrderItem[i].Offset == ChangeDevIndex)) continue;
				TempBootOrderItem[j].Type = BootOrderItem[i].Type;
				TempBootOrderItem[j].Option = BootOrderItem[i].Option;
				TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
				TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
				TempBootOrderItem[j].Group = BootOrderItem[i].Group;
				TempBootOrderItem[j].Device = BootOrderItem[i].Device;
				TempBootOrderItem[j].Enable = 1;//BootOrderItem[i].Enable;
				TempBootOrderItem[j].Hidden = 0;//BootOrderItem[i].Hidden;
				TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
				TempBootOrderItem[j].Block = BootOrderItem[i].Block;
				TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
				j++;
			}

			for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp == BootOrderItem[i].Type) continue;
				TempBootOrderItem[j].Type = BootOrderItem[i].Type;
				TempBootOrderItem[j].Option = BootOrderItem[i].Option;
				TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
				TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
				TempBootOrderItem[j].Group = BootOrderItem[i].Group;
				TempBootOrderItem[j].Device = BootOrderItem[i].Device;
				TempBootOrderItem[j].Enable = BootOrderItem[i].Enable;
				TempBootOrderItem[j].Hidden = BootOrderItem[i].Hidden;
				TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
				TempBootOrderItem[j].Block = BootOrderItem[i].Block;
				TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
				j++;
			}	
			break;
#endif
			
		case 0x50:
			//USB HDD display by group 
 			ChangeDevTypeTemp = OEM_USB_HDD;
			for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp != BootOrderItem[i].Type) continue;
				if ((BootOrderItem[i].Offset == 0)||(BootOrderItem[i].Offset == ChangeDevIndex)){
					TempBootOrderItem[j].Type = BootOrderItem[i].Type;
					TempBootOrderItem[j].Option = BootOrderItem[i].Option;
					TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
					TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
					TempBootOrderItem[j].Group = BootOrderItem[i].Group;
					TempBootOrderItem[j].Device = BootOrderItem[i].Device;
					TempBootOrderItem[j].Enable = 1;//BootOrderItem[i].Enable;
					TempBootOrderItem[j].Hidden = 0;//BootOrderItem[i].Hidden;
					TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
					TempBootOrderItem[j].Block = BootOrderItem[i].Block;
					TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
					j++;
				}
			}

			for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp != BootOrderItem[i].Type) continue;
				if ((BootOrderItem[i].Offset == 0)||(BootOrderItem[i].Offset == ChangeDevIndex)) continue;
				TempBootOrderItem[j].Type = BootOrderItem[i].Type;
				TempBootOrderItem[j].Option = BootOrderItem[i].Option;
				TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
				TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
				TempBootOrderItem[j].Group = BootOrderItem[i].Group;
				TempBootOrderItem[j].Device = BootOrderItem[i].Device;
				TempBootOrderItem[j].Enable = 1;//BootOrderItem[i].Enable;
				TempBootOrderItem[j].Hidden = 0;//BootOrderItem[i].Hidden;
				TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
				TempBootOrderItem[j].Block = BootOrderItem[i].Block;
				TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
				j++;
			}

			for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp == BootOrderItem[i].Type) continue;
				TempBootOrderItem[j].Type = BootOrderItem[i].Type;
				TempBootOrderItem[j].Option = BootOrderItem[i].Option;
				TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
				TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
				TempBootOrderItem[j].Group = BootOrderItem[i].Group;
				TempBootOrderItem[j].Device = BootOrderItem[i].Device;
				TempBootOrderItem[j].Enable = BootOrderItem[i].Enable;
				TempBootOrderItem[j].Hidden = BootOrderItem[i].Hidden;
				TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
				TempBootOrderItem[j].Block = BootOrderItem[i].Block;
				TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
				j++;
			}
			break;

		case 0x60:
			//USB ODD display By group.
  			ChangeDevTypeTemp = OEM_USB_CDROM;
			for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp != BootOrderItem[i].Type) continue;
				if ((BootOrderItem[i].Offset == 0)||(BootOrderItem[i].Offset == ChangeDevIndex)){

					TempBootOrderItem[j].Type = BootOrderItem[i].Type;
					TempBootOrderItem[j].Option = BootOrderItem[i].Option;
					TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
					TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
					TempBootOrderItem[j].Group = BootOrderItem[i].Group;
					TempBootOrderItem[j].Device = BootOrderItem[i].Device;
					TempBootOrderItem[j].Enable = 1;//BootOrderItem[i].Enable;
					TempBootOrderItem[j].Hidden = 0;//BootOrderItem[i].Hidden;
					TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
					TempBootOrderItem[j].Block = BootOrderItem[i].Block;
					TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
					j++;
				}
			}

			for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp != BootOrderItem[i].Type) continue;
				if ((BootOrderItem[i].Offset == 0)||(BootOrderItem[i].Offset == ChangeDevIndex)) continue;
				TempBootOrderItem[j].Type = BootOrderItem[i].Type;
				TempBootOrderItem[j].Option = BootOrderItem[i].Option;
				TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
				TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
				TempBootOrderItem[j].Group = BootOrderItem[i].Group;
				TempBootOrderItem[j].Device = BootOrderItem[i].Device;
				TempBootOrderItem[j].Enable = 1;//BootOrderItem[i].Enable;
				TempBootOrderItem[j].Hidden = 0;//BootOrderItem[i].Hidden;
				TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
				TempBootOrderItem[j].Block = BootOrderItem[i].Block;
				TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
				j++;
			}

			for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp == BootOrderItem[i].Type) continue;
				TempBootOrderItem[j].Type = BootOrderItem[i].Type;
				TempBootOrderItem[j].Option = BootOrderItem[i].Option;
				TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
				TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
				TempBootOrderItem[j].Group = BootOrderItem[i].Group;
				TempBootOrderItem[j].Device = BootOrderItem[i].Device;
				TempBootOrderItem[j].Enable = BootOrderItem[i].Enable;
				TempBootOrderItem[j].Hidden = BootOrderItem[i].Hidden;
				TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
				TempBootOrderItem[j].Block = BootOrderItem[i].Block;
				TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
				j++;
			}
			break;

		case 0x70:
			//Network display
			if (ChangeDevIndex == 1){
				ChangeDevTypeTemp = NETWORK_01;
			}else if (ChangeDevIndex == 2){
				ChangeDevTypeTemp = NETWORK_02;
			}

			for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp != BootOrderItem[i].Type) continue;
				TempBootOrderItem[j].Type = BootOrderItem[i].Type;
				TempBootOrderItem[j].Option = BootOrderItem[i].Option;
				TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
				TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
				TempBootOrderItem[j].Group = BootOrderItem[i].Group;
				TempBootOrderItem[j].Device = BootOrderItem[i].Device;
				TempBootOrderItem[j].Enable = 1;//BootOrderItem[i].Enable;
				TempBootOrderItem[j].Hidden = 0;//BootOrderItem[i].Hidden;
				TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
				TempBootOrderItem[j].Block = BootOrderItem[i].Block;
				TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
				j++;
			}

			for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp == BootOrderItem[i].Type) continue;
				TempBootOrderItem[j].Type = BootOrderItem[i].Type;
				TempBootOrderItem[j].Option = BootOrderItem[i].Option;
				TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
				TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
				TempBootOrderItem[j].Group = BootOrderItem[i].Group;
				TempBootOrderItem[j].Device = BootOrderItem[i].Device;
				TempBootOrderItem[j].Enable = BootOrderItem[i].Enable;
				TempBootOrderItem[j].Hidden = BootOrderItem[i].Hidden;
				TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
				TempBootOrderItem[j].Block = BootOrderItem[i].Block;
				TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
				j++;
			}	 	 	 
			break;

//LEM_D20111110_SCU >>>
#if SCU_DEVICE_SUPPORT
		case 0x80:
			//SCU Device
  			ChangeDevTypeTemp = OEM_SCU_DEVICE;
				
			for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp != BootOrderItem[i].Type) continue;
				if ((BootOrderItem[i].Offset == 0)||(BootOrderItem[i].Offset == ChangeDevIndex)){
					TempBootOrderItem[j].Type = BootOrderItem[i].Type;
					TempBootOrderItem[j].Option = BootOrderItem[i].Option;
					TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
					TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
					TempBootOrderItem[j].Group = BootOrderItem[i].Group;
					TempBootOrderItem[j].Device = BootOrderItem[i].Device;
					TempBootOrderItem[j].Enable = 1;//BootOrderItem[i].Enable;
					TempBootOrderItem[j].Hidden = 0;//BootOrderItem[i].Hidden;
					TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
					TempBootOrderItem[j].Block = BootOrderItem[i].Block;
					TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
					j++;
				}
			}

			for (i=0; i<BootOrderItemSize / sizeof(SMI_BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp != BootOrderItem[i].Type) continue;
				if ((BootOrderItem[i].Offset == 0)||(BootOrderItem[i].Offset == ChangeDevIndex)) continue;
				TempBootOrderItem[j].Type = BootOrderItem[i].Type;
				TempBootOrderItem[j].Option = BootOrderItem[i].Option;
				TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
				TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
				TempBootOrderItem[j].Group = BootOrderItem[i].Group;
				TempBootOrderItem[j].Device = BootOrderItem[i].Device;
				TempBootOrderItem[j].Enable = 1;//BootOrderItem[i].Enable;
				TempBootOrderItem[j].Hidden = 0;//BootOrderItem[i].Hidden;
				TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
				TempBootOrderItem[j].Block = BootOrderItem[i].Block;
				TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
				j++;
			}

			for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
			{
				if (ChangeDevTypeTemp == BootOrderItem[i].Type) continue;
				TempBootOrderItem[j].Type = BootOrderItem[i].Type;
				TempBootOrderItem[j].Option = BootOrderItem[i].Option;
				TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
				TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
				TempBootOrderItem[j].Group = BootOrderItem[i].Group;
				TempBootOrderItem[j].Device = BootOrderItem[i].Device;
				TempBootOrderItem[j].Enable = BootOrderItem[i].Enable;
				TempBootOrderItem[j].Hidden = BootOrderItem[i].Hidden;
				TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
				TempBootOrderItem[j].Block = BootOrderItem[i].Block;
				TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
				j++;
			}	 	 	 
			break;
#endif
//LEM_D20111110_SCU <<<
            
        case 0xB0:
            //PCIE Slot
            if (ChangeDevIndex == 0) ChangeDevTypeTemp = PCIE_SLOT_00;
            else if (ChangeDevIndex == 1) ChangeDevTypeTemp = PCIE_SLOT_01;
            else if (ChangeDevIndex == 2) ChangeDevTypeTemp = PCIE_SLOT_02;
            else if (ChangeDevIndex == 3) ChangeDevTypeTemp = PCIE_SLOT_03;
            else if (ChangeDevIndex == 4) ChangeDevTypeTemp = PCIE_SLOT_04;
            else if (ChangeDevIndex == 5) ChangeDevTypeTemp = PCIE_SLOT_05;
            else if (ChangeDevIndex == 6) ChangeDevTypeTemp = PCIE_SLOT_06;
            else if (ChangeDevIndex == 7) ChangeDevTypeTemp = PCIE_SLOT_07;
            else if (ChangeDevIndex == 8) ChangeDevTypeTemp = PCIE_SLOT_08;
            else if (ChangeDevIndex == 9) ChangeDevTypeTemp = PCIE_SLOT_09;
            else if (ChangeDevIndex == 0x0A) ChangeDevTypeTemp = PCIE_SLOT_10;
            else if (ChangeDevIndex == 0x0B) ChangeDevTypeTemp = PCIE_SLOT_11;
            else if (ChangeDevIndex == 0x0C) ChangeDevTypeTemp = PCIE_SLOT_12;
            else if (ChangeDevIndex == 0x0D) ChangeDevTypeTemp = PCIE_SLOT_13;
            else if (ChangeDevIndex == 0x0E) ChangeDevTypeTemp = PCIE_SLOT_14;
            else if (ChangeDevIndex == 0x0F) ChangeDevTypeTemp = PCIE_SLOT_15;
            else if (ChangeDevIndex == 16) ChangeDevTypeTemp = PCIE_SLOT_16;
            else if (ChangeDevIndex == 17) ChangeDevTypeTemp = PCIE_SLOT_17;
            else if (ChangeDevIndex == 18) ChangeDevTypeTemp = PCIE_SLOT_18;
            else if (ChangeDevIndex == 19) ChangeDevTypeTemp = PCIE_SLOT_19;
            else if (ChangeDevIndex == 20) ChangeDevTypeTemp = PCIE_SLOT_20;
            else if (ChangeDevIndex == 21) ChangeDevTypeTemp = PCIE_SLOT_21;
            else if (ChangeDevIndex == 22) ChangeDevTypeTemp = PCIE_SLOT_22;
            else if (ChangeDevIndex == 23) ChangeDevTypeTemp = PCIE_SLOT_23;
            else if (ChangeDevIndex == 24) ChangeDevTypeTemp = PCIE_SLOT_24;
            else if (ChangeDevIndex == 25) ChangeDevTypeTemp = PCIE_SLOT_25;
            else if (ChangeDevIndex == 26) ChangeDevTypeTemp = PCIE_SLOT_26;
            else if (ChangeDevIndex == 27) ChangeDevTypeTemp = PCIE_SLOT_27;
            else if (ChangeDevIndex == 28) ChangeDevTypeTemp = PCIE_SLOT_28;
            else if (ChangeDevIndex == 29) ChangeDevTypeTemp = PCIE_SLOT_29;
            else if (ChangeDevIndex == 30) ChangeDevTypeTemp = PCIE_SLOT_30;
            else if (ChangeDevIndex == 31) ChangeDevTypeTemp = PCIE_SLOT_31;
            
            for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
            {
                if (ChangeDevTypeTemp != BootOrderItem[i].Type) continue;
                TempBootOrderItem[j].Type = BootOrderItem[i].Type;
                TempBootOrderItem[j].Option = BootOrderItem[i].Option;
                TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
                TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
                TempBootOrderItem[j].Group = BootOrderItem[i].Group;
                TempBootOrderItem[j].Device = BootOrderItem[i].Device;
                TempBootOrderItem[j].Enable = 1;//BootOrderItem[i].Enable;
                TempBootOrderItem[j].Hidden = 0;//BootOrderItem[i].Hidden;
                TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
                TempBootOrderItem[j].Block = BootOrderItem[i].Block;
                TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
                j++;
            }
            
            for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
            {
                if (ChangeDevTypeTemp == BootOrderItem[i].Type) continue;
                TempBootOrderItem[j].Type = BootOrderItem[i].Type;
                TempBootOrderItem[j].Option = BootOrderItem[i].Option;
                TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
                TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
                TempBootOrderItem[j].Group = BootOrderItem[i].Group;
                TempBootOrderItem[j].Device = BootOrderItem[i].Device;
                TempBootOrderItem[j].Enable = BootOrderItem[i].Enable;
                TempBootOrderItem[j].Hidden = BootOrderItem[i].Hidden;
                TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
                TempBootOrderItem[j].Block = BootOrderItem[i].Block;
                TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
                j++;
            }
            
            break;
            
        case 0xD0:
            //VMD
            if (ChangeDevIndex == 1) ChangeDevTypeTemp = VMD_01;
            else if (ChangeDevIndex == 2) ChangeDevTypeTemp = VMD_02;
            else if (ChangeDevIndex == 3) ChangeDevTypeTemp = VMD_03;
            else if (ChangeDevIndex == 4) ChangeDevTypeTemp = VMD_04;
            else if (ChangeDevIndex == 5) ChangeDevTypeTemp = VMD_05;
            else if (ChangeDevIndex == 6) ChangeDevTypeTemp = VMD_06;
            
            for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
            {
                if (ChangeDevTypeTemp != BootOrderItem[i].Type) continue;
                TempBootOrderItem[j].Type = BootOrderItem[i].Type;
                TempBootOrderItem[j].Option = BootOrderItem[i].Option;
                TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
                TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
                TempBootOrderItem[j].Group = BootOrderItem[i].Group;
                TempBootOrderItem[j].Device = BootOrderItem[i].Device;
                TempBootOrderItem[j].Enable = 1;//BootOrderItem[i].Enable;
                TempBootOrderItem[j].Hidden = 0;//BootOrderItem[i].Hidden;
                TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
                TempBootOrderItem[j].Block = BootOrderItem[i].Block;
                TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
                j++;
            }
            
            for (i=0; i<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); i++)
            {
                if (ChangeDevTypeTemp == BootOrderItem[i].Type) continue;
                TempBootOrderItem[j].Type = BootOrderItem[i].Type;
                TempBootOrderItem[j].Option = BootOrderItem[i].Option;
                TempBootOrderItem[j].BbsNumber = BootOrderItem[i].BbsNumber;
                TempBootOrderItem[j].Catalog = BootOrderItem[i].Catalog;
                TempBootOrderItem[j].Group = BootOrderItem[i].Group;
                TempBootOrderItem[j].Device = BootOrderItem[i].Device;
                TempBootOrderItem[j].Enable = BootOrderItem[i].Enable;
                TempBootOrderItem[j].Hidden = BootOrderItem[i].Hidden;
                TempBootOrderItem[j].Expand = BootOrderItem[i].Expand;
                TempBootOrderItem[j].Block = BootOrderItem[i].Block;
                TempBootOrderItem[j].Offset = BootOrderItem[i].Offset;
                j++;
            }
            
            break;
            
		default: 
			return EFI_UNSUPPORTED;
	}

    //copy data from buffer.
    MemSet((UINT8*)BootOrderItem, BootOrderItemSize, 0);
    MemCpy((UINT8*)BootOrderItem,(UINT8*)TempBootOrderItem, BootOrderItemSize);    

    return EFI_SUCCESS;      
}


/**
    Procedure:   ChangePrimaryBootSequenceSwSmi
    Description: This handler will be invoked by Srdos to change primary boot sequence.
       
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
EFI_STATUS
ChangePrimaryBootSequenceSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE *pOemSwSmiCpuState
)
{
    EFI_STATUS Status = EFI_SUCCESS;

    UINT32 Attribute; //EIP586473 [USI][Lenovo-AIO][M90a-2] LEM/ESA/Innovation Minimum Patch List - 1222. >>*
    EX_BOOT_SEQUENCE_ITEM *ExBootSequenceItem = NULL;
    UINTN ExBootSequenceItemSize = 0;
    UINT32 ItemData = pOemSwSmiCpuState->RegECX;
//EIP586473 [USI][Lenovo-AIO][M90a-2] LEM/ESA/Innovation Minimum Patch List - 1222. > --	
//-    EFI_GUID    gEfiSetupGuid = SETUP_GUID;
//-    SETUP_DATA  SetupData;
//-    UINTN       VariableSize = sizeof(SETUP_DATA);
//EIP586473 [USI][Lenovo-AIO][M90a-2] LEM/ESA/Innovation Minimum Patch List - 1222. << --    
    Status = pRS->GetVariable(ExPrimaryBootSequenceVarName, &gExBootManagerGuid, &Attribute, &ExBootSequenceItemSize, ExBootSequenceItem);
    
    if(Status != EFI_BUFFER_TOO_SMALL) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;
        return  Status;
    }

    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, ExBootSequenceItemSize, &ExBootSequenceItem);

    if(EFI_ERROR(Status)) {
      pOemSwSmiCpuState->RegEAX = 0x80000000;
      return Status;
    }

    Status = pRS->GetVariable(ExPrimaryBootSequenceVarName, &gExBootManagerGuid, &Attribute, &ExBootSequenceItemSize, ExBootSequenceItem);
    if(EFI_ERROR(Status)) goto Exit;	//EIP587045 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 1229. +
//EIP586473 [USI][Lenovo-AIO][M90a-2] LEM/ESA/Innovation Minimum Patch List - 1222. >> --
    
//-    Status = pRS->GetVariable (L"Setup",&gEfiSetupGuid,&SetupAttribute,&VariableSize,&SetupData);
//-    if(EFI_ERROR(Status)) goto Exit;	//EIP587045 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 1229. +
//EIP586473 [USI][Lenovo-AIO][M90a-2] LEM/ESA/Innovation Minimum Patch List - 1222. << --
    
    Status = AdjustExBootSequence(ItemData, ExBootSequenceItemSize, ExBootSequenceItem);
    if(EFI_ERROR(Status)) goto Exit;	//EIP587045 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 1229. +
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[IH] Brefor reset ExBootSequenceItem \n"));
    LEM_DEBUG (( DEBUG_VERBOSE , "[IH] i                  pre   post \n"));
    {
        UINT8 i = 0;
        for(i = 0; i < ExBootSequenceItemSize / sizeof(EX_BOOT_SEQUENCE_ITEM); i++) {
            LEM_DEBUG (( DEBUG_VERBOSE , "[IH]%x   %x    %x    %x    %x    %x\n",i,ExBootSequenceItem[i].ItemType, ExBootSequenceItem[i].ItemLinked.Index, ExBootSequenceItem[i].PreIndex, ExBootSequenceItem[i].PostIndex,ExBootSequenceItem[i].OptionNum));
        }
    }
    Status = pRS->SetVariable(ExPrimaryBootSequenceVarName, &gExBootManagerGuid, Attribute, ExBootSequenceItemSize, ExBootSequenceItem); 
    
    if(!EFI_ERROR(Status)) {
        Status = AdjustBootOrder(ExBootSequenceItemSize, ExBootSequenceItem);
    }

    
Exit:  //EIP587045 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 1229. +
    if(EFI_ERROR(Status)) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;
    }

    if(ExBootSequenceItem != NULL)
        pSmst->SmmFreePool(ExBootSequenceItem);
    
    return Status;
}
#else
EFI_STATUS
ChangePrimaryBootSequenceSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT32              Attribute;
    UINT32      		ItemData = pOemSwSmiCpuState->RegECX;
    BOOT_ORDER_ITEM 	* BootOrderItem = NULL, *TempBootOrderItem = NULL;
	UINTN				BootOrderItemSize = 0, BootOrderSizeTemp = 0;
	BOOT_ORDER_ITEM 	* BootOrderItemPTR = NULL;

	Status = pRS->GetVariable(ExPrimaryBootOrderVarName, &gExBootManagerGuid, &Attribute, &BootOrderItemSize, BootOrderItem );//EIP148382_SRWIN&SRDOS_Problem Ken change

    if(Status != EFI_BUFFER_TOO_SMALL) {
	    pOemSwSmiCpuState->RegEAX = 0x80000000;
	    return  Status;
	}
	
	BootOrderSizeTemp = BootOrderItemSize;

    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, BootOrderItemSize, &BootOrderItem);//EIP148382_SRWIN&SRDOS_Problem Ken change

  	if(EFI_ERROR(Status)) {
  	  pOemSwSmiCpuState->RegEAX = 0x80000000;
  	  return Status;
	}

    Status = pRS->GetVariable(ExPrimaryBootOrderVarName, &gExBootManagerGuid, &Attribute, &BootOrderItemSize, BootOrderItem );//EIP148382_SRWIN&SRDOS_Problem Ken change
    if(EFI_ERROR(Status)) goto _ChangePrimaryBootSequenceExit ;
    
    
	Status = AdjustBootSequence(ItemData, BootOrderItemSize, BootOrderItem);
    if(EFI_ERROR(Status)) goto _ChangePrimaryBootSequenceExit ;
	
    Status = pRS->SetVariable(ExPrimaryBootOrderVarName, &gExBootManagerGuid, Attribute, BootOrderItemSize, BootOrderItem );//EIP148382_SRWIN&SRDOS_Problem Ken change

    
_ChangePrimaryBootSequenceExit:
    if (EFI_ERROR(Status)) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;
	}

	if (BootOrderItem!=NULL)
		pSmst->SmmFreePool(BootOrderItem);

    return Status;
}
#endif


/**
    Procedure:   ChangeAutoMaticBootSequenceSwSmi
    Description: This handler will be invoked by Srdos to change auto matic boot sequence.
       
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
EFI_STATUS
ChangeAutoMaticBootSequenceSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE *pOemSwSmiCpuState
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT32 Attribute;
    EX_BOOT_SEQUENCE_ITEM *ExBootSequenceItem = NULL;
    UINTN ExBootSequenceItemSize = 0;
    UINT32 ItemData = pOemSwSmiCpuState->RegECX;
    
    Status = pRS->GetVariable(ExAutoMaticBootSequenceVarName, &gExBootManagerGuid, &Attribute, &ExBootSequenceItemSize, ExBootSequenceItem);
    
    if(Status != EFI_BUFFER_TOO_SMALL) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;
        return  Status;
    }

    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, ExBootSequenceItemSize, &ExBootSequenceItem);

    if(EFI_ERROR(Status)) {
      pOemSwSmiCpuState->RegEAX = 0x80000000;
      return Status;
    }

    Status = pRS->GetVariable(ExAutoMaticBootSequenceVarName, &gExBootManagerGuid, &Attribute, &ExBootSequenceItemSize, ExBootSequenceItem);
    if(EFI_ERROR(Status)) 
        return Status;
    
    Status = AdjustExBootSequence(ItemData, ExBootSequenceItemSize, ExBootSequenceItem);
    
    Status = pRS->SetVariable(ExAutoMaticBootSequenceVarName, &gExBootManagerGuid, Attribute, ExBootSequenceItemSize, ExBootSequenceItem); 
    
    if(!EFI_ERROR(Status)) {
        Status = AdjustBootOrder(ExBootSequenceItemSize, ExBootSequenceItem);
    }
    
    if(EFI_ERROR(Status)) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;
    }

    if(ExBootSequenceItem != NULL)
        pSmst->SmmFreePool(ExBootSequenceItem);
    
    return Status;
}
#else
EFI_STATUS
ChangeAutoMaticBootSequenceSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT32              Attribute;
    UINT32              ItemData = pOemSwSmiCpuState->RegECX;
    BOOT_ORDER_ITEM     * BootOrderItem = NULL, *TempBootOrderItem = NULL;
    UINTN               BootOrderItemSize = 0, BootOrderSizeTemp = 0;
    BOOT_ORDER_ITEM     * BootOrderItemPTR = NULL;

    Status = pRS->GetVariable(ExAutoMaticBootOrderVarName, &gExBootManagerGuid, &Attribute, &BootOrderItemSize, BootOrderItem );//EIP148382_SRWIN&SRDOS_Problem Ken change

    if(Status != EFI_BUFFER_TOO_SMALL) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;
        return  Status;
    }
    
    BootOrderSizeTemp = BootOrderItemSize;

    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, BootOrderItemSize, &BootOrderItem);//EIP148382_SRWIN&SRDOS_Problem Ken change

    if(EFI_ERROR(Status)) {
      pOemSwSmiCpuState->RegEAX = 0x80000000;
      return Status;
    }

    Status = pRS->GetVariable(ExAutoMaticBootOrderVarName, &gExBootManagerGuid, &Attribute, &BootOrderItemSize, BootOrderItem );//EIP148382_SRWIN&SRDOS_Problem Ken change
    if(EFI_ERROR(Status)) goto _ChangePrimaryBootSequenceExit ;

    
    Status = AdjustBootSequence(ItemData, BootOrderItemSize, BootOrderItem);
    if(EFI_ERROR(Status)) goto _ChangePrimaryBootSequenceExit ;
    
    Status = pRS->SetVariable(ExAutoMaticBootOrderVarName, &gExBootManagerGuid, Attribute, BootOrderItemSize, BootOrderItem );//EIP148382_SRWIN&SRDOS_Problem Ken change

    
_ChangePrimaryBootSequenceExit:
    if (EFI_ERROR(Status)) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;
    }

    if (BootOrderItem!=NULL)
        pSmst->SmmFreePool(BootOrderItem);

    return Status;
}
#endif


/**
    Procedure:   ChangeErrorBootSequenceSwSmi
    Description: This handler will be invoked by Srdos to change Error boot sequence.
       
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
/**
    Procedure:   ChangeManufactureBootSequenceSwSmi
    Description: This handler will be invoked by Srdos to change primary boot sequence.
       
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/

#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
EFI_STATUS
ChangeErrorBootSequenceSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT32 Attribute;
    EX_BOOT_SEQUENCE_ITEM *ExBootSequenceItem = NULL;
    UINTN ExBootSequenceItemSize = 0;
    UINT32 ItemData = pOemSwSmiCpuState->RegECX;
    
    Status = pRS->GetVariable(ExErrorBootSequenceVarName, &gExBootManagerGuid, &Attribute, &ExBootSequenceItemSize, ExBootSequenceItem);
    
    if(Status != EFI_BUFFER_TOO_SMALL) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;
        return  Status;
    }

    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, ExBootSequenceItemSize, &ExBootSequenceItem);

    if(EFI_ERROR(Status)) {
      pOemSwSmiCpuState->RegEAX = 0x80000000;
      return Status;
    }

    Status = pRS->GetVariable(ExErrorBootSequenceVarName, &gExBootManagerGuid, &Attribute, &ExBootSequenceItemSize, ExBootSequenceItem);
    if(EFI_ERROR(Status)) 
        return Status;
    
    Status = AdjustExBootSequence(ItemData, ExBootSequenceItemSize, ExBootSequenceItem);
    
    
    Status = pRS->SetVariable(ExErrorBootSequenceVarName, &gExBootManagerGuid, Attribute, ExBootSequenceItemSize, ExBootSequenceItem); 
    
    if(!EFI_ERROR(Status)) {
        Status = AdjustBootOrder(ExBootSequenceItemSize, ExBootSequenceItem);
    }
    
    if(EFI_ERROR(Status)) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;
    }

    if(ExBootSequenceItem != NULL)
        pSmst->SmmFreePool(ExBootSequenceItem);
    
    return Status;
}
#else
EFI_STATUS
ChangeErrorBootSequenceSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT32              Attribute;
    UINT32              ItemData = pOemSwSmiCpuState->RegECX;
    BOOT_ORDER_ITEM     * BootOrderItem = NULL, *TempBootOrderItem = NULL;
    UINTN               BootOrderItemSize = 0, BootOrderSizeTemp = 0;
    BOOT_ORDER_ITEM     * BootOrderItemPTR = NULL;
    
    Status = pRS->GetVariable(ExErrorBootOrderVarName, &gExBootManagerGuid, &Attribute, &BootOrderItemSize, BootOrderItem );//EIP148382_SRWIN&SRDOS_Problem Ken change

    if(Status != EFI_BUFFER_TOO_SMALL) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;
        return  Status;
    }
    
    BootOrderSizeTemp = BootOrderItemSize;

    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, BootOrderItemSize, &BootOrderItem);//EIP148382_SRWIN&SRDOS_Problem Ken change

    if(EFI_ERROR(Status)) {
      pOemSwSmiCpuState->RegEAX = 0x80000000;
      return Status;
    }

    Status = pRS->GetVariable(ExErrorBootOrderVarName, &gExBootManagerGuid, &Attribute, &BootOrderItemSize, BootOrderItem );//EIP148382_SRWIN&SRDOS_Problem Ken change
    if(EFI_ERROR(Status)) goto _ChangePrimaryBootSequenceExit ;

    
    Status = AdjustBootSequence(ItemData, BootOrderItemSize, BootOrderItem);
    if(EFI_ERROR(Status)) goto _ChangePrimaryBootSequenceExit ;
    
    Status = pRS->SetVariable(ExErrorBootOrderVarName, &gExBootManagerGuid, Attribute, BootOrderItemSize, BootOrderItem );//EIP148382_SRWIN&SRDOS_Problem Ken change

    
_ChangePrimaryBootSequenceExit:
    if (EFI_ERROR(Status)) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;
    }

    if (BootOrderItem!=NULL)
        pSmst->SmmFreePool(BootOrderItem);

    return Status;
}
#endif

/**
    Procedure:   ChangeManufactureBootSequenceSwSmi
    Description: This handler will be invoked by Srdos to change primary boot sequence.
       
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
EFI_STATUS
ChangeManufactureBootSequenceSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT32 Attribute;
    EX_BOOT_SEQUENCE_ITEM *ExBootSequenceItem = NULL;
    UINTN ExBootSequenceItemSize = 0;
    UINT32 ItemData = pOemSwSmiCpuState->RegECX;
    
    Status = pRS->GetVariable(ExManufactureBootSequenceVarName, &gExBootManagerGuid, &Attribute, &ExBootSequenceItemSize, ExBootSequenceItem);
    
    if(Status != EFI_BUFFER_TOO_SMALL) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;
        return  Status;
    }

    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, ExBootSequenceItemSize, &ExBootSequenceItem);

    if(EFI_ERROR(Status)) {
      pOemSwSmiCpuState->RegEAX = 0x80000000;
      return Status;
    }

    Status = pRS->GetVariable(ExManufactureBootSequenceVarName, &gExBootManagerGuid, &Attribute, &ExBootSequenceItemSize, ExBootSequenceItem);
    if(EFI_ERROR(Status)) 
        return Status;
    
    Status = AdjustExBootSequence(ItemData, ExBootSequenceItemSize, ExBootSequenceItem);
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[IH] Check ExBootSequenceItem \n"));
    LEM_DEBUG (( DEBUG_VERBOSE , "[IH] i                  pre   post \n"));
    {
    UINT8 i = 0;
    for(i = 0; i < ExBootSequenceItemSize / sizeof(EX_BOOT_SEQUENCE_ITEM); i++) {
        LEM_DEBUG (( DEBUG_VERBOSE , "[IH]%x   %x    %x    %x    %x    %x\n",i,ExBootSequenceItem[i].ItemType, ExBootSequenceItem[i].ItemLinked.Index, ExBootSequenceItem[i].PreIndex, ExBootSequenceItem[i].PostIndex,ExBootSequenceItem[i].OptionNum));
    }
    }
    Status = pRS->SetVariable(ExManufactureBootSequenceVarName, &gExBootManagerGuid, Attribute, ExBootSequenceItemSize, ExBootSequenceItem); 
    if(!EFI_ERROR(Status)) {
        Status = AdjustBootOrder(ExBootSequenceItemSize, ExBootSequenceItem);
    }
    
    if(EFI_ERROR(Status)) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;
    }

    if(ExBootSequenceItem != NULL)
        pSmst->SmmFreePool(ExBootSequenceItem);
    
    return Status;
}
#else
EFI_STATUS
ChangeManufactureBootSequenceSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT32              Attribute;
    UINT32      		ItemData = pOemSwSmiCpuState->RegECX;
    BOOT_ORDER_ITEM 	* BootOrderItem = NULL, *TempBootOrderItem = NULL;
	UINTN				BootOrderItemSize = 0, BootOrderSizeTemp = 0;
	BOOT_ORDER_ITEM 	* BootOrderItemPTR = NULL;

	Status = pRS->GetVariable(ExManufactureBootOrderVarName, &gExBootManagerGuid, &Attribute, &BootOrderItemSize, BootOrderItem );//EIP148382_SRWIN&SRDOS_Problem Ken change

	LEM_DEBUG (( DEBUG_VERBOSE , "[IH] ChangeManufactureBootSequenceSwSmi \n"));
    if(Status != EFI_BUFFER_TOO_SMALL) {
	    pOemSwSmiCpuState->RegEAX = 0x80000000;
	    return  Status;
	}
	
	BootOrderSizeTemp = BootOrderItemSize;

    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, BootOrderItemSize, &BootOrderItem);//EIP148382_SRWIN&SRDOS_Problem Ken change

  	if(EFI_ERROR(Status)) {
  	  pOemSwSmiCpuState->RegEAX = 0x80000000;
  	  return Status;
	}

    Status = pRS->GetVariable(ExManufactureBootOrderVarName, &gExBootManagerGuid, &Attribute, &BootOrderItemSize, BootOrderItem );//EIP148382_SRWIN&SRDOS_Problem Ken change
    if(EFI_ERROR(Status)) goto _ChangePrimaryBootSequenceExit ;
    
    
	Status = AdjustBootSequence(ItemData, BootOrderItemSize, BootOrderItem);
    if(EFI_ERROR(Status)) goto _ChangePrimaryBootSequenceExit ;
	
    Status = pRS->SetVariable(ExManufactureBootOrderVarName, &gExBootManagerGuid, Attribute, BootOrderItemSize, BootOrderItem );//EIP148382_SRWIN&SRDOS_Problem Ken change

    
_ChangePrimaryBootSequenceExit:
    if (EFI_ERROR(Status)) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;
	}

	if (BootOrderItem!=NULL)
		pSmst->SmmFreePool(BootOrderItem);

    return Status;
}
#endif

/**
    Procedure:   ChangePrimaryBootSequenceSwSmi
    Description: This handler will be invoked by Srdos to change primary boot sequence.
       
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
EFI_STATUS
ChangeFirstBootDeviceSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE *pOemSwSmiCpuState
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT8 ChangeDevType = 0,ChangeDevIndex = 0;
    UINT32 ItemData = pOemSwSmiCpuState->RegECX;
    EFI_GUID    gEfiSetupGuid = SETUP_GUID;
    SETUP_DATA  SetupData;
    UINTN       VariableSize = sizeof(SETUP_DATA);
    UINT32      SetupAttribute;
    UINTN       Size;
    PORT_PRESENT_VAR PortPresent;
    PCIE_PORT_PRESENT_VAR PciePortPresent;
#if (defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1) || (defined VmdVrocWrapper_SUPPORT && VmdVrocWrapper_SUPPORT == 1)
    VMD_PRESENT_VAR VMDPresent;
#endif
    
    ChangeDevType =  (UINT8)(ItemData & 0xFFFFFFF0);   
    ChangeDevIndex = (UINT8)(ItemData & 0xFFFFFF0F);
    
    Status = pRS->GetVariable (L"Setup",&gEfiSetupGuid,&SetupAttribute,&VariableSize,&SetupData);
    if (EFI_ERROR(Status)){
        pOemSwSmiCpuState->RegEAX = 0x80000000;
        return Status;
    }
    
    MemSet(&PortPresent, sizeof(PORT_PRESENT_VAR), 0x00);
    MemSet(&PciePortPresent, sizeof(PCIE_PORT_PRESENT_VAR), 0x00);
#if (defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1) || (defined VmdVrocWrapper_SUPPORT && VmdVrocWrapper_SUPPORT == 1)
    MemSet(&VMDPresent, sizeof(VMD_PRESENT_VAR), 0x00);
#endif
    
    Size = sizeof(PORT_PRESENT_VAR) ;
    Status = pRS->GetVariable( sPortPresentVarName ,
                               &gLenovoGlobalVariableGuid ,
                               NULL ,
                               &Size ,
                               &PortPresent
                               ) ;
    if (EFI_ERROR(Status)){
        pOemSwSmiCpuState->RegEAX = 0x80000000;
        return Status;
    }
    
    Size = sizeof(PCIE_PORT_PRESENT_VAR);
    Status = pRS->GetVariable( sPciePortPresentVarName, \
                               &gLenovoGlobalVariableGuid, \
                               NULL, \
                               &Size ,\
                               &PciePortPresent
                               );
    if (EFI_ERROR(Status)){
        pOemSwSmiCpuState->RegEAX = 0x80000000;
        return Status;
    }
    
#if (defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1) || (defined VmdVrocWrapper_SUPPORT && VmdVrocWrapper_SUPPORT == 1)
    Size = sizeof(VMD_PRESENT_VAR) ;
    Status = pRS->GetVariable( sVMDPresentVarName ,
                               &gLenovoGlobalVariableGuid ,
                               NULL ,
                               &Size ,
                               &VMDPresent
                               ) ;
    if (EFI_ERROR(Status)){
        pOemSwSmiCpuState->RegEAX = 0x80000000;
        return Status;
    }
#endif
    
    if(IsLEMManufacturingMode()) {
        switch (ChangeDevType) {
            case 0x0://Boot Order
                SetupData.ManufacturingBootOptions = EX_BOOT_ORDER_OPTION;
                break;
            case 0x10://Network
                if(ChangeDevIndex == 0){
                    SetupData.ManufacturingBootOptions = EX_NETWORK_OPTION;
                    SetupData.ManufacturingNetworkPriority = 0;
                    break;
                }else if(ChangeDevIndex < MAX_NETWORK_NUMBER){
                    SetupData.ManufacturingBootOptions = EX_NETWORK_OPTION;
                    SetupData.ManufacturingNetworkPriority = ChangeDevIndex;
                    break;
                }else{
                    pOemSwSmiCpuState->RegEAX = 0x80000000;
                    break;
                }
            case 0x20://SATA
                if(ChangeDevIndex == 0){
                    SetupData.ManufacturingBootOptions = EX_SATA_OPTION;
                    SetupData.ManufacturingSATAPriority = 0;
                    break;
                }else if(ChangeDevIndex < MAX_SATAPORT_NUMBER){
                    SetupData.ManufacturingBootOptions = EX_SATA_OPTION;
                    if(PortPresent.Present[ChangeDevIndex] == 0){
                        pOemSwSmiCpuState->RegEAX = 0x80000000;
                        break;
                    }
                    SetupData.ManufacturingSATAPriority = ChangeDevIndex;
                    break;
                }else{
                    pOemSwSmiCpuState->RegEAX = 0x80000000;
                    break;
                }
            case 0x30://M.2 Drive
                if(ChangeDevIndex == 0){//M2_DRIVE command
                    SetupData.ManufacturingBootOptions = EX_M2_DRIVE_OPTION;
                    SetupData.ManufacturingM2Priority = 0;
                    break;
                }else if(ChangeDevIndex < MAX_PCIE_SOLT_NUMBER){
                    SetupData.ManufacturingBootOptions = EX_M2_DRIVE_OPTION;
                    SetupData.ManufacturingM2Priority = 0;
                    //NEED OEM+ODM Porting!!!
                    //case by case porting, 
                    //Sample
					//"ChangeDevIndex == X" means "/fbd M2_DRIVER_X" command
					//"SetupData.ManufacturingM2Priority = Y", "Y" means slot number of M.2 Drive X in PcieSlotPrintedTable
					
					/*
                    if(ChangeDevIndex == 1) SetupData.ManufacturingM2Priority = 1;//M.2 Drive 1 -> Pcie Slot 1
                    if(ChangeDevIndex == 2) SetupData.ManufacturingM2Priority = 5;//M.2 Drive 2 -> Pcie Slot 5
                    
                    if(PciePortPresent.Port[ SetupData.ManufacturingM2Priority ].Present == 0 || PciePortPresent.Port[ SetupData.ManufacturingM2Priority ].M2Slot == FALSE){
                        pOemSwSmiCpuState->RegEAX = 0x80000000;
                    }
					*/
                    break;
                }else{
                    pOemSwSmiCpuState->RegEAX = 0x80000000;
                    break;
                }
            case 0x40://PCIe Drive
                if(ChangeDevIndex == 0){
                    SetupData.ManufacturingBootOptions = EX_PCIE_DRIVE_OPTION;
                    SetupData.ManufacturingPCIEPriority = 0;
                    break;
                }else if(ChangeDevIndex < MAX_PCIE_SOLT_NUMBER){
                    SetupData.ManufacturingBootOptions = EX_PCIE_DRIVE_OPTION;
                    if(PciePortPresent.Port[ChangeDevIndex].Present == 0 || PciePortPresent.Port[ChangeDevIndex].M2Slot == TRUE){
                        pOemSwSmiCpuState->RegEAX = 0x80000000;
                        break;
                    }
                    SetupData.ManufacturingPCIEPriority = ChangeDevIndex;
                    break;
                }else{
                    pOemSwSmiCpuState->RegEAX = 0x80000000;
                    break;
                }
#if (defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1) || (defined VmdVrocWrapper_SUPPORT && VmdVrocWrapper_SUPPORT == 1)
            case 0x50://VMD Drive
                if(ChangeDevIndex == 0){
                    SetupData.ManufacturingBootOptions = EX_VMD_DRIVE_OPTION;
                    SetupData.ManufacturingVMDPriority = 0;
                    break;
                }else if(ChangeDevIndex < MAX_VMD_NUMBER){
                    SetupData.ManufacturingBootOptions = EX_VMD_DRIVE_OPTION;
                    if(VMDPresent.Present[ChangeDevIndex] == 0){
                        pOemSwSmiCpuState->RegEAX = 0x80000000;
                        break;
                    }
                    SetupData.ManufacturingVMDPriority = ChangeDevIndex;
                    break;
                }else{
                    pOemSwSmiCpuState->RegEAX = 0x80000000;
                    break;
                }
#endif
            case 0x60://USB
                if(ChangeDevIndex == 0) SetupData.ManufacturingBootOptions = EX_USB_HDD_OPTION;//USB HDD
                if(ChangeDevIndex == 1) SetupData.ManufacturingBootOptions = EX_USB_CDROM_OPTION;//USB CDROM
                break;
            default: 
                pOemSwSmiCpuState->RegEAX = 0x80000000;
        }
    }else{
        switch (ChangeDevType) {
            case 0x0://Boot Order
                SetupData.FirstBootDevice = EX_BOOT_ORDER_OPTION;
                break;
            case 0x10://Network
                if(ChangeDevIndex == 0){
                    SetupData.FirstBootDevice = EX_NETWORK_OPTION;
                    SetupData.FirstNetworkDevice = 0;
                    break;
                }else if(ChangeDevIndex < MAX_NETWORK_NUMBER){
                    SetupData.FirstBootDevice = EX_NETWORK_OPTION;
                    SetupData.FirstNetworkDevice = ChangeDevIndex;
                    break;
                }else{
                    pOemSwSmiCpuState->RegEAX = 0x80000000;
                    break;
                }
            case 0x20://SATA
                if(ChangeDevIndex == 0){
                    SetupData.FirstBootDevice = EX_SATA_OPTION;
                    SetupData.FirstSATADevice = 0;
                    break;
                }else if(ChangeDevIndex < MAX_SATAPORT_NUMBER){
                    SetupData.FirstBootDevice = EX_SATA_OPTION;
                    if(PortPresent.Present[ChangeDevIndex] == 0){
                        pOemSwSmiCpuState->RegEAX = 0x80000000;
                        break;
                    }
                    SetupData.FirstSATADevice = ChangeDevIndex;
                    break;
                }else{
                    pOemSwSmiCpuState->RegEAX = 0x80000000;
                    break;
                }
            case 0x30://M.2 Drive
                if(ChangeDevIndex == 0){//M2_DRIVE command
                    SetupData.FirstBootDevice = EX_M2_DRIVE_OPTION;
                    SetupData.FirstM2Device = 0;
                    break;
                }else if(ChangeDevIndex < MAX_PCIE_SOLT_NUMBER){
                    SetupData.FirstBootDevice = EX_M2_DRIVE_OPTION;
                    SetupData.FirstM2Device = 0;
                    //NEED OEM+ODM Porting!!!
                    //case by case porting, 
                    //Sample
					//"ChangeDevIndex == X", "X" means "/fbd M2_DRIVER_X" command
					//"SetupData.FirstM2Device = Y", "Y" means slot number of M.2 Drive X in PcieSlotPrintedTable
					
					/*
                    if(ChangeDevIndex == 1) SetupData.FirstM2Device = 1;//M.2 Drive 1 -> Pcie Slot 1
                    if(ChangeDevIndex == 2) SetupData.FirstM2Device = 5;//M.2 Drive 2 -> Pcie Slot 5
                    
                    if(PciePortPresent.Port[ SetupData.FirstM2Device ].Present == 0 || PciePortPresent.Port[ SetupData.FirstM2Device ].M2Slot == FALSE){
                        pOemSwSmiCpuState->RegEAX = 0x80000000;
                    }
					*/
                    break;
                }else{
                    pOemSwSmiCpuState->RegEAX = 0x80000000;
                    break;
                }
            case 0x40://PCIe Drive
                if(ChangeDevIndex == 0){
                    SetupData.FirstBootDevice = EX_PCIE_DRIVE_OPTION;
                    SetupData.FirstPCIEDevice = 0;
                    break;
                }else if(ChangeDevIndex < MAX_PCIE_SOLT_NUMBER){
                    SetupData.FirstBootDevice = EX_PCIE_DRIVE_OPTION;
                    if(PciePortPresent.Port[ChangeDevIndex].Present == 0){
                        pOemSwSmiCpuState->RegEAX = 0x80000000;
                        break;
                    }
                    SetupData.FirstPCIEDevice = ChangeDevIndex;
                    break;
                }else{
                    pOemSwSmiCpuState->RegEAX = 0x80000000;
                    break;
                }
#if (defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1) || (defined VmdVrocWrapper_SUPPORT && VmdVrocWrapper_SUPPORT == 1)
            case 0x50://VMD Drive
                if(ChangeDevIndex == 0){
                    SetupData.FirstBootDevice = EX_VMD_DRIVE_OPTION;
                    SetupData.FirstVMDDevice = 0;
                    break;
                }else if(ChangeDevIndex < MAX_VMD_NUMBER){
                    SetupData.FirstBootDevice = EX_VMD_DRIVE_OPTION;
                    if(VMDPresent.Present[ChangeDevIndex] == 0){
                        pOemSwSmiCpuState->RegEAX = 0x80000000;
                        break;
                    }
                    SetupData.FirstVMDDevice = ChangeDevIndex;
                    break;
                }else{
                    pOemSwSmiCpuState->RegEAX = 0x80000000;
                    break;
                }
#endif                
            case 0x60://USB
                if(ChangeDevIndex == 0) SetupData.FirstBootDevice = EX_USB_HDD_OPTION;//USB HDD
                if(ChangeDevIndex == 1) SetupData.FirstBootDevice = EX_USB_CDROM_OPTION;//USB CDROM
                break;
            default: 
                pOemSwSmiCpuState->RegEAX = 0x80000000;
        }
    }
    
    if(!pOemSwSmiCpuState->RegEAX){
        Status = pRS->SetVariable (L"Setup", &gEfiSetupGuid, SetupAttribute, VariableSize, &SetupData);
    
        if(EFI_ERROR(Status)) {
            pOemSwSmiCpuState->RegEAX = 0x80000000;
        }
    }
    
    return Status;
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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
