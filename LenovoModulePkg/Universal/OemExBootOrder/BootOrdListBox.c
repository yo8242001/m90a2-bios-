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
// $Header:\LenovoPkg\Universal\OemExBootOrder\BootOrdlistbox.c   2012/10/24 14:37   Cathyzhou $
//
// $Revision: 1 $
//
// $Date:2012/10/24 14:37  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\OemExBootOrder\BootOrdlistbox.c $
// 
// 1. 2012/10/24 14:37	CathyZhou
//
//**********************************************************************
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: BootOrdlistbox.c
//
// Description: C file for code to boot sequence display and boot
//		
//<AMI_FHDR_END>
//**********************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include "token.h"
#include "minisetup.h"
#include "setupdata.h"
#include "Bootordlistbox.h"
#include "build\autoid.h"
#include "OemExBootOrder.h"
#include "Guid\OemExBootOrderGuid.h"
#include <protocol\blockio.h>
#include <Library\OEMEMLib.h>


#if TSE_CLANG_SUPPORT
#define HiiGetString TseHiiGetString
#endif

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------
extern EFI_STATUS InitBootOrder( BOOTORDER_LISTBOX_DATA *listbox, VOID *data, CHAR16 *VarName);
extern EFI_STATUS InitDisabledBootOrder( BOOTORDER_LISTBOX_DATA *listbox, VOID *data, CHAR16 *VarName);
extern VOID RemoveUefiFromString(CHAR16 *String);
//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

extern UINT16 gExcludeType=0;
extern UINT16 gGroupCount=0;
//LEM_20160125_CZ_WindowsBootManagerunderExcluded Start 
extern BOOT_TABLE_STRUCT gBootTable[];
extern UINTN gBootTableCount;
//LEM_20160125_CZ_WindowsBootManagerunderExcluded End 
UINT16 gActionUp=0;
UINT16 gPreviousStyle=0;
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR start
UINT16   gPreHeight = 0;  //include display height
UINT16   gPreCount = 0; //inculde enable device count
BOOLEAN  Scrollbar = FALSE;
BOOLEAN  ExclScrollbar = FALSE;
BOOLEAN  InclScrollbar = FALSE;

#define  MAX_IN_HEIGHT  0xE
#define  MAX_EX_HEIGHT  0x6

//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR end
BOOTORDER_LISTBOX_METHODS gBootOrdListBox =
{
    BootOrdListBoxCreate,
    BootOrdListBoxDestroy,
    BootOrdListBoxInitialize,
    BootOrdListBoxDraw,
    BootOrdListBoxHandleAction,
    BootOrdListBoxSetCallback,
    BootOrdListBoxSetFocus,
    BootOrdListBoxSetPosition,
    BootOrdListBoxSetDimensions,
    BootOrdListBoxSetAttributes,
    BootOrdListBoxGetControlHeight
};
 
/**
    Procedure:   EstimateDrawScrollbar
    Description: Function to estimate if draw the scrollbar or not, and init first
                 and last sel.
                 
    @param LISTBOX_DATA *listbox
    
    @retval 
**/
VOID EstimateDrawScrollbar(BOOTORDER_LISTBOX_DATA *listbox)
{
    UINT16           i;
    UINT16           HidItemCount = 0;
    BOOT_ORDER_ITEM* Value=NULL;
	

    for(i=0;i<listbox->ItemCount;i++)
    {
        Value = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value;
        if(Value->Hidden == TRUE)
            HidItemCount++;
    }
    listbox->HiddenItemCount = HidItemCount;
    switch(listbox->Style)
    {
        case OEM_EX_PRIMAYR_BOOT_ORDER_MODE:
        case OEM_EX_ERROR_BOOT_ORDER_MODE:
        case OEM_EX_AUTO_BOOT_ORDER_MODE:
        case OEM_EX_MANUFACTURE_BOOT_ORDER_MODE:            
	        gPreCount = listbox->ItemCount - listbox->HiddenItemCount;
            break;   
        case OEM_EX_EXCLUDE_PRIMARY_BOOT_ORDER_MODE:
        case OEM_EX_EXCLUDE_ERROR_BOOT_ORDER_MODE:
        case OEM_EX_EXCLUDE_AUTO_BOOT_ORDER_MODE:
        case OEM_EX_EXCLUDE_MANUFACTURE_BOOT_ORDER_MODE:
	        if((gPreCount + listbox->ItemCount - listbox->HiddenItemCount)>0x14)
                Scrollbar = TRUE ;
            break;            
    }
    listbox->FirstVisibleSel = 0;
    listbox->LastVisibleSel = 0;
	SetControlColorsHook(NULL, NULL, NULL, NULL ,NULL, NULL,
		              NULL , NULL,NULL, NULL,	NULL,NULL ,NULL,
			 	&(listbox->FGColor),&(listbox->BGColor));
}

//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR end
/**
    Procedure:   CountItemGroup
    Description: This function Count all item in same group 
                 
    @param    BOOTORDER_LISTBOX_DATA *listbox - the boot order list
              UINT16 FirstItem - the item that be selected that will be count it's count
              UINT16 *GroupType - the group type that will be count when it not null
    
    @retval  UINT16 Count - the count of the input group   
**/
UINT16 CountItemGroup (BOOTORDER_LISTBOX_DATA *listbox, UINT16 FirstItem, UINT16 *GroupType)
{    
    BOOT_ORDER_ITEM  *BtItem=NULL;
    UINT16           Index, Count=1;
    UINT16           TempGroupType;
        
    // Get current focus type
    if ((*GroupType == 0) || (GroupType == NULL))
    {
        BtItem = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[FirstItem].Value;
        if (BtItem->Catalog == 1)
            TempGroupType = TYPE_CATALOG_ITEM;
        else if (BtItem->Group == 1)
            TempGroupType = TYPE_GROUP_ITEM;
        else if (BtItem->Device == 1)
            TempGroupType = TYPE_DEVICE_ITEM;
    }
    else
        TempGroupType = *GroupType;
    
    if ((GroupType != NULL) && (*GroupType == 0))
        *GroupType = TempGroupType;
    
    if (TempGroupType != TYPE_CATALOG_ITEM) return Count;

    // Count now focus group
    for (Index = FirstItem+1 ; Index < listbox->ItemCount; Index++)
    {
        BtItem = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[Index].Value;
        
        //if (TempGroupType == TYPE_CATALOG_ITEM)
        if (BtItem->Catalog == 1) break;

        //if (TempGroupType == TYPE_GROUP_ITEM)
        //    if ((BtItem->Catalog == 1) || (BtItem->Group == 1))
        //        break;

        Count++;
    }

    //if ((GroupType != NULL) && (*GroupType == 0))
    //    *GroupType = TempGroupType;

    return Count;
}
 
