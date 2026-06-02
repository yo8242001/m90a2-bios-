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
// $Header:\LenovoPkg\Universal\ExBootSequence\ExPopupBox.c $
//
// $Revision:1 $
//
// $Date: 2018/04/23 11:20:49 IvanHu $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\ExBootSequence\ExPopupBox.c $
//
// 1. 2018/04/23 11:20:49 IvanHu $
//   Initial Version.
//
//******************************************************************************

/**
    Name: ExPopupBox.c 
    
    Description: 
    
**/
//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include "minisetup.h"
#include "ExPopupBox.h"


#if TSE_CLANG_SUPPORT
#define HiiGetString TseHiiGetString
#endif

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------
static BOOLEAN ButtonOnExPopupBoxScroll = FALSE;
static BOOLEAN ScrollBarMoveAction = FALSE;
static INT32 ButtonVaryingPosition = 0;
static INT32 ButtonInitialPosition = 0;
static UINT32 gExPopupBoxScrollBarBottom = 0;
static UINT32 gExPopupBoxScrollBarTop = 0;
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
BOOLEAN gDeploymentMode    = FALSE; 
BOOLEAN gMaintenanceMode   = FALSE; 
BOOLEAN gDisplayAgain = FALSE;
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
VOID SetExPopupBoxTitle(EXPOPUPBOX_DATA *ExPopupBox, CHAR16 **pStr, UINT16 Token);
VOID SetExPopupBoxHelp1(EXPOPUPBOX_DATA *ExPopupBox, CHAR16 **pStr,UINT16 Token);
VOID SetExPopupBoxCommonFields(EXPOPUPBOX_DATA *ExPopupBox);
//UINTN ExPopupBoxSupportLineCount(CHAR16 *line, UINT16 *Width);
EFI_STATUS MouseExPopupBoxScrollBarMove(EXPOPUPBOX_DATA *ExPopupBox, BOOLEAN bScrollUp, UINT16 Size);
EFI_STATUS MouseExPopupBoxHandleAction(EXPOPUPBOX_DATA *ExPopupBox, ACTION_DATA *Data);
BOOLEAN SingleClickActivation (VOID); 
//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------
EXPOPUPBOX_METHODS gExPopupBox =
{
    ExPopupBoxCreate,
    ExPopupBoxDestroy,
    ExPopupBoxInitialize,
    ExPopupBoxDraw,
    ExPopupBoxHandleAction,
    ExPopupBoxSetCallback,
    ExPopupBoxSetFocus,
    ExPopupBoxSetPosition,
    ExPopupBoxSetDimensions,
    ExPopupBoxSetAttributes,
    ExPopupBoxGetControlHeight,
};

/**
    Function to create a ExPopupBox, which use the Popup controls.

    @param[in]  **Object   A pointer to the pointer to pop up box data.

    @retval EFI_SUCCESS
    
**/
EFI_STATUS
ExPopupBoxCreate(EXPOPUPBOX_DATA **Object)
{
    EFI_STATUS Status = EFI_OUT_OF_RESOURCES;

    if(*Object == NULL) {
        
        *Object = EfiLibAllocateZeroPool(sizeof(EXPOPUPBOX_DATA));

        if (*Object == NULL)
            return Status;
    }
#if defined LENOVO_TSE_BUILD
    Status = gPopup.Create((void**)Object);
    if(!EFI_ERROR(Status))
        (*Object)->Methods = &gExPopupBox;
#endif
    return Status;
}

/**
    Function to Destroy a ExPopupBox, which use the Popup controls.

    @param[in]  *ExPopupBox   A pointer to the ExPopupBox.
    @param[in]  FreeMem       

    @retval EFI_SUCCESS
    
**/
EFI_STATUS 
ExPopupBoxDestroy(EXPOPUPBOX_DATA *ExPopupBox, BOOLEAN FreeMem)
{
    if(ExPopupBox == NULL)
        return EFI_SUCCESS;
#if defined LENOVO_TSE_BUILD
    gPopup.Destroy(ExPopupBox, FALSE);
#endif
    RestoreScreen(ExPopupBox->ScreenBuf);

    if(FreeMem) {
        MemFreePointer((VOID **)&ExPopupBox->Title);
        MemFreePointer((VOID **)&ExPopupBox->PtrTokens);
        MemFreePointer((VOID **)&ExPopupBox->PtrItems);
        MemFreePointer((VOID **)&ExPopupBox->Help1);
        MemFreePointer((VOID **)&ExPopupBox->Help2);
        MemFreePointer((VOID **)&ExPopupBox->Help3);
        MemFreePointer( (VOID **)&ExPopupBox);
    }

    return EFI_SUCCESS;
}

