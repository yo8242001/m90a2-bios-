//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**        (C)Copyright 1985-2015, American Megatrends, Inc.    **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**             5555 Oakbrook Pkwy   , Norcross, GA 30071       **//
//**                                                             **//
//**                       Phone: (770)-246-8600                 **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
// $Archive: /Alaska/SOURCE/Modules/AMITSE2_0/AMITSE/Ezport/stylecommon.c $
//
// $Author: Premkumara $
//
// $Revision: 16 $
//
// $Date: 9/17/12 6:24a $
//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
/** @file stylecommon.c
    Contains generic or default style functions.

**/
//**********************************************************************
#include "minisetup.h"
#include "ezport.h"
#include "AutoId.h"
#include <token.h>

UINT16   _SuppressHelpFramFormPageIdTable[] = {
    //-MAIN_MAIN,
    LEM_MAIN_MAIN,
#if defined MainPage_SUPPORT && MainPage_SUPPORT == 1
    SYSTEM_SUMMARY_FORM_ID,
#endif //MainPage_SUPPORT
//Add the Form ID whoes help fram need to be suppressed here
//TODOTODOTODO
#if defined ErrorLogSubFunction_SUPPORT && ErrorLogSubFunction_SUPPORT == 1
    VIEW_EVENT_LOG_FORM_ID,
#endif //ErrorLogSubFunction_SUPPORT
//LEM_D20121210_DL_DHPAPP Start
#if defined(HdpEraseApp_SUPPORT) && (HdpEraseApp_SUPPORT==1)
    HDPERASE_FORMID,        //LEM_D20121126_HDDEraseApp+
#endif
//LEM_D20121210_DL_DHPAPP End
};

UINTN _SuppressHelpFramFormPageIdTableCount = \
    sizeof(_SuppressHelpFramFormPageIdTable)/sizeof(UINT16);



EFI_STATUS LemOverRideStyleInitializeFrame( FRAME_DATA *frame, UINT32 frameType, PAGE_INFO *data );

//LenovoTSE end
/**
    Procedure:  IsHelpFramNeedToBeSuppressed
    Description:Function to handle Save and Reset Hotkey action
    
    @param APPLICATION_DATA *app, HOTKEY_DATA *hotkey, VOID *cookie

    @retval  

**/
BOOLEAN IsHelpFramNeedToBeSuppressed(PAGE_INFO *PageInfo/*PAGE_DATA *Page*/)
{
    UINTN Index = 0;
    for(Index=0; Index<_SuppressHelpFramFormPageIdTableCount; Index++)
    {    
        if(PageInfo->PageFormID == _SuppressHelpFramFormPageIdTable[Index])
        //if(Page->PageData.PageFormID == _SuppressHelpFramFormPageIdTable[Index])
            return TRUE;
    }
    return FALSE;
}