/**
    Procedure:   MoveItemGroup
    Description: This function move changeindex item up or down .
                 
    @param    BOOTORDER_LISTBOX_DATA *listbox - the boot order list
              UINT16 ChangeIndex - the index of the moved item
              UINT16 SelectCount - select group count
    @retval  UINT16 Count - the count of the input group   
**/
EFI_STATUS MoveItemGroup(BOOTORDER_LISTBOX_DATA *listbox, UINT16 ChangeIndex, UINT16 SelectCount)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINT16     LowIndex, HighIndex;
    UINT16     LowItemCount, HighItemCount, HiddenItemCount;
    UINT16     i;
    BOOLEAN    MoveUp=FALSE;
    PTRTOKENS  *PtrTokens = EfiLibAllocatePool( listbox->ItemCount * sizeof(PTRTOKENS) );

    // Check select item group are move up or down.
    if (listbox->Sel > ChangeIndex)
    {
        MoveUp = TRUE;
        LowIndex = ChangeIndex;
        HighIndex = listbox->Sel;
        LowItemCount = listbox->Sel - ChangeIndex;
        HighItemCount = SelectCount;        
    }
    else
    {
        UINT16 GroupType=0;
        
        MoveUp = FALSE;
        LowIndex = listbox->Sel;
        HighIndex = ChangeIndex;
        LowItemCount = SelectCount;
        HighItemCount = CountItemGroup(listbox, HighIndex, &GroupType);                
    }
    HiddenItemCount = HighIndex - LowIndex - LowItemCount;

    // Move Select item
    for (i = 0 ; i < LowItemCount+HighItemCount+HiddenItemCount ; i++)
    {
        if (i < LowItemCount)
            PtrTokens[i] = listbox->PtrTokens[LowIndex+i];
            
        if (i < HighItemCount+HiddenItemCount)
        {
            listbox->PtrTokens[LowIndex+i] = \
                listbox->PtrTokens[LowIndex+LowItemCount+i];
        }
        else
        {
            listbox->PtrTokens[LowIndex+i] = \
                PtrTokens[i-(HighItemCount+HiddenItemCount)];
        }
    }

    // Change Select focus
    if (MoveUp)
        listbox->Sel = ChangeIndex;
    else
        listbox->Sel = listbox->Sel+HighItemCount+HiddenItemCount;
    
    MemFreePointer((VOID**)&PtrTokens);
    
    return Status;
}

/**
    Procedure:   ShiftGroupBootItem
    Description: This function shift the select item up or down 
                 
    @param  BOOTORDER_LISTBOX_DATA *listbox - the boot order list
            UINT8 bShiftUp - if up the flag is true also is false
   
    @retval  UINT16 Count - the count of the input group   
**/
EFI_STATUS ShiftGroupBootItem(BOOTORDER_LISTBOX_DATA *listbox, UINT8 bShiftUp)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;    
    UINT16     Index= 0, n=0, j=0,i=0;
    UINT16     SelectCount=0;
    UINT16     CurrentSelectType=0;
    BOOT_ORDER_ITEM *BtItem=NULL;
    BOOLEAN    FoundIndex=FALSE, BreakLoop=FALSE;
    
    if (bShiftUp == TRUE)
    {                
        if ((INTN)listbox->Sel-1 < 0 ) return Status;
        // Check sub item number
        SelectCount = CountItemGroup(listbox, listbox->Sel, &CurrentSelectType);

        FoundIndex = FALSE;

        // Find next index
        for (Index = listbox->Sel-1 ; (INT16)Index >= 0 ; Index--)
        {
            BtItem = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[Index].Value;
            if (BtItem->Hidden == TRUE) continue;

            switch (CurrentSelectType)
            {
                case TYPE_CATALOG_ITEM:
                    if (BtItem->Catalog == 1) FoundIndex = TRUE;
                    break;
                case TYPE_GROUP_ITEM:
                    if (BtItem->Catalog == 1) BreakLoop = TRUE;
                    if (BtItem->Group == 1) FoundIndex = TRUE;
                    break;
                case TYPE_DEVICE_ITEM:
                    return Status;
            }
            
            if ((Index == 0) || (FoundIndex == TRUE) || (BreakLoop == TRUE)) break;
        }
        // Don't find item
        if (FoundIndex == FALSE) return Status;
        
        MoveItemGroup(listbox, Index, SelectCount);
    }
    else
    {        
        if ( (INTN)(listbox->Sel) >= listbox->ItemCount - 1 )
            return Status;
        // Check sub item number
        SelectCount = CountItemGroup(listbox, listbox->Sel, &CurrentSelectType);

        FoundIndex = FALSE;

        // Find next index
        for (Index = listbox->Sel+SelectCount ; Index < listbox->ItemCount ; Index++)
        {
            BtItem = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[Index].Value;
            if (BtItem->Hidden == TRUE) continue;

            switch (CurrentSelectType)
            {
                case TYPE_CATALOG_ITEM:
                    if (BtItem->Catalog == 1) FoundIndex = TRUE;
                    break;
                case TYPE_GROUP_ITEM:
                    if (BtItem->Catalog == 1) BreakLoop = TRUE;
                    if (BtItem->Group == 1) FoundIndex = TRUE;
                    break;
                case TYPE_DEVICE_ITEM:
                    return Status;
            }
            
            if ((FoundIndex == TRUE) || (BreakLoop == TRUE)) break;
        }
        // Don't find item
        if (FoundIndex == FALSE) return Status;
        
        MoveItemGroup(listbox, Index, SelectCount);
    }
    return Status;
}
 
/**
    Procedure:   MoveSelectBar
    Description: This function Move Select bar . 
                 
    @param BOOTORDER_LISTBOX_DATA *listbox - the boot order lis
           UINT8 bShiftUp - if up the flag is true also is false
   
    @retval  
**/
EFI_STATUS MoveSelectBar(BOOTORDER_LISTBOX_DATA *listbox, UINT8 bShiftUp)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINT16 Index;
    BOOT_ORDER_ITEM *BtItem=NULL;
    
    if (bShiftUp)
    {
        if ((INTN)listbox->Sel-1 < 0 )
        {
            return Status;
        }
        // Move Up
        BtItem = ((BOOT_ORDER_ITEM*)&listbox->PtrTokens[listbox->Sel-1].Value);

        if (BtItem->Hidden == 1)
        {
            // Find next display item
            for(Index = listbox->Sel-1; (INT16)Index >= 0 ; Index--)
            {
                BtItem = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[Index].Value;
                if( BtItem->Hidden == 0)
                {
                    listbox->Sel = Index;
                    Status = EFI_SUCCESS;
                    break;
                }
            }
        }
        else
        {
            listbox->Sel--;
            Status = EFI_SUCCESS;
        }
    }
    else
    {        
        if ( (INTN)(listbox->Sel) >= listbox->ItemCount - 1 )
                return Status;
        // Move down
        BtItem = ((BOOT_ORDER_ITEM*)&listbox->PtrTokens[listbox->Sel+1].Value);

        if (BtItem->Hidden == 1)
        {            
            // Find next display item
            for(Index = listbox->Sel+1; Index < listbox->ItemCount; Index++)
            {
                BtItem = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[Index].Value;
                if( BtItem->Hidden == 0)
                {
                    listbox->Sel = Index;                    
                    Status = EFI_SUCCESS;
                    break;
                }
            }
        }
        else
        {
            listbox->Sel++;
            Status = EFI_SUCCESS;
        }
    }
    
    return Status;
}
 
