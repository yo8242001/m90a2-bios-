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
#include <CollectBootInfo.h>
#include <Protocol\CollectBootInfoProtocol.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_STATUS
SortNetworkList(
);
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
#define FOR_EACH_LIST_ELEMENT(FirstLinkPtr,LinkPtr,ElementPtr,ELEMENT_TYPE)\
	for(  LinkPtr=(FirstLinkPtr)\
        ;    LinkPtr!=NULL\
          && (ElementPtr=OUTTER(LinkPtr,Link,ELEMENT_TYPE),LinkPtr=LinkPtr->pNext,TRUE)\
        ;\
    )
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
DLIST LemBootInfoListStruct;
DLIST *gLemBootInfoList = &LemBootInfoListStruct;
COLLECT_BOOT_INFO_PROTOCOL * gCollectBootInfoProtocol=NULL;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    LEMAllocateZeroPool
        
    @param UINTN  Size
    
    @retval VOID* 
    
**/
VOID* 
LEMAllocateZeroPool(
  IN UINTN  Size
)
{
    VOID  *Buffer = NULL;
    EFI_STATUS  Status;
  
    Status = pBS->AllocatePool(EfiBootServicesData, Size, &Buffer);  
    if(EFI_ERROR(Status)) return NULL;
    
    pBS->SetMem(Buffer, Size, 0x00);
    
    return Buffer; 
}

