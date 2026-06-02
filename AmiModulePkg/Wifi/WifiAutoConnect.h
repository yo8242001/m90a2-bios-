//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
    @file WifiAutoConnect.h
    AMI Wi-Fi Auto Connection Configuration.
**/
#ifndef __WIFI_AUTO_CONNECT_H__
#define __WIFI_AUTO_CONNECT_H__

#include "Wifi.h"
#include "Setup/WifiSetup.h"
#include "DxeWifiMiscLib.h"
#include "WifiCfgRwLib.h"
#include "AmiWifiManagerProtocol.h"

#if WIFI_AUTO_CNCT_MISC_LIB_SUPPORT
#include "DxeWifiAutoCnctMiscLib.h"
#endif

#define STR_WIFI_USER_SPECIFIED_FAILED_MESSAGE            L"Fail to auto-connect %a\nPress 'Y' to reset the SSID or any other key to continue."
#define STR_WIFI_USER_SPECIFIED_SCAN_TITLE                L"Scan Wi-Fi Nodes"
#define STR_WIFI_USER_SPECIFIED_SCAN_ERROR                L"Scan Error!"
#define STR_WIFI_USER_SPECIFIED_SCAN_LIST                 L"Scanned List :"
#define STR_WIFI_USER_SPECIFIED_CHOOSE_SSID               L"Press 'Up/Down' to choose a Wi-Fi Ssid or 'R' to re-scan Wi-Fi nodes\n\rOr 'Esc' to exit."
#define STR_WIFI_USER_SPECIFIED_EXIT                      L"No choice, exit now."
#define STR_WIFI_USER_SPECIFIED_PASSWORD_TITLE            L"Please Enter Wi-Fi Password"
#define STR_WIFI_USER_SPECIFIED_ENCRYPT_UNSUPPORTED       L"Unsupported encryption type."
#define STR_WIFI_USER_SPECIFIED_CONNECT                   L"Connect to %a..."
#define STR_WIFI_USER_SPECIFIED_CONNECT_FAILED            L"Connection failed."
#define STR_WIFI_USER_SPECIFIED_CONTINUE                  L"Press any key to continue."
#define STR_WIFI_USER_SPECIFIED_SCAN_FAILED               L"Scan failed."

//
// Wifi reconnect to user specified connection
// doesn't support the WPA Enterprise.
//
#define UNSUPPORTED_ENCRYPT_TYPE(EncryptType) \
    ((EncryptType) == EncryptTypeWpa2Enterprise) ||\
    ((EncryptType) == EncryptTypeWpa1Enterprise) ||\
    ((EncryptType) == EncryptTypeUnsupported)

#define SETUP_VARIABLE_GUID                                             \
    {                                                                   \
        0xEC87D643, 0xEBA4, 0x4BB5, {0xA1, 0xE5, 0x3F, 0x3E, 0x36, 0xB2, 0x0D, 0xA9} \
    }

/**
    Connect network by the high priority AP or the recent connected AP.

    @param[in] AmiWifiManager  A pointer to the AMI_WIFI_MANAGER_PROTOCOL instance.

    @retval None

**/
VOID
EFIAPI
WifiAutoConnect (
    IN  AMI_WIFI_MANAGER_PROTOCOL *AmiWifiManager
    );

/**
    Periodically check the current media state status.
    Perform the reconnect operation, if the connection is interrupted.

    @param[in]  Event The signaled event.
    @param[in]  Data  Context of the callback event.

    @retval None

**/
VOID
EFIAPI
WifiAutoConnectOnTimerTick (
    IN EFI_EVENT    Event,
    IN VOID         *Context
    );

/**
    Corresponding process according to each connection status.

    @param[in]  UserControl     User control.

    @retval VOID

**/
typedef
VOID
(EFIAPI *AMI_WAC_CONNECT_STATE_METHOD) (
    IN BOOLEAN              UserControl
    );

/**
    Connection state table for Wifi auto connection.
**/
typedef struct
{
    UINTN                         ConnectState;
    AMI_WAC_CONNECT_STATE_METHOD  ConnectStateMethod;
} AMI_WAC_CONNECT_STATE_TABLE;

#endif //__WIFI_AUTO_CONNECT_H__

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
