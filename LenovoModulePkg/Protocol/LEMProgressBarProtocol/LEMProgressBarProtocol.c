//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2019  Lenovo Group                  **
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
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <Uefi/UefiBaseType.h>
#include <Uefi/UefiSpec.h>
#include <Library/BaseLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/PrintLib.h>
#include <Library/DebugLib.h>
#include <Protocol/GraphicsOutput.h>
#include <Protocol/AMIPostMgr.h>
#include <Protocol/LEMProgressBarProtocol.h>


//-----------------------------------------------------------------------------
// Globals
//------------------------------------------------------------------------------
GLOBAL_REMOVE_IF_UNREFERENCED   EFI_GRAPHICS_OUTPUT_BLT_PIXEL   FGColor = { GC_COLOR_GREEN, 0} ;
GLOBAL_REMOVE_IF_UNREFERENCED   EFI_GRAPHICS_OUTPUT_BLT_PIXEL   BGColor = { GC_COLOR_BLACK, 0} ;
static UINTN    gBarPercent = 0 ;
static BOOLEAN  gProgressBarInitiated = FALSE;
EFI_HANDLE      *gSimpleTextHandleBuffer = NULL;
UINTN           gSimpleTextHandleCount = 0;

//------------------------------------------------------------------------------
// Macro Declarations
//------------------------------------------------------------------------------
#define BOX_FRAME_WIDTH                    0x3
#define PROGRESS_BAR_HEIGHT                30
// The Progress Bar should below the POST Logo at 58.2% of screen resolution
#define PROGRESS_BAR_VERTICAL_POSITION     582/10

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
/**
    Saves post graphics screen

    @param  Gop                  - Graphics output protocol instance.
    @param  SaveGraphicsScreen   - TRUE to save current BLT screen.
                                 - FALSE to restore stored BLT screen buffer.

    @retval VOID

**/
VOID SaveRestoreGraphicsScreen(
  IN  EFI_GRAPHICS_OUTPUT_PROTOCOL    *Gop,
  IN  BOOLEAN                         SaveGraphicsScreen)
{
    EFI_STATUS              Status;
    UINTN                   HorizontalResolution = 0;
    UINTN                   VerticalResolution = 0;
    static EFI_UGA_PIXEL    *PostScreenWithLogo = NULL;
    
    HorizontalResolution = Gop->Mode->Info->HorizontalResolution;
    VerticalResolution = Gop->Mode->Info->VerticalResolution;

    if(SaveGraphicsScreen) {
        if(PostScreenWithLogo != NULL) {
            gBS->FreePool( (VOID **)PostScreenWithLogo );
            PostScreenWithLogo = NULL;
        }
        LEM_DEBUG((DEBUG_VERBOSE,"[TSE] SaveGraphicsScreen: [%dx%d]\n",\
                        HorizontalResolution, VerticalResolution));
        
        Status = gBS->AllocatePool( EfiBootServicesData,
                    HorizontalResolution * VerticalResolution * sizeof(EFI_UGA_PIXEL),
                    (VOID**)&PostScreenWithLogo);
        ASSERT_EFI_ERROR(Status);
        if (EFI_ERROR(Status)) {
            LEM_DEBUG((DEBUG_ERROR,"\n Not able to save screen.Status:%r \n", Status));
            return;
        }
       
        Status = Gop->Blt (
                     Gop,
                     PostScreenWithLogo,
                     EfiBltVideoToBltBuffer,
                     (UINTN)0, (UINTN)0,
                     (UINTN)0, (UINTN)0,
                     HorizontalResolution, VerticalResolution,
                     0
                     );
        ASSERT_EFI_ERROR(Status);
    } else {
        if( PostScreenWithLogo != NULL ) {
            LEM_DEBUG((DEBUG_VERBOSE,"[TSE] RestoreGraphicsScreen [%dx%d] \n",\
                       HorizontalResolution, VerticalResolution));
            Status = Gop->Blt (
                         Gop,
                         PostScreenWithLogo,
                         EfiBltBufferToVideo,
                         (UINTN)0, (UINTN)0,
                         (UINTN)0, (UINTN)0,
                         HorizontalResolution, VerticalResolution,
                         0
                        );
            LEM_DEBUG((DEBUG_VERBOSE,"[TSE] RestoreGraphicsScreen [%dx%d],Status:%r \n",\
                                   HorizontalResolution, VerticalResolution,Status));
            ASSERT_EFI_ERROR(Status);
            gBS->FreePool( (VOID **)PostScreenWithLogo );
            PostScreenWithLogo = NULL;
        }
    }
    return;
}
/**
 *  Routine used in text mode to restore the serial console.
 *  
 *  @param    VOID
 *  @retval   VOID
 *  
 *  @note - Consplitter will maintain the old screen buffer.
 *  So once during SerialIo handle connect, old screen will be restored
 *  to terminal.
 */
