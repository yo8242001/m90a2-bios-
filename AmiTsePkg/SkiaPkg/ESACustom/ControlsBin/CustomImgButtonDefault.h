//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**     (C)Copyright 2011 - 2013, American Megatrends, Inc.     **//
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
// Name:		CustomImgButtonDefault.h
//
// Description:	
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>
#ifndef __CUSTOM_IMG_BUTTON_DEFAULT_H__
#define __CUSTOM_IMG_BUTTON_DEFAULT_H__

#define ATTR_IMAGERESOURCE_WIDTH                    ESA_CUSTOM_CONTROL_ATTRIBUTE_START_1
#define ATTR_IMAGERESOURCE_HEIGHT                   ESA_CUSTOM_CONTROL_ATTRIBUTE_START_1+1
#define ATTR_IMAGERESOURCE_TOPMARGIN                ESA_CUSTOM_CONTROL_ATTRIBUTE_START_1+2
#define ATTR_IMAGERESOURCE_LMARGIN                  ESA_CUSTOM_CONTROL_ATTRIBUTE_START_1+3
#define ATTR_INC_DEC_CALLBACK                       ESA_CUSTOM_CONTROL_ATTRIBUTE_START_1+4
#define ATTR_MOUSEOVER_STATE_NOT_SUPPORT                ESA_CUSTOM_CONTROL_ATTRIBUTE_START_1+5
#define ATTR_ARROW_SYMBOL_SUPPORT                ESA_CUSTOM_CONTROL_ATTRIBUTE_START_1+6
#define ATTR_ARROW_SYMBOL_LMARGIN                ESA_CUSTOM_CONTROL_ATTRIBUTE_START_1+7
#define ATTR_ARROW_SYMBOL_FGCOLOR                ESA_CUSTOM_CONTROL_ATTRIBUTE_START_1+8
#define ATTR_ARROW_SYMBOL_FGCOLORFOCUS                ESA_CUSTOM_CONTROL_ATTRIBUTE_START_1+9
#define ATTR_ARROW_SYMBOL_FGCOLORDISABLED                ESA_CUSTOM_CONTROL_ATTRIBUTE_START_1+10


#define CUSTOM_IMG_BUTTON_NEW_ATTRIBUTE_MAP_LIST \
{ATTR_IMAGERESOURCE_WIDTH, GUI_VALUE_TYPE_NUM_32, SCALE_X},\
{ATTR_IMAGERESOURCE_HEIGHT, GUI_VALUE_TYPE_NUM_32, SCALE_Y},\
{ATTR_IMAGERESOURCE_TOPMARGIN, GUI_VALUE_TYPE_NUM_32, SCALE_Y},\
{ATTR_IMAGERESOURCE_LMARGIN, GUI_VALUE_TYPE_NUM_32, SCALE_X},\
{ATTR_INC_DEC_CALLBACK, GUI_VALUE_TYPE_BOOLEAN, NO_SCALING},\
{ATTR_MOUSEOVER_STATE_NOT_SUPPORT, GUI_VALUE_TYPE_BOOLEAN, NO_SCALING},\
{ATTR_ARROW_SYMBOL_SUPPORT, GUI_VALUE_TYPE_BOOLEAN, NO_SCALING},\
{ATTR_ARROW_SYMBOL_LMARGIN, GUI_VALUE_TYPE_NUM_32, SCALE_X},\
{ATTR_ARROW_SYMBOL_FGCOLOR, GUI_VALUE_TYPE_NUM_32, NO_SCALING},\
{ATTR_ARROW_SYMBOL_FGCOLORFOCUS, GUI_VALUE_TYPE_NUM_32, NO_SCALING},\
{ATTR_ARROW_SYMBOL_FGCOLORDISABLED, GUI_VALUE_TYPE_NUM_32, NO_SCALING},\

extern "C" void* CreateCCustomImgButtonControlWrapper(void* parent);

#endif
