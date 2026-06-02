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
// Name:		LogVLContainerDefault.h
//
// Description:	
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>
#ifndef __LOG_VL_CONTAINER_DEFAULT_H__
#define __LOG_VL_CONTAINER_DEFAULT_H__

#define ATTR_SCROLLBAR_POSITION_TO_END              ESA_CUSTOM_CONTROL_ATTRIBUTE_START_16

#define LOG_VL_CONTAINER_ATTRIBUTE_MAP_LIST \
{ATTR_SCROLLBAR_POSITION_TO_END, GUI_VALUE_TYPE_BOOLEAN, NO_SCALING},\


extern "C" void* CreateCLogVLContainerWrapper(void* parent);


#endif
