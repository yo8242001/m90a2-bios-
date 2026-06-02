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
// $Header:\LenovoPkg\Universal\ExBootSequence\ExOrderedList.c
//
// $Revision:1 $
//
// $Date: 2018/04/23 11:20:49 IvanHu $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\ExBootSequence\ExOrderedList.c $
//
// 1. 2018/04/23 11:20:49 IvanHu $
//   Initial Version.
//
//******************************************************************************
/**
    Name: ExOrderedList.c
    
    Description: 
    
**/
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
#include "ExOrderedListCommon.h" // EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324.  +
#include <Library/MemoryAllocationLib.h> //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003++

#if TSE_CLANG_SUPPORT
#define HiiGetString TseHiiGetString
#endif
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
//Beyond this length, the string will overflows, need to do a break line
#define MAX_BOOT_ORDER_STRING_ROW_COUNT 60 
static CHAR16 *gFirstBootLine = NULL;
static CHAR16 *gSecondBootLine = NULL;
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------
extern EX_BOOT_ITEM_DISPATCHER_PROTOCOL *gExBootItemDispatcherProtocol;
extern EFI_GUID gExBootItemDispatcherProtocolGuid;

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------
CHAR16* GetItemTypeString(EX_BOOT_SEQUENCE_ITEM *OrderedList);
EFI_STATUS ExOrderedListDrawMethod(EXORDEREDLIST_DATA *OrderedList, UINT8 PostIndex, UINT16 Pos);
EFI_STATUS MoveSelceBarMethod(EXORDEREDLIST_DATA *OrderedList, CONTROL_ACTION Action);
EFI_STATUS ShiftMoveSelceBarMethod(EXORDEREDLIST_DATA *OrderedList, CONTROL_ACTION Action);
EFI_STATUS SwitchShiftSelceBarMethod(EXORDEREDLIST_DATA *OrderedList);

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------
EXORDEREDLIST_DATA *gExPrimaryOrderedList = NULL;
EXORDEREDLIST_DATA *gExAutoMaticOrderedList = NULL;
EXORDEREDLIST_DATA *gExErrorBootOrderedList = NULL;
EXORDEREDLIST_DATA *gExManufactureOrderedList = NULL;

EXORDEREDLIST_METHODS gExOrderedList =
{
    ExOrderedListCreate,
    ExOrderedListDestroy,
    ExOrderedListInitialize,
    ExOrderedListDraw,
    ExOrderedListHandleAction,
    ExOrderedListSetCallback,
    ExOrderedListSetFocus,
    ExOrderedListSetPosition,
    ExOrderedListSetDimensions,
    ExOrderedListSetAttributes,
    ExOrderedListGetControlHeight
};

/**
    Function to Create a Ordered List

    @param[in]   **Object   A pointer to the pointer to the exorderlist data.
    
    @retval EFI_SUCCESS
    
**/
EFI_STATUS 
ExOrderedListCreate(EXORDEREDLIST_DATA **Object)
{
    EFI_STATUS Status = EFI_OUT_OF_RESOURCES;

    if(*Object == NULL ) {
        *Object = EfiLibAllocateZeroPool( sizeof(EXORDEREDLIST_DATA));

        if(*Object == NULL)
            return Status;
    }
#if defined LENOVO_TSE_BUILD
    Status = gControl.Create(Object);

    if(!EFI_ERROR(Status))
        (*Object)->Methods = &gExOrderedList;
#endif
    return Status;
}

/**
    Function to Destroy a Ordered List.

    @param[in]   *Object   A pointer to the exorderlist data.
    @param[in]   FreeMem   The order to free memory.

    @retval EFI_SUCCESS
    
**/
EFI_STATUS 
ExOrderedListDestroy(EXORDEREDLIST_DATA *Object, BOOLEAN FreeMem)
{
    EFI_STATUS Status = EFI_SUCCESS;
#if defined LENOVO_TSE_BUILD
    Status = gControl.Destroy(Object, FALSE);
#endif
    if(FreeMem) {
        MemFreePointer( (VOID **)&(Object->ExPtrTokens));
        MemFreePointer( (VOID **)&Object );
    }
    
    return Status;
}