/**
    Function to initialize a ExPopupBox, which not use the Popup controls.

    @param[in]  *ExPopupBox   A pointer to the ExPopupBox.
    @param[in]  *Data       

    @retval EFI_SUCCESS
    
**/
EFI_STATUS 
ExPopupBoxInitialize(EXPOPUPBOX_DATA *ExPopupBox, VOID *Data)
{
    EFI_STATUS Status = EFI_SUCCESS;
    EXPOPUPBOX_SUMMARY_DATA *ExSummaryData = Data;
    UINT16 Index = 0;
    UINT16 TempLength = 0;
    
    ExPopupBox->Style = POPUP_STYLE_BBS;
    if(ExSummaryData->pControlData != NULL ) {
        MemCopy(&ExPopupBox->ControlData, ExSummaryData->pControlData, sizeof(CONTROL_INFO));
    }
    
    ExPopupBox->ListHandle = ExPopupBox->ControlData.ControlHandle;
    ExPopupBox->ItemCount = ExSummaryData->ItemCount;
    ExPopupBox->HiddenItemCount = ExSummaryData->HiddenItemCount;
    ExPopupBox->Height = ExPopupBox->ItemCount - ExPopupBox->HiddenItemCount + 2;
    
    ExPopupBox->PtrItems = EfiLibAllocateZeroPool(ExPopupBox->ItemCount * sizeof(EXPOPUPBOX_TEMPLATE));
         
    if(ExPopupBox->PtrItems == NULL) {
        Status = EFI_OUT_OF_RESOURCES;
    }else {
        
        for(Index = 0; Index < ExPopupBox->ItemCount; Index++) {
            
            ExPopupBox->PtrItems[Index] = ExSummaryData->PtrItems[Index] ;

            if((ExPopupBox->PtrItems[Index].Attribute != AMI_POSTMENU_ATTRIB_HIDDEN) && (ExPopupBox->PtrItems[Index].Attribute != AMI_POSTMENU_ATTRIB_EXIT_KEY)) {
                
                TempLength = (UINT16)HiiMyGetStringLength(ExPopupBox->ListHandle, ExPopupBox->PtrItems[Index].ItemToken );
    
                if(TempLength > ExPopupBox->Width)
                    ExPopupBox->Width = TempLength;
            }
        }
        if(ExPopupBox->Width > (gMaxCols - 6))
            ExPopupBox->Width = (UINT16)(gMaxCols - 6);

        if(ExSummaryData->TitleToken)
            SetExPopupBoxTitle(ExPopupBox, &ExPopupBox->Title, ExSummaryData->TitleToken);
        if(ExSummaryData->Help1Token)
            SetExPopupBoxHelp1(ExPopupBox, &ExPopupBox->Help1 ,ExSummaryData->Help1Token);
        
        SetExPopupBoxCommonFields(ExPopupBox);
    }

    return Status;
}

/**
    Function to draw a ExPopupBox.

    @param[in]  *ExPopupBox   A pointer to the ExPopupBox.      

    @retval EFI_SUCCESS
    
**/
EFI_STATUS 
ExPopupBoxDraw(EXPOPUPBOX_DATA *ExPopupBox)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINTN Index;
    CHAR16 *Text = NULL;
    UINT32 FirstLine = 0, LastLine = 0;
    CHAR16 ArrUp[2] = {GEOMETRICSHAPE_UP_TRIANGLE, 0x0000}, ArrDown[2] = {GEOMETRICSHAPE_DOWN_TRIANGLE, 0x0000}, ScrlSel[2] = {BLOCKELEMENT_FULL_BLOCK, 0x0000}, ScrlNSel[2] = {BLOCKELEMENT_LIGHT_SHADE, 0x0000};
    UINT16 BorderWidth = 4;
    UINT8 FGColor = ExPopupBox->FGColor;
    UINT8 BGColor = ExPopupBox->BGColor;
    
#if defined LENOVO_TSE_BUILD
    Status = gPopup.Draw(ExPopupBox);
    if(Status != EFI_SUCCESS)
        return Status;
