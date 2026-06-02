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
//**********************************************************************************
// $Header:\LenovoPkg\Universal\OemExBootOrder\ResetBootOrderLast.c   2016/02/16 11:14:00  IvanHu $
//
// $Revision: 1 $
//
// $Date:2016/02/16 11:14:00  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\OemExBootOrder\ResetBootOrderLast.c $
//
// 2. 2016/04/27 14:40:00  IvanHu
//    Bug fix: Boot mode issue 
//    Tip: if set one boot option active ~(LOAD_OPTION_ACTIVE) in gBootData,need 
//         reset BootOrder for setting this boot option in the end of new BootOrder.
//
// 1. 2016/02/16 11:14:00  IvanHu
//
//**********************************************************************
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: ResetBootOrderLast.c
//
// Description: C file for code to do something before boot
//		
//<AMI_FHDR_END>
//**********************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include "EFI.h"
#include "token.h"
#include <Setup.h>
#include <GenericVar.h>
#include "minisetup.h"
#include "OemExBootOrder.h"
#include <Protocol\CollectBootInfoProtocol.h>
#include <CollectBootInfo.h>
#include <Protocol\LEMPostFlagProtocol.h>


//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------
extern BOOLEAN  LEMIsCsmOff();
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
     Procedure:   DisableLegacyBootOption
     Description:  
     
     @param  
     
     @retval  
**/
void DisableLegacyBootOption(UINT16 BbsNumber )
{
    EFI_STATUS	     Status = EFI_SUCCESS;
    UINT16           MAX_BBS_ENTRIES_NO = 256;
    UINT8            i;
    BBS_TABLE        *BbsTable = NULL;
    EFI_LEGACY_BIOS_PROTOCOL *gLegacyBios = NULL;
    HDD_INFO			     *HDDInfo = NULL;
    UINT16 			         HDDCount = 0, BBSCount = 0;

    Status = gBS->LocateProtocol( &gEfiLegacyBiosProtocolGuid, NULL, &gLegacyBios );
    if  ( !EFI_ERROR( Status )) 
    Status = gLegacyBios->GetBbsInfo(
   									gLegacyBios,
   									&HDDCount,
   									&HDDInfo,
   									&BBSCount,
   									&BbsTable
   									);
   
    if(EFI_ERROR(Status)) return ;
    
    for (i = 0; i < MAX_BBS_ENTRIES_NO; i++, BbsTable++) {
       if (BbsTable->BootPriority == BBS_DO_NOT_BOOT_FROM) continue;     
       if(i == BbsNumber){
    	   BbsTable->BootPriority = BBS_DO_NOT_BOOT_FROM;
            break;
       }
   }    	
}
 
/**
     Procedure:   DeacticveBootOrder
     Description:  
     
     @param  
     
     @retval  
**/
VOID DeacticveBootOrder(BOOT_ORDER_ITEM *BrdItem, UINTN BrdItemSize)
{	
	EFI_STATUS                  Status = EFI_SUCCESS;
    UINT8                       i,j;
    COLLECT_BOOT_INFO_PROTOCOL  *gCollectBootInfoProtocol =NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL;
    		
    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
    if(EFI_ERROR(Status)) return;

    
    //set the disable item to deactive
    for(i=0 ; i<BrdItemSize/sizeof(BOOT_ORDER_ITEM) ; i++ )
    {
        if(BrdItem[i].Option == 0xFFFF) continue;
        
        if(BrdItem[i].Enable == TRUE) continue;

        Status = gCollectBootInfoProtocol->GetBootInfoByBootOption(BrdItem[i].Option,&pNode); 
        if(EFI_ERROR(Status)) continue;               
        
        while(1)
        {
        	for(j = 0; j < gBootOptionCount; j++ )
        	{
        		if(pNode->BootOptionNumber != gBootData[j].Option) continue;
        
        		//if(pNode->BbsIndex != 0xffff ||  pNode->BbsIndex != 0x0){
        			gBootData[j].Active &= ~(LOAD_OPTION_ACTIVE);
        		//}
        		//else{
        		//	DisableLegacyBootOption(pNode->BbsIndex);
        		//}
        	}
            if(pNode->Next == NULL)
            	break;
            pNode = pNode->Next;                
        }
    }
}
 
