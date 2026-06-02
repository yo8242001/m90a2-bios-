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
// $Header:\LenovoPkg\Universal\OemExBootOrder\UpdateBootOrderToHii.c   2012/10/24 14:37   Cathyzhou $
//
// $Revision: 1 $
//
// $Date:2012/10/24 14:37  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\OemExBootOrder\UpdateBootOrderToHii.c $
// 
// 2. 2016/3/26 17:45:00 IvanHu $
//   Improve.
//
// 1. 2012/10/24 14:37	CathyZhou
//
//**********************************************************************
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: UpdateBootOrderToHii.c
//
// Description: C file for code to init boot sequence list box
//		
//<AMI_FHDR_END>
//**********************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include "token.h"
#include <Setup.h>
#include "minisetup.h"
#include "setupdata.h"
#include "Protocol\LEMDiskRelatedProtocol.h"
#include "Bootordlistbox.h"
#include "build\autoid.h"
#include "OemExBootOrder.h"
#include "Library\OEMEMLib.h"
#include <CollectBootInfo.h>
#include <protocol\blockio.h>
#include <Protocol\DiskInfo.h>
#include <Protocol\CollectBootInfoProtocol.h>
#include <GenericVar.h>

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------
extern BOOT_TABLE_STRUCT gBootTable[];
extern UINTN gBootTableCount;

CHAR8  *_GetSupportedLanguages(EFI_HII_HANDLE HiiHandle);
VOID   _GetNextLanguage(CHAR8 **LangCode, CHAR8 *Lang);

#if TSE_CLANG_SUPPORT
#define HiiGetString TseHiiGetString
#endif

UINT8 GetBootOrderCatalogItemType(BOOT_ORDER_ITEM *BootOrderItem, UINT16 *BootOrderCount, UINT16 GroupIndex);

#if EFI_SPECIFICATION_VERSION >= 0x2000A
STRING_REF AddStringsToDataBase(EFI_HII_HANDLE Handle, STRING_REF StrName);
#else
STRING_REF AddStringsToDataBase(EFI_HII_HANDLE *Handle, STRING_REF StrName);
#endif
//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------
 BOOTORDER_LISTBOX_DATA *gPrimaryBrdListbox=NULL;
 BOOTORDER_LISTBOX_DATA *gErrorBrdListbox=NULL;
 BOOTORDER_LISTBOX_DATA *gAutoBrdListbox=NULL;
 BOOTORDER_LISTBOX_DATA *gManufactureBrdListbox=NULL;
 BOOTORDER_LISTBOX_DATA *gPrimaryBrdExcludeListbox=NULL;
 BOOTORDER_LISTBOX_DATA *gErrorBrdExcludeListbox=NULL;
 BOOTORDER_LISTBOX_DATA *gAutoBrdExcludeListbox=NULL;
 BOOTORDER_LISTBOX_DATA *gManufactureBrdExcludeListbox=NULL;

#if ESA_BUILD_AS_SEPARATE_DRIVER
 UINTN gControlLeftMargin = 24;
#else
#endif
 
//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------
 
/**
     Procedure:   IfWindowsGuardEnabled
     Description: Device Guard/Credential Guard Whether Enabled

     @param   
     
     @retval  BOOLEAN
**/
BOOLEAN
IfWindowsGuardEnabled()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       VariableSize = sizeof(SETUP_DATA);
    SETUP_DATA                  SetupData;
    EFI_GUID                    gSetupGuid = SETUP_GUID;
    
    
    Status = gRT->GetVariable(L"Setup",
                        &gSetupGuid,
                        NULL, 
                        &VariableSize,
                        &SetupData
                    );
    if(EFI_ERROR(Status)) return FALSE;
    
    if(SetupData.LEMDeviceGuard) return TRUE;
                                   
    return FALSE;
}
 
