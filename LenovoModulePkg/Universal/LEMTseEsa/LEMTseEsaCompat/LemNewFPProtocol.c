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
// $Header:AmiTsePkg\EDK\MiniSetup\LenovoSetupUI\LemNewFPProtocol.c   2013/10/31 11:24:06 CliffZhu $
//
// $Revision: 1 $
//
// $Date: 2013/10/31 11:24:15  $
//******************************************************************************
// Revision History
// ----------------
// $Log:AmiTsePkg\EDK\MiniSetup\LenovoSetupUI\LemNewFPProtocol.c $
//
// 1. 2013/10/31 11:24:23 CliffZhu $
//   Initial Version.
 
/**
   Name: LemNewFPProtocol.c
 
   Description: 

**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <Dxe.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "minisetup.h"
#include <LenovoFPPromptProtocol.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:   FullClearScreen
    Description: ClearScreen befor draw Prompt picture 
    
    @param  

    @retval  

**/
void FullClearScreen() 
{
    EFI_STATUS            Status;
    UINT32                HorizontalResolution, VerticalResolution;
    EFI_GRAPHICS_OUTPUT_PROTOCOL *gGOP;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL mEfiColors = {0x00, 0x00, 0x00, 0x00};
  
    Status = pBS->LocateProtocol (
                &gEfiGraphicsOutputProtocolGuid, 
                NULL, 
                &gGOP
                );

    if (EFI_ERROR(Status)) 
    {
       // Just better than nothing but worse than anyting
       pST->ConOut->ClearScreen( pST->ConOut);
    }
#if SETUP_USE_GRAPHICS_OUTPUT_PROTOCOL
    if (gGOP) 
    {
        HorizontalResolution = gGOP->Mode->Info->HorizontalResolution;
        VerticalResolution = gGOP->Mode->Info->VerticalResolution;
        Status = gGOP->Blt(gGOP,&mEfiColors,EfiBltVideoFill,0,0,0,0,HorizontalResolution,VerticalResolution,HorizontalResolution); 
    }
#endif
}

/**
    Procedure:   LenovoFPDrawPrompt
    Description: This routine will be invoked by FP driver and draw a image on screen(X, Y) 
    
    @param  LENOVO_FINGERPRINT_PROMPT_PROTOCOL *This
            UINTN PromptId
            INTN X
            INTN Y

    @retval  

**/
EFI_STATUS
LenovoFPDrawPrompt(
    IN LENOVO_FINGERPRINT_PROMPT_PROTOCOL *This,
    IN UINTN PromptId, // Prompt ID
    IN INTN X, // Offset from the left edge
    IN INTN Y // Offset from the top edge
)
{
    EFI_GUID     Usedlogoguid;
    EFI_GUID     gScanlogoguid = LENOVO_FINGERPRINT_SCAN_FINGER_LOGO_GUID;
    EFI_GUID     gAuthenticatedlogoguid = LENOVO_FINGERPRINT_AUTHENTICATED_LOGO_GUID;
    EFI_GUID     gErrorlogoguid = LENOVO_FINGERPRINT_ERROR_LOGO_GUID;
    EFI_STATUS   Status;
    UINT8        *ImageData = NULL;
    UINTN        ImageSize = 0;
    UINTN        height, width;
    
    
    switch(PromptId)
    {
        case 0 :
            Usedlogoguid = gScanlogoguid;
            break;
        case 1 :
            Usedlogoguid = gAuthenticatedlogoguid;
            break;
        case 2 :
            Usedlogoguid = gErrorlogoguid;
            break;
        default :
            break;
    }
    
    Status =  GetGraphicsBitMapFromFV( &Usedlogoguid, &ImageData, &ImageSize );   
    
    FullClearScreen();
   
    if(EFI_SUCCESS == Status)
    {
        DrawImage( ImageData, ImageSize, CA_AttributeRightTop, X, Y, FALSE, &width, &height );
        if(ImageData) pBS->FreePool(ImageData);
    }
    
    return EFI_SUCCESS;
}
 
/**
    Procedure:   LenovoFPPromptProtocol
    Description: 
    
    @param  

    @retval  

**/
EFI_STATUS LenovoFPPromptProtocol()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_HANDLE  NewHandle;
    EFI_GUID    gEfiLenovoFPPromptProtocolGuid = LENOVO_FINGERPRINT_PROMPT_PROTOCOL_GUID;
    LENOVO_FINGERPRINT_PROMPT_PROTOCOL * LenovoFPPromptProtocol = NULL;

    //allocate buffer and initial EfiLenovoPasswordEncode
    Status = pBS->AllocatePool(
                    EfiBootServicesData,
                    sizeof(LENOVO_FINGERPRINT_PROMPT_PROTOCOL),
                    &LenovoFPPromptProtocol);
    if (EFI_ERROR(Status)) return Status;
   
    LenovoFPPromptProtocol->DrawPrompt = LenovoFPDrawPrompt;
    
    //install password protocols
    NewHandle = NULL; 
    Status = pBS->InstallProtocolInterface (
                    &NewHandle,
                    &gEfiLenovoFPPromptProtocolGuid, 
                    EFI_NATIVE_INTERFACE,
                    LenovoFPPromptProtocol
                    );
    
    return Status;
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
