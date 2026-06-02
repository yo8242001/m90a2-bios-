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
// $Header:\LenovoPkg\Universal\ExBootSequence\ExBootItemDispatcher.c $
//
// $Revision: 1 $
//
// $Date: 2018/04/23 11:20:49 IvanHu $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ExBootSequence\ExBootItemDispatcher.c $
//
// 1. 2018/04/23 11:20:49 IvanHu $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ExBootItemDispatcher.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "ExBootItemDispatcher.h"

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
#define FOR_EACH_LIST_ELEMENT(FirstLinkPtr, LinkPtr, ElementPtr, ELEMENT_TYPE) \
    for(LinkPtr = (FirstLinkPtr) \
        ; LinkPtr!=NULL \
          && (ElementPtr=OUTTER(LinkPtr,Link,ELEMENT_TYPE), LinkPtr=LinkPtr->pNext,TRUE) \
        ; \
    )
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
DLIST ExBootItemListStruct;
DLIST *gExBootItemList = &ExBootItemListStruct;
EX_BOOT_ITEM_DISPATCHER_PROTOCOL *gExBootItemDispatcherProtocol = NULL;
EFI_GUID gExBootItemDispatcherProtocolGuid = EX_BOOT_ITEM_DISPATCHER_PROTOCOL_GUID;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    AddExBootItemFunction

    @param VOID* Data
    
    @retval 
    
**/
EFI_STATUS
AddExBootItemFunction(VOID* Data)
{
    DListAdd(gExBootItemList, &(((EX_BOOT_ITEM_STRUCT*)Data)->Link));
    
    return EFI_SUCCESS;
}

/**
    GetExBootItemFunction

    @param UINT16   Num
    @param VOID   **Data
    
    @retval 
    
**/
EFI_STATUS
GetExBootItemFunction(UINT16 Num, VOID **Data)
{
    EFI_STATUS Status = EFI_SUCCESS;
    EX_BOOT_ITEM_STRUCT *Buffer = NULL;
    DLINK *Link;
    
    FOR_EACH_LIST_ELEMENT(gExBootItemList->pHead, Link, Buffer, EX_BOOT_ITEM_STRUCT) {
        
        if(Num == Buffer->BootNumber) {
            *Data = Buffer;
            return Status;
        }
    }
    Status = EFI_NOT_FOUND;
    return Status;
}

/**
    The entry point for ExBootItemDispatchProtocol

    @param IN EFI_HANDLE ImageHandle,
    @param IN EFI_SYSTEM_TABLE *SystemTable
    
    @retval 
    
**/
EFI_STATUS
ExBootItemDispatchProtocolEntry(
    IN EFI_HANDLE ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    EFI_HANDLE gHandle = NULL;
    
    InitAmiLib(ImageHandle,SystemTable);
    
    DListInit(gExBootItemList);
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(EX_BOOT_ITEM_DISPATCHER_PROTOCOL), &gExBootItemDispatcherProtocol);
    
    gExBootItemDispatcherProtocol->AddExBootItem = AddExBootItemFunction;
    gExBootItemDispatcherProtocol->GetExBootItem = GetExBootItemFunction;
    //Install LEM Boot Flow Info Protocol
    Status = pBS->InstallProtocolInterface(&gHandle, &gExBootItemDispatcherProtocolGuid,  EFI_NATIVE_INTERFACE, gExBootItemDispatcherProtocol);
    
    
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
