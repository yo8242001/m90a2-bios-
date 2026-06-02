//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
    @file WifiAutoConnect.c
    Connect network to the high priority AP or the last connected AP.
**/

#include "WifiAutoConnect.h"

#include <Library/UefiLib.h>
#include <Library/PrintLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>

STATIC EFI_80211_GET_NETWORKS_TOKEN            *gGetNetToken     = NULL;
STATIC EFI_80211_CONNECT_NETWORK_TOKEN         *gConnNetToken    = NULL;
STATIC AMI_WIFI_MANAGER_PROTOCOL               *gAmiWifiManager  = NULL;
STATIC UINT8 gRetryCount        = 0;
STATIC UINT8 gMaxRetry          = 0;
STATIC UINT8 gConnectTimeout    = 0;

/**
    To check if the target SSID is in the scan list.

    @param[in]  GetNetToken              The pointer to the token for getting wireless
                                         network.
    @param[in]  Ssid                     The pointer to the target SSID.
    @param[in]  SsidLen                  The target SSID length.
    @param[out] SsidIndex                The index in the scan list.

    @retval TRUE                         Match to the target SSID in the list and return index.
    @retval FALSE                        Can not find the target SSID.

**/
STATIC
BOOLEAN
WifiAutoConnectIfSsidExist (
    IN     EFI_80211_GET_NETWORKS_TOKEN             *GetNetToken,
    IN     UINT8                                    *Ssid,
    IN     UINT8                                    SsidLen,
    OUT    UINTN                                    *SsidIndex
    )
{
    UINTN Index = 0;

    if (GetNetToken == NULL || Ssid == NULL || SsidLen == 0 || SsidIndex == NULL ) {
        return FALSE;
    }

    WIFI_DEBUG (DEBUG_ERROR, "\n");
    for (Index = 0; Index < GetNetToken->Result->NumOfNetworkDesc; Index++) {
        WifiDataDump (
            DEBUG_ERROR,
            DESC_SSID_STR (&GetNetToken->Result->NetworkDesc[Index]),
            DESC_SSID_LEN (&GetNetToken->Result->NetworkDesc[Index])
            );
        WIFI_DEBUG (DEBUG_ERROR, "\n");
        if (
             (DESC_SSID_LEN (&GetNetToken->Result->NetworkDesc[Index]) == SsidLen) && \
             (CompareMem (DESC_SSID_STR (&GetNetToken->Result->NetworkDesc[Index]), Ssid, SsidLen) == 0)
           ) {
            *SsidIndex = Index;
            return TRUE;
        }
    }
    return FALSE;
}

