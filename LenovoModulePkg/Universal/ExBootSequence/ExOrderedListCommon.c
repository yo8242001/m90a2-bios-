//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <token.h>
#include <Setup.h>
#include "minisetup.h"
#include <setupdata.h>
#include <build\autoid.h>
#include <GenericVar.h>
#include <minisetupext.h>
#include <OemExBootOrderCommon.h>
#include "ExOrderedList.h"
#include "ExBootSequenceCommon.h"
#include "ExBootSequenceGuid.h"
#include "ExBootItemDispatcher.h"
#include "ExOrderedListCommon.h"
#include <Library/MemoryAllocationLib.h>

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

/**
    Function to debug

    @param[in]  *OrderedList   A pointer to the exorderlist data. 

    @retval EFI_SUCCESS
    
**/
void
DumpReferInfo(EXORDEREDLIST_DATA *OrderedList )
{
    LEM_DEBUG (( DEBUG_INFO , "\n---------[DUMPREFERINFO Start]-----------\n"));
    LEM_DEBUG (( DEBUG_INFO , "   gExOrderedListPostIndex is %d \n",gExOrderedListPostIndex));
    LEM_DEBUG (( DEBUG_INFO , "   OrderedList->FirstVisibleItem is %d \n",OrderedList->FirstVisibleItem));
    LEM_DEBUG (( DEBUG_INFO , "   OrderedList->CurrentSel is %d \n",OrderedList->CurrentSel));
    LEM_DEBUG (( DEBUG_INFO , "   OrderedList->LastVisibleItem is %d \n",OrderedList->LastVisibleItem));
    LEM_DEBUG (( DEBUG_INFO , "\n---------[DUMPREFERINFO End]-----------\n"));
    
    return;
}

