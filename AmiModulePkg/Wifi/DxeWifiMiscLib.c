//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
    @file DxeWifiMiscLib.c
    Miscellaneous routines for Wifi module.
**/

#include "DxeWifiMiscLib.h"

#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#if (WIFI_NETWORK_STACK_CHECK == 1)
#include <NetworkStackSetup.h>
#endif

/**
    To check if AmiNetworkStack is enable.

    @param  None

    @retval EFI_SUCCESS     AmiNetworkStack is enabled.
    @retval EFI_NOT_FOUND   Cannot find the checking flag.
    @retval EFI_NOT_READY   Found the checking flag and is disabled.

**/
#if (WIFI_NETWORK_STACK_CHECK == 1)
EFI_STATUS
EFIAPI
AmiNetworkStackCheck (
    VOID
    )
{
    EFI_STATUS       Status;
    UINTN            Size;
    NETWORK_STACK    NetworkStackData;
    Size = sizeof (NETWORK_STACK);

    Status = gRT->GetVariable (
        L"NetworkStackVar",
        &gEfiNetworkStackSetupGuid,
        NULL,
        &Size,
        &NetworkStackData
        );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Get NetworkStackVar %r\n", __FUNCTION__, Status);
        return EFI_NOT_FOUND;
    }

    if (NetworkStackData.Enable) {
        return EFI_SUCCESS;
    }

    return EFI_NOT_READY;
}
#endif

/**
    Show network description data for debug.

    @param[in]  ScannedInfo  Scanned data.
    @param[in]  Count        Number of Description data.

    @retval None

**/
STATIC
VOID
ShowScannedDescription (
    IN     WIFI_SCANNED_INFO  ScanList[],
    IN     UINTN              ScanListCount
    )
{
    UINTN  Index;
    UINTN  IndexSuite;

    WIFI_DEBUG (DEBUG_INFO, "Setup Get Token >> \n");

    for (Index = 0; Index < ScanListCount; Index++) {
        CHAR8  SsidString[MAX_SSID_SIZE];
        UINT16 CipherSuiteCount = DESC_SUITE_CIPHER_COUNT (ScanList[Index].Desc);
        UINT16 AkmSuiteCount    = DESC_SUITE_AKM_COUNT (ScanList[Index].Desc);

        ZeroMem (SsidString, MAX_SSID_SIZE);
        CopyMem (SsidString, DESC_SSID_STR (ScanList[Index].Desc), DESC_SSID_LEN (ScanList[Index].Desc));

        WIFI_DEBUG (DEBUG_INFO, "Num:%d\n", Index);
        WIFI_DEBUG (DEBUG_INFO, "* Ssid          = %a\n", SsidString);
        WIFI_DEBUG (DEBUG_INFO, "* BSS Type      = %d\n", DESC_BSS_TYPE (ScanList[Index].Desc));
        WIFI_DEBUG (DEBUG_INFO, "* Quality       = %d\n", DESC_QUALITY (ScanList[Index].Desc));
        WIFI_DEBUG (DEBUG_INFO, "* CipherCount   = %d\n", DESC_SUITE_CIPHER_COUNT (ScanList[Index].Desc));
        WIFI_DEBUG (DEBUG_INFO, "* AkmCount      = %d\n", DESC_SUITE_AKM_COUNT (ScanList[Index].Desc));

        if (CipherSuiteCount != 0) {
            WIFI_DEBUG (DEBUG_INFO, "* Cipher        = ");
            for (IndexSuite = 0; IndexSuite < CipherSuiteCount; IndexSuite++) {
                WIFI_DEBUG (DEBUG_INFO, "%x ", DESC_SUITE_CIPHER_LIST (ScanList[Index].Desc)[IndexSuite]);
            }
            WIFI_DEBUG (DEBUG_INFO, "\n");
        }

        if (AkmSuiteCount != 0) {
            WIFI_DEBUG (DEBUG_INFO, "* AKM           = ");
            for (IndexSuite = 0; IndexSuite < AkmSuiteCount; IndexSuite++) {
                WIFI_DEBUG (DEBUG_INFO, "%x ", DESC_SUITE_AKM_LIST (ScanList[Index].Desc)[IndexSuite]);
            }
            WIFI_DEBUG (DEBUG_INFO, "\n");
        }
    } // End of for

    WIFI_DEBUG (DEBUG_INFO, "Setup Get Token << \n\n");
}

