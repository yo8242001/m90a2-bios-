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
GetMaxIndexNumByType(
    IN    UINT16  Type,
    OUT   UINT16  *MaxIndex
);

EFI_STATUS
GetBootInfo(
    IN    UINT16  Type,
    IN    UINT16  Index,
    OUT   VOID    **Node
);

EFI_STATUS
UpdateDataByType(
    IN    UINT16  Type,
    IN    UINT16  Index,    
    IN    VOID    *Node
);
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
    New Network List Node
    
    @param LEM_BOOT_DEVICE_INFO_STRUCT     **Destination
    @param LEM_BOOT_DEVICE_INFO_STRUCT     *Source
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
NewNetworkListNode(
    IN OUT   LEM_BOOT_DEVICE_INFO_STRUCT     **Destination,
    IN   LEM_BOOT_DEVICE_INFO_STRUCT     *Source
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    LEM_BOOT_DEVICE_INFO_STRUCT     *TempNode = NULL, *NewTempNode = NULL;
    
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), &NewTempNode);
    if(EFI_ERROR(Status)) return Status;
    
    pBS->CopyMem(NewTempNode, Source, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT));
    NewTempNode->Next = NULL;   //init to NULL
    
    if((*Destination) == NULL)
    {
        (*Destination) = NewTempNode;
    }
    else
    {
        TempNode = *Destination;
        while(TempNode->Next != NULL){
            TempNode = TempNode->Next;
        }
        
        TempNode->Next = NewTempNode;
    }
    
    return Status;
}

/**
    New Network List
    
    @param LEM_BOOT_DEVICE_INFO_STRUCT     **Destination
    @param LEM_BOOT_DEVICE_INFO_STRUCT     *Source
    
    @retval void
    
**/
void
NewNetworkList(
    IN OUT   LEM_BOOT_DEVICE_INFO_STRUCT     **Destination,
    IN   LEM_BOOT_DEVICE_INFO_STRUCT     *Source
)
{
    LEM_BOOT_DEVICE_INFO_STRUCT     *TempNode = NULL;
    
    
    if((*Destination) == NULL)
    {
        (*Destination) = Source;
    }
    else
    {
        TempNode = *Destination;
        while(TempNode->Next != NULL){
            TempNode = TempNode->Next;
        }
        
        TempNode->Next = Source;
    }
    
    return;
}