#ifdef STYLE_OEM_PAGE_BORDER
/**
    Function to draw the page border

    @param page number

    @retval VOID

**/
//VOID StyleDrawPageBorder( UINT32 page )
VOID
OEMStyleDrawPageBorder( UINT32 page )
{
    PAGE_DATA *Page ;
    FRAME_DATA *fTitle, *fMenu, *fHelptitle, *fMain;

    CHAR16 *line;
    UINT16 lineNumber;
    UINT16 start, end, col;
    UINT16 pbx,pby,pbw,pbh;
    UINT16 vertDivider = VERTICAL_MAIN_DIVIDER ;
    UINT16 horzDivider = HORIZONTAL_HELP_DIVIDER;

    Page = gApp->PageList[page];
    
    fTitle = Page->FrameList[StyleFrameIndexOf(TITLE_FRAME)];
    fHelptitle = Page->FrameList[StyleFrameIndexOf(HELPTITLE_FRAME)];
    fMenu = Page->FrameList[StyleFrameIndexOf(SUBTITLE_FRAME)];
    fMain = Page->FrameList[StyleFrameIndexOf(MAIN_FRAME)];
    pbx = PAGEBORDER_X;
    pby = PAGEBORDER_Y;
    pbw = PAGEBORDER_W;
    pbh = PAGEBORDER_H;
    
    //
    // If textmode is greater than 100 OR 31 or lesser than 80 OR 25
    //
    if (( gMaxRows != 31 && gMaxRows != 25  )||(gMaxCols != 100 && gMaxCols != 80 ))
    {
        vertDivider = (UINT16)(gMaxCols*2/3);
        horzDivider = (UINT16)(gMaxRows/2);
        pbx = PAGEBORDER_X;
        pby = PAGEBORDER_Y;
        pbw = (UINT16)gMaxCols;
        pbh = (UINT16)gMaxRows-3;
    }
    else if ( gMaxCols == STYLE_FULL_MAX_COLS )
    {
        vertDivider = FULL_VERTICAL_MAIN_DIVIDER ;
        horzDivider = FULL_HORIZONTAL_HELP_DIVIDER;
        pbx = PAGEBORDER_FULL_X;
        pby = PAGEBORDER_FULL_Y;
        pbw = PAGEBORDER_FULL_W;
        pbh = PAGEBORDER_FULL_H;
    }
        

    line = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    if ( line == NULL )
        return;

    ClearLinesWithoutFlush( fTitle->FrameData.Top, fTitle->FrameData.Height, fTitle->FrameData.BGColor | fTitle->FrameData.FGColor );
    ClearLinesWithoutFlush( fHelptitle->FrameData.Top, fHelptitle->FrameData.Height, fHelptitle->FrameData.BGColor | fHelptitle->FrameData.FGColor );
    ClearLinesWithoutFlush( fMenu->FrameData.Top, fMenu->FrameData.Height, fMenu->FrameData.BGColor | fMenu->FrameData.FGColor );

    //Clearing gFlushBuffer with attribute(0) and chars(' ')
    if (NULL != gFlushBuffer)
    {
        MemSet( &(gFlushBuffer->Attribs[fMain->FrameData.Top*gMaxCols]), fMain->FrameData.Height*gMaxCols, 0 );
        MemFillUINT16Buffer( &(gFlushBuffer->Chars[fMain->FrameData.Top*gMaxCols]), fMain->FrameData.Height*gMaxCols, (UINT16)L' ' );
    }
    ClearLinesWithoutFlush( pby, pbh, PAGE_BGCOLOR | PAGE_FGCOLOR );    
    DrawWindow( pbx, pby, pbw, pbh, PAGE_BGCOLOR| PAGE_FGCOLOR, TRUE, FALSE );



    MemFillUINT16Buffer( &line[1], gMaxCols - 1, BOXDRAW_HORIZONTAL );

//#if defined LenovoTSE_SUPPORT && LenovoTSE_SUPPORT == 1
    if(!IsHelpFramNeedToBeSuppressed(&Page->PageData/*Page*/))
    {
//#endif //LenovoTSE_SUPPORT
    line[0] = BOXDRAW_DOWN_HORIZONTAL;
    line[1] = L'\0';
    DrawString( vertDivider, pby, line );

    line[0] = BOXDRAW_UP_HORIZONTAL;
    DrawString( vertDivider, pby+pbh-1, line );
        
    // center divider
    line[0] = BOXDRAW_VERTICAL;

    col = vertDivider ;
    start = pby+1; 
    end = pby+pbh-1 ;

    for ( lineNumber = start; lineNumber < end ; lineNumber++ )
        DrawString( col, lineNumber, line );

    // Horizontal Help divider 
    MemFillUINT16Buffer( &line[1], gMaxCols - 1, BOXDRAW_HORIZONTAL );
    line[0] = BOXDRAW_VERTICAL;
    //line[1] = BOXDRAW_HORIZONTAL;
    line[gMaxCols - vertDivider-1] = L'\0';
    DrawString(col, horzDivider, line );
//#if defined LenovoTSE_SUPPORT && LenovoTSE_SUPPORT == 1
    }
//#endif //LenovoTSE_SUPPORT

//#if defined LenovoTSE_SUPPORT && LenovoTSE_SUPPORT == 1
{
    PAGE_DATA *thisPage = gApp->PageList[gApp->CurrentPage];
    if(thisPage != NULL)
    {

    if(thisPage->PageData.PageParentID > 0 )
        {
            MemFillUINT16Buffer( &line[1], gMaxCols - 1, BOXDRAW_HORIZONTAL );
            line[0] = BOXDRAW_VERTICAL;
            line[vertDivider] = L'\0';
            DrawString(0, horzDivider, line );
        }

#if defined MainPage_SUPPORT && MainPage_SUPPORT
    if(thisPage->PageData.PageFormID == SYSTEM_SUMMARY_FORM_ID)
        {
        line[0] = BOXDRAW_HORIZONTAL;
        line[33] = 0x0000;
        DrawString( gMaxCols-34, HELP_Y-1, line );
        }

#endif
    
#if defined ErrorLogSubFunction_SUPPORT && ErrorLogSubFunction_SUPPORT == 1
    if(thisPage->PageData.PageFormID == VIEW_EVENT_LOG_FORM_ID)
        {
        line[0] = BOXDRAW_HORIZONTAL;
        line[33] = 0x0000;
        DrawString( gMaxCols-34, HELP_Y-1, line );
        }
#endif //ErrorLogging_SUPPORT

//LEM_D20110322_FlushLine01 >>>
#if defined HddSecurity_SUPPORT && HddSecurity_SUPPORT == 1
/*{
    if (thisPage->PageData.PageFormID == HDD_SEC_CONFIG_FORM_ID){
        gHDDSecScreenFlushLineFlag = TRUE;
    }else{
        gHDDSecScreenFlushLineFlag = FALSE;
    }   
}*/
#endif
//<<< LEM_D20110322_FlushLine01

    }
}
//#endif //LenovoTSE_SUPPORT

    FlushLines( 0, end-1 );

    gBS->FreePool( line );
    

}
#endif

