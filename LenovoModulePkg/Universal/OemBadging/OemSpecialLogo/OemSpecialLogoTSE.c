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
// $Header:LenovoPkg\Universal\OemBadging\OemSpecialLogo\OemSpecialLogoTSE.c   2016/5/5 16:44:27    CliffZhu $
//
// $Revision: 1 $
//
// $Date:   2016/5/5 16:44:27  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\OemBadging\OemSpecialLogo\OemSpecialLogoTSE.c $
//
// 1.  2016/5/5 16:44:27   CliffZhu 
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: OemSpecialLogoTSE.c
//
// Description: 
//		
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <Efi.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <OemSpecialLogo.h>
#include "minisetup.h"
//LEM_Customized_PostLogo_MOD >>
#include <Setup.h>
//LEM_Customized_PostLogo_MOD <<


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern VOID CleanUpGif (VOID);
extern VOID DrawBltBuffer(
		    EFI_UGA_PIXEL *UgaBlt,
		    CO_ORD_ATTRIBUTE Attribute,
		    UINTN   Width,
		    UINTN   Height,
		    INTN    DestX,
		    INTN    DestY,
		    UINTN   BufferWidth
		    );	
extern BOOLEAN GifImageFlag;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
OEM_SPECIAL_LOGO_CLEAR_DATA     ClearData[MAX_SPECIAL_LOGO_SUPPORTED];

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    ClearEnergyStarLogo
        draw Black Logo to cover Energy Star Logo
        
    @param EFI_EVENT    Event,
    @param VOID         *Context
    
    @retval VOID
    
**/
VOID
ClearSpecialLogo(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
     INTN              CoordinateX = 0;
     INTN              CoordinateY = 0;
     UINTN             unBufferWidth=0;
     EFI_UGA_PIXEL     *UgaBlt = NULL;
     UINT64            BltBufferSize =0;
     UINTN             Width=0, Height=0;
     EFI_BADGING_DISPLAY_ATTRIBUTE   Attribute;
     UINT8             i;
     
     for(i = 0; i< MAX_SPECIAL_LOGO_SUPPORTED; i++){
         if(ClearData[i].LogoDrawn){
             Attribute = ClearData[i].Attribute ;
             Width = ClearData[i].Width ;
             Height = ClearData[i].Height ; 
             unBufferWidth = Width;   
             BltBufferSize = MultU64x32((UINT64)Width ,(UINT32)Height);
             BltBufferSize = MultU64x32( BltBufferSize ,sizeof (EFI_UGA_PIXEL));
             gBS->AllocatePool (EfiBootServicesData, BltBufferSize , &UgaBlt);
             MemSet(UgaBlt, BltBufferSize, 0);

             DrawBltBuffer (UgaBlt, Attribute, Width, Height, CoordinateX, CoordinateY, unBufferWidth);
             gBS->FreePool(UgaBlt);
             CoordinateY += Height;
         }
     }
}
 
VOID ClearLOGO(IN CO_ORD_ATTRIBUTE Attribute,IN UINTN Width,IN UINTN Height)      
{
    INTN              CoordinateX = 0;
    INTN              CoordinateY = 0;
    UINTN             unBufferWidth=0;
    EFI_UGA_PIXEL     *UgaBlt = NULL;
    UINT64            BltBufferSize =0;
    
    unBufferWidth = Width;
    
    BltBufferSize = MultU64x32((UINT64)Width ,(UINT32)Height);
    BltBufferSize = MultU64x32( BltBufferSize ,sizeof (EFI_UGA_PIXEL));
    gBS->AllocatePool (EfiBootServicesData, BltBufferSize , &UgaBlt);
    MemSet(UgaBlt, BltBufferSize, 0);

    DrawBltBuffer (UgaBlt, Attribute, Width, Height, CoordinateX, CoordinateY, unBufferWidth);
    gBS->FreePool(UgaBlt);
}