/**
    This function finds the Ssid name in a scanned data.

    @param[in]      ScanInfo[]     The scanned information.
    @param[in]      ScanInfoCount  The count of scanned information.
    @param[in]      QueryDesc      The queried description data.
    @param[out]     ScanInfoIndex  Index of the scanned information.

    @retval TRUE  Ssid found in the scanned data.
    @retval FALSE Ssid not found in the scanned data.

**/
STATIC
BOOLEAN
FindSsidFromScannedList (
    IN     WIFI_SCANNED_INFO                ScanList[],
    IN     UINTN                            ScanListCount,
    IN     EFI_80211_NETWORK_DESCRIPTION    *QueryDesc,
       OUT UINTN                            *ScanListIdx
    )
{
    UINTN Index;
    UINTN SsidLen;
    UINTN QuerySsidLen;
    UINT8 *Ssid      = NULL;
    UINT8 *QuerySsid = NULL;

    if (ScanList == NULL || QueryDesc == NULL || ScanListIdx == NULL) {
        return FALSE;
    }

    QuerySsidLen = DESC_SSID_LEN (QueryDesc);
    QuerySsid    = DESC_SSID_STR (QueryDesc);

    for (Index = 0; Index < ScanListCount; Index++) {
        Ssid    = DESC_SSID_STR (ScanList[Index].Desc);
        SsidLen = DESC_SSID_LEN (ScanList[Index].Desc);

        if ((QuerySsidLen == SsidLen) && (CompareMem (Ssid, QuerySsid, SsidLen) == 0)) { // same Ssid
            *ScanListIdx = Index; // return the index of Ssid
            return TRUE;
        }
    }

    return FALSE;
}