/**
    Procedure:   ExpandGroup
    Description: This function Expand or Collapse select item . 
                 
    @param BOOTORDER_LISTBOX_DATA *listbox - the boot order list
           BOOLEAN Expand - if Expand the flag is true also is false
 
    @retval  
**/
EFI_STATUS ExpandGroup(BOOTORDER_LISTBOX_DATA *listbox, BOOLEAN Expand)
{
    EFI_STATUS Status = EFI_SUCCESS;    
    BOOT_ORDER_ITEM *BtItem=NULL;    
    UINT16 CurrentSelectType=0;
    UINT16 Index;
    UINT16 ItemCount = 0;
    BOOLEAN Hidden, BreakLoop;

    BreakLoop = FALSE;

    // Get Current select item type    
    ItemCount = CountItemGroup(listbox, listbox->Sel, &CurrentSelectType);

    if(CurrentSelectType == TYPE_DEVICE_ITEM || CurrentSelectType == TYPE_GROUP_ITEM ) return Status;
    if(ItemCount == 1) return Status;
    
    BtItem = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[listbox->Sel].Value;

    if(BtItem->Expand == Expand) return Status;

    BtItem->Expand = Expand;
    
    if (Expand)
        Hidden = FALSE;
    else
        Hidden = TRUE;
    
    // Find next index
    for(Index = listbox->Sel+1 ; Index < listbox->ItemCount ; Index++)
    {
        BtItem = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[Index].Value;
        
        if (BtItem->Catalog == 1)
            break;
        if (BtItem->Group == 1) 
        {
            BtItem->Expand = Expand;
            BtItem->Hidden = Hidden;
        }
        if (BtItem->Device == 1) 
        {
            BtItem->Expand = Expand;
            BtItem->Hidden = Hidden;
        }
    }
    
    return Status;
}
 
/**
    Procedure:   ChangeFocusNext
    Description: This function change the select item to the next. 
                 
    @param BOOTORDER_LISTBOX_DATA *listbox - the boot order list
    
    @retval  
**/
EFI_STATUS ChangeFocusNext(BOOTORDER_LISTBOX_DATA *listbox)
{    
    EFI_STATUS Status = EFI_UNSUPPORTED;    
    BOOT_ORDER_ITEM *BtItem=NULL;
    BOOLEAN FoundSel=FALSE;
    UINT16 i;
    
    for (i=listbox->Sel+1 ; i<listbox->ItemCount ; i++)
    {
        BtItem = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value;
        if (BtItem->Hidden == FALSE)
        {
            listbox->Sel = i;
            return EFI_SUCCESS;
        }
    }
    for ((INT16)i=listbox->Sel-1 ; (INT16)i>=0 ; i--)
    {        
        BtItem = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value;
        if (BtItem->Hidden == FALSE)
        {
            listbox->Sel = i;
            return EFI_SUCCESS;
        }
    }
    if (Status != EFI_SUCCESS) 
        listbox->ControlFocus = FALSE;
    return Status;
}
 
/**
    Procedure:   MoveItemToExclude
    Description: This function set the select item to disable.
                 
    @param BOOTORDER_LISTBOX_DATA *listbox - the boot order list
    
    @retval  
**/
EFI_STATUS MoveItemToExclude(BOOTORDER_LISTBOX_DATA *listbox)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    BOOT_ORDER_ITEM *BtItem=NULL;
    UINT16 i=0, GroupType=0;
    static UINT16 BootOrderMode=0, ExcludeBootOrderMode=0;
        
    BtItem = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[listbox->Sel].Value;

    if (BtItem->Catalog != 1) return Status;


    switch (listbox->Style)
    {
        case OEM_EX_PRIMAYR_BOOT_ORDER_MODE:
        case OEM_EX_EXCLUDE_PRIMARY_BOOT_ORDER_MODE:
        case OEM_EX_ERROR_BOOT_ORDER_MODE:
        case OEM_EX_EXCLUDE_ERROR_BOOT_ORDER_MODE:
        case OEM_EX_AUTO_BOOT_ORDER_MODE:
        case OEM_EX_EXCLUDE_AUTO_BOOT_ORDER_MODE:
        case OEM_EX_MANUFACTURE_BOOT_ORDER_MODE:
        case OEM_EX_EXCLUDE_MANUFACTURE_BOOT_ORDER_MODE:
        {
            gPreviousStyle = listbox->Style;        
            gExcludeType = BtItem->Type;
            BtItem->Enable = FALSE;
            BtItem->Hidden = TRUE;
            GroupType =0;
            gGroupCount = CountItemGroup(listbox, listbox->Sel, &GroupType);
            for (i=1 ; i<gGroupCount ; i++)
            {
                BtItem = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[listbox->Sel+i].Value;
                BtItem->Enable = FALSE;
                BtItem->Hidden = TRUE;
            }
            ChangeFocusNext(listbox);
            Status = EFI_SUCCESS;
            
        }
            break;
    }
    
    return Status;
}
 
/**
    Procedure:   TrimThisStr
    Description: Function used Trim off the leading and trailing characters c
    
    @param IN OUT CHAR16 *str, IN CHAR16 CharC
    
    @retval  
**/
VOID TrimThisStr (IN OUT CHAR16 *str, IN CHAR16 CharC)
{
  CHAR16  *p1;
  CHAR16  *p2;

  if (*str == 0) {
    return;
  }

  //
  // Trim off the leading and trailing characters c
  //
  for (p1 = str; *p1 && *p1 == CharC; p1++) {
    ;
  }

  p2 = str;
  if (p2 == p1) {
    while (*p1) {
      p2++;
      p1++;
    }
  } else {
    while (*p1) {
    *p2 = *p1;
    p1++;
    p2++;
    }
    *p2 = 0;
  }


  for (p1 = str + EfiStrLen(str) - 1; p1 >= str && *p1 == CharC; p1--) {
    ;
  }
  if  (p1 !=  str + EfiStrLen(str) - 1) {
    *(p1 + 1) = 0;
  }
}
 
/**
    Procedure:   _BootOrdListMultiLIneDraw
    Description: Function used to draw the Boot Ordered list box
    
    @param BOOTORDER_LISTBOX_DATA *listbox
    
    @retval  
**/
EFI_STATUS _BootOrdListMultiLIneDraw(BOOTORDER_LISTBOX_DATA *listbox)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT8 BGColor, FGColor;
    UINT16 i,Len, pos=0;
    UINT16 SelCount =0, ItemCount=0, GroupType=0;
    CHAR16 *text1=NULL, *text=NULL;
    CHAR16 FrontChar;
    CHAR16 s[2]= L" ";
    BOOT_ORDER_ITEM* Value=NULL;
    UINTN Indent;
    UINT8 ExpandFalg = 1;
//LEM_D20150828_CZ_NetworkExcludeHang Start		
    UINT16           HidItemCount = 0;
//LEM_D20150828_CZ_NetworkExcludeHang End		
    UINT8 SelBGColor = listbox->BGColor ;
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR start
	UINTN    Index;
	UINT32   FirstLine = 0, LastLine = 0;
	CHAR16	 ArrUp[2]={{GEOMETRICSHAPE_UP_TRIANGLE},{0x0000}},ArrDown[2]={{GEOMETRICSHAPE_DOWN_TRIANGLE},{0x0000}},ScrlSel[2]={{BLOCKELEMENT_FULL_BLOCK/*L'N'*/},{0x0000}},ScrlNSel[2]={{BLOCKELEMENT_LIGHT_SHADE/*L'S'*/},{0x0000}};
    UINT16   j=0,First=0,Last=0;
    BOOLEAN  ScrollbarFlag = FALSE;
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR end
//LEM_20160125_CZ_WindowsBootManagerunderExcluded Start    
    UINT16   k=0;
    CHAR16   *PromptStr=NULL;
