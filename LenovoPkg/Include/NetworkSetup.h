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
  Structures, Interfaces, GUID and so on. those for NetworkStack.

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

**/

#ifndef __NETWORK_SETUP_H__
#define __NETWORK_SETUP_H__
/**
  The GUID is used to set or get the POST_STATIC_SETUP structure.
**/
// {11bad188-1685-45cb-8079-5795a5020672} 
#define POST_STATIC_SETUP_GUID \
    {0x11bad188, 0x1685, 0x45cb, 0x80, 0x79, 0x57, 0x95, 0xa5, 0x2, 0x6, 0x72}

/**
  The structure save the value during post and consumed during setup.

  Some setup item depend on the binding driver. if the binding haven't install
  yet, you can't see it. for example, RAID page, HTTP Configuration page,
  and so on.
  Those setup item visual attribute should be get during POST and keep in setup.
**/
typedef struct _POST_STATIC_SETUP {
    //
    // Save the status about HTTP, and used it to decide if suppress the
    // HTTP Configuration page.
    //
//  UINT8   HttpsSupport;      //EIP573593 [USI][Lenovo-AIO][M90a-2][Internal] Integrate CloudBootMenu module --
    UINT8   HttpsBoot;         //EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)++
    UINT8   CustomHttpsBoot;   //EIP573593 [USI][Lenovo-AIO][M90a-2][Internal] Integrate CloudBootMenu module ++
//    UINT8   WirelessLanPxeBoot ; //EIP575215
} POST_STATIC_SETUP ;

#endif