/**
    Function to initialize a Ordered List.

    @param[in]  *OrderedList  A pointer to the exorderlist data.
    @param[in]  *Data         A pointer to the data that user want to initialize.

    @retval EFI_SUCCESS
    
**/
EFI_STATUS 
ExOrderedListInitialize(EXORDEREDLIST_DATA *OrderedList, VOID *Data)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINT8 i = 0, j = 0;
    VARIABLE_INFO *VarInfo = NULL;
    EX_BOOT_ITEM_STRUCT *ItemBuffer = NULL;
    EFI_IFR_ORDERED_LIST *IfrOrderedList = NULL;
    EX_BOOT_SEQUENCE_ITEM *ExBootSequenceItem = NULL;
    UINTN ExBootSequenceItemSize = 0;
    UINT16 ItemCount = 0;
    CHAR16 *TypeString = NULL;
    UINT16 Index = 0;
    CHAR16 String[100] = {0};
    UINT8 Flag = 0xff;
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. >> +
	UINTN    StringLen = 0;
    UINTN    Count = 0;
    UINTN    MaxBootStringCount = MAX_BOOT_ORDER_STRING_ROW_COUNT;
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. << +
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] ExOrderedListInitialize \n" )) ;
    
    if(gExBootItemDispatcherProtocol == NULL) {
        Status = pBS->LocateProtocol(&gExBootItemDispatcherProtocolGuid, NULL, &gExBootItemDispatcherProtocol);
    }
    
    VarInfo = VarGetVariableInfoIndex(((CONTROL_INFO *)Data)->ControlVariable);

    if(EfiCompareGuid(&gExBootManagerGuid, &(VarInfo->VariableGuid))) {
        if(!EfiStrCmp(ExPrimaryBootSequenceVarName, VarInfo->VariableName)) {
            ExBootSequenceItem = VarGetNvramName(ExPrimaryBootSequenceVarName, &gExBootManagerGuid, NULL, &ExBootSequenceItemSize);
            ItemCount = (UINT16)(ExBootSequenceItemSize/sizeof(EX_BOOT_SEQUENCE_ITEM));
            Flag = 0;
        }else if(!EfiStrCmp(ExAutoMaticBootSequenceVarName, VarInfo->VariableName)) {
            ExBootSequenceItem = VarGetNvramName(ExAutoMaticBootSequenceVarName, &gExBootManagerGuid, NULL, &ExBootSequenceItemSize);
            ItemCount = (UINT16)(ExBootSequenceItemSize/sizeof(EX_BOOT_SEQUENCE_ITEM));
            Flag = 1;
        }else if(!EfiStrCmp(ExErrorBootSequenceVarName, VarInfo->VariableName)) {
            ExBootSequenceItem = VarGetNvramName(ExErrorBootSequenceVarName, &gExBootManagerGuid, NULL, &ExBootSequenceItemSize);
            ItemCount = (UINT16)(ExBootSequenceItemSize/sizeof(EX_BOOT_SEQUENCE_ITEM));
            Flag = 2;
        }else if(!EfiStrCmp(ExManufactureBootSequenceVarName, VarInfo->VariableName)) {
            ExBootSequenceItem = VarGetNvramName(ExManufactureBootSequenceVarName, &gExBootManagerGuid, NULL, &ExBootSequenceItemSize);
            ItemCount = (UINT16)(ExBootSequenceItemSize/sizeof(EX_BOOT_SEQUENCE_ITEM));
            Flag = 3;
        }else {
            Flag = 0xff;
        }
    }
    
    //Here 
#if defined LENOVO_TSE_BUILD
    Status = gControl.Initialize(OrderedList, Data);
    if(EFI_ERROR(Status))
        return Status;
