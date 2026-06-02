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
// Name:		ThreeBlocksTextDefault.h
//
// Description:	
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>
#ifndef __THREEBLOCKSTEXT_DEFAULT_H__
#define __THREEBLOCKSTEXT_DEFAULT_H__

extern "C" void* CreateCThreeBlocksTextControlWrapper(void* parent);

#define ATTR_STRING1_FGCOLOR                        ESA_CUSTOM_CONTROL_ATTRIBUTE_START_8
#define ATTR_STRING2_FGCOLOR                        ESA_CUSTOM_CONTROL_ATTRIBUTE_START_8+1
#define ATTR_STRING3_FGCOLOR                        ESA_CUSTOM_CONTROL_ATTRIBUTE_START_8+2
#define ATTR_STRING2_AUTOHEIGHT                     ESA_CUSTOM_CONTROL_ATTRIBUTE_START_8+3


#define THREE_BLOCKS_TEXT_NEW_ATTRIBUTE_MAP_LIST \
{ATTR_STRING1_FGCOLOR, GUI_VALUE_TYPE_UNUM_32, NO_SCALING},\
{ATTR_STRING2_FGCOLOR, GUI_VALUE_TYPE_UNUM_32, NO_SCALING},\
{ATTR_STRING3_FGCOLOR, GUI_VALUE_TYPE_UNUM_32, NO_SCALING},\
{ATTR_STRING2_AUTOHEIGHT, GUI_VALUE_TYPE_BOOLEAN, NO_SCALING},\


#endif
