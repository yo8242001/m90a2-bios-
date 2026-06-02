//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**     (C)Copyright 2011 - 2018, American Megatrends, Inc.     **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, 	             **//
//**					Georgia 30093  					         **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//

//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:		CustomEditBoxDefault.h
//
// Description:	
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>
#ifndef __CUSTOM_EDITBOX_DEFAULT_H__
#define __CUSTOM_EDITBOX_DEFAULT_H__

#define ATTR_EDITBOX_DISPLAY_PROMPT                     ESA_CUSTOM_CONTROL_ATTRIBUTE_START_10
#define ATTR_KEEP_SOFTKBD_DISPLAY                       ESA_CUSTOM_CONTROL_ATTRIBUTE_START_10 + 1
#define ATTR_SOFTKBD_BUTTON_X                           ESA_CUSTOM_CONTROL_ATTRIBUTE_START_10 + 2
#define ATTR_SOFTKBD_BUTTON_Y                           ESA_CUSTOM_CONTROL_ATTRIBUTE_START_10 + 3
#define ATTR_SOFTKBD_BUTTON_LOCATION_CHECK              ESA_CUSTOM_CONTROL_ATTRIBUTE_START_10 + 4

#define CUSTOM_EDITBOX_ATTRIBUTE_MAP_LIST \
{ATTR_EDITBOX_DISPLAY_PROMPT, GUI_VALUE_TYPE_BOOLEAN, NO_SCALING},\
{ATTR_KEEP_SOFTKBD_DISPLAY, GUI_VALUE_TYPE_BOOLEAN, NO_SCALING},\
{ATTR_SOFTKBD_BUTTON_X, GUI_VALUE_TYPE_NUM_32, SCALE_X},\
{ATTR_SOFTKBD_BUTTON_Y, GUI_VALUE_TYPE_NUM_32, SCALE_Y},\
{ATTR_SOFTKBD_BUTTON_LOCATION_CHECK, GUI_VALUE_TYPE_BOOLEAN, NO_SCALING},\


extern "C" void* CreateCCustomEditBoxControlWrapper(void* parent);

#endif