#endif
    
    OrderedList->ExOrderedListHandle = OrderedList->ControlData.ControlHandle;
    IfrOrderedList = (EFI_IFR_ORDERED_LIST*)OrderedList->ControlData.ControlPtr;
    
    if(OrderedList->ExPtrTokens != NULL )
        MemFreePointer( (VOID **)&(OrderedList));
    
    OrderedList->ItemCount = ItemCount;
    OrderedList->ExPtrTokens = EfiLibAllocatePool(OrderedList->ItemCount * sizeof(EXPTRTOKENS));
    
    
    if(OrderedList->ExPtrTokens == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }else {
        
        if(ItemCount > 5) {
            OrderedList->CurrentSel = 6;
        }else {
            OrderedList->CurrentSel = 0xff;
        }
        
        pBS->SetMem(OrderedList->ExPtrTokens, OrderedList->ItemCount* sizeof(EXPTRTOKENS), 0xFF);
        
        for(i = 0; i < OrderedList->ItemCount && ExBootSequenceItem[i].ItemType != 0xff; i++) {
            
            OrderedList->ExPtrTokens[i].Value =*(UINT64 *)&ExBootSequenceItem[i];
            
            TypeString = GetItemTypeString(&ExBootSequenceItem[i]);
            
            pBS->SetMem(String, 100, 0);
            
            if(ExBootSequenceItem[i].Status == EX_VISABLE_TITLE || ExBootSequenceItem[i].Status == EX_INVISABLE_TITLE) {
                SPrint(String, 100, L"%s", TypeString);
            }else {
                Index = ExBootSequenceItem[i].ItemLinked.Index;
                
                Status = gExBootItemDispatcherProtocol->GetExBootItem(ExBootSequenceItem[i].OptionNum, &ItemBuffer);
                if(!EFI_ERROR(Status)) {
                    if(ExBootSequenceItem[i].ItemType == EX_PCIE_SLOT_DEVICE && ItemBuffer->TypeString != NULL){
                        SPrint(String, 100, L"%s [%s]", ItemBuffer->TypeString, ItemBuffer->String);
                    }else{
                        SPrint(String, 100, L"%s %d [%s]", TypeString, Index, ItemBuffer->String);
                    }
                }else {
                    SPrint(String, 100, L"%s %d", TypeString, Index);
                }
            }
            LEM_DEBUG (( DEBUG_VERBOSE , "  String %S \n" , String )) ;
            OrderedList->ExPtrTokens[i].Option =  HiiAddString(OrderedList->ControlData.ControlHandle, String);
            LEM_DEBUG (( DEBUG_VERBOSE , "  OrderedList->ExPtrTokens[i].Option %x \n", OrderedList->ExPtrTokens[i].Option));
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. >> +
            
            //Count total visible string, support for long string 
            StringLen = EfiStrLen(String);
            MaxBootStringCount = OrderedList->Width - 2;
            
            Count = (StringLen/MaxBootStringCount) +1; 
            gVisibleBootStringCount += Count;
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. << +
        }
        
        
        SetControlColorsHook(&(OrderedList->BGColor), &(OrderedList->FGColor), NULL, NULL, &(OrderedList->SelBGColor), &(OrderedList->SelFGColor),
                               NULL, &(OrderedList->NotSelFGColor), NULL, NULL, NULL, NULL , NULL, NULL, NULL);
        OrderedList->SubFGColor = EFI_DARKGRAY;
    } 
    
    switch(Flag) {
        case 0:
            gExPrimaryOrderedList = OrderedList;
            break;
        case 1:
            gExAutoMaticOrderedList = OrderedList;
            break;
        case 2:
            gExErrorBootOrderedList = OrderedList;
            break;
        case 3:
            gExManufactureOrderedList = OrderedList;
            break;
        default :
            break;
    }
    return EFI_SUCCESS;
}

