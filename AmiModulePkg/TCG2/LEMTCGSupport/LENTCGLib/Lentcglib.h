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
// $Header:\AmiModulePkg\TCG2\LEMTCGSupport\LENTCGLib\Lentcglib.h   2012/8/31 10:00:15    Updator$
//
// $Revision:x $
//
// $Date: 2012/8/31 10:34:01 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\AmiModulePkg\TCG2\LEMTCGSupport\LENTCGLib\Lentcglib.h $
// 
// 1. 2012/8/31 10:04:58    Creator
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  Lentcglib.h
//
// Description: 
//      simple description of this file
//<AMI_FHDR_END>
//******************************************************************************
#ifndef  _LENOVO_TCPA_DXE_H_
#define  _LENOVO_TCPA_DXE_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <protocol\AcpiSupport.h>
#include <Protocol\LegacyBios.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#pragma pack(push, 1)

#define TPM_PP_LIFE_LOCK_VARIABLE_GUID \
    {0x9e87b499, 0xaa6a, 0x48cc, 0x82, 0x7b, 0x90, 0x23, 0xe7, 0xba, 0xa3, 0xa2}

#define EFI_ACPI_TABLE_VERSION_X        (EFI_ACPI_TABLE_VERSION_2_0 | EFI_ACPI_TABLE_VERSION_3_0 | EFI_ACPI_TABLE_VERSION_4_0)
#define EFI_ACPI_TABLE_VERSION_ALL      (EFI_ACPI_TABLE_VERSION_1_0B|EFI_ACPI_TABLE_VERSION_X)

#define TCGAML_MULTI_NAME_PREFIX    0x2f    //'/'
#define TCGAML_PR_EXTOP             0x5B    //'['

typedef struct {
    UINT8       physicalPresenceLifetimeLock;
} LIFE_TIME_LOCK;

typedef struct
{   UINT16   VID;
    UINT16   DID;
} NTC_ID_STRUC;   
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_STATUS
GetFFSDateAddress(
 IN EFI_GUID    Guid,
 IN UINTN       FvAddress,
 OUT UINTN     *DateAddress,
 OUT UINTN      *DateSize
);

EFI_STATUS
dTPMSwitchTofTPM();

EFI_STATUS
fTPMSwitchTodTPM();

BOOLEAN CheckMFGDone();

#pragma pack()

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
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