/**
    Set target SSID and password.

    @param[in]  SSId                     The pointer to the target SSID.
    @param[in]  Password                 The pointer to the Password.
    @param[in]  PasswordSize             The password string size.

    @retval EFI_SUCCESS                  The operation has completed successfully.
    @retval Others                       The operation failed.

**/
STATIC
EFI_STATUS
WifiAutoConnectSetPasswordData (
    IN  EFI_80211_SSID  *SSId,
    IN  CHAR8           *Password,
    IN  UINTN           PasswordSize
    )
{
    EFI_STATUS Status;
    if (
         (Password == NULL) ||
         (SSId == NULL) ||
         (PasswordSize ==0) ||
         (gAmiWifiManager == NULL)
       ) {
        return EFI_INVALID_PARAMETER;
    }

    Status = gAmiWifiManager->EfiSupplicantProtocol->SetData (
                gAmiWifiManager->EfiSupplicantProtocol,
                EfiSupplicant80211TargetSSIDName,
                (VOID *) SSId,
                sizeof (EFI_80211_SSID)
                );
    WIFI_DEBUG (DEBUG_INFO, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
    /* WifiDataDump (DEBUG_INFO, (VOID *) SSId, sizeof (EFI_80211_SSID)); */
    if (EFI_ERROR (Status)) {
        return Status;
    }

    Status = gAmiWifiManager->EfiSupplicantProtocol->SetData (
                gAmiWifiManager->EfiSupplicantProtocol,
                EfiSupplicant80211PskPassword,
                Password,
                PasswordSize
                );
    WIFI_DEBUG (DEBUG_INFO, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
    /* WifiDataDump (DEBUG_INFO, Password, PasswordSize); */
    if (EFI_ERROR (Status)) {
        return Status;
    }

    return Status;
}

/**
    Sets the EAP configuration data.

    @param[in]  Property                 Wifi property information.

    @retval EFI_SUCCESS                  The operation has completed successfully.
    @retval Others                       The operation failed.

**/
STATIC
EFI_STATUS
WifiAutoConnectSetEapData (
    IN WIFI_PROPERTY *Property
    )
{
    EFI_STATUS Status;
    UINTN EapMethodIndex;
    UINTN TableCount;

    AMI_WIFI_EAP_CONFIG_TABLE AmiWifiSetEapConfigTable[] = 
    {
        {WIFI_EAP_METHOD_TLS,  WifiSetEapTlsMethod},
        {WIFI_EAP_METHOD_TTLS, WifiSetEapTtlsPeapMethod},
        {WIFI_EAP_METHOD_PEAP, WifiSetEapTtlsPeapMethod}
    };

    if (gAmiWifiManager->EfiEapConfigProtocol == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return EFI_INVALID_PARAMETER;
    }

    if (Property->Data.Common.EncryptType != EncryptTypeWpa2Enterprise) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return EFI_UNSUPPORTED;
    }

    // Set EAP method.
    Status = gAmiWifiManager->EfiEapConfigProtocol->SetData (
                gAmiWifiManager->EfiEapConfigProtocol,
                EFI_EAP_TYPE_ATTRIBUTE,
                EfiEapConfigEapAuthMethod,
                (VOID *) &(Property->Data.CommonEap.EapMethod),
                sizeof (Property->Data.CommonEap.EapMethod)
                );
    WIFI_DEBUG (DEBUG_INFO, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
    /* WifiDataDump (DEBUG_INFO, &(Property->Data.CommonEap.EapMethod), sizeof (Property->Data.CommonEap.EapMethod)); */
    if (EFI_ERROR (Status)) {
        return Status;
    }

    // Set Identity.
    if (AsciiStrLen ((CHAR8 *) Property->Data.CommonEap.Id) != 0) {
        Status = gAmiWifiManager->EfiEapConfigProtocol->SetData (
                    gAmiWifiManager->EfiEapConfigProtocol,
                    EFI_EAP_TYPE_IDENTITY,
                    EfiEapConfigIdentityString,
                    (VOID *) (Property->Data.CommonEap.Id),
                    AsciiStrLen (Property->Data.CommonEap.Id)
                    );
        WIFI_DEBUG (DEBUG_INFO, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        /* WifiDataDump (DEBUG_INFO, Property->Data.CommonEap.Id, AsciiStrLen (Property->Data.CommonEap.Id)); */
        if (EFI_ERROR (Status)) {
            return Status;
        }

    } else if (Property->Data.CommonEap.EapMethod != WIFI_EAP_METHOD_TLS) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return EFI_INVALID_PARAMETER;
    }

    TableCount = sizeof (AmiWifiSetEapConfigTable) / sizeof (AMI_WIFI_EAP_CONFIG_TABLE);

    for (EapMethodIndex = 0; EapMethodIndex < TableCount; EapMethodIndex++) {
        if (AmiWifiSetEapConfigTable[EapMethodIndex].EapMethod == Property->Data.CommonEap.EapMethod) {
            Status = AmiWifiSetEapConfigTable[EapMethodIndex].SetEapMethod (
                        gAmiWifiManager->EfiEapConfigProtocol,
                        Property
                        );
            WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
            break;
        } else {
            Status = EFI_NOT_FOUND;
        }
    }

    return Status;
}

/**
    Connect a wireless network specified by a particular SSID.

    @param[in]  ForSetup                 If TRUE, indicates this operation is for setup.
    @param[in]  Network                  The pointer to the EFI_80211_NETWORK.
    @param[in]  RetryCount               Retry count.
    @param[in]  ConnectTimeout           The connection establishment operation was
                                         terminated on timeout.

    @retval EFI_SUCCESS                  The operation started.
    @retval Others                       The operation failed.

**/
STATIC
EFI_STATUS
WifiAutoConnectStart (
    IN BOOLEAN                                  ForSetup,
    IN EFI_80211_NETWORK                        *Network,
    IN UINT8                                    RetryCount,
    IN UINT8                                    ConnectTimeout
    )
{
    EFI_STATUS Status;
    EFI_80211_CONNECT_NETWORK_TOKEN     *ConnNetToken;
    EFI_EVENT                           TimeoutEvent;

    if (gAmiWifiManager == NULL || Network == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return EFI_INVALID_PARAMETER;
    }

    ConnNetToken = (EFI_80211_CONNECT_NETWORK_TOKEN *)
        AllocateZeroPool (sizeof (EFI_80211_CONNECT_NETWORK_TOKEN));
    if (ConnNetToken == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return EFI_OUT_OF_RESOURCES;
    }

    ConnNetToken->Data = (EFI_80211_CONNECT_NETWORK_DATA *)
        AllocateZeroPool (sizeof (EFI_80211_CONNECT_NETWORK_DATA));
    if (ConnNetToken->Data == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        WifiFreeConnectNetworkToken (ConnNetToken);
        return EFI_OUT_OF_RESOURCES;
    }

    ConnNetToken->Data->FailureTimeout = ConnectTimeout;

    ConnNetToken->Data->Network = (EFI_80211_NETWORK *)
        AllocateZeroPool (sizeof (EFI_80211_NETWORK));
    if (ConnNetToken->Data->Network == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        WifiFreeConnectNetworkToken (ConnNetToken);
        return EFI_OUT_OF_RESOURCES;
    }

    CopyMem (ConnNetToken->Data->Network, Network, sizeof (EFI_80211_NETWORK));

    ConnNetToken->Status = EFI_NOT_READY;

    Status = gAmiWifiManager->EfiWifi2Protocol->ConnectNetwork (
                gAmiWifiManager->EfiWifi2Protocol,
                ConnNetToken
                );

    if (!EFI_ERROR (Status) && ForSetup == FALSE) {
        UINT8 TimeCount = 0;

        Status = gBS->CreateEvent (
                        EVT_TIMER,
                        TPL_CALLBACK,
                        NULL,
                        NULL,
                        &TimeoutEvent
                        );
        ASSERT_EFI_ERROR(Status);
        if (EFI_ERROR (Status)) {
            WifiFreeConnectNetworkToken (ConnNetToken);
            return Status;
        }
        // Wait for connecting finish.
        gBS->SetTimer (TimeoutEvent, TimerPeriodic, EFI_TIMER_PERIOD_SECONDS(1));
        do {
            if (!EFI_ERROR (gBS->CheckEvent (TimeoutEvent))) {

#if WIFI_AUTO_CNCT_MISC_LIB_SUPPORT
                WifiAutoCnctShowProgress (gMaxRetry, RetryCount, ConnectTimeout, TimeCount, EFI_NOT_READY);
#endif

                if (TimeCount++ >= ConnectTimeout) {
                    break;
                }
            }
        } while (ConnNetToken->Status == EFI_NOT_READY);

#if WIFI_AUTO_CNCT_MISC_LIB_SUPPORT
        EFI_STATUS ProgressStatus;
        if (EFI_ERROR(ConnNetToken->Status)) {
            Status = ConnNetToken->Status;
            if (ConnNetToken->Status == EFI_NOT_READY) {
                ProgressStatus = EFI_TIMEOUT;
            } else {
                ProgressStatus = Status;
            }
        } else {
            if (ConnNetToken->ResultCode != ConnectSuccess) {
                Status = EFI_ACCESS_DENIED;
            } else {
                Status = EFI_SUCCESS;
            }
            ProgressStatus = Status;
        }

        WifiAutoCnctShowProgress (
                gMaxRetry,
                RetryCount,
                ConnectTimeout,
                ((TimeCount > ConnectTimeout) ? ConnectTimeout : TimeCount),
                ProgressStatus
                );
#else
        if (EFI_ERROR(ConnNetToken->Status)) {
            Status = ConnNetToken->Status;
        } else {
            if (ConnNetToken->ResultCode != ConnectSuccess) {
                Status = EFI_ACCESS_DENIED;
            } else {
                Status = EFI_SUCCESS;
            }
        }
#endif

        gBS->CloseEvent (TimeoutEvent);
    }

    if (ForSetup || Status == EFI_NOT_READY) {
        gConnNetToken = ConnNetToken;
        return Status;
    }

    WifiFreeConnectNetworkToken (ConnNetToken);
    return Status;
}

/**
    Obtain Wifi high priority AP property variable.

    @param[in]   ApNum          AP number.
    @param[out]  Property       High priority AP property.
    @param[out]  PropertySize   Size of high priority AP property.

    @retval EFI_SUCCESS     The operation started.
    @retval Others          The operation failed.

**/
STATIC
EFI_STATUS
WifiAutoConnectGetHiPriApProp (
    IN     UINT8             ApNum,
       OUT WIFI_PROPERTY     **Property,
       OUT UINTN             *PropertySize
    )
{
    EFI_STATUS Status;
    UINTN VariableSize = 0;
    WIFI_PROPERTY *Buffer = NULL;
    CHAR16 HiPriApXXName[AMI_HI_PRI_APXX_VARIABLE_NAME_LEN];

    if (Property == NULL || PropertySize == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return EFI_INVALID_PARAMETER;
    }

    UnicodeSPrint (
        HiPriApXXName,
        sizeof (HiPriApXXName),
        AMI_HI_PRI_APXX_VARIABLE_NAME,
        ApNum
        );
    WIFI_DEBUG (DEBUG_INFO, "[Wi-Fi Auto-Connect] ApXXName : %s.\n", HiPriApXXName);

    Status = WifiCfgRead (
                HiPriApXXName,
                NULL,
                &VariableSize
                );
    if (Status == EFI_BUFFER_TOO_SMALL) {
        Buffer = (WIFI_PROPERTY *) AllocateZeroPool (VariableSize);
        if (Buffer == NULL) {
            WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
            return EFI_OUT_OF_RESOURCES;
        }

        Status = WifiCfgRead (
                    HiPriApXXName,
                    Buffer,
                    &VariableSize
                    );
        if (!EFI_ERROR (Status)) {
            *Property =  Buffer;
            *PropertySize = VariableSize;
        }
    } else {
        Status =  EFI_NOT_FOUND;
    }
    if (EFI_ERROR (Status)) {
        if (Buffer != NULL) {
            FreePool (Buffer);
        }
    }

    return Status;
}

/**
    Obtain Wifi high priority AP order variable.

    @param[out]  WifiOrder               Wifi high priority AP order variable.

    @retval EFI_SUCCESS                  The operation started.
    @retval Others                       The operation failed.

**/
STATIC
EFI_STATUS
WifiAutoConnectGetHiPriApOrder (
    OUT AMI_HI_PRI_AP_ORDER **WifiOrder
    )
{
    EFI_STATUS Status;
    UINTN VariableSize = 0;
    AMI_HI_PRI_AP_ORDER *VarBuffer = NULL;
    EFI_GUID CfgVarGuid = WIFI_CFG_VARIABLE_GUID;
    CONST UINT32 VariableAttributes = AMI_HI_PRI_AP_VARIABLE_ATTR;

    if (WifiOrder == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    Status = gRT->GetVariable (
        AMI_HI_PRI_AP_ORDER_VARIABLE_NAME,
        &CfgVarGuid,
        NULL,
        &VariableSize,
        NULL
        );
    if (Status == EFI_NOT_FOUND) {
        VariableSize = sizeof (AMI_HI_PRI_AP_ORDER);
        VarBuffer = (AMI_HI_PRI_AP_ORDER *) AllocateZeroPool (VariableSize);
        if (VarBuffer == NULL) {
            return EFI_OUT_OF_RESOURCES;
        }

        VarBuffer->Enable = 1;

        gRT->SetVariable (
            AMI_HI_PRI_AP_ORDER_VARIABLE_NAME,
            &CfgVarGuid,
            VariableAttributes,
            VariableSize,
            (VOID *) VarBuffer
            );

        *WifiOrder = VarBuffer;
        return EFI_SUCCESS;

    } else if (Status == EFI_BUFFER_TOO_SMALL) {
        VarBuffer = (AMI_HI_PRI_AP_ORDER *) AllocateZeroPool (VariableSize);
        if (VarBuffer == NULL) {
            return EFI_OUT_OF_RESOURCES;
        }
        Status = gRT->GetVariable (
            AMI_HI_PRI_AP_ORDER_VARIABLE_NAME,
            &CfgVarGuid,
            NULL,
            &VariableSize,
            (VOID *) VarBuffer
            );
        if (EFI_ERROR (Status)) {
            goto EXIT;
        }

        *WifiOrder = VarBuffer;
        return Status;
    }

EXIT:
    if (VarBuffer != NULL) {
        FreePool (VarBuffer);
    }

    return EFI_NOT_FOUND;
}

/**
    Set the information of high priority APs to hidden list.

    @param[in]  HiPriApOrderList         Wifi high priority AP order.
    @param[out] HiPriApHiddenListPtr     The pointer to an array of
                                         EFI_80211_GET_NETWORKS_DATA instances.

    @retval EFI_SUCCESS                  The operation started.
    @retval Others                       The operation failed.

**/
STATIC
EFI_STATUS
WifiAutoConnectGetHiPriApHiddenList (
    IN     AMI_HI_PRI_AP_ORDER         *HiPriApOrderList,
       OUT EFI_80211_GET_NETWORKS_DATA **HiPriApHiddenListPtr
    )
{
    UINTN Index;
    EFI_80211_GET_NETWORKS_DATA      *HiPriApHiddenList  = NULL;
    CHAR8                            SsidString[MAX_SSID_SIZE];

    if (HiPriApOrderList == NULL || HiPriApHiddenListPtr == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    HiPriApHiddenList = AllocateZeroPool (
        sizeof (EFI_80211_GET_NETWORKS_DATA) +
        ((HiPriApOrderList->Count - 1) * sizeof (EFI_80211_SSID))
        );
    if (HiPriApHiddenList == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    HiPriApHiddenList->NumOfSSID = HiPriApOrderList->Count;

    for (Index = 0; Index < HiPriApOrderList->Count; Index++) {

        CopyMem (
            HiPriApHiddenList->SSIDList[Index].SSId,
            (UINT8 *)(HiPriApOrderList->Order[Index].Data.Common.SSID),
            EFI_MAX_SSID_LEN
            );
        AddSsidNullTerminator (
            HiPriApOrderList->Order[Index].Data.Common.SSID,
            EFI_MAX_SSID_LEN,
            SsidString
            );
        HiPriApHiddenList->SSIDList[Index].SSIdLen = (UINT8)AsciiStrLen (SsidString);
    }
    *HiPriApHiddenListPtr = HiPriApHiddenList;

    return EFI_SUCCESS;
}

/**
    Build EFI_80211_GET_NETWORKS_TOKEN and get wireless networks.

    @param[in]   HiddenList          Optional, the array is a pointer to an array of
                                     EFI_80211_GET_NETWORKS_DATA instances and
                                     includes SSIDs of hidden networks to be scanned.
    @param[out]  GetNetworkToken     The pointer to the token for getting wireless
                                     network.

    @retval EFI_SUCCESS              The operation succeeded.
    @retval Others                   The operation failed.

**/
STATIC
EFI_STATUS
WifiAutoConnectGetNetworks (
    IN     EFI_80211_GET_NETWORKS_DATA     *HiddenList OPTIONAL,
       OUT EFI_80211_GET_NETWORKS_TOKEN    **GetNetworkToken
    )
{
    EFI_STATUS                          Status;
    EFI_EVENT                           TimeoutEvent;
    EFI_80211_GET_NETWORKS_TOKEN        *TempToken;

    if (GetNetworkToken == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    TempToken = (EFI_80211_GET_NETWORKS_TOKEN *)
        AllocateZeroPool (sizeof (EFI_80211_GET_NETWORKS_TOKEN));
    if (TempToken == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    if (HiddenList != NULL) {
        TempToken->Data = (EFI_80211_GET_NETWORKS_DATA *)
            AllocateZeroPool (
                    sizeof (EFI_80211_GET_NETWORKS_DATA) +
                     (HiddenList->NumOfSSID - 1) * sizeof (EFI_80211_SSID)
                    );
        if (TempToken->Data == NULL) {
            return EFI_OUT_OF_RESOURCES;
        }
        CopyMem (
            TempToken->Data->SSIDList,
            HiddenList->SSIDList,
            HiddenList->NumOfSSID * sizeof (EFI_80211_SSID)
            );
        TempToken->Data->NumOfSSID = HiddenList->NumOfSSID;
    } else {
        TempToken->Data = (EFI_80211_GET_NETWORKS_DATA *)
            AllocateZeroPool (sizeof (EFI_80211_GET_NETWORKS_DATA));
        if (TempToken->Data == NULL) {
            return EFI_OUT_OF_RESOURCES;
        }
    }

    TempToken->Status = EFI_NOT_READY;

    Status = gBS->CreateEvent (
                EVT_TIMER,
                TPL_CALLBACK,
                NULL,
                NULL,
                &TimeoutEvent
                );
    if (EFI_ERROR (Status)) {
        return Status;
    }

    Status = gAmiWifiManager->EfiWifi2Protocol->GetNetworks (
                gAmiWifiManager->EfiWifi2Protocol,
                TempToken
                );
    if (!EFI_ERROR (Status)) {
        // Wait for scanning finish.
        gBS->SetTimer (TimeoutEvent, TimerRelative, EFI_TIMER_PERIOD_SECONDS(30));
        while (EFI_ERROR (gBS->CheckEvent (TimeoutEvent))) {
            if (TempToken->Status != EFI_NOT_READY) {
                break;
            }
        }
    }

    gBS->CloseEvent (TimeoutEvent);

    if (EFI_ERROR (TempToken->Status)) {
        return TempToken->Status;
    }

    if (TempToken->Result == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Error - No Scan Result Data\n", __FUNCTION__);
        return EFI_NOT_FOUND;
    }

    *GetNetworkToken = TempToken;
    return Status;
}

/**
    Start to connect to the wireless network by the high priority AP.

    @param[in]  HiPriApOrderList    The pointer to AMI_HI_PRI_AP_ORDER.
    @param[in]  HiddenList          The pointer to an array of EFI_80211_GET_NETWORKS_DATA instances.
    @param[in]  RetryCount          Retry count.
    @param[in]  ConnectTimeout      The connection establishment operation was terminated on timeout.
    @param[out] ConnectState        Connection state.

    @retval EFI_SUCCESS         The operation started.
    @retval Others              The operation failed.

**/
STATIC
EFI_STATUS
WifiAutoConnectHiPriApStart (
    IN  AMI_HI_PRI_AP_ORDER              *HiPriApOrderList,
    IN  EFI_80211_GET_NETWORKS_DATA      *HiddenList,
    IN  UINT8                            RetryCount,
    IN  UINT8                            ConnectTimeout,
    OUT UINT8                            *ConnectState
    )
{
    UINT8                        Index;
    EFI_STATUS                   Status;
    EFI_80211_GET_NETWORKS_TOKEN *GetNetToken   = NULL;
    WIFI_PROPERTY                *Property      = NULL;
    UINTN                        PropertySize   = 0;
    UINTN                        SsidIndex      = 0;

    if (HiPriApOrderList == NULL || HiddenList == NULL || ConnectState == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    Status = WifiAutoConnectGetNetworks (HiddenList, &GetNetToken);
    if (EFI_ERROR (Status)) {
        return Status;
    }

    for (
          Index = 0;
          Index < HiPriApOrderList->Count;
          Index++
        ) {
        if (Property != NULL) {
            FreePool (Property);
            Property = NULL;
        }
        Status = WifiAutoConnectGetHiPriApProp (
            HiPriApOrderList->Order[Index].Num,
            &Property,
            &PropertySize
            );
        if (EFI_ERROR (Status)) {
            WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
            continue;
        }

        *ConnectState = WIFI_CONNECT_STATE_INIT;

        if (
             !WifiAutoConnectIfSsidExist (
                GetNetToken,
                HiddenList->SSIDList[Index].SSId,
                HiddenList->SSIDList[Index].SSIdLen,
                &SsidIndex
                )
           ) {
            Status = EFI_NOT_FOUND;
            continue;
        }

        switch (Property->Data.Common.EncryptType) {

        case EncryptTypeNone:
            break;

        case EncryptTypeWpa1Personal:
        case EncryptTypeWpa2Personal:
        case EncryptTypeWep:
            Status = WifiAutoConnectSetPasswordData (
                &(GetNetToken->Result->NetworkDesc[SsidIndex].Network.SSId),
                Property->Data.Wpa2Psk.Password,
                AsciiStrSize(Property->Data.Wpa2Psk.Password)
                );
            if (EFI_ERROR (Status)) {
                WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
                continue;
            }

            break;

        case EncryptTypeWpa2Enterprise:
            Status = WifiAutoConnectSetEapData(Property);
            if (EFI_ERROR (Status)) {
                WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
                continue;
            }
            break;

        case EncryptTypeWpa1Enterprise:
        case EncryptTypeUnsupported:
        default:
            WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
            continue;
        }

        Status = WifiAutoConnectStart (
            FALSE,
            &(GetNetToken->Result->NetworkDesc[SsidIndex].Network),
            RetryCount,
            ConnectTimeout
            );

        if (Status == EFI_NOT_READY) {
            *ConnectState = WIFI_CONNECT_STATE_BUSY;
        } else if (EFI_ERROR (Status)) {
            *ConnectState = WIFI_CONNECT_STATE_FAILED;
        } else {
            *ConnectState = WIFI_CONNECT_STATE_SUCCESS;
        }

        if (!EFI_ERROR (Status)) {
            break;
        }
    }

    gAmiWifiManager->SetConfigData (
            gAmiWifiManager,
            AmiWifiManagerDataTypeWifiProperty,
            Property,
            PropertySize
            );

    if (Property != NULL) {
        FreePool (Property);
        Property = NULL;
    }

    WifiFreeGetNetworksToken (GetNetToken);

    return Status;
}

/**
    Connect to the wireless network by the high priority AP.

    @param[in]     ConnectTimeout  The connection establishment operation was terminated on timeout.
    @param[in,out] ConnectState    Connection state.

    @retval EFI_SUCCESS         The operation started.
    @retval Others              The operation failed.

**/
STATIC
EFI_STATUS
WifiAutoConnectHiPriAp (
    IN     UINT8                                ConnectTimeout,
    IN OUT UINT8                                *ConnectState
    )
{
    EFI_STATUS Status;
    UINT8      RetryCount;
    AMI_HI_PRI_AP_ORDER             *HiPriApOrderList    = NULL;
    EFI_80211_GET_NETWORKS_DATA     *HiPriApHiddenList   = NULL;

    if (ConnectState == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    Status = WifiAutoConnectGetHiPriApOrder (&HiPriApOrderList);
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        goto EXIT;
    }

    Status = gAmiWifiManager->SetConfigData (
                gAmiWifiManager,
                AmiWifiManagerDataTypeWifiHiPriApOrderList,
                HiPriApOrderList,
                WifiHiPriApOrderTotalMemSize (HiPriApOrderList)
                );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        goto EXIT;
    }

    // Check if high priority AP connection is enable.
    if (HiPriApOrderList->Enable == 0) {
        Status = EFI_UNSUPPORTED;
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        goto EXIT;
    }

    if (HiPriApOrderList->Count == 0) {
        Status = EFI_NOT_FOUND;
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        goto EXIT;
    }

    Status = WifiAutoConnectGetHiPriApHiddenList (
        HiPriApOrderList,
        &HiPriApHiddenList
        );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        goto EXIT;
    }

    for (RetryCount = 0; RetryCount <= gMaxRetry; RetryCount++) {
        Status = WifiAutoConnectHiPriApStart (
                    HiPriApOrderList,
                    HiPriApHiddenList,
                    RetryCount,
                    ConnectTimeout,
                    ConnectState
                    );
        if (!EFI_ERROR (Status)) {
            break;
        }
    }

EXIT:

    if (HiPriApHiddenList != NULL) {
        FreePool (HiPriApHiddenList);
    }

    return Status;
}

/**
    Start to connect to the wireless network by the recent connected AP.

    @param[in]  ForSetup        If TRUE, indicates this operation is for setup.
    @param[in]  Property        Wifi property information.
    @param[in]  GetNetToken     The pointer to the token for getting wireless
                                network.
    @param[in]  RetryCount      Retry count.
    @param[in]  ConnectTimeout  The connection establishment operation was terminated on timeout.
    @param[out] ConnectState    Connection state.

    @retval EFI_SUCCESS         The operation started.
    @retval Others              The operation failed.

**/
STATIC
EFI_STATUS
WifiAutoConnectRecentConnectedApStart (
    IN  BOOLEAN                                  ForSetup,
    IN  WIFI_PROPERTY                            *Property,
    IN  EFI_80211_GET_NETWORKS_TOKEN             *GetNetToken,
    IN  UINT8                                    RetryCount,
    IN  UINT8                                    ConnectTimeout,
    OUT UINT8                                    *ConnectState
    )
{
    EFI_STATUS Status;
    UINTN SsidIndex = 0;
    CHAR8 SsidString[MAX_SSID_SIZE];

    if (Property == NULL || GetNetToken == NULL || ConnectState == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    AddSsidNullTerminator (Property->Data.Common.SSID, EFI_MAX_SSID_LEN, SsidString);

    if (!WifiAutoConnectIfSsidExist (
            GetNetToken,
            (UINT8*) SsidString,
            (UINT8) AsciiStrLen (SsidString),
            &SsidIndex
            )) {
        return EFI_NOT_FOUND;
    }

    switch (Property->Data.Common.EncryptType) {

    case EncryptTypeNone:
        break;

    case EncryptTypeWpa1Personal:
    case EncryptTypeWpa2Personal:
    case EncryptTypeWep:

        Status = WifiAutoConnectSetPasswordData (
                    &(GetNetToken->Result->NetworkDesc[SsidIndex].Network.SSId),
                    Property->Data.Wpa2Psk.Password,
                    AsciiStrSize (Property->Data.Wpa2Psk.Password)
                    );
        if (EFI_ERROR (Status)) {
            WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
            return Status;
        }
        break;
    case EncryptTypeWpa2Enterprise:
        Status = WifiAutoConnectSetEapData(Property);
        if (EFI_ERROR (Status)) {
            WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
            return Status;
        }
        break;

    case EncryptTypeWpa1Enterprise:
    case EncryptTypeUnsupported:
    default:
        return EFI_UNSUPPORTED;
    }

    Status = WifiAutoConnectStart (
        ForSetup,
        &(GetNetToken->Result->NetworkDesc[SsidIndex].Network),
        RetryCount,
        ConnectTimeout
        );
    if (Status == EFI_NOT_READY) {
        *ConnectState = WIFI_CONNECT_STATE_BUSY;
    } else if (EFI_ERROR (Status)) {
        *ConnectState = WIFI_CONNECT_STATE_FAILED;
    } else {
        *ConnectState = WIFI_CONNECT_STATE_SUCCESS;
    }

    return Status;
}

/**
    Connect to the wireless network by the recent connected AP.

    @param[in]     Property        Wifi property information.
    @param[in]     ConnectTimeout  The connection establishment operation was terminated on timeout.
    @param[in,out] ConnectState    Connection state.

    @retval EFI_SUCCESS         The operation started.
    @retval Others              The operation failed.

**/
STATIC
EFI_STATUS
WifiAutoConnectRecentConnectedAp (
    IN     WIFI_PROPERTY                            *Property,
    IN     UINT8                                    ConnectTimeout,
    IN OUT UINT8                                    *ConnectState
    )
{
    EFI_STATUS Status;
    UINT8 RetryCount;

    if (Property == NULL || ConnectState == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    for (RetryCount = 0; RetryCount <= gMaxRetry; RetryCount++) {
        EFI_80211_GET_NETWORKS_TOKEN *GetNetToken   = NULL;

        Status = WifiAutoConnectGetNetworks (NULL, &GetNetToken);
        if (EFI_ERROR (Status)) {
            continue;
        }
        Status = WifiAutoConnectRecentConnectedApStart (
            FALSE,
            Property,
            GetNetToken,
            RetryCount,
            ConnectTimeout,
            ConnectState
            );
        WifiFreeGetNetworksToken (GetNetToken);
        if (EFI_ERROR (Status)) {
            continue;
        }
        break;
    }

    return Status;
}

/**
    Set Wi-Fi connection state to manager and signal the event to refresh Setup.

    @param[in] ConnectState    Connection state.

    @retval None

**/
VOID
EFIAPI
WifiAutoConnectSignalRefreshSetup (
    IN UINT8    ConnectState
    )
{
    EFI_STATUS Status;
    Status = gAmiWifiManager->SetConfigData (
                gAmiWifiManager,
                AmiWifiManagerDataTypeWifiConnectState,
                &ConnectState,
                sizeof (UINT8)
                );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        return;
    }

    EfiNamedEventSignal (&gWifiSetupRefreshGuid);
}

/**
    Get the device connection state through EFI_ADAPTER_INFORMATION_PROTOCOL.

    @param None

    @retval EFI_SUCCESS                  There is media attached to the network adapter.
    @retval EFI_NOT_READY                This detects a bounced state. There was media attached
                                         to the network adapter, but it was removed and is trying
                                         to attach to the network adapter again.
    @retval EFI_NO_MEDIA                 There is not any media attached to the network adapter.
    @retval EFI_DEVICE_ERROR             The operation failed.

**/
STATIC
EFI_STATUS
WifiAutoConnectGetConnectState (
    VOID
    )
{
    EFI_STATUS Status;
    EFI_STATUS MediaState;
    EFI_ADAPTER_INFO_MEDIA_STATE *State = NULL;
    UINTN DataSize;

    if (gAmiWifiManager == NULL) {
        return EFI_DEVICE_ERROR;
    }

    Status = gAmiWifiManager->EfiAdapterInfoProtocol->GetInformation (
                gAmiWifiManager->EfiAdapterInfoProtocol,
                &gEfiAdapterInfoMediaStateGuid,
                (VOID **) &State,
                &DataSize
                );
    if (EFI_ERROR (Status)) {
        ASSERT_EFI_ERROR(Status);
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        MediaState = EFI_DEVICE_ERROR;
    } else {
        MediaState = State->MediaState;
    }

    if (State != NULL) {
        FreePool (State);
    }

    return MediaState;
}

/**
    Read and wait for the keystroke.

    @param[out] Key                 A pointer to a buffer that is filled in with the keystroke
                                    information for the key that was pressed.
    @param[in]  Visible             If TRUE, the cursor is set to be visible.
                                    If FALSE,the cursor is set to be invisible.

    @retval EFI_SUCCESS             The keystroke information was returned.
    @retval EFI_NOT_READY           There was no keystroke data available.
    @retval EFI_INVALID_PARAMETER   Key is null.
    @retval EFI_DEVICE_ERROR        The keystroke information was not returned due to hardware errors.

**/
STATIC
EFI_STATUS
ReadKeyStroke (
    OUT EFI_INPUT_KEY            *Key,
    IN  BOOLEAN                  Visible
    )
{
    EFI_STATUS                  Status;
    UINTN                       EventIndex;

    if (Key == NULL)
        return EFI_INVALID_PARAMETER;

    gST->ConOut->EnableCursor (gST->ConOut, Visible);
    gBS->WaitForEvent (1, &(gST->ConIn->WaitForKey), &EventIndex);

    ZeroMem(Key, sizeof (EFI_INPUT_KEY));
    Status = gST->ConIn->ReadKeyStroke (gST->ConIn, Key);

    return Status;
}

/**
    The function lists scanned APs.

    @param[in]  SupportedAuthTypes      Wifi Supported authentication types.
    @param[out] ScannedList             The pointer to the list of scanned wireless network.
    @param[out] ListCount               Number of valid description data.

    @retval EFI_SUCCESS                 The operation succeeded.
    @retval Others                      The operation failed.

**/
STATIC
EFI_STATUS
WifiAutoConnectScanNetwork (
    IN      WIFI_SUPPORTED_AUTH_TYPES        *SupportedAuthTypes,
        OUT WIFI_SCANNED_INFO                **ScannedList,
        OUT UINTN                            *ListCount
    )
{
    EFI_STATUS                   Status;
    UINTN                        Count;
    UINTN                        Index;
    CHAR16                       EncryptTypeString[0x100];
    CHAR16                       UnsupportedString[0x10];
    CHAR8                        SsidString[MAX_SSID_SIZE];
    WIFI_SCANNED_INFO            *TempScannedList;
    EFI_80211_GET_NETWORKS_TOKEN *GetNetToken   = NULL;

    if (SupportedAuthTypes == NULL || ScannedList == NULL || ListCount == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    *ListCount = 0;
    gST->ConOut->ClearScreen(gST->ConOut);
    Print (L"%s...\n", STR_WIFI_USER_SPECIFIED_SCAN_TITLE);

    if (*ScannedList != NULL) {
        FreePool (*ScannedList);
    }

    Status = WifiAutoConnectGetNetworks (NULL, &GetNetToken);
    if (EFI_ERROR (Status)) {
        return Status;
    }

    WifiSortSsidScanList (GetNetToken->Result);

    Count = (GetNetToken->Result->NumOfNetworkDesc) > MAX_VALID_NODES_COUNT ?
        MAX_VALID_NODES_COUNT:(GetNetToken->Result->NumOfNetworkDesc);
    if (Count == 0) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Error - AP NOT Found\n", __FUNCTION__);
        return EFI_NOT_FOUND;
    }

    TempScannedList = (WIFI_SCANNED_INFO *)
        AllocateZeroPool (Count * sizeof (WIFI_SCANNED_INFO));
    if (TempScannedList == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] AllocatePool Fail\n", __FUNCTION__);
        return EFI_OUT_OF_RESOURCES;
    }

    Count = WifiStoreScanDescData (
        TempScannedList,
        GetNetToken->Result->NetworkDesc,
        GetNetToken->Result->NumOfNetworkDesc
        );

    Print (L"%s\n", STR_WIFI_USER_SPECIFIED_SCAN_LIST);
    for (Index = 0; Index < Count; Index++) {

        ZeroMem (EncryptTypeString, sizeof (EncryptTypeString));
        ZeroMem (UnsupportedString, sizeof (UnsupportedString));
        AddSsidNullTerminator (
                (CHAR8 *)DESC_SSID_STR (TempScannedList[Index].Desc),
                DESC_SSID_LEN (TempScannedList[Index].Desc),
                SsidString
                );

        WIFI_DEBUG (
            DEBUG_INFO,
            "[%a] DescInfo[%d] = %a / %d%% \n",
            __FUNCTION__,
            Index,
            SsidString,
            DESC_QUALITY (TempScannedList[Index].Desc)
            );

        Status = WifiCheckEncryptType (&TempScannedList[Index], SupportedAuthTypes);

        switch (TempScannedList[Index].EncryptType) {

        case EncryptTypeNone:
            CopyMem (EncryptTypeString, ENCRYPT_TYPE_STRING_OPEN, sizeof (EncryptTypeString));
            break;

        case EncryptTypeWep:
            CopyMem (EncryptTypeString, ENCRYPT_TYPE_STRING_WEP, sizeof (EncryptTypeString));
            break;

        case EncryptTypeWpa1Personal:
            CopyMem (EncryptTypeString, ENCRYPT_TYPE_STRING_WPA1_PERSONAL, sizeof (EncryptTypeString));
            break;

        case EncryptTypeWpa1Enterprise:
            CopyMem (EncryptTypeString, ENCRYPT_TYPE_STRING_WPA1_ENTERPRISE, sizeof (EncryptTypeString));
            break;

        case EncryptTypeWpa2Personal:
            CopyMem (EncryptTypeString, ENCRYPT_TYPE_STRING_WPA2_PERSONAL, sizeof (EncryptTypeString));
            break;

        case EncryptTypeWpa2Enterprise:
            CopyMem (EncryptTypeString, ENCRYPT_TYPE_STRING_WPA2_ENTERPRISE, sizeof (EncryptTypeString));
            break;

        default:
            CopyMem (EncryptTypeString, ENCRYPT_TYPE_STRING_UNKNOWN, sizeof (EncryptTypeString));
        }

        if (
            EFI_ERROR (Status) || 
            UNSUPPORTED_ENCRYPT_TYPE (TempScannedList[Index].EncryptType)
           ) {
            UnicodeSPrint (UnsupportedString, sizeof (UnsupportedString), L"(%r)", EFI_UNSUPPORTED);

            TempScannedList[Index].EncryptType = EncryptTypeUnsupported;    //made the SSID can't be selected.
            Status = EFI_SUCCESS;
        }

        if (DESC_SSID_LEN (TempScannedList[Index].Desc) > MAX_DISPLAY_SSID_LEN) {
            CHAR8 ShortSsidString[MAX_DISPLAY_SSID_SIZE];

            ZeroMem (ShortSsidString, sizeof (ShortSsidString));
            CopyMem (ShortSsidString, SsidString, MAX_DISPLAY_SSID_LEN);

            Print (
                L"[%02d] %-20a.. [%3d%%] %15s %s\n",
                Index + 1,
                ShortSsidString,
                DESC_QUALITY (TempScannedList[Index].Desc),
                EncryptTypeString,
                UnsupportedString
                );
        } else {
            Print (
                L"[%02d] %-22a [%3d%%] %15s %s\n",
                Index + 1,
                SsidString,
                DESC_QUALITY (TempScannedList[Index].Desc),
                EncryptTypeString,
                UnsupportedString
                );
        }
    }

    *ScannedList = TempScannedList;
    *ListCount = Count;

    return Status;
}

/**
    Choosing the SSID from the scanned list.

    @param[in]  SpecifiedNetwork         The pointer to EFI_80211_NETWORK of the selected SSID.
    @param[in]  SpecifiedApProp          Wifi property information of the selected SSID.

    @retval EFI_SUCCESS                  The operation started.
    @retval Others                       The operation failed.

**/
STATIC
EFI_STATUS
WifiAutoConnectSelectSsid (
    OUT EFI_80211_NETWORK         **SpecifiedNetwork,
    OUT WIFI_PROPERTY             **SpecifiedApProp
    )
{
    EFI_STATUS                  Status;
    UINTN                       SsidIndex;
    CHAR8                       SsidString[MAX_SSID_SIZE];
    UINTN                       ScannedListCount;
    EFI_INPUT_KEY               Key;
    WIFI_SCANNED_INFO           *ScannedList;
    WIFI_SUPPORTED_AUTH_TYPES   SupportedAuthTypes;
    WIFI_PROPERTY               *Property = NULL;
    UINTN BufferSize;

    if (
         (SpecifiedNetwork == NULL) ||
         (SpecifiedApProp == NULL) ||
         (gAmiWifiManager == NULL)
       ) {
        return EFI_INVALID_PARAMETER;
    }

    ScannedList = NULL;

    Status = WifiGetSupportedAuthTypes (
        &SupportedAuthTypes,
        gAmiWifiManager->EfiSupplicantProtocol,
        gAmiWifiManager->EfiEapConfigProtocol
        );
    if (EFI_ERROR (Status)) {
        Print (L"\n%s", STR_WIFI_USER_SPECIFIED_SCAN_ERROR);
        return Status;
    }

    do {
        SsidIndex = 0;

        Status = WifiAutoConnectScanNetwork (
                    &SupportedAuthTypes,
                    &ScannedList,
                    &ScannedListCount
                    );
        if (EFI_ERROR (Status)) {
            Print (L"\n%s", STR_WIFI_USER_SPECIFIED_SCAN_ERROR);
            return Status;
        }

        Print (L"\n%s\n", STR_WIFI_USER_SPECIFIED_CHOOSE_SSID);
        do {
            AddSsidNullTerminator (
                    (CHAR8 *)DESC_SSID_STR (ScannedList[SsidIndex].Desc),
                    DESC_SSID_LEN (ScannedList[SsidIndex].Desc),
                    SsidString
                    );

            if (UNSUPPORTED_ENCRYPT_TYPE (ScannedList[SsidIndex].EncryptType)) {
                Print (
                    L"\r> [%02d] %a - %-44r",
                    SsidIndex + 1,
                    SsidString,
                    EFI_UNSUPPORTED
                    );
            } else {
                Print (
                    L"\r> [%02d] %-47a",
                    SsidIndex + 1,
                    SsidString
                    );
            }

            ReadKeyStroke (&Key, FALSE);
            if (Key.ScanCode == SCAN_UP) {
                SsidIndex = (SsidIndex + ScannedListCount - 1) % ScannedListCount;
            } else if (Key.ScanCode == SCAN_DOWN) {
                SsidIndex = (SsidIndex + ScannedListCount + 1) % ScannedListCount;
            } else if (Key.ScanCode == SCAN_ESC) {
                Print (L"\r> %-52s", STR_WIFI_USER_SPECIFIED_EXIT);
                return EFI_UNSUPPORTED;
            }
        } while ((Key.ScanCode != L'R' && Key.UnicodeChar != L'r' && \
                 Key.UnicodeChar != CHAR_CARRIAGE_RETURN) || \
                 UNSUPPORTED_ENCRYPT_TYPE (ScannedList[SsidIndex].EncryptType));
    } while (Key.UnicodeChar == L'R' || Key.UnicodeChar == L'r');

    if (ScannedList[SsidIndex].EncryptType == EncryptTypeNone) {
        BufferSize = sizeof (WIFI_PROPERTY_DATA_OPEN);
    } else {
        BufferSize = sizeof (WIFI_PROPERTY_DATA_WPA2_PSK);
    }

    BufferSize = SIZE_PADDING (BufferSize, 4);
    Property = (WIFI_PROPERTY *) AllocateZeroPool (BufferSize + sizeof (WIFI_PROPERTY_HDR));
    if (Property == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        FreePool(ScannedList);
        return EFI_OUT_OF_RESOURCES;
    }
    

    CopyMem (Property->Data.Common.SSID, SsidString, EFI_MAX_SSID_LEN);
    Property->Hdr.Signature = WIFI_PROPERTY_SIGNATURE;
    Property->Hdr.BufSize = (UINT32)(BufferSize);
    Property->Data.Common.EncryptType = ScannedList[SsidIndex].EncryptType;

    *SpecifiedApProp = Property;
    *SpecifiedNetwork = &(ScannedList[SsidIndex].Desc->Network);


    FreePool(ScannedList);

    return EFI_SUCCESS;
}

/**
    Get password from user by ConIn.

    @param[out] Password                 The password from user input.

    @retval EFI_SUCCESS                  The operation started.
    @retval Others                       The operation failed.

**/
STATIC
EFI_STATUS
WifiAutoConnectUserInputPassword (
    OUT CHAR8                            *Password
    )
{
    EFI_STATUS              Status;
    EFI_INPUT_KEY           Key;
    UINT8                   Length;
    CHAR16                  UserInputtedPassword[MAX_USER_PASSWORD_SIZE];

    if (Password == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    ZeroMem (UserInputtedPassword, sizeof (UserInputtedPassword));
    Print (L"\n%s\n> ", STR_WIFI_USER_SPECIFIED_PASSWORD_TITLE);

    for (Length = 0;;) {
        Status = ReadKeyStroke (&Key, TRUE);

        if (!Key.UnicodeChar || Key.UnicodeChar == CHAR_TAB || Key.UnicodeChar == CHAR_LINEFEED){
            continue;
        } else if (Key.UnicodeChar == CHAR_CARRIAGE_RETURN) {
            if (StrLen (UserInputtedPassword))    // password can't be empty
                break;
        } else if (Key.UnicodeChar == CHAR_BACKSPACE) {
            if (Length > 0) {
                UserInputtedPassword[--Length] = L'\0';
                Print (L"\b \b");
            }
        } else if (Length < MAX_USER_PASSWORD_LENGTH) {
            UserInputtedPassword[Length++] = Key.UnicodeChar;
            Print (L"*");
        }
    };
    Print (L"\n");

    UnicodeStrToAsciiStrS (UserInputtedPassword, Password, MAX_USER_PASSWORD_SIZE);
    WIFI_DEBUG (DEBUG_INFO, "[%a] Input Password : %a\n", __FUNCTION__ , Password);

    return Status;
}

/**
    When Auto-connection failed, made user choose a new AP or rewrite password.

    @param[in]     ConnectTimeout  The connection establishment operation was terminated on timeout.
    @param[in,out] ConnectState    Connection state.

    @retval EFI_SUCCESS                  The operation started.
    @retval Others                       The operation failed.

**/
STATIC
EFI_STATUS
WifiAutoConnectUserSpecifiedAp (
    IN     UINT8                                ConnectTimeout,
    IN OUT UINT8                                *ConnectState
    ) 
{
    EFI_STATUS                      Status;
    UINTN                           SsidIndex;
    CHAR8                           SsidString[MAX_SSID_SIZE];
    CHAR8                           Password[MAX_USER_PASSWORD_SIZE];
    EFI_INPUT_KEY                   Key;
    EFI_80211_NETWORK               *SpecifiedNetwork;
    WIFI_PROPERTY                   *Property = NULL;

    Property = GetConfigDataFromWifiManager (
        gAmiWifiManager,
        AmiWifiManagerDataTypeWifiProperty
        );
    if (Property == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__);
        Status = EFI_NOT_FOUND;
        return Status;
    }

    *ConnectState = WIFI_CONNECT_STATE_INIT;

    AddSsidNullTerminator (Property->Data.Common.SSID, EFI_MAX_SSID_LEN, SsidString);

    Print (L"\n");
    Print (
        STR_WIFI_USER_SPECIFIED_FAILED_MESSAGE,
        SsidString
        );

    ReadKeyStroke (&Key, FALSE);
    if (Key.UnicodeChar == L'Y' || Key.UnicodeChar == L'y') {
        FreePool (Property);
        Property = NULL;
        Status = WifiAutoConnectSelectSsid (
                    &SpecifiedNetwork,
                    &Property
                    );
        if (EFI_ERROR (Status)) {
            goto EXIT;
        }
        ZeroMem (SsidString, sizeof (SsidString));
        CopyMem (SsidString, Property->Data.Common.SSID, EFI_MAX_SSID_LEN);
    } else {
        EFI_80211_GET_NETWORKS_TOKEN *GetNetToken   = NULL;
        Status = WifiAutoConnectGetNetworks (NULL, &GetNetToken);
        if (EFI_ERROR (Status)) {
            Print (L"\n%s", STR_WIFI_USER_SPECIFIED_SCAN_FAILED);
            goto EXIT;
        }

        if (!WifiAutoConnectIfSsidExist (
                GetNetToken,
                (UINT8 *)SsidString,
                (UINT8) AsciiStrLen (SsidString),
                &SsidIndex)
                ) {
            Print (L"\n%a %r", SsidString, EFI_NOT_FOUND);

            Status = EFI_NOT_FOUND;
            goto EXIT;
        }

        SpecifiedNetwork = &(GetNetToken->Result->NetworkDesc[SsidIndex].Network);
    }

    switch (Property->Data.Common.EncryptType) {
    case EncryptTypeNone:
        break;

    case EncryptTypeWpa1Personal:
    case EncryptTypeWpa2Personal:
    case EncryptTypeWep:
        ZeroMem (Password, sizeof (Password));
        WifiAutoConnectUserInputPassword(Password);

        Status = WifiAutoConnectSetPasswordData (
                    &(SpecifiedNetwork->SSId),
                    Password,
                    AsciiStrSize (Password)
                    );
        if (EFI_ERROR (Status)) {
            WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
            goto EXIT;
        }
        CopyMem (Property->Data.Wpa2Psk.Password, Password, MAX_USER_PASSWORD_SIZE);
        break;
    case EncryptTypeWpa2Enterprise:
    case EncryptTypeWpa1Enterprise:
    case EncryptTypeUnsupported:
        Print (L"\n%s", STR_WIFI_USER_SPECIFIED_ENCRYPT_UNSUPPORTED);
        goto EXIT;
    default:
        Status = EFI_UNSUPPORTED;
        goto EXIT;
    }

    Property->Hdr.Checksum = CalculateSum32 (
                                    (UINT32 *)Property->Data.BufAddr,
                                    Property->Hdr.BufSize
                                    );
    Print (L"\n");
    Print (STR_WIFI_USER_SPECIFIED_CONNECT, SsidString);

    Status = WifiAutoConnectStart (
        FALSE,
        SpecifiedNetwork,
        0,
        ConnectTimeout
        );
    if (Status == EFI_NOT_READY) {
        *ConnectState = WIFI_CONNECT_STATE_BUSY;
        Print (L"\n%s", STR_WIFI_USER_SPECIFIED_CONNECT_FAILED);
    } else if (EFI_ERROR (Status)) {
        *ConnectState = WIFI_CONNECT_STATE_FAILED;
        Print (L"\n%s", STR_WIFI_USER_SPECIFIED_CONNECT_FAILED);
    } else {
        *ConnectState = WIFI_CONNECT_STATE_SUCCESS;
        WifiCfgWrite (
                WIFI_SETUP_RECENT_CONNECT_INFO_VARIABLE_NAME,
                Property,
                Property->Hdr.BufSize + sizeof (WIFI_PROPERTY_HDR)
                );
        Print (L" %r", Status);
    }

    gAmiWifiManager->SetConfigData (
            gAmiWifiManager,
            AmiWifiManagerDataTypeWifiProperty,
            Property,
            Property->Hdr.BufSize + sizeof (WIFI_PROPERTY_HDR)
            );

EXIT:
    Print (L"\n%s\n", STR_WIFI_USER_SPECIFIED_CONTINUE);
    ReadKeyStroke (&Key, FALSE);
    if (Property != NULL) {
        FreePool (Property);
    }

    return Status;
}

/**
    A dummy function.

    @param[in]  UserControl     User control.

    @retval VOID

**/
VOID
EFIAPI
ConnectStateDummyMethod (
    IN BOOLEAN              UserControl
    )
{
    return;
}

/**
    When the connection status is in the scan, it will confirm whether
    the scan is completed. Once completed, try to connect to the previous connection.

    @param[in]  UserControl     User control.

    @retval VOID

**/
VOID
EFIAPI
ConnectStateScanningMethod (
    IN BOOLEAN              UserControl
    )
{
    EFI_STATUS Status;
    WIFI_PROPERTY   *Property = NULL;
    CHAR8           SsidString[MAX_SSID_SIZE];

    if ((gGetNetToken != NULL) && (gGetNetToken->Status == EFI_NOT_READY)) {
        return;
    }

    if (
         UserControl || \
         (gMaxRetry == 0) || \
         (gRetryCount > gMaxRetry)
       ) {
        gRetryCount = 0;
        WifiAutoConnectSignalRefreshSetup(WIFI_CONNECT_STATE_INIT);
        goto EXIT;
    }

    Property = GetConfigDataFromWifiManager (
        gAmiWifiManager,
        AmiWifiManagerDataTypeWifiProperty
        );
    if (Property == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__);
        goto EXIT;
    }

    if (gGetNetToken == NULL) {
        gRetryCount++;
        gGetNetToken = (EFI_80211_GET_NETWORKS_TOKEN *)
            AllocateZeroPool (sizeof (EFI_80211_GET_NETWORKS_TOKEN));
        if (gGetNetToken == NULL) {
            goto EXIT;
        }

        gGetNetToken->Data = (EFI_80211_GET_NETWORKS_DATA *)
            AllocateZeroPool (sizeof (EFI_80211_GET_NETWORKS_DATA));
        if (gGetNetToken->Data == NULL) {
            goto EXIT;
        }

        CopyMem (gGetNetToken->Data->SSIDList[0].SSId, Property->Data.Common.SSID, EFI_MAX_SSID_LEN);
        AddSsidNullTerminator (Property->Data.Common.SSID, EFI_MAX_SSID_LEN, SsidString);
        gGetNetToken->Data->SSIDList[0].SSIdLen = (UINT8)AsciiStrLen (SsidString);
        gGetNetToken->Data->NumOfSSID = 1;
        gGetNetToken->Status = EFI_NOT_READY;

        Status = gAmiWifiManager->EfiWifi2Protocol->GetNetworks (
                    gAmiWifiManager->EfiWifi2Protocol,
                    gGetNetToken
                    );
        if (EFI_ERROR (Status)) {
            goto EXIT;
        }
        FreePool (Property);
        return;
    }

    if (!EFI_ERROR (gGetNetToken->Status)) {
        UINT8 ConnectState;

        Status = WifiAutoConnectRecentConnectedApStart (
            TRUE,
            Property,
            gGetNetToken,
            0,
            gConnectTimeout,
            &ConnectState
            );
        if (!EFI_ERROR (Status)) {
            WifiAutoConnectSignalRefreshSetup(WIFI_CONNECT_STATE_CONNECTING);
        }
    }

EXIT:
    if (Property != NULL) {
        FreePool (Property);
        Property = NULL;
    }

    if (gGetNetToken != NULL) {
        WifiFreeGetNetworksToken (gGetNetToken);
        gGetNetToken = NULL;
    }
}

/**
    To detect that the connection is successful when the connection
    status is in the connecting.

    @param[in]  UserControl     User control.

    @retval VOID

**/
VOID
EFIAPI
ConnectStateConnectingMethod (
    IN BOOLEAN              UserControl
    )
{
    UINT8 ConnectState;
    if ((gConnNetToken != NULL) && (gConnNetToken->Status == EFI_NOT_READY)) {
        return;
    }

    if (
         (!EFI_ERROR (gConnNetToken->Status)) &&
         (gConnNetToken->ResultCode == ConnectSuccess)
       ) {
        ConnectState = WIFI_CONNECT_STATE_SUCCESS;
    } else if (UserControl) {
        ConnectState = WIFI_CONNECT_STATE_INIT;
    } else {
        ConnectState = WIFI_CONNECT_STATE_SCANNING;
    }

    if (gConnNetToken != NULL) {
        WifiFreeConnectNetworkToken (gConnNetToken);
        gConnNetToken = NULL;
    }
    WifiAutoConnectSignalRefreshSetup(ConnectState);
}

/**
    To check if the connection is lost.

    @param[in]  UserControl     User control.

    @retval VOID

**/
VOID
EFIAPI
ConnectStateSuccessMethod (
    IN BOOLEAN              UserControl
    )
{
    EFI_STATUS MediaState;

    MediaState = WifiAutoConnectGetConnectState ();
    if (MediaState != EFI_NO_MEDIA) {
        return;
    }
    gRetryCount = 0;
    WifiAutoConnectSignalRefreshSetup(WIFI_CONNECT_STATE_LOST);
    return;
}

/**
    To check if the operation is completed when the device is busy.

    @param[in]  UserControl     User control.

    @retval VOID

**/
VOID
EFIAPI
ConnectStateBusyMethod (
    IN BOOLEAN              UserControl
    )
{
    EFI_STATUS MediaState;

    MediaState = WifiAutoConnectGetConnectState ();
    if (MediaState != EFI_NO_MEDIA) {
        return;
    }
    WifiAutoConnectSignalRefreshSetup(WIFI_CONNECT_STATE_FAILED);
    return;
}

/**
    After the connection is lost, if the user is not in use,
    change the status to Scanning to start the scan process.

    @param[in]  UserControl     User control.

    @retval VOID

**/
VOID
EFIAPI
ConnectStateLostMethod (
    IN BOOLEAN              UserControl
    )
{
    UINT8 ConnectState;

    if (UserControl) {
        ConnectState = WIFI_CONNECT_STATE_INIT;
    } else {
        ConnectState = WIFI_CONNECT_STATE_SCANNING;
    }

    WifiAutoConnectSignalRefreshSetup(ConnectState);
    return;
}

/**
    Periodically check the device current media state.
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
    )
{
    EFI_STATUS Status;
    BOOLEAN UserControl;
    UINT8 ConnectState;
    UINTN ConnectStateSize      = sizeof (UINT8);
    UINTN UserControlDataSize   = sizeof (BOOLEAN);

    AMI_WAC_CONNECT_STATE_TABLE ConnectStateTable[] = 
    {
        {WIFI_CONNECT_STATE_INIT,       ConnectStateDummyMethod},
        {WIFI_CONNECT_STATE_SCANNING,   ConnectStateScanningMethod},
        {WIFI_CONNECT_STATE_CONNECTING, ConnectStateConnectingMethod},
        {WIFI_CONNECT_STATE_SUCCESS,    ConnectStateSuccessMethod},
        {WIFI_CONNECT_STATE_FAILED,     ConnectStateDummyMethod},
        {WIFI_CONNECT_STATE_NO_DEVICE,  ConnectStateDummyMethod},
        {WIFI_CONNECT_STATE_LOST,       ConnectStateLostMethod},
        {WIFI_CONNECT_STATE_BUSY,       ConnectStateBusyMethod}
    };

    Status = gAmiWifiManager->GetConfigData (
                gAmiWifiManager,
                AmiWifiManagerDataTypeWifiUserControl,
                &UserControl,
                &UserControlDataSize
                );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        return;
    }

    Status = gAmiWifiManager->GetConfigData (
                gAmiWifiManager,
                AmiWifiManagerDataTypeWifiConnectState,
                &ConnectState,
                &ConnectStateSize
                );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        return;
    }

    ConnectStateTable[ConnectState].ConnectStateMethod(UserControl);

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
    )
{
    EFI_STATUS Status;
    WIFI_SETUP_CONFIGURATION     WifiSetupVar;
    WIFI_PROPERTY                *WifiPropVar = NULL;
    UINTN WifiSetupVarSize  = sizeof (WIFI_SETUP_CONFIGURATION);
    UINTN WifiPropVarSize   = 0;
    UINT8 OldConnectState   = WIFI_CONNECT_STATE_INIT;
    UINT8 ConnectState      = WIFI_CONNECT_STATE_INIT;
    EFI_GUID EfiSetupGuid   = SETUP_VARIABLE_GUID;

    CONST UINT32 VariableAttributes = AMI_HI_PRI_AP_VARIABLE_ATTR;

    Status = gRT->GetVariable (
        WIFI_SETUP_VARIABLE_NAME,
        &EfiSetupGuid,
        NULL,
        &WifiSetupVarSize,
        &WifiSetupVar
        );
    if (EFI_ERROR (Status)) {
        if (WIFI_HIGH_PRIORITY_AP_SUPPORT) {
            WifiSetupVar.AutoConnectSupport = WIFI_AUTO_CONNECT_DEFAULT_VALUE;
            WifiSetupVar.HiPriApSupport = WIFI_HIGH_PRIORITY_AP_SUPPORT;
            WifiSetupVar.MaxRetry = WIFI_RETRY_MAXIMUM_DEFAULT_VALUE;
            WifiSetupVar.ConnectTimeout = WIFI_CONNECT_TIMEOUT_DEFAULT_VALUE;
        } else {
            return;
        }
    }

#if (WIFI_NETWORK_STACK_CHECK == 1)
    Status = AmiNetworkStackCheck ();
    if (EFI_ERROR (Status)){
        goto EXIT;
    }
#endif

    gMaxRetry = WifiSetupVar.MaxRetry;
    gConnectTimeout = WifiSetupVar.ConnectTimeout;

    if (AmiWifiManager == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        ConnectState = WIFI_CONNECT_STATE_NO_DEVICE;
        goto EXIT;
    } else {
        gAmiWifiManager = AmiWifiManager;
    }

    // Get Wifi recent connection property.
    Status = WifiCfgRead (
                WIFI_SETUP_RECENT_CONNECT_INFO_VARIABLE_NAME,
                NULL,
                &WifiPropVarSize
                );
    if (Status == EFI_BUFFER_TOO_SMALL) {
        WifiPropVar = (WIFI_PROPERTY *) AllocateZeroPool (WifiPropVarSize);
        if (WifiPropVar == NULL) {
            goto EXIT;
        }
        Status = WifiCfgRead (
                    WIFI_SETUP_RECENT_CONNECT_INFO_VARIABLE_NAME,
                    WifiPropVar,
                    &WifiPropVarSize
                    );
        if (EFI_ERROR (Status)) {
            WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
            FreePool (WifiPropVar);
            WifiPropVar = NULL;
        }
    }

    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
    }

    OldConnectState = WifiSetupVar.ConnectState;

    if (WifiSetupVar.AutoConnectSupport == 0) {
        WifiSetupVar.ConnectState = WIFI_CONNECT_STATE_INIT;
        goto EXIT;
    }

    if (
         ((WIFI_HIGH_PRIORITY_AP_SUPPORT == 0) && \
          (WifiPropVar == NULL)) || \
         ((WIFI_REMEMBER_LAST_CONNECTION == 0) && \
          (OldConnectState != WIFI_CONNECT_STATE_SUCCESS) && \
          (WIFI_HIGH_PRIORITY_AP_SUPPORT == 0))
       ) {
        // No need to handle auto connection.
        goto EXIT;
    }

    if (WIFI_HIGH_PRIORITY_AP_SUPPORT) {
        Status = WifiAutoConnectHiPriAp (
            WifiSetupVar.ConnectTimeout,
            &ConnectState
            );

        WifiSetupVar.HiPriApSupport = TRUE;
        if (!EFI_ERROR (Status)) {
            goto EXIT;
        }
    }

    if (
         ((OldConnectState == WIFI_CONNECT_STATE_SUCCESS) || \
          (WIFI_REMEMBER_LAST_CONNECTION == TRUE)) && \
         (WifiPropVar != NULL)
       ) {

        Status = WifiAutoConnectRecentConnectedAp (
                WifiPropVar,
                WifiSetupVar.ConnectTimeout,
                &ConnectState
                );

        gAmiWifiManager->SetConfigData (
                gAmiWifiManager,
                AmiWifiManagerDataTypeWifiProperty,
                WifiPropVar,
                WifiPropVarSize
                );
        if (!EFI_ERROR (Status)) {
            goto EXIT;
        }
    }

    if(WIFI_RECONNECT_TO_SPECIFIED_CONNECTION) {
        Status = WifiAutoConnectUserSpecifiedAp (
                WifiSetupVar.ConnectTimeout,
                &ConnectState
                );
        if (EFI_ERROR (Status)) {
            WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        }
    }

EXIT:

    if (AmiWifiManager != NULL) {
        AmiWifiManager->SetConfigData (
                gAmiWifiManager,
                AmiWifiManagerDataTypeWifiConnectState,
                &ConnectState,
                sizeof (UINT8)
                );
    }

    WifiSetupVar.ConnectState = ConnectState;

    Status = gRT->SetVariable (
                WIFI_SETUP_VARIABLE_NAME,
                &EfiSetupGuid,
                VariableAttributes,
                WifiSetupVarSize,
                &WifiSetupVar
                );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
    }

    if (WifiPropVar != NULL) {
        FreePool (WifiPropVar);
    }
    return;
}

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