/**
    Function to draw a Ordered List.

    @param[in]  *OrderedList  A pointer to the exorderlist data.

    @retval EFI_SUCCESS
    
**/
EFI_STATUS
ExOrderedListDraw(EXORDEREDLIST_DATA *OrderedList)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINT8 PostIndex = 0;
    UINT16 Pos = 0; 
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. >> +
    
    //Init Scroll Bar 
    if(!gScrollBarInitialized){
        EstimateExOrderedListScrollBar (OrderedList);
    }
	
    //Draw Scroll Bar 
    if(gExOrderedListScrollBarFlag){
        ExOrderedListDrawScrollBar(OrderedList);
		//get next string ID
        PostIndex = (UINT8)gExOrderedListPostIndex;
    }
	
	//Draw Boot Options
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. << +    
    Status = ExOrderedListDrawMethod(OrderedList, PostIndex, Pos);
    
    FlushLines(OrderedList->Top, OrderedList->Top+(OrderedList->ItemCount));
    
    return Status;
}

/**
    Function to handle the Ordered List.

    @param[in]  *OrderedList  A pointer to the exorderlist data.
    @param[in]  *Data         A pointer to the handle action.

    @retval EFI_SUCCESS
    
**/
EFI_STATUS 
ExOrderedListHandleAction(EXORDEREDLIST_DATA *OrderedList, ACTION_DATA *Data)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    CONTROL_ACTION Action = ControlActionUnknown;
    EX_BOOT_SEQUENCE_ITEM *Buffer = NULL;
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. >> *
    UINT32 MouseLeft = 0;
    UINT32 SrollBarLeft = 0;
    UINT32 ButtonStatus = 0;
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. << *
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] ExOrderedListHandleAction %x\n",Data->Input.Type));
    if(Data->Input.Type == ACTION_TYPE_MOUSE) {
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. >> *        
        MouseLeft = Data->Input.Data.MouseInfo.Left;
        SrollBarLeft = OrderedList->Left + OrderedList->Width + ExOrderedListScrollBarWidthOffset;
        ButtonStatus = Data->Input.Data.MouseInfo.ButtonStatus;
        
        if(ButtonStatus == TSEMOUSE_LEFT_CLICK) {
            
            if( MouseLeft < SrollBarLeft){
                 ExOrderedListGetWantedSel(OrderedList,Data);
                 Status = MoveSelceBarMethod(OrderedList, ControlActionChoose); 
            }else if(gExOrderedListScrollBarFlag){
                     Status = ScrollBarMouseHandleAction(OrderedList,Data); 
            }
            
            return Status;
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. << *
        }
    }
    if((Data->Input.Type == ACTION_TYPE_KEY)) {
        
        Buffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[OrderedList->CurrentSel].Value;

        Action = MapControlKeysHook(Data->Input.Data.AmiKey);


        if(!OrderedList->ControlFocus)
            return Status;

        switch(Action) {
        
            case ControlActionNextDown :
                Status = MoveSelceBarMethod(OrderedList, ControlActionNextDown);
                break;
            case ControlActionNextUp:
                Status = MoveSelceBarMethod(OrderedList, ControlActionNextUp);
                break;
            case ControlActionNextLeft:
                Status = EFI_SUCCESS;
                break;
            case ControlActionNextRight:
                Status = EFI_SUCCESS;
                break;
            case ControlActionIncreament:            
                Status = ShiftMoveSelceBarMethod(OrderedList, ControlActionIncreament);
                break;
            case ControlActionDecreament:            
                Status = ShiftMoveSelceBarMethod(OrderedList, ControlActionDecreament);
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
                
                    if(AmiKey->Key.ScanCode == SCAN_NULL) {
                        if((AmiKey->Key.UnicodeChar ==  L'x') || (AmiKey->Key.UnicodeChar ==  L'X')) {
                    
                            Status = SwitchShiftSelceBarMethod(OrderedList);
                            Status = EFI_SUCCESS;
                        }
                    }
                }
                break;
            
        }
    }
    
    return Status;
}