/**
    Function to get next few post index

    @param[in]  *OrderedList   A pointer to the exorderlist data. 
                bUp : 1 from the bottom to the top 
                MoveCount : 

    @retval EFI_SUCCESS
    
**/
UINT16
GetNextFewPostIndex(EXORDEREDLIST_DATA *OrderedList, UINT16 CurrentSel, UINT16 MoveCount, BOOLEAN bUp)
{
    EX_BOOT_SEQUENCE_ITEM *Buffer = NULL;
    UINT8   DefensI = 0;
    UINT16  Next = CurrentSel;
    
    for(DefensI = 0; DefensI < MoveCount; DefensI++){
        
        Buffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value;

        if(bUp == FALSE) {
            
            if(Buffer->PostIndex == EX_END) {
                Next = Buffer->ItemLinked.Junction;
            }else {
                Next = Buffer->PostIndex;
            }
        }
        
        if(bUp == TRUE) {
            if(Buffer->PreIndex == EX_END) {
                Next = Buffer->ItemLinked.Junction;
            }else {
                Next = Buffer->PreIndex;
            }
        }
        
        if(((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->ItemLinked.Junction == EX_END) {
            break;
        }

    }

    return Next;
    
    
}

/**
    Function to get next few post index by physical location

    @param[in]  *OrderedList   A pointer to the exorderlist data. 
                bUp : 1 from the bottom to the top 
                MoveCount : 

    @retval EFI_SUCCESS
    
**/
UINT16
GetNextFewPostIndexByLocation(EXORDEREDLIST_DATA *OrderedList, UINT16 CurrentSel, UINT16 Location, BOOLEAN bUp)
{
    EX_BOOT_SEQUENCE_ITEM *Buffer = NULL;
    UINT8   DefensI = 0;
    UINT16  Next = CurrentSel;
    UINT16  LineOffset = 0;
    UINT16  Count = 0;
    
    for(DefensI = 0; DefensI < OrderedList->TotalVisibleItem; DefensI++){
        
        LineOffset = GetCurrentItemLineOffset(OrderedList, Next);
        Count = Count + (LineOffset +1 );
        if(Count > Location){
            return Next;
        }
        
        Buffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value;

        if(bUp == FALSE) {
            
            if(Buffer->PostIndex == EX_END) {
                Next = Buffer->ItemLinked.Junction;
            }else {
                Next = Buffer->PostIndex;
            }
        }
        
        if(bUp == TRUE) {
            
            if(Buffer->PreIndex == EX_END) {
                Next = Buffer->ItemLinked.Junction;
            }else {
                Next = Buffer->PreIndex;
            }
        }
        
        if(((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->ItemLinked.Junction == EX_END) {
            break;
        }
    }
    
    return Next;
}

/**
    If FirstSel above of SecondSel

    @param[in]  *OrderedList   A pointer to the exorderlist data. 

    @retval EFI_SUCCESS
    
**/
BOOLEAN
SelIfAbove(EXORDEREDLIST_DATA *OrderedList,UINT16 FirstSel,UINT16 SecondSel)
{
    EX_BOOT_SEQUENCE_ITEM *Buffer = NULL;
    UINT8   DefensI = 0;
    UINT16  Next = FirstSel;

    if(FirstSel == SecondSel){
        return FALSE;
    }
    
    for(DefensI = 0; DefensI < OrderedList->TotalVisibleItem; DefensI++){
        Buffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value;
        
        if(Buffer->PostIndex == EX_END) {
            Next = Buffer->ItemLinked.Junction;
        }else {
            Next = Buffer->PostIndex;
            
        }

        if(Next == SecondSel){
            return TRUE;
        }
        
        if(((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->ItemLinked.Junction == EX_END) {
            break;
        }
        

    }
    
    return FALSE;
}

/**
    how many sels between PreSel and AfterSel

    @param[in]  *OrderedList   A pointer to the exorderlist data. 

    @retval EFI_SUCCESS
    
**/
UINT8
SelMoveCount(EXORDEREDLIST_DATA *OrderedList,UINT16 PreSel,UINT16 AfterSel)
{
    EX_BOOT_SEQUENCE_ITEM *Buffer = NULL;
    UINT8  DefensI = 0;
    UINT16  Next = PreSel;
    BOOLEAN IsAbove = 0;

    IsAbove = SelIfAbove(OrderedList, PreSel, AfterSel);
    if(!IsAbove) return 0;

    for(DefensI = 0; DefensI < OrderedList->TotalVisibleItem; DefensI++){
        
        if(Next == AfterSel){
            return DefensI ;
        }
        
        Buffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value;
        
        if(Buffer->PostIndex == EX_END) {
            Next = Buffer->ItemLinked.Junction;
        }else {
            Next = Buffer->PostIndex;
        }

        if(((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->ItemLinked.Junction == EX_END) {
            return DefensI +1;
        }
    }
    
    return DefensI;
}

/**
    how many actual distance between FirstSel and SecondSel

    @param[in]  *OrderedList   A pointer to the exorderlist data. 

    @retval EFI_SUCCESS
    
**/
UINT16
SelDistanceCount(EXORDEREDLIST_DATA *OrderedList,UINT16 FirstSel,UINT16 SecondSel)
{
    UINT16   OffsetCount;
    UINT8   MoveCount;
    

    OffsetCount = GetItemsLineOffset(OrderedList, FirstSel, SecondSel);
    
    MoveCount = SelMoveCount( OrderedList, FirstSel, SecondSel);
    
    return OffsetCount + MoveCount;
    
}

/**
    If there is a visible sel before or after CurrentSel

    @param[in]  *OrderedList   A pointer to the exorderlist data. 
                bUp : 1 from the bottom to the top

    @retval EFI_SUCCESS
    
**/
BOOLEAN
IsVisibleItemEnd(EXORDEREDLIST_DATA *OrderedList, UINT16 CurrentSel, BOOLEAN bUp)
{
    EX_BOOT_SEQUENCE_ITEM *Buffer = NULL;
    UINT8  DefensI = 0;
    UINT16  Next = CurrentSel;
    
    for(DefensI = 0; DefensI < OrderedList->TotalVisibleItem; DefensI++){
        
        Buffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value;

        if(bUp == FALSE) {
            
            if(Buffer->PostIndex == EX_END) {
                Next = Buffer->ItemLinked.Junction;
            }else {
                Next = Buffer->PostIndex;
            }
        }
        
        if(bUp == TRUE) 
            if(Buffer->PreIndex == EX_END) {
                Next = Buffer->ItemLinked.Junction;
            }else {
                Next = Buffer->PreIndex;
            }
        
        if(((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->ItemLinked.Junction == EX_END) {
            return TRUE;
        }
        
        if(((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->Status == EX_UEFI_ITEM || 
           ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->Status == EX_LEGACY_ITEM) {
            return FALSE;
        }

    }
    
    return FALSE;
}

/**
    Function to init first or last sel by CurrentSel

    @param[in]  *OrderedList   A pointer to the exorderlist data. 
                bInitFirstSel : 1 will reset  FirstVisibleItem by FirstVisibleItem now

    @retval NextPostIndex
    
**/
UINT16
ExOrderedListInitFirstLastSel(EXORDEREDLIST_DATA *OrderedList,UINT16 CurrentSel,BOOLEAN bInitFirstSel)
{
    UINT16   NextPostIndex = 0;
    UINT16   Count = 0;
    UINT16   MoveCount = 0;
    UINT16   Next = 0;
    UINT16   DefensI = 0;
    UINT16   LineOffset = 0;
    BOOLEAN  bAbove = FALSE;
    BOOLEAN  bUp = FALSE;
    EX_BOOT_SEQUENCE_ITEM *Buffer = NULL;

    Next = CurrentSel;
    for(DefensI = 0; DefensI < OrderedList->TotalVisibleItem; DefensI++) {
        
        LineOffset = GetCurrentItemLineOffset(OrderedList, Next);
        Count = Count + (LineOffset +1 );
        if(Count > OrderedList->Height){
            return Next;
        }
        
        Buffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value;
        
        if(bInitFirstSel == FALSE){
            if(Buffer->PostIndex == EX_END) {
                Next = Buffer->ItemLinked.Junction;
            }else {
                Next = Buffer->PostIndex;
                
            }
        }
        
        if(bInitFirstSel == TRUE){
            if(Buffer->PreIndex == EX_END) {
                Next = Buffer->ItemLinked.Junction;
            }else {
                Next = Buffer->PreIndex;
            }
        }
        
        if(((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->ItemLinked.Junction == EX_END) {
            break;
        }
    }

    
    return Next;
}

/**
    Procedure:   EstimateExOrderedListScrollBar
    Description: init first and last sel. 
    
                 Some of the data have not been initialized in ExOrderedListInitialize(), 
                 so put the initialization action in here
                 
    @param LISTBOX_DATA *OrderedList
    
    @retval 
**/
VOID 
EstimateExOrderedListScrollBar(EXORDEREDLIST_DATA *OrderedList)
{
    UINT16 DefaultExBootSequenceCount = 0;
    UINT16 MaxVisibleItem = 0;

    DefaultExBootSequenceCount = (UINT16)(gDefaultExBootSequence_TableSize/sizeof(EX_BOOT_SEQUENCE_ITEM));

    MaxVisibleItem = (UINT16)(gVisibleBootStringCount + DefaultExBootSequenceCount);
    if( OrderedList->Height < MaxVisibleItem ){
        gExOrderedListScrollBarFlag = TRUE;
    }
    
    OrderedList->TotalVisibleItem = (UINT16)(gExOrderedListVisibleItemCount);
    
    OrderedList->FirstVisibleItem = 0;
    OrderedList->LastVisibleItem = ExOrderedListInitFirstLastSel(OrderedList, OrderedList->FirstVisibleItem, FALSE);// init LastVisibleItem 
    
    SetControlColorsHook(  &(OrderedList->ScrollBarBGColor), NULL, NULL, NULL, NULL, NULL,NULL,
                           &(OrderedList->ScrollBarFGColor),
                           NULL, NULL, NULL,  NULL, NULL, NULL, NULL); 
    
    gScrollBarInitialized = TRUE;
}

/**
    Function to clear OrderedList screen in each redraw

    @param[in]  *OrderedList   A pointer to the exorderlist data. 

    @retval EFI_SUCCESS
    
**/
EFI_STATUS
ClearOrderedListScreen(EXORDEREDLIST_DATA *OrderedList)
{
    EFI_STATUS  Status = EFI_SUCCESS ;
    UINT16      DefensI = 0;
    CHAR16      *Buffer = NULL;

    Buffer = EfiLibAllocateZeroPool(120);
    pBS->SetMem(Buffer, (OrderedList->Width -1)*sizeof(CHAR16), 0x20);
    
    for(DefensI = 0; DefensI <= OrderedList->Height; DefensI++ ){
        DrawStringWithAttribute( OrderedList->Left +2, OrderedList->Top + DefensI,
                (CHAR16*)Buffer, EFI_BACKGROUND_LIGHTGRAY | EFI_LIGHTGRAY);
    }
    
    return EFI_SUCCESS;
}

/**
    Function to display ScrollBar.

    @param[in]  *OrderedList   A pointer to the exorderlist data.
    
    @retval EFI_SUCCESS
    
**/
EFI_STATUS
ExOrderedListDrawScrollBar(EXORDEREDLIST_DATA *OrderedList)
{
     CHAR16  ArrUp[2] = {GEOMETRICSHAPE_UP_TRIANGLE,0x0000},\
             ArrDown[2] = {GEOMETRICSHAPE_DOWN_TRIANGLE,0x0000},\
             ScrlSel[2] = {BLOCKELEMENT_FULL_BLOCK,0x0000},\
             ScrlNSel[2] = {BLOCKELEMENT_LIGHT_SHADE,0x0000};
     UINTN   FirstBarLine = 0, LastBarLine = 0;
     UINTN   Index = 0;
     UINT16  ScrollBarFGColor, ScrollBarBGColor;
     UINT16  FirstItemPosition, LastItemPosition;

     ClearOrderedListScreen(OrderedList);

     ScrollBarFGColor = OrderedList->ScrollBarFGColor;
     ScrollBarBGColor = OrderedList->ScrollBarBGColor;

     //The top and bottom graphics of the scroll bar
     DrawStringWithAttribute(OrderedList->Left + OrderedList->Width + ExOrderedListScrollBarWidthOffset,OrderedList->Top,
                              ArrUp,ScrollBarBGColor|ScrollBarFGColor);
     
     DrawStringWithAttribute(OrderedList->Left + OrderedList->Width + ExOrderedListScrollBarWidthOffset,OrderedList->Height + OrderedList->Top,
                              ArrDown,ScrollBarBGColor|ScrollBarFGColor);
       
     //The middle section of the scroll bar
     FirstItemPosition = SelMoveCount( OrderedList, 0, OrderedList->FirstVisibleItem);
     LastItemPosition = SelMoveCount( OrderedList, 0, OrderedList->LastVisibleItem);
     
     FirstBarLine = ((OrderedList->Height)*(FirstItemPosition))/(OrderedList->TotalVisibleItem)  + OrderedList->Top +1;
     LastBarLine = ((OrderedList->Height)*(LastItemPosition))/(OrderedList->TotalVisibleItem)  + OrderedList->Top +1;

     for(Index = (OrderedList->Top +1); Index < (UINTN)(OrderedList->Height + OrderedList->Top) ;Index++){
         if( (Index >= FirstBarLine) && (Index < LastBarLine)){
             DrawStringWithAttribute( OrderedList->Left + OrderedList->Width + ExOrderedListScrollBarWidthOffset, Index, ScrlSel,ScrollBarBGColor|ScrollBarFGColor );
         }else{
             DrawStringWithAttribute( OrderedList->Left + OrderedList->Width + ExOrderedListScrollBarWidthOffset, Index, ScrlNSel, ScrollBarBGColor|ScrollBarFGColor );
         }
     }
       
     return EFI_SUCCESS;
}
 
/**
    Procedure:   ExOrderedListRollBack
    Description: OrderedList display from the beginning/ending
    bGoFirst : 1 - Back to the first one item
               0 - Go to the last one item
                 
    @param LISTBOX_DATA *OrderedList
    
    @retval 
**/
VOID
ExOrderedListRollBack(EXORDEREDLIST_DATA *OrderedList,BOOLEAN bGoFirst)
{
    EX_BOOT_SEQUENCE_ITEM *Buffer = NULL;
    EX_BOOT_SEQUENCE_ITEM *CurrentBuffer = NULL;
    EX_BOOT_SEQUENCE_ITEM *NextBuffer = NULL;
    UINT8                 Offset = 0;
    UINT8                 DefensI = 0;
    UINT16                Next = 0;

    if(bGoFirst){
        Next = 0;
    }else{
        Next = 5;
    }
    
    //search for current sel
    for(DefensI = 0; DefensI < OrderedList->TotalVisibleItem; DefensI++) {
        Buffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value;
        
        if(bGoFirst){
            if(Buffer->PostIndex == EX_END) {
                Next = Buffer->ItemLinked.Junction;
            }else {
                Next = Buffer->PostIndex;
            }
        }else{
            if(Buffer->PreIndex == EX_END) {
                Next = Buffer->ItemLinked.Junction;
            }else {
                Next = Buffer->PreIndex;
            }
        }

        NextBuffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value;
        
        if(NextBuffer->ItemLinked.Junction == EX_END){
            OrderedList->CurrentSel = 0;
            break;
        }
        
        if(NextBuffer->Status == EX_UEFI_ITEM || NextBuffer->Status == EX_LEGACY_ITEM){
            OrderedList->CurrentSel = Next;
            break;
        }
    }
    
    //init
    if(bGoFirst){
        OrderedList->FirstVisibleItem = 0;
        OrderedList->LastVisibleItem = ExOrderedListInitFirstLastSel(OrderedList, OrderedList->FirstVisibleItem, FALSE);// init LastVisibleItem
        gExOrderedListRollBackToFirst = FALSE;
        gExOrderedListRollBackToLast = TRUE;
    }else{
        OrderedList->LastVisibleItem = 5;
        OrderedList->FirstVisibleItem = ExOrderedListInitFirstLastSel(OrderedList, OrderedList->LastVisibleItem, TRUE);// init FirstVisibleItem;
        gExOrderedListRollBackToLast = FALSE;
        gExOrderedListRollBackToFirst = TRUE;
    }

    gExOrderedListPostIndex = OrderedList->FirstVisibleItem;

}

/**
    Procedure:   GetItemLineOffset
    Description: Support for long strings, Offset is number of extra lines
                 
    @param LISTBOX_DATA *OrderedList
    
    @retval 
**/
UINT16
GetCurrentItemLineOffset(EXORDEREDLIST_DATA *OrderedList, UINT16 PostIndex)
{
    CHAR16 *Text = NULL;
    UINTN  MaxBootStringCount = OrderedList->Width - 2;
    UINT16  Offset = 0;
    
    Text = HiiGetString(OrderedList->ExOrderedListHandle, OrderedList->ExPtrTokens[PostIndex].Option);
    
    //LEM_DEBUG (( DEBUG_INFO ," [LEM] String : %S \n" , Text )) ;

    Offset = (UINT16)(EfiStrLen(Text)/MaxBootStringCount);
    
    return Offset;
}

/**
    Procedure:   GetItemsLineOffset
    Description: Support for long strings, Offset is number of extra lines
                 
    @param LISTBOX_DATA *OrderedList
    
    @retval 
**/
UINT16
GetItemsLineOffset(EXORDEREDLIST_DATA *OrderedList, UINT16 FirstSel,UINT16 SecondSel)
{
    EX_BOOT_SEQUENCE_ITEM *Buffer = NULL;
    UINT16  Next = FirstSel;
    UINT16   OffsetCount = 0;
    UINT8   DefensI;
    BOOLEAN IsAbove;

    IsAbove = SelIfAbove(OrderedList, FirstSel, SecondSel);
    if(!IsAbove) return 0;
    
    for(DefensI = 0; DefensI < OrderedList->ItemCount; DefensI++) {
        
        OffsetCount += GetCurrentItemLineOffset(OrderedList, Next);
        
        Buffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value;
        
        if(Buffer->PostIndex == EX_END) {
            Next = Buffer->ItemLinked.Junction;
        }else {
            Next = Buffer->PostIndex;
            
        }
        
        if(((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->ItemLinked.Junction == EX_END) {
            break;
        }

        if(Next == SecondSel ){
            break;
        }

    }

    return OffsetCount;
}

/**
    Function to get items line offset, support for long string

    @param[in]  *OrderedList   A pointer to the exorderlist data. 
                bAbove : 1 Calculate from the bottom to the top 
                MoveCount : Number of calculations

    @retval EFI_SUCCESS
    
**/
UINT16
GetFollowAboveItemLineOffset(EXORDEREDLIST_DATA *OrderedList, UINT16 Current, UINT16 MoveCount, BOOLEAN bAbove)
{
    EX_BOOT_SEQUENCE_ITEM *Buffer = NULL;
    UINT16  Next = 0;
    UINT16   OffsetCount = 0;
    UINT8   DefensI;
    
    Next = Current;
    OffsetCount = 0;
    
    for(DefensI = 0; DefensI < MoveCount; DefensI++) {
        
        OffsetCount += GetCurrentItemLineOffset(OrderedList, Next);
        
        Buffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value;
        
        if(bAbove == FALSE){
            if(Buffer->PostIndex == EX_END) {
                Next = Buffer->ItemLinked.Junction;
            }else {
                Next = Buffer->PostIndex;
                
            }
        }

        if(bAbove == TRUE){
            if(Buffer->PreIndex == EX_END) {
                Next = Buffer->ItemLinked.Junction;
            }else {
                Next = Buffer->PreIndex;
            }
        }
        
        if(((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->ItemLinked.Junction == EX_END) {
            break;
        }
    }
    
    return OffsetCount;
    
}


/**
    Function to hadnle ScrollBar using mouse

    @param listbox 
    @param action 

    @retval EFI_STATUS

**/
EFI_STATUS 
ScrollBarMouseHandleAction( EXORDEREDLIST_DATA *OrderedList, ACTION_DATA *Data)
{
    EX_BOOT_SEQUENCE_ITEM *Buffer = NULL;
    CONTROL_ACTION Action;
    UINT32  MouseTop  = Data->Input.Data.MouseInfo.Top;
    UINT32  MouseLeft = Data->Input.Data.MouseInfo.Left;
    UINT32  ButtonStatus = Data->Input.Data.MouseInfo.ButtonStatus;
    UINT16  OldSel = 0;
    BOOLEAN LastAboveCurrent = FALSE;
    BOOLEAN CurrentAboveFirst = FALSE;
    BOOLEAN IsEnd = FALSE;
    
    
    Action = MapControlMouseActionHook(&Data->Input.Data.MouseInfo);
    if(gExOrderedListScrollBarFlag){
        //Check if clicked on scroll bar area
        if( ( MouseTop >= (UINT32)OrderedList->Top && 
            ( MouseTop <= (UINT32)(OrderedList->Top + OrderedList->Height)) ) && 
            ( MouseLeft == (UINT32)(OrderedList->Left + OrderedList->Width + ExOrderedListScrollBarWidthOffset)) &&
            ( (TSEMOUSE_LEFT_CLICK == ButtonStatus) || (TSEMOUSE_LEFT_DCLICK == ButtonStatus) )
          )
        {
            
            //If clicked on UP_ARROW
            if( MouseTop == (UINT32)(OrderedList->Top ) )
                
            {
                LEM_DEBUG (( DEBUG_INFO , "[LEM] Clicked on scroll bar UP_ARROW \n"));

                IsEnd = IsVisibleItemEnd( OrderedList,  OrderedList->FirstVisibleItem,  TRUE);
                if(IsEnd && OrderedList->FirstVisibleItem != 0){
                    OldSel = OrderedList->CurrentSel;
                    ExOrderedListRollBack(OrderedList,TRUE);//go the first one item
                    OrderedList->CurrentSel = OldSel;
                }else if(!IsEnd){
                    OrderedList->FirstVisibleItem = GetNextFewPostIndex( OrderedList,  OrderedList->FirstVisibleItem,  1,  TRUE);//up
                    
                    OrderedList->LastVisibleItem = GetNextFewPostIndex( OrderedList,  OrderedList->LastVisibleItem,  1,  TRUE);
                    
                    gExOrderedListPostIndex = OrderedList->FirstVisibleItem;
                    
                    LastAboveCurrent = SelIfAbove(OrderedList, OrderedList->LastVisibleItem, OrderedList->CurrentSel);
                    if(LastAboveCurrent ){
                        Buffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[OrderedList->LastVisibleItem].Value;
                        if(Buffer->Status == EX_UEFI_ITEM || Buffer->Status == EX_LEGACY_ITEM){
                            OrderedList->CurrentSel = OrderedList->LastVisibleItem;
                        }
                    }
                }

                return EFI_SUCCESS;
            }
            
            //If clicked on DOWN_ARROW
            else if( MouseTop == (UINT32) (OrderedList->Top + OrderedList->Height))   
                {
				
                    LEM_DEBUG (( DEBUG_INFO , "[LEM] Clicked on scroll bar DOWN_ARROW \n"));
                
                    IsEnd = IsVisibleItemEnd( OrderedList,  OrderedList->LastVisibleItem,  FALSE);
                    if(IsEnd){
                        OldSel = OrderedList->CurrentSel;
                        ExOrderedListRollBack(OrderedList,FALSE);//go the last one item
                        OrderedList->CurrentSel = OldSel;
                    }else{
                        OrderedList->FirstVisibleItem = GetNextFewPostIndex( OrderedList,  OrderedList->FirstVisibleItem,  1,  FALSE);//down
                         
                        OrderedList->LastVisibleItem = GetNextFewPostIndex( OrderedList,  OrderedList->LastVisibleItem,  1,  FALSE);
                         
                        gExOrderedListPostIndex = OrderedList->FirstVisibleItem;
                         
                        CurrentAboveFirst = SelIfAbove(OrderedList, OrderedList->CurrentSel, OrderedList->FirstVisibleItem);
                        if(CurrentAboveFirst){
                            Buffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[OrderedList->FirstVisibleItem].Value;
                            if(Buffer->Status == EX_UEFI_ITEM || Buffer->Status == EX_LEGACY_ITEM){
                                OrderedList->CurrentSel = OrderedList->FirstVisibleItem;
                            }
                            
                        }
                    }
                   return EFI_SUCCESS;
                }

        }
    }
    
    return EFI_SUCCESS;
}

/**
    Function to handle click on the keyboard 

    @param listbox 
    @param action 

    @retval EFI_STATUS

**/
EFI_STATUS
MoveGroupItemMethod(EXORDEREDLIST_DATA *OrderedList,  CONTROL_ACTION Action)
{
    EX_BOOT_SEQUENCE_ITEM *CurrentBuffer = NULL;
    EX_BOOT_SEQUENCE_ITEM *FirstBuffer = NULL;
    EX_BOOT_SEQUENCE_ITEM *LastBuffer = NULL;
    AMI_EFI_KEY_DATA *AmiKey = NULL;
    BOOLEAN LastAboveCurrent = FALSE;
    BOOLEAN CurrentAboveFirst = FALSE;
    BOOLEAN IsEnd = FALSE;
    UINT8   MoveCount = 0;
    
    CurrentBuffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[OrderedList->CurrentSel].Value;
    FirstBuffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[OrderedList->FirstVisibleItem].Value;
    LastBuffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[OrderedList->LastVisibleItem].Value;

    
    switch(Action)
    {
        case ControlActionPageUp:
            break;
            
        case ControlActionPageDown:
            break;
            
        case ControlActionNextUp:  
            
            //if current item is last visible item 
            IsEnd = IsVisibleItemEnd( OrderedList,  OrderedList->CurrentSel,  TRUE);
            
            if(IsEnd ){
                
                if(gExOrderedListRollBackToLast || OrderedList->FirstVisibleItem == 0){
                    ExOrderedListRollBack(OrderedList,FALSE);//go the last one item
                    break;
                }
                
                MoveCount = SelMoveCount(OrderedList, 0, OrderedList->FirstVisibleItem);
                
                OrderedList->LastVisibleItem = GetNextFewPostIndex( OrderedList,  OrderedList->LastVisibleItem,  MoveCount,  TRUE);
                
                OrderedList->FirstVisibleItem = 0;
                
                gExOrderedListPostIndex = OrderedList->FirstVisibleItem;
                
                gExOrderedListRollBackToLast = TRUE;

            }else{
                
                CurrentAboveFirst = SelIfAbove(OrderedList, OrderedList->CurrentSel, OrderedList->FirstVisibleItem);
                
                if(CurrentAboveFirst){
                    MoveCount = SelMoveCount(OrderedList, OrderedList->CurrentSel, OrderedList->FirstVisibleItem);
                    
                    OrderedList->LastVisibleItem = GetNextFewPostIndex( OrderedList,  OrderedList->LastVisibleItem,  MoveCount,  TRUE);
                    
                    OrderedList->FirstVisibleItem = OrderedList->CurrentSel ;
                    
                    gExOrderedListPostIndex = OrderedList->FirstVisibleItem;
                }
                        
            }
            
            break;
            
        case ControlActionNextDown:  
            
            //if current item is last visible item 
            IsEnd = IsVisibleItemEnd( OrderedList,  OrderedList->CurrentSel,  FALSE);
           
            
            if(IsEnd ){
                
                if(gExOrderedListRollBackToFirst  ){
                    ExOrderedListRollBack(OrderedList,TRUE);//go to the first one item
                    break;
                }
                
                if(CurrentBuffer->Block == EX_UEFI_BLOCK || CurrentBuffer->Block == EX_LEGACY_BLOCK){
                    
                    MoveCount = SelMoveCount(OrderedList, OrderedList->LastVisibleItem, 5);
                   
                    OrderedList->FirstVisibleItem = GetNextFewPostIndex( OrderedList,  OrderedList->FirstVisibleItem,  MoveCount,  FALSE);
                    
                    OrderedList->LastVisibleItem = 5;
                    
                    gExOrderedListPostIndex = OrderedList->FirstVisibleItem;
                    
                    gExOrderedListRollBackToFirst = TRUE;
                    
                }else if(CurrentBuffer->Block == EX_EXCLUDE_BLOCK){
                    
                    MoveCount = SelMoveCount(OrderedList, OrderedList->LastVisibleItem, OrderedList->CurrentSel);
                    OrderedList->FirstVisibleItem = GetNextFewPostIndex( OrderedList,  OrderedList->FirstVisibleItem,  MoveCount,  FALSE);
                    
                    OrderedList->LastVisibleItem = OrderedList->CurrentSel;
                    
                    gExOrderedListPostIndex = OrderedList->FirstVisibleItem;
                    
                    gExOrderedListRollBackToFirst = TRUE;
                }
            }else{
                LastAboveCurrent = SelIfAbove(OrderedList, OrderedList->LastVisibleItem, OrderedList->CurrentSel);
                
                if(LastAboveCurrent){
                    
                    MoveCount = SelMoveCount(OrderedList, OrderedList->LastVisibleItem, OrderedList->CurrentSel);
                    
                    OrderedList->FirstVisibleItem = GetNextFewPostIndex( OrderedList,  OrderedList->FirstVisibleItem,  MoveCount,  FALSE);
                    
                    OrderedList->LastVisibleItem = OrderedList->CurrentSel;
                    
                    gExOrderedListPostIndex = OrderedList->FirstVisibleItem;
                    
                }
            }
            

            break;
            
        case ControlActionChoose:  
            break;
            
        case ControlActionDecreament:  //-
            LastAboveCurrent = SelIfAbove(OrderedList, OrderedList->LastVisibleItem, OrderedList->CurrentSel);
            
            if(LastAboveCurrent){
                
                MoveCount = SelMoveCount(OrderedList, OrderedList->LastVisibleItem, OrderedList->CurrentSel);
                
                OrderedList->FirstVisibleItem = GetNextFewPostIndex( OrderedList,  OrderedList->FirstVisibleItem,  MoveCount,  FALSE);
                
                OrderedList->LastVisibleItem = OrderedList->CurrentSel;
                
                gExOrderedListPostIndex = OrderedList->FirstVisibleItem;
                
            }
            
            break;
            
        case ControlActionIncreament:  //+
            CurrentAboveFirst = SelIfAbove(OrderedList, OrderedList->CurrentSel, OrderedList->FirstVisibleItem);
            
            if(CurrentAboveFirst){
                MoveCount = SelMoveCount(OrderedList, OrderedList->CurrentSel, OrderedList->FirstVisibleItem);
                
                OrderedList->LastVisibleItem = GetNextFewPostIndex( OrderedList,  OrderedList->LastVisibleItem,  MoveCount,  TRUE);
                
                OrderedList->FirstVisibleItem = OrderedList->CurrentSel ;
                
                gExOrderedListPostIndex = OrderedList->FirstVisibleItem;
            }
            
            break;
            
        default:
            
            break;
            
            
    }

    
    return EFI_SUCCESS;
}

/**
    Function to handle press 'X' to switch boot option attribute

    @param listbox 
    @param action 

    @retval EFI_STATUS

**/
EFI_STATUS
SwitchShiftMoveGroupItemMethod(EXORDEREDLIST_DATA *OrderedList )
{
    EX_BOOT_SEQUENCE_ITEM *CurrentBuffer = NULL;
    EX_BOOT_SEQUENCE_ITEM *FirstBuffer = NULL;
    EX_BOOT_SEQUENCE_ITEM *LastBuffer = NULL;
    
    CurrentBuffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[OrderedList->CurrentSel].Value;
    
    if(CurrentBuffer->Block == EX_UEFI_BLOCK || CurrentBuffer->Block == EX_LEGACY_BLOCK) {
        
        OrderedList->FirstVisibleItem = GetNextFewPostIndex( OrderedList,  OrderedList->CurrentSel,  (OrderedList->Height/2),  TRUE);
        
        OrderedList->LastVisibleItem = ExOrderedListInitFirstLastSel(OrderedList, OrderedList->FirstVisibleItem, FALSE); //init LastVisibleItem
        
        gExOrderedListPostIndex = OrderedList->FirstVisibleItem;

    }else if(CurrentBuffer->Block == EX_EXCLUDE_BLOCK){

        OrderedList->LastVisibleItem = OrderedList->CurrentSel;
        
        OrderedList->FirstVisibleItem = ExOrderedListInitFirstLastSel(OrderedList, OrderedList->LastVisibleItem, TRUE); //init FirstVisibleItem
        
        gExOrderedListPostIndex = OrderedList->FirstVisibleItem;
        
    }

    return EFI_SUCCESS;
}


/**
    Function to handle the the mouse press boot option
    return WantedSel, support for scroll bar and long string
    
    @param[in]  *OrderedList  A pointer to the exorderlist data.
    @param[in]  *Data         A pointer to the handle action.

    @retval EFI_SUCCESS
    
**/
EFI_STATUS 
ExOrderedListGetWantedSel(EXORDEREDLIST_DATA *OrderedList, ACTION_DATA *Data)
{
    UINT32  MouseTop = 0;
    UINT16  Location = 0;
	
    MouseTop = Data->Input.Data.MouseInfo.Top;
    Location = (UINT16)MouseTop - OrderedList->Top ;
    
    OrderedList->WantedSel = GetNextFewPostIndexByLocation( OrderedList, OrderedList->FirstVisibleItem, Location, FALSE);
             
    return EFI_SUCCESS;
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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