/**
    AddBootInfo
        
    @param UINT16  Type,
    @param UINT16  Index,
    @param VOID    *Node
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
AddBootInfo(
	IN    UINT16  Type,
	IN    UINT16  Index,    
	IN    VOID    *Node
)
{
    LEM_BOOT_INFO_STRUCT    *TempItem = NULL;
    
    TempItem = LEMAllocateZeroPool(sizeof(LEM_BOOT_INFO_STRUCT));
    
    TempItem->Type = Type;	
    TempItem->Index = Index;	
	TempItem->Data = Node;
	DListAdd(gLemBootInfoList, &TempItem->Link);
    
    return EFI_SUCCESS;
}

/**
    GetBootInfo
        
    @param UINT16  Type,
    @param UINT16  Index,
    @param VOID    **Node
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetBootInfo(
    IN    UINT16  Type,
    IN    UINT16  Index,
    OUT   VOID    **Node
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_BOOT_INFO_STRUCT        *TempItem = NULL;
    DLINK                       *Link;

    FOR_EACH_LIST_ELEMENT(gLemBootInfoList->pHead,Link,TempItem,LEM_BOOT_INFO_STRUCT)
    {
        if(Type == TempItem->Type && Index == TempItem->Index)
        {
            *Node = TempItem;
            return EFI_SUCCESS;
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    UpdateIndexByBootNumber
        
    @param UINT16  BootNumber,
    @param UINT16  Index
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
UpdateIndexByBootNumber(
	IN    UINT16  BootNumber,
	IN    UINT16  Index
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_BOOT_INFO_STRUCT        *TempItem = NULL;
    DLINK 		                *Link;
    LEM_BOOT_DEVICE_INFO_STRUCT *TempNode = NULL;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] BootNumber = %x Index = %x \n",BootNumber,Index));
    
	FOR_EACH_LIST_ELEMENT(gLemBootInfoList->pHead,Link,TempItem,LEM_BOOT_INFO_STRUCT)
	{
		if(TempItem->Type >= LEM_Unknown)
			continue;
		
		TempNode = (LEM_BOOT_DEVICE_INFO_STRUCT*)TempItem->Data;
		
		
		if(TempNode->BootOptionNumber == BootNumber)
		{
		    TempItem->Index = Index;
		    LEM_DEBUG (( DEBUG_VERBOSE, "  UpdateIndexByBootNumber Succeed \n"));
	        return EFI_SUCCESS;
	    }
		    
	}
    return EFI_UNSUPPORTED;
}


/**
    UpdateIndexByBootNumber
        
    @param UINT16  Type,
    @param UINT16  Index
    @param VOID    *Node
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
UpdateDataByType(
	IN    UINT16  Type,
	IN    UINT16  Index,    
	IN    VOID    *Node
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_BOOT_INFO_STRUCT        *TempItem = NULL;
    DLINK 		     		    *Link;

	FOR_EACH_LIST_ELEMENT(gLemBootInfoList->pHead,Link,TempItem,LEM_BOOT_INFO_STRUCT)
    {
		if(Type == TempItem->Type && Index == TempItem->Index)
		{
			TempItem->Data = Node;
			return EFI_SUCCESS;
		}				 
	}
    return EFI_SUCCESS;
}

/**
    GetBootInfoByType
        
    @param UINT16  Type,
    @param UINT16  Index
    @param VOID    **Node
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetBootInfoByType(
	IN    UINT16  Type,
	IN    UINT16  Index,
	OUT   VOID    **Node	
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_BOOT_INFO_STRUCT        *TempItem = NULL;
    DLINK 		     		    *Link;
  
	FOR_EACH_LIST_ELEMENT(gLemBootInfoList->pHead,Link,TempItem,LEM_BOOT_INFO_STRUCT)
    {
		if(Type == TempItem->Type && Index == TempItem->Index)
		{
			*Node = TempItem->Data;
			return EFI_SUCCESS;
		}				 
	}

    return EFI_NOT_FOUND;
}

/**
    GetMaxIndexNumByType
        
    @param UINT16  Type,
    @param UINT16  *MaxIndex
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetMaxIndexNumByType(
    IN    UINT16  Type,
    OUT   UINT16  *MaxIndex
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_BOOT_INFO_STRUCT        *TempItem = NULL;
    DLINK                       *Link;
    UINT16                      gMaxIndex = 0;
    
    FOR_EACH_LIST_ELEMENT(gLemBootInfoList->pHead,Link,TempItem,LEM_BOOT_INFO_STRUCT)
    {
        if(Type == TempItem->Type)
        {
            gMaxIndex = MAX(gMaxIndex, TempItem->Index + 1);
        }
        TempItem = NULL;    //Re-Init
    }
    
    *MaxIndex = gMaxIndex;
    
    if(gMaxIndex)
        return EFI_SUCCESS;
    else
        return EFI_NOT_FOUND;
}

/**
    GetBootInfoByBootOption
        ! Lenovo module private protocol,  be aimed at LEM_BOOT_DEVICE_INFO_STRUCT
        
    @param UINT16  BootOption,
    @param VOID    **Node
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetBootInfoByBootOption(
	IN    UINT16  BootOption,
	OUT   VOID    **Node	
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_BOOT_INFO_STRUCT        *TempItem = NULL;
    DLINK 		     	        *Link;
    LEM_BOOT_DEVICE_INFO_STRUCT *TempNode = NULL;
    
	FOR_EACH_LIST_ELEMENT(gLemBootInfoList->pHead,Link,TempItem,LEM_BOOT_INFO_STRUCT)
	{
		if(TempItem->Type >= LEM_Unknown)
			continue;
		
		TempNode = (LEM_BOOT_DEVICE_INFO_STRUCT*)TempItem->Data;
		
		while(1){
		    if(TempNode->BootOptionNumber == BootOption){
	            *Node = TempNode;
	            return EFI_SUCCESS;
	        }
		    
		    TempNode = TempNode->Next;
		    if(TempNode == NULL) break;
		}
	}
    
    return EFI_NOT_FOUND;
}

/**
    DeteleBootInfoByBootOption
        ! Lenovo module private protocol,  be aimed at LEM_BOOT_DEVICE_INFO_STRUCT
        
    @param UINT16  BootOption
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DeteleBootInfoByBootOption(
    IN    UINT16  BootOption
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_BOOT_INFO_STRUCT        *TempItem = NULL;
    DLINK                       *Link;
    LEM_BOOT_DEVICE_INFO_STRUCT *TempNode = NULL;
    
    FOR_EACH_LIST_ELEMENT(gLemBootInfoList->pHead,Link,TempItem,LEM_BOOT_INFO_STRUCT)
    {
        if(TempItem->Type >= LEM_Unknown)
            continue;
        
        TempNode = (LEM_BOOT_DEVICE_INFO_STRUCT*)TempItem->Data;
        
        while(1){
            if(TempNode->BootOptionNumber == BootOption){
                //*Node = TempNode;
                //DListDelete(gLemBootInfoList, TempItem->Link)
                TempNode->BootOptionNumber = 0xffff;
                return EFI_SUCCESS;
            }
            
            TempNode = TempNode->Next;
            if(TempNode == NULL) break;
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    DeteleBootInfoByBootOption
        ! Lenovo module private protocol,  be aimed at LEM_BOOT_DEVICE_INFO_STRUCT
        
    @param UINT16  BootOption,
    @param  VOID    **Node
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetBootInfoHeadByBootOption(
    IN    UINT16  BootOption,
    OUT   VOID    **Node    
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_BOOT_INFO_STRUCT        *TempItem = NULL;
    DLINK                       *Link;
    LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL,*TempNode = NULL;
    
    FOR_EACH_LIST_ELEMENT(gLemBootInfoList->pHead,Link,TempItem,LEM_BOOT_INFO_STRUCT)
    {
        if(TempItem->Type >= LEM_Unknown)
            continue;
        
        pNode = (LEM_BOOT_DEVICE_INFO_STRUCT*)TempItem->Data;
        
        TempNode = pNode;
        while(1){
            if(TempNode->BootOptionNumber == BootOption){
                *Node = pNode;
                return EFI_SUCCESS;
            }
            
            TempNode = TempNode->Next;
            if(TempNode == NULL) break;
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    RetrunBootOptionType
        ! Lenovo module private protocol,  be aimed at LEM_BOOT_DEVICE_INFO_STRUCT
        
    @param UINT16  BootOption,
    @param UINT16  *Type,
    @param UINT16  *Index
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
RetrunBootOptionType(
    IN    UINT16  BootOption,
    OUT   UINT16  *Type,
    OUT   UINT16  *Index
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_BOOT_INFO_STRUCT        *TempItem = NULL;
    DLINK                       *Link;
    LEM_BOOT_DEVICE_INFO_STRUCT *TempNode = NULL;
    
    FOR_EACH_LIST_ELEMENT(gLemBootInfoList->pHead,Link,TempItem,LEM_BOOT_INFO_STRUCT)
    {
        if(TempItem->Type >= LEM_Unknown)
            continue;
        
        TempNode = (LEM_BOOT_DEVICE_INFO_STRUCT*)TempItem->Data;
        
        while(1){
            if(TempNode->BootOptionNumber == BootOption){
                *Type = TempItem->Type;
                *Index = TempItem->Index;
                return EFI_SUCCESS;
            }
            
            TempNode = TempNode->Next;
            if(TempNode == NULL) break;
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    CheckBootInfo
        
    @param UINT16   Type,
    @param UINT16   Index
    
    @retval EFI_STATUS
    
**/
BOOLEAN
CheckBootInfo(
	IN    UINT16   Type,
	IN    UINT16   Index
)
{
	return TRUE;
}