#endif

    ExPopupBox->UseScrollbar = FALSE;

    // check if we need to use do scrollbar
    if((ExPopupBox->ItemCount - ExPopupBox->HiddenItemCount) > (UINT16)(MAX_VISIBLE_SELECTIONS - 2)) {
        
        ExPopupBox->UseScrollbar = TRUE ;          
        BorderWidth = 5;
        if (!ScrollBarMoveAction) {
            
            if(ExPopupBox->Sel < ExPopupBox->FirstVisibleSel) {
                
                if((ExPopupBox->Sel != 0) && (ExPopupBox->Sel < ExPopupBox->LastVisibleSel -1)) {
                    ExPopupBox->FirstVisibleSel = ExPopupBox->Sel;
                    ExPopupBox->LastVisibleSel = ExPopupBox->Sel + ExPopupBox->Height -3 ;
                }else {
                    
                    if(ExPopupBox->Sel != 0) {
                        ExPopupBox->FirstVisibleSel = ExPopupBox->Sel;
                        ExPopupBox->LastVisibleSel = ExPopupBox->FirstVisibleSel + ExPopupBox->Height -3;
                    }else {
                        ExPopupBox->FirstVisibleSel = 0 ;
                        ExPopupBox->LastVisibleSel = ExPopupBox->Height -3;
                    }
                }
            }

            if(ExPopupBox->Sel > ExPopupBox->LastVisibleSel) {
                
                if(((ExPopupBox->Sel + ExPopupBox->Height - 3) <= (ExPopupBox->ItemCount - ExPopupBox->HiddenItemCount - 1)) && (ExPopupBox->Sel > ExPopupBox->LastVisibleSel + 1)) {
                    ExPopupBox->FirstVisibleSel = ExPopupBox->Sel;
                    ExPopupBox->LastVisibleSel = ExPopupBox->Sel + ExPopupBox->Height -3 ;
                }else {
                    if((ExPopupBox->Sel ) < (ExPopupBox->ItemCount - ExPopupBox->HiddenItemCount-1)) {
                        ExPopupBox->FirstVisibleSel = ExPopupBox->Sel - ExPopupBox->Height +3 /*--*/;
                        ExPopupBox->LastVisibleSel = ExPopupBox->Sel;
                    }else {
                        ExPopupBox->FirstVisibleSel = ExPopupBox->ItemCount - ExPopupBox->HiddenItemCount-1  - ExPopupBox->Height + 3;
                        ExPopupBox->LastVisibleSel = ExPopupBox->ItemCount - ExPopupBox->HiddenItemCount-1;
                    }
                }
            }
        }

        // draw the scrollbar
        DrawStringWithAttribute(ExPopupBox->Left + ExPopupBox->Width -2 , ExPopupBox->Top+1, ArrUp, ExPopupBox->FGColor | ExPopupBox->BGColor);
        
        DrawStringWithAttribute(ExPopupBox->Left+ ExPopupBox->Width -2, ExPopupBox->Top + ExPopupBox->Height-2, ArrDown, ExPopupBox->FGColor | ExPopupBox->BGColor );

        FirstLine = ((ExPopupBox->Height-2) * ExPopupBox->FirstVisibleSel/(ExPopupBox->ItemCount - ExPopupBox->HiddenItemCount) )+ ExPopupBox->Top + 2;
        LastLine  = ((ExPopupBox->Height-2) * ExPopupBox->LastVisibleSel/(ExPopupBox->ItemCount - ExPopupBox->HiddenItemCount) )+ ExPopupBox->Top + 2;
    
        gExPopupBoxScrollBarTop = FirstLine; //To store Scrollbar Top positon 
        gExPopupBoxScrollBarBottom = LastLine; //To store Scrollbar Bottom positon 

        for(Index = (ExPopupBox->Top + 2); Index < (UINTN)(ExPopupBox->Top + ExPopupBox->Height -2); Index++) {
            if((Index >= FirstLine) && (Index < LastLine))
                DrawStringWithAttribute( ExPopupBox->Left+ ExPopupBox->Width-2, Index, ScrlSel, ExPopupBox->FGColor | ExPopupBox->BGColor);
            else
                DrawStringWithAttribute(ExPopupBox->Left+ ExPopupBox->Width-2, Index, ScrlNSel, ExPopupBox->FGColor | ExPopupBox->BGColor);
        }
    }

    // highlight selected item
    for(Index = ExPopupBox->FirstVisibleSel/*0*/; Index <= ExPopupBox->LastVisibleSel/*ExPopupBox->ItemCount*/; Index++) {
        
        FGColor = ExPopupBox->FGColor ;
        BGColor = ExPopupBox->BGColor;

        if(Index == ExPopupBox->Sel) {
            FGColor = EFI_WHITE ;
            BGColor = EFI_BACKGROUND_BLACK;

            // Check condition if item is non-focusable
            // This may occur if all menu items are set non-focusable
            if(ExPopupBox->PtrItems) {
                if(ExPopupBox->PtrItems[Index].Attribute == AMI_POSTMENU_ATTRIB_NON_FOCUS) {
                    FGColor = EFI_LIGHTGRAY;
                    BGColor = ExPopupBox->BGColor;
                }   
            }
            
            if(ExPopupBox->Style == POPUP_STYLE_BBS) {
                Text = HiiGetString(ExPopupBox->ListHandle, ExPopupBox->PtrItems[Index].ItemToken );
            }
            //else
            //    text =  HiiGetString( ExPopupBox->ListHandle, ExPopupBox->PtrTokens[Index]);

            if(!Text)
                Text = EfiLibAllocateZeroPool(2);
            
            if((TestPrintLength(Text) / (NG_SIZE)) > (UINTN) (ExPopupBox->Width - BorderWidth))
                Text[HiiFindStrPrintBoundary(Text ,ExPopupBox->Width - BorderWidth)] = L'\0';
            DrawStringWithAttribute(ExPopupBox->Left + 2, ExPopupBox->Top + Index - ExPopupBox->FirstVisibleSel + 1, Text, BGColor | FGColor);
            
        }else {
            
            if(ExPopupBox->Style == POPUP_STYLE_BBS)
                Text = HiiGetString(ExPopupBox->ListHandle, ExPopupBox->PtrItems[Index].ItemToken);
            //else
            //    text = HiiGetString( ExPopupBox->ListHandle, ExPopupBox->PtrTokens[Index] );
            
            if(ExPopupBox->PtrItems) {
                
                if(ExPopupBox->PtrItems[Index].Attribute == AMI_POSTMENU_ATTRIB_NON_FOCUS) {
                    FGColor = EFI_LIGHTGRAY;
                    BGColor = ExPopupBox->BGColor;
                }   
            }
            
            if(ExPopupBox->Style == POPUP_STYLE_BBS) {
                
                if(ExPopupBox->PtrItems[Index].ItemToken) {

                    //if(!text)
                    //  text = EfiLibAllocateZeroPool(2);
                    if((TestPrintLength(Text) / (NG_SIZE)) > (UINTN) (ExPopupBox->Width - BorderWidth) )
                        Text[HiiFindStrPrintBoundary(Text, ExPopupBox->Width - BorderWidth)] = L'\0';
        
                    DrawStringWithAttribute(ExPopupBox->Left + 2, ExPopupBox->Top + Index - ExPopupBox->FirstVisibleSel + 1, Text, BGColor | FGColor);
                }
                //else
                //    ExPopupBoxDrawSeperator( ExPopupBox, ExPopupBox->Left , ExPopupBox->Top + Index - ExPopupBox->FirstVisibleSel + 1, 
                //        ExPopupBox->UseScrollbar?(ExPopupBox->Width-2):ExPopupBox->Width, 1);

            }else {
                
                if(!Text)
                    Text = EfiLibAllocateZeroPool(2);
                
                if((TestPrintLength(Text) / (NG_SIZE)) > (UINTN) (ExPopupBox->Width - BorderWidth))
                    Text[HiiFindStrPrintBoundary(Text, ExPopupBox->Width - BorderWidth)] = L'\0';
                DrawStringWithAttribute(ExPopupBox->Left + 2, ExPopupBox->Top + Index - ExPopupBox->FirstVisibleSel + 1, Text, BGColor | FGColor);
            }
        }
        MemFreePointer((VOID **)&Text);
    }

    FlushLines(ExPopupBox->Top-2, ExPopupBox->Top + ExPopupBox->Height/*PtrTokens[0]*/ + 1 + 2);
    
    return EFI_SUCCESS;
}