/**
    Get the description data after scanning.

    @param[in,out]  ScanList[]     The valid scanned data.
    @param[in]      Desc           The scanned description data.
    @param[in]      DescCount      Number of scanned description data.

    @retval ScanListCount   Number of valid description data.

**/
UINTN
EFIAPI
WifiStoreScanDescData (
    IN OUT WIFI_SCANNED_INFO              ScanList[],
    IN     EFI_80211_NETWORK_DESCRIPTION  *Desc,
    IN     UINT8                          DescCount
    )
{
    UINTN                         Index           = 0;
    UINTN                         ScanListIdx     = 0;
    UINTN                         ScanListCount   = 0;
    EFI_80211_NETWORK_DESCRIPTION *DescCurr       = NULL;

    if (ScanList == NULL || DescCount == 0) {
        return ScanListCount;
    }

    for (Index = 0, DescCurr = Desc; Index < DescCount; Index++, DescCurr++) {
        if (
             (ScanListCount >= MAX_VALID_NODES_COUNT) ||
             (DESC_SSID_LEN (DescCurr) == 0) // Skip null-string ssid name
           ) {
            continue;
        }

        ScanListIdx = 0;
        if (FindSsidFromScannedList (ScanList, ScanListCount, DescCurr, &ScanListIdx)) {
            // There are two nodes have the same SSID, keep higher quality one.
            if (DESC_QUALITY (ScanList[ScanListIdx].Desc) < DESC_QUALITY (DescCurr)) {
                // Retrieve the Desc of output valid index.
                ZeroMem (&ScanList[ScanListIdx], sizeof (WIFI_SCANNED_INFO));
                ScanList[ScanListIdx].Desc = DescCurr;
            }
        } else {
            ScanList[ScanListCount].Desc = DescCurr;
            ScanListCount++;
        }
    } // end of for

    ShowScannedDescription (ScanList, ScanListCount);
    WIFI_DEBUG (DEBUG_INFO, "[%a] ScanListCount = %d\n", __FUNCTION__, ScanListCount);
    return ScanListCount;
}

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
    )
{
    EFI_STATUS                      Status;
    UINTN                           DataSize          = 0;
    EFI_80211_AKM_SUITE_SELECTOR    *AKMSuites        = NULL;
    EFI_80211_CIPHER_SUITE_SELECTOR *SwCipherSuites   = NULL;
    EFI_80211_CIPHER_SUITE_SELECTOR *HwCipherSuites   = NULL;
    EFI_EAP_TYPE                    *EfiEapMethodList = NULL;

    if (SupportedAuthTypes == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    if (EfiSupplicantProtocol == NULL) {
        return EFI_DEVICE_ERROR;
    }

    SupportedAuthTypes->AKMSuites = NULL;
    Status = EfiSupplicantProtocol->GetData (
                EfiSupplicantProtocol,
                EfiSupplicant80211SupportedAKMSuites,
                NULL,
                &DataSize
                );
    if (Status == EFI_BUFFER_TOO_SMALL) {
        AKMSuites = (EFI_80211_AKM_SUITE_SELECTOR *)AllocateZeroPool (DataSize);
        if (AKMSuites == NULL) {
            WIFI_DEBUG (DEBUG_ERROR, "[%a] AllocatePool Fail\n", __FUNCTION__);
            return EFI_OUT_OF_RESOURCES;
        }

        Status = EfiSupplicantProtocol->GetData (
                    EfiSupplicantProtocol,
                    EfiSupplicant80211SupportedAKMSuites,
                    (UINT8 *)AKMSuites,
                    &DataSize
                    );
        if (EFI_ERROR (Status)) {
            if (AKMSuites != NULL) {
                FreePool (AKMSuites);
            }
        } else {
            SupportedAuthTypes->AKMSuites = AKMSuites;
        }
    }

    DataSize = 0;
    SupportedAuthTypes->SwCipherSuites = NULL;
    Status = EfiSupplicantProtocol->GetData (
                EfiSupplicantProtocol,
                EfiSupplicant80211SupportedSoftwareCipherSuites,
                NULL,
                &DataSize
                );
    if (Status == EFI_BUFFER_TOO_SMALL) {
        SwCipherSuites = (EFI_80211_CIPHER_SUITE_SELECTOR *)AllocateZeroPool (DataSize);
        if (SwCipherSuites == NULL) {
            WIFI_DEBUG (DEBUG_ERROR, "[%a] AllocatePool Fail\n", __FUNCTION__);
            return EFI_OUT_OF_RESOURCES;
        }

        Status = EfiSupplicantProtocol->GetData (
                    EfiSupplicantProtocol,
                    EfiSupplicant80211SupportedSoftwareCipherSuites,
                    (UINT8 *)SwCipherSuites,
                    &DataSize
                    );
        if (EFI_ERROR (Status)) {
            if (SwCipherSuites != NULL) {
                FreePool (SwCipherSuites);
            }
        } else {
            SupportedAuthTypes->SwCipherSuites = SwCipherSuites;
        }
    }

    DataSize = 0;
    SupportedAuthTypes->HwCipherSuites = NULL;
    Status = EfiSupplicantProtocol->GetData (
                EfiSupplicantProtocol,
                EfiSupplicant80211SupportedHardwareCipherSuites,
                NULL,
                &DataSize
                );
    if (Status == EFI_BUFFER_TOO_SMALL) {
        HwCipherSuites = (EFI_80211_CIPHER_SUITE_SELECTOR *)AllocateZeroPool (DataSize);
        if (HwCipherSuites == NULL) {
            WIFI_DEBUG (DEBUG_ERROR, "[%a] AllocatePool Fail\n", __FUNCTION__);
            return EFI_OUT_OF_RESOURCES;
        }

        Status = EfiSupplicantProtocol->GetData (
                    EfiSupplicantProtocol,
                    EfiSupplicant80211SupportedHardwareCipherSuites,
                    (UINT8 *)HwCipherSuites,
                    &DataSize
                    );
        if (EFI_ERROR (Status)) {
            if (HwCipherSuites != NULL) {
                FreePool (HwCipherSuites);
            }
        } else {
            SupportedAuthTypes->HwCipherSuites = HwCipherSuites;
        }
    }

    // Get supported EAP method.
    if (EfiEapConfigProtocol == NULL) {
        return Status;
    }
    DataSize = 0;
    SupportedAuthTypes->EfiEapMethodList = NULL;
    SupportedAuthTypes->EfiEapMethodCount = 0;

    Status = EfiEapConfigProtocol->GetData (
                EfiEapConfigProtocol,
                EFI_EAP_TYPE_ATTRIBUTE,
                EfiEapConfigEapSupportedAuthMethod,
                (VOID *) EfiEapMethodList,
                &DataSize
                );
    if (Status == EFI_BUFFER_TOO_SMALL) {
        EfiEapMethodList = (EFI_EAP_TYPE *)AllocateZeroPool (DataSize);
        if (EfiEapMethodList == NULL) {
            WIFI_DEBUG (DEBUG_ERROR, "[%a] AllocatePool Fail\n", __FUNCTION__);
            return EFI_OUT_OF_RESOURCES;
        }

        Status = EfiEapConfigProtocol->GetData (
                    EfiEapConfigProtocol,
                    EFI_EAP_TYPE_ATTRIBUTE,
                    EfiEapConfigEapSupportedAuthMethod,
                    (VOID *)EfiEapMethodList,
                    &DataSize
                    );
        if (EFI_ERROR (Status)) {
            if (EfiEapMethodList != NULL) {
                FreePool (EfiEapMethodList);
            }
        } else {
            SupportedAuthTypes->EfiEapMethodCount = DataSize / sizeof (EFI_EAP_TYPE);
            SupportedAuthTypes->EfiEapMethodList = EfiEapMethodList;
        }
    }

    return Status;
}

/**
    To compare if the AKM suite or the Cipher suite is in the supported suite list.

    @param[in]  SuiteCount     Indicates the number of suite selectors that are
                               contained in the supported suite list.
    @param[in]  SupportedSuite A array of the supported suites.
    @param[in]  Suite          A array of the suites to be compared.

    @retval EFI_SUCCESS     This suite is supported.
    @retval EFI_UNSUPPORTED This suite is unsupported.

**/
STATIC
EFI_STATUS
WifiCompareAuthentication (
    IN UINT16 SuiteCount,
    IN UINT32 *SupportedSuite,
    IN UINT32 *Suite
    )
{
    UINT16 SupportedIndex;

    if (SupportedSuite == NULL || Suite == NULL) {
        return EFI_UNSUPPORTED;
    }

    for (SupportedIndex = 0; SupportedIndex < SuiteCount; SupportedIndex++) {
        if (SupportedSuite[SupportedIndex] == *Suite) {
            return EFI_SUCCESS;
        }
    }
    return EFI_UNSUPPORTED;
}

/**
    To get the type of encryption from the AKM suites and the Cipher suites.

    @param[in]  AkmSuite    A array of AKM suites.
    @param[in]  CipherSuite A array of Cipher suites.

    @retval A type of encryption.

**/
STATIC
AMI_WIFI_ENCRYPT_TYPE
WifiGetEncryptType (
    IN EFI_80211_SUITE_SELECTOR *AkmSuite,
    IN EFI_80211_SUITE_SELECTOR *CipherSuite
    )
{
    UINT8 WpaOui[3]  = {0x00, 0x50, 0xf2};
    UINT8 Wpa2Oui[3] = {0x00, 0x0f, 0xac};
    if (AkmSuite == NULL) {
        if (
             CipherSuite == NULL ||
             CipherSuite->SuiteType == CipherSuiteUseGroupKey
           ) {
            return EncryptTypeNone;
        } else {
            return EncryptTypeUnsupported;
        }
    }

    // WPA1
    if (CompareMem (CipherSuite->Oui, WpaOui, sizeof (CipherSuite->Oui)) == 0) {
        if (CompareMem (AkmSuite->Oui, WpaOui, sizeof (AkmSuite->Oui)) == 0) {
            if (
                 AkmSuite->SuiteType == AkmSuite8021xOrPmksa ||
                 AkmSuite->SuiteType == AkmSuite8021xOrPmksaWithSha256
               ) {
                return EncryptTypeWpa1Enterprise;
            } else if (
                 AkmSuite->SuiteType == AkmSuitePsk ||
                 AkmSuite->SuiteType == AkmSuitePskWithSha256
               ) {
                return EncryptTypeWpa1Personal;
            } else {
                return EncryptTypeUnsupported;
            }
        } else {
            return EncryptTypeUnsupported;
        }
    }

    // WPA2
    if (CompareMem (CipherSuite->Oui, Wpa2Oui, sizeof (CipherSuite->Oui)) == 0) {
        if (CompareMem (AkmSuite->Oui, Wpa2Oui, sizeof (AkmSuite->Oui)) == 0) {
            if (
                 AkmSuite->SuiteType == AkmSuite8021xOrPmksa ||
                 AkmSuite->SuiteType == AkmSuite8021xOrPmksaWithSha256
               ) {
                return EncryptTypeWpa2Enterprise;
            } else if (
                 AkmSuite->SuiteType == AkmSuitePsk ||
                 AkmSuite->SuiteType == AkmSuitePskWithSha256
               ) {
                return EncryptTypeWpa2Personal;
            } else {
                return EncryptTypeUnsupported;
            }
        } else {
            return EncryptTypeUnsupported;
        }
    }

    return EncryptTypeUnsupported;
}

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

    )
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    EFI_80211_AKM_SUITE_SELECTOR        *AkmSuite;
    EFI_80211_CIPHER_SUITE_SELECTOR     *CipherSuite;
    EFI_80211_AKM_SUITE_SELECTOR        *SupportedAkmSuite;
    EFI_80211_CIPHER_SUITE_SELECTOR     *SupportedSwCipherSuite;
    EFI_80211_CIPHER_SUITE_SELECTOR     *SupportedHwCipherSuite;
    UINT16 AkmIndex;
    UINT16 CipherIndex;

    if (ScanInfo == NULL || SupportedAuthTypes == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    AkmSuite                = DESC_SUITE_AKM (ScanInfo->Desc);
    CipherSuite             = DESC_SUITE_CIPHER (ScanInfo->Desc);
    SupportedAkmSuite       = SupportedAuthTypes->AKMSuites;
    SupportedSwCipherSuite  = SupportedAuthTypes->SwCipherSuites;
    SupportedHwCipherSuite  = SupportedAuthTypes->HwCipherSuites;

    if (AkmSuite->AKMSuiteCount + CipherSuite->CipherSuiteCount == 0) {
        ScanInfo->EncryptType = EncryptTypeNone;
        return EFI_SUCCESS;
    }
    if (SupportedAkmSuite == NULL) {
        ScanInfo->EncryptType = WifiGetEncryptType (
            AkmSuite->AKMSuiteList,
            CipherSuite->CipherSuiteList
            );
        return EFI_INVALID_PARAMETER;
    }
    for (AkmIndex = 0; AkmIndex < AkmSuite->AKMSuiteCount; AkmIndex++) {

        Status = WifiCompareAuthentication (
            SupportedAkmSuite->AKMSuiteCount,
            (UINT32*)SupportedAkmSuite->AKMSuiteList,
            (UINT32*)&AkmSuite->AKMSuiteList[AkmIndex]
            );
        if (!EFI_ERROR (Status)) {
            break;
        }
    }
    if (EFI_ERROR (Status)) {
        ScanInfo->EncryptType = WifiGetEncryptType (
            AkmSuite->AKMSuiteList,
            CipherSuite->CipherSuiteList
            );
        return Status;
    }

    for (CipherIndex = 0; CipherIndex < CipherSuite->CipherSuiteCount; CipherIndex++) {
        Status = EFI_UNSUPPORTED;
        if (SupportedSwCipherSuite != NULL) {
            Status = WifiCompareAuthentication (
                SupportedSwCipherSuite->CipherSuiteCount,
                (UINT32*)SupportedSwCipherSuite->CipherSuiteList,
                (UINT32*)&CipherSuite->CipherSuiteList[CipherIndex]
                );
            if (!EFI_ERROR (Status)) {
                break;
            }
        }

        if (SupportedHwCipherSuite != NULL) {
            Status = WifiCompareAuthentication (
                SupportedHwCipherSuite->CipherSuiteCount,
                (UINT32*)SupportedHwCipherSuite->CipherSuiteList,
                (UINT32*)&CipherSuite->CipherSuiteList[CipherIndex]
                );
            if (!EFI_ERROR (Status)) {
                break;
            }
        }
    }
    if (EFI_ERROR (Status)) {
        ScanInfo->EncryptType = WifiGetEncryptType (
            AkmSuite->AKMSuiteList,
            CipherSuite->CipherSuiteList
            );
        return Status;
    }
    ScanInfo->EncryptType = WifiGetEncryptType (
        &AkmSuite->AKMSuiteList[AkmIndex],
        &CipherSuite->CipherSuiteList[CipherIndex]
        );
    return Status;
}

