//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**     (C)Copyright 2011 - 2015, American Megatrends, Inc.     **//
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
//*****************************************************************//
#ifndef TOGGLECONTROLDEFAULT_H
#define TOGGLECONTROLDEFAULT_H

#define ATTR_TOGGLE_WIDTH                            ESA_CUSTOM_CONTROL_ATTRIBUTE_START_11
#define ATTR_TOGGLE_HEIGHT                           ESA_CUSTOM_CONTROL_ATTRIBUTE_START_11 + 1


#define TOGGLE_NEW_ATTRIBUTE_MAP_LIST \
{ATTR_TOGGLE_WIDTH, GUI_VALUE_TYPE_NUM_32, SCALE_X},\
{ATTR_TOGGLE_HEIGHT, GUI_VALUE_TYPE_NUM_32, SCALE_Y},\

	
extern "C" void* CreateCToggleControlWrapper(void* parent);

#endif