/**
    Sort Network List By Attribute
    
    follow the order:
    legacy pxe -> Uefi Pxe4 -> Uefi Pxe6 -> Uefi Http 4 -> Uefi Http 6 -> others
    
    @param UINT16  Type
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SortNetworkListByAttribute(
    IN OUT   LEM_BOOT_DEVICE_INFO_STRUCT     **Node
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    LEM_BOOT_DEVICE_INFO_STRUCT     *LegacyNode = NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT     *UefiPxe4Node = NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT     *UefiPxe6Node = NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT     *UefiHttp4Note = NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT     *UefiHttp6Note = NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT     *othersNote = NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT     *TempNode = NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT     *FinalNode = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[CollectBootInfoProtocol] SortNetworkListByAttribute entry \n"));
    
    TempNode = *Node;
    while(TempNode != NULL)
    {
        //legacy
        if((TempNode->BootOptionAttribute.LEM_NETWORK) &&
           (!TempNode->BootOptionAttribute.LEM_IPV4) &&
           (!TempNode->BootOptionAttribute.LEM_IPV6) &&
           (!TempNode->BootOptionAttribute.LEM_URI)
          )
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "  legacy \n"));
            
            Status = NewNetworkListNode(&LegacyNode, TempNode);
            if(EFI_ERROR(Status)) goto error;
        }
        //UefiPxe4
        else if((TempNode->BootOptionAttribute.LEM_IPV4) &&
                (!TempNode->BootOptionAttribute.LEM_URI)
               )
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "  UefiPxe4 \n"));
            
            Status = NewNetworkListNode(&UefiPxe4Node, TempNode);
            if(EFI_ERROR(Status)) goto error;
        }
        //UefiPxe6
        else if((TempNode->BootOptionAttribute.LEM_IPV6) &&
                (!TempNode->BootOptionAttribute.LEM_URI)
               )
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "  UefiPxe6 \n"));
            
            Status = NewNetworkListNode(&UefiPxe6Node, TempNode);
            if(EFI_ERROR(Status)) goto error;
        }
        //UefiHttp4
        else if((TempNode->BootOptionAttribute.LEM_IPV4) &&
                (TempNode->BootOptionAttribute.LEM_URI)
               )
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "  UefiHttp4 \n"));
            
            Status = NewNetworkListNode(&UefiHttp4Note, TempNode);
            if(EFI_ERROR(Status)) goto error;
        }
        //UefiHttp6
        else if((TempNode->BootOptionAttribute.LEM_IPV6) &&
                (TempNode->BootOptionAttribute.LEM_URI)
               )
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "  UefiHttp6 \n"));
            
            Status = NewNetworkListNode(&UefiHttp6Note, TempNode);
            if(EFI_ERROR(Status)) goto error;
        }
        //others
        else
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "  others \n"));
            
            Status = NewNetworkListNode(&othersNote, TempNode);
            if(EFI_ERROR(Status)) goto error;
        }
        
        
        TempNode = TempNode->Next;
    }
    
    TempNode = NULL;
    if(LegacyNode != NULL)
    {
        NewNetworkList(&FinalNode, LegacyNode);
    }
    
    if(UefiPxe4Node != NULL)
    {
        NewNetworkList(&FinalNode, UefiPxe4Node);
    }
    
    if(UefiPxe6Node != NULL)
    {
        NewNetworkList(&FinalNode, UefiPxe6Node);
    }
    
    if(UefiHttp4Note != NULL)
    {
        NewNetworkList(&FinalNode, UefiHttp4Note);
    }
    
    if(UefiHttp6Note != NULL)
    {
        NewNetworkList(&FinalNode, UefiHttp6Note);
    }
    
    if(othersNote != NULL)
    {
        NewNetworkList(&FinalNode, othersNote);
    }
    
    if(FinalNode != NULL)
    {
        if(*Node != FinalNode)
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "  SortNetwork happened \n"));
            *Node = FinalNode;
            
            //TODO
            //free org node pool ?
            
            Status = EFI_SUCCESS;
            return Status;
        }
    }
    
error:
    if(EFI_ERROR(Status))
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "  error: %r \n",Status));
    }
    
    return EFI_NOT_FOUND;
}

/**
    Sort Network List By Type

    @param UINT16  Type
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SortNetworkListByType(
    IN    UINT16  Type
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT16              MaxIndex = 0;
    UINT16              i = 0;
    LEM_BOOT_INFO_STRUCT            *BootInfo = NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT     *BootDeviceData = NULL;
    
    
    Status = GetMaxIndexNumByType(Type, &MaxIndex);
    //no this type, return
    if(EFI_ERROR(Status)) return Status;
    
    for(i = 0; i < MaxIndex; i++)
    {
        Status = GetBootInfo(Type, i, &BootInfo);
        if(EFI_ERROR(Status)) continue;
        if(BootInfo == NULL) continue;
        
        BootDeviceData = (LEM_BOOT_DEVICE_INFO_STRUCT *)BootInfo->Data;
        if(BootDeviceData == NULL) continue;
        
        Status = SortNetworkListByAttribute(&BootDeviceData);
        if(!EFI_ERROR(Status))
        {
            UpdateDataByType(Type, i, BootDeviceData);
            LEM_DEBUG (( DEBUG_VERBOSE, "  UpdateDataByType Type %d, i %d \n",Type, i));
        }
    }
    
    return Status;
}

/**
    Sort Network List

    @param void
    
    @retval void
    
**/
void
SortNetworkList(
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    
    
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT
    //follow crb boot order sequence
    return;
#endif
    
    Status = SortNetworkListByType(LEM_OnBoardNetwork);
    Status = SortNetworkListByType(LEM_OffBoardNetwork);
    Status = SortNetworkListByType(LEM_USBNetwork);
    Status = SortNetworkListByType(LEM_Network);
    
    return;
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