/**
    Function to handle the actions of ExPopupBox.

    @param[in]  *ExPopupBox   A pointer to the ExPopupBox.
    @param[in]  *Data         A pointer to the action data.

    @retval EFI_SUCCESS
    
**/
EFI_STATUS ExPopupBoxHandleAction(EXPOPUPBOX_DATA *ExPopupBox, ACTION_DATA *Data)
{
    EFI_STATUS Status = EFI_SUCCESS; 
    ACTION_DATA TempData;
    UINT16 Start, End;
    UINT16 i = 0;

    if(Data->Input.Type == ACTION_TYPE_TIMER)
        Status = EFI_UNSUPPORTED;

    if(Data->Input.Type == ACTION_TYPE_MOUSE) {
        Status = MouseExPopupBoxHandleAction( ExPopupBox, Data);
    }
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++    
    if(Data->Input.Type == ACTION_TYPE_KEY && Data->Input.Data.AmiKey.Key.ScanCode == SCAN_DELETE) {
#if defined DEPLOYMENT_BOOT_MODE_SUPPORT && DEPLOYMENT_BOOT_MODE_SUPPORT
        gDeploymentMode = !gDeploymentMode;
#endif
#if defined MAINTENANCE_BOOT_MODE_SUPPORT && MAINTENANCE_BOOT_MODE_SUPPORT
        gMaintenanceMode = !gMaintenanceMode;
#endif
#if DEPLOYMENT_BOOT_MODE_SUPPORT || MAINTENANCE_BOOT_MODE_SUPPORT
        gDisplayAgain = !gDisplayAgain;
#endif
        LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] ExPopupBoxHandleAction gDeploymentMode %x gMaintenanceMode %x \n",gDeploymentMode,gMaintenanceMode)) ;
        LEM_DEBUG (( DEBUG_VERBOSE , "  ExPopupBoxHandleAction gDisplayAgain %x \n",gDisplayAgain));
        return EFI_SUCCESS;
    }
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
    if(Data->Input.Type == ACTION_TYPE_KEY) {
        
        CONTROL_ACTION Action;

        ScrollBarMoveAction = FALSE; 

        //Get mapping
        Action = MapControlKeysHook(Data->Input.Data.AmiKey);

        switch(Action) {
        
            // Add Page up and Page down key in List box
            case ControlActionPageUp:
                break;
            case ControlActionPageDown:
                break;
            case ControlActionNextUp:
                if(ExPopupBox->Sel > 0)  {
                    
                    if(ExPopupBox->Sel > (ExPopupBox->ItemCount-1)) { // Safety check
                        ExPopupBox->Sel = ExPopupBox->ItemCount;     
                    }
                                
                    ExPopupBox->Sel--;
            
                    if(ExPopupBox->Style == POPUP_STYLE_BBS) {
                                    
                        if((ExPopupBox->PtrItems[ExPopupBox->Sel].ItemToken==0) || (ExPopupBox->PtrItems[ExPopupBox->Sel].Attribute == AMI_POSTMENU_ATTRIB_NON_FOCUS)) {   
                        
                            if(ExPopupBox->Sel < ExPopupBox->FirstVisibleSel) { 
                            
                                //MouseExPopupBoxScrollBarMove(ExPopupBox, TRUE, 1 ) ;

                                //if(!GetFocusItemCount(ExPopupBox)) // 
                                //    break ;
                            }                   
                        
                            //Send Fake Action...
                            MemCopy(&TempData, Data, sizeof(ACTION_DATA));
                            TempData.Input.Data.AmiKey.Key.ScanCode = SCAN_UP;
                            TempData.Input.Data.AmiKey.Key.UnicodeChar = CHAR_NULL ;
                            gExPopupBox.HandleAction(ExPopupBox, &TempData);
                        }
                    }
                }else {
                    
                    if(ExPopupBox->Style == POPUP_STYLE_BBS) {
                        
                        //Rollover, find the first focusable item
                        for(i = ExPopupBox->ItemCount-1; i >= 0 ; i-- ) {
                            
                            if((ExPopupBox->PtrItems[i].Attribute != AMI_POSTMENU_ATTRIB_NON_FOCUS)&&
                                (ExPopupBox->PtrItems[i].Attribute != AMI_POSTMENU_ATTRIB_EXIT_KEY)&&
                                (ExPopupBox->PtrItems[i].Attribute != AMI_POSTMENU_ATTRIB_HIDDEN)) {
                                ExPopupBox->Sel = i;
                                break;
                            }
                        }
                    }
                    else
                        ExPopupBox->Sel = ExPopupBox->ItemCount - 1;
                }
                break;

            case ControlActionNextDown:
                
                if((INTN)(ExPopupBox->Sel) < ExPopupBox->ItemCount - ExPopupBox->HiddenItemCount - 1) {
                    ExPopupBox->Sel++;
            
                    if((ExPopupBox->Style == POPUP_STYLE_BBS)) {
                                
                        if((ExPopupBox->PtrItems[ExPopupBox->Sel].ItemToken==0) || (ExPopupBox->PtrItems[ExPopupBox->Sel].Attribute == AMI_POSTMENU_ATTRIB_NON_FOCUS)) {
                        
                            if(ExPopupBox->Sel > ExPopupBox->LastVisibleSel) {
                            
                                //MouseExPopupBoxScrollBarMove(ExPopupBox, FALSE, 1 ) ;
                            
                                //if(!GetFocusItemCount(ExPopupBox))
                                //    break ;
                            }                       
                        
                            //Send Fake Action...
                            MemCopy(&TempData,Data,sizeof(ACTION_DATA));
                            TempData.Input.Data.AmiKey.Key.ScanCode = SCAN_DOWN;
                            TempData.Input.Data.AmiKey.Key.UnicodeChar = CHAR_NULL ;
                            gExPopupBox.HandleAction(ExPopupBox, &TempData);
                        }
                    }
                }else {
                
                    //Rollover, find the first focusable item
                    ExPopupBox->Sel=0;
                    if(ExPopupBox->Style == POPUP_STYLE_BBS) {
                    
                        for(i = 0; i < ExPopupBox->ItemCount; i++) {
                        
                            if((ExPopupBox->PtrItems[i].Attribute != AMI_POSTMENU_ATTRIB_NON_FOCUS)&&
                                (ExPopupBox->PtrItems[i].Attribute != AMI_POSTMENU_ATTRIB_EXIT_KEY)&&
                                (ExPopupBox->PtrItems[i].Attribute != AMI_POSTMENU_ATTRIB_HIDDEN)) {
                                ExPopupBox->Sel=i;
                                break;
                            }
                        }
                    }
                }
                break;

            case ControlActionAbort:
                ExPopupBox->Callback(ExPopupBox->Container, ExPopupBox, NULL);
            break;

            case ControlActionSelect:
                if(ExPopupBox->Style == POPUP_STYLE_NORMAL && ExPopupBox->PtrItems) {
                    if(ExPopupBox->PtrItems[ExPopupBox->Sel].Attribute == AMI_POSTMENU_ATTRIB_NON_FOCUS)
                        break;
                }
                
                ExPopupBox->Callback( ExPopupBox->Container, ExPopupBox, &(ExPopupBox->Sel));
            break;

            default:
                if(ExPopupBox->Style == POPUP_STYLE_BBS) {       
                    //Start from current selection
                    Start = ExPopupBox->Sel;
                    End = ExPopupBox->ItemCount ;
                
                    Search:
                        for(i = Start; i < End; i++) {
                            
                            if((ExPopupBox->PtrItems[i].Attribute != AMI_POSTMENU_ATTRIB_NON_FOCUS) && (ExPopupBox->PtrItems[i].Attribute != AMI_POSTMENU_ATTRIB_EXIT_KEY)) {
                        
                                if((ExPopupBox->PtrItems[i].Key.Key.ScanCode != 0) ||
                                        (ExPopupBox->PtrItems[i].Key.Key.UnicodeChar != 0) ||
                                        (ExPopupBox->PtrItems[i].Key.KeyShiftState != 0)) {  
                            
                                    if((ExPopupBox->PtrItems[i].Key.Key.ScanCode == Data->Input.Data.AmiKey.Key.ScanCode) &&
                                            (ExPopupBox->PtrItems[i].Key.Key.UnicodeChar == Data->Input.Data.AmiKey.Key.UnicodeChar) &&
                                            TseCheckShiftState((Data->Input.Data.AmiKey), ExPopupBox->PtrItems[i].Key.KeyShiftState) ) {
                                                            
                                        if(ExPopupBox->PtrItems[i].Attribute == AMI_POSTMENU_ATTRIB_HIDDEN) {
                                            ExPopupBox->Callback(ExPopupBox->Container, ExPopupBox, &i );
                                        }
                                        else {
                                            ExPopupBox->Sel = i ;
                                            ExPopupBox->Callback(ExPopupBox->Container, ExPopupBox, &(ExPopupBox->Sel));
                                        }   
    
                                        break;
                                    }
                                }
                            }
                        }
                
                    //Wrap and Search remaining items for match
                    if(i == ExPopupBox->ItemCount && (Start != 0)) {
                        Start = 0 ;
                        End = ExPopupBox->Sel ;
                        goto Search ;   
                    }
                }
            }
        }

    return Status;
}

