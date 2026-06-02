/**
 * Copyright (c) 2011 - 2018 American Megatrends Inc.
 */
#ifndef __CUSTOM_ORDERED_LIST_EX_DEFAULT_H__
#define __CUSTOM_ORDERED_LIST_EX_DEFAULT_H__

#define ATTR_SUBTITLE_FGCOLOR                         ESA_CUSTOM_CONTROL_ATTRIBUTE_START_9


#define CUSTOM_ORDERLIST_EX_NEW_ATTRIBUTE_MAP_LIST \
{ATTR_SUBTITLE_FGCOLOR, GUI_VALUE_TYPE_UNUM_32, NO_SCALING},\


extern "C" void* CreateCustomOrderedListContainerExWrapper(void* parent);

#endif
