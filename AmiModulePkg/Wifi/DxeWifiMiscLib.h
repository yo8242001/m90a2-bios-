//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
    @file DxeWifiMiscLib.h
    Declare and define for routines.
**/

#ifndef __DXE_WIFI_MISC_LIB_H__
#define __DXE_WIFI_MISC_LIB_H__

#include "Wifi.h"
#include "Setup/WifiSetup.h"
#include "AmiWifiManagerProtocol.h"

#define SIZE_PADDING(size, unit)   (((size) + (unit) - 1) & (~((unit) - 1)))

/**
    Wifi Supported authentication types.
**/
typedef struct {
    EFI_80211_AKM_SUITE_SELECTOR    *AKMSuites;
    EFI_80211_CIPHER_SUITE_SELECTOR *SwCipherSuites;
    EFI_80211_CIPHER_SUITE_SELECTOR *HwCipherSuites;
    EFI_EAP_TYPE                    *EfiEapMethodList;
    UINTN                           EfiEapMethodCount;
} WIFI_SUPPORTED_AUTH_TYPES;

/**
    Wifi definitions that is used to record description.
**/
typedef struct {
    EFI_80211_NETWORK_DESCRIPTION *Desc;
    AMI_WIFI_ENCRYPT_TYPE         EncryptType;
} WIFI_SCANNED_INFO;

/**
    Get the description data after scanning.

    @param[in,out]  ScanList       The valid scanned data.
    @param[in]      Desc           The scanned description data.
    @param[in]      DescCount      Number of scanned description data.

    @retval ValidDescCount Number of valid description data.

**/
UINTN
EFIAPI
WifiStoreScanDescData (
    IN OUT WIFI_SCANNED_INFO              ScanList[],
    IN     EFI_80211_NETWORK_DESCRIPTION  *Desc,
    IN     UINT8                          DescCount
    );

/**
    Get the supported AKM suites and Cipher suites through EFI_SUPPLICANT_PROTOCOL
    and get the supported EAP method list through EFI_EAP_CONFIGURATION_PROTOCOL.

    @param[out]  SupportedAuthTypes      Wifi Supported authentication types.
    @param[in]   EfiSupplicantProtocol   Pointer to the EFI_SUPPLICANT_PROTOCOL instance.
    @param[in]   EfiEapConfigProtocol    Pointer to the EFI_EAP_CONFIGURATION_PROTOCOL instance.

    @retval EFI_SUCCESS         Complete.
    @retval Other               Fail to get supported list.

**/
EFI_STATUS
EFIAPI
WifiGetSupportedAuthTypes (
       OUT WIFI_SUPPORTED_AUTH_TYPES            *SupportedAuthTypes,
    IN     EFI_SUPPLICANT_PROTOCOL              *EfiSupplicantProtocol,
    IN     EFI_EAP_CONFIGURATION_PROTOCOL       *EfiEapConfigProtocol
    );

/**
    Check if the AKM suite list and the Cipher suite list are supported,
    and find the type of encryption.

    @param[in,out]  ScanInfo             Description data.
    @param[in]      SupportedAuthTypes   Wifi Supported authentication types.

    @retval EFI_SUCCESS                  The operation has completed successfully.
    @retval Others                       The operation failed.

**/
EFI_STATUS
EFIAPI
WifiCheckEncryptType (
    IN OUT WIFI_SCANNED_INFO            *ScanInfo,
    IN     WIFI_SUPPORTED_AUTH_TYPES    *SupportedAuthTypes
    );

/**
    Sort scan list by signal strength.

    @param[in,out]  ScanResult  Indicates the scan result.

    @retval None

**/
VOID
EFIAPI
WifiSortSsidScanList (
    IN OUT EFI_80211_GET_NETWORKS_RESULT *ScanResult
    );

/**
    Dump data for debug.

    @param[in]  ErrorLevel  The error level for dump.
    @param[in]  InputData   Input data to be dumped.
    @param[in]  DataSize    Size of the InputData.

    @retval None

**/
VOID
EFIAPI
WifiDataDump (
    IN       UINTN    ErrorLevel,
    IN CONST VOID     *InputData,
    IN       UINT64   DataSize
    );

/**
    Clean up all allocated data of EFI_80211_GET_NETWORKS_TOKEN.

    @param[in]  Token Pointer to the token for scanning wireless network.

    @retval None

**/
VOID
EFIAPI
WifiFreeGetNetworksToken (
    IN EFI_80211_GET_NETWORKS_TOKEN *Token
    );

/**
    Clean up all allocated data of EFI_80211_CONNECT_NETWORK_TOKEN.

    @param[in]  Token Pointer to the token for connecting wireless network.

    @retval None

**/
VOID
EFIAPI
WifiFreeConnectNetworkToken (
    IN EFI_80211_CONNECT_NETWORK_TOKEN  *Token
    );