/**
     Procedure:   InitDisabledBootOrder
     Description: function to init disable BootOrder control from boot order variable

     @param   BOOTORDER_LISTBOX_DATA *listbox, VOID *data
     
     @retval  EFI_STATUS
**/
EFI_STATUS InitDisabledBootOrder( BOOTORDER_LISTBOX_DATA *listbox, VOID *data, CHAR16 *VarName)
{    
    EFI_STATUS                     Status = EFI_SUCCESS;
    UINTN       		  		   BootOrderItemSize=0, TempDefaultBrdSize=0;
    UINT16      		  		   i, j, k, BootOrderItemCount=0, DefaultBootOrderItemCount, DefaultBootOrderSize=0;
    CHAR16      		  		   String[100], *PromptStr=NULL,*NameString = NULL;
    UINT16      		  		   BootInfoType = 0xFF,BootInfoIndex = 0xFF,Index = 0xFF;
    UINT8                          BootOrderItemType = TYPE_BOOT_ORDER_INVALID_ITEM;
    POPUPSEL_DATA         		   *popupSel = (POPUPSEL_DATA *)listbox;
    BOOT_ORDER_ITEM       		   *BootOrderItem = NULL, *BootValue=NULL;
    BOOT_ORDER_ITEM       		   *DefaultBootOrderItem=NULL;    
    EFI_IFR_ORDERED_LIST           *IfrOrdList = NULL;
	COLLECT_BOOT_INFO_PROTOCOL     *gCollectBootInfoProtocol =NULL;
	LEM_BOOT_DEVICE_INFO_STRUCT    *pNode = NULL;

    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = gControl.Initialize( popupSel, data );
    if(EFI_ERROR(Status)) return Status;

    // Backup point
    switch (listbox->Style)
    {
        case OEM_EX_EXCLUDE_PRIMARY_BOOT_ORDER_MODE:
            gPrimaryBrdExcludeListbox = listbox;
#if EXCLUDE_ITEM_DISPLAYED_SUBMENU            
            DefaultBootOrderItem = \
            VarGetNvramName( ExDefaultPrimayBootSeqVarName, &gExBootManagerGuid, NULL, &TempDefaultBrdSize );
            DefaultBootOrderSize = (UINT16)TempDefaultBrdSize;
#else            
            DefaultBootOrderItem = gDefaultBootOrderItem1;
            DefaultBootOrderSize = sizeof(gDefaultBootOrderItem1);
#endif            
            break;
        case OEM_EX_EXCLUDE_ERROR_BOOT_ORDER_MODE:
            gErrorBrdExcludeListbox = listbox;
#if EXCLUDE_ITEM_DISPLAYED_SUBMENU            
            DefaultBootOrderItem = \
            VarGetNvramName( ExDefaultErrorBootSeqVarName, &gExBootManagerGuid, NULL, &TempDefaultBrdSize );
            DefaultBootOrderSize = (UINT16)TempDefaultBrdSize;
#else            
            DefaultBootOrderItem = gDefaultBootOrderItem2;
            DefaultBootOrderSize = sizeof(gDefaultBootOrderItem2);
#endif            
            break;
        case OEM_EX_EXCLUDE_AUTO_BOOT_ORDER_MODE:
            gAutoBrdExcludeListbox = listbox;
#if EXCLUDE_ITEM_DISPLAYED_SUBMENU            
            DefaultBootOrderItem = \
            VarGetNvramName( ExDefaultAutoMaticBootSeqVarName, &gExBootManagerGuid, NULL, &TempDefaultBrdSize );
            DefaultBootOrderSize = (UINT16)TempDefaultBrdSize;
#else            
            DefaultBootOrderItem = gDefaultBootOrderItem3;
            DefaultBootOrderSize = sizeof(gDefaultBootOrderItem3);
#endif            
            break;
        case OEM_EX_EXCLUDE_MANUFACTURE_BOOT_ORDER_MODE:
            gManufactureBrdExcludeListbox = listbox;
#if EXCLUDE_ITEM_DISPLAYED_SUBMENU            
            DefaultBootOrderItem = \
            VarGetNvramName( ExDefaultManufactureBootSeqVarName, &gExBootManagerGuid, NULL, &TempDefaultBrdSize );
            DefaultBootOrderSize = (UINT16)TempDefaultBrdSize;
#else            
            DefaultBootOrderItem = gDefaultBootOrderItem4;
            DefaultBootOrderSize = sizeof(gDefaultBootOrderItem4);
#endif            
            break;
    }
    popupSel->PopupSelHandle = popupSel->ControlData.ControlHandle;
    popupSel->Title = UefiGetPromptField(popupSel->ControlData.ControlPtr);
    IfrOrdList = (EFI_IFR_ORDERED_LIST*)popupSel->ControlData.ControlPtr;

#if EFI_SPECIFICATION_VERSION >= 0x2000A
    popupSel->ControlData.ControlHelp = IfrOrdList->Question.Header.Help;
#else
    popupSel->ControlData.ControlHelp = IfrOrdList->Help;
#endif

    if( popupSel->PtrTokens != NULL )
        MemFreePointer( (VOID **)&(popupSel->PtrTokens));

    popupSel->ItemCount = 0;

    BootOrderItem = VarGetNvramName( VarName, &gExBootManagerGuid, NULL, &BootOrderItemSize );
    if (BootOrderItemSize == 0) return Status;
    
    BootOrderItemCount = (UINT16)(BootOrderItemSize / sizeof(BOOT_ORDER_ITEM));
    
    DefaultBootOrderItemCount = DefaultBootOrderSize/ sizeof(BOOT_ORDER_ITEM);
    listbox->ItemCount = DefaultBootOrderItemCount;
    listbox->PtrTokens = EfiLibAllocatePool( listbox->ItemCount* sizeof(PTRTOKENS));
    
    for (i=0 ; i<DefaultBootOrderItemCount ; i++)
    {
        Index = 0xFF;
        pNode = NULL;
        Status = EFI_NOT_FOUND;
        BootInfoType = 0xFF;
        BootInfoIndex = 0xFF;

        listbox->PtrTokens[i].Value = *(UINT64 *) &DefaultBootOrderItem[i];            
        BootValue = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value;
 
        //Set the disable item 
        for (j=0; j<BootOrderItemCount ; j++)
        {
            if((BootValue->Type == BootOrderItem[j].Type) && BootOrderItem[j].Catalog  && (!BootOrderItem[j].Expand))
            {
                for (k=j+1; k<BootOrderItemCount ; k++)
                {
                    if(!BootValue->Catalog &&  BootValue->Option == BootOrderItem[k].Option)
                    {
                        
                        Index = k;
                        BootValue->Hidden = TRUE;
						BootValue->Expand = BootOrderItem[k].Expand;
                        BootValue->Enable = BootOrderItem[k].Enable ^ TRUE;
                        BootValue->Block = TRUE;
                        break;
                    }
                }
                if(Index != 0xFF) 
                    break;
            }
            
            if (BootValue->Type == BootOrderItem[j].Type) 
            {
                if(BootValue->Catalog != BootOrderItem[j].Catalog) continue;
                if(BootValue->Option != BootOrderItem[j].Option) continue;
                if(BootValue->BbsNumber != BootOrderItem[j].BbsNumber) continue;
                if(BootValue->Group != BootOrderItem[j].Group) continue;

                Index = j;

                //if (((BootOrderItem[j].Type >= NETWORK_01) && (BootOrderItem[j].Type <= NETWORK_16))|| (BootOrderItem[j].Type == NETWORK)) 
                //{
                //    if(BootOrderItem[j].Option != 0xffff)
                //    {
                //        BootValue->Hidden = BootOrderItem[j].Hidden ^ TRUE;
                //        BootValue->Enable = BootOrderItem[j].Enable ^ TRUE;
                //    }
                //    else
                //    {
                //        BootValue->Hidden = TRUE;
                //        BootValue->Enable = BootOrderItem[j].Enable ^ TRUE;
                //    }
                //}
                //else
                //{
                    BootValue->Expand = BootOrderItem[j].Expand;
                    BootValue->Hidden = BootOrderItem[j].Hidden ^ TRUE;
                    BootValue->Enable = BootOrderItem[j].Enable ^ TRUE;
                //}
                BootValue->Block = TRUE;
                break;
            }
        }

        for (j=0 ; j<gBootTableCount ; j++)
        {
            if (BootValue->Type == gBootTable[j].Type) 
                break;
        }
        
        pBS->SetMem(String, 100, 0);
        
        if(BootOrderItem[Index].Catalog){
            if(BootOrderItem[Index].Type <= OEM_SATA_PORT15 &&  BootOrderItem[Index].Type >= OEM_SATA_PORT0){
                BootInfoType = LEM_Sata;
                BootInfoIndex = BootOrderItem[Index].Type - OEM_SATA_PORT0;
            }
            if(BootOrderItem[Index].Type <= VMD_16 &&  BootOrderItem[Index].Type >= VMD_01){
                BootInfoType = LEM_VMD;
                BootInfoIndex = BootOrderItem[Index].Type - VMD_01;
            }
            if(BootOrderItem[Index].Type <= PCIE_SLOT_31 &&  BootOrderItem[Index].Type >= PCIE_SLOT_00){
                BootInfoType = BootOrderItem[Index].Type - PCIE_SLOT_00 + LEM_PCIESlot0;
                BootInfoIndex = 0;
            }
            //if(BootOrderItem[Index].Type <= NETWORK_16 &&  BootOrderItem[Index].Type >= NETWORK_01){
            //    BootInfoType = LEM_Network;
            //    BootInfoIndex = BootOrderItem[Index].Type - NETWORK_01;
            //}
            
            BootOrderItemType = GetBootOrderCatalogItemType(BootOrderItem, &BootOrderItemCount, Index);
            
            if(BootInfoType == 0xFF && BootInfoIndex == 0xFF){
            }
            else if(BootOrderItem[Index].Option != 0xffff)
            {
                Status = gCollectBootInfoProtocol->GetBootInfoByBootOption(BootOrderItem[Index].Option,&pNode); 
                if(!EFI_ERROR(Status))
                {
                    if(pNode->DriverName){
                        PromptStr = HiiGetString( gHiiHandle, gBootTable[j].StrName );
                        SPrint (String, 100, L"%s %s", PromptStr, pNode->DriverName);
                        listbox->PtrTokens[i].Option =  HiiAddString(listbox->ControlData.ControlHandle, String);
                    }
                    else Status = EFI_NOT_FOUND;
                }else Status = EFI_NOT_FOUND;
            }
            else{
                if((Index + 1) < BootOrderItemCount){
                    if(BootOrderItem[Index].Type == BootOrderItem[Index + 1].Type){
                        if(BootOrderItemType == TYPE_DEVICE_ITEM){
                            Status = gCollectBootInfoProtocol->GetBootInfoHeadByBootOption(BootOrderItem[Index + 1].Option,&pNode);
                            if(!EFI_ERROR(Status)){
                                if(pNode->DriverName){
                                    PromptStr = HiiGetString( gHiiHandle, gBootTable[j].StrName );
                                    SPrint (String, 100, L"%s %s", PromptStr, pNode->DriverName);
                                    listbox->PtrTokens[i].Option = HiiAddString(listbox->ControlData.ControlHandle, String);
                                }
                                else Status = EFI_NOT_FOUND;
                            }else Status = EFI_NOT_FOUND;
                        }
                    }
                }
                
                if(pNode == NULL && BootOrderItemType == TYPE_DEVICE_ITEM){
                    Status = gCollectBootInfoProtocol->GetBootInfoByType(BootInfoType,BootInfoIndex,&pNode);
                    if(!EFI_ERROR(Status)){
                        if(!(pNode->BootOptionAttribute.LEM_CDROM || pNode->BootOptionAttribute.LEM_AHCI ||
                                (pNode->BootOptionAttribute.LEM_NVME && !pNode->BootOptionAttribute.LEM_RAID))
                            && pNode->BootOptionNumber == 0xffff
                           )
                              Status = EFI_NOT_FOUND;
                        else if(pNode->DriverName != NULL){
                            PromptStr = HiiGetString( gHiiHandle, gBootTable[j].StrName );
                            SPrint (String, 100, L"%s %s", PromptStr, pNode->DriverName);
                            listbox->PtrTokens[i].Option = HiiAddString(listbox->ControlData.ControlHandle, String);
                        }
                        else Status = EFI_NOT_FOUND;
                    }
                }
            }
            
            if(IfWindowsGuardEnabled()){
                if(pNode != NULL){
                    if(pNode->BootOptionAttribute.LEM_CDROM)
                        Status = EFI_NOT_FOUND;
                }
            }
            
            if(EFI_ERROR(Status))
            {
                listbox->PtrTokens[i].Option = AddStringsToDataBase(listbox->ControlData.ControlHandle, gBootTable[j].StrName); 
            }
        }
        else
        {
            if(BootOrderItem[Index].Option != 0xffff)
            {
            	Status = gCollectBootInfoProtocol->GetBootInfoByBootOption(BootOrderItem[Index].Option,&pNode); 
            	if(!EFI_ERROR(Status) && (pNode->Description))
            	{
            		//PromptStr = HiiGetString( gHiiHandle, gBootTable[j].StrName );
                    SPrint (String, 100, L"%s", pNode->Description);
                    listbox->PtrTokens[i].Option =  HiiAddString(listbox->ControlData.ControlHandle, String);
            	}
            }else{
            	listbox->PtrTokens[i].Option = AddStringsToDataBase(listbox->ControlData.ControlHandle, gBootTable[j].StrName);
            }
        }    
    }
    
    if(popupSel->ControlData.ControlFlags.ControlInteractive)
    {
        popupSel->bInteractive = TRUE;
        popupSel->CallBackKey = popupSel->ControlData.ControlKey;
    }
    // boundary overflow  check
    popupSel->ListBoxCtrl = NULL;
    popupSel->ListBoxEnd = FALSE;
    popupSel->LabelMargin = (UINT8)gControlLeftMargin;

    // We dont have to do Get selection here it is done before we draw a page
    //_PopupSelGetSelection( popupSel );
    SetControlColorsHook(&(popupSel->BGColor), &(popupSel->FGColor), NULL, NULL ,&(popupSel->SelBGColor), &(popupSel->SelFGColor),
                        NULL , &(popupSel->NSelFGColor),NULL,&(popupSel->LabelFGColor) ,
                        &(popupSel->NSelLabelFGColor),NULL ,NULL,NULL, NULL );

#if EXCLUDE_ITEM_DISPLAYED_SUBMENU          
    MemFreePointer( (VOID **)&DefaultBootOrderItem);
#endif

    return EFI_SUCCESS;
}
 
