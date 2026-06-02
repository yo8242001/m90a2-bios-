//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
    @file AmiWifiManagerProtocol.h
    This file defines AMI Wi-Fi Manager Protocol.
**/
#ifndef __AMI_WIFI_MANAGER_PROTOCOL_H__
#define __AMI_WIFI_MANAGER_PROTOCOL_H__

#include <Protocol/WiFi2.h>
#include <Protocol/Supplicant.h>
#include <Protocol/EapConfiguration.h>
#include <Protocol/AdapterInformation.h>

#define AMI_WIFI_MANAGER_PROTOCOL_GUID \
    { \
        0x71eb571e, 0xbeff, 0x424a, {0xb8, 0x78, 0x8d, 0xd1, 0xf9, 0xbc, 0xa9, 0x1b} \
    }

typedef struct _AMI_WIFI_MANAGER_PROTOCOL AMI_WIFI_MANAGER_PROTOCOL;

STATIC EFI_GUID gAmiWifiWifiManagerProtocolGuid = AMI_WIFI_MANAGER_PROTOCOL_GUID;

/**
    The type of data.
**/
typedef enum {
    AmiWifiManagerDataTypeWifiUserControl = 0x0,
    AmiWifiManagerDataTypeWifiConnectState,
    AmiWifiManagerDataTypeWifiProperty,
    AmiWifiManagerDataTypeWifiHiPriApOrderList,
    AmiWifiManagerDataTypeMaximum
} AMI_WIFI_MANAGER_DATA_TYPE;

/**
    The connection state.
**/
typedef enum {
    AmiWifiManagerConnectStateInit = 0x0,
    AmiWifiManagerConnectStateScanning,
    AmiWifiManagerConnectStateConnecting,
    AmiWifiManagerConnectStateSuccess,
    AmiWifiManagerConnectStateFailed,
    AmiWifiManagerConnectStateNoDevice,
    AmiWifiManagerConnectStateLost,
    AmiWifiManagerConnectStateBusy,
    AmiWifiManagerConnectStateMaximum
} AMI_WIFI_MANAGER_CONNECT_STATE;

#define WIFI_PROPERTY_SIGNATURE    SIGNATURE_32 ('W', 'F', 'C', 'P')
#define WIFI_PROPERTY_MAX_SIZE     10240

#pragma pack(1)
/**
    The common data of Wifi property.
**/
typedef struct {
    CHAR8 SSID[EFI_MAX_SSID_LEN];
    UINT8 EncryptType;              // Encrypt Type: 0:OPEN, 4:WPA2-PSK, 5:WPA2-Enterprise
} WIFI_PROPERTY_DATA_COMMON;

/**
    The EAP common data of Wifi property.
**/
typedef struct {
    CHAR8 SSID[EFI_MAX_SSID_LEN];
    UINT8 EncryptType;              // Encrypt Type: 5:WPA2-Enterprise
    UINT8 EapMethod;                // WPA2-Enterprise Method: 25:PEAP, 21:TTLS, 13:TLS
    CHAR8 Id[64];
} WIFI_PROPERTY_DATA_COMMON_EAP;

/**
    The data of Wifi property for open encryption.
**/
typedef struct {
    CHAR8 SSID[EFI_MAX_SSID_LEN];
    UINT8 EncryptType;              // Encrypt Type: 0:OPEN
} WIFI_PROPERTY_DATA_OPEN;

/**
    The data of Wifi property for WPA2-PSK.
**/
typedef struct {
    CHAR8 SSID[EFI_MAX_SSID_LEN];
    UINT8 EncryptType;              // Encrypt Type: 4:WPA2-PSK
    CHAR8 Password[64];
} WIFI_PROPERTY_DATA_WPA2_PSK;

/**
    The data of Wifi property for WPA2-Enterprise PEAP.
**/
typedef struct {
    CHAR8  SSID[EFI_MAX_SSID_LEN];
    UINT8  EncryptType;             // Encrypt Type: 5:WPA2-Enterprise
    UINT8  EapMethod;               // WPA2-Enterprise Method: 25:PEAP
    CHAR8  Id[64];
    CHAR8  IdPassword[64];
    UINT8  EapPhase2Auth;
    UINT32 FileSizeCaCert;
    UINT8  FileCaCert[0];
} WIFI_PROPERTY_DATA_WPA2_ENT_PEAP;

/**
    The data of Wifi property for WPA2-Enterprise TTLS.
**/
typedef struct {
    CHAR8  SSID[EFI_MAX_SSID_LEN];
    UINT8  EncryptType;             // Encrypt Type: 5:WPA2-Enterprise
    UINT8  EapMethod;               // WPA2-Enterprise Method: 21:TTLS
    CHAR8  Id[64];
    CHAR8  IdPassword[64];
    UINT8  EapPhase2Auth;
    UINT32 FileSizeCaCert;
    UINT8  FileCaCert[0];
} WIFI_PROPERTY_DATA_WPA2_ENT_TTLS;

/**
    The data of Wifi property for WPA2-Enterprise TLS.
**/
typedef struct {
    CHAR8  SSID[EFI_MAX_SSID_LEN];
    UINT8  EncryptType;             // Encrypt Type: 5:WPA2-Enterprise
    UINT8  EapMethod;               // WPA2-Enterprise Method: 13:TLS
    CHAR8  Id[64];
    CHAR8  PrivateKeyPassword[64];
    UINT32 FileSizeCaCert;
    UINT32 FileSizeClientCert;
    UINT32 FileSizeClientKey;
    UINT8  Files[0];                // CaCert + ClientCert + ClientKey
} WIFI_PROPERTY_DATA_WPA2_ENT_TLS;