/**
     Procedure:   ResetBootOrderAsLegacyFirst
     Description: This function will set the boot order as legacy first. 
     
     @param  IN BOOT_ORDER_ITEM *BrdItem, 
     @param  IN UINTN BrdItemSize
     
     @retval  
**/
VOID
ResetBootOrderAsLegacyFirst(BOOT_ORDER_ITEM *BrdItem, UINTN BrdItemSize, UINT16 *BootOrder, UINTN OrderSize)
{
	EFI_STATUS                  Status = EFI_SUCCESS;
	UINT16                      i,j,k;
	UINT16                      Index = 0;
	UINT16                      TempOption;
	COLLECT_BOOT_INFO_PROTOCOL  *gCollectBootInfoProtocol =NULL;
	LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL;
	
    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
    if(EFI_ERROR(Status)) return;

	for(i = 0; i < BrdItemSize/sizeof(BOOT_ORDER_ITEM) ; i++ )
	{
		if (BrdItem[i].Option == 0xFFFF)
			continue;
		if(BrdItem[i].Enable != TRUE) 
			continue;
		
		//Status = gCollectBootInfoProtocol->GetBootInfoByBootOption(BrdItem[i].Option,&pNode);
		if(BrdItem[i].Group)
		{
		    Status = gCollectBootInfoProtocol->GetBootInfoHeadByBootOption(BrdItem[i].Option,&pNode);
		    if(EFI_ERROR(Status)) continue;
		
		    while(1)
		    {	
		        for(k = 0; k < gBootOptionCount; k++ )
		        {
		            if (gBootData[k].Option != pNode->BootOptionNumber ) continue;
	            
		            gBootData[k].Active |= (LOAD_OPTION_ACTIVE);
		            break;
		        }
		        
		        for(j = 0; j < OrderSize/sizeof(UINT16); j++)
		        {				
		            if(pNode->BootOptionNumber != BootOrder[j]) continue;

		            TempOption = BootOrder[j];
		            BootOrder[j] = BootOrder[Index];
		            BootOrder[Index] = TempOption;
		            Index++;
		            break;
		        }
		        if(pNode->Next == NULL)
		            break;
		        pNode = pNode->Next;                
		    }
		}
		else
		{  
		    for(k = 0; k < gBootOptionCount; k++ )
            {
                if (gBootData[k].Option != BrdItem[i].Option ) continue;
            
                gBootData[k].Active |= (LOAD_OPTION_ACTIVE);
                break;
            }
		    
            for(j = 0; j < OrderSize/sizeof(UINT16); j++)
            {               
                if(BrdItem[i].Option != BootOrder[j]) continue;

                TempOption = BootOrder[j];
                BootOrder[j] = BootOrder[Index];
                BootOrder[Index] = TempOption;
                Index++;
                break;
            }
		}
	}
	
	return;
}
 
