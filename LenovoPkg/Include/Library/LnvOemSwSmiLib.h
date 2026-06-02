//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**   Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************


#ifndef _LNV_OEM_SWSMI_LIB_H_
#define _LNV_OEM_SWSMI_LIB_H_

/**
    LnvOemSwsmiLibSubFunction

    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LnvOemSwsmiLibSubFunction(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

#endif      // _LNV_OEM_SWSMI_LIB_H_
