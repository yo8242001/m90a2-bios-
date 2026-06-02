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

//******************************************************************************
// $Header:\LenovoPkg\Universal\OemExBootOrder\CreatExBootOrder.c    2015/12/2 13:17:59 ivanhu $
//
// $Revision: 1 $
//
// $Date:2013/5/6 11:19:29  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\OemExBootOrder\CreatExBootOrder.c $
//
// 2. 2016/03/28 16:44:00 IvanHu
//    Add hidden unnecessary item dynamically before create boot variable.
//
// 1. 2015/12/2 13:17:59 ivanhu $
//   Initial Version.
// 
 
/** 
  Name: CreatExBootOrder.c
  
  Description: 
        
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <EFI.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "minisetup.h"
#include <Library\LEMCSPLib.h>
#include <Library\OEMEMLib.h>
#include <CollectBootInfo.h>
#include <OemExBootOrderCommon.h>
#include <LenovoModulePkg\Universal\Bds\OemRaidSequenceByPort\LemPriorityOfRaidHdd.h> 
#include <Protocol\CollectBootInfoProtocol.h>
#include "OemExBootOrder.h"
#include <GenericVar.h>


//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------
extern EFI_STATUS RemoveBootOptionItem(BOOT_ORDER_ITEM *BootOrderItem, UINT16 *BootOrderCount, UINT16 RemoveIndex);
extern EFI_STATUS AddBootOptionItem(BOOT_ORDER_ITEM *BootOrderItem, UINT16 *BootOrderCount, UINT16 GroupIndex, UINT16 BbsNumber, UINT16 BootOption);
extern UINT8 GetBootOrderCatalogItemType(BOOT_ORDER_ITEM *BootOrderItem, UINT16 *BootOrderCount, UINT16 GroupIndex);
BOOLEAN BootOptionInOemBootOrderVar(BOOT_ORDER_ITEM *BootOrderItem, UINT16 *BootOrderCount, UINT16 BootOption);
//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------
//TRANSPLANT MACRO
#define EX_PRIMARY_BOOTORDER              0
#define EX_ERROR_BOOTORDER                1
#define EX_AUTO_BOOTORDER                 2
#define EX_MANUFACTURE_BOOTORDER          3
//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------

#define MaxOemExBootOrderCount  150
 
/**
     Procedure:   SetWinFlag
     Description: change the hdd to the first boot sequence after install win8 OS.
     
     @param  
     
     @retval  
**/
VOID SetWin8Flag()
{
    EFI_STATUS  Status;
    UINT16      WIN8_FLAG = 0;

    if(LEMIsCsmOff())
    {
        Status = gRT->SetVariable(L"WIN8FLAG",
                    &gExWin8InstalledGuid,
                    EFI_VARIABLE_NON_VOLATILE | 
                    EFI_VARIABLE_BOOTSERVICE_ACCESS | 
                    EFI_VARIABLE_RUNTIME_ACCESS,
                    sizeof(UINT16),
                    &WIN8_FLAG);  
    }

    return;
}
 
/**
     Procedure:   SetBootOptionWIN8First
     Description: change the hdd to the first boot sequence after install win8 OS.
     
     @param   BOOT_ORDER_ITEM  *SaveBrdItem,
     @param   UINT16           BootOrderItemSize,
     
     @retval  
**/
VOID SetBootOptionWIN8First(
  BOOT_ORDER_ITEM  *SaveBrdItem,
  UINT16           BootOrderItemSize
)
{
    EFI_STATUS  Status;
    UINT16      WIN8_FLAG = 0;
    UINTN       Size=0;
    UINT16      Index = 0,Type = 0;
    UINT16      i, j;
    BOOT_ORDER_ITEM *TempBootOrderItem = NULL;

    Status = pBS->AllocatePool(EfiBootServicesData, BootOrderItemSize, &TempBootOrderItem);

    Size = sizeof (UINT16);
    Status = pRS->GetVariable(L"WIN8FLAG", &gExWin8InstalledGuid,NULL, &Size, &WIN8_FLAG);

    LEM_DEBUG (( DEBUG_VERBOSE, "  WIN8_FLAG = %x \n",WIN8_FLAG));
    if((!EFI_ERROR(Status)) && WIN8_FLAG)
    {
        for ( i = 0; i < BootOrderItemSize/sizeof(BOOT_ORDER_ITEM) ; i++)
        {
            if ((SaveBrdItem[i].Type >= OEM_SATA_PORT1) &&
                (SaveBrdItem[i].Type < OEM_SATA_PORT1+MAX_SATAPORT_NUMBER))
            {
                if(SaveBrdItem[i].Option == 0)
                {
                    Type = SaveBrdItem[i].Type;
                    for(j=0; j < BootOrderItemSize/sizeof(BOOT_ORDER_ITEM); j++)
                    {
                        if (SaveBrdItem[j].Type != Type) continue;
                        TempBootOrderItem[Index].Type = SaveBrdItem[j].Type;
                        TempBootOrderItem[Index].Option = SaveBrdItem[j].Option;
                        TempBootOrderItem[Index].BbsNumber = SaveBrdItem[j].BbsNumber;
                        TempBootOrderItem[Index].Catalog = SaveBrdItem[j].Catalog;
                        TempBootOrderItem[Index].Group = SaveBrdItem[j].Group;
                        TempBootOrderItem[Index].Device = SaveBrdItem[j].Device;
                        TempBootOrderItem[Index].Enable = SaveBrdItem[j].Enable;
                        TempBootOrderItem[Index].Hidden = SaveBrdItem[j].Hidden;
                        TempBootOrderItem[Index].Expand = SaveBrdItem[j].Expand;
                        TempBootOrderItem[Index].Block = SaveBrdItem[j].Block;
                        TempBootOrderItem[Index].Offset = SaveBrdItem[j].Offset;
                        Index++;
                    }
                    for(j=0; j < BootOrderItemSize/sizeof(BOOT_ORDER_ITEM); j++)
                    {
                        if (SaveBrdItem[j].Type == Type) continue;
                        TempBootOrderItem[Index].Type = SaveBrdItem[j].Type;
                        TempBootOrderItem[Index].Option = SaveBrdItem[j].Option;
                        TempBootOrderItem[Index].BbsNumber = SaveBrdItem[j].BbsNumber;
                        TempBootOrderItem[Index].Catalog = SaveBrdItem[j].Catalog;
                        TempBootOrderItem[Index].Group = SaveBrdItem[j].Group;
                        TempBootOrderItem[Index].Device = SaveBrdItem[j].Device;
                        TempBootOrderItem[Index].Enable = SaveBrdItem[j].Enable;
                        TempBootOrderItem[Index].Hidden = SaveBrdItem[j].Hidden;
                        TempBootOrderItem[Index].Expand = SaveBrdItem[j].Expand;
                        TempBootOrderItem[Index].Block = SaveBrdItem[j].Block;
                        TempBootOrderItem[Index].Offset = SaveBrdItem[j].Offset;
                        Index++;
                    }
                    //copy data from buffer.
                    MemSet((UINT8*)SaveBrdItem, BootOrderItemSize, 0);
                    MemCpy((UINT8*)SaveBrdItem,(UINT8*)TempBootOrderItem, BootOrderItemSize); 
                    break;
                }                
            }
        } 
    }
}
 