/**
    The header of Wifi property.
**/
typedef struct {
    UINT32 Signature;
    UINT8  Request;                 // 0:R, 1:W, 2:ClearAll, 3:GetCount
    UINT8  TotalCount;              // For GetCount
    UINT8  CurrCount;
    UINT32 BufSize;
    UINT32 Checksum;
    UINT8  ErrorCode;
} WIFI_PROPERTY_HDR;

/**
    Wifi property.
**/
typedef struct {
    WIFI_PROPERTY_HDR Hdr;
    union {
        UINT8                               BufAddr[0];
        WIFI_PROPERTY_DATA_COMMON           Common;
        WIFI_PROPERTY_DATA_COMMON_EAP       CommonEap;
        WIFI_PROPERTY_DATA_OPEN             Open;
        WIFI_PROPERTY_DATA_WPA2_PSK         Wpa2Psk;
        WIFI_PROPERTY_DATA_WPA2_ENT_PEAP    Wpa2EntPeap;
        WIFI_PROPERTY_DATA_WPA2_ENT_TTLS    Wpa2EntTtls;
        WIFI_PROPERTY_DATA_WPA2_ENT_TLS     Wpa2EntTls;
    } Data;
} WIFI_PROPERTY;

/**
    Simple Wifi property.
**/
typedef union {
    WIFI_PROPERTY_DATA_COMMON       Common;
    WIFI_PROPERTY_DATA_COMMON_EAP   CommonEap;
} WIFI_PROPERTY_LITE;

/**
    The content of Wifi high priority AP order, which includes the AP number
    and simple Wifi property.
**/
typedef struct {
    UINT8 Num;
    WIFI_PROPERTY_LITE Data;
} AMI_HI_PRI_AP_ORDER_CONTENT;

/**
    The Wifi high priority AP order.
**/
typedef struct
{
    UINT8                       Enable;
    UINT8                       Count;
    AMI_HI_PRI_AP_ORDER_CONTENT Order[0];
} AMI_HI_PRI_AP_ORDER;

#pragma pack()

/**
    Gets Wifi configuration data.

    @param[in]  This                 A pointer to the AMI_WIFI_MANAGER_PROTOCOL instance.
    @param[in]  DataType             Configuration data type.
    @param[in]  Data                 A pointer to the buffer of data that will be returned.
    @param[in]  DataSize             On input, indicates the size, in bytes, of the data
                                     buffer specified by Data. On output, indicates the amount
                                     of data actually returned.

    @retval EFI_SUCCESS             The configuration data is got successfully.
    @retval EFI_INVALID_PARAMETER   One or more of the following conditions is TRUE:
                                    This is NULL.
                                    DataSize is NULL.
                                    Data is NULL if *DataSize is not zero.
    @retval EFI_BUFFER_TOO_SMALL    The buffer is too small to hold the data.

**/
typedef
EFI_STATUS
(EFIAPI *AMI_WIFI_MANAGER_GET_CONFIG_DATA) (
    IN     AMI_WIFI_MANAGER_PROTOCOL       *This,
    IN     AMI_WIFI_MANAGER_DATA_TYPE      DataType,
    IN OUT VOID                            *Data,
    IN OUT UINTN                           *DataSize
);

/**
    Sets Wifi configuration data.

    @param[in]  This                 A pointer to the AMI_WIFI_MANAGER_PROTOCOL instance.
    @param[in]  DataType             Configuration data type.
    @param[in]  Data                 A pointer to the buffer of data that will be set.
    @param[in]  DataSize             Indicates the size, in bytes, of the data buffer specified by Data.

    @retval EFI_SUCCESS             The configuration data is set successfully.
    @retval EFI_INVALID_PARAMETER   One or more of the following conditions is TRUE:
                                    This is NULL.
                                    Data is NULL.
    @retval EFI_BAD_BUFFER_SIZE     The DataSize does not match the size of the type indicated by DataType.

**/
typedef
EFI_STATUS
(EFIAPI *AMI_WIFI_MANAGER_SET_CONFIG_DATA) (
    IN AMI_WIFI_MANAGER_PROTOCOL       *This,
    IN AMI_WIFI_MANAGER_DATA_TYPE      DataType,
    IN VOID                            *Data,
    IN UINTN                           DataSize
);

/**
    The AMI Wi-Fi Manager Protocol provides the mechanism
    to set and get various types of configurations for 
    the Wi-Fi connection.
**/
struct _AMI_WIFI_MANAGER_PROTOCOL {
    AMI_WIFI_MANAGER_GET_CONFIG_DATA            GetConfigData;
    AMI_WIFI_MANAGER_SET_CONFIG_DATA            SetConfigData;
    EFI_WIRELESS_MAC_CONNECTION_II_PROTOCOL     *EfiWifi2Protocol;
    EFI_SUPPLICANT_PROTOCOL                     *EfiSupplicantProtocol;
    EFI_EAP_CONFIGURATION_PROTOCOL              *EfiEapConfigProtocol;
    EFI_ADAPTER_INFORMATION_PROTOCOL            *EfiAdapterInfoProtocol;
};

#endif //__AMI_WIFI_MANAGER_PROTOCOL_H__

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
