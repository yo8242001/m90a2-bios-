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
// Name:		CustomImgRoundBtnControlDefault.h
//
// Description:	
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>
#ifndef __CUSTOM_IMG_ROUND_BTN_DEFAULT_H__
#define __CUSTOM_IMG_ROUND_BTN_DEFAULT_H__

#define ATTR_IMG_WIDTH                      ESA_CUSTOM_CONTROL_ATTRIBUTE_START_12
#define ATTR_IMG_HEIGHT                     ESA_CUSTOM_CONTROL_ATTRIBUTE_START_12+1
#define ATTR_IMG_TOPMARGIN                  ESA_CUSTOM_CONTROL_ATTRIBUTE_START_12+2
#define ATTR_IMG_LMARGIN                    ESA_CUSTOM_CONTROL_ATTRIBUTE_START_12+3
#define ATTR_IMG_ALIGNMENT                  ESA_CUSTOM_CONTROL_ATTRIBUTE_START_12+4
#define ATTR_IMG_VALIGNMENT                 ESA_CUSTOM_CONTROL_ATTRIBUTE_START_12+5
#define ATTR_IMG_RESOURCE                   ESA_CUSTOM_CONTROL_ATTRIBUTE_START_12+6
#define ATTR_IMG_RESOURCEMOUSEOVER          ESA_CUSTOM_CONTROL_ATTRIBUTE_START_12+7
#define ATTR_IMG_RESOURCEFOCUS              ESA_CUSTOM_CONTROL_ATTRIBUTE_START_12+8
#define ATTR_IMG_RESOURCEDISABLED           ESA_CUSTOM_CONTROL_ATTRIBUTE_START_12+9
#define ATTR_IMG_RESOURCESELECTED           ESA_CUSTOM_CONTROL_ATTRIBUTE_START_12+10
#define ATTR_IMGROUNDBTN_INSET              ESA_CUSTOM_CONTROL_ATTRIBUTE_START_12+11
#define ATTR_IMG_BEFORETEXT                 ESA_CUSTOM_CONTROL_ATTRIBUTE_START_12+12
#define ATTR_IMG_AFTERTEXT                  ESA_CUSTOM_CONTROL_ATTRIBUTE_START_12+13
#define ATTR_AUTO_WIDTH_ADJUST              ESA_CUSTOM_CONTROL_ATTRIBUTE_START_12+14
#define ATTR_STROKE_COLORSELECTED           ESA_CUSTOM_CONTROL_ATTRIBUTE_START_12+15
#define ATTR_STROKE_WIDTHSELECTED           ESA_CUSTOM_CONTROL_ATTRIBUTE_START_12+16


#define CUSTOM_IMG_ROUND_BTN_NEW_ATTRIBUTE_MAP_LIST \
{ATTR_IMG_WIDTH, GUI_VALUE_TYPE_UNUM_32, SCALE_X},\
{ATTR_IMG_HEIGHT, GUI_VALUE_TYPE_UNUM_32, SCALE_Y},\
{ATTR_IMG_TOPMARGIN, GUI_VALUE_TYPE_NUM_32, SCALE_Y},\
{ATTR_IMG_LMARGIN, GUI_VALUE_TYPE_NUM_32, SCALE_X},\
{ATTR_IMG_ALIGNMENT, GUI_VALUE_TYPE_NUM_8, 0},\
{ATTR_IMG_VALIGNMENT, GUI_VALUE_TYPE_NUM_8, 0},\
{ATTR_IMG_RESOURCE, GUI_VALUE_TYPE_GUID, 0},\
{ATTR_IMG_RESOURCEMOUSEOVER, GUI_VALUE_TYPE_GUID, 0},\
{ATTR_IMG_RESOURCEFOCUS, GUI_VALUE_TYPE_GUID, 0},\
{ATTR_IMG_RESOURCEDISABLED, GUI_VALUE_TYPE_GUID, 0},\
{ATTR_IMG_RESOURCESELECTED, GUI_VALUE_TYPE_GUID, 0},\
{ATTR_IMGROUNDBTN_INSET, GUI_VALUE_TYPE_UNUM_32, SCALE_X},\
{ATTR_IMG_BEFORETEXT, GUI_VALUE_TYPE_BOOLEAN, 0},\
{ATTR_IMG_AFTERTEXT, GUI_VALUE_TYPE_BOOLEAN, 0},\
{ATTR_AUTO_WIDTH_ADJUST, GUI_VALUE_TYPE_BOOLEAN, 0},\
{ATTR_STROKE_COLORSELECTED, GUI_VALUE_TYPE_UNUM_32, NO_SCALING},\
{ATTR_STROKE_WIDTHSELECTED, GUI_VALUE_TYPE_UNUM_32, SCALE_X},\


extern "C" void* CreateCCustomImgRoundBtnControlWrapper(void* parent);

#endif
