//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************

/** @file
  Instances for LENOVO ProgressBarLib, it is basic implementation.

  @copyright
  Copyright(c) 1985-2019 American Megatrends Software(KunShan) Co.,Ltd.

  The terminology AMI(KunShan) mean American Megatrends Software(KunShan) Co.,Ltd.
  It will be used in following copyright statement.

  <em>
  The source code contained or described herein and all documents related to
  the source code ("Material") are owned by AMI(KunShan) or its suppliers or
  licensors. Title to the Material remains with AMI(KunShan) or its suppliers
  and licensors. The Material may contain trade secrets and proprietary and
  confidential information of AMI(KunShan) and its suppliers and licensors,
  and is protected by worldwide copyright and trade secret laws and treaty
  provisions. No part of the Material may be used, copied, reproduced, modified,
  published, uploaded, posted, transmitted, distributed, or disclosed in any way
  without AMI(KunShan)'s prior express written permission.

  No license under any patent, copyright, trade secret or other intellectual
  property right is granted to or conferred upon you by disclosure or delivery
  of the Materials, either expressly, by implication, inducement, estoppel or
  otherwise. Any license under such intellectual property rights must be
  express and approved by AMI(KunShan) in writing.

  Unless otherwise agreed by AMI(KunShan) in writing, you may not remove or
  alter this notice or any other notice embedded in Materials by AMI(KunShan)
  or AMI(KunShan)'s suppliers or licensors in any way.
  </em>

  @par Reference Specification:

**/

#include <Uefi/UefiBaseType.h>
#include <Uefi/UefiSpec.h>
#include <Protocol/GraphicsOutput.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/PrintLib.h>
#include <Protocol/AMIPostMgr.h>
#include <Token.h>
#include <Library/DebugLib.h> //EIP605467 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0407.++

/** @name
  Background and Front color which use show during flash the embedded controller.
**/
///@{
/** Front ground **/
GLOBAL_REMOVE_IF_UNREFERENCED   EFI_GRAPHICS_OUTPUT_BLT_PIXEL   FGColor = { GC_COLOR_GREEN, 0} ;
/** Back ground **/
GLOBAL_REMOVE_IF_UNREFERENCED   EFI_GRAPHICS_OUTPUT_BLT_PIXEL   BGColor = { GC_COLOR_BLACK, 0} ;
///@}

/**
  BarPercent, it is global variable, and before any firmware flash, it should be reinitalized.
**/
static UINTN    BarPercent = 0 ;

/**
  Initialize the progress bar, when flash device firmware, if it is finished
  that flash one firmware and ready to flash next one, global progress should
  be initialized to indicate new progress.
**/
VOID
InitProgressBar (
    VOID
)
{
    BarPercent = 0 ;
}

/**
  Display progress bar border.
  It use the graphics output protocol to draw the border.

**/
static
VOID
DrawProgressBarBorder (
    IN  EFI_GRAPHICS_OUTPUT_PROTOCOL    *Gop ,
    IN  UINTN                           DestX ,
    IN  UINTN                           DestY ,
    IN  UINTN                           Width ,
    IN  UINTN                           Height ,
    IN  UINTN                           FrameWidth
)
{
    EFI_STATUS  Status = EFI_SUCCESS ;

    Status = Gop->Blt ( Gop , &FGColor , EfiBltVideoFill , 0 , 0 ,
                    DestX , DestY , FrameWidth , Height , 0 ) ; // left border
    Status = Gop->Blt ( Gop , &FGColor , EfiBltVideoFill , 0 , 0 ,
                    DestX , DestY , Width , FrameWidth , 0 ) ; // top border
    Status = Gop->Blt ( Gop , &FGColor , EfiBltVideoFill , 0 , 0 ,
                    DestX + Width - FrameWidth , DestY , FrameWidth , Height , 0 ) ; // right border
    Status = Gop->Blt ( Gop , &FGColor , EfiBltVideoFill , 0 , 0 ,
                    DestX , DestY + Height - FrameWidth , Width , FrameWidth , 0 ) ; // bottom border

    return ;
}

