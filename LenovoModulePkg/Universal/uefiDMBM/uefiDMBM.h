//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Universal\uefiDMBM\uefiDMBM.h   2013/02/28 13:23:16   lucifer $
//
// $Revision:1 $
//
// $Date: 2013/02/28 13:23:16 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\uefiDMBM\uefiDMBM.h $
//
// 1. 2013/02/28 13:23:16    lucifer
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  uefiDMBM.h
//
// Description:    
//    
//
//<AMI_FHDR_END>
//******************************************************************************

#ifndef _UEFI_DMBM_H_
#define _UEFI_DMBM_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <token.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#define    EFI_EDU_FILE_NAME            L"EFI\\BOOT\\LenovoEDU.EFI"                 //F4
#define    EFI_OKR_FILE_NAME            L"EFI\\BOOT\\LenovoOKR.EFI"                 //F2
#define    EFI_LRS_BOOTMGR_NAME        L"EFI\\MICROSOFT\\BOOT\\lrsbootmgr.EFI"      //F2
//LEM_D20180206_CZ_Bootlenovobt.efi Start
#define    EFI_LENOVOBT_FILE_NAME      L"\\EFI\\BOOT\\LENOVOBT.EFI"   //F2 
//LEM_D20180206_CZ_Bootlenovobt.efi End
#define LRS_ESP_GUID \
    {0xBFBFAFE7, 0xA34F, 0x448A, 0x9A, 0x5B, 0x62, 0x13, 0xEB, 0x73, 0x6C, 0x22}

#define LRS_TYPE_EDU   BIT0
#define LRS_TYPE_OKR   BIT1
//LEM_D20150114_CZ_IntegrateOKR Start
#define LRS_TYPE_BOOTMGR BIT2
//LEM_D20150114_CZ_IntegrateOKR End
//LEM_D20180206_CZ_Bootlenovobt.efi Start
#define LRS_TYPE_RNR BIT3
//LEM_D20180206_CZ_Bootlenovobt.efi End
#define UEFI_DMBM_resolution_HorRes  1024
#define UEFI_DMBM_resolution_VerRes  768

// DMBMHOTKey
#define UEFI_DMBM_NO_KEYPRESSED     0x00  //No button pressed
#define UEFI_DMBM_F2_HOTKEY            0x08  //EFI_SCAN_F2
#define UEFI_DMBM_F4_HOTKEY            0x0d  //EFI_SCAN_F4
#define UEFI_DMBM_F12POPUP_HOTKEY    0x0B  //EFI_SCAN_F12
#define UEFI_DMBM_BLUE_BUTTON       0x0A  //Blue Button is pressed

// EDUSetup
#define    LRS_EDU_NO_SETUPMODE        0x0
#define    LRS_EDU_SETUPMODE_OPEN      0x1
#define    LRS_EDU_SETUPMODE_PROTECT   0x2
#define    LRS_EDU_SETUPMODE_EXAM      0x3
#define    LRS_EDU_SETUPMODE_MAX       0x4  //inc this value for smi input parameter checking

// EDUBIOSSetup
#define    EDU_BIOS_SETUP_DISABLE      0x0
#define    EDU_BIOS_SETUP_ENABLE       0x1
#define    EDU_BIOS_SETUP_MAX          0x2  //inc this value for smi input parameter checking

#define CSM_LAUNCH_POLICY_ENABLE    1
#define CSM_LAUNCH_POLICY_DISABLE   0

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------


/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************