/**
     Procedure:   ResetBootOrderAsUefiFirst
     Description: This function will set the boot order as uefi first.
     
     @param  IN BOOT_ORDER_ITEM *BrdItem, 
     @param  IN UINTN BrdItemSize
     
     @retval  
**/
VOID
ResetBootOrderAsUefiFirst(BOOT_ORDER_ITEM *BrdItem, UINTN BrdItemSize, UINT16 *BootOrder, UINTN OrderSize)
{
	EFI_STATUS                  Status = EFI_SUCCESS;
	UINT16                      i,j,k;
	UINT16                      Index = 0,Number = 0, Offset = 0;
	UINT16                      TempOption = 0xffff;
	UINT16                      LegacyOption = 0xffff;
	COLLECT_BOOT_INFO_PROTOCOL  *gCollectBootInfoProtocol =NULL;
	LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL;
	
    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
    if(EFI_ERROR(Status)) return;
    
	for(i = 0; i < BrdItemSize/sizeof(BOOT_ORDER_ITEM); i++)
	{
		if (BrdItem[i].Option == 0xFFFF)
			continue;
		if(BrdItem[i].Enable != TRUE) 
			continue;
		
		
		Number = 0;
		Offset = 0;
		LegacyOption = 0xffff;
		
		if(BrdItem[i].Group)
		{
		    //Status = gCollectBootInfoProtocol->GetBootInfoByBootOption(BrdItem[i].Option,&pNode);
	        Status = gCollectBootInfoProtocol->GetBootInfoHeadByBootOption(BrdItem[i].Option,&pNode);
	        if(EFI_ERROR(Status)) continue;
	        
	        if(pNode->BbsIndex != 0xffff)
	        {
	            LegacyOption =  pNode->BootOptionNumber;
	        }       

	        while(1)
	        {   
	            Number++;
	            for(k = 0; k < gBootOptionCount; k++ )
	            {
	                if (gBootData[k].Option != pNode->BootOptionNumber ) continue;
	                
	                gBootData[k].Active |= (LOAD_OPTION_ACTIVE);
	                break;
	            }
	            
	            for(j = 0; j< OrderSize/sizeof(UINT16); j++)
	            {
	                if (pNode->BootOptionNumber != BootOrder[j]) continue;
	                
	                TempOption = BootOrder[j];
	                BootOrder[j] = BootOrder[Index];
	                BootOrder[Index] = TempOption;
	                Index++;
	                break;
	            }
	            if(pNode->Next == NULL)
	                break;
	            pNode = pNode->Next;                
	        }
	        Offset = Index -Number;
	        
	        if(LegacyOption != 0xffff)
	        {
	            for(k=0;k<Number;k++)
	            {
	                BootOrder[Offset+k] = BootOrder[Offset+k+1];
	            }
	            BootOrder[Offset+Number-1] = LegacyOption;
	        }
		}
		else
		{
            for(k = 0; k < gBootOptionCount; k++ )
            {
                if (gBootData[k].Option != BrdItem[i].Option ) continue;
            
                gBootData[k].Active |= (LOAD_OPTION_ACTIVE);
                break;
            }
            
            if(BrdItem[i].BbsNumber != 0xffff)
            {
                LegacyOption =  BrdItem[i].Option;
            }       
            while(1)
            {   
                Number++;
                for(j = 0; j < OrderSize/sizeof(UINT16); j++)
                {               
                    if(BrdItem[i].Option != BootOrder[j]) continue;

                    TempOption = BootOrder[j];
                    BootOrder[j] = BootOrder[Index];
                    BootOrder[Index] = TempOption;
                    Index++;
                    break;
                }
                if(BrdItem[i+1].Catalog ||  i >= BrdItemSize/sizeof(BOOT_ORDER_ITEM)-1 ) break;
                i++;
            }
            
            Offset = Index -Number;
            if(LegacyOption != 0xffff)
            {
                for(k = 0; k < Number; k++)
                {
                    BootOrder[Offset+k] = BootOrder[Offset+k+1];
                }
                BootOrder[Offset+Number-1] = LegacyOption;
            }
		}
	}
}
 