//LEM_20160125_CZ_WindowsBootManagerunderExcluded End   
    if (Status != EFI_SUCCESS)
        return Status;

        //Draw the list box alone if the control is active
    if(  listbox->ListBoxCtrl != NULL)
    {
        gListBox.Draw( listbox->ListBoxCtrl );
    }
    else
    {
        // check conditional
        if( listbox->ControlData.ControlConditionalPtr != 0x0)
        {
            switch( CheckControlCondition( &listbox->ControlData ) )
            {
                case COND_NONE:
                    break;
                case COND_GRAYOUT:
                    Status = EFI_WARN_WRITE_FAILURE;
                    FGColor = CONTROL_GRAYOUT_COLOR;
                    break;
                default:
                    return EFI_UNSUPPORTED;
                    break;
            }
        }
        
        if ((gExcludeType != 0) && ((gPreviousStyle != listbox->Style)))
        {
            for(i=0; i<listbox->ItemCount; i++)
            {
                Value = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value;
                if(Value->Type == gExcludeType && Value->Catalog)
                {
                    ExpandFalg = Value->Expand;
                    Value->Enable = TRUE;
                    Value->Hidden = FALSE;
                }
            }
            //LEM_DEBUG (( DEBUG_VERBOSE, "  ExpandFalg = %x \n",ExpandFalg));
            for(i=0; i<listbox->ItemCount; i++)
            {
                Value = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value;
             
                if(Value->Type == gExcludeType && !Value->Catalog && ExpandFalg)
                {
                    Value->Enable = TRUE;
                    Value->Hidden = FALSE;
                }
                if(Value->Type == gExcludeType && !Value->Catalog && !ExpandFalg)
                {
                    Value->Enable = TRUE;
                    Value->Hidden = TRUE;
                }
            }
        }
        
        if ((gPreviousStyle != 0) && (gExcludeType != 0))
        {
            if (gPreviousStyle != listbox->Style)
            {
                gPreviousStyle = 0;
                gExcludeType = 0;   
                gGroupCount = 0;
            }
        }

        if ((listbox->ControlFocus == TRUE) && ((gPreviousStyle != listbox->Style)))
        {
            switch (gActionUp)
            {
                case ACTION_UP:
                    for (i=listbox->ItemCount-1 ; (INT16)i>0 ; i--)
                    {
                        Value = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value;
                        if (Value->Hidden != 1) break;
                    }
                    listbox->Sel = i;
                    break;
                case ACTION_DOWN:                    
                    for (i=0 ; i<listbox->ItemCount-1 ; i++)
                    {
                        Value = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value;
                        if (Value->Hidden != 1) break;
                    }
                    listbox->Sel = i;
                    break;
            }
            gActionUp = 0;
            gPreviousStyle = 0;
        }
//LEM_D201140226_ZJ_SataDeviceChangePortError   Start
        if((listbox->Height == 0)&&(gPreviousStyle != listbox->Style))
        {
            listbox->Sel = 0;
            listbox->FirstVisibleSel = 0;
        }
//LEM_D201140226_ZJ_SataDeviceChangePortError   end
        SelCount = CountItemGroup (listbox, listbox->Sel, &GroupType);
        if (listbox->ControlFocus == FALSE)
            listbox->EditMode = 0;

//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR start
	    // check if we need to use do scrollbar
        switch(listbox->Style)
        {
            case OEM_EX_PRIMAYR_BOOT_ORDER_MODE:
            case OEM_EX_ERROR_BOOT_ORDER_MODE:
            case OEM_EX_AUTO_BOOT_ORDER_MODE:
            case OEM_EX_MANUFACTURE_BOOT_ORDER_MODE:
                if(InclScrollbar) ScrollbarFlag = TRUE;
//LEM_D201140226_ZJ_SataDeviceChangePortError   Start
                if(!InclScrollbar && gPreviousStyle != listbox->Style)
                    listbox->FirstVisibleSel = 0; 
//LEM_D201140226_ZJ_SataDeviceChangePortError   end
                break;
            case OEM_EX_EXCLUDE_PRIMARY_BOOT_ORDER_MODE:
            case OEM_EX_EXCLUDE_ERROR_BOOT_ORDER_MODE:
            case OEM_EX_EXCLUDE_AUTO_BOOT_ORDER_MODE:
            case OEM_EX_EXCLUDE_MANUFACTURE_BOOT_ORDER_MODE:
                if(ExclScrollbar) ScrollbarFlag = TRUE;
                break;
        }
        
	    if(ScrollbarFlag)
	    {
            if( listbox->Sel < listbox->FirstVisibleSel)
		    {
                for(i=listbox->Sel; i< listbox->ItemCount; i++)
                {
                    if (((BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value)->Hidden == 1 )
                        continue;
                    else
                    {
                        j++;
                        if(j >= listbox->Height)
                            break;
                    }
                }
                listbox->FirstVisibleSel = listbox->Sel;
                listbox->LastVisibleSel = i;
		     }

            else if(listbox->Sel > listbox->LastVisibleSel )
            {
                for(i=listbox->Sel; i>0 ; i--)
                {
                    if (((BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value)->Hidden == 1 )
                        continue;
                    else
                    {
                        j++;
                        if(j >= listbox->Height)
                            break;
                    }
                }
                listbox->FirstVisibleSel = i;
			    listbox->LastVisibleSel = listbox->Sel;
            }

            // draw the scrollbar
       	    DrawStringWithAttribute( listbox->Left + listbox->Width -1 , listbox->Top, ArrUp, 
		                            listbox->FGColor | listbox->BGColor );
		
		    DrawStringWithAttribute( listbox->Left+ listbox->Width -1, listbox->Top + listbox->Height-1, ArrDown, 
					                             listbox->FGColor | listbox->BGColor );

            for(i=0; i< listbox->ItemCount; i++)
            {
                if (((BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value)->Hidden == 1 )
                    continue;
                if( i== listbox->FirstVisibleSel) break;
                    First++;
            }
            for(i=0; i< listbox->ItemCount; i++)
            {
                if (((BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value)->Hidden == 1 )
                    continue;
                if( i== listbox->LastVisibleSel) break;
                    Last++;
            }
//LEM_D20150828_CZ_NetworkExcludeHang Start						
            for(i=0;i<listbox->ItemCount;i++)
            {
                Value = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value;
                if(Value->Hidden == TRUE)
                    HidItemCount++;
            }
            listbox->HiddenItemCount = HidItemCount;
//LEM_D20150828_CZ_NetworkExcludeHang End	           
	    FirstLine = ((listbox->Height-1)* First/(listbox->ItemCount-listbox->HiddenItemCount) )+ listbox->Top+1;
	 
	        LastLine  = ((listbox->Height-1)* Last/(listbox->ItemCount-listbox->HiddenItemCount) )+ listbox->Top+1;
		    for(Index = (listbox->Top + 1); Index < (UINTN)(listbox->Top + listbox->Height-1) ;Index++)
		    {
                if( (Index >= FirstLine) && (Index < LastLine))
                    DrawStringWithAttribute( listbox->Left+ listbox->Width-1, Index, ScrlSel, 
                                        listbox->FGColor | listbox->BGColor );
	            else
                    DrawStringWithAttribute( listbox->Left+ listbox->Width-1, Index, ScrlNSel, 
                                        listbox->FGColor | listbox->BGColor );
		    }
        }

        if((!InclScrollbar)&&(!ExclScrollbar))
            listbox->FirstVisibleSel = 0;
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR end

        //Draw Items
//[MOD]LEM_D20120921_ZJ_DRAWSCROLLBAR start
//        for(i=0; i<listbox->ItemCount; i++)
        for(i=listbox->FirstVisibleSel; i<listbox->ItemCount; i++)
        {
//[MOD]LEM_D20120921_ZJ_DRAWSCROLLBAR end
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR start
            if(InclScrollbar||ExclScrollbar)
                if(pos >= listbox->Height)  break;
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR end
            // DO NOT display hidden items...
            if (((BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value)->Hidden == 1 )
                continue;
            
            // Initial items 
            Indent = 0 ;
            GroupType = 0;
            ItemCount = CountItemGroup (listbox, i, &GroupType);
            Value = (BOOT_ORDER_ITEM*) &listbox->PtrTokens[i].Value ;

            text1 = HiiGetString( listbox->PopupSelHandle, listbox->PtrTokens[i].Option);
//LEM_20160125_CZ_WindowsBootManagerunderExcluded Start             
            if(Value->Type == 0xFFFF) continue;	//Invalid
            if (Value->Catalog == 1 ){
                for (k=0 ; k<gBootTableCount ; k++)
                {
                    if (Value->Type == gBootTable[k].Type) 
                        break;            
                }
                PromptStr = HiiGetString( gHiiHandle, gBootTable[k].StrName );
                if(MemCmp(PromptStr,text1,Wcslen(PromptStr))) 
                    continue;
           }
//LEM_20160125_CZ_WindowsBootManagerunderExcluded End             
            if ((listbox->Sel == i) && (listbox->ControlFocus == TRUE))
                FGColor = listbox->SelFGColor ;
            else                
                FGColor = listbox->NSelFGColor;

            if (Status == EFI_WARN_WRITE_FAILURE)
                FGColor = CONTROL_GRAYOUT_COLOR;
            BGColor = listbox->BGColor;

            TrimThisStr(text1, s[0]);
            // Disable item
            if (((BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value)->Enable == 0 )
            {

                Len = (UINT16)(TestPrintLength( text1 ) / (NG_SIZE));
                text1 = MemReallocateZeroPool(text1, Len*2, (Len+10)*2 );

                if( ((BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value)->Catalog == 1  )
                    SPrint( text1,(UINTN)((Len+9)*2), L"%s", text1);
                else
                    SPrint( text1,(UINTN)( (Len+9)*2 ), L"%s%s", text1 , L":Disabled" );

                FGColor = CONTROL_GRAYOUT_COLOR;

            }
            // Get and display string
            Len = (UINT16)(TestPrintLength( text1 ) / (NG_SIZE));

            if( Len > (UINTN)(listbox->Width - listbox->Left))
            {
                text1 = MemReallocateZeroPool(text1, Len*2, (Len+10)*2 );
                EfiStrCpy(&text1[HiiFindStrPrintBoundary(text1 ,(UINTN)(listbox->LabelMargin - listbox->Left -4))],L"***" );
            }

            text = EfiLibAllocateZeroPool( (Len+5)*2 );

            // Get front char
            if (ItemCount <= 1)
                FrontChar = L' ';
            else
            {
                if (Value->Expand == TRUE)
                    FrontChar = GEOMETRICSHAPE_DOWN_TRIANGLE;
                else
                    FrontChar = GEOMETRICSHAPE_RIGHT_TRIANGLE;
            }
                
            SPrint( text,(UINTN)( (Len+4)*2 ), L"%c%s ", FrontChar, text1 );

            // Add string offset and color
            if (Value->Catalog == 1)
                Indent = HP_CATALOG_MENU_INDENT;
            else if ( Value->Group == 1 )
                Indent = HP_CATALOG_FOLDER_INDENT;
            else if ( Value->Device == 1 )
                Indent = HP_CATALOG_FOLDER_INDENT/*HP_CATALOG_ITEM_INDENT*/;

            if (listbox->EditMode == 1)
            {
                if ((i >= listbox->Sel) && (i < (listbox->Sel+SelCount)))
                {
                    FGColor = EFI_WHITE;
                    BGColor = EFI_BACKGROUND_BLACK ;
                }
            }

            //Add group device string # 
            //if(!LEMIsCsmOff())
            {
            	RemoveUefiFromString(text1);
            	
                if ((Value->Type == OEM_USB_FLOPPY )&&(Value->Option != 0xffff)){
                    SPrint( text,(UINTN)( (Len+4)*2 ), L"USB FDD %d: %s ", Value->Offset, text1 );
                }else if((Value->Type == OEM_USB_KEY)&&(Value->Option != 0xffff)){
                    SPrint( text,(UINTN)( (Len+4)*2 ), L"USB KEY %d: %s ", Value->Offset, text1 );
                }else if((Value->Type == OEM_USB_HDD)&&(Value->Option != 0xffff)){
                    SPrint( text,(UINTN)( (Len+4)*2 ), L"USB HDD %d: %s ", Value->Offset, text1 );
                }else if((Value->Type == OEM_USB_CDROM)&&(Value->Option != 0xffff)){
                    SPrint( text,(UINTN)( (Len+4)*2 ), L"USB CDROM %d: %s ", Value->Offset, text1 );
                }//else if ((Value->Type == PCIE_SLOT_01 )&&(Value->Option != 0xFFFF)){
                //    SPrint( text,(UINTN)( (Len+4)*2 ), L"Device %d: %s ", Value->Offset, text1 );
                // }else if((Value->Type == PCIE_SLOT_02)&&(Value->Option != 0xFFFF)){
                //     SPrint( text,(UINTN)( (Len+4)*2 ), L"Device %d: %s ", Value->Offset, text1 );
                //}else if((Value->Type == PCIE_SLOT_03)&&(Value->Option != 0xFFFF)){
                //    SPrint( text,(UINTN)( (Len+4)*2 ), L"Device %d: %s ", Value->Offset, text1 );
                //}else if((Value->Type == PCIE_SLOT_04)&&(Value->Option != 0xFFFF)){
                //    SPrint( text,(UINTN)( (Len+4)*2 ), L"Device %d: %s ", Value->Offset, text1 );
                //}
            }

            DrawStringWithAttribute( listbox->Left + 2 + Indent, 
                listbox->Top+pos, (CHAR16*)text,BGColor|FGColor);
            
            pos++ ;

            MemFreePointer( (VOID **)&text1 );
        }    
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR start
        if(InclScrollbar||ExclScrollbar)
        {
            switch(listbox->Style)
            {
                case OEM_EX_PRIMAYR_BOOT_ORDER_MODE:
                case OEM_EX_ERROR_BOOT_ORDER_MODE:
                case OEM_EX_AUTO_BOOT_ORDER_MODE:
                case OEM_EX_MANUFACTURE_BOOT_ORDER_MODE:
                    InclScrollbar = FALSE;
                    break;
                case OEM_EX_EXCLUDE_PRIMARY_BOOT_ORDER_MODE:
                case OEM_EX_EXCLUDE_ERROR_BOOT_ORDER_MODE:
                case OEM_EX_EXCLUDE_AUTO_BOOT_ORDER_MODE:
                case OEM_EX_EXCLUDE_MANUFACTURE_BOOT_ORDER_MODE:
                    ExclScrollbar = FALSE;
                    break;
            }
        }
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR end
//[MOD]LEM_D20120921_ZJ_DRAWSCROLLBAR start
//            FlushLines( listbox->Top, listbox->Top+i+1 );
            FlushLines( listbox->Top, listbox->Top+pos );
//[MOD]LEM_D20120921_ZJ_DRAWSCROLLBAR end
    }

    return Status;
}
 
/**
    Procedure:   BootOrdListBoxCreate
    Description: function to Create a Boot Order List Box, which uses the PopupSel Fucntions
    
    @param BOOTORDER_LISTBOX_DATA **object
    
    @retval  
**/
EFI_STATUS BootOrdListBoxCreate( BOOTORDER_LISTBOX_DATA **object )
{
    EFI_STATUS Status = EFI_OUT_OF_RESOURCES;

    if ( *object == NULL )
    {
        *object = EfiLibAllocateZeroPool( sizeof(BOOTORDER_LISTBOX_DATA) );

        if ( *object == NULL )
            return Status;
    }

    Status = gPopupSel.Create( object );

    if ( ! EFI_ERROR(Status) )
        (*object)->Methods = &gBootOrdListBox;

    return Status;
}
 
/**
    Procedure:   BootOrdListBoxDestroy
    Description: function to Destroy a Boot Order List Box, which uses the PopupSel Fucntions

    @param BOOTORDER_LISTBOX_DATA *listbox, BOOLEAN freeMem
    
    @retval  
**/
EFI_STATUS BootOrdListBoxDestroy( BOOTORDER_LISTBOX_DATA *listbox, BOOLEAN freeMem )
{
    gPopupSel.Destroy( listbox, FALSE );

    if( freeMem )
    {
        MemFreePointer( (VOID **)&(listbox->PtrTokens) );
        MemFreePointer( (VOID **)&listbox );
    }
    return EFI_SUCCESS;
}
 
/**
    Procedure:   BootOrdListBoxInitialize
    Description: function to initialize a boot order List Box, which uses the PopupSel Fucntions

    @param BOOTORDER_LISTBOX_DATA *listbox, VOID *data
    
    @retval  
**/
EFI_STATUS BootOrdListBoxInitialize( BOOTORDER_LISTBOX_DATA *listbox, VOID *data )
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    VARIABLE_INFO *varInfo = NULL ;

    varInfo = VarGetVariableInfoIndex( ((CONTROL_INFO *)data)->ControlVariable );

    if(EfiCompareGuid(&gExBootManagerGuid,&(varInfo->VariableGuid)) )//Compare Guid
    {
        if ( !EfiStrCmp (ExPrimaryBootOrderVarName, varInfo->VariableName))
        {
            listbox->Style = OEM_EX_PRIMAYR_BOOT_ORDER_MODE;//OEM_EX_BOOT_ORDER_1_MODE;
            Status = InitBootOrder(listbox, data, ExPrimaryBootOrderVarName);                        
        }
        else if ( !EfiStrCmp (ExErrorBootOrderVarName, varInfo->VariableName))
        {
            listbox->Style = OEM_EX_ERROR_BOOT_ORDER_MODE;
            Status = InitBootOrder(listbox, data, ExErrorBootOrderVarName);                        
        }
        else if ( !EfiStrCmp (ExAutoMaticBootOrderVarName, varInfo->VariableName))
        {
            listbox->Style = OEM_EX_AUTO_BOOT_ORDER_MODE;
            Status = InitBootOrder(listbox, data, ExAutoMaticBootOrderVarName);                        
        }
        else if ( !EfiStrCmp (ExManufactureBootOrderVarName, varInfo->VariableName))
        {
            listbox->Style = OEM_EX_MANUFACTURE_BOOT_ORDER_MODE;
            Status = InitBootOrder(listbox, data, ExManufactureBootOrderVarName);                        
        }
        listbox->Sel = 0;
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR start
        EstimateDrawScrollbar (listbox); 
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR end 
        return Status;
    }
    
    else if(EfiCompareGuid(&gExDisabledBootManagerGuid,&(varInfo->VariableGuid)) )//Compare Guid
    {
        if ( !EfiStrCmp (ExDisabledPrimaryBootOrderVarName, varInfo->VariableName))
        {
            listbox->Style = OEM_EX_EXCLUDE_PRIMARY_BOOT_ORDER_MODE;
            Status = InitDisabledBootOrder(listbox, data, ExPrimaryBootOrderVarName);                        
        }
        else if ( !EfiStrCmp (ExDisabledErrorBootOrderVarName, varInfo->VariableName))
        {
            listbox->Style = OEM_EX_EXCLUDE_ERROR_BOOT_ORDER_MODE;
            Status = InitDisabledBootOrder(listbox, data, ExErrorBootOrderVarName);                        
        }
        else if ( !EfiStrCmp (ExDisabledAutomaticBootOrderVarName, varInfo->VariableName))
        {
            listbox->Style = OEM_EX_EXCLUDE_AUTO_BOOT_ORDER_MODE;
            Status = InitDisabledBootOrder(listbox, data, ExAutoMaticBootOrderVarName);                        
        }
        else if ( !EfiStrCmp (ExDisabledManufactureBootOrderVarName, varInfo->VariableName))
        {
            listbox->Style = OEM_EX_EXCLUDE_MANUFACTURE_BOOT_ORDER_MODE;
            Status = InitDisabledBootOrder(listbox, data, ExManufactureBootOrderVarName);                        
        }
        
        listbox->Sel = 0;
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR start
        EstimateDrawScrollbar (listbox); 
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR end
        return Status;
    }
    
    (CONTROL_METHODS*)listbox->Methods = (CONTROL_METHODS*)&gOrdListBox;
    Status = listbox->Methods->Initialize( listbox, data );
    return Status ;
}
 
/**
    Procedure:   BootOrdListBoxDraw
    Description: function to draw a boot ordered List Box

    @param BOOTORDER_LISTBOX_DATA *listbox
    
    @retval  
**/
EFI_STATUS BootOrdListBoxDraw( BOOTORDER_LISTBOX_DATA *listbox )
{
    EFI_STATUS Status = EFI_SUCCESS;

    Status = _BootOrdListMultiLIneDraw(listbox);

    return Status;
}
 
/**
    Procedure:   BootOrdListBoxHandleAction
    Description: Function to handle the boot ordered List Box actions

    @param BOOTORDER_LISTBOX_DATA *listbox, ACTION_DATA *Data
    
    @retval  
**/
EFI_STATUS BootOrdListBoxHandleAction( BOOTORDER_LISTBOX_DATA *listbox, ACTION_DATA *Data)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    CONTROL_ACTION Action;
    BOOT_ORDER_ITEM *BrdItem=NULL;

    if((Data->Input.Type != ACTION_TYPE_KEY) )
        return Status;

    BrdItem = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[listbox->Sel].Value;

    Action = MapControlKeysHook(Data->Input.Data.AmiKey);
    gActionUp = 0;
//LEM_D20120803_YS_NoPAPChangeBootSequence >>>
	if(!listbox->ControlFocus)
		return Status;
//LEM_D20120803_YS_NoPAPChangeBootSequence <<<
    // handle ordered list specific actions
    switch ( Action )
    {
#if EX_BOOT_ORDER_CAN_USE_ENTER_KEY        
        case ControlActionSelect:
        {
            if (BrdItem->Block == TRUE) break;
            
            if(listbox->EditMode == 0)
                listbox->EditMode = 1;
            else
                listbox->EditMode = 0;
            
            Status = EFI_SUCCESS;
            break;
        }
#endif
        case ControlActionNextDown:
        {            
            gActionUp = ACTION_DOWN;
            gPreviousStyle = listbox->Style;
            //case ControlActionDecreament:
            // Don't allow +/- until it is selected.
            //if ( listbox->ListBoxCtrl != NULL )
            if ( listbox->EditMode == 1 )
            {
                ShiftGroupBootItem(listbox, FALSE);
                Status = EFI_SUCCESS;
            }
            else // if ( listbox->EditMode == 1 )
            {
                Status = MoveSelectBar(listbox, FALSE);
            }
            
            break;
        }
        case ControlActionNextUp:
        {
            gActionUp = ACTION_UP;
            gPreviousStyle = listbox->Style;
            
            if ( listbox->EditMode == 1 )
            {                
                ShiftGroupBootItem(listbox, TRUE);
                Status = EFI_SUCCESS;
            }
            else
            {
                Status = MoveSelectBar(listbox, TRUE);
            }
            break;
        }
        
        case ControlActionNextLeft:
            ExpandGroup(listbox, FALSE);
            Status = EFI_SUCCESS;            
            break;
        
        case ControlActionNextRight:
            ExpandGroup(listbox, TRUE);
            Status = EFI_SUCCESS;            
            break;
            
        case ControlActionIncreament:            
            if (BrdItem->Block == TRUE) break;
            ShiftGroupBootItem(listbox, TRUE);
            Status = EFI_SUCCESS;
            break;
        case ControlActionDecreament:            
            if (BrdItem->Block == TRUE) break;
            ShiftGroupBootItem(listbox, FALSE);
            Status = EFI_SUCCESS;
            break;

        case ControlActionPageUp:
			Status = EFI_SUCCESS;
            break;

        case ControlActionPageDown:
			Status = EFI_SUCCESS;
            break;

        case ControlActionHome:
			Status = EFI_SUCCESS;
            break;

        case ControlActionEnd:       
			Status = EFI_SUCCESS;
            break;

        default:
        {
            AMI_EFI_KEY_DATA *AmiKey=NULL;
            AmiKey = &Data->Input.Data.AmiKey;
            
            if (AmiKey->Key.ScanCode == SCAN_NULL)
                if ((AmiKey->Key.UnicodeChar ==  L'x') ||
                    (AmiKey->Key.UnicodeChar ==  L'X'))
                {
                    MoveItemToExclude(listbox);
                    Status = EFI_SUCCESS;
                }
            break;
        }
    }

    return Status;
}
 
/**
    Procedure:   BootOrdListBoxSetCallback
    Description: Function to set callback for boot ordered List Box

    @param BOOTORDER_LISTBOX_DATA *listbox, OBJECT_DATA *container,   OBJECT_CALLBACK callback, VOID *cookie
    
    @retval  EFI_STATUS
**/
EFI_STATUS BootOrdListBoxSetCallback( BOOTORDER_LISTBOX_DATA *listbox, OBJECT_DATA *container,   OBJECT_CALLBACK callback, VOID *cookie )
{
    return gPopupSel.SetCallback( listbox, container, callback, cookie );
}
 
/**
    Procedure:   BootOrdListBoxSetFocus
    Description: Function to set focus for boot ordered List Box

    @param  BOOTORDER_LISTBOX_DATA *listbox, BOOLEAN focus
    
    @retval  EFI_STATUS
**/
EFI_STATUS BootOrdListBoxSetFocus(BOOTORDER_LISTBOX_DATA *listbox, BOOLEAN focus)
{    
    BOOT_ORDER_ITEM *BtItem=NULL;
    UINTN i;
    
    for (i=0 ; i<listbox->ItemCount ; i++)
    {        
        // Get current focus type
        BtItem = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value;
        if (BtItem->Hidden == FALSE)
            break;
    }        
        
    if (i >= listbox->ItemCount)
        return EFI_UNSUPPORTED;
    else
        return gPopupSel.SetFocus((CONTROL_DATA*)listbox,focus);
}
 
/**
    Procedure:   BootOrdListBoxSetPosition
    Description: Function to set position for boot ordered List Box

    @param  BOOTORDER_LISTBOX_DATA *listbox, UINT16 Left, UINT16 Top
    
    @retval  EFI_STATUS
**/
EFI_STATUS BootOrdListBoxSetPosition(BOOTORDER_LISTBOX_DATA *listbox, UINT16 Left, UINT16 Top )
{
    return gPopupSel.SetPosition( (CONTROL_DATA*)listbox, Left, Top );
}
 
/**
    Procedure:   BootOrdListBoxSetDimensions
    Description: Function to set dimension for boot ordered List Box

    @param  BOOTORDER_LISTBOX_DATA *listbox, UINT16 Width, UINT16 Height
    
    @retval  EFI_STATUS
**/
EFI_STATUS BootOrdListBoxSetDimensions(BOOTORDER_LISTBOX_DATA *listbox, UINT16 Width, UINT16 Height )
{    
    BOOT_ORDER_ITEM *BootValue=NULL;
    UINT16 i, TempHeight=0;
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR start
    UINT16     HidItemCount = 0;
    UINT16     j=0;
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR end  
    
    for (i=0 ; i<listbox->ItemCount ; i++)
    {
        BootValue = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value;
        if (BootValue->Hidden == FALSE)
            TempHeight++;
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR start
        else  HidItemCount++;
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR end  
    }
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR start
    listbox->HiddenItemCount = HidItemCount;
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR end

    if ((gPreviousStyle != listbox->Style) && (gExcludeType !=0))
        TempHeight = TempHeight + gGroupCount;

    Height = TempHeight;
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR start
    if(Scrollbar)
    {
        switch(listbox->Style)
        {
            case OEM_EX_PRIMAYR_BOOT_ORDER_MODE:
            case OEM_EX_ERROR_BOOT_ORDER_MODE:
            case OEM_EX_AUTO_BOOT_ORDER_MODE:
            case OEM_EX_MANUFACTURE_BOOT_ORDER_MODE:
                if(Height > MAX_IN_HEIGHT)
                {
                    Height = MAX_IN_HEIGHT;
                    InclScrollbar = TRUE;
                    if(listbox->FirstVisibleSel == listbox->LastVisibleSel == 0)
                    {
                        for(i=0; i< listbox->ItemCount; i++)
                        {
                            if (((BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value)->Hidden == 1 )
                                continue;
                            else break;
                        }
                        listbox->FirstVisibleSel = i;
                        for(i=0; i< listbox->ItemCount; i++)
                        {
                            if (((BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value)->Hidden == 1 )
                                continue;
                            else
                            {
                                j++;
                                if(j >= Height)
                                   break;
                            }
                        }
                        listbox->LastVisibleSel = i;
                    }
                }
                else InclScrollbar = FALSE;
                gPreHeight = Height;
                break;   
            case OEM_EX_EXCLUDE_PRIMARY_BOOT_ORDER_MODE:
            case OEM_EX_EXCLUDE_ERROR_BOOT_ORDER_MODE:
            case OEM_EX_EXCLUDE_AUTO_BOOT_ORDER_MODE:
            case OEM_EX_EXCLUDE_MANUFACTURE_BOOT_ORDER_MODE:
                if((gPreHeight == MAX_IN_HEIGHT)&&(Height > MAX_EX_HEIGHT))
                {
                    Height = MAX_EX_HEIGHT;
                    ExclScrollbar = TRUE;
                }
                else if((gPreHeight < MAX_IN_HEIGHT)&&(Height > (MAX_EX_HEIGHT + MAX_IN_HEIGHT - gPreHeight)))
                {
                    Height = MAX_EX_HEIGHT + MAX_IN_HEIGHT - gPreHeight;
                    ExclScrollbar = TRUE;
                }
                else ExclScrollbar = FALSE;
                if(ExclScrollbar)
                {
                    if(listbox->FirstVisibleSel == listbox->LastVisibleSel == 0)
                    {
                        for(i=0; i< listbox->ItemCount; i++)
                        {
                            if (((BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value)->Hidden == 1 )
                                continue;
                            else break;
                        }
                        listbox->FirstVisibleSel = i;
                        for(i=0; i< listbox->ItemCount; i++)
                        {
                            if (((BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value)->Hidden == 1 )
                                continue;
                            else
                            {
                                j++;
                                if(j >= Height)
                                   break;
                            }
                        }
                        listbox->LastVisibleSel = i;
                    }
                }
                break;           
        }
    }
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR end
    return gPopupSel.SetDimensions( (CONTROL_DATA*)listbox, Width, Height );
}
 
/**
    Procedure:   BootOrdListBoxSetAttributes
    Description: Function to set atributes for boot ordered List Box

    @param  BOOTORDER_LISTBOX_DATA *listbox, UINT8 FGColor, UINT8 BGColor
    
    @retval  EFI_STATUS
**/
EFI_STATUS BootOrdListBoxSetAttributes(BOOTORDER_LISTBOX_DATA *listbox, UINT8 FGColor, UINT8 BGColor )
{
    return gPopupSel.SetAttributes( (CONTROL_DATA*)listbox, FGColor, BGColor );
}
 
/**
    Procedure:   BootOrdListGetControlHeight
    Description: Function used to get boot order list box height

    @param  BOOTORDER_LISTBOX_DATA *listbox, UINT16 *height
    
    @retval  EFI_STATUS
**/
EFI_STATUS BootOrdListBoxGetControlHeight( BOOTORDER_LISTBOX_DATA *listbox, VOID* frame, UINT16 *height )
{
    BOOT_ORDER_ITEM *BootValue=NULL;
    UINT16 i, TempHeight=0;
    
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR start
    UINT16           HidItemCount = 0;
    UINT16           j=0;
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR end 
    for (i=0 ; i<listbox->ItemCount ; i++)
    {
        BootValue = (BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value;
        if (BootValue->Hidden == FALSE)
            TempHeight++;
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR start
        else HidItemCount++;
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR end 
    }
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR start
    listbox->HiddenItemCount = HidItemCount;
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR end 
//    if (Height < listbox->ItemCount)
//        Height = listbox->ItemCount;
    if ((gPreviousStyle != 0) && (gExcludeType !=0))
        TempHeight = TempHeight + gGroupCount;
   
    *height = TempHeight;
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR start
    if(Scrollbar)
    {
        switch(listbox->Style)
        {
            case OEM_EX_PRIMAYR_BOOT_ORDER_MODE:
            case OEM_EX_ERROR_BOOT_ORDER_MODE:
            case OEM_EX_AUTO_BOOT_ORDER_MODE:
            case OEM_EX_MANUFACTURE_BOOT_ORDER_MODE:
                if(*height > MAX_IN_HEIGHT)
                {
                    *height = MAX_IN_HEIGHT;
                    InclScrollbar = TRUE;
                    if(listbox->FirstVisibleSel == listbox->LastVisibleSel == 0)
                    {
                        for(i=0; i< listbox->ItemCount; i++)
                        {
                            if (((BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value)->Hidden == 1 )
                                continue;
                            else break;
                        }
                        listbox->FirstVisibleSel = i;
                        for(i=0; i< listbox->ItemCount; i++)
                        {
                            if (((BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value)->Hidden == 1 )
                                continue;
                            else
                            {
                                j++;
                                if(j >= *height)
                                   break;
                            }
                        }
                        listbox->LastVisibleSel = i;
                    }
                }
                else
                    InclScrollbar = FALSE;
                gPreHeight = *height;
                break;   
            case OEM_EX_EXCLUDE_PRIMARY_BOOT_ORDER_MODE:
            case OEM_EX_EXCLUDE_ERROR_BOOT_ORDER_MODE:
            case OEM_EX_EXCLUDE_AUTO_BOOT_ORDER_MODE:
            case OEM_EX_EXCLUDE_MANUFACTURE_BOOT_ORDER_MODE:
                if((gPreHeight == MAX_IN_HEIGHT)&&(*height > MAX_EX_HEIGHT))
                {
                    *height = MAX_EX_HEIGHT;
                    ExclScrollbar = TRUE;
                }
                else if((gPreHeight < MAX_IN_HEIGHT)&&(*height > (MAX_EX_HEIGHT + MAX_IN_HEIGHT - gPreHeight)))
                {
                    *height = MAX_EX_HEIGHT + MAX_IN_HEIGHT - gPreHeight;
                    ExclScrollbar = TRUE;
                }
                else ExclScrollbar = FALSE;

                if(ExclScrollbar)
                {
                    if(listbox->FirstVisibleSel == listbox->LastVisibleSel == 0)
                    {
                        for(i=0; i< listbox->ItemCount; i++)
                        {
                            if (((BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value)->Hidden == 1 )
                                continue;
                            else break;
                        }
                        listbox->FirstVisibleSel = i;
                        for(i=0; i< listbox->ItemCount; i++)
                        {
                            if (((BOOT_ORDER_ITEM*)&listbox->PtrTokens[i].Value)->Hidden == 1 )
                                continue;
                            else
                            {
                                j++;
                                if(j >= *height)
                                   break;
                            }
                        }
                        listbox->LastVisibleSel = i;
                    }
                }
                break;            
        }
    }
//[ADD]LEM_D20120921_ZJ_DRAWSCROLLBAR end
    return EFI_SUCCESS;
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
