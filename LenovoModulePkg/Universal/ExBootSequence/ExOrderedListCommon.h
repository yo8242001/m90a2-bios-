//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
#ifndef _EX_ORDERED_LIST_COMMON_H_
#define _EX_ORDERED_LIST_COMMON_H_ 
#ifdef __cplusplus
extern "C" {
#endif

//-------------------------------------------------------------------------
// Include Files
//-------------------------------------------------------------------------

//-------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//-------------------------------------------------------------------------

//for ScrollBar
UINT32   gExOrderedListScrollBarTop = 0, gExOrderedListScrollBarBottom = 0;
BOOLEAN  gExOrderedListScrollBarFlag = FALSE;
UINTN    gVisibleBootStringCount = 0;
UINT16   gExOrderedListPostIndex = 0;
BOOLEAN  gScrollBarInitialized = FALSE;
BOOLEAN  gExOrderedListRollBackToFirst = FALSE;
BOOLEAN  gExOrderedListRollBackToLast = FALSE;
UINT16   gExOrderedListVisibleItemCount = 0;

#define  ExOrderedListScrollBarWidthOffset  2

//-------------------------------------------------------------------------
// Internal Function Declaration
//-------------------------------------------------------------------------
 
 UINT16 GetNextFewPostIndex(EXORDEREDLIST_DATA *OrderedList, UINT16 CurrentSel, UINT16 MoveCount, BOOLEAN bUp);
 UINT16 GetNextFewPostIndexByLocation(EXORDEREDLIST_DATA *OrderedList, UINT16 CurrentSel, UINT16 Location, BOOLEAN bUp);
 BOOLEAN  SelIfAbove(EXORDEREDLIST_DATA *OrderedList,UINT16 FirstSel,UINT16 SecondSel);
 UINT8 SelMoveCount(EXORDEREDLIST_DATA *OrderedList,UINT16 PreSel,UINT16 AfterSel);
 UINT16  SelDistanceCount(EXORDEREDLIST_DATA *OrderedList,UINT16 FirstSel,UINT16 SecondSel);
 BOOLEAN IsVisibleItemEnd(EXORDEREDLIST_DATA *OrderedList, UINT16 CurrentSel, BOOLEAN bUp);
 UINT16 ExOrderedListInitFirstLastSel(EXORDEREDLIST_DATA *OrderedList,UINT16 CurrentSel,BOOLEAN bInitFirstSel);
 VOID  EstimateExOrderedListScrollBar(EXORDEREDLIST_DATA *OrderedList);
 EFI_STATUS ExOrderedListDrawScrollBar(EXORDEREDLIST_DATA *OrderedList);
 VOID ExOrderedListRollBack(EXORDEREDLIST_DATA *OrderedList,BOOLEAN bGoFirst);
 UINT16 GetCurrentItemLineOffset(EXORDEREDLIST_DATA *OrderedList, UINT16 PostIndex);
 UINT16 GetItemsLineOffset(EXORDEREDLIST_DATA *OrderedList, UINT16 FirstSel,UINT16 SecondSel);
 UINT8  GetFrontItemLineOffset(EXORDEREDLIST_DATA *OrderedList, UINT16 MoveCount);
 EFI_STATUS ScrollBarMouseHandleAction( EXORDEREDLIST_DATA *OrderedList, ACTION_DATA *Data);
 EFI_STATUS MoveGroupItemMethod(EXORDEREDLIST_DATA *OrderedList,  CONTROL_ACTION Action);
 EFI_STATUS SwitchShiftMoveGroupItemMethod(EXORDEREDLIST_DATA *OrderedList );
 EFI_STATUS ExOrderedListGetWantedSel(EXORDEREDLIST_DATA *OrderedList, ACTION_DATA *Data);
 UINT16 GetFollowAboveItemLineOffset(EXORDEREDLIST_DATA *OrderedList, UINT16 Current, UINT16 MoveCount, BOOLEAN bAbove);

 //-------------------------------------------------------------------------
// External Function/Variable Declaration
//-------------------------------------------------------------------------



/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
