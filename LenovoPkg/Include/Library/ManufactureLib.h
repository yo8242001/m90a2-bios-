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
  Delare the function which use to judge the manufacture process.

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

/**
  Check the manufacture status.

  @return BOOLEAN  TRUE if manufacture process is over, FALSE if manufacture
                   process is running.
**/
BOOLEAN
CheckMfgDone (
    VOID
   ) ;

/**
  Mtp /checkss:bit:BitNum
  
  @param IN UINT8 BitNum
                    0 ~ 31
  
  @return BOOLEAN  TRUE if bit set,
                   FALSE if bit not set (default).
**/
BOOLEAN
MtpCheckssBit (
    IN UINT8 BitNum
);