/**
    Function to set callback for the Ordered List.

    @param[in]  *OrderedList  A pointer to the exorderlist data.
    @param[in]  *Container
    @param[in]  Callback
    @param[in]  *Cookie

    @retval EFI_SUCCESS
    
**/
EFI_STATUS 
ExOrderedListSetCallback(EXORDEREDLIST_DATA *OrderedList, OBJECT_DATA *Container, OBJECT_CALLBACK Callback, VOID *Cookie)
{
#if defined LENOVO_TSE_BUILD
    return gPopupSel.SetCallback(OrderedList, Container, Callback, Cookie);
#else
    return EFI_SUCCESS;
#endif
}

/**
    Function to set callback for the Ordered List.

    @param[in]  *OrderedList  A pointer to the exorderlist data.
    @param[in]  Focus

    @retval EFI_SUCCESS
    
**/
EFI_STATUS 
ExOrderedListSetFocus(EXORDEREDLIST_DATA *OrderedList, BOOLEAN Focus)
{    
#if defined LENOVO_TSE_BUILD
    return gPopupSel.SetFocus((CONTROL_DATA*)OrderedList, Focus);
#else
    return EFI_SUCCESS ;
#endif
}

/**
    Function to set position for the Ordered List.

    @param[in]  *OrderedList  A pointer to the exorderlist data.
    @param[in]  Left
    @param[in]  Top

    @retval EFI_SUCCESS
    
**/
EFI_STATUS 
ExOrderedListSetPosition(EXORDEREDLIST_DATA *OrderedList, UINT16 Left, UINT16 Top )
{
#if defined LENOVO_TSE_BUILD
    return gPopupSel.SetPosition((CONTROL_DATA*)OrderedList, Left, Top);
#else
    return EFI_SUCCESS ;
#endif
}

/**
    Function to set position for the Ordered List.

    @param[in]  *OrderedList  A pointer to the exorderlist data.
    @param[in]  Width
    @param[in]  Height

    @retval EFI_SUCCESS
    
**/
EFI_STATUS 
ExOrderedListSetDimensions(EXORDEREDLIST_DATA *OrderedList, UINT16 Width, UINT16 Height)
{    
#if defined LENOVO_TSE_BUILD
    return gPopupSel.SetDimensions((CONTROL_DATA*)OrderedList, Width, Height);
#else
    return EFI_SUCCESS ;
#endif
}

/**
    Function to set attributes for the Ordered List.

    @param[in]  *OrderedList  A pointer to the exorderlist data.
    @param[in]  FGColor
    @param[in]  BGColor

    @retval EFI_SUCCESS
    
**/
EFI_STATUS 
ExOrderedListSetAttributes(EXORDEREDLIST_DATA *OrderedList, UINT8 FGColor, UINT8 BGColor)
{
#if defined LENOVO_TSE_BUILD
    return gPopupSel.SetAttributes( (CONTROL_DATA*)OrderedList, FGColor, BGColor);
#else
    return EFI_SUCCESS ;
#endif
}

/**
    Function used to the Ordered List height.

    @param[in]  *OrderedList  A pointer to the exorderlist data.
    @param[in]  Height

    @retval EFI_SUCCESS
    
**/
EFI_STATUS 
ExOrderedListGetControlHeight(EXORDEREDLIST_DATA *OrderedList, VOID* Frame, UINT16 *Height)
{
    EFI_STATUS Status = EFI_SUCCESS;
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. >> +
    UINT16     TempHeight = 0;
    
    TempHeight = (UINT16)(gMaxRows - OrderedList->Top - 4);// 4: Help information below + Blank line
    *Height = TempHeight;
    
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. << +
    return Status;
}