/**
     Procedure:   ResetBootOrderAsLegacyOnly
     Description: This function will set the boot order as legacy first.
     
     @param  IN BOOT_ORDER_ITEM *BrdItem, 
     @param  IN UINTN BrdItemSize
     
     @retval  
**/
VOID
ResetBootOrderAsLegacyOnly(BOOT_ORDER_ITEM *BrdItem, UINTN BrdItemSize, UINT16 *BootOrder, UINTN OrderSize)
{
	EFI_STATUS                  Status = EFI_SUCCESS;
	UINT16                      i, j, k;
	UINT16                      Index = 0;
	UINT16                      TempOption;
	COLLECT_BOOT_INFO_PROTOCOL  *gCollectBootInfoProtocol =NULL;
	LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL;
	
	
	LEM_DEBUG (( DEBUG_VERBOSE,"[Lenovo Boot Sequence] %x %x %x %x  \n",BootOrder[0],BootOrder[1],BootOrder[2],BootOrder[3]));
    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
    if(EFI_ERROR(Status)) return;

	for (i=0; i<BrdItemSize/sizeof(BOOT_ORDER_ITEM) ; i++ )
	{
		if (BrdItem[i].Option == 0xFFFF)
			continue;
		if(BrdItem[i].Enable != TRUE) 
			continue;
		
		//Status = gCollectBootInfoProtocol->GetBootInfoByBootOption(BrdItem[i].Option,&pNode);
		Status = gCollectBootInfoProtocol->GetBootInfoHeadByBootOption(BrdItem[i].Option,&pNode);
		if(EFI_ERROR(Status)) continue;
		
		while(1)
		{		
			for (j=0; j<OrderSize/sizeof(UINT16); j++)
			{
				
				if (BootOrder[j] != pNode->BootOptionNumber) continue;
				
				for(k=0;k<gBootOptionCount; k++)
				{
					if (gBootData[k].Option != pNode->BootOptionNumber ) continue;
					
					if (pNode->BbsIndex == 0xffff )
						gBootData[k].Active &= ~(LOAD_OPTION_ACTIVE);														
					else
						gBootData[k].Active |= (LOAD_OPTION_ACTIVE);
				}
			
				if(pNode->BbsIndex != 0xffff )
				{
				    TempOption = BootOrder[j];
				    for(k = j ; k > Index ; k--)
				    {
				        BootOrder[k] = BootOrder[k-1];
				    }
					BootOrder[Index] = TempOption;
					Index++;
				}
				break;
			}
            if(pNode->Next == NULL)
            	break;
            pNode = pNode->Next;                
		}
		
		while(BrdItem[i].Device)
		{
            if((i + 1) < BrdItemSize/sizeof(BOOT_ORDER_ITEM))
            {
                if(BrdItem[i].Type == BrdItem[i + 1].Type) i = i + 1;
                else break;
            }
            else break;
        }
	}
	LEM_DEBUG (( DEBUG_VERBOSE, "[Lenovo Boot Sequence] %x %x %x %x  \n",BootOrder[0],BootOrder[1],BootOrder[2],BootOrder[3]));
	return;
}
 
/**
     Procedure:   ResetBootOrderAsUefiOnly
     Description: This function will set the boot order as legacy first.
     
     @param  IN BOOT_ORDER_ITEM *BrdItem, 
     @param  IN UINTN BrdItemSize
     
     @retval  
**/
VOID
ResetBootOrderAsUefiOnly(BOOT_ORDER_ITEM *BrdItem, UINTN BrdItemSize, UINT16 *BootOrder, UINTN OrderSize)
{
	EFI_STATUS                  Status = EFI_SUCCESS;
	UINT16                      i,j,k;
	UINT16                      Index = 0 ;
//	UINT16                      TempOption;
	UINT16                      Buffer[100] = {0xff};
	COLLECT_BOOT_INFO_PROTOCOL  *gCollectBootInfoProtocol =NULL;
	LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL;
	

    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
    if(EFI_ERROR(Status)) return;

	for (i = 0; i < BrdItemSize/sizeof(BOOT_ORDER_ITEM) ; i++)
	{
		if (BrdItem[i].Option == 0xFFFF)
			continue;
		if(BrdItem[i].Enable != TRUE) 
			continue;
		
		
		//Active gBootData
        for(k = 0; k < gBootOptionCount; k++)
        {
            if(gBootData[k].Option != BrdItem[i].Option) continue;
            
            if(BrdItem[i].BbsNumber != 0xffff )
                gBootData[k].Active &= ~(LOAD_OPTION_ACTIVE);                                                                                                                           
            else
                gBootData[k].Active |= (LOAD_OPTION_ACTIVE);
        }
		
        if(BrdItem[i].Group)
        {
            Status = gCollectBootInfoProtocol->GetBootInfoHeadByBootOption(BrdItem[i].Option,&pNode);
            if(EFI_ERROR(Status)) continue;
        }
        
        while(1)
        {
            for(j = 0; j < OrderSize/sizeof(UINT16); j++)
            {
                Buffer[j] = BootOrder[j];
                
                if(BrdItem[i].Group)
                {
                    if(BootOrder[j] == pNode->BootOptionNumber)
                        break;
                    else 
                        continue;
                }
                else
                {
                    if(BootOrder[j] == BrdItem[i].Option)
                        break;
                    else 
                        continue;
                }
            }   
            
            
            
            
            BootOrder[Index] = Buffer[j];
            for( ; j > Index; j--)
            {
                BootOrder[j] = Buffer[j-1];
            }
            
            Index++; 
         
            if(BrdItem[i].Group)
            {
                pNode = pNode->Next;
                if(pNode == NULL) break;
            }
            else
            {
                break;
            }   
        }
        
	}
	
	return;
}
 