/**
    DrawOemSpecialLogo
        This function draw Black Logo to cover Energy Star Logo
        
    @param 
    
    @retval VOID
    
**/
VOID
DrawOemSpecialLogo()
{
    EFI_STATUS          Status;
    EFI_STATUS          DrawImageStatus = EFI_NOT_FOUND;    //do not modify the default value !
    INTN                CoordinateX = 0;
    INTN                CoordinateY = 0;
    EFI_GUID            gOEMSpecialLogoProtocolGuid = EFI_OEM_SPECIAL_LOGO_PROTOCOL_GUID;
    EFI_GUID            LogoGuid;
    UINT8               *ImageData = NULL;
    UINTN               ImageSize = 0;
    UINTN               Width=0, Height=0;
    BOOLEAN             AdjustSize = TRUE;
    OEM_LOGO_FORMAT     FormatType;
    UINT8               i,MAXLogoNumber = MAX_SPECIAL_LOGO_SUPPORTED;
    EFI_OEM_SPECIAL_LOGO_PROTOCOL  *gOemspecialLogoProtocol = NULL;
    EFI_BADGING_DISPLAY_ATTRIBUTE   Attribute;
    EFI_EVENT           ReadyToBootEvent;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    UINT8               LogoIndex = LogoIndexDefaultLogo;
//LEM_Customized_PostLogo_MOD >>
    EFI_GUID            gSetupGuid = SETUP_GUID;
    SETUP_DATA          SetupData;
    UINTN               VariableSize=sizeof(SETUP_DATA);
    UINT32              VarAttributes = 0;
//LEM_Customized_PostLogo_MOD <<
    BOOLEAN             SpecialLogoDrawn = FALSE;

    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] DrawOemSpecialLogo entry \n"));
    Status = gBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    
//LEM_Customized_PostLogo_MOD >>
    Status = gRT->GetVariable(L"Setup",&gSetupGuid, &VarAttributes, &VariableSize, &SetupData);
    if(SetupData.OEM_LOGO_FEATURE_SUPPORT == 0x01 && SetupData.OEM_LOGO_SUPPORT != 0x00) return;//Display Logo as User/Slideshow disable special logo
//LEM_Customized_PostLogo_MOD <<
    
    if(PostFlagProtocol != NULL){
        POST_FLAG_READ_MARCO(PostFlagProtocol, LogoIndex, sizeof(UINT8), &LogoIndex);
        if(LogoIndex == LogoIndexRomholeLogo) return ;//image is romhole logo, don't show special logo
    }

    
    Status = gBS->LocateProtocol (&gOEMSpecialLogoProtocolGuid, NULL, (VOID **) &gOemspecialLogoProtocol);
    if ( EFI_ERROR(Status) ) return;
    
    MemSet(ClearData, sizeof(OEM_SPECIAL_LOGO_CLEAR_DATA)*MAXLogoNumber, 0);
    for(i = 0; i< MAXLogoNumber; i++){
        Status = gOemspecialLogoProtocol->GetLogoInfo(&i,&Attribute,&LogoGuid,&FormatType);
        if(Status == EFI_SUCCESS){
            Status = GetGraphicsBitMapFromFV( &LogoGuid, &ImageData, &ImageSize );
            DrawImageStatus = DrawImage( 
                               ImageData,
                               ImageSize,
                               (CO_ORD_ATTRIBUTE)Attribute,
                               CoordinateX,
                               CoordinateY,
                               AdjustSize,
                               &Width,
                               &Height
                               );
            CoordinateY += Height;
            if(FormatType == FormatBMP) SpecialLogoDrawn = TRUE;

            ClearData[i].LogoDrawn = TRUE;
            ClearData[i].Attribute = Attribute;
            ClearData[i].Width = Width;
            ClearData[i].Height = Height;
            ClearData[i].FormatType = FormatType;
            MemFreePointer((VOID **)&ImageData);
        }
    }
    
    // >= 1 special log Draw success, add delay
    if(!EFI_ERROR(DrawImageStatus))
    {
        if(Special_LOGO_DELAY) gBS->Stall( Special_LOGO_DELAY * 1000 * 1000);
    }
    
    if(SpecialLogoDrawn){     
         Status = CreateReadyToBootEvent(
                        TPL_CALLBACK,
                        ClearSpecialLogo,  //Show Black Logo to cover Sepcial Logo
                        NULL,
                        &ReadyToBootEvent );     
    }

    for(i = 0; i< MAXLogoNumber ;i++){
        if(ClearData[i].LogoDrawn == TRUE){ 
             if(ClearData[i].FormatType == AnimateFormatGIF ){
                 CleanUpGif();
                 ClearLOGO(ClearData[i].Attribute,ClearData[i].Width,ClearData[i].Height);    
            }
         }
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] DrawOemSpecialLogo exit \n"));
    return;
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
