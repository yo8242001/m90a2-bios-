//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
    @file DxeWifiAutoCnctMiscLib.h
    Declare and define for routines.
**/

#ifndef __DXE_WIFI_AUTO_CNCT_MISC_LIB_H__
#define __DXE_WIFI_AUTO_CNCT_MISC_LIB_H__

#include <Uefi.h>
#include "AmiWifiManagerProtocol.h"

/**
    Pre-action before Wi-Fi automatic connection.

    @param None

    @retval EFI_SUCCESS     The operation succeeded.
    @retval Others          The operation failed.

**/
EFI_STATUS
EFIAPI
WifiAutoCnctPreAction (
    VOID
    );

/**
    Show Wi-Fi connection progress.

    @param[in]  MaxRetry     Max retry.
    @param[in]  RetryCount   Current retry count.
    @param[in]  TimeOut      TimeOut.
    @param[in]  TimeCount    Current time count.
    @param[in]  Status       Connection status.
                             EFI_SUCCESS    Connect to the network.
                             EFI_TIMEOUT    Connection timeout.
                             others         Connection failed or device return error.

    @retval None

**/
VOID
EFIAPI
WifiAutoCnctShowProgress (
    IN UINT8        MaxRetry,
    IN UINT8        RetryCount,
    IN UINT8        TimeOut,
    IN UINT8        TimeCount,
    IN EFI_STATUS   Status
    );

/**
    Post-action after Wi-Fi automatic connection.

    @param[in]  ConnectState     Connection state.

    @retval EFI_SUCCESS     The operation succeeded.
    @retval Others          The operation failed.

**/
EFI_STATUS
EFIAPI
WifiAutoCnctPostAction (
    IN AMI_WIFI_MANAGER_CONNECT_STATE       ConnectState
    );

/****** DO NOT WRITE BELOW THIS LINE *******/
#endif//__DXE_WIFI_AUTO_CNCT_MISC_LIB_H__

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
