//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
    @file DxeWifiAutoCnctMiscLib.c
    Miscellaneous routines for Wifi automatic connection.
**/

#include "DxeWifiAutoCnctMiscLib.h"
#include "Wifi.h"
#include <Library/UefiLib.h>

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
    )
{
    WIFI_DEBUG (DEBUG_ERROR, " Wi-Fi Automatic Connection Pre-action\n");

    return EFI_SUCCESS;
}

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
    )
{
    WIFI_DEBUG (DEBUG_ERROR, " Retry (%d / %d)\n", RetryCount, MaxRetry);
    WIFI_DEBUG (DEBUG_ERROR, " TimeOut (%d / %d)\n", TimeCount, TimeOut);
    WIFI_DEBUG (DEBUG_ERROR, " Connection Progress Status  %r\n", Status);
}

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
    )
{
    WIFI_DEBUG (DEBUG_ERROR, " Wi-Fi Automatic Connection Post-action\n");

    return EFI_SUCCESS;
}
//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