/**
     Procedure:   HiddenNetworkItem
     Description: This function Hidden network item if there is no network boot option .
     
     @param   BOOT_ORDER_ITEM *BootOrderItem - oem boot order item
     @param   UINT16 BootOrderCount - oem boot order item count
     
     @retval  
**/
VOID HiddenNetworkItem(BOOT_ORDER_ITEM *BootOrderItem,UINT16 *BootOrderCount)
{
    UINT16    i;

#if NETWORK_DEVICE_GROUP_NUMBER
    // Hidden didn't found network device
    for ( i = 0; i < *BootOrderCount ; i++)
    {
        if ((BootOrderItem[i].Type >= NETWORK_01) &&
            (BootOrderItem[i].Type <= NETWORK_16))
        {
            if ((BootOrderItem[i].Option == 0xFFFF)&&
                (BootOrderItem[i+1].Type != BootOrderItem[i].Type))
            {
                BootOrderItem[i].Hidden = TRUE;
            }
            else
            {
                if(BootOrderItem[i].Enable == TRUE)
                    BootOrderItem[i].Hidden = FALSE;
                else
                    BootOrderItem[i].Hidden = TRUE;
            }
         }
     }
#else
    for ( i = 0; i < *BootOrderCount ; i++)
    {
        if (BootOrderItem[i].Type == NETWORK)             
        {
            if ((BootOrderItem[i].Option == 0xFFFF)&&
            (BootOrderItem[i+1].Type != NETWORK))
            {
                BootOrderItem[i].Hidden = TRUE;
                //-BootOrderItem[i].Enable = FALSE;
            }
            else 
            {
                if(BootOrderItem[i].Enable == TRUE)
                    BootOrderItem[i].Hidden = FALSE;
                else
                    BootOrderItem[i].Hidden = TRUE;
            }
        }
    }
#endif
}
 