/**
    Function to set a call back.

    @param[in]  *ExPopupBox   A pointer to the ExPopupBox.
    @param[in]  *Data         A pointer to the action data.

    @retval EFI_SUCCESS
    
**/
EFI_STATUS 
ExPopupBoxSetCallback(EXPOPUPBOX_DATA *ExPopupBox, OBJECT_DATA *Container, OBJECT_CALLBACK Callback, VOID *Cookie)
{
#if defined LENOVO_TSE_BUILD
    return gControl.SetCallback(ExPopupBox, Container, Callback, Cookie);
#else
    return EFI_SUCCESS ;
#endif
}
 
/**
    Procedure: ExPopupBoxSetFocus
    Description: Function to set focus.

    @param[in]  EXPOPUPBOX_DATA *ExPopupBox    
    @param[in]  BOOLEAN Focus

    @retval EFI_SUCCESS
    
**/
EFI_STATUS 
ExPopupBoxSetFocus(EXPOPUPBOX_DATA *ExPopupBox, BOOLEAN Focus)
{
    ExPopupBox->ControlFocus = Focus;
    return EFI_SUCCESS;
}
 
/**
    Procedure: ExPopupBoxPosition
    Description: Function to set position.

    @param EXPOPUPBOX_DATA *ExPopupBox, UINT16 Left, UINT16 Top

    @retval EFI_SUCCESS
    
**/
EFI_STATUS 
ExPopupBoxSetPosition(EXPOPUPBOX_DATA *ExPopupBox, UINT16 Left, UINT16 Top)
{
#if defined LENOVO_TSE_BUILD
    return gControl.SetPosition((CONTROL_DATA*)ExPopupBox, Left, Top);
#else
    return EFI_SUCCESS ;
#endif
}
 
/**
    Procedure: ExPopupBoxDimensions
    Description:Function to set dimension

    @param EXPOPUPBOX_DATA *ExPopupBox, UINT16 Width, UINT16 Height

    @retval EFI_STATUS
    
**/
EFI_STATUS
ExPopupBoxSetDimensions(EXPOPUPBOX_DATA *ExPopupBox, UINT16 Width, UINT16 Height)
{
#if defined LENOVO_TSE_BUILD
    return gControl.SetDimensions((CONTROL_DATA*)ExPopupBox, Width, Height);
#else
    return EFI_SUCCESS ;
#endif
}
 