/**
     Procedure:   InitBootOrder
     Description: function to init BootOrder control from boot order variable
     
     @param   BOOTORDER_LISTBOX_DATA *listbox, VOID *data
     
     @retval  EFI_STATUS
**/
EFI_STATUS InitBootOrder( BOOTORDER_LISTBOX_DATA *listbox, VOID *data, CHAR16 *VarName)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT16          i, j, BootOrderItemSize=0;
    UINTN           TempBootOrderItemSize=0;    
    CHAR16          String[100],*PromptStr=NULL,*NameString = NULL;      
    POPUPSEL_DATA   *popupSel = (POPUPSEL_DATA *)listbox;
    BOOT_ORDER_ITEM *BootOrderItem = NULL;
    EFI_IFR_ORDERED_LIST           *IfrOrdList=NULL;
	COLLECT_BOOT_INFO_PROTOCOL     *gCollectBootInfoProtocol =NULL;
	LEM_BOOT_DEVICE_INFO_STRUCT    *pNode = NULL;
	UINT16                         BootInfoType = 0xFF,BootInfoIndex = 0xFF;
	UINT8                          BootOrderItemType = TYPE_BOOT_ORDER_INVALID_ITEM;
	
    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
    if(EFI_ERROR(Status)) return Status; 
    
    String[0] = 0; 
    Status = gControl.Initialize( popupSel, data );
    if (EFI_ERROR(Status))
        return Status;

    popupSel->PopupSelHandle = popupSel->ControlData.ControlHandle;
    popupSel->Title = UefiGetPromptField(popupSel->ControlData.ControlPtr);    
    IfrOrdList = (EFI_IFR_ORDERED_LIST*)popupSel->ControlData.ControlPtr;
    