/**
    Function to get the type string.

    @param[in]  *Data   A pointer to the data.

    @retval CHAR16*
    
**/
CHAR16*
GetItemTypeString(EX_BOOT_SEQUENCE_ITEM *Data)
{
    CHAR16 *String = NULL;
    UINT16 i = 0;
    
    for(i = 0; ;i++) {
        
        if(gExBootSequencString[i].StringType == EX_END)
            break;
        
        if(Data->ItemType == gExBootSequencString[i].StringType) {
            String = HiiGetString(gHiiHandle, gExBootSequencString[i].StrName);
            return String;
        }
    }
    String = HiiGetString(gHiiHandle, STRING_TOKEN(STR_EMPTY));
    return String;
}
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
/**
    SplitOrderedListString: Split a boot order string into two, so that we can display separately in two lines.
                            We assume that there must be blank in the boot string.
                     
    @param[in] SplitCount: Cut from here
    @retval EFI_SUCCESS
    
**/
void
SplitOrderedListString(CHAR16 *Text, UINTN SplitCount)
{
    CHAR16        *String;
    UINTN         BaseCount = SplitCount;

    //Split the line in the space key
    String = StrDup( Text );
    while(String[BaseCount] != L' '){
          if( BaseCount == 0 ) {
              break;
          }
          BaseCount--;
    }
    
    gFirstBootLine = AllocateZeroPool( (EfiStrLen( String ) + 1) * sizeof(CHAR16) );
    gSecondBootLine = AllocateZeroPool( (EfiStrLen( String ) + 1) * sizeof(CHAR16) );

    StrnCpy( gFirstBootLine, String, BaseCount); 
    StrCpy( gSecondBootLine, (String + BaseCount + 1) );//not include blank
}
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
/**
    Function to display string.

    @param[in]  *OrderedList   A pointer to the exorderlist data.
    @param[in]  PostIndex
    @param[in]  Pos   

    @retval EFI_SUCCESS
    
**/
EFI_STATUS
ExOrderedListDrawMethod(EXORDEREDLIST_DATA *OrderedList, UINT8 PostIndex, UINT16 Pos)
{
    EX_BOOT_SEQUENCE_ITEM *Buffer = NULL;
    CHAR16 *Text = NULL;
    UINT16 Indent = 2;
    UINT16 FGColor, BGColor;
    UINTN  MaxBootStringCount = MAX_BOOT_ORDER_STRING_ROW_COUNT; //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003++
    
    Buffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[PostIndex].Value;
    
    if(Buffer->ItemLinked.Junction == EX_END && Buffer->PostIndex == EX_END) return EFI_SUCCESS;
    if(Pos > OrderedList->ItemCount) return EFI_SUCCESS;
    
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. >> +
    if(Pos > (OrderedList->Height ) ) {
        return EFI_SUCCESS;
    }

// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. << +
    if(Buffer->Status != EX_INVISABLE_TITLE) {

        BGColor = OrderedList->BGColor;
        if(Buffer->Status == EX_VISABLE_TITLE) {
            FGColor = OrderedList->SubFGColor;
        } 
        if(Buffer->Status == EX_UEFI_ITEM || Buffer->Status == EX_LEGACY_ITEM) {
            FGColor = OrderedList->NotSelFGColor;
        }
        if(OrderedList->CurrentSel == PostIndex) {
            FGColor = OrderedList->SelFGColor;
        }

        Text = HiiGetString(OrderedList->ExOrderedListHandle, OrderedList->ExPtrTokens[PostIndex].Option);
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. >> *
        MaxBootStringCount = OrderedList->Width - 2;
        if( EfiStrLen(Text) > MaxBootStringCount){
            SplitOrderedListString(Text,MaxBootStringCount);//split string
            
            DrawStringWithAttribute(OrderedList->Left + Indent, OrderedList->Top + Pos, (CHAR16*)gFirstBootLine, BGColor|FGColor);
            if(Pos < OrderedList->Height){
                DrawStringWithAttribute(OrderedList->Left + Indent, OrderedList->Top + Pos + 1, (CHAR16*)gSecondBootLine, BGColor|FGColor);
                Pos++;
            }
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. << *
        }else{
            DrawStringWithAttribute(OrderedList->Left + Indent, OrderedList->Top + Pos, (CHAR16*)Text, BGColor|FGColor);
        }
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
        PostIndex = Buffer->PostIndex;
    }else {
        PostIndex = Buffer->ItemLinked.Junction;
    }

    Pos++;
    
    ExOrderedListDrawMethod(OrderedList, PostIndex, Pos);
    
    return EFI_SUCCESS;
}