#ifdef STYLE_OEM_INITIALIZE_FRAME
/**
    Function to Initialize frame

    @param frame UINT32 frameType, PAGE_INFO *data

    @retval EFI_STATUS

**/
//EFI_STATUS StyleInitializeFrame( FRAME_DATA *frame, UINT32 frameType, PAGE_INFO *data )
EFI_STATUS
OEMStyleInitializeFrame( FRAME_DATA *frame, UINT32 frameType, PAGE_INFO *data )
{
    EFI_STATUS                  Status = EFI_INVALID_PARAMETER;
    
    if(IsHelpFramNeedToBeSuppressed(data))
    {
        //FRAME_DATA *frame = page->FrameList[i];
        if(frame->FrameData.FrameType == MAIN_FRAME || \
            frame->FrameData.FrameType == MAINTITLE_FRAME){
            frame->FrameData.Width = (UINT8)(gMaxCols - 1 - 1) ;
//-#if defined ErrorLogSubFunction_SUPPORT && ErrorLogSubFunction_SUPPORT == 1  
//-             if (page->PageData.PageFormID == VIEW_EVENT_LOG_FORM_ID){
                //LEM_D20111027_ScreenGarbage >>>
                //-MemFillUINT16Buffer( frame->BlankLine, frame->FrameData.Width, L' ' );
                gBS->FreePool(frame->BlankLine);
                frame->BlankLine = EfiLibAllocateZeroPool( sizeof(CHAR16) * (frame->FrameData.Width + 1) );
                if ( frame->BlankLine != NULL )
                    MemFillUINT16Buffer( frame->BlankLine, frame->FrameData.Width, L' ' );
                //LEM_D20111027_ScreenGarbage <<<   
//-             }
//-#endif
        }
        else if(frame->FrameData.FrameType == HELP_FRAME || \
                frame->FrameData.FrameType == HELPTITLE_FRAME){
                frame->FrameData.Width = 0;
                frame->FrameData.Left = (UINT8)(gMaxCols -1 - 1);
        }
    }
    
    Status = LemOverRideStyleInitializeFrame(frame, frameType, data);
    
    return Status;
}
#endif

#ifdef STYLE_OEM_BEFORE_FRAME
/**
    Function to alter frame styling before frame is drawn

    @param frame 

    @retval VOID

**/
//VOID StyleBeforeFrame( FRAME_DATA *frame )
VOID OEMStyleBeforeFrame(VOID *pframe )
{
    PAGE_DATA *Page ;
    FRAME_DATA *frame = (FRAME_DATA *)(pframe);

    Page = gApp->PageList[gApp->CurrentPage];

//Draw MainTitle divider        
    if(frame->FrameData.FrameType == MAIN_FRAME)
    {
        if(Page->PageData.PageParentID > 0)
        {
            frame->FrameData.Top = MAINTITLE_Y + MAINTITLE_H + 1;
            frame->FrameData.Height = PAGEBORDER_H - MAINTITLE_H - 1 - 2;

            if(gMaxCols == STYLE_FULL_MAX_COLS)
            {
                frame->FrameData.Top = MAINTITLE_FULL_Y + MAINTITLE_FULL_H + 1;
                frame->FrameData.Height = PAGEBORDER_FULL_H - MAINTITLE_FULL_H - 1 - 2;
            }
        }
    }

    if(IsHelpFramNeedToBeSuppressed(&Page->PageData))
    {
        frame->FrameData.Width = (UINT8)(gMaxCols - 1 - 2) ;
        Page->FrameList[StyleFrameIndexOf(HELP_FRAME)]->FrameData.Drawable = FALSE ;
        Page->FrameList[StyleFrameIndexOf(HELPTITLE_FRAME)]->FrameData.Drawable = FALSE ;
    }
    
    return;
}
#endif

#ifdef STYLE_OEM_NAV_TOKEN
/**
    Function to get navigation token 

    @param page 

    @retval UINT16 token number

**/
//UINT16 StyleGetNavToken( UINT32 page )
UINT16 OEMStyleGetNavToken( UINT32 page )
{
    return ((gMaxCols == STYLE_FULL_MAX_COLS) ? \
                        STRING_TOKEN(STR_OEM_NAV_STRINGS) : \
                        STRING_TOKEN(STR_NAV_STRINGS_1));
}
#endif

#ifdef STYLE_OEM_FRAME_TOKEN
/**
    Function to update frame strings

    @param page 

    @retval VOID

**/
//VOID StyleUpdateFrameStrings( PAGE_DATA *page )
VOID OEMStyleUpdateFrameStrings(VOID *ppage)
{
    PAGE_DATA *page = (PAGE_DATA *)ppage;
    if(page->PageData.PageParentID > 0 )

        _PageUpdateMemo( page, MAINTITLE_FRAME, page->PageData.PageHandle, page->PageData.PageSubTitle );
    else
        _PageUpdateMemo( page, MAINTITLE_FRAME, gHiiHandle, STRING_TOKEN(STR_EMPTY_STRING) );
}
#endif

//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**        (C)Copyright 1985-2015, American Megatrends, Inc.    **//
//**                                                             **//
//**                       All Rights Reserved.                  **//
//**                                                             **//
//**             5555 Oakbrook Pkwy   , Norcross, GA 30071       **//
//**                                                             **//
//**                       Phone: (770)-246-8600                 **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