static
VOID
RestoreSerialConsole( 
) {
    UINTN                       Index;
    UINTN                       SerialIoHandleCount = 0;
    EFI_STATUS                  Status;
    EFI_DEVICE_PATH_PROTOCOL    *DevicePath;
    EFI_HANDLE                  *SerialIoHandleBuffer = NULL;
    //
    // Locate all Serial IO handles
    //
    Status = gBS->LocateHandleBuffer (
                    ByProtocol,
                    &gEfiSerialIoProtocolGuid,
                    NULL,
                    &SerialIoHandleCount,
                    &SerialIoHandleBuffer);

    if (EFI_ERROR (Status)) {
        return ;
    }

    for (Index = 0; Index < SerialIoHandleCount; Index++) {
        //
        // Check if we have DevicePath Protocol installed on Controller handle.
        // If not, do not disconnect the controller because it may not be handled
        // by the Serial IO driver. 
        // 
        Status = gBS->HandleProtocol (
                        SerialIoHandleBuffer[Index],
                        &gEfiDevicePathProtocolGuid,
                        &DevicePath);

        if (!EFI_ERROR (Status)) {
            gBS->DisconnectController(SerialIoHandleBuffer[Index],\
                                NULL,NULL);
        }
    }
    for (Index = 0; Index < SerialIoHandleCount; Index++) {
        gBS->ConnectController(SerialIoHandleBuffer[Index],NULL,\
                        NULL,TRUE);
    }
    gBS->FreePool(SerialIoHandleBuffer);
    return;
}
/**
  Helper routine to display progress bar border.
  It use the graphics output protocol to draw the border.
  
  @param GOP        - Graphics output protocol instance.
  @param DestX      - Destination X on graphics screen.
  @param DestY      - Destination X on graphics screen.
  @param Width      - Width to be drawn.
  @param Height     - Height of progress bar.
  @param FrameWidth - Frame width of progress bar.
  
**/
static
VOID
DrawQuietBootProgressBarBorder (
    IN  EFI_GRAPHICS_OUTPUT_PROTOCOL    *Gop ,
    IN  UINTN                           DestX ,
    IN  UINTN                           DestY ,
    IN  UINTN                           Width ,
    IN  UINTN                           Height ,
    IN  UINTN                           FrameWidth
)
{
    EFI_STATUS  Status = EFI_SUCCESS ;

    Status = Gop->Blt ( Gop , &FGColor , 
                      EfiBltVideoFill , 0 , 0 ,
                      DestX , DestY , 
                      FrameWidth , Height , 0 );    // left border
    ASSERT_EFI_ERROR(Status);
    if(EFI_ERROR(Status)) {
        return;
    }
    Status = Gop->Blt ( Gop , &FGColor , 
                      EfiBltVideoFill , 0 , 0 ,
                      DestX , DestY , 
                      Width , FrameWidth , 0 ) ;    // top border
    ASSERT_EFI_ERROR(Status);
    if(EFI_ERROR(Status)) {
       return;
    }
    Status = Gop->Blt ( Gop , &FGColor , 
                      EfiBltVideoFill , 0 , 0 ,
                      DestX + Width - FrameWidth , DestY , 
                      FrameWidth , Height , 0 ) ;   // right border
    ASSERT_EFI_ERROR(Status);
    if(EFI_ERROR(Status)) {
       return;
    }
    Status = Gop->Blt ( Gop , &FGColor , 
                      EfiBltVideoFill , 0 , 0 ,
                      DestX , DestY + Height - FrameWidth ,
                      Width , FrameWidth , 0 ) ;    // bottom border
    ASSERT_EFI_ERROR(Status);
    return;
}
/**
    Displays Progress Bar in graphics mode.This routine uses
    GOP to draw progress bar.

    @param IN This                      protocol instance.
    @param IN AmiPostManagerProtocol    protocol instance.
    @param IN ProgressBarState          Progress bar state.
    @param IN UINTN                     Percent    // 0 - 100
    
    @retval EFI_STATUS
    
**/
static
EFI_STATUS
DisplayQuietBootProgressBar(
    IN LEM_PROGRESS_BAR_PROTOCOL       *LemProgressBarProtocol,
    IN AMI_POST_MANAGER_PROTOCOL       *AmiPostManagerProtocol,
    IN LEM_PROGRESS_BAR_STATE          ProgressBarState,
    IN UINTN                           Percent
) {
    EFI_STATUS                              Status;
    UINTN                                   BarXPos = 0;
    UINTN                                   BarYPos = 0;
    UINTN                                   BarWidth = 0;
    UINTN                                   BarHeight = 0;
    UINTN                                   NewProgressWidth = 0 ;
    UINT32                                  HorizontalResolution = 0;
    UINT32                                  VerticalResolution = 0;
    UINTN                                   PrevDotPos = 0;
    static UINTN                            CurDotPos = 0;
    static EFI_GRAPHICS_OUTPUT_PROTOCOL     *Gop = NULL ;
    CHAR16                                  PercentStr[16];
    UINTN                                   BarBoxFrameWidth = BOX_FRAME_WIDTH;
       
    gBS->SetMem(PercentStr, sizeof(PercentStr)/sizeof(PercentStr[0]), 0x0);
    if ( Gop == NULL ) {
        Status = gBS->LocateProtocol ( &gEfiGraphicsOutputProtocolGuid , NULL ,
                                       &Gop ) ;
        if ( EFI_ERROR(Status) ) {
            return Status ;
        }
    }
    // Show the progress bar at the screen center and 58.2% height.
    // The progress bar is 30pix height and half of screen width.
    HorizontalResolution    = Gop->Mode->Info->HorizontalResolution ;
    VerticalResolution      = Gop->Mode->Info->VerticalResolution ;
    BarWidth                = HorizontalResolution / 2 ;
    BarXPos                 = (HorizontalResolution - BarWidth) / 2 ;
    // Draw progress bar after allocating space to draw progress percentage string
    BarYPos                 = ((VerticalResolution * PROGRESS_BAR_VERTICAL_POSITION)/ 100) + \
                                    (EFI_GLYPH_HEIGHT + 5);
    BarHeight               = PROGRESS_BAR_HEIGHT;
    
    switch(ProgressBarState) {
        case LEM_PROGRESS_BAR_INIT:
            // Check if already progress bar is initiated.
            if(gProgressBarInitiated) {
                return EFI_INVALID_PARAMETER;
            }
            // Save the current BLT screen buffer.
            SaveRestoreGraphicsScreen(Gop, TRUE);
            // Fill the progress bar background.
            Status = Gop->Blt ( Gop, &BGColor, 
                                EfiBltVideoFill ,
                                0 , 0 ,
                                BarXPos , BarYPos , 
                                BarWidth , BarHeight , 0 ) ;
            ASSERT_EFI_ERROR(Status);
            // Draw the progress bar.
            DrawQuietBootProgressBarBorder ( Gop , BarXPos , BarYPos ,
                            BarWidth , BarHeight , BarBoxFrameWidth);
            gProgressBarInitiated = TRUE;
            CurDotPos = 0;
            gBarPercent = 0;
            break;
        case LEM_PROGRESS_BAR_UPDATE:
            if(!gProgressBarInitiated) {
                return EFI_INVALID_PARAMETER;
            }
            if((Percent > 100) || (Percent < gBarPercent)) {
                return EFI_INVALID_PARAMETER;
            }
            if((gBarPercent != 0) && (Percent == gBarPercent)) {
                return EFI_SUCCESS;
            }
            do {
                if (gBarPercent > 100) {
                    break;
                }
                UnicodeSPrint ( PercentStr ,
                                sizeof(PercentStr)/sizeof(PercentStr[0]) ,
                                L"%d%%" , gBarPercent) ;
                
                Status = AmiPostManagerProtocol->DisplayQuietBootMessage ( PercentStr ,
                        (HorizontalResolution -(StrLen(PercentStr)*EFI_GLYPH_WIDTH))/2,\
                        BarYPos - (EFI_GLYPH_HEIGHT + 5),
                        CA_AttributeCustomised , FGColor , BGColor );
                ASSERT_EFI_ERROR(Status);

                PrevDotPos = CurDotPos;
                CurDotPos = ( (BarWidth * gBarPercent)%100 ) ?
                            ( (BarWidth * gBarPercent) / 100 + 1 ) :
                            ( (BarWidth * gBarPercent) / 100 );
                NewProgressWidth = CurDotPos - PrevDotPos;
                //Draw BarPercent
                if ( NewProgressWidth ) {
                    Status = Gop->Blt ( Gop , &FGColor , 
                                        EfiBltVideoFill , 
                                        0 , 0 ,
                                        BarXPos + PrevDotPos , 
                                        BarYPos , NewProgressWidth , 
                                        BarHeight , 0) ;
                }
                gBarPercent++;
            } while(gBarPercent <= Percent);
            gBarPercent = Percent;
            break;
        case LEM_PROGRESS_BAR_CLOSE:
            if(!gProgressBarInitiated) {
                return EFI_INVALID_PARAMETER;
            }
            // Restore the previous BLT screen.
            SaveRestoreGraphicsScreen(Gop, FALSE);
            gProgressBarInitiated = FALSE;
            break;
        default:
            return EFI_INVALID_PARAMETER;
    }

    return Status;
}
/**
  Sets the background and foreground colors for the OutputString () and
  ClearScreen () functions.

  @param  This      The protocol instance pointer.
  @param  Attribute The attribute to set. Bits 0..3 are the foreground color, and
                    bits 4..6 are the background color. All other bits are undefined
                    and must be zero. The valid Attributes are defined in this file.

  @retval EFI_SUCCESS       The attribute was set.
  @retval EFI_DEVICE_ERROR  The device had an error and could not complete the request.
  @retval EFI_UNSUPPORTED   The attribute requested is not defined.

**/
static
EFI_STATUS
TextSetAttribute(
    IN UINTN          Attribute) 
{
    EFI_STATUS                       Status;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL  *TxtOut;
    UINTN                            Index;
    
    if(gSimpleTextHandleBuffer == NULL) {
        Status = gBS->LocateHandleBuffer(ByProtocol,
                        &gEfiSimpleTextOutProtocolGuid,
                        NULL,
                        &gSimpleTextHandleCount,
                        &gSimpleTextHandleBuffer);
        if(EFI_ERROR(Status)) {
            return Status;
        }
    }
    for (Index = 0; Index < gSimpleTextHandleCount; Index++) {
	    // In text mode, remote screen will be restored using 
        // the buffer maintained by consplitter, so avoid using
        // consplit handle to draw progress bar.
        if(gSimpleTextHandleBuffer[Index] == gST->ConsoleOutHandle) {
            continue;
        }
        Status = gBS->HandleProtocol (gSimpleTextHandleBuffer[Index], \
                        &gEfiSimpleTextOutProtocolGuid, \
                        &TxtOut);
        ASSERT_EFI_ERROR (Status);
        if(EFI_ERROR(Status)) {
            continue;
        }
        Status = TxtOut->SetAttribute(TxtOut,Attribute );
		ASSERT_EFI_ERROR(Status);
    }
    return Status;
}
/**
  Sets the current coordinates of the cursor position

  @param  This        The protocol instance pointer.
  @param  Column      The position to set the cursor to. Must be greater than or
                      equal to zero and less than the number of columns and rows
                      by QueryMode ().
  @param  Row         The position to set the cursor to. Must be greater than or
                      equal to zero and less than the number of columns and rows
                      by QueryMode ().

  @retval EFI_SUCCESS      The operation completed successfully.
  @retval EFI_DEVICE_ERROR The device had an error and could not complete the request.
  @retval EFI_UNSUPPORTED  The output device is not in a valid text mode, or the
                           cursor position is invalid for the current mode.

**/
static
EFI_STATUS
TextSetCursorPosition(
    IN UINTN           Column,
    IN UINTN           Row) 
{
    EFI_STATUS                       Status;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL  *TxtOut;
    UINTN                            Index;
    
    if(gSimpleTextHandleBuffer == NULL) {
        Status = gBS->LocateHandleBuffer(ByProtocol,
                        &gEfiSimpleTextOutProtocolGuid,
                        NULL,
                        &gSimpleTextHandleCount,
                        &gSimpleTextHandleBuffer);
        if(EFI_ERROR(Status)) {
            return Status;
        }
    }
    
    for (Index = 0; Index < gSimpleTextHandleCount; Index++) {
        // In text mode, remote screen will be restored using 
        // the buffer maintained by consplitter, so avoid using
        // consplit handle to draw progress bar.
        if(gSimpleTextHandleBuffer[Index] == gST->ConsoleOutHandle) {
            continue;
        }
        Status = gBS->HandleProtocol (gSimpleTextHandleBuffer[Index], \
                        &gEfiSimpleTextOutProtocolGuid, \
                        &TxtOut);
        ASSERT_EFI_ERROR (Status);
        Status = TxtOut->SetCursorPosition(TxtOut,Column,Row );
		ASSERT_EFI_ERROR(Status);
    }
    return Status;
}
/**
  Write a string to the output device.

  @param  This   The protocol instance pointer.
  @param  String The NULL-terminated string to be displayed on the output
                 device(s). All output devices must also support the Unicode
                 drawing character codes defined in this file.

  @retval EFI_SUCCESS             The string was output to the device.
  @retval EFI_DEVICE_ERROR        The device reported an error while attempting to output
                                  the text.
  @retval EFI_UNSUPPORTED         The output device's mode is not currently in a
                                  defined text mode.
  @retval EFI_WARN_UNKNOWN_GLYPH  This warning code indicates that some of the
                                  characters in the string could not be
                                  rendered and were skipped.

**/
static
EFI_STATUS
TextOutputString(
    IN CHAR16           *String) 
{
    EFI_STATUS                       Status;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL  *TxtOut;
    UINTN                            Index;
    
    if(gSimpleTextHandleBuffer == NULL) {
        Status = gBS->LocateHandleBuffer(ByProtocol,
                        &gEfiSimpleTextOutProtocolGuid,
                        NULL,
                        &gSimpleTextHandleCount,
                        &gSimpleTextHandleBuffer);
        if(EFI_ERROR(Status)) {
            return Status;
        }
    }
    
    for (Index = 0; Index < gSimpleTextHandleCount; Index++) {
		// In text mode, remote screen will be restored using 
        // the buffer maintained by consplitter, so avoid using
        // consplit handle to draw progress bar.
        if(gSimpleTextHandleBuffer[Index] == gST->ConsoleOutHandle) {
            continue;
        }
        Status = gBS->HandleProtocol (gSimpleTextHandleBuffer[Index], \
                        &gEfiSimpleTextOutProtocolGuid, \
                        &TxtOut);
        ASSERT_EFI_ERROR (Status);
        if(EFI_ERROR(Status)) {
            continue;
        }
        Status = TxtOut->OutputString(TxtOut,String);
        ASSERT_EFI_ERROR(Status);
    }

    return Status;
    
}
/**
  Helper routine to clear the text mode progress bar
  background portion.
  
  @param GOP        - Graphics output protocol instance.
  @param DestX      - Destination X on graphics screen.
  @param DestY      - Destination X on graphics screen.
  @param Width      - Width to be drawn.
  @param Height     - Height of progress bar.
  
**/
static
VOID
ClearTextProgressBarBackground(
    IN  UINTN                           DestX ,
    IN  UINTN                           DestY ,
    IN  UINTN                           Width,
    IN  UINTN                           Height
) {
    UINTN                   Row;
    UINT8                   Index;
    TextSetAttribute(EFI_BACKGROUND_BLACK | EFI_BLACK );
    // Clear the progress bar background screen portion
    for(Row = 0;Row < Height; Row++) {
       TextSetCursorPosition(DestX,DestY+Row);
       for(Index= 1; Index <= Width;Index++) {
           TextOutputString(L" ");
       }
    }
    return;
}
/**
  Helper routine to display progress bar border.
  It use the simple text output protocol to draw the border.
  
  @param GOP        - Graphics output protocol instance.
  @param DestX      - Destination X on graphics screen.
  @param DestY      - Destination X on graphics screen.
  @param Width      - Width to be drawn.
  @param Height     - Height of progress bar.
  @param FrameWidth - Frame width of progress bar.
  
**/
static
VOID
DrawTextModeProgressBarBorder(
    IN  UINTN                           DestX ,
    IN  UINTN                           DestY ,
    IN  UINTN                           Width,
    IN  UINTN                           Height
) {
    EFI_STATUS               Status;
    UINT8                    Index = 0;
    CHAR16                   *Line = NULL;
    UINTN                    LineMemSize = 0;          
    
    
    LineMemSize = (Width+1)* sizeof(CHAR16);
    Status = gBS->AllocatePool(EfiBootServicesData,\
                                LineMemSize,\
                                (void**)&Line);
    if(!EFI_ERROR(Status) && (Line != NULL)) { 
        gBS->SetMem(Line, LineMemSize,0);
    }
   
    ClearTextProgressBarBackground(DestX, DestY,Width,Height);
    TextSetAttribute(EFI_BACKGROUND_BLACK | EFI_GREEN);
    TextSetCursorPosition(DestX, DestY);
    for ( Index = 1; Index < Width-1; Index++ ) {
        Line[Index] = BOXDRAW_HORIZONTAL;
    }
    Line[0] = BOXDRAW_DOWN_RIGHT;
    Line[Width-1] = BOXDRAW_DOWN_LEFT;
    TextOutputString(Line);
    gBS->SetMem(Line, LineMemSize,0);

    TextSetCursorPosition(DestX, DestY+1);
    Line[0] = BOXDRAW_VERTICAL_RIGHT;
    TextOutputString(Line);
    gBS->SetMem(Line, LineMemSize,0);
    
    TextSetCursorPosition( DestX+Width-1, DestY+1);
    Line[0] = BOXDRAW_VERTICAL_LEFT;
    
    TextOutputString(Line);
    gBS->SetMem(Line, LineMemSize,0);
    
    TextSetCursorPosition(DestX, DestY+2);
    Line[0] = BOXDRAW_VERTICAL;
    TextOutputString(Line);
    gBS->SetMem(Line, LineMemSize,0);
    
    TextSetCursorPosition(DestX+Width-1, DestY+2);
    Line[0] =  BOXDRAW_VERTICAL;
    TextOutputString(Line);
    gBS->SetMem(Line, LineMemSize,0);
    
    TextSetCursorPosition(DestX, DestY+3);
    
    for(Index = 1; Index < Width -1; Index++) {
        Line[Index] = BOXDRAW_HORIZONTAL;
    }
    Line[0] = BOXDRAW_UP_RIGHT;
    Line[Width-1] = BOXDRAW_UP_LEFT;
    TextOutputString(Line);
    
    gBS->FreePool(Line);
    return;
}
/**
    Displays Progress Bar in Text mode.

    @param IN This                      protocol instance.
    @param IN AmiPostManagerProtocol    protocol instance.
    @param IN ProgressBarState          Progress bar state.
    @param IN UINTN                     Percent    // 0 - 100
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DisplayTextModeProgressBar(
    LEM_PROGRESS_BAR_PROTOCOL       *This,
    AMI_POST_MANAGER_PROTOCOL       *AmiPostManagerProtocol,
    LEM_PROGRESS_BAR_STATE          LemProgressBarState,
    IN UINTN                        Percent
) {
    EFI_STATUS                              Status;
    UINTN                                   BarXPos = 0;
    UINTN                                   BarYPos = 0;
    UINTN                                   BarWidth = 0;
    UINTN                                   BarHeight = 0;
    UINTN                                   NewProgressWidth = 0;
    UINTN                                   PrevXPos = 0;
    static UINTN                            CurXPos = 0;
    UINTN                                   Columns;
    UINTN                                   Rows;
    CHAR16                                  BoxStr[16];
    static EFI_GRAPHICS_OUTPUT_PROTOCOL     *Gop = NULL ;
    
    if(gST->ConOut == NULL) {
        return EFI_UNSUPPORTED;
    }
    gBS->SetMem(BoxStr, sizeof(BoxStr)/sizeof(BoxStr[0]), 0x0);
    gST->ConOut->QueryMode( gST->ConOut, gST->ConOut->Mode->Mode, &Columns, &Rows);
    if ( Gop == NULL ) {
        Status = gBS->LocateProtocol ( &gEfiGraphicsOutputProtocolGuid , NULL ,
                                       &Gop ) ;
        if ( EFI_ERROR(Status) ) {
            return Status ;
        }
    }
    BarWidth     =  52;
    BarXPos      = (Columns - BarWidth) / 2 ;
    // Draw progress bar after allocating space to draw progress percentage string
    BarYPos      =  Rows/2;
    BarHeight    =  0x3;
    switch(LemProgressBarState) {
        case LEM_PROGRESS_BAR_INIT:
            if(gProgressBarInitiated) {
                return EFI_INVALID_PARAMETER;
            }
            // Save the current BLT screen buffer.
            SaveRestoreGraphicsScreen(Gop, TRUE);
            DrawTextModeProgressBarBorder(BarXPos,BarYPos,BarWidth,BarHeight);
            gProgressBarInitiated = TRUE;
            gBarPercent = 0;
            CurXPos = BarXPos;
            break;
        case LEM_PROGRESS_BAR_UPDATE:
            if(!gProgressBarInitiated) {
                return EFI_INVALID_PARAMETER;
            }
            if((Percent > 100) || (Percent < gBarPercent)) {
                return EFI_INVALID_PARAMETER;
            }
            if((gBarPercent != 0) && (Percent == gBarPercent)) {
                return EFI_SUCCESS;
            }
            do {
                if(gBarPercent > 100) {
                    break;
                }
                UnicodeSPrint ( BoxStr ,
                                sizeof(BoxStr)/sizeof(BoxStr[0]) ,
                                L"%d%%" , gBarPercent) ;
                // Write the progress percentage at the center
                // of the Progress bar
                TextSetCursorPosition(BarXPos+(BarWidth - StrLen(BoxStr)*2)/2 ,\
                                      BarYPos+1);
                
                TextOutputString(BoxStr);
                
                PrevXPos = CurXPos;
                // Update progress blocks
                if((gBarPercent != 0 ) && (gBarPercent%2 == 0)) {
                    CurXPos++;
                }
                NewProgressWidth = CurXPos - PrevXPos;
                //Draw BarPercent
                if ( NewProgressWidth && (CurXPos < BarXPos+BarWidth-2)) {
                    BoxStr[0] = (CHAR16)BLOCKELEMENT_FULL_BLOCK ;
                    BoxStr[1] = (CHAR16)L'\0';
                    TextSetCursorPosition(CurXPos,BarYPos+2);
                    // Need to set attribute
                    TextOutputString(BoxStr);
                }
                gBarPercent++;
            } while(gBarPercent <= Percent);
            gBarPercent = Percent;
            break;
        case LEM_PROGRESS_BAR_CLOSE:
            
            if(!gProgressBarInitiated) {
                return EFI_INVALID_PARAMETER;
            }
            ClearTextProgressBarBackground(BarXPos, BarYPos, BarWidth,BarHeight);
            // Restore the previous BLT screen.
            SaveRestoreGraphicsScreen(Gop, FALSE);
            RestoreSerialConsole();
            if(gSimpleTextHandleBuffer != NULL) {
                gBS->FreePool(gSimpleTextHandleBuffer);
            }
            gProgressBarInitiated = FALSE;
            break;
        default:
            return EFI_INVALID_PARAMETER;
    }
    return Status;
}

/**
    Returns the flag to indicate progress bar is already initiated or not.

    @param none
    
    @retval BOOLEAN      TRUE - If progress bar is already drawn on the screen.
                         FALSE-If progress bar is already drawn on the screen.
    
    
**/
BOOLEAN
EFIAPI
IsProgressBarInitiated(
) {
    return gProgressBarInitiated;
}