/**
    Sort scan list by signal strength.

    @param[in,out]  ScanResult  Indicates the scan result.

    @retval None

**/
VOID
EFIAPI
WifiSortSsidScanList (
    IN OUT EFI_80211_GET_NETWORKS_RESULT *ScanResult
    )
{
    UINTN Index;
    UINTN Index2;
    UINT8 DescNum;

    if (ScanResult == NULL || ScanResult->NumOfNetworkDesc <= 1) {
        return;
    }

    DescNum = ScanResult->NumOfNetworkDesc;

    for (Index = 0; Index < (DescNum - 1); Index++) {
        for (Index2 = 0; Index2 < ((DescNum - 1) - Index) ; Index2++) {
            if (
                DESC_QUALITY (&ScanResult->NetworkDesc[Index2 + 1]) >
                DESC_QUALITY (&ScanResult->NetworkDesc[Index2])
                ) {
                EFI_80211_NETWORK_DESCRIPTION TmpDesc;

                CopyMem (
                    &TmpDesc,
                    &ScanResult->NetworkDesc[Index2],
                    sizeof (EFI_80211_NETWORK_DESCRIPTION)
                    );
                CopyMem (
                    &ScanResult->NetworkDesc[Index2],
                    &ScanResult->NetworkDesc[Index2 + 1],
                    sizeof (EFI_80211_NETWORK_DESCRIPTION)
                    );
                CopyMem (
                    &ScanResult->NetworkDesc[Index2 + 1],
                    &TmpDesc,
                    sizeof (EFI_80211_NETWORK_DESCRIPTION)
                    );
            }
        }
    }
}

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
    IN       UINTN     ErrorLevel,
    IN CONST VOID      *InputData,
    IN       UINT64    DataSize
    )
{
    UINT64 Index = 0;
    CONST UINT8 *Data = (UINT8 *)InputData;

    if (InputData == NULL || DataSize == 0)
        return;

    while (Index < DataSize) {
        CHAR8 CharBuf[] = "................";
        WIFI_DEBUG (ErrorLevel, "%08X  ", Index);
        // Print the hex values, and render the ascii bits into CharBuf.
        while (Index < DataSize) {
            WIFI_DEBUG (ErrorLevel, "%02X ", Data[Index]);
            if (Index % 8 == 7)
                WIFI_DEBUG (ErrorLevel, " ");
            if ((((Data[Index] >= ' ') && (Data[Index] <= '~')) ? TRUE : FALSE))
                CharBuf[Index % 16] = Data[Index];
            Index++;
            if (Index % 16 == 0)
                break;
        }

        // If we're above data_size, finish out the line with space,
        // and also finish out CharBuf with space.
        while ((Index >= DataSize) && (Index % 16 != 0)) {
            if (Index % 8 == 7)
                WIFI_DEBUG (ErrorLevel, " ");
            WIFI_DEBUG (ErrorLevel, "   ");
            CharBuf[Index % 16] = ' ';

            Index++;
            if (Index % 16 == 0)
                break;
        }
        WIFI_DEBUG (ErrorLevel, "|%a|\r\n", CharBuf);
    }
}