#if EFI_SPECIFICATION_VERSION >= 0x2000A
    popupSel->ControlData.ControlHelp = IfrOrdList->Question.Header.Help;
#else
    popupSel->ControlData.ControlHelp = IfrOrdList->Help;
#endif

    if( popupSel->PtrTokens != NULL )
        MemFreePointer( (VOID **)&(popupSel->PtrTokens));

    popupSel->ItemCount = 0;
    BootOrderItem = VarGetNvramName( VarName, &gExBootManagerGuid, NULL, &TempBootOrderItemSize );
    BootOrderItemSize = (UINT16)(TempBootOrderItemSize / sizeof(BOOT_ORDER_ITEM));
    
    if (BootOrderItemSize == 0) return Status;
    
    listbox->ItemCount = BootOrderItemSize;
    listbox->PtrTokens = EfiLibAllocatePool( listbox->ItemCount* sizeof(PTRTOKENS));
    pBS->SetMem(listbox->PtrTokens, listbox->ItemCount* sizeof(PTRTOKENS), 0xFF);   //init
    
    for (i=0 ; i<listbox->ItemCount ; i++)
    {
        pNode = NULL;
        Status = EFI_NOT_FOUND;
        BootInfoType = 0xFF;
        BootInfoIndex = 0xFF;
        
        listbox->PtrTokens[i].Value = *(UINT64 *) &BootOrderItem[i]; //pBootOrderItem->        
        for (j=0 ; j<gBootTableCount ; j++)
        {
            if (BootOrderItem[i].Type == gBootTable[j].Type) 
                break;
        }
        
        pBS->SetMem(String, 100, 0);
        
        if(BootOrderItem[i].Catalog){
            if(BootOrderItem[i].Type <= OEM_SATA_PORT15 &&  BootOrderItem[i].Type >= OEM_SATA_PORT0){
                BootInfoType = LEM_Sata;
                BootInfoIndex = BootOrderItem[i].Type - OEM_SATA_PORT0;
            }
            if(BootOrderItem[i].Type <= VMD_16 &&  BootOrderItem[i].Type >= VMD_01){
                BootInfoType = LEM_VMD;
                BootInfoIndex = BootOrderItem[i].Type - VMD_01;
            }
            if(BootOrderItem[i].Type <= PCIE_SLOT_31 &&  BootOrderItem[i].Type >= PCIE_SLOT_00){
                BootInfoType = BootOrderItem[i].Type - PCIE_SLOT_00 + LEM_PCIESlot0;
                BootInfoIndex = 0;
            }
            //if(BootOrderItem[i].Type <= NETWORK_16 &&  BootOrderItem[i].Type >= NETWORK_01){
            //    BootInfoType = LEM_Network;
            //    BootInfoIndex = BootOrderItem[i].Type - NETWORK_01;
            //}
            
            BootOrderItemType = GetBootOrderCatalogItemType(BootOrderItem, &BootOrderItemSize, i);
            
            if(BootInfoType == 0xFF && BootInfoIndex == 0xFF){
            }
            else if(BootOrderItem[i].Option != 0xffff)
            {
                Status = gCollectBootInfoProtocol->GetBootInfoByBootOption(BootOrderItem[i].Option,&pNode); 
                if(!EFI_ERROR(Status))
                {
                    if(pNode->DriverName){
                        PromptStr = HiiGetString( gHiiHandle, gBootTable[j].StrName );
                        SPrint (String, 100, L"%s %s", PromptStr, pNode->DriverName);
                        listbox->PtrTokens[i].Option =  HiiAddString(listbox->ControlData.ControlHandle, String);
                    }
                    else Status = EFI_NOT_FOUND;
                }else Status = EFI_NOT_FOUND;
            }
            else{
                if((i + 1) < BootOrderItemSize){
                    if(BootOrderItem[i].Type == BootOrderItem[i + 1].Type){
                        if(BootOrderItemType == TYPE_DEVICE_ITEM){
                            Status = gCollectBootInfoProtocol->GetBootInfoHeadByBootOption(BootOrderItem[i + 1].Option,&pNode);
                            if(!EFI_ERROR(Status)){
                                if(pNode->DriverName){
                                    PromptStr = HiiGetString( gHiiHandle, gBootTable[j].StrName );
                                    SPrint (String, 100, L"%s %s", PromptStr, pNode->DriverName);
                                    listbox->PtrTokens[i].Option = HiiAddString(listbox->ControlData.ControlHandle, String);
                                }
                                else Status = EFI_NOT_FOUND;
                            }else Status = EFI_NOT_FOUND;
                        }
                    }
                }
                
                if(pNode == NULL && BootOrderItemType == TYPE_DEVICE_ITEM){
                    Status = gCollectBootInfoProtocol->GetBootInfoByType(BootInfoType,BootInfoIndex,&pNode);
                    if(!EFI_ERROR(Status)){
                        LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] BootOptionAttribute %x \n",pNode->BootOptionAttribute.LBootOptionAtt));
                        
                        if(!(pNode->BootOptionAttribute.LEM_CDROM || pNode->BootOptionAttribute.LEM_AHCI ||
                                (pNode->BootOptionAttribute.LEM_NVME && !pNode->BootOptionAttribute.LEM_RAID))
                            && pNode->BootOptionNumber == 0xffff
                           )
                              Status = EFI_NOT_FOUND;
                        else if(pNode->DriverName != NULL){
                            PromptStr = HiiGetString( gHiiHandle, gBootTable[j].StrName );
                            SPrint (String, 100, L"%s %s", PromptStr, pNode->DriverName);
                            listbox->PtrTokens[i].Option = HiiAddString(listbox->ControlData.ControlHandle, String);
                        }
                        else Status = EFI_NOT_FOUND;
                    }
                }
            }
            
            if(IfWindowsGuardEnabled()){
                if(pNode != NULL){
                    if(pNode->BootOptionAttribute.LEM_CDROM)
                        Status = EFI_NOT_FOUND;
                }
            }
            
            if(EFI_ERROR(Status))
            {
                listbox->PtrTokens[i].Option = AddStringsToDataBase(listbox->ControlData.ControlHandle, gBootTable[j].StrName); 
            }
        }
        
        else
        {
            if(BootOrderItem[i].Option != 0xffff)
            {
            	Status = gCollectBootInfoProtocol->GetBootInfoByBootOption(BootOrderItem[i].Option,&pNode); 
                if(!EFI_ERROR(Status) && (pNode->Description))
            	{
            		//PromptStr = HiiGetString( gHiiHandle, gBootTable[j].StrName );
                    SPrint (String, 100, L"%s", pNode->Description);
                    listbox->PtrTokens[i].Option =  HiiAddString(listbox->ControlData.ControlHandle, String);
            	}
            }else{
            	listbox->PtrTokens[i].Option = AddStringsToDataBase(listbox->ControlData.ControlHandle, gBootTable[j].StrName);
            }
        }
    } 
    
    if(popupSel->ControlData.ControlFlags.ControlInteractive)
    {
        popupSel->bInteractive = TRUE;
        popupSel->CallBackKey = popupSel->ControlData.ControlKey;
    }

    // boundary overflow  check
    popupSel->ListBoxCtrl = NULL;
    popupSel->ListBoxEnd = FALSE;
    popupSel->LabelMargin = (UINT8)gControlLeftMargin;

    // Backup point
    switch (listbox->Style)
    {
        case OEM_EX_PRIMAYR_BOOT_ORDER_MODE:
            gPrimaryBrdListbox = listbox;
            break;
        case OEM_EX_ERROR_BOOT_ORDER_MODE:
            gErrorBrdListbox = listbox;
            break;
        case OEM_EX_AUTO_BOOT_ORDER_MODE:
            gAutoBrdListbox = listbox;
            break;
        case OEM_EX_MANUFACTURE_BOOT_ORDER_MODE:
            gManufactureBrdListbox = listbox;
            break;
    }
    // We dont have to do Get selection here it is done before we draw a page
    //_PopupSelGetSelection( popupSel );
    SetControlColorsHook(&(popupSel->BGColor), &(popupSel->FGColor), NULL, NULL ,&(popupSel->SelBGColor), &(popupSel->SelFGColor),
                            NULL , &(popupSel->NSelFGColor),NULL,&(popupSel->LabelFGColor) ,
                            &(popupSel->NSelLabelFGColor),NULL ,NULL,NULL, NULL );
    return EFI_SUCCESS;
}

