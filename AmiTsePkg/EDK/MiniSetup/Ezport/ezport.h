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
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
// $Archive: /Alaska/SOURCE/Modules/AMITSE2_0/AMITSE/Ezport/ezport.h $
//
// $Author: Madhans $
//
// $Revision: 5 $
//
// $Date: 2/19/10 1:02p $
//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
/** @file ezport.h
    Main header file for ezport style module.

**/
//**********************************************************************
#ifndef _EZPORT_H_
#define _EZPORT_H_

#if SETUP_STYLE_EZPORT

//Lenovo_eModule_Files_Override Start
#if defined LenovoTSE_SUPPORT && LenovoTSE_SUPPORT
#include <..\LenovoPkg\Include\LEMTseEsa.h>
#endif


#if defined LenovoTSE_SUPPORT && LenovoTSE_SUPPORT == 1
VOID        OverRideStyleUpdateFrameStrings(VOID *page);
VOID        OverRideStyleBeforeFrame(VOID *frame );
#endif //LenovoTSE_SUPPORT
//Lenovo_eModule_Files_Override End
VOID 		OverRideStyleInit( VOID );
VOID		OverRideStyleDrawPageBorder( UINT32 page );
VOID 		*OverRideStyleGetFrameInitData( UINT32 page, UINT32 frame );

#if SETUP_STYLE_FULL_SCREEN
	#define	STYLE_MAX_COLS	STYLE_FULL_MAX_COLS
	#define	STYLE_MAX_ROWS	STYLE_FULL_MAX_ROWS
#else
	#define	STYLE_MAX_COLS	STYLE_STD_MAX_COLS
	#define	STYLE_MAX_ROWS	STYLE_STD_MAX_ROWS
#endif

// Style Overrides...
#define STYLE_OVERRIDE_INIT
#define STYLE_OVERRIDE_PAGE_BORDER
#define STYLE_OVERRIDE_FRAME_INIT_DATA
#define STYLE_OVERRIDE_CONTROL_OVERFLOW
#define STYLE_OVERRIDE_INITIALIZE_FRAME
#define STYLE_OVERRIDE_INITIALIZE_OEM_FRAME
//Lenovo_eModule_Files_Override Start
#if  defined LenovoSetupUI_SUPPORT && LenovoSetupUI_SUPPORT ==1
#else
//Lenovo_eModule_Files_Override End
#define STYLE_OVERRIDE_NAV_TOKEN
//Lenovo_eModule_Files_Override Start
#endif
//Lenovo_eModule_Files_Override End
#define STYLE_OVERRIDE_ADD_CONTROLS
#define STYLE_OVERRIDE_FIRST_PAGE
#define	STYLE_OVERRIDE_VERSION_STRING
#define STYLE_OVERRIDE_FRAME_DRAWABLE

#endif /* SETUP_STYLE_EZPORT */

#endif /* _EZPORT_H_ */
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**        (C)Copyright 1985-2015, American Megatrends, Inc.    **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**             5555 Oakbrook Pkwy   , Norcross, GA 30071       **//
//**                                                             **//
//**                     Phone: (770)-246-8600                   **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