/**
    Function to ...

    @param[in]  *OrderedList   A pointer to the exorderlist data.
    @param[in]  Action  

    @retval EFI_SUCCESS
    
**/
EFI_STATUS
MoveSelceBarMethod(EXORDEREDLIST_DATA *OrderedList, CONTROL_ACTION Action)
{
    EFI_STATUS Status = EFI_SUCCESS;
    EX_BOOT_SEQUENCE_ITEM *Buffer = NULL;
    UINT8 DefensI = 0;
    UINT16 Next = OrderedList->CurrentSel;
    
    if(Action == ControlActionNextUp || Action == ControlActionNextDown) {

        for(DefensI = 0; DefensI < OrderedList->ItemCount; DefensI++) {
            
            Buffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value;

            if(Action == ControlActionNextDown) {
                 
                if(Buffer->PostIndex == EX_END) {
                    Next = Buffer->ItemLinked.Junction;
                }else {
                    Next = Buffer->PostIndex;
                }
            }
            
            if(Action == ControlActionNextUp) {
                 
                if(Buffer->PreIndex == EX_END) {
                    Next = Buffer->ItemLinked.Junction;
                }else {
                    Next = Buffer->PreIndex;
                }
            }

            if(((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->ItemLinked.Junction == EX_END) {
                break;
            }
            
            if(((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->Status == EX_UEFI_ITEM || ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->Status == EX_LEGACY_ITEM) {
                OrderedList->CurrentSel = Next;
                break;
            }
        }
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. >> +
        
        if(gExOrderedListScrollBarFlag){
            MoveGroupItemMethod(OrderedList,Action);
        }
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. << +
    }
    
    if(Action == ControlActionChoose) {
        if(OrderedList->WantedSel > OrderedList->ItemCount) {
            OrderedList->WantedSel = 0;
            return Status;
        }
            
        for(DefensI = 0, Next = 0; DefensI < OrderedList->ItemCount; DefensI++) {
            
            Buffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value;
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. >> *
           // if(DefensI == OrderedList->WantedSel) break;
            if(Next == OrderedList->WantedSel){
                break;
            }
            
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. << *            
            if(Buffer->PostIndex == EX_END) {
                Next = Buffer->ItemLinked.Junction;
            }else {
                Next = Buffer->PostIndex;
            }
            if(Buffer->ItemLinked.Junction == EX_END && Buffer->PostIndex == EX_END) {
                break;
            }
        }
        if(Buffer->Status != EX_VISABLE_TITLE && Buffer->Status != EX_INVISABLE_TITLE) {
            OrderedList->CurrentSel = Next;
        }
        OrderedList->WantedSel = 0;
    }
    
    return Status;
}

/**
    Function to ...

    @param[in]  *OrderedList   A pointer to the exorderlist data.
    @param[in]  Action  

    @retval EFI_SUCCESS
    
**/
EFI_STATUS
ShiftMoveSelceBarMethod(EXORDEREDLIST_DATA *OrderedList, CONTROL_ACTION Action)
{
    EFI_STATUS Status = EFI_SUCCESS;
    EX_BOOT_SEQUENCE_ITEM *Buffer = NULL;
    UINT8 DefensI = 0;
    UINT8 Next = 0, BackNext = 0 , NextNext = 0;
    
    for(DefensI = 0; DefensI < OrderedList->ItemCount; DefensI++) {
        
        Buffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[OrderedList->CurrentSel].Value;
        
        if(Buffer->Block == EX_EXCLUDE_BLOCK) 
            break;
        
        if(Action == ControlActionDecreament) {
            Next = Buffer->PostIndex;
            BackNext = Buffer->PreIndex;
        }
        if(Action == ControlActionIncreament) {
            Next = Buffer->PreIndex;
            BackNext = Buffer->PostIndex;
        }

        if(Action == ControlActionDecreament) {
            if((NextNext = ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->PostIndex) == EX_END)
                break;
            ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[BackNext].Value)->PostIndex = Next;
            ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->PostIndex = (UINT8)OrderedList->CurrentSel;
            ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[OrderedList->CurrentSel].Value)->PostIndex = NextNext;
            ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->PreIndex = BackNext;
            ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[OrderedList->CurrentSel].Value)->PreIndex = Next;
            ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[NextNext].Value)->PreIndex = (UINT8)OrderedList->CurrentSel;
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. >> +
            
            if(gExOrderedListScrollBarFlag){
                MoveGroupItemMethod(OrderedList,Action);
            }
            
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. << +
        }
        if(Action == ControlActionIncreament) {
            if((NextNext = ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->PreIndex) == EX_END)
                break;
            ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[BackNext].Value)->PreIndex = Next;
            ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->PreIndex = (UINT8)OrderedList->CurrentSel;
            ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[OrderedList->CurrentSel].Value)->PreIndex = NextNext;
            ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[NextNext].Value)->PostIndex = (UINT8)OrderedList->CurrentSel;
            ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[OrderedList->CurrentSel].Value)->PostIndex = Next;
            ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Next].Value)->PostIndex = BackNext;
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. >> +
            
            if(gExOrderedListScrollBarFlag){
                MoveGroupItemMethod(OrderedList,Action);
            }
            
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. << +
        }
        
        break;
    }
    
    return Status;
}