/**
     Procedure:   ReorderUsbDeviceBy_gBootData
     Description:  
     
     @param   
     
     @retval  
**/
VOID
ReorderUsbDeviceBy_gBootData()
{
    EFI_STATUS  Status;
    UINT8       i,j;
    UINT16      LoopType = 0xff,LoopIndex = 0xff ,MaxIndex = 0 ,OrderedIndex = 0;
    UINT16      TempBootNumber[10] = {0xff};
    LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL;
	COLLECT_BOOT_INFO_PROTOCOL     *pCollectBootInfoProtocol =NULL;

    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &pCollectBootInfoProtocol);
    if(EFI_ERROR(Status)) return ;
   

    if(pCollectBootInfoProtocol == NULL)
        return ;
    
    for(LoopType=OEM_USB_KEY;LoopType <= OEM_USB_CDROM;LoopType++)
    {
    	OrderedIndex=0;MaxIndex=0;
    	
    	Status = pCollectBootInfoProtocol->GetMaxIndexNumByType(LoopType,&MaxIndex); 
    	if(EFI_ERROR(Status)) continue;
    	//if(MaxIndex <= 1) continue;

    	for(LoopIndex = 0;LoopIndex<MaxIndex;LoopIndex++)
    	{
    		Status = pCollectBootInfoProtocol->GetBootInfoByType(LoopType,LoopIndex,&pNode); 
    		if(EFI_ERROR(Status)) break;
    		TempBootNumber[LoopIndex] = pNode->BootOptionNumber;
    	}
    	
    	for(i=0;i<gBootOptionCount;i++)
    	{
    		for(j=0;j<MaxIndex;j++)
    		{
    			if (gBootData[i].Option == TempBootNumber[j])
    			{   				
    				Status = pCollectBootInfoProtocol->UpdateIndexByBootNumber(TempBootNumber[j],OrderedIndex);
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
     Procedure:   DeleteUnnecessaryItem
     Description:  This function Hidden Sata & PCIE item if there is no PrintedPort in SataPortOverride Table .
     
     @param   BOOT_ORDER_ITEM *BootOrderItem - oem boot order item
     @param   UINT16 BootOrderCount - oem boot order item count
     
     @retval 
     NOTE: DisabledBootOrder refer to UpdateBootOrderToHii.c HiddenSataBySataPortOverride 
**/
BOOT_ORDER_ITEM* 
DeleteUnnecessaryItem(BOOT_ORDER_ITEM *BootOrderItem,UINT16 *ItemCount)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT16                      i,ItemSize;
    UINTN                       Size = sizeof(PORT_PRESENT_VAR);
    BOOT_ORDER_ITEM             TempBootOrderItem[MaxOemExBootOrderCount],*CurrentBrdItem = NULL;
    PORT_PRESENT_VAR            PortPresent;  
    PCIE_PORT_PRESENT_VAR       PciePortPresent;
    
	ItemSize = (*ItemCount) * sizeof(BOOT_ORDER_ITEM);
	MemCopy( TempBootOrderItem, BootOrderItem, ItemSize);

    
    //Reset pervious bootoption 
    for(i = 0; i< *ItemCount; i++)
    {
        if(TempBootOrderItem[i].Type > OEM_SATA_PORT15 || TempBootOrderItem[i].Type < OEM_SATA_PORT0 )
            continue;
        
        if( TempBootOrderItem[i].Catalog ){
            TempBootOrderItem[i].Option = 0xffff;
            TempBootOrderItem[i].BbsNumber = 0xffff;
            continue;
        }
        
        RemoveBootOptionItem(TempBootOrderItem, ItemCount, i);
        i--;
    }

    //1. Reset previous boot option number
    for(i=0; i< *ItemCount; i++){
        if( TempBootOrderItem[i].Type >OEM_USB_CDROM || TempBootOrderItem[i].Type < OEM_USB_KEY )
            continue;
        if( TempBootOrderItem[i].Catalog )
            continue;
        //2.Not remove and keep location, TempBootOrderItem[i].Offset is not be reset
        TempBootOrderItem[i].Option = 0xffff;
        TempBootOrderItem[i].BbsNumber = 0xffff;
    }

    //Reset pervious bootoption
    for(i=0; i< *ItemCount; i++)
    {
        if( TempBootOrderItem[i].Type < NETWORK_01 || TempBootOrderItem[i].Type > NETWORK_16)
            continue;
        
        if( TempBootOrderItem[i].Catalog ){
            TempBootOrderItem[i].Option = 0xffff;
            TempBootOrderItem[i].BbsNumber = 0xffff;
            continue;
        }
        
        RemoveBootOptionItem(TempBootOrderItem, ItemCount, i);
        i--;
    }
    
    //Remove boot option firstly
    for(i=0; i< *ItemCount; i++)
    {
        if( TempBootOrderItem[i].Type > PCIE_SLOT_31 || TempBootOrderItem[i].Type < PCIE_SLOT_00 )
            continue;

        if( TempBootOrderItem[i].Catalog ){
            TempBootOrderItem[i].Option = 0xffff;
            TempBootOrderItem[i].BbsNumber = 0xffff;
            TempBootOrderItem[i].Device = FALSE;        //reset
            continue;
        }
        
        RemoveBootOptionItem(TempBootOrderItem, ItemCount, i);
        i--;
    }

    //Reset pervious bootoption
    for(i=0; i< *ItemCount; i++)
    {
        if( TempBootOrderItem[i].Type < VMD_01 || TempBootOrderItem[i].Type > VMD_16)
            continue;
        
        if( TempBootOrderItem[i].Catalog ){
            TempBootOrderItem[i].Option = 0xffff;
            TempBootOrderItem[i].BbsNumber = 0xffff;
            continue;
        }
        
        RemoveBootOptionItem(TempBootOrderItem, ItemCount, i);
        i--;
    }

    //1. Reset previous boot option number
    for(i=0; i< *ItemCount; i++){
        if( TempBootOrderItem[i].Type != OTHERS )
            continue;
        if( TempBootOrderItem[i].Catalog )
            continue;
        //2.Not remove and keep location, TempBootOrderItem[i].Offset is not be reset
        TempBootOrderItem[i].Option = 0xffff;
        TempBootOrderItem[i].BbsNumber = 0xffff;
    }

    
    Size = sizeof(PORT_PRESENT_VAR);
    Status = pRS->GetVariable( sPortPresentVarName, \
                               &gLenovoGlobalVariableGuid, \
                               NULL, \
                               &Size ,\
                               &PortPresent
                               );
    if(!EFI_ERROR(Status)) {
        // Hidden didn't found sata device
        for (i = 0; i < *ItemCount ; i++) {
            
            if (TempBootOrderItem[i].Type <= OEM_SATA_PORT15 && TempBootOrderItem[i].Type >= OEM_SATA_PORT0)
            {
                if((TempBootOrderItem[i].Type - OEM_SATA_PORT0) < SETUP_MAX_HDD_NUMBER) {
                    
                    if(PortPresent.Present[TempBootOrderItem[i].Type - OEM_SATA_PORT0]) continue;
                    TempBootOrderItem[i].Catalog = 0;
                    RemoveBootOptionItem(TempBootOrderItem, ItemCount, i);
                    i--;
                }
            }
        }

    }
    Size = sizeof(PCIE_PORT_PRESENT_VAR);
    Status = pRS->GetVariable( sPciePortPresentVarName, \
                               &gLenovoGlobalVariableGuid, \
                               NULL, \
                               &Size ,\
                               &PciePortPresent
                               );
    if(!EFI_ERROR(Status)) {
        if(!PciePortPresent.AutoDetect) {
            for (i = 0; i < *ItemCount ; i++)
            {
                if ((TempBootOrderItem[i].Type >= PCIE_SLOT_00) && (TempBootOrderItem[i].Type <= PCIE_SLOT_31))
                {
                    if((TempBootOrderItem[i].Type - PCIE_SLOT_00) < MAX_PCIE_SOLT_NUMBER)
                    {
                        if(PciePortPresent.Port[TempBootOrderItem[i].Type - PCIE_SLOT_00].Present)
                            continue;
                        TempBootOrderItem[i].Catalog = 0;
                        RemoveBootOptionItem(TempBootOrderItem, ItemCount, i);
                        i--;
                    }
                }
            }
        }
    }
    
    if (*ItemCount != 0)
    {
        ItemSize = (*ItemCount)* sizeof(BOOT_ORDER_ITEM);
        CurrentBrdItem = EfiLibAllocatePool(ItemSize);
        MemCopy(CurrentBrdItem, TempBootOrderItem, ItemSize);
    }
    
    return CurrentBrdItem;
}
 
/**
     Procedure:   IsFirstInBootOrder
     Description: BootOptionA is in front of BootOptionB return TRUE
     
     @param   BOOT_ORDER_ITEM *BootOrderItem - oem boot order item
     @param   UINT16 BootOrderCount - oem boot order item count
     
     @retval  CurrentBrdItem - the address of boot order item
**/
BOOLEAN
IsFirstInBootOrder(
    UINT16 BootOptionA,
    UINT16 BootOptionB
)
{
    UINT16              *pBootOrder=NULL;
    UINTN               Size =0;
    UINT8               i;
    
    //Check BootOrder 
    pBootOrder = (UINT16 *)VarGetNvramName(L"BootOrder", &gEfiGlobalVariableGuid, NULL, &Size);
    
    for(i = 0; i < Size/sizeof(UINT16); i++)
    {
        if(pBootOrder[i] == BootOptionA) return TRUE;
        if(pBootOrder[i] == BootOptionB) return FALSE;
    }
    return TRUE;
}
 
/**
     Procedure:   HandleSATADevice
     Description: BootOptionA is in front of BootOptionB return TRUE
     
     @param  BOOT_ORDER_ITEM *TempItem, UINT16 *ItemCount, COLLECT_BOOT_INFO_PROTOCOL  *pCollectBootInfoProtocol
     
     @retval CurrentBrdItem - the address of boot order item
**/
BOOT_ORDER_ITEM* 
HandleSATADevice(BOOT_ORDER_ITEM *TempItem, UINT16 *ItemCount, COLLECT_BOOT_INFO_PROTOCOL  *pCollectBootInfoProtocol)
{
	EFI_STATUS          Status; 
	UINT8               i, j, k;
	UINT8               PrintPort = 0;
	UINT16              InterVolumeIndex = 0;
	UINT16              ItemSize;
	BOOT_ORDER_ITEM     TempBootOrderItem[MaxOemExBootOrderCount],*CurrentBrdItem = NULL;
	LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL,*TempNode = NULL, *pNext = NULL;
	UINT16              CurrentType = 0xff;
	UINT16              SwapOption = 0xffff;
	BOOLEAN             InFront = FALSE;
	UINT8               CheckIndex = 0, Number = 0;
	
	ItemSize = (*ItemCount) * sizeof(BOOT_ORDER_ITEM);
	MemCopy( TempBootOrderItem, TempItem, ItemSize);

    if(pCollectBootInfoProtocol == NULL)  return TempItem;
	
    //Reset pervious bootoption 
	for(i = 0; i< *ItemCount; i++)
	{
        if(TempBootOrderItem[i].Type > OEM_SATA_PORT15 || TempBootOrderItem[i].Type < OEM_SATA_PORT0 )
            continue;
        
        if( TempBootOrderItem[i].Catalog ){
            TempBootOrderItem[i].Option = 0xffff;
            TempBootOrderItem[i].BbsNumber = 0xffff;
            continue;
        }
        
        RemoveBootOptionItem(TempBootOrderItem, ItemCount, i);
        i--;
    }
	
	//Add related bootoption
	for(i = 0; i < *ItemCount; i++)
	{
		if(TempBootOrderItem[i].Type > OEM_SATA_PORT15 || TempBootOrderItem[i].Type < OEM_SATA_PORT0)
		    continue;
		
		if(!TempBootOrderItem[i].Catalog) continue;
		
		PrintPort = TempBootOrderItem[i].Type - OEM_SATA_PORT0;
		Status = pCollectBootInfoProtocol->GetBootInfoByType(LEM_Sata,PrintPort,&pNode);
		if(EFI_ERROR(Status)) continue;
		
		if(pNode->BootOptionNumber == 0xffff) continue;
		TempNode = pNode;
		while(1)
		{
		    AddBootOptionItem(TempBootOrderItem, ItemCount, i, TempNode->BbsIndex , TempNode->BootOptionNumber);
	        i++;
	        
	        TempNode = TempNode->Next;
	        if(TempNode == NULL) break;
		}
	}
	
	//Order them by "BootOrder"
	for(i = 0; i < *ItemCount; i++)
	{
	    Number = 0;
        if(TempBootOrderItem[i].Type > OEM_SATA_PORT15 || TempBootOrderItem[i].Type < OEM_SATA_PORT0) continue;
	    
        if(TempBootOrderItem[i].Catalog && TempBootOrderItem[i+1].Catalog) continue;
        
        if(TempBootOrderItem[i].Catalog) 
        {
            CurrentType = TempBootOrderItem[i].Type;
            continue;
        }
        
        if(TempBootOrderItem[i].Type == CurrentType && TempBootOrderItem[i].BbsNumber != 0xffff) continue;
        
	    if(TempBootOrderItem[i].Type == CurrentType && TempBootOrderItem[i].BbsNumber == 0xffff)
	    {
	        if(TempBootOrderItem[i+1].Type != CurrentType) 
	        {
	            CurrentType = 0xff;
	            continue;
	        }
	        else
	        {
	            //CheckIndex = i;
	            for(Number = 1; ;Number++)
	            {
	                if(TempBootOrderItem[i+Number].Type != CurrentType) break;
	            }
	        }
	    }
	    
	    if(Number < 1) continue;
	    //Bubble sort
	    for(j = 0; j < Number-1; j++)
	    {
	        for(k = 0; k < Number-1; k++ )
	        {
	            if(!IsFirstInBootOrder(TempBootOrderItem[i+k].Option,TempBootOrderItem[i+k+1].Option))
	            {
	                SwapOption = TempBootOrderItem[i+k].Option;
	                TempBootOrderItem[i+k].Option = TempBootOrderItem[i+k+1].Option;
	                TempBootOrderItem[i+k+1].Option = SwapOption;
	                SwapOption = 0xffff;
	            }
	        }
	    }
	}
	
    
#if SUPPORT_RAID_BY_PORT
{
	UINT8               j = 0,k = 0;
	UINT16				PrintedPort;
	UINTN               VariableSize;
	LEM_RAID_CONFIG_TAB RaidConfigTabVar;
	
	//1. GET RAID VALUE	
	VariableSize = sizeof (LEM_RAID_CONFIG_TAB);
	Status = pRS->GetVariable(RAID_CONFIG_TAB_VAR_NAME,
                    		  &gLenovoRaidCongigTableGuid,
                    		  NULL,
                    		  &VariableSize,
                    		  &RaidConfigTabVar);

	if(!EFI_ERROR(Status))
	{
		for(i=0; i< *ItemCount; i++)
		{
			if( TempBootOrderItem[i].Type > OEM_SATA_PORT15 || TempBootOrderItem[i].Type < OEM_SATA_PORT0)
				continue;
			
			if(!TempBootOrderItem[i].Catalog) continue;
			
			PrintedPort = TempBootOrderItem[i].Type - OEM_SATA_PORT0;
			
	    	for( k = 0 ;k<sizeof(LEM_RAID_CONFIG_TAB)/sizeof(LEM_RAID_CONFIG_STRUC) ;k++ )
	    	{
	    		if (RaidConfigTabVar.Port[k].PrintedPort == PrintedPort )
	    		{
	    		    if(RaidConfigTabVar.Port[k].BootOptionNumber == 0xffff) continue;
	    		    if(RaidConfigTabVar.Port[k].Visible == 0) continue;
	    		    
	    		    Status = pCollectBootInfoProtocol->GetBootInfoHeadByBootOption(RaidConfigTabVar.Port[k].BootOptionNumber, &pNode);
	    		    if(!EFI_ERROR(Status))
	    		    {
	    		        RaidConfigTabVar.Port[k].Visible = 0;
	    		        
	    		        TempNode = pNode;
	    		        while(1)
	    		        {
	    		            if(TempNode->BootOptionNumber == RaidConfigTabVar.Port[k].BootOptionNumber) break;
	    		            
	    		            TempNode = TempNode->Next;
	    		            if(TempNode == NULL) break;
	    		        }
	    		        
	                    if(!BootOptionInOemBootOrderVar(TempBootOrderItem, ItemCount, TempNode->BootOptionNumber))
	                    {
	                        Status = AddBootOptionItem(TempBootOrderItem, ItemCount, i, TempNode->BbsIndex , TempNode->BootOptionNumber);
//	                        STrace("  AddBootOptionItem %r \n", Status);
	                        i++;
	                    }
	    		    }
	            }
	    	}
		}
	}
}
#else	
	for(i=0; i< *ItemCount; i++)
	{
		if( TempBootOrderItem[i].Type > OEM_SATA_PORT15 || TempBootOrderItem[i].Type < OEM_SATA_PORT0)
			continue;
        
		if(!TempBootOrderItem[i].Catalog) continue;
		
		PrintPort = TempBootOrderItem[i].Type - OEM_SATA_PORT0;
        Status = pCollectBootInfoProtocol->GetBootInfoByType(LEM_Sata, PrintPort, &pNode);
        if(pNode->BootOptionNumber != 0xffff) continue;
        //Empty ODD
        if((pNode->BootOptionAttribute).LEM_CDROM) continue;
		
		Status = pCollectBootInfoProtocol->GetBootInfoByType(LEM_Intervolume,InterVolumeIndex,&pNode);
		if(EFI_ERROR(Status)) break;
		
		InterVolumeIndex++;
		
		if(pNode->BootOptionNumber == 0xffff) continue;
		TempNode = pNode;
        while(1){
            if(!BootOptionInOemBootOrderVar(TempBootOrderItem, ItemCount, TempNode->BootOptionNumber)){
                AddBootOptionItem(TempBootOrderItem, ItemCount, i, TempNode->BbsIndex , TempNode->BootOptionNumber);
                i++;
            }
            
            TempNode = TempNode->Next;
            if(TempNode == NULL) break;
        }
	}
#endif
	
    if (*ItemCount != 0)
    {
        ItemSize = (*ItemCount)* sizeof(BOOT_ORDER_ITEM);
        CurrentBrdItem = EfiLibAllocatePool(ItemSize);
        MemCopy(CurrentBrdItem, TempBootOrderItem, ItemSize);
    }
	
	return CurrentBrdItem;
}
 
/**
     Procedure:   HandleUSBDevice
     Description:  
     
     @param  
     
     @retval CurrentBrdItem - the address of boot order item
**/
BOOT_ORDER_ITEM* 
HandleUSBDevice(BOOT_ORDER_ITEM *TempItem, UINT16 *ItemCount, COLLECT_BOOT_INFO_PROTOCOL *pCollectBootInfoProtocol)
{
	EFI_STATUS          Status; 
	UINT8               i,j,Index =0 ,MaxOffset = 0;
	UINT16              ItemSize,TempType;
	BOOT_ORDER_ITEM     TempBootOrderItem[MaxOemExBootOrderCount],*CurrentBrdItem = NULL;
	LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL;
	UINT16 PassType = 0xff;
	
	ItemSize = (*ItemCount) * sizeof(BOOT_ORDER_ITEM);
	MemCopy( TempBootOrderItem, TempItem, ItemSize);

    if(pCollectBootInfoProtocol == NULL)
        return TempItem;

	//1. Reset previous boot option number
	for(i=0; i< *ItemCount; i++){
		if( TempBootOrderItem[i].Type >OEM_USB_CDROM || TempBootOrderItem[i].Type < OEM_USB_KEY )
			continue;
		if( TempBootOrderItem[i].Catalog )
		    continue;
   //2.Not remove and keep location, TempBootOrderItem[i].Offset is not be reset
		TempBootOrderItem[i].Option = 0xffff;
		TempBootOrderItem[i].BbsNumber = 0xffff;
	}

	//3.Search previous boot option and place to previous location 
	for(i=0; i< *ItemCount; i++)
	{
		if(TempBootOrderItem[i].Type > OEM_USB_CDROM|| TempBootOrderItem[i].Type < OEM_USB_KEY )
			continue;
		if(TempBootOrderItem[i].Catalog)
			continue;
		
		Index = TempBootOrderItem[i].Offset -1; 
		
		PassType = 0xff;
		
		if(TempBootOrderItem[i].Type == OEM_USB_KEY)
            PassType = LEM_USBKey;
		
		if(TempBootOrderItem[i].Type == OEM_USB_FLOPPY)
            PassType = LEM_USBFloppy;
		
		if(TempBootOrderItem[i].Type == OEM_USB_HDD)
		    PassType = LEM_USBHarddisk;
		
        if(TempBootOrderItem[i].Type == OEM_USB_CDROM)
            PassType = LEM_USBCdrom;
        
		Status = pCollectBootInfoProtocol->GetBootInfoByType(PassType, Index, &pNode); 
		if(EFI_ERROR(Status))
		{
			RemoveBootOptionItem(TempBootOrderItem, ItemCount, i);
			i--;
			continue;
		}else{

			TempBootOrderItem[i].Option = pNode->BootOptionNumber;
			TempBootOrderItem[i].BbsNumber = pNode->BbsIndex;			
		}
	}	
	
	//4.Add New Boot Option
	for(i=0; i< *ItemCount; i++)
	{
		if(TempBootOrderItem[i].Type > OEM_USB_CDROM|| TempBootOrderItem[i].Type < OEM_USB_KEY  )
			continue;		
		
        PassType = 0xff;
        
        if(TempBootOrderItem[i].Type == OEM_USB_KEY)
            PassType = LEM_USBKey;
        
        if(TempBootOrderItem[i].Type == OEM_USB_FLOPPY)
            PassType = LEM_USBFloppy;
        
        if(TempBootOrderItem[i].Type == OEM_USB_HDD)
            PassType = LEM_USBHarddisk;
        
        if(TempBootOrderItem[i].Type == OEM_USB_CDROM)
            PassType = LEM_USBCdrom;
		
		if(TempBootOrderItem[i].Catalog )
		{
			TempType = TempBootOrderItem[i].Type;
			MaxOffset = 0;
		}	
	
		if(TempBootOrderItem[i].Type == TempType)
		{
			if(MaxOffset < TempBootOrderItem[i].Offset)
				MaxOffset = TempBootOrderItem[i].Offset;
		}
		
		if((TempBootOrderItem[i+1].Type != TempType) || (i+1 == *ItemCount) )
		{
			MaxOffset++;
			for(j=MaxOffset;;j++)
			{
				Index = j-1;
				Status = pCollectBootInfoProtocol->GetBootInfoByType(PassType, Index, &pNode); 
				if(EFI_ERROR(Status)) break;
				
				AddBootOptionItem(TempBootOrderItem, ItemCount, i, pNode->BbsIndex , pNode->BootOptionNumber);

				TempBootOrderItem[i+1].Offset = j;
				i++;
			}
		}
	}	 
	
    if (*ItemCount != 0)
    {
        ItemSize = (*ItemCount)* sizeof(BOOT_ORDER_ITEM);
        CurrentBrdItem = EfiLibAllocatePool(ItemSize);
        MemCopy(CurrentBrdItem, TempBootOrderItem, ItemSize);
    }
	
	return CurrentBrdItem;
}
 
/**
     Procedure:   HandleNETWORKDevice
     Description:  
     
     @param  
     
     @retval CurrentBrdItem - the address of boot order item
**/
BOOT_ORDER_ITEM* 
HandleNETWORKDevice(BOOT_ORDER_ITEM *TempItem, UINT16 *ItemCount, COLLECT_BOOT_INFO_PROTOCOL  *pCollectBootInfoProtocol)
{
	EFI_STATUS          Status; 
	UINT8               i;
	UINT16              ItemSize;
	UINT16              Index = 0;
	BOOLEAN             BootValueIsChanged = FALSE;
	BOOT_ORDER_ITEM     TempBootOrderItem[MaxOemExBootOrderCount],*CurrentBrdItem = NULL;
	LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL,*TempNode = NULL;
		
	ItemSize = (*ItemCount) * sizeof(BOOT_ORDER_ITEM);
	MemCopy( TempBootOrderItem, TempItem, ItemSize);
	
	
	LEM_DEBUG (( DEBUG_VERBOSE, "[Lenovo Boot Sequence] HandleNETWORKDevice entry \n "));
	
    if(pCollectBootInfoProtocol == NULL)
        return TempItem;
	 
    //Reset pervious bootoption
	for(i=0; i< *ItemCount; i++)
	{
		if( TempBootOrderItem[i].Type < NETWORK_01 || TempBootOrderItem[i].Type > NETWORK_16)
			continue;
		
		if( TempBootOrderItem[i].Catalog ){
            TempBootOrderItem[i].Option = 0xffff;
            TempBootOrderItem[i].BbsNumber = 0xffff;
            continue;
        }
		
		RemoveBootOptionItem(TempBootOrderItem, ItemCount, i);
        i--;
	}
	
	//Add LEM_Network
	for(i=0; i< *ItemCount; i++){
        if( TempBootOrderItem[i].Type > NETWORK_16 || TempBootOrderItem[i].Type < NETWORK_01)
            continue;
        
        if(!TempBootOrderItem[i].Catalog) continue;
        
        Index = TempBootOrderItem[i].Type - NETWORK_01;
        Status = pCollectBootInfoProtocol->GetBootInfoByType(LEM_Network, Index, &pNode);
        LEM_DEBUG (( DEBUG_VERBOSE, "  GetBootInfoByType LEM_Network %x %r \n ",Index, Status));
        if(EFI_ERROR(Status)) continue;
        
        if(pNode->BootOptionNumber == 0xffff) continue;
        TempNode = pNode;
        while(1){
            AddBootOptionItem(TempBootOrderItem, ItemCount, i, TempNode->BbsIndex , TempNode->BootOptionNumber);
            i++;
            
            TempNode = TempNode->Next;
            if(TempNode == NULL) break;
        }
    }
    
    if (*ItemCount != 0)
    {
        ItemSize = (*ItemCount)* sizeof(BOOT_ORDER_ITEM);
        CurrentBrdItem = EfiLibAllocatePool(ItemSize);
        MemCopy(CurrentBrdItem, TempBootOrderItem, ItemSize);
    }
	
	return CurrentBrdItem;
}

/**
     Procedure:   HandlePCIEDevice
     Description:  
     
     @param  
     
     @retval CurrentBrdItem - the address of boot order item
**/
BOOT_ORDER_ITEM* 
HandlePCIEDevice(BOOT_ORDER_ITEM *TempItem, UINT16 *ItemCount, COLLECT_BOOT_INFO_PROTOCOL  *pCollectBootInfoProtocol)
{
	EFI_STATUS          Status; 
	UINT8               i,j,k;
	UINT16              ItemSize;
	BOOLEAN             BootValueIsChanged = FALSE;
	BOOT_ORDER_ITEM     TempBootOrderItem[MaxOemExBootOrderCount],*CurrentBrdItem = NULL;
	LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL,*TempNode = NULL;
	UINT8               BootOrderItemType = TYPE_BOOT_ORDER_INVALID_ITEM;
	UINT16              Type = 0,MaxIndex = 0;
	
	ItemSize = (*ItemCount) * sizeof(BOOT_ORDER_ITEM);
	MemCopy( TempBootOrderItem, TempItem, ItemSize);

    if(pCollectBootInfoProtocol == NULL)
        return TempItem;
	 
    //Remove boot option firstly
	for(i=0; i< *ItemCount; i++)
	{
		if( TempBootOrderItem[i].Type > PCIE_SLOT_31 || TempBootOrderItem[i].Type < PCIE_SLOT_00 )
			continue;

		if( TempBootOrderItem[i].Catalog ){
			TempBootOrderItem[i].Option = 0xffff;
			TempBootOrderItem[i].BbsNumber = 0xffff;
			TempBootOrderItem[i].Device = FALSE;        //reset
			continue;
		}
		
		RemoveBootOptionItem(TempBootOrderItem, ItemCount, i);
		i--;
	}
	
	for(i=0; i< *ItemCount; i++)
    {
        if( TempBootOrderItem[i].Type > PCIE_SLOT_31 || TempBootOrderItem[i].Type < PCIE_SLOT_00 )
            continue;
        
        if(!TempBootOrderItem[i].Catalog) continue;
        
        Type = TempBootOrderItem[i].Type - PCIE_SLOT_00 + LEM_PCIESlot0;
        Status = pCollectBootInfoProtocol->GetMaxIndexNumByType(Type, &MaxIndex);
        LEM_DEBUG (( DEBUG_VERBOSE, "[Lenovo Boot Sequence] HandlePCIEDevice Type = %x, MaxIndex = %x \n ",TempBootOrderItem[i].Type,MaxIndex));
        
        if(!EFI_ERROR(Status) && MaxIndex == 1){
            for(j=0; j< *ItemCount; j++){
                if(TempBootOrderItem[j].Type != TempBootOrderItem[i].Type) continue;
                TempBootOrderItem[j].Device = TRUE;
            }
        }
    }
    
	for(i=0; i< *ItemCount; i++)
	{
		if( TempBootOrderItem[i].Type > PCIE_SLOT_31 || TempBootOrderItem[i].Type < PCIE_SLOT_00 )
		    continue;
		
		if(!TempBootOrderItem[i].Catalog) continue;
		BootOrderItemType = GetBootOrderCatalogItemType(TempBootOrderItem, ItemCount, i);
		
		for(j=0,k=1;;j++)
		{
			Status = pCollectBootInfoProtocol->GetBootInfoByType((TempBootOrderItem[i].Type-PCIE_SLOT_00 + LEM_PCIESlot0),j,&pNode);
		    if(EFI_ERROR(Status) || (pNode->BootOptionNumber == 0xffff)) break;
		    
		    if(BootOrderItemType == TYPE_GROUP_ITEM){
		        AddBootOptionItem(TempBootOrderItem, ItemCount, i, pNode->BbsIndex , pNode->BootOptionNumber);
                TempBootOrderItem[i+1].Offset = k++;
                i++;
		    }
		    
		    if(BootOrderItemType == TYPE_DEVICE_ITEM){
		        TempNode = pNode;
		        while(1){
		            AddBootOptionItem(TempBootOrderItem, ItemCount, i, TempNode->BbsIndex , TempNode->BootOptionNumber);
		            i++;
		            
		            TempNode = TempNode->Next;
		            if(TempNode == NULL) break;
		        }
		    }
		}
	}
	
    if (*ItemCount != 0)
    {
        ItemSize = (*ItemCount)* sizeof(BOOT_ORDER_ITEM);
        CurrentBrdItem = EfiLibAllocatePool(ItemSize);
        MemCopy(CurrentBrdItem, TempBootOrderItem, ItemSize);
    }
	
	return CurrentBrdItem;
}
 
/**
     Procedure:   HandleVMDDevice
     Description:  
     
     @param  
     
     @retval CurrentBrdItem - the address of boot order item
**/
BOOT_ORDER_ITEM* 
HandleVMDDevice(BOOT_ORDER_ITEM *TempItem, UINT16 *ItemCount, COLLECT_BOOT_INFO_PROTOCOL  *pCollectBootInfoProtocol)
{
    EFI_STATUS          Status; 
    UINT8               i;
    UINT16              ItemSize;
    UINT16              Index = 0;
    BOOLEAN             BootValueIsChanged = FALSE;
    BOOT_ORDER_ITEM     TempBootOrderItem[MaxOemExBootOrderCount],*CurrentBrdItem = NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL,*TempNode = NULL;
        
    ItemSize = (*ItemCount) * sizeof(BOOT_ORDER_ITEM);
    MemCopy( TempBootOrderItem, TempItem, ItemSize);

    if(pCollectBootInfoProtocol == NULL)
        return TempItem;
     
    //Reset pervious bootoption
    for(i=0; i< *ItemCount; i++)
    {
        if( TempBootOrderItem[i].Type < VMD_01 || TempBootOrderItem[i].Type > VMD_16)
            continue;
        
        if( TempBootOrderItem[i].Catalog ){
            TempBootOrderItem[i].Option = 0xffff;
            TempBootOrderItem[i].BbsNumber = 0xffff;
            continue;
        }
        
        RemoveBootOptionItem(TempBootOrderItem, ItemCount, i);
        i--;
    }
    
    //Add LEM_Network
    for(i=0; i< *ItemCount; i++){
        if( TempBootOrderItem[i].Type > VMD_16 || TempBootOrderItem[i].Type < VMD_01)
            continue;
        
        if(!TempBootOrderItem[i].Catalog) continue;
        
        Index = TempBootOrderItem[i].Type - VMD_01;
        Status = pCollectBootInfoProtocol->GetBootInfoByType(LEM_VMD, Index, &pNode);
        if(EFI_ERROR(Status)) continue;
        
        if(pNode->BootOptionNumber == 0xffff) continue;
        TempNode = pNode;
        while(1){
            AddBootOptionItem(TempBootOrderItem, ItemCount, i, TempNode->BbsIndex , TempNode->BootOptionNumber);
            i++;
            
            TempNode = TempNode->Next;
            if(TempNode == NULL) break;
        }
    }
    
    if (*ItemCount != 0)
    {
        ItemSize = (*ItemCount)* sizeof(BOOT_ORDER_ITEM);
        CurrentBrdItem = EfiLibAllocatePool(ItemSize);
        MemCopy(CurrentBrdItem, TempBootOrderItem, ItemSize);
    }
    
    return CurrentBrdItem;
}
 
/**
     Procedure:   HandleOthersDevice
     Description:  
     
     @param  
     
     @retval CurrentBrdItem - the address of boot order item
**/
BOOT_ORDER_ITEM* 
HandleOthersDevice(BOOT_ORDER_ITEM *TempItem, UINT16 *ItemCount, COLLECT_BOOT_INFO_PROTOCOL *pCollectBootInfoProtocol)
{
    EFI_STATUS          Status; 
    UINT8               i,j,Index =0 ,MaxOffset = 0;
    UINT16              ItemSize,TempType;
    BOOT_ORDER_ITEM     TempBootOrderItem[MaxOemExBootOrderCount],*CurrentBrdItem = NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL;
    
    ItemSize = (*ItemCount) * sizeof(BOOT_ORDER_ITEM);
    MemCopy( TempBootOrderItem, TempItem, ItemSize);

    if(pCollectBootInfoProtocol == NULL)
        return TempItem;

    //1. Reset previous boot option number
    for(i=0; i< *ItemCount; i++){
        if( TempBootOrderItem[i].Type != OTHERS )
            continue;
        if( TempBootOrderItem[i].Catalog )
            continue;
   //2.Not remove and keep location, TempBootOrderItem[i].Offset is not be reset
        TempBootOrderItem[i].Option = 0xffff;
        TempBootOrderItem[i].BbsNumber = 0xffff;
    }

    //3.Search previous boot option and place to previous location 
    for(i=0; i< *ItemCount; i++)
    {
        if(TempBootOrderItem[i].Type != OTHERS)
            continue;
        if(TempBootOrderItem[i].Catalog)
            continue;
        Index = TempBootOrderItem[i].Offset -1; 
        Status = pCollectBootInfoProtocol->GetBootInfoByType(LEM_Others, Index, &pNode); 
        if(EFI_ERROR(Status))
        {
            RemoveBootOptionItem(TempBootOrderItem, ItemCount, i);
            i--;
            continue;
        }else{

            TempBootOrderItem[i].Option = pNode->BootOptionNumber;
            TempBootOrderItem[i].BbsNumber = pNode->BbsIndex;           
        }
    }   
    
    //4.Add New Boot Option
    for(i=0; i< *ItemCount; i++)
    {
        if(TempBootOrderItem[i].Type != OTHERS)
            continue;
        
        if(TempBootOrderItem[i].Catalog )
        {
            TempType = TempBootOrderItem[i].Type;
            MaxOffset = 0;
        }   
    
        if(TempBootOrderItem[i].Type == TempType)
        {
            if(MaxOffset < TempBootOrderItem[i].Offset)
                MaxOffset = TempBootOrderItem[i].Offset;
        }
        
        if((TempBootOrderItem[i+1].Type != TempType) || (i+1 == *ItemCount) )
        {
            MaxOffset++;
            for(j=MaxOffset;;j++)
            {
                Index = j-1;
                Status = pCollectBootInfoProtocol->GetBootInfoByType(LEM_Others, Index, &pNode);
                if(EFI_ERROR(Status)) break;
                
                AddBootOptionItem(TempBootOrderItem, ItemCount, i, pNode->BbsIndex , pNode->BootOptionNumber);

                TempBootOrderItem[i+1].Offset = j;
                i++;
            }
        }
    }    
    
    if (*ItemCount != 0)
    {
        ItemSize = (*ItemCount)* sizeof(BOOT_ORDER_ITEM);
        CurrentBrdItem = EfiLibAllocatePool(ItemSize);
        MemCopy(CurrentBrdItem, TempBootOrderItem, ItemSize);
    }
    
    return CurrentBrdItem;
}

/**
     Procedure:   InitOemExBootOrder
     Description:  This function init and create the OEM boot sequence.
     
     @param  BOOT_ORDER_ITEM *BootOrderItem - BootOrderItem 
             UINT16 *BootOrderItemSize - the size of DefaultBootOrderItem
             BOOLEAN *ChangeFlag - change flag, default value is FALSE
     
     @retval CurrentBrdItem - the address of boot order item
**/
BOOT_ORDER_ITEM* 
CreatExBootOrder(BOOT_ORDER_ITEM *BootOrderItem, UINT16 *BootOrderItemSize)
{
	EFI_STATUS          Status = EFI_UNSUPPORTED;
	UINT16              ExBootCount = 0;                                      
	COLLECT_BOOT_INFO_PROTOCOL     *gCollectBootInfoProtocol =NULL;

    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
    if(EFI_ERROR(Status)) return BootOrderItem;
	
	ExBootCount = *BootOrderItemSize/sizeof(BOOT_ORDER_ITEM);

	BootOrderItem = DeleteUnnecessaryItem(BootOrderItem,&ExBootCount);
	
	//Handle SATA Device
	BootOrderItem = HandleSATADevice(BootOrderItem, &ExBootCount, gCollectBootInfoProtocol);
	
	//Handle USB Device
	BootOrderItem = HandleUSBDevice(BootOrderItem, &ExBootCount, gCollectBootInfoProtocol);
	
	//Handle NETWORK Device
	BootOrderItem = HandleNETWORKDevice(BootOrderItem, &ExBootCount, gCollectBootInfoProtocol);
	
	//Handle PCIE Device
	BootOrderItem = HandlePCIEDevice(BootOrderItem, &ExBootCount, gCollectBootInfoProtocol);

	//Handle VMD Device
    BootOrderItem = HandleVMDDevice(BootOrderItem, &ExBootCount, gCollectBootInfoProtocol);
    
    //Handle Others
    BootOrderItem = HandleOthersDevice(BootOrderItem, &ExBootCount, gCollectBootInfoProtocol);
    
	//HiddenNetworkItem(BootOrderItem,&ExBootCount);
	
	*BootOrderItemSize = ExBootCount * sizeof(BOOT_ORDER_ITEM);
	
	return BootOrderItem;
}
 
/**
     Procedure:   CreateExDefaultOemExBootOrder
     Description: This function will create the DEFAULT BOOT ORDER variable  
     
     @param CHAR16           *VarName - Default Boot Order variable name
            BOOT_ORDER_ITEM  *DefaultBootOrderItem
            UINT16           DefaultBootOrderSize
     
     @retval EFI_STATUS
**/
EFI_STATUS CreateExDefaultOemExBootOrder(
    CHAR16           *VarName, 
    BOOT_ORDER_ITEM  *DefaultBootOrderItem, 
    UINT16           DefaultBootOrderSize
)
{
	EFI_STATUS          Status = EFI_UNSUPPORTED;
    UINT16              TempBrdSize=0;
    UINT16              TempSize = 0;
    UINTN               DefaultBrdSize=0;
    BOOT_ORDER_ITEM     *TempBrdItem = NULL, *SaveBrdItem = NULL;

    TempBrdItem = DefaultBootOrderItem;
    TempBrdSize = DefaultBootOrderSize;
     
    SaveBrdItem = CreatExBootOrder(TempBrdItem, &TempBrdSize);
    
    Status = VarSetNvramName(VarName,
            				 &gExBootManagerGuid,
            				 EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
            				 SaveBrdItem,
            				 TempBrdSize);
    return Status;
}

/**
     Procedure:   CreateExOemExBootOrder
     Description: This function will create the DEFAULT BOOT ORDER variable  
     
     @param CHAR16           *VarName - Default Boot Order variable name
            BOOT_ORDER_ITEM  *DefaultBootOrderItem
            UINT16           DefaultBootOrderSize
     
     @retval EFI_STATUS
**/
EFI_STATUS CreateExOemExBootOrder(
    CHAR16           *VarName, 
    BOOT_ORDER_ITEM  *DefaultBootOrderItem, 
    UINT16           DefaultBootOrderSize
)
{
	EFI_STATUS          Status = EFI_UNSUPPORTED;
	UINT16           	ExBootOrderItemSize=0,TempBrdSize =0;
    UINTN               TempExBootOrderSize=0 ,SaveBrdItemSize =0;
    BOOT_ORDER_ITEM     *ExBootOrderItem = NULL, *TempBrdItem = NULL, *SaveBrdItem = NULL;
    
	ExBootOrderItem = VarGetNvramName( VarName, &gExBootManagerGuid, NULL, &TempExBootOrderSize);

	if(TempExBootOrderSize == 0){
		ExBootOrderItem = DefaultBootOrderItem;
        ExBootOrderItemSize = DefaultBootOrderSize;			
	}else{
		ExBootOrderItemSize = (UINT16)TempExBootOrderSize;
	}

    TempBrdItem = ExBootOrderItem;
    TempBrdSize = ExBootOrderItemSize;
     
    SaveBrdItem = CreatExBootOrder(TempBrdItem, &TempBrdSize);
    
    /*
    if(LEMIsCsmOff())
    	SetBootOptionWIN8First(SaveBrdItem, TempBrdSize);
    */
    SaveBrdItemSize = (UINTN)TempBrdSize;
    Status = VarSetNvramName(VarName,
            				 &gExBootManagerGuid,
            				 EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
            				 SaveBrdItem,
            				 SaveBrdItemSize);
    return Status;
}
 
/**
     Procedure:   CreatLEMExBootOrderInitHook
     Description: 
     
     @param 
     
     @retval  
**/
VOID CreatLEMExBootOrderInitHook(void)
{	
    EFI_STATUS                          Status = EFI_SUCCESS;
	UINTN                               BootOrderNumber=0;
	CHAR16                              ExVarName[50],ExDefVarName[50];
	UINT16           		 			ExBootOrderItemSize=0, ExDefaultBootOrderSize=0;
	BOOT_ORDER_ITEM                     *ExBootOrderItem = NULL;
	BOOT_ORDER_ITEM                     *ExDefaultBootOrderItem = NULL;
	BOOT_ORDER_ITEM                     *SavedExBootItem = NULL;
	
	
	LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] CreatLEMExBootOrderInitHook entry \n"));
	
	//!!! This is very important
	BootGetBootOptions();
	
	ReorderUsbDeviceBy_gBootData();
	
	for(BootOrderNumber=0 ;BootOrderNumber < OEM_EX_BOOT_ORDER_NUMBER ;BootOrderNumber++)
	{		
		//1.Init firstly
		ExDefaultBootOrderSize = 0;
		
		//2.Allocation Var Name 
		switch (BootOrderNumber)
		{
			case EX_PRIMARY_BOOTORDER:
				EfiStrCpy (ExVarName, ExPrimaryBootOrderVarName);
				EfiStrCpy (ExDefVarName, ExDefaultPrimayBootSeqVarName);
				ExDefaultBootOrderItem = gDefaultPrimaryBootSequenceItem;
				ExDefaultBootOrderSize = gDefaultPrimaryBootSeqItemSize;
				break;
			case EX_ERROR_BOOTORDER:
				EfiStrCpy (ExVarName, ExErrorBootOrderVarName);
				EfiStrCpy (ExDefVarName, ExDefaultErrorBootSeqVarName);
				ExDefaultBootOrderItem = gDefaultErrorBootSequenceItem;
				ExDefaultBootOrderSize = gDefaultErrorBootSeqItemSize;
				break;				
			case EX_AUTO_BOOTORDER:
				EfiStrCpy (ExVarName, ExAutoMaticBootOrderVarName);
				EfiStrCpy (ExDefVarName, ExDefaultAutoMaticBootSeqVarName);
				ExDefaultBootOrderItem = gDefaultAutomaticBootSequenceItem;
				ExDefaultBootOrderSize = gDefaultAutomaticBootSeqItemSize;
				break;				
			case EX_MANUFACTURE_BOOTORDER:
				EfiStrCpy (ExVarName, ExManufactureBootOrderVarName);
				EfiStrCpy (ExDefVarName, ExDefaultManufactureBootSeqVarName);
				ExDefaultBootOrderItem = gDefaultManufactureBootSequenceItem;
				ExDefaultBootOrderSize = gDefaultManufactureBootSeqItemSize;
				break;
		}
		//3.Creat Default Bootorder
		CreateExDefaultOemExBootOrder(ExDefVarName, ExDefaultBootOrderItem, ExDefaultBootOrderSize);	
	
		//4.Creat Ex Bootorder 
		CreateExOemExBootOrder(ExVarName,ExDefaultBootOrderItem,ExDefaultBootOrderSize);
		
		
		//5.CSM OFF Setting
		//Mark it
		//SetWin8Flag();	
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
