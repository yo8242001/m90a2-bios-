//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file Wifi.h
    Private usage for Wi-Fi common define
**/

#ifndef __WIFI_H__
#define __WIFI_H__

#include <Uefi.h>
#include <Token.h>
#include <Library/DebugLib.h>
#include <Protocol/WiFi2.h>
#include <Protocol/Supplicant.h>
#include <Protocol/EapConfiguration.h>
#include <Protocol/AdapterInformation.h>

// {df88831a-5956-4572-b26d-1f3fe6e795fd} 
#define WIFI_SETUP_REFRESH_GUID \
    { \
      0xdf88831a, 0x5956, 0x4572, {0xb2, 0x6d, 0x1f, 0x3f, 0xe6, 0xe7, 0x95, 0xfd} \
    }

// {beca2d18-062a-47bd-b998-7f5befd4c523} 
#define WIFI_CFG_VARIABLE_GUID \
    { \
        0xbeca2d18, 0x062a, 0x47bd, {0xb9, 0x98, 0x7f, 0x5b, 0xef, 0xd4, 0xc5, 0x23} \
    }

#define MAX_SSID_SIZE                          33
#define AMI_HI_PRI_AP_ORDER_VARIABLE_NAME      L"AmiWifiHighPriorityApOrder"
#define AMI_HI_PRI_APXX_MAX_COUNT              5
#define AMI_HI_PRI_APXX_MAX_INDEX              (AMI_HI_PRI_APXX_MAX_COUNT - 1)
#define AMI_HI_PRI_APXX_VARIABLE_NAME          L"AmiWifiHighPriorityAp%02d"
#define AMI_HI_PRI_APXX_VARIABLE_NAME_LEN      24
#define AMI_HI_PRI_AP_VARIABLE_ATTR            EFI_VARIABLE_NON_VOLATILE|\
                                               EFI_VARIABLE_BOOTSERVICE_ACCESS|\
                                               EFI_VARIABLE_RUNTIME_ACCESS

#define ENCRYPT_TYPE_STRING_OPEN                L"Open"
#define ENCRYPT_TYPE_STRING_WEP                 L"WEP"
#define ENCRYPT_TYPE_STRING_WPA1_PERSONAL       L"WPA1-Personal"
#define ENCRYPT_TYPE_STRING_WPA1_ENTERPRISE     L"WPA1-Enterprise"
#define ENCRYPT_TYPE_STRING_WPA2_PERSONAL       L"WPA2-Personal"
#define ENCRYPT_TYPE_STRING_WPA2_ENTERPRISE     L"WPA2-Enterprise"
#define ENCRYPT_TYPE_STRING_UNKNOWN             L"Unknown"

STATIC EFI_GUID gWifiSetupRefreshGuid = WIFI_SETUP_REFRESH_GUID;

typedef enum {
    EncryptTypeNone = 0x0,
    EncryptTypeWep,
    EncryptTypeWpa1Personal,
    EncryptTypeWpa1Enterprise,
    EncryptTypeWpa2Personal,
    EncryptTypeWpa2Enterprise,
    EncryptTypeUnsupported
} AMI_WIFI_ENCRYPT_TYPE;

typedef enum {
    AkmSuite8021xOrPmksa = 1,
    AkmSuitePsk,
    AkmSuiteFt8021x,
    AkmSuiteFtPsk,
    AkmSuite8021xOrPmksaWithSha256,
    AkmSuitePskWithSha256,
    AkmSuiteTdls,
    AkmSuiteSae8021xOrPmksaWithSha256,
    AkmSuiteFtSaeWithSha256
} AMI_80211_AKM_SUITE_SELECTORS;

typedef enum {
    CipherSuiteUseGroupKey  = 0,
    CipherSuiteWep40,
    CipherSuiteTkip,
    CipherSuiteCcmp         = 4,
    CipherSuiteWep104,
    CipherSuiteBip,
} AMI_80211_CIPHER_SUITE_SELECTORS;

#if WIFI_DEBUG_MESSAGES
#define WIFI_DEBUG(ErrorLevel,...) DebugPrint(ErrorLevel,##__VA_ARGS__)
#else
#define WIFI_DEBUG(ErrorLevel,FmtStr, ...)
#endif

#define DESC_QUALITY(DescPointer) \
    (DescPointer)->NetworkQuality

#define DESC_NETWORK(DescPointer) \
    (DescPointer)->Network

#define DESC_BSS_TYPE(DescPointer) \
    DESC_NETWORK(DescPointer).BSSType

#define DESC_SSID(DescPointer) \
    DESC_NETWORK(DescPointer).SSId

#define DESC_SSID_STR(DescPointer) \
    DESC_SSID(DescPointer).SSId

#define DESC_SSID_LEN(DescPointer) \
    DESC_SSID(DescPointer).SSIdLen

#define DESC_SUITE_AKM(DescPointer) \
    DESC_NETWORK(DescPointer).AKMSuite

#define DESC_SUITE_AKM_COUNT(DescPointer) \
    DESC_SUITE_AKM(DescPointer)->AKMSuiteCount

#define DESC_SUITE_AKM_LIST(DescPointer) \
    DESC_SUITE_AKM(DescPointer)->AKMSuiteList

#define DESC_SUITE_CIPHER(DescPointer) \
    DESC_NETWORK(DescPointer).CipherSuite

#define DESC_SUITE_CIPHER_COUNT(DescPointer) \
    DESC_SUITE_CIPHER(DescPointer)->CipherSuiteCount

#define DESC_SUITE_CIPHER_LIST(DescPointer) \
    DESC_SUITE_CIPHER(DescPointer)->CipherSuiteList

#define NET_BSS_TYPE(NetPointer) \
    (NetPointer)->BSSType

#define NET_SSID(NetPointer) \
    (NetPointer)->SSId

#define NET_SSID_STR(NetPointer) \
    NET_SSID(NetPointer).SSId

#define NET_SSID_LEN(NetPointer) \
    NET_SSID(NetPointer).SSIdLen

#define NET_SUITE_AKM(NetPointer) \
    (NetPointer)->AKMSuite

#define NET_SUITE_AKM_COUNT(NetPointer) \
    NET_SUITE_AKM(NetPointer)->AKMSuiteCount

#define NET_SUITE_AKM_LIST(NetPointer) \
    NET_SUITE_AKM(NetPointer)->AKMSuiteList

#define NET_SUITE_CIPHER(NetPointer) \
    (NetPointer)->CipherSuite

#define NET_SUITE_CIPHER_COUNT(NetPointer) \
    NET_SUITE_CIPHER(NetPointer)->CipherSuiteCount

#define NET_SUITE_CIPHER_LIST(NetPointer) \
    NET_SUITE_CIPHER(NetPointer)->CipherSuiteList

#endif//__WIFI_H__

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
