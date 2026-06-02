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
// Name:		CustomLogoDefault.h
//
// Description:	
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>
#ifndef __CUSTOM_LOGO_DEFAULT_H__
#define __CUSTOM_LOGO_DEFAULT_H__


extern "C" void* CreateCCustomLogoControlWrapper(void* parent);

#define ATTR_NO_SCALE                        ESA_CUSTOM_CONTROL_ATTRIBUTE_START_7
#define ATTR_NO_SCALE_WIDTH                        ATTR_NO_SCALE+1
#define ATTR_NO_SCALE_HIGHT                           ATTR_NO_SCALE_WIDTH +1
#define ATTR_NO_SCALE_RESOURCE_GUID                           ATTR_NO_SCALE_HIGHT +1

#define CUSTOM_LOGO_NEW_ATTRIBUTE_MAP_LIST \
{ATTR_NO_SCALE, GUI_VALUE_TYPE_BOOLEAN, NO_SCALING},\
{ATTR_NO_SCALE_WIDTH, GUI_VALUE_TYPE_NUM_32, NO_SCALING},\
{ATTR_NO_SCALE_HIGHT, GUI_VALUE_TYPE_NUM_32, NO_SCALING},\
{ATTR_NO_SCALE_RESOURCE_GUID, GUI_VALUE_TYPE_GUID, NO_SCALING},\

    

#endif