/**
    Clean up all allocated data of EFI_80211_GET_NETWORKS_TOKEN.

    @param[in]  Token    Pointer to the token for scanning wireless network.

    @retval None

**/
VOID
EFIAPI
WifiFreeGetNetworksToken (
    IN EFI_80211_GET_NETWORKS_TOKEN *Token
    )
{
    if (Token == NULL) {
        return;
    }

    if (Token->Event != NULL) {
        gBS->CloseEvent (Token->Event);
    }

    if (Token->Data != NULL) {
        FreePool (Token->Data);
    }

    if (Token->Result != NULL) {
        FreePool (Token->Result);
    }

    FreePool (Token);
}

/**
    Clean up all allocated data of EFI_80211_CONNECT_NETWORK_TOKEN.

    @param[in]  Token    Pointer to the token for connecting wireless network.

    @retval None

**/
VOID
EFIAPI
WifiFreeConnectNetworkToken (
    IN EFI_80211_CONNECT_NETWORK_TOKEN  *Token
    )
{
    if (Token == NULL)
        return;

    if (Token->Event != NULL) {
        gBS->CloseEvent (Token->Event);
    }

    if (Token->Data->Network != NULL) {
        FreePool (Token->Data->Network);
    }

    if (Token->Data != NULL) {
        FreePool (Token->Data);
    }

    FreePool (Token);
}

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
    )
{
    return (AMI_HI_PRI_AP_ORDER *) AllocateZeroPool (
        sizeof (AMI_HI_PRI_AP_ORDER) +
        (Count * sizeof (AMI_HI_PRI_AP_ORDER_CONTENT))
        );
}