/**
     Procedure:   PackLegacyToEnd
     Description: This pack all legacy boot option at the end of need keep 
                  sequence in themselves
     
     @param  IN BOOT_ORDER_ITEM  *BrdItem, 
             IN UINTN            BrdItemSize,
             UINT16              *BootOrder,
             UINTN               OrderSize
     
     @retval  
**/
VOID
PackLegacyToEnd(BOOT_ORDER_ITEM *BrdItem, UINTN BrdItemSize, UINT16 *BootOrder, UINTN OrderSize)
{
    UINT8           i, j ,k;
    UINT8           buttom = 0 , top = 100;
    UINT16          Buffer[100] = {0xff};
    
    
    //Get legacy boot order
    //Polling all option 
    for(j = 0; j < OrderSize/sizeof(UINT16); j++)
    {
        for(i = 0; i < BrdItemSize/sizeof(BOOT_ORDER_ITEM) ; i++)
        {
            if(BootOrder[j] == BrdItem[i].Option && BrdItem[i].BbsNumber != 0xffff)
            {
                Buffer[top--] = BootOrder[j];
                
                for(k = 0; k < gBootOptionCount; k++)
                {
                    if(gBootData[k].Option == BootOrder[j])
                    {
                        gBootData[k].Active &= ~(LOAD_OPTION_ACTIVE);   
                    }
                }
                break;
            }
        }
       
        if(i >= BrdItemSize/sizeof(BOOT_ORDER_ITEM))
            Buffer[buttom++] = BootOrder[j];
    }
    //pack them

    for(j = 0; j < buttom; j++)
    {
        BootOrder[j] = Buffer[j];
    }
    //place them at the end of bootorder
    for(top = 100; j < BrdItemSize/sizeof(BOOT_ORDER_ITEM); j++)
    {
        BootOrder[j] = Buffer[top--];
    }
    
	return;
}

