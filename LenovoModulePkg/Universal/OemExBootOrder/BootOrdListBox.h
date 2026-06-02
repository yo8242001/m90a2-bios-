//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2009, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
// $Archive: LenovoPkg\Universal\OemExBootOrder\BootOrdListBox.h $
//
// $Author:  $
//
// $Revision:  $
//
// $Date:  $
//
//*****************************************************************//
//*****************************************************************//
// Revision History
//
//*****************************************************************//
//*****************************************************************//
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:		BootOrdListBox.h
//
// Description:	Header file for code to handle ordered list box controls
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#ifndef _BOOTORDER_LISTBOX_H_
#define	_BOOTORDER_LISTBOX_H_

//----------------------------------------------------------------------
// Include Files
//----------------------------------------------------------------------
#include "Efi.h" 
#include "popupsel.h"

//----------------------------------------------------------------------
// Macro/Type/Structure Definition
//----------------------------------------------------------------------
#define ACTION_UP   1
#define ACTION_DOWN 2

#define HP_CATALOG_MENU_INDENT		0
#define HP_CATALOG_FOLDER_INDENT	2
#define HP_CATALOG_ITEM_INDENT		4

#define OEM_EX_PRIMAYR_BOOT_ORDER_MODE            		0x11
#define OEM_EX_ERROR_BOOT_ORDER_MODE             		0x12
#define OEM_EX_AUTO_BOOT_ORDER_MODE             	    0x13
#define OEM_EX_MANUFACTURE_BOOT_ORDER_MODE              0x14
#define OEM_EX_EXCLUDE_PRIMARY_BOOT_ORDER_MODE     		0x21
#define OEM_EX_EXCLUDE_ERROR_BOOT_ORDER_MODE     		0x22
#define OEM_EX_EXCLUDE_AUTO_BOOT_ORDER_MODE     	    0x23
#define OEM_EX_EXCLUDE_MANUFACTURE_BOOT_ORDER_MODE     	0x24

//TBD// May be removed if not needed.
#ifndef TRUE
	#define TRUE 1
	#define FALSE 0
#endif
#define	BOOTORDER_LISTBOX_MEMBER_VARIABLES	\
    VOID	*ScreenBuf;				\
	/*EFI_HII_HANDLE*/VOID*  ListHandle;\
	UINT16	DisplayMode;   \
	UINT16	EditMode;   \
	UINT8	Dirty;\
	UINT16  PopupBorder;		\
	BOOLEAN	Border;				\
	BOOLEAN	Shadow;				\
	UINT16	Style;				\
	UINT16	Help1;				\
	UINT16	Help2;				\
	UINT16	Help3;				\
	BOOLEAN	Visible;                \
	UINT16 QuitBBSLoop;			\
	UINT16  FirstVisibleSel;		\
	UINT16  LastVisibleSel ;		\
	UINT16	HiddenItemCount;       

/*  These variables are defined in PopupSel control
	UINT16	Sel;                    \
	UINT16	ItemCount;				\
    UINT16  *PtrTokens;*/

typedef struct _BOOTORDER_LISTBOX_METHODS	BOOTORDER_LISTBOX_METHODS;

typedef struct _BOOTORDER_LISTBOX_DATA
{
	BOOTORDER_LISTBOX_METHODS	*Methods;

	OBJECT_MEMBER_VARIABLES
	CONTROL_MEMBER_VARIABLES
	POPUPSEL_MEMBER_VARIABLES
    BOOTORDER_LISTBOX_MEMBER_VARIABLES
	
}
BOOTORDER_LISTBOX_DATA;

#define	BOOTORDER_LISTBOX_METHOD_FUNCTIONS                
    
struct _BOOTORDER_LISTBOX_METHODS
{
	OBJECT_METHOD_FUNCTIONS
	CONTROL_METHOD_FUNCTIONS
	BOOTORDER_LISTBOX_METHOD_FUNCTIONS
};

extern  POPUPSEL_METHODS gPopupSel;
extern BOOTORDER_LISTBOX_METHODS gBootOrdListBox;

// Object Methods
EFI_STATUS BootOrdListBoxCreate( VOID **object );
EFI_STATUS BootOrdListBoxDestroy( VOID *object, BOOLEAN freeMem );
EFI_STATUS BootOrdListBoxInitialize( VOID *object, VOID *data );
EFI_STATUS BootOrdListBoxDraw( VOID *object );
EFI_STATUS BootOrdListBoxHandleAction(VOID *object, ACTION_DATA *Data);
EFI_STATUS BootOrdListBoxSetCallback( VOID *object, VOID *container, OBJECT_CALLBACK callback, VOID *cookie );

// Control Methods
EFI_STATUS BootOrdListBoxSetFocus(VOID *object, BOOLEAN focus);
EFI_STATUS BootOrdListBoxSetPosition(VOID *object, UINT16 Left, UINT16 Top);
EFI_STATUS BootOrdListBoxSetDimensions(VOID *object, UINT16 Width, UINT16 Height);
EFI_STATUS BootOrdListBoxSetAttributes(VOID *object, UINT8 FGColor, UINT8 BGColor);
EFI_STATUS BootOrdListBoxGetControlHeight( VOID *listbox, VOID* frame, UINT16 *height );

#endif /* _BOOTORDER_LISTBOX_H_ */


//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2009, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**     5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
