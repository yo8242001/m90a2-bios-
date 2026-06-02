//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
    @file WifiSetup.h
    AMI Wi-Fi Setup Configuration.
**/

#ifndef __WIFI_SETUP_H__
#define __WIFI_SETUP_H__

#define WIFI_SETUP_VARIABLE_NAME                       L"WifiSetup"
#define WIFI_SETUP_ADD_NETWORK_VARIABLE_NAME           L"WifiSetupAddNetwork"
#define WIFI_SETUP_MANAGE_NETWORK_VARIABLE_NAME        L"WifiSetupManageNetwork"
#define WIFI_SETUP_RECENT_CONNECT_INFO_VARIABLE_NAME   L"WifiSetupRecentConnectInfo"

#define MAX_VALID_NODES_COUNT       20
#define MAX_DISPLAY_SSID_LEN        20
#define MAX_DISPLAY_SSID_SIZE       21
#define MAX_USER_PASSWORD_LENGTH    63
#define MAX_USER_PASSWORD_SIZE      64
#define MAX_MESSAGE_SIZE            512

// Define Connect State
#define WIFI_CONNECT_STATE_INIT        0
#define WIFI_CONNECT_STATE_SCANNING    1
#define WIFI_CONNECT_STATE_CONNECTING  2
#define WIFI_CONNECT_STATE_SUCCESS     3
#define WIFI_CONNECT_STATE_FAILED      4
#define WIFI_CONNECT_STATE_NO_DEVICE   5
#define WIFI_CONNECT_STATE_LOST        6
#define WIFI_CONNECT_STATE_BUSY        7

//Reference Wifi.h AMI_WIFI_ENCRYPT_TYPE
#define WIFI_ENCRYPT_TYPE_OPEN         0
#define WIFI_ENCRYPT_TYPE_WPA2_PSK     4
#define WIFI_ENCRYPT_TYPE_WPA2_ENT     5

//Reference EapConfiguration.h EFI_EAP_TYPE
#define WIFI_EAP_METHOD_TLS            13
#define WIFI_EAP_METHOD_TTLS           21
#define WIFI_EAP_METHOD_PEAP           25
#define WIFI_EAP_METHOD_MSCHAPV2       26
#define WIFI_EAP_METHOD_GTC            6

#pragma pack(1)

/**
    Wifi Setup variable configuration.
**/
typedef struct {
    BOOLEAN                 ValidList[MAX_VALID_NODES_COUNT];
    BOOLEAN                 SupportList[MAX_VALID_NODES_COUNT];
    BOOLEAN                 EapSupport;
    BOOLEAN                 HiPriApSupport;
    UINT8                   AutoConnectSupport;
    UINT8                   MaxRetry;
    UINT8                   ConnectTimeout;
    UINT8                   ConnectState;        // This is current connection state.
    UINT8                   EapMethod;
    UINT8                   EapPhase2Auth;
} WIFI_SETUP_CONFIGURATION;

/**
    Wifi Setup Add Network configuration.
**/
typedef struct {
    UINT16                  Ssid[33];           // Need to be aligned on a 16-bit boundary.
    UINT8                   EncryptType;
    UINT8                   EapMethod;
    UINT8                   EapPhase2Auth;
} WIFI_SETUP_ADD_NETWORK;

/**
    Wifi Setup Manage Network.
**/
typedef struct {
    UINT8 IsListEmpty;
    UINT8 ApDeletion;
    UINT8 ApOption[5];
    UINT8 IsHideOption[5];
} WIFI_SETUP_MANAGE_NETWORK;

#pragma pack()

/****** DO NOT WRITE BELOW THIS LINE *******/
#endif //__WIFI_SETUP_H__

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