/**
    Procedure: ExPopupBoxSetAttributes
    Description:Function to set attributes.

    @param EXPOPUPBOX_DATA *ExPopupBox, UINT8 FGColor, UINT8 BGColor

    @retval EFI_STATUS
    
**/
EFI_STATUS 
ExPopupBoxSetAttributes(EXPOPUPBOX_DATA *ExPopupBox, UINT8 FGColor, UINT8 BGColor)
{
#if defined LENOVO_TSE_BUILD
    return gControl.SetAttributes((CONTROL_DATA*)ExPopupBox, FGColor, BGColor );
#else
    return EFI_SUCCESS ;
#endif
}
 
/**
    Procedure: ExPopupBoxGetControlHeight
    Description:Function unsupported.

    @param EXPOPUPBOX_DATA *ExPopupBox,VOID *Frame, UINT16 *Height

    @retval EFI_STATUS
    
**/
EFI_STATUS 
ExPopupBoxGetControlHeight(EXPOPUPBOX_DATA *ExPopupBox,VOID *Frame, UINT16 *Height)
{
    return EFI_UNSUPPORTED;
}
 
/**
    Procedure: MouseExPopupBoxScrollBarMove
    Description:Function unsupported.

    @param EXPOPUPBOX_DATA *ExPopupBox, BOOLEAN bScrollUp, UINT16 Size

    @retval EFI_STATUS
    
**/
EFI_STATUS 
MouseExPopupBoxScrollBarMove(EXPOPUPBOX_DATA *ExPopupBox, BOOLEAN bScrollUp, UINT16 Size)
{   
    if(ExPopupBox->ItemCount == 0)
        return EFI_UNSUPPORTED;

    switch(bScrollUp) {
    
        case TRUE:

            if(Size >= ExPopupBox->FirstVisibleSel)
                Size = ExPopupBox->FirstVisibleSel;

            //If FirstVisibleCtrl is not equal to first control then move scrollbar till it reaches top
            if(ExPopupBox->FirstVisibleSel > 0) {
                ExPopupBox->FirstVisibleSel = ExPopupBox->FirstVisibleSel - Size;
                ExPopupBox->LastVisibleSel = ExPopupBox->LastVisibleSel - Size;
            }
            break;

        case FALSE:
            //If the size of scroll to move exceeds the remaining control count then change the size value based on the remaining control count
            if(Size >= (ExPopupBox->ItemCount - ExPopupBox->LastVisibleSel))
                Size = ExPopupBox->ItemCount - ExPopupBox->LastVisibleSel - 1;

            //If LastVisibleCtrl is not equal to last control then move scrollbar till it reaches bottom
            if(ExPopupBox->LastVisibleSel < ExPopupBox->ItemCount - 1) {
                ExPopupBox->FirstVisibleSel = ExPopupBox->FirstVisibleSel + Size;
                ExPopupBox->LastVisibleSel = ExPopupBox->LastVisibleSel + Size;
            }
            break;
    }
    return EFI_SUCCESS;
}
 