/**
    Gets the total memory size of the high priority AP order.

    @param[in] HiPriApOrder    Pointer to the high priority AP order.

    @retval MemSize The total memory size of the high priority AP order.

**/
UINTN
EFIAPI
WifiHiPriApOrderTotalMemSize (
    IN AMI_HI_PRI_AP_ORDER *HiPriApOrder
    )
{
    if (HiPriApOrder == NULL) {
        return 0;
    }

    return (sizeof (AMI_HI_PRI_AP_ORDER) +
            (HiPriApOrder->Count * sizeof (AMI_HI_PRI_AP_ORDER_CONTENT)));
}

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
    )
{
    EFI_STATUS Status;
    UINTN FileOffset;

    if (EfiEapConfigProtocol == NULL || Property == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    // Set CA cert.
    Status = EfiEapConfigProtocol->SetData (
                EfiEapConfigProtocol,
                EFI_EAP_TYPE_EAPTLS,
                EfiEapConfigEapTlsCACert,
                (VOID *) Property->Data.Wpa2EntTls.Files,
                (UINTN) Property->Data.Wpa2EntTls.FileSizeCaCert
                );
    WIFI_DEBUG (DEBUG_INFO, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
    /* WifiDataDump (DEBUG_INFO, Property->Data.Wpa2EntTls.Files, Property->Data.Wpa2EntTls.FileSizeCaCert); */
    if (EFI_ERROR (Status)) {
        return Status;
    }

    // Set Client cert.
    FileOffset = (UINTN) Property->Data.Wpa2EntTls.FileSizeCaCert;
    Status = EfiEapConfigProtocol->SetData (
                EfiEapConfigProtocol,
                EFI_EAP_TYPE_EAPTLS,
                EfiEapConfigEapTlsClientCert,
                (VOID *) (&Property->Data.Wpa2EntTls.Files[FileOffset]),
                (UINTN) Property->Data.Wpa2EntTls.FileSizeClientCert
                );
    WIFI_DEBUG (DEBUG_INFO, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
    /* WifiDataDump (DEBUG_INFO, &Property->Data.Wpa2EntTls.Files[FileOffset], Property->Data.Wpa2EntTls.FileSizeClientCert); */
    if (EFI_ERROR (Status)) {
        return Status;
    }

    // Set Client Private Key.
    FileOffset = FileOffset + (UINTN) Property->Data.Wpa2EntTls.FileSizeClientCert;
    Status = EfiEapConfigProtocol->SetData (
                EfiEapConfigProtocol,
                EFI_EAP_TYPE_EAPTLS,
                EfiEapConfigEapTlsClientPrivateKeyFile,
                (VOID *) (&Property->Data.Wpa2EntTls.Files[FileOffset]),
                (UINTN) Property->Data.Wpa2EntTls.FileSizeClientKey
                );
    WIFI_DEBUG (DEBUG_INFO, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
    /* WifiDataDump (DEBUG_INFO, &Property->Data.Wpa2EntTls.Files[FileOffset], Property->Data.Wpa2EntTls.FileSizeClientKey); */
    if (EFI_ERROR (Status)) {
        return Status;
    }

    // Set Client private key password.
    if (AsciiStrLen (Property->Data.Wpa2EntTls.PrivateKeyPassword)) {
        Status = EfiEapConfigProtocol->SetData (
                    EfiEapConfigProtocol,
                    EFI_EAP_TYPE_EAPTLS,
                    EfiEapConfigEapTlsClientPrivateKeyFilePassword,
                    (VOID *) (Property->Data.Wpa2EntTls.PrivateKeyPassword),
                    (UINTN) AsciiStrSize (Property->Data.Wpa2EntTls.PrivateKeyPassword)
                    );
        WIFI_DEBUG (DEBUG_INFO, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        /* WifiDataDump (DEBUG_INFO, Property->Data.Wpa2EntTls.PrivateKeyPassword, AsciiStrSize (Property->Data.Wpa2EntTls.PrivateKeyPassword)); */
        if (EFI_ERROR (Status)) {
            return Status;
        }
    }

    return Status;
}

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
    )
{
    EFI_STATUS Status;
    CHAR16 Password[MAX_USER_PASSWORD_SIZE];
    UINT8 *CaCert = NULL;
    UINT8 EapPhase2Auth;
    UINTN FileSize = 0;

    if (EfiEapConfigProtocol == NULL || Property == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    if ((EFI_EAP_TYPE)Property->Data.CommonEap.EapMethod == EFI_EAP_TYPE_TTLS) {
        EapPhase2Auth = Property->Data.Wpa2EntTtls.EapPhase2Auth;
        AsciiStrToUnicodeStrS (Property->Data.Wpa2EntTtls.IdPassword, Password, sizeof (Password));
        FileSize = (UINTN) Property->Data.Wpa2EntTtls.FileSizeCaCert;
        if (FileSize != 0) {
            CaCert = Property->Data.Wpa2EntTtls.FileCaCert;
        }
    } else {
        EapPhase2Auth = Property->Data.Wpa2EntPeap.EapPhase2Auth;
        AsciiStrToUnicodeStrS (Property->Data.Wpa2EntPeap.IdPassword, Password, sizeof (Password));
        FileSize = (UINTN) Property->Data.Wpa2EntPeap.FileSizeCaCert;
        if (FileSize != 0) {
            CaCert = Property->Data.Wpa2EntPeap.FileCaCert;
        }
    }

    // Set Eap2ndAuthMethod
    Status = EfiEapConfigProtocol->SetData (
                EfiEapConfigProtocol,
                (EFI_EAP_TYPE) Property->Data.CommonEap.EapMethod,
                EfiEapConfigEap2ndAuthMethod,
                (VOID *) &EapPhase2Auth,
                sizeof (EapPhase2Auth)
                );
    WIFI_DEBUG (DEBUG_INFO, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
    /* WifiDataDump (DEBUG_INFO, &EapPhase2Auth, sizeof (EapPhase2Auth)); */
    if (EFI_ERROR (Status)) {
        return Status;
    }

    if ((EFI_EAP_TYPE) EapPhase2Auth == EFI_EAP_TYPE_MSCHAPV2) {

        if (StrLen (Password) == 0) {
            return EFI_NOT_FOUND;
        }
        Status = EfiEapConfigProtocol->SetData (
                    EfiEapConfigProtocol,
                    EFI_EAP_TYPE_MSCHAPV2,
                    EfiEapConfigEapMSChapV2Password,
                    (VOID *) Password,
                    StrSize (Password)
                    );
        WIFI_DEBUG (DEBUG_INFO, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        /* WifiDataDump (DEBUG_INFO, Password, StrSize (Password)); */
        if (EFI_ERROR (Status)) {
            return Status;
        }
    } else {
        // Other 2nd auth method, unsupported.
        return EFI_UNSUPPORTED;
    }

    // Set CA cert, but this is not required.
    if (FileSize != 0) {
        Status = EfiEapConfigProtocol->SetData (
                    EfiEapConfigProtocol,
                    (EFI_EAP_TYPE) Property->Data.CommonEap.EapMethod,
                    EfiEapConfigEapTlsCACert,
                    (VOID *) CaCert,
                    FileSize
                    );
        WIFI_DEBUG (DEBUG_INFO, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        /* WifiDataDump (DEBUG_INFO, CaCert, FileSize); */
        if (EFI_ERROR (Status)) {
            return Status;
        }
    }

    return Status;
}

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
    )
{
    EFI_STATUS Status;
    VOID *Data = NULL;
    UINTN Size = 0;

    if (AmiWifiManager == NULL) {
        goto EXIT;
    }

    Status = AmiWifiManager->GetConfigData (
        AmiWifiManager,
        Type,
        NULL,
        &Size
        );
    if (Status != EFI_BUFFER_TOO_SMALL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        goto EXIT;
    }

    Data = AllocatePool (Size);
    if (Data == NULL) {
        goto EXIT;
    }

    Status = AmiWifiManager->GetConfigData (
        AmiWifiManager,
        Type,
        Data,
        &Size
        );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        FreePool (Data);
        Data = NULL;
        goto EXIT;
    }

EXIT:
    return Data;
}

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
    )
{
    ZeroMem (NewSsidString, MAX_SSID_SIZE);
    CopyMem (NewSsidString, SsidString, SsidLen);
}

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