/**
     Procedure:   SupportSpecailBootOption
     Description: This function will sync bootorder var with OemExBootOrder.
     
     @param  
     
     @retval  
**/
VOID SupportSpecailBootOption(BOOT_ORDER_ITEM *BrdItem, UINTN BrdItemSize, UINT16 *BootOrder, UINTN OrderSize)
{
	EFI_STATUS  Status=EFI_NOT_FOUND;
    UINT32      i = 0,j = 0;
    UINT16      WindowsToGoOption= 0xffff , WindowsBootManagerOption= 0xffff , TempBootOption= 0xffff;
    CHAR16      *StrWindowsToGo = L"USB Entry for Windows To Go";
    CHAR16      *StrWindowsBootManager = L"Windows Boot Manager";
    UINTN       StrSize;
    BOOLEAN     WindowsToGoEnabled = FALSE;
    UINTN       FlagSize = 0;
    UINT8       WTGFlag = 0;
    UINTN       Size=0;
    UINT32      Attribute=0;
    COLLECT_BOOT_INFO_PROTOCOL  *gCollectBootInfoProtocol =NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL;
    

    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
    if(EFI_ERROR(Status)) return;
    
    StrSize = (Wcslen(StrWindowsToGo))*sizeof(CHAR16);
	
    for(i=0; i < gBootOptionCount; i++)
    {
    	if(!(gBootData[i].Active & LOAD_OPTION_ACTIVE)) continue;
    	
        if(MemCmp(gBootData[i].Name, StrWindowsToGo, StrSize) == 0){
        	WindowsToGoEnabled = TRUE;  
            break;      
        }
    }
    
    FlagSize = sizeof(UINT8);
    WTGFlag = 0;

    Status = gRT->GetVariable(
                 L"WindowsToGoFlag",
                 &gLenovoGlobalVariableGuid,
                 NULL,
                 &FlagSize,
                 &WTGFlag);
    if(EFI_ERROR(Status)) WTGFlag = 0;
        
    WindowsToGoOption = gBootData[i].Option;
    
    while(WindowsToGoEnabled){
    	//if( BootOrder[0] == WindowsToGoOption) break;  // if already is first BootOrder
    	
    	// set windows to go as first BootOrder
    	
    	//TempBootOption = BootOrder[0]; 
        
    	for ( j=0; j<OrderSize/sizeof(UINT16); j++)
    	{
    		if(BootOrder[j] == WindowsToGoOption) break;
    	}
    	
        for( ; j>0; j--){ 
        	BootOrder[j] = BootOrder[j-1];
        }
    	
    	//BootOrder[j] = TempBootOption;
        BootOrder[0] = WindowsToGoOption;
        
        
        FlagSize = sizeof(UINT8);
        WTGFlag = 1;

        Status = gRT->SetVariable(
                            L"WindowsToGoFlag",
                            &gLenovoGlobalVariableGuid,
                            EFI_VARIABLE_NON_VOLATILE | 
                            EFI_VARIABLE_BOOTSERVICE_ACCESS | 
                            EFI_VARIABLE_RUNTIME_ACCESS,
                            FlagSize,
                            &WTGFlag);
        break;
    }
    
    if((!WindowsToGoEnabled)&&(WTGFlag)){
    	
        for(i = 0; i<BrdItemSize/sizeof(BOOT_ORDER_ITEM) ; i++ )
        {
        	if((BrdItem[i].Type >= OEM_SATA_PORT1) && (BrdItem[i].Type < OEM_SATA_PORT1+MAX_SATAPORT_NUMBER))
        	    
        	{
        		if(BrdItem[i].Option != 0xffff) break;
        	}
        
            if((BrdItem[i].Type >= PCIE_SLOT_00) &&  (BrdItem[i].Type < PCIE_SLOT_31))           
            {
                if(BrdItem[i].Option != 0xffff)
                {
                    Status = gCollectBootInfoProtocol->GetBootInfoByBootOption(BrdItem[i].Option,&pNode);  
                    
                    if((Status == EFI_SUCCESS) && (pNode->BootOptionAttribute.LEM_AHCI || pNode->BootOptionAttribute.LEM_NVME || pNode->BootOptionAttribute.LEM_SATA))
                    {
                        break;  
                    }
                }
            }        	
        }
        
        WindowsBootManagerOption = BrdItem[i].Option;

        if( BootOrder[0] != WindowsBootManagerOption) 
        {
			for( j=0; j<OrderSize/sizeof(UINT16); j++){
				if(BootOrder[j] == WindowsBootManagerOption) break;
			}	
        
            for( ; j>0; j--){ 
            	BootOrder[j] = BootOrder[j-1];
            }
            	
            BootOrder[0] = WindowsBootManagerOption;
        }


        FlagSize = sizeof(UINT8);
        WTGFlag = 0;

        Status = gRT->SetVariable(
                   L"WindowsToGoFlag",
                   &gLenovoGlobalVariableGuid,
                   EFI_VARIABLE_NON_VOLATILE | 
                   EFI_VARIABLE_BOOTSERVICE_ACCESS | 
                   EFI_VARIABLE_RUNTIME_ACCESS,
                   FlagSize,
                   &WTGFlag);
       }
#if ADJUST_SKYMENU_BOOTORDER == 1
{
//Find SkyMenu BootOrder and Set it to 1st
        CHAR16      *StrSkyMenuName1 = L"CHECK BOOT ORDER";
        CHAR16      *StrSkyMenuName2 = L"SKY SCHOOL LAN - Hukugen BOOT";
        UINTN       StrSize1 = 0,StrSize2 = 0;
        
        StrSize1 = (Wcslen(StrSkyMenuName1))*sizeof(CHAR16);
        StrSize2 = (Wcslen(StrSkyMenuName2))*sizeof(CHAR16);
        
        for(i=0; i < gBootOptionCount; i++)
        {
            if(!(gBootData[i].Active & LOAD_OPTION_ACTIVE)) continue;
            
            if(!MemCmp(gBootData[i].Name, StrSkyMenuName1, StrSize1)) break;
            if(!MemCmp(gBootData[i].Name, StrSkyMenuName2, StrSize2)) break;
        }
        
        if(i < gBootOptionCount){
            WindowsBootManagerOption = gBootData[i].Option;
            
            while(1){
                if( BootOrder[0] == WindowsBootManagerOption) break;  // if already is first BootOrder
                
                for ( j=0; j<OrderSize/sizeof(UINT16); j++)
                {
                    if(BootOrder[j] == WindowsBootManagerOption) break;
                }
                
                for( ; j>0; j--){ 
                    BootOrder[j] = BootOrder[j-1];
                }
                
                BootOrder[0] = WindowsBootManagerOption;
                
                break;
            }
        }
        
}
#endif
}
 