/**
    Procedure: MouseExPopupBoxScrollBarMove
    Description:Function unsupported.

    @param EXPOPUPBOX_DATA *ExPopupBox, ACTION_DATA *Data

    @retval EFI_STATUS
    
**/
EFI_STATUS 
MouseExPopupBoxHandleAction(EXPOPUPBOX_DATA *ExPopupBox, ACTION_DATA *Data){
    UINT16 i;  
    UINT32 Action;
    
    Action = MapControlMouseActionHook(&Data->Input.Data.MouseInfo);
    //Exit ExPopupBox if clicked outside ExPopupBox
    
    if(((Data->Input.Data.MouseInfo.Top < ExPopupBox->Top) ||
        (Data->Input.Data.MouseInfo.Top > (UINT32)(ExPopupBox->Top + ExPopupBox->Height)) ||
        (Data->Input.Data.MouseInfo.Left < ExPopupBox->Left) ||
        (Data->Input.Data.MouseInfo.Left > (UINT32)(ExPopupBox->Left + ExPopupBox->Width))) && 
        (!ButtonOnExPopupBoxScroll) &&// Check for lButtonDown on ScrollBar
        ((SingleClickActivation() && (ControlActionSelect == Action)) || //If singleClickActivation is enabled/Disable
         (ControlActionAbort == Action) || (ControlActionChoose ==Action ))) {//Closing ExPopupBox whn mouse action happens outside ExPopupBox.
        
        ExPopupBox->Callback(ExPopupBox->Container, ExPopupBox, NULL );
    }
    //Reset lbutton positions
    if(ControlMouseActionLeftUp == Action || ControlActionChoose == Action || ControlActionSelect == Action) {
        ButtonOnExPopupBoxScroll = FALSE;
        ButtonVaryingPosition = 0;
        ButtonInitialPosition = 0;
    }
    //If scrollbar present
    if(ExPopupBox->UseScrollbar) {
        
        //Check if clicked on scroll bar area
        if((Data->Input.Data.MouseInfo.Top > (UINT32)ExPopupBox->Top && (Data->Input.Data.MouseInfo.Top < (UINT32)(ExPopupBox->Top + ExPopupBox->Height))) //Clicked inside ExPopupBox area
            &&(Data->Input.Data.MouseInfo.Left == (UINT32)(ExPopupBox->Left + ExPopupBox->Width - 2))) {//Clicked on scrollbar area

            //If clicked on UP_ARROW
            if(((Data->Input.Data.MouseInfo.Top == (UINT32)(ExPopupBox->Top + 1)) && (Data->Input.Data.MouseInfo.Left == (UINT32) (ExPopupBox->Left + ExPopupBox->Width -2))) //Clicked on UP_ARROW
                 &&((TSEMOUSE_LEFT_CLICK == Data->Input.Data.MouseInfo.ButtonStatus) || (TSEMOUSE_LEFT_DCLICK == Data->Input.Data.MouseInfo.ButtonStatus))) {// Check for left click and left double click to scroll the frame if click on arrow buttons of scroll bar.

                ScrollBarMoveAction = TRUE;
                MouseExPopupBoxScrollBarMove(ExPopupBox, TRUE, 1);
                return EFI_SUCCESS;//Returning by consuming the click when the clicked on the arrow buttons of scroll bar 
            }
            //If clicked on DOWN_ARROW
            else if(((Data->Input.Data.MouseInfo.Top == (UINT32) (ExPopupBox->Top + ExPopupBox->Height-2)) &&(Data->Input.Data.MouseInfo.Left == (UINT32) (ExPopupBox->Left + ExPopupBox->Width-2))) //Clicked on DOWN_ARROW
                        &&((TSEMOUSE_LEFT_CLICK == Data->Input.Data.MouseInfo.ButtonStatus)||(TSEMOUSE_LEFT_DCLICK == Data->Input.Data.MouseInfo.ButtonStatus))// Check for left click and left double click to scroll the frame if click on arrow buttons of scroll bar.
            ) {
                ScrollBarMoveAction = TRUE;
                MouseExPopupBoxScrollBarMove(ExPopupBox, FALSE, 1);
                return EFI_SUCCESS;// Returning by consuming the click when the clicked on the arrow buttons of scroll bar 
            }
            //If clicked on scrollbar
            else if(((Data->Input.Data.MouseInfo.Top < gExPopupBoxScrollBarBottom) && (Data->Input.Data.MouseInfo.Top > gExPopupBoxScrollBarTop)) //Scrollbar area
                        && (ControlMouseActionLeftDown == Action) //Mouse lbutton down
                        &&  ((ControlActionChoose != Action) || (ControlActionSelect != Action)) //Neglecting LEFT_DCLICK and LEFT_CLICK on scrollbar area
                    )
            {
                ButtonOnExPopupBoxScroll = TRUE;
                ScrollBarMoveAction = TRUE;
                if ( ButtonInitialPosition == 0 )//To get initial lButtonDown position
                {
                    ButtonInitialPosition = Data->Input.Data.MouseInfo.Top;
                }
                if ( ButtonInitialPosition != Data->Input.Data.MouseInfo.Top )
                {
                    ButtonVaryingPosition = Data->Input.Data.MouseInfo.Top;
                    //Move scrollbar upwards
                    if(ButtonInitialPosition > ButtonVaryingPosition )
                        MouseExPopupBoxScrollBarMove( ExPopupBox, TRUE, ButtonInitialPosition - ButtonVaryingPosition );

                    //Move scrollbar downwards
                    else
                        MouseExPopupBoxScrollBarMove( ExPopupBox, FALSE, ButtonVaryingPosition - ButtonInitialPosition );
                    ButtonInitialPosition = ButtonVaryingPosition;
                }
                return EFI_SUCCESS;
            }
            //If mouse clicked above DOWN_ARROW and below ScrollBar
            else if( (Data->Input.Data.MouseInfo.Top < (UINT32) (ExPopupBox->Top + ExPopupBox->Height-3)) //Clicked above DOWN_ARROW
                        && (Data->Input.Data.MouseInfo.Top >= gExPopupBoxScrollBarBottom)  //Clicked below ScrollBar                           
                        && (ControlMouseActionLeftDown == Action) //Action is LEFT_DOWN
                    )
            {
                ScrollBarMoveAction = TRUE;
                MouseExPopupBoxScrollBarMove( ExPopupBox, FALSE, Data->Input.Data.MouseInfo.Top - gExPopupBoxScrollBarBottom);
                return EFI_SUCCESS;
            }
            //If mouse clicked below UP_ARROW and above ScrollBar
            else if( (Data->Input.Data.MouseInfo.Top > (UINT32)(ExPopupBox->Top + 1)) //Clicked below UP_ARROW
                        && (Data->Input.Data.MouseInfo.Top <= gExPopupBoxScrollBarTop) //Clicked above ScrollBar
                        && (ControlMouseActionLeftDown == Action) //Action is LEFT_DOWN
                    )
            {
                ScrollBarMoveAction = TRUE;
                MouseExPopupBoxScrollBarMove( ExPopupBox, TRUE, gExPopupBoxScrollBarTop - Data->Input.Data.MouseInfo.Top);
                return EFI_SUCCESS;
            }
            return EFI_SUCCESS;
        }
        //If mouse button clicked on scrollbar and moved outside the scroll area
        else if( ControlMouseActionLeftDown == Action //Action is LEFT_DOWN
                    && (ButtonInitialPosition != 0)
                    && ((ControlActionChoose != Action) || (ControlActionSelect != Action)) //Neglecting LEFT_CLICK and LEFT_DCLICK
                )
        {
            ButtonVaryingPosition = Data->Input.Data.MouseInfo.Top;
            //Move scrollbar upwards
            if( ButtonInitialPosition > ButtonVaryingPosition )
                MouseExPopupBoxScrollBarMove( ExPopupBox, TRUE, ButtonInitialPosition - ButtonVaryingPosition );

            //Move scrollbar downwards
            else
                MouseExPopupBoxScrollBarMove( ExPopupBox, FALSE, ButtonVaryingPosition - ButtonInitialPosition );
            ButtonInitialPosition = ButtonVaryingPosition;
            
            //Reset lButtonDown position when lButton releases
            if (ControlMouseActionLeftUp == Action)
            {
                ButtonInitialPosition = ButtonVaryingPosition = 0;
            }
            return EFI_SUCCESS;
        }
    }
    //If clicked Inside ExPopupBox area other than scroll area to handle highlight or selection of the option
    if( ( Data->Input.Data.MouseInfo.Top > (UINT32)ExPopupBox->Top && (Data->Input.Data.MouseInfo.Top < (UINT32)(ExPopupBox->Top + ExPopupBox->Height)) ) //Clicked inside ExPopupBox area
        && ( (Data->Input.Data.MouseInfo.Left > ExPopupBox->Left)  && (Data->Input.Data.MouseInfo.Left < (ExPopupBox->Left + (UINT32)(ExPopupBox->Width - 2))) ) //Width calculation         
        && (ControlActionChoose == Action || ControlActionSelect == Action) //check LEFT_DCLICK or LEFT_CLICK
        )
    {       
        for (i = ExPopupBox->FirstVisibleSel; i <= ExPopupBox->LastVisibleSel; i++ )
        {
            if(Data->Input.Data.MouseInfo.Top == (UINT32) (ExPopupBox->Top + i - ExPopupBox->FirstVisibleSel + 1))
            {
                switch( MapControlMouseActionHook(&Data->Input.Data.MouseInfo) )
                {
                    case ControlActionChoose:
                        if(ExPopupBox->PtrItems[i].Attribute != AMI_POSTMENU_ATTRIB_NON_FOCUS) {
                            ExPopupBox->Sel = i;
                        }
                    break;

                    case ControlActionSelect:
                        if (SingleClickActivation ()) {
                            if(ExPopupBox->PtrItems[i].Attribute != AMI_POSTMENU_ATTRIB_NON_FOCUS) // Ivan token
                            ExPopupBox->Sel = i;
                        }
                        if(ExPopupBox->PtrItems[ExPopupBox->Sel].Attribute != AMI_POSTMENU_ATTRIB_NON_FOCUS)
                            ExPopupBox->Callback( ExPopupBox->Container, ExPopupBox, &(ExPopupBox->Sel) );
                    break;
                    default: // Lot of Not handled switch 
                        break;
                }
            }
        }
    }
    return EFI_SUCCESS;
}
 
