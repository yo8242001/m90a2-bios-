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
#ifndef __CUSTOM_COMBO_DEFAULT_H__
#define __CUSTOM_COMBO_DEFAULT_H__

#define ATTR_COMBO_FGCOLOR                    		ESA_CUSTOM_CONTROL_ATTRIBUTE_START_2
#define ATTR_COMBO_BGCOLOR                   		ESA_CUSTOM_CONTROL_ATTRIBUTE_START_2+1
#define ATTR_LIST_FGCOLOR                  			ESA_CUSTOM_CONTROL_ATTRIBUTE_START_2+2
#define ATTR_LIST_BGCOLOR							ESA_CUSTOM_CONTROL_ATTRIBUTE_START_2+3
#define ATTR_LIST_FGCOLORMOUSEOVER					ESA_CUSTOM_CONTROL_ATTRIBUTE_START_2+4
#define ATTR_LIST_FGCOLORFOCUS						ESA_CUSTOM_CONTROL_ATTRIBUTE_START_2+5
#define ATTR_LIST_FGCOLORDISABLED					ESA_CUSTOM_CONTROL_ATTRIBUTE_START_2+6
#define ATTR_LIST_BGCOLORFOCUS						ESA_CUSTOM_CONTROL_ATTRIBUTE_START_2+7
#define ATTR_LIST_BGCOLORMOUSEOVER					ESA_CUSTOM_CONTROL_ATTRIBUTE_START_2+8
#define ATTR_LIST_BGCOLORDISABLED					ESA_CUSTOM_CONTROL_ATTRIBUTE_START_2+9
#define ATTR_LIST_X									ESA_CUSTOM_CONTROL_ATTRIBUTE_START_2+10
#define ATTR_LIST_Y									ESA_CUSTOM_CONTROL_ATTRIBUTE_START_2+11
#define ATTR_LIST_FGCOLORSELECTED                   ESA_CUSTOM_CONTROL_ATTRIBUTE_START_2+12
#define ATTR_COMBO_HAS_BC_PARENT                    ESA_CUSTOM_CONTROL_ATTRIBUTE_START_2+13


#define CUSTOM_COMBO_NEW_ATTRIBUTE_MAP_LIST \
{ATTR_COMBO_FGCOLOR, GUI_VALUE_TYPE_UNUM_32, NO_SCALING},\
{ATTR_COMBO_BGCOLOR, GUI_VALUE_TYPE_UNUM_32, NO_SCALING},\
{ATTR_LIST_FGCOLOR, GUI_VALUE_TYPE_UNUM_32, NO_SCALING},\
{ATTR_LIST_BGCOLOR, GUI_VALUE_TYPE_UNUM_32, NO_SCALING},\
{ATTR_LIST_FGCOLORMOUSEOVER, GUI_VALUE_TYPE_UNUM_32, NO_SCALING},\
{ATTR_LIST_FGCOLORFOCUS, GUI_VALUE_TYPE_UNUM_32, NO_SCALING},\
{ATTR_LIST_FGCOLORDISABLED, GUI_VALUE_TYPE_UNUM_32, NO_SCALING},\
{ATTR_LIST_BGCOLORFOCUS, GUI_VALUE_TYPE_UNUM_32, NO_SCALING},\
{ATTR_LIST_BGCOLORMOUSEOVER, GUI_VALUE_TYPE_UNUM_32, NO_SCALING},\
{ATTR_LIST_BGCOLORDISABLED, GUI_VALUE_TYPE_UNUM_32, NO_SCALING},\
{ATTR_LIST_X, GUI_VALUE_TYPE_NUM_32, SCALE_X},\
{ATTR_LIST_Y, GUI_VALUE_TYPE_NUM_32, SCALE_Y},\
{ATTR_LIST_FGCOLORSELECTED, GUI_VALUE_TYPE_UNUM_32, NO_SCALING},\
{ATTR_COMBO_HAS_BC_PARENT, GUI_VALUE_TYPE_BOOLEAN, NO_SCALING},\


extern "C" void* CreateCCustomComboControlWrapper(void* parent);

#endif