/**
     Procedure:   ResetDeploymentBootMode
     Description: 
     
     @param  
     
     @retval  
**/
VOID 
ResetDeploymentBootMode(VOID)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINTN VariableSize;
    UINT8 DeploymentBootMode = 0;
    UINT8 MaintenanceBootMode = 0;
    
    LEM_DEBUG (( DEBUG_ERROR, "[Lenovo Boot Sequence] ResetDeploymentBootMode \n"));
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable (L"DeploymentMode",
                               &gLenovoGlobalVariableGuid,
                               NULL,
                               &VariableSize,
                               &DeploymentBootMode);
    LEM_DEBUG (( DEBUG_VERBOSE, "  GetVariable DeploymentBootMode %x \n",DeploymentBootMode));
    if(Status == EFI_SUCCESS && DeploymentBootMode) {
        
        DeploymentBootMode = 0;
        
        Status = pRS->SetVariable(L"DeploymentMode",
                                  &gLenovoGlobalVariableGuid, 
                                  VARATTRIBUTES_BS_RS,
                                  VariableSize,
                                  &DeploymentBootMode);
    }
    
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable (L"MaintenanceMode",
                               &gLenovoGlobalVariableGuid,
                               NULL,
                               &VariableSize,
                               &MaintenanceBootMode);
    LEM_DEBUG (( DEBUG_ERROR, "  GetVariable MaintenanceBootMode %x \n",MaintenanceBootMode));
    if(Status == EFI_SUCCESS && MaintenanceBootMode) {
        
        MaintenanceBootMode = 0;
        
        Status = pRS->SetVariable(L"MaintenanceMode",
                                  &gLenovoGlobalVariableGuid, 
                                  VARATTRIBUTES_BS_RS,
                                  VariableSize,
                                  &MaintenanceBootMode);
    }
    
}
 