#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT
#else
 
/**
     Procedure:   OEMStyleInit
     Description: Function to initialize style
     
     @param   
     
     @retval 
**/
VOID    OEMStyleInit( VOID )
{
    UINT16 i=0;

    for(i=0; gTseControlMap[i].ControlType != CONTROL_TYPE_NULL;i++)
    {
        if(gTseControlMap[i].ControlType == CONTROL_TYPE_ORDERED_LIST)
        {
            gTseControlMap[i].ControlMethods = (CONTROL_METHODS*)&gBootOrdListBox;
            break ;
        }
    }
}
 
/**
     Procedure:   OverRideStyleFrameHandleKey
     Description: Function to handle action key
     
     @param   FRAME_DATA *frame, EFI_INPUT_KEY Key
     
     @retval EFI_STATUS
**/
EFI_STATUS OEMStyleFrameHandleKey( FRAME_DATA *frame, EFI_INPUT_KEY Key )
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINT8 sel = 0 ;
     PAGE_DATA *Page ;
    UINT16 Index = 0;
    CONTROL_DATA *control=NULL ;
    CHAR16 *text1 = NULL, *legend = NULL, *OldPassword=NULL, *NewPassword=NULL, *ConfirmPassword=NULL ;
    UINT16  PageFormID ;
    BOOLEAN  CompleteRedraw = FALSE;
    

    Page = gApp->PageList[gApp->CurrentPage];
    PageFormID = Page->PageData.PageFormID ;

    if ( frame->ControlCount == 0 )
        return Status;

    if(frame->CurrentControl == FRAME_NONE_FOCUSED) frame->CurrentControl = 0;

    control = frame->ControlList[frame->CurrentControl];

    //Active Sub Page being displayed?
    if(Page->PageData.PageParentID > 0 )
    {
        if(CompleteRedraw==TRUE)
        {
            gApp->CompleteRedraw = CompleteRedraw;
            gApp->OnRedraw = SUBMENU_COMPLETE_REDRAW;
            Status = EFI_SUCCESS;
        }
    } 
    return Status ;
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
