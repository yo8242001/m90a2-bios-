//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************

/** @file
  Hook for device firmware update
**/

#ifndef __LNV_DEV_FW_UPD_HOOK_TEMPLATE_H__
#define __LNV_DEV_FW_UPD_HOOK_TEMPLATE_H__

#define BEFORE_SET_IMAGE_HOOK @elink(LnvDevFwUpdBeforeSetImageHookList, "@child,", " ", "")

#define AFTER_SET_IMAGE_HOOK  @elink(LnvDevFwUpdAfterSetImageHookList, "@child,", " ", "")

#define LNV_OEM_OVERRIDE_DEV_VER_HOOK @elink(LnvOemOverrideDevVerHookList, "@child,", " ", "")

#define LNV_OEM_OVERRIDE_LOWEST_SUPPORTED_VER_HOOK  @elink(LnvOemOverrideLowestSupportedVerHookList, "@child,", " ", "")

#endif // __LNV_DEV_FW_UPD_HOOK_TEMPLATE_H__