/**
    Allocates a buffer of AMI_HI_PRI_AP_ORDER according to
    the number of the high priority APs.

    @param[in] Count    The high priority APs count.

    @retval A pointer to the allocated buffer of AMI_HI_PRI_AP_ORDER
            or NULL if allocation fails.

**/
AMI_HI_PRI_AP_ORDER *
EFIAPI
WifiHiPriApOrderCreate (
    IN     UINT8 Count
    );

/**
    Gets the total memory size of the high priority AP order.

    @param[in] HiPriApOrder    Pointer to the high priority AP order.

    @retval MemSize The total memory size of the high priority AP order.

**/
UINTN
EFIAPI
WifiHiPriApOrderTotalMemSize (
    IN AMI_HI_PRI_AP_ORDER *HiPriApOrder
    );

#if (WIFI_NETWORK_STACK_CHECK == 1)
/**
    To check if AmiNetworkStack is enable.

    @param  None

    @retval EFI_SUCCESS     AmiNetworkStack is enabled.
    @retval EFI_NOT_FOUND   Cannot find the checking flag.
    @retval EFI_NOT_READY   Found the checking flag and is disabled.

**/
EFI_STATUS
EFIAPI
AmiNetworkStackCheck (
    VOID
    );
#endif

/**
    Configure according to the specific EAP method.

    @param[in] EfiEapConfigProtocol    Pointer to the EFI_EAP_CONFIGURATION_PROTOCOL instance.
    @param[in] Property                Wifi property information.

    @retval EFI_SUCCESS     Successful configuration.
    @retval other           Configuration failed.

**/
typedef
EFI_STATUS
(EFIAPI *AMI_WIFI_SET_EAP_METHOD) (
    IN EFI_EAP_CONFIGURATION_PROTOCOL   *EfiEapConfigProtocol,
    IN WIFI_PROPERTY                    *Property
    );

/**
    Configure according to the EAP-TLS method for Wifi connection.

    @param[in] EfiEapConfigProtocol    Pointer to the EFI_EAP_CONFIGURATION_PROTOCOL instance.
    @param[in] Property                Wifi property information.

    @retval EFI_SUCCESS     Successful configuration.
    @retval other           Configuration failed.

**/
EFI_STATUS
EFIAPI
WifiSetEapTlsMethod (
    IN EFI_EAP_CONFIGURATION_PROTOCOL   *EfiEapConfigProtocol,
    IN WIFI_PROPERTY                    *Property
    );

/**
    Configure according to the EAP-TTLS or EAP-PEAP method for Wifi connection.

    @param[in] EfiEapConfigProtocol    Pointer to the EFI_EAP_CONFIGURATION_PROTOCOL instance.
    @param[in] Property                Wifi property information.

    @retval EFI_SUCCESS     Successful configuration.
    @retval other           Configuration failed.

**/
EFI_STATUS
EFIAPI
WifiSetEapTtlsPeapMethod (
    IN EFI_EAP_CONFIGURATION_PROTOCOL   *EfiEapConfigProtocol,
    IN WIFI_PROPERTY                    *Property
    );

/**
    Wifi EAP method configuration table.
**/
typedef struct
{
    UINT8                    EapMethod;
    AMI_WIFI_SET_EAP_METHOD  SetEapMethod;
} AMI_WIFI_EAP_CONFIG_TABLE;

/**
    Gets the configuration data from the Wifi manager depend on data type.

    @param[in] AmiWifiManager    Pointer to the AMI_WIFI_MANAGER_PROTOCOL instance.
    @param[in] Type              Wifi manager data type.

    @retval EFI_SUCCESS     The configuration data is got successfully.
    @retval other           Failed to get configuration data.

**/
VOID *
EFIAPI
GetConfigDataFromWifiManager (
    IN AMI_WIFI_MANAGER_PROTOCOL *AmiWifiManager,
    IN AMI_WIFI_MANAGER_DATA_TYPE Type
    );

/**
    Create a new one SSID string with NULL terminator.

    @param[in]      SsidString        SSID string without NULL terminator.
    @param[in]      SsidLen           SSID string length.
    @param[in,out]  NewSsidString     New SSID string with NULL terminator.

    @retval None

**/
VOID
EFIAPI
AddSsidNullTerminator (
    IN      CHAR8 *SsidString,
    IN      UINTN SsidLen,
    IN OUT  CHAR8 *NewSsidString
    );

/****** DO NOT WRITE BELOW THIS LINE *******/
#endif//__DXE_WIFI_MISC_LIB_H__

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