/**
  Displays a progress bar dialog to indicate ongoing operation.

  It is invoked by the Flash routine to show progress bar, for example, capsule
  will use it to show progress bar.

  @param[in] Percent Indicate the percent of the current operation.

  @return EFI_STATUS The subroutine will return it.
**/
EFI_STATUS
FlashProgressBar (
    IN  UINTN   Percent
)
{
    EFI_STATUS                              Status = EFI_SUCCESS ;
    UINTN                                   BarXPos = 0 ,
                                            BarYPos = 0 ,
                                            BarWidth = 0 ,
                                            BarHeight = 0 ;
    UINTN                                   Percent1Width = 0 ;
    static UINTN                            OriDotPos = 0 ;
    static UINTN                            CurDotPos = 0 ;
    UINT32                                  HorizontalResolution = 0 ,
                                            VerticalResolution = 0 ;
    static EFI_GRAPHICS_OUTPUT_PROTOCOL     *Gop = NULL ;
    static AMI_POST_MANAGER_PROTOCOL        *mAmiPostManagerProtocol = NULL ;
    CHAR16                                  PercentStr[32] ;
    static EFI_UGA_PIXEL                    *PostScreenWithLogo = NULL; //EIP605467 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0407.++
    UINTN                                   BarBoxFrameWidth = 3 ;
    UINT8                                   Index ;

    for ( Index=0 ; Index < sizeof(PercentStr)/sizeof(PercentStr[0]) ;
            Index++ )
        PercentStr[Index] = 0 ;

    if ( Gop == NULL )
    {
        Status = gBS->LocateProtocol ( &gEfiGraphicsOutputProtocolGuid , NULL ,
                                        &Gop ) ;
        if ( EFI_ERROR(Status) ) return Status ;
    }

    if ( mAmiPostManagerProtocol == NULL )
    {
        Status = gBS->LocateProtocol ( &gAmiPostManagerProtocolGuid , NULL ,
                                        &mAmiPostManagerProtocol ) ;
        if ( EFI_ERROR(Status) ) return Status ;
    }

    // Show the progress bar at the screen center and 58.2% height.
    // The progress bar is 30pix height and half of screen width.
    HorizontalResolution    = Gop->Mode->Info->HorizontalResolution ;
    VerticalResolution      = Gop->Mode->Info->VerticalResolution ;
    BarWidth                = HorizontalResolution / 2 ;
    BarXPos                 = (HorizontalResolution - BarWidth) / 2 ;
    //-BarYPos                 = (VerticalResolution * 55) / 100 ;
    BarYPos                 = ((VerticalResolution * 582)/ 1000) + 30;
    BarHeight               = 30 ;

    if ( BarPercent == 0 )
    {
//EIP605467 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0407.>>++
        Status = gBS->AllocatePool( EfiBootServicesData,
                    HorizontalResolution * VerticalResolution * sizeof(EFI_UGA_PIXEL),
                    (VOID**)&PostScreenWithLogo);
        if (EFI_ERROR(Status)) return Status;
       
        Status = Gop->Blt (Gop,PostScreenWithLogo,
                     EfiBltVideoToBltBuffer,
                     (UINTN)0, (UINTN)0,
                     (UINTN)0, (UINTN)0,
                     HorizontalResolution, 
                     VerticalResolution, 0 );
        LEM_DEBUG((DEBUG_INFO,"\n save screen.Status:%r \n", Status));    
//EIP605467 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0407.<<++
        
        Status = Gop->Blt ( Gop, &BGColor , EfiBltVideoFill , 0 , 0 ,
                        BarXPos , BarYPos , BarWidth , BarHeight , 0 ) ;
        DrawProgressBarBorder ( Gop , BarXPos , BarYPos ,
                        BarWidth , BarHeight , BarBoxFrameWidth ) ;
//EIP605467 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0407.>>++
        LEM_DEBUG (( DEBUG_INFO , "[CHL]BarXPos = %x, BarHeight= %x, BarBoxFrameWidth= %x\n", 
                BarWidth , BarHeight , BarBoxFrameWidth)) ;
        LEM_DEBUG (( DEBUG_INFO , "[CHL]HorizontalResolution =%x\n", HorizontalResolution)) ;
//EIP605467 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0407.<<++
    }

    if ( BarPercent == 100 ) return EFI_SUCCESS ;

    do {
        BarPercent++ ;
        if ( BarPercent > 100 ) break ;

        UnicodeSPrint ( PercentStr ,
                        sizeof(PercentStr)/sizeof(PercentStr[0]) ,
                        L"%d%%" , BarPercent ) ;
        mAmiPostManagerProtocol->DisplayQuietBootMessage ( PercentStr ,
                        HorizontalResolution / 2 , BarYPos - 25 ,
                        CA_AttributeCustomised , FGColor , BGColor ) ;

        OriDotPos = CurDotPos ;
        CurDotPos = ( (BarWidth * BarPercent)%100 ) ?
                    ( (BarWidth * BarPercent) / 100 + 1 ) :
                    ( (BarWidth * BarPercent) / 100 ) ;
        Percent1Width = CurDotPos - OriDotPos ;
        //draw BarPercent
        if ( Percent1Width )
            Status = Gop->Blt ( Gop , &FGColor , EfiBltVideoFill , 0 , 0 ,
                            BarXPos + OriDotPos , BarYPos ,
                            Percent1Width , BarHeight , 0 ) ;
    } while( BarPercent <= Percent ) ;

//EIP605467 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0407.>>++
    //restore the screen that has been saved before 
    if ( BarPercent == 100 )
    {
        Status = Gop->Blt (Gop , PostScreenWithLogo,
                     EfiBltBufferToVideo,
                     (UINTN)0, (UINTN)0,
                     (UINTN)0, (UINTN)0,
                     HorizontalResolution,
                     VerticalResolution,0);
        LEM_DEBUG((DEBUG_INFO,"[TSE] RestoreGraphicsScreen [%dx%d],Status:%r \n",\
                               HorizontalResolution, VerticalResolution,Status));
        
        gBS->FreePool( (VOID **)PostScreenWithLogo );
        PostScreenWithLogo = NULL;
    }
//EIP605467 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0407.<<++
    
    return EFI_SUCCESS ;
}
