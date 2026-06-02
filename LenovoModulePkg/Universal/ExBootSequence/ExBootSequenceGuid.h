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
// $Header:\LenovoPkg\Universal\ExBootSequence\ExBootSequenceGuid.c $
//
// $Revision: 1 $
//
// $Date: 2018/04/23 11:20:49 IvanHu $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ExBootSequence\ExBootSequenceGuid.c $
//
// 1. 2018/04/23 11:20:49 IvanHu $
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ExBootSequenceGuid.h
//
// Description:
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _EX_BOOT_SEQUENCE_GUID_H_
#define _EX_BOOT_SEQUENCE_GUID_H_
#ifdef __cplusplus
extern "C" {
#endif

/****** DO NOT WRITE UPON THIS LINE *******/

//-------------------------------------------------------------------------
// Include Files
//-------------------------------------------------------------------------

//-------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//-------------------------------------------------------------------------
#define ExBootOrderVarName L"ExBootOrder"
#define ExPrimaryBootSequenceVarName L"ExPrimaryBootSequence"
#define ExAutoMaticBootSequenceVarName L"ExAutomaticBootSequence"
#define ExErrorBootSequenceVarName L"ExErrorBootSequence"
#define ExManufactureBootSequenceVarName L"ExManufactureBootSequence"
#define ExExcludeBootOptionVarName L"ExExcludeBootOption" //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003++

//-------------------------------------------------------------------------
// Internal Function Declaration
//-------------------------------------------------------------------------
extern EFI_GUID gExBootManagerGuid;

//-------------------------------------------------------------------------
// External Function/Variable Declaration
//-------------------------------------------------------------------------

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