/**
    Function to ...

    @param[in]  *OrderedList   A pointer to the exorderlist data.

    @retval EFI_SUCCESS
    
**/
EFI_STATUS
SwitchShiftSelceBarMethod(EXORDEREDLIST_DATA *OrderedList)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT8 i = 0;
    EX_BOOT_SEQUENCE_ITEM *Buffer = NULL;
    EX_BOOT_SEQUENCE_ITEM *EndBuffer = NULL;
    UINT16 Current = OrderedList->CurrentSel;
    UINT16 SwithedBlock = 0;
    UINT16 EndIndex = 0;
    
    Buffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Current].Value;
    
    if(Buffer->Block == EX_UEFI_BLOCK || Buffer->Block == EX_LEGACY_BLOCK) {
        SwithedBlock = EX_EXCLUDE_BLOCK;
        EndIndex = 5;
    } else {
        if(Buffer->Block == EX_EXCLUDE_BLOCK) {
            if(Buffer->Status == EX_UEFI_ITEM) {
                SwithedBlock = EX_UEFI_BLOCK;
                EndIndex = 1;
            } else {
                SwithedBlock = EX_LEGACY_BLOCK;
                EndIndex = 3;
            }
        }
    }

    
    ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Buffer->PreIndex].Value)->PostIndex = Buffer->PostIndex;
    ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[Buffer->PostIndex].Value)->PreIndex = Buffer->PreIndex;
    
    EndBuffer = (EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[EndIndex].Value;
    
    ((EX_BOOT_SEQUENCE_ITEM*)&OrderedList->ExPtrTokens[EndBuffer->PreIndex].Value)->PostIndex = (UINT8)Current;
    Buffer->PreIndex = EndBuffer->PreIndex;
   
    Buffer->PostIndex = (UINT8)EndIndex;
    EndBuffer->PreIndex = (UINT8)Current;
    
    Buffer->Block = SwithedBlock; 
    
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. >> +
    if(gExOrderedListScrollBarFlag ){
        SwitchShiftMoveGroupItemMethod(OrderedList);
    }
// EIP603145 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0324. << +
    return Status;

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
