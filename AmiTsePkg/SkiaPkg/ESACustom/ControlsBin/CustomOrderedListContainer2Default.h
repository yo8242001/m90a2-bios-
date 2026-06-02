/**
 * Copyright (c) 2011 - 2018 American Megatrends Inc.
 */
#ifndef __CUSTOM_ORDERED_LIST_2_DEFAULT_H__
#define __CUSTOM_ORDERED_LIST_2_DEFAULT_H__

#define ATTR_SCROLL_BAR_THUMB_RADIUS                        ESA_CUSTOM_CONTROL_ATTRIBUTE_START_14
#define ATTR_ITEM_TEXT_RMARGIN                              ESA_CUSTOM_CONTROL_ATTRIBUTE_START_14+1


#define CUSTOM_ORDERLIST_2_NEW_ATTRIBUTE_MAP_LIST \
{ATTR_SCROLL_BAR_THUMB_RADIUS, GUI_VALUE_TYPE_UNUM_32, SCALE_X},\
{ATTR_ITEM_TEXT_RMARGIN, GUI_VALUE_TYPE_NUM_32, SCALE_X},\
    
    
extern "C" void* CreateCustomOrderedListContainer2Wrapper(void* parent);

#endif