/**
    ListAllInfoByType
        
    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ListAllInfoByType(
)
{
	EFI_STATUS             Status = EFI_SUCCESS;
	
    LEM_BOOT_INFO_STRUCT        *TempItem = NULL;
    DLINK 		     		    *Link;
  
	FOR_EACH_LIST_ELEMENT(gLemBootInfoList->pHead,Link,TempItem,LEM_BOOT_INFO_STRUCT)
    {
		if(TempItem->Type < LEM_HaveFound && (((LEM_BOOT_DEVICE_INFO_STRUCT*)TempItem->Data)->BootOptionNumber != 0xffff)){  //boot device info
		    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] List All Boot Device info \n"));	
		    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] Type = %x Index = %x\n",TempItem->Type,TempItem->Index));	
		    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] BootOptionNumber = %x \n",((LEM_BOOT_DEVICE_INFO_STRUCT*)TempItem->Data)->BootOptionNumber));
		    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] Description = %S \n",((LEM_BOOT_DEVICE_INFO_STRUCT*)TempItem->Data)->Description));
		    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] End------------------- \n",TempItem->Type,TempItem->Index));	
		}
	
	}

    return EFI_SUCCESS;
}

/**
    CollectBootInfoProtocolEntry
        
    @param EFI_HANDLE       ImageHandle,
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CollectBootInfoProtocolEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS    					Status = EFI_SUCCESS;
    EFI_HANDLE    					gHandle = NULL;
    
   
    InitAmiLib(ImageHandle,SystemTable);
    DListInit(gLemBootInfoList);
    
    Status = pBS->AllocatePool( EfiBootServicesData, sizeof(COLLECT_BOOT_INFO_PROTOCOL), &gCollectBootInfoProtocol);
    
    gCollectBootInfoProtocol->AddBootInfo = AddBootInfo;
    gCollectBootInfoProtocol->GetBootInfo = GetBootInfo;
    gCollectBootInfoProtocol->UpdateDataByType = UpdateDataByType;
    gCollectBootInfoProtocol->GetBootInfoByType = GetBootInfoByType;
    gCollectBootInfoProtocol->GetMaxIndexNumByType = GetMaxIndexNumByType;
    gCollectBootInfoProtocol->GetBootInfoByBootOption = GetBootInfoByBootOption;
    gCollectBootInfoProtocol->DeletBootInfoByBootOption = DeteleBootInfoByBootOption;
    gCollectBootInfoProtocol->GetBootInfoHeadByBootOption = GetBootInfoHeadByBootOption;
    gCollectBootInfoProtocol->CheckBootInfo = CheckBootInfo;
    gCollectBootInfoProtocol->RetrunBootOptionType = RetrunBootOptionType;
    gCollectBootInfoProtocol->ListAllInfoByType = ListAllInfoByType;
    gCollectBootInfoProtocol->UpdateIndexByBootNumber = UpdateIndexByBootNumber;
    gCollectBootInfoProtocol->SortNetworkList = SortNetworkList;
    
    //Install LEM Boot Flow Info Protocol
    Status = pBS->InstallProtocolInterface(&gHandle,
                      &gCollectBootInfoProtocolGuid,
                      EFI_NATIVE_INTERFACE,
                      gCollectBootInfoProtocol
                  );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] Install gCollectBootInfoProtocolGuid %r \n",Status));
    
    return Status;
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