/**
    Procedure: SupportCharCount
    Description: 

    @param CHAR16 *String, UINT16 *Width

    @retval  
    
**/
VOID 
SupportCharCount(CHAR16 *String, UINT16 *Width) 
{
    UINTN Length = 0;
    UINTN i, j;

    *Width = 0;
    //Length = Wcslen(String);
    for(i = 0, j = 0; i < Wcslen(String); i++) {
        
        if(String[i] == L'\n' || String[i] == L'\r') {
            Length = i - j;
            j = i;
        }
        if(Length > *Width)
            *Width = (UINT16)Length;
    }
}
 
/**
    Procedure: SetExPopupBoxTitle
    Description: 

    @param EXPOPUPBOX_DATA *ExPopupBox, CHAR16 **pStr, UINT16 Token

    @retval  
    
**/
VOID
SetExPopupBoxTitle(EXPOPUPBOX_DATA *ExPopupBox, CHAR16 **pStr, UINT16 Token)
{
    CHAR16 *TempStr=NULL;
    UINT16 TitleLength;

    TempStr = HiiGetString(ExPopupBox->ControlData.ControlHandle, Token);

    if(TempStr != NULL) {
        
        TitleLength = (UINT16)((TestPrintLength(TempStr)/(NG_SIZE))+3);

        // Truncate the list box title if it exceeds the limit
        if(TitleLength > gMaxCols - 9) {
            TempStr[gMaxCols-9] = L'\0';
            TitleLength = (UINT16)((TestPrintLength(TempStr)/(NG_SIZE))+3);
        }

        if(ExPopupBox->Width < TitleLength + 4)
            ExPopupBox->Width = TitleLength + 4;
    }
    *pStr = TempStr;
}
 
/**
    Procedure: SetExPopupBoxHelp1
    Description: 

    @param EXPOPUPBOX_DATA *ExPopupBox, CHAR16 **pStr, UINT16 Token

    @retval  
    
**/
VOID
SetExPopupBoxHelp1(EXPOPUPBOX_DATA *ExPopupBox, CHAR16 **pStr, UINT16 Token)
{
    CHAR16 *TempStr = NULL;
    UINT16 Width = 0;

    TempStr = HiiGetString(ExPopupBox->ControlData.ControlHandle, Token);

    if(TempStr != NULL) {
        
        SupportCharCount(TempStr, &Width);  
                
        if( ExPopupBox->Width < Width + 4 )
            ExPopupBox->Width = Width + 4;
    }
    *pStr = TempStr;
}


/**
    Procedure: SetExPopupBoxCommonFields
    Description: 

    @param EXPOPUPBOX_DATA *ExPopupBox

    @retval  
    
**/
VOID 
SetExPopupBoxCommonFields(EXPOPUPBOX_DATA *ExPopupBox)
{
    
    ExPopupBox->Width += 4;
    ExPopupBox->Sel = 0;

    // check if we need to use do srollbar
    if(ExPopupBox->Height > MAX_VISIBLE_SELECTIONS) {
        ExPopupBox->Height = (UINT16)MAX_VISIBLE_SELECTIONS;
        ExPopupBox->Width++;   // ad space for the scrollbar.
        ExPopupBox->FirstVisibleSel = 0;
        ExPopupBox->LastVisibleSel = ExPopupBox->Height-3; // 2 for borders and 1 more because is zero based.
         
    }else {
        ExPopupBox->FirstVisibleSel = 0;
        ExPopupBox->LastVisibleSel =  ExPopupBox->Height-3;
    }
    SetControlColorsHook(NULL, NULL, NULL, NULL ,NULL, NULL,
                      NULL , NULL,NULL, NULL,   NULL,NULL ,NULL,
                &(ExPopupBox->FGColor),&(ExPopupBox->BGColor));

    ExPopupBox->Border = TRUE;
    ExPopupBox->Shadow = TRUE;
    if(ExPopupBox->ScreenBuf == NULL)
        ExPopupBox->ScreenBuf = SaveScreen();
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
