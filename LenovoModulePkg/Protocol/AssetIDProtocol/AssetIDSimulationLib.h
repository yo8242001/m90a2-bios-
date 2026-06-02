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
// $Header:\LenovoPkg\Protocol\AssetIDProtocol\AssetIDSimulationLib.h   2016/09/29 16:00:00   IvanHu $
//
// $Revision: 1 $
//
// $Date:2016/09/29 16:00:00   $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Protocol\AssetIDProtocol\AssetIDSimulationLib.h $
//
// 1. 2016/09/29 16:00:00   IvanHu $
//    Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: AssetIDSimulationLib.h
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _ASSETID_SIMULATION_LIB_H_
#define _ASSETID_SIMULATION_LIB_H_
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
EFI_STATUS 
InitAssetidSimulationLib();

EFI_STATUS 
InitAssetidSmmSimulationLib();

EFI_STATUS 
AssetIDSimulationSetVariable(
    IN    UINT8    BlockNumber
);

EFI_STATUS 
AssetIDSimulationGetAttribute(
    IN    UINT8   BlockNumber,
    OUT   UINT8   *Attribute
);

EFI_STATUS 
AssetIDSimulationSetAttribute(
	IN    UINT8   BlockNumber,
	IN    UINT8   *Attribute
);

EFI_STATUS 
AssetIDSimulationRead(
    IN    UINT8    BlockNumber,
    IN    UINT8    RegisterOffset,
    OUT   UINT8    *ReadValue
);

EFI_STATUS 
AssetIDSimulationWrite(
    IN    UINT8    BlockNumber,
    IN    UINT8    RegisterOffset,
    IN    UINT8    *WriteValue
);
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
