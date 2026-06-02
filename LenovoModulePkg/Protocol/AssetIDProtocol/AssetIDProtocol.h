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

/** @file
  Declare the function for AssetID and used in other file.
  @copyright
  Copyright(c) 2019 American Megatrends Software(KunShan) Co.,Ltd.

  The AMI(KunShan) is the acronym of American Megatrends Software(KunShan) Co.,Ltd.
  It will be used in following copyright statement.

  The source code contained or described herein and all documents related to the
  source code ("Material") are owned by AMI(KunShan) or its suppliers or
  licensors. Title to the Material remains with AMI(KunShan) or its suppliers
  and licensors. The Material may contain trade secrets and proprietary and
  confidential information of AMI(KunShan) and its suppliers and licensors,
  and is protected by worldwide copyright and trade secret laws and treaty
  provisions. No part of the Material may be used, copied, reproduced, modified,
  published, uploaded, posted, transmitted, distributed, or disclosed in any way
  without AMI(KunShan)'s prior express written permission.

  No license under any patent, copyright, trade secret or other intellectual
  property right is granted to or conferred upon you by disclosure or delivery
  of the Materials, either expressly, by implication, inducement, estoppel or
  otherwise. Any license under such intellectual property rights must be
  express and approved by AMI(KunShan) in writing.

  Unless otherwise agreed by AMI(KunShan) in writing, you may not remove or alter
  this notice or any other notice embedded in Materials by AMI(KunShan) or
  AMI(KunShan)'s suppliers or licensors in any way.

  This file contains a ManufactureLib function declaration and is licensed 
  as such under the terms of your license agreement with AMI(KunShan) or your vendor.
  This file may be modified by the user, subject to the additional terms of the
  license agreement.

  @version 1

**/

#ifndef __ASSET_ID_PROTOCOL_H__
#define __ASSET_ID_PROTOCOL_H__

/**
  Check the status about AssetID.
  It used the global variable gAssetIdSimulationAttribute and
  gAssetIdSimulationData.

  @return EFI_STATUS indicate the status about AssetID.
  @retval EFI_UNSUPPORTED if the gAssetIdSimulationAttribute or
            gAssetIdSimulationData is NULL.
  @retval EFI_SUCCESS if both gAssetIdSimulationAttribute or
            gAssetIdSimulationData is valid.

**/
EFI_STATUS
CheckAssetIDStatus (
    VOID
    ) ;

EFI_STATUS
GetAssetIDAttribute (
    IN  UINT8   Block ,
    OUT UINT8   *Attribute
    ) ;

EFI_STATUS
SetAssetIDAttribute (
    IN  UINT8   Block ,
    OUT UINT8   *Attribute
    ) ;

EFI_STATUS
ReadAssetIDData (
    IN  UINT8   Block ,
    IN  UINT8   Offset ,
    IN  UINT8   Length ,
    OUT UINT8   *Data
    ) ;

EFI_STATUS
WriteAssetIDData (
    IN  UINT8   Block ,
    IN  UINT8   Offset ,
    IN  UINT8   Length ,
    IN  UINT8   *Data
) ;

/**
    Register Password Update Protocol Notify

    @param[in]  BlockNumber    Specify the block number, only support 6 and 7
                             currently.
    @param[in]  RegisterOffset Specify the offset reside in the block.
    @param[out] WriteValue     Point to the buffer which write the value to 
                             the AssetID.
    
    @retval void
    
**/
void
RegisterPasswordUpdateProtocolNotify(
    IN  UINT8   Block ,
    IN  UINT8   Offset ,
    IN  UINT8   Length ,
    IN  UINT8   *Data
);

#endif // __ASSET_ID_PROTOCOL_H__
