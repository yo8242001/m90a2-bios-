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
// Name:		CustomComboDefault.h
//
// Description:	
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>
#ifndef __CUSTOM_DATE_DEFAULT_H__
#define __CUSTOM_DATE_DEFAULT_H__

//#define  GUI_VIEW_CUSTOM_DATE_CONTROL ESA_CUSTOM_CONTROL_4
// ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3

#define ATTR_DATE_MONTH_HEIGHT                              ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3
#define ATTR_DATE_MONTH_WIDTH                               ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+1
#define ATTR_DATE_MONTH_TOPMARGIN                           ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+2
#define ATTR_DATE_MONTH_LMARGIN                             ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+3
#define ATTR_DATE_MONTH_FONTSIZE                            ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+4

#define ATTR_DATE_DAY_HEIGHT                                ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+10
#define ATTR_DATE_DAY_WIDTH                                 ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+11
#define ATTR_DATE_DAY_TOPMARGIN                             ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+12
#define ATTR_DATE_DAY_LMARGIN                               ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+13
#define ATTR_DATE_DAY_FONTSIZE                              ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+14

#define ATTR_DATE_YEAR_HEIGHT                               ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+20
#define ATTR_DATE_YEAR_WIDTH                                ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+21
#define ATTR_DATE_YEAR_TOPMARGIN                            ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+22
#define ATTR_DATE_YEAR_LMARGIN                              ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+23
#define ATTR_DATE_YEAR_FONTSIZE                             ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+24

#define ATTR_DATE_WEEKDAY_HEIGHT                            ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+30
#define ATTR_DATE_WEEKDAY_WIDTH                             ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+31
#define ATTR_DATE_WEEKDAY_TOPMARGIN                         ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+32
#define ATTR_DATE_WEEKDAY_LMARGIN                           ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+33
#define ATTR_DATE_WEEKDAY_FONTSIZE                          ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+34

#define ATTR_DATE_TEXTBOX_BGCOLOR                           ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+40
#define ATTR_DATE_TEXTBOX_VALIGNMENT                        ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+41
#define ATTR_DATE_TEXTBOX_ALIGNMENT                         ESA_CUSTOM_CONTROL_ATTRIBUTE_START_3+42



#define CUSTOM_DATE_NEW_ATTRIBUTE_MAP_LIST \
{ATTR_DATE_MONTH_HEIGHT, GUI_VALUE_TYPE_NUM_32, SCALE_Y},\
{ATTR_DATE_MONTH_WIDTH, GUI_VALUE_TYPE_NUM_32, SCALE_X},\
{ATTR_DATE_MONTH_TOPMARGIN, GUI_VALUE_TYPE_NUM_32, SCALE_Y},\
{ATTR_DATE_MONTH_LMARGIN, GUI_VALUE_TYPE_NUM_32, SCALE_X},\
{ATTR_DATE_MONTH_FONTSIZE, GUI_VALUE_TYPE_NUM_32, SCALE_Y},\
{ATTR_DATE_DAY_HEIGHT, GUI_VALUE_TYPE_NUM_32, SCALE_Y},\
{ATTR_DATE_DAY_WIDTH, GUI_VALUE_TYPE_NUM_32, SCALE_X},\
{ATTR_DATE_DAY_TOPMARGIN, GUI_VALUE_TYPE_NUM_32, SCALE_Y},\
{ATTR_DATE_DAY_LMARGIN, GUI_VALUE_TYPE_NUM_32, SCALE_X},\
{ATTR_DATE_DAY_FONTSIZE, GUI_VALUE_TYPE_NUM_32, SCALE_Y},\
{ATTR_DATE_YEAR_HEIGHT, GUI_VALUE_TYPE_NUM_32, SCALE_Y},\
{ATTR_DATE_YEAR_WIDTH, GUI_VALUE_TYPE_NUM_32, SCALE_X},\
{ATTR_DATE_YEAR_TOPMARGIN, GUI_VALUE_TYPE_NUM_32, SCALE_Y},\
{ATTR_DATE_YEAR_LMARGIN, GUI_VALUE_TYPE_NUM_32, SCALE_X},\
{ATTR_DATE_YEAR_FONTSIZE, GUI_VALUE_TYPE_NUM_32, SCALE_Y},\
{ATTR_DATE_WEEKDAY_HEIGHT, GUI_VALUE_TYPE_NUM_32, SCALE_Y},\
{ATTR_DATE_WEEKDAY_WIDTH, GUI_VALUE_TYPE_NUM_32, SCALE_X},\
{ATTR_DATE_WEEKDAY_TOPMARGIN, GUI_VALUE_TYPE_NUM_32, SCALE_Y},\
{ATTR_DATE_WEEKDAY_LMARGIN, GUI_VALUE_TYPE_NUM_32, SCALE_X},\
{ATTR_DATE_WEEKDAY_FONTSIZE, GUI_VALUE_TYPE_NUM_32, SCALE_Y},\
{ATTR_DATE_TEXTBOX_BGCOLOR, GUI_VALUE_TYPE_NUM_32, NO_SCALING},\
{ATTR_DATE_TEXTBOX_VALIGNMENT, GUI_VALUE_TYPE_NUM_32, NO_SCALING},\
{ATTR_DATE_TEXTBOX_ALIGNMENT, GUI_VALUE_TYPE_NUM_32, NO_SCALING},\

extern "C" void* CreateCCustomDateControlWrapper(void* parent);

#endif
