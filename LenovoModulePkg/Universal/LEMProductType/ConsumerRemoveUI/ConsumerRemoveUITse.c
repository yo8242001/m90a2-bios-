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


//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "minisetup.h"
#include <Protocol\GraphicsOutput.h>
#include <LEMCommonDef.h>

#if defined OemBadging_SUPPORT && OemBadging_SUPPORT
#include <LenovoModulePkg\Universal\OemBadging\OemBadging.h>
#endif

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
//\LenovoModulePkg\Universal\OemBadging\LENOVO.BMP
#ifndef DEFAULT_LENOVO_LOGO_WIDTH
#define DEFAULT_LENOVO_LOGO_WIDTH 408
#endif

#ifndef DEFAULT_LENOVO_LOGO_HEIGHT
#define DEFAULT_LENOVO_LOGO_HEIGHT 240
#endif

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_STATUS SetNativeResFromEdid (VOID);
VOID AddImageDetailToACPI (UINT8 *ImageData, INTN CoordinateX, INTN CoordinateY, BOOLEAN GifImagePresence);
//EFI_STATUS GetGraphicsBitMapFromFV ( IN EFI_GUID *FileNameGuid, OUT VOID **Image, OUT UINTN *ImageSize );
extern UINTN            CurrentScreenresolutionX, CurrentScreenresolutionY; 

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    This function is a hook called to perform specific
    action for a POST hot key. This function is called
    periodically. This function is available as ELINK.

    @param Event: Timer event.
              Context: Event context; always NULL

    @retval VOID

**/
VOID ConsumerRUICheckForKey (EFI_EVENT Event, VOID *Context)
{
    return;
}

/**
    This function is the generic implementation of
    drawing quiet boot logo. This function is available
    as an ELINK.

    @param VOID

    @retval VOID

**/
VOID ConsumerRUIDrawQuietBootLogo(VOID)
{
#if defined OemBadging_SUPPORT && OemBadging_SUPPORT
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_GUID                    LogoFile = LENOVO_BMP_LOGO_GUID;
    UINT8                       *ImageData = NULL;
    UINTN                       ImageSize = 0;
    
    
#if TSE_SUPPORT_NATIVE_RESOLUTION
    SetNativeResFromEdid ();
#endif
    
    GetScreenResolution(&CurrentScreenresolutionX, &CurrentScreenresolutionY);
    
    //Add \LenovoModulePkg\Universal\OemBadging\LENOVO.BMP
    //to BGRT
    Status = GetGraphicsBitMapFromFV( &LogoFile, (VOID**)&ImageData, &ImageSize );
    if(!EFI_ERROR(Status))
        AddImageDetailToACPI(ImageData, ((INTN)((UINT32)CurrentScreenresolutionX-(UINT32)DEFAULT_LENOVO_LOGO_WIDTH))/2,
                ((((INTN)((UINT32)CurrentScreenresolutionY - (UINT32)DEFAULT_LENOVO_LOGO_HEIGHT))/2)/5)*4, TRUE);
#endif
    
    return;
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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
