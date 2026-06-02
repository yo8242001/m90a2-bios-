//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************

/** @file
  Instances for LENOVO HttpBootLib, it is basic implementation.

  @copyright
  Copyright(c) 1985-2019 American Megatrends Software(KunShan) Co.,Ltd.

  The terminology AMI(KunShan) mean American Megatrends Software(KunShan) Co.,Ltd.
  It will be used in following copyright statement.

  <em>
  The source code contained or described herein and all documents related to
  the source code ("Material") are owned by AMI(KunShan) or its suppliers or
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

  Unless otherwise agreed by AMI(KunShan) in writing, you may not remove or
  alter this notice or any other notice embedded in Materials by AMI(KunShan)
  or AMI(KunShan)'s suppliers or licensors in any way.
  </em>

  @par Reference Specification:

**/

#include <../AmiNetworkPkg/UefiNetworkStack/Common/HttpBootDxe/HttpBootDxe.h>

/**
  Current only support 10 LAN controller at same time, if you need more, modify
  it.
**/
#define LNV_MAX_LAN_CTRL_FOR_HTTP_BOOT  10

/**
  It is implemented in HttpBootConfig.c file, i invoke it indirectly to meet
  LENOVO request.
**/
extern
EFI_STATUS
HttpBootAddBootOption (
  IN   HTTP_BOOT_PRIVATE_DATA   *Private,
  IN   BOOLEAN                  UsingIpv6,
  IN   CHAR16                   *Description,
  IN   CHAR16                   *Uri
  ) ;

/**
  Array for HTTP boot private data.
**/
HTTP_BOOT_PRIVATE_DATA*  gHttpPrivData[LNV_MAX_LAN_CTRL_FOR_HTTP_BOOT] = {0} ;

/**
  Count the LAN controller which have setup form.
**/
UINT8                    gHttpPrivDataCount = 0 ;

/**
  When save new boot option for HTTP Boot, the routine will be invoked, it
  will invoke HttpBootAddBootOption routine when implement the interface.

  @param[in] HttpCallBackInfo Information for the callback, when you add new
                Boot Option for HTTP, the information will be filled.

  @retval FALSE the interface is not be implemented, it will follow the
            original logic rather than customized logic for LENOVO.
  @retval TRUE the interface is implemented. it will follow customized logic
            for LENOVO.
**/
BOOLEAN
LnvAddHttpBootOption (
    IN  HTTP_BOOT_FORM_CALLBACK_INFO    *HttpCallBackInfo
)
{
    UINT8   Index ;

    for ( Index = 0 ; Index < gHttpPrivDataCount ; Index++ )
        HttpBootAddBootOption (
            gHttpPrivData[Index] ,
            ( ( HttpCallBackInfo->HttpBootNvData.IpVersion ==
                HTTP_BOOT_IP_VERSION_6 ) ? TRUE : FALSE ) ,
            HttpCallBackInfo->HttpBootNvData.Description ,
              HttpCallBackInfo->HttpBootNvData.Uri ) ;
    return TRUE ;
}

/**
  When create new form for HTTP Boot, it will be invoked, it will record
  private data and those will be used for create boot option for HTTP.

  @param[in] HttpPrivateData Pointer to the location in which the private data
                for HTTP will be placed.
**/
VOID
LnvRecordHttpPrivData (
    IN  HTTP_BOOT_PRIVATE_DATA  *HttpPrivateData
)
{
    LEM_DEBUG (( DEBUG_VERBOSE ,
                "[LHTTPSBOOT] Add HTTP private data to array, current count is %d\n" ,
                gHttpPrivDataCount )) ;

    if ( gHttpPrivDataCount >= LNV_MAX_LAN_CTRL_FOR_HTTP_BOOT ) return ;

    gHttpPrivData[gHttpPrivDataCount] = HttpPrivateData ;
    gHttpPrivDataCount ++ ;
}
