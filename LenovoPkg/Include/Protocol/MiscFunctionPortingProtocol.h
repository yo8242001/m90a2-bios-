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

//******************************************************************************
// $Header:LenovoPkg\Include\Protocol\MiscFunctionPortingProtocol.h 2016/09/29 16:00:23 IvanHu $
//
// $Revision:1 $
//
// $Date: 2016/09/29 16:00:23 $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Include\Protocol\MiscFunctionPortingProtocol.h $
//
// 1. 2016/09/29 16:00:23 IvanHu
//    Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: MiscFunctionPortingProtocol.h
//
// Description:	
//    This file includes all the type definitions for EFI_MISC_FUNCTION_PORTING_PROTOCOL
//
//<AMI_FHDR_END>
//******************************************************************************

#ifndef _MISC_FUNCTION_PORTING_PROTOCOL_H_
#define _MISC_FUNCTION_PORTING_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#pragma pack(push,1)

typedef EFI_STATUS (EFIAPI *OEM_FUNCTION_2_RELATED) (BOOLEAN *CheckFlag);

typedef EFI_STATUS (EFIAPI *OEM_FUNCTION_3_RELATED) (UINT32 *ReturnValue);

typedef EFI_STATUS (EFIAPI *OEM_FUNCTION_4_RELATED) (UINTN *ReturnValue);

typedef struct _EFI_MISC_FUNCTION_PORTING_PROTOCOL {
    OEM_FUNCTION_2_RELATED    CheckBatteryLevelState;
    OEM_FUNCTION_2_RELATED    CheckEthernetState;
    OEM_FUNCTION_2_RELATED    CheckAudioState;
    OEM_FUNCTION_3_RELATED    GetCpuSpeedValue;
    OEM_FUNCTION_3_RELATED    GetCpuFsbValue;
    OEM_FUNCTION_3_RELATED    GetCpuCoreCountValue;
    OEM_FUNCTION_3_RELATED    GetMemorySpeedValue;
    OEM_FUNCTION_4_RELATED    GetMemorySizeValue;
    OEM_FUNCTION_4_RELATED    GetActiveVideoValue;
} EFI_MISC_FUNCTION_PORTING_PROTOCOL;

#pragma pack(pop)
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gMiscFunctionPortingProtocolGuid;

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