/**
  Display progress bar and updates the progress percentage.
  Before updating the progress percentage, draw the progress bar
  with

  @param  IN This                 protocol instance.
  @param  UINT8                   Percent

  @retval EFI_SUCCESS           - progress bar updated successfully
  @retval EFI_INVALID_PARAMETER - Input parametes are wrong.
  @retval EFI_UNSUPPORTED	    - If the current post stage is unsupported.

**/

EFI_STATUS
EFIAPI
DisplayProgressBar(
    IN  LEM_PROGRESS_BAR_PROTOCOL   *This,
    IN  LEM_PROGRESS_BAR_STATE      ProgressBarState,
    IN  UINTN                       Percent
)
{
    EFI_STATUS                              Status = EFI_SUCCESS ;
    static AMI_POST_MANAGER_PROTOCOL        *AmiPostManagerProtocol = NULL ;
    TSE_POST_STATUS                         PostStatus;
    
    if ( AmiPostManagerProtocol == NULL ) {
        Status = gBS->LocateProtocol ( &gAmiPostManagerProtocolGuid , NULL ,
                                        &AmiPostManagerProtocol ) ;
        if ( EFI_ERROR(Status) ) {
            return Status ;
        }
    }
    
    PostStatus = AmiPostManagerProtocol->GetPostStatus();
    LEM_DEBUG((DEBUG_VERBOSE,"\n DisplayProgressBar TsePostStatus:%x ", PostStatus));
    
    //Check for the post status. The library supports progress display during QuietBoot screen or immediately after
    //It won't display progress during Post screen due to scrolling.
    
    PostStatus = AmiPostManagerProtocol->GetPostStatus();
    if( PostStatus > TSE_POST_STATUS_IN_BOOT_TIME_OUT) {
        return EFI_UNSUPPORTED;
    }
    if(PostStatus == TSE_POST_STATUS_IN_POST_SCREEN ) {
        Status = DisplayTextModeProgressBar(This,AmiPostManagerProtocol,ProgressBarState, Percent);
    } else {
        Status = DisplayQuietBootProgressBar(This,AmiPostManagerProtocol,ProgressBarState, Percent);
    }
    
    return Status;
}

/**
    LEM Progress Bar Protocol Entry

    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
EFIAPI
LEMProgressBarProtocolEntry(
  IN EFI_HANDLE       ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_HANDLE                      Handle = NULL;
    LEM_PROGRESS_BAR_PROTOCOL       *LEMProgressBarProtocol = NULL;
    
    
    Status = gBS->AllocatePool(EfiBootServicesData,
                            sizeof(LEM_PROGRESS_BAR_PROTOCOL),
                            (VOID**)&LEMProgressBarProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    LEMProgressBarProtocol->DisplayProgressBar = DisplayProgressBar;
    LEMProgressBarProtocol->IsProgressBarInitiated = IsProgressBarInitiated;
    
    // install protocol
    Status = gBS->InstallProtocolInterface (
                        &Handle,
                        &gLEMProgressBarProtocolGuid, 
                        EFI_NATIVE_INTERFACE,
                        LEMProgressBarProtocol
                    );
    
    return Status;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2019  Lenovo Group                  **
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
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