/**
     Procedure:   ResetBootOrderBeforeBootLaunch
     Description: This function will sync bootorder var with OemExBootOrder.
     
     @param  
     
     @retval  
**/
VOID ResetBootOrderBeforeBootLaunch(VOID)
{
    EFI_STATUS             Status = EFI_SUCCESS;
    UINTN                  OrderSize=0;
    UINTN                  BootOrderItemSize=0;
    UINT32                 Attribute=0;
    UINT16                 *BootOrder=NULL;
    UINT8                  CurrentBootSequence = 0,i;
    BOOT_ORDER_ITEM        *BootOrderItem = NULL;
    LEM_POST_FLAG_PROTOCOL *PostFlagProtocol = NULL;
    UINTN			       VariableSize = sizeof(SETUP_DATA);
    SETUP_DATA             SetupData;
    EFI_GUID               gSetupGuid = SETUP_GUID;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[Lenovo Boot Sequence] ResetBootOrderBeforeBootLaunch entry \n"));
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) PostFlagProtocol = NULL;
    
    // Read the boot sequence order...
    POST_FLAG_READ_MARCO(PostFlagProtocol, CurrentBootSequence, sizeof(UINT8), &CurrentBootSequence);    
    LEM_DEBUG (( DEBUG_VERBOSE, "  CurrentBootSequence = %x \n",CurrentBootSequence));
    
    switch (CurrentBootSequence)
    {
        case 0: //Primary
            BootOrderItem = VarGetNvramName( ExPrimaryBootOrderVarName, &gExBootManagerGuid, NULL, &BootOrderItemSize );
            break;
        case 1: //Automatic
            BootOrderItem = VarGetNvramName( ExAutoMaticBootOrderVarName , &gExBootManagerGuid, NULL, &BootOrderItemSize );
            break;
        case 2: //Error
            BootOrderItem = VarGetNvramName( ExErrorBootOrderVarName, &gExBootManagerGuid, NULL, &BootOrderItemSize );
            break;
        case 3: //Manufacture
            BootOrderItem = VarGetNvramName( ExManufactureBootOrderVarName, &gExBootManagerGuid, NULL, &BootOrderItemSize );
            break;
    }
    
    DeacticveBootOrder(BootOrderItem,BootOrderItemSize);
    
    BootOrder = VarGetNvramName( L"BootOrder", &gEfiGlobalVariableGuid, &Attribute, &OrderSize);
    
    if(LEMIsCsmOff())
    {
        ResetBootOrderAsUefiOnly(BootOrderItem,BootOrderItemSize,BootOrder,OrderSize);
    }
    else
    {
        Status = gRT->GetVariable (L"Setup",
                          &gSetupGuid,
                          NULL, 
                          &VariableSize,
                          &SetupData);
        if(!EFI_ERROR(Status))
        {
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            if(SetupData.BootOptionFilter == 0)
            {
                if(SetupData.LNVBootPriority == 0)//UEFI first
                    ResetBootOrderAsUefiFirst(BootOrderItem,BootOrderItemSize,BootOrder,OrderSize);
                else if(SetupData.LNVBootPriority == 1) //legacy first
                    ResetBootOrderAsLegacyFirst(BootOrderItem,BootOrderItemSize,BootOrder,OrderSize);
            }
            else if(SetupData.BootOptionFilter == 2)//UEFI
            {
                ResetBootOrderAsUefiFirst(BootOrderItem,BootOrderItemSize,BootOrder,OrderSize);
                PackLegacyToEnd(BootOrderItem,BootOrderItemSize,BootOrder,OrderSize);
                //ResetBootOrderAsUefiOnly(BootOrderItem,BootOrderItemSize,BootOrder,OrderSize);
            }
            else if(SetupData.BootOptionFilter == 1)//LEGACY
                ResetBootOrderAsLegacyOnly(BootOrderItem,BootOrderItemSize,BootOrder,OrderSize);
#else
            // UEFI only
            ResetBootOrderAsUefiFirst(BootOrderItem,BootOrderItemSize,BootOrder,OrderSize);
            PackLegacyToEnd(BootOrderItem,BootOrderItemSize,BootOrder,OrderSize);
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
        }
    }
    
    SupportSpecailBootOption(BootOrderItem,BootOrderItemSize,BootOrder,OrderSize);
    
    Status = VarSetNvramName( L"BootOrder", &gEfiGlobalVariableGuid, Attribute, BootOrder, OrderSize);
    LEM_DEBUG (( DEBUG_VERBOSE, "  SetVariable BootOrder %r \n",Status));
    
    //Save boot options
    for(i=0;i<gBootOptionCount;i++)
    {
        CHAR16 *varName = L"BootXXXX";
        BOOT_OPTION *pOption;
        UINTN OptionSize;
        OptionSize = 0; pOption = NULL;
        
        
        SPrint( varName, sizeof(CHAR16) * (EfiStrLen( varName )+1),gBootFormarSpecifier, gBootData[i].Option );
        pOption = (BOOT_OPTION *)VarGetNvramName( varName, &gEfiGlobalVariableGuid, NULL, &OptionSize );
        
        pOption->Active = gBootData[i].Active;
        
        VarSetNvramName(varName,
                        &gEfiGlobalVariableGuid,
                        EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                        pOption,
                        OptionSize);
                    
        MemFreePointer((VOID **)&pOption);
    }
    
    return;
}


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
