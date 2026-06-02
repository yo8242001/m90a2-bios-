//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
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
// $Header:\LenovoPkg\Universal\ExBootSequence\ExBootSequenceCommon.c $
//
// $Revision: 1 $
//
// $Date: 2018/04/23 11:20:49 IvanHu $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ExBootSequence\ExBootSequenceCommon.c $
//
// 1. 2018/04/23 11:20:49 IvanHu $
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ExBootSequenceCommon.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <token.h>
#include <Setup.h>
#include "minisetup.h"
#include <setupdata.h>
#include <build\autoid.h>
#include <GenericVar.h>
#include <minisetupext.h>
#include "ExBootSequenceCommon.h"
#include <Protocol/FastBootProtocol2.h>
//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

EX_BOOT_SEQUENCE_STRING gExBootSequencString_Table[] = {
     {EX_UEFI_SUBTITLE, STRING_TOKEN(STR_EX_UEFI_SUBTITLE)},
     {EX_LEGACY_SUBTITLE, STRING_TOKEN(STR_EX_LEGACY_SUBTITLE)},
     {EX_EXCLUDE_SUBTITLE, STRING_TOKEN(STR_EX_EXCLUDE_SUBTITLE)},
     {EX_SATA_DEVICE, STRING_TOKEN(STR_EX_SATA_DEVICE)},
     {EX_USB_STORAGE_DEVICE, STRING_TOKEN(STR_EX_USB_STORAGE_DEVICE)},
     {EX_USB_CD_DEVICE, STRING_TOKEN(STR_EX_USB_CD_DEVICE)},
     {EX_NETWORK_DEVICE, STRING_TOKEN(STR_EX_NETWORK_DEVICE)},
     {EX_PCIE_SLOT_DEVICE, STRING_TOKEN(STR_EX_PCIE_DEVICE)},
     {EX_VMD_DEVICE, STRING_TOKEN(STR_EX_VMD_DEVICE)},
     {EX_END}
};

EX_BOOT_SEQUENCE_ITEM gDefaultExBootSequence_Table[] = 
{
    // BlockType        Junction  PreIndex PostIndex
    {EX_UEFI_SUBTITLE,    0xff,    0xff,    0x01,    0xFFFF,    0xFFF0}, //00
    {EX_BLANK_SUBTITLE,  0x02,    0x00,    0xff,    0xFFFF,    0xFFF1}, //01
    {EX_LEGACY_SUBTITLE,  0x01,    0xff,    0x03,    0xFFFF,    0xFFF0}, //02
    {EX_BLANK_SUBTITLE,  0x04,    0x02,    0xff,    0xFFFF,    0xFFF1}, //03
    {EX_EXCLUDE_SUBTITLE, 0x03,    0xff,    0x05,    0xFFFF,    0xFFF0}, //04
    {EX_BLANK_SUBTITLE,  0xff,    0x04,    0xff,    0xFFFF,    0xFFF1}, //05
};

UINTN gDefaultExBootSequence_TableSize = sizeof(gDefaultExBootSequence_Table);
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Allocate default pool

    @param UINTN      Size,

    
    @retval 
    
**/
VOID* 
AllocateDefaultPool(
  IN UINTN  Size
)
{
    VOID *Buffer = NULL;
    EFI_STATUS Status;
  
    Status = pBS->AllocatePool(EfiBootServicesData, Size, &Buffer);  
    if(EFI_ERROR(Status)) return NULL;
    
    pBS->SetMem(Buffer, Size, 0xff);
    
    return Buffer; 
}

/**
    InFastBootPath

    @param 

    
    @retval 
    
**/
BOOLEAN 
InFastBootPath()
{
#if defined POST_TIME_TUNING_SUPPORT && POST_TIME_TUNING_SUPPORT
    EFI_STATUS Status;
    EFI_GUID                  FastBootPolicyGuid = FAST_BOOT_POLICY_PROTOCOL2_GUID;
    FAST_BOOT_POLICY2         *gFastBootPolicy;
    
    Status = pBS->LocateProtocol(&FastBootPolicyGuid, NULL, (VOID**)&gFastBootPolicy);
    if(EFI_ERROR(Status)) return FALSE;
    
    return gFastBootPolicy->InFastBootPath;
    
#else
    return FALSE;
#endif
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
