//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
    @file DxeWifiSetupImplLib.c
    AMI Wi-Fi Setup lib file
**/

#include "DxeWifiSetupImplLib.h"

#include <Protocol/AMIPostMgr.h>
#include <Protocol/SimpleFileSystem.h>
#include <Library/HiiLib.h>
#include <Library/BaseLib.h>
#include <Library/UefiLib.h>
#include <Library/PrintLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/FileExplorerLib.h>
#include <Library/DevicePathLib.h>
#include <Library/FileHandleLib.h>

STATIC EFI_HII_HANDLE            gWifiHiiHandle  = NULL;
STATIC AMI_POST_MANAGER_PROTOCOL *gAmiPostMgr    = NULL;
STATIC EFI_EVENT                 gTimerTickEvent = NULL;
STATIC WIFI_PROPERTY             *gProperty      = NULL;
STATIC EFI_GUID                  gSetupGuid;
STATIC WIFI_SETUP_CONFIGURATION  gWifiSetupVar;
STATIC UINT8                     gConnectState;
STATIC INTN                      gCurConnectIdx  = -1;
STATIC CHAR16                    *gStrScanList   = NULL;
STATIC WIFI_SUPPORTED_AUTH_TYPES               gSupportedAuthTypes;
STATIC WIFI_SCANNED_INFO                       *gScannedList            = NULL;
STATIC UINTN                                   gScannedListCount        = 0;
STATIC AMI_WIFI_MANAGER_PROTOCOL               *gAmiWifiManager         = NULL;
STATIC EFI_80211_GET_NETWORKS_TOKEN            *gGetNetworkToken        = NULL;
STATIC EFI_80211_CONNECT_NETWORK_TOKEN         gConnectToken;
STATIC EFI_80211_CONNECT_NETWORK_DATA          gConnectData;
STATIC UINT16                                  gStrTokenWifiSetup[StrTokenEnd];
STATIC UINT16                                  gStrTokenWifiValidList[MAX_VALID_NODES_COUNT];
STATIC WIFI_SETUP_EAP_INFO_SET                 gEapInfo;
// Wi-Fi Add Network
STATIC WIFI_PROPERTY             *gAddHiPriApProp = NULL;
STATIC CHAR16                    gAddPskPwd[64];
STATIC WIFI_SETUP_ADD_NETWORK    gWifiAddNetwork;
STATIC WIFI_SETUP_EAP_INFO_SET   gAddEapInfo;

STATIC CONST UINT32 gVariableAttributes = AMI_HI_PRI_AP_VARIABLE_ATTR;

/**
    Returns a string in a specific language, associated with a package list.
    If the specified language is not in the supported list or returns NULL,
    the default language is used.

    @param[in]  HiiHandle  Handle of corresponding HII package list.
    @param[in]  StringId   The identifier for a single string token in the string
                           pack associated with HiiHandle.
    @param[in]  Language   Points to the language for the retrieved string. If this parameter
                           is NULL, then the current platform language is used.

    @retval NULL   The string specified by StringId is not present in the string package.
    @retval Other  The string was returned.

**/
STATIC
EFI_STRING
WifiSetupHiiGetString (
    IN EFI_HII_HANDLE  HiiHandle,
    IN EFI_STRING_ID   StringId,
    IN CONST CHAR8     *Language  OPTIONAL
    )
{
    EFI_STRING  String = NULL;

    String = HiiGetString (HiiHandle, StringId, Language);
    //
    // Unable to use platform language, display in Wifi module default language.
    //
    if (String == NULL) {
        String = HiiGetString (HiiHandle, StringId, WIFI_DEFAULT_LANGUAGE);
    }

    return String;
}

/**
    Reset the current connection title to default string.

    @param[in]  HiiHandle  Handle of corresponding HII package list.

    @retval None

**/
STATIC
VOID
WifiSetupResetCurrentConnectTitle (
    IN EFI_HII_HANDLE  HiiHandle
    )
{
    CHAR16 *CurrentConnectMsg = NULL;

    CurrentConnectMsg = WifiSetupHiiGetString (
        HiiHandle,
        gStrTokenWifiSetup[StrTokenCurrentConnectMessage],
        NULL
        );
    if (CurrentConnectMsg == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Get Current Connection Message Failed\n", __FUNCTION__);
        return;
    }

    HiiSetString (
        HiiHandle,
        gStrTokenWifiSetup[StrTokenCurrentConnectTitle],
        CurrentConnectMsg,
        NULL
        );

    FreePool (CurrentConnectMsg);
    return;
}

/**
    Check and get AMI Post Manager Protocol if protocol is NULL.

    @param  None

    @retval EFI_SUCCESS Complete.
    @retval Other       Fail to get protocol.

**/
STATIC
EFI_STATUS
CheckAmiPostManagerProtocol (
    VOID
    )
{
    EFI_STATUS Status = EFI_SUCCESS;

    if (gAmiPostMgr == NULL) {
        Status = gBS->LocateProtocol (
            &gAmiPostManagerProtocolGuid,
            NULL,
            (VOID **)&gAmiPostMgr
            );
        if (EFI_ERROR (Status)) {
            WIFI_DEBUG (
                DEBUG_ERROR,
                "[%a] Get AMI_POST_MANAGER_PROTOCOL %r\n",
                __FUNCTION__, Status
                );
        }
    }

    return Status;
}

/**
    Check and get AMI Wifi Manager Protocol.

    @param  None

    @retval EFI_SUCCESS Complete.
    @retval Other       Fail to get protocol.

**/
STATIC
EFI_STATUS
CheckAndGetWifiManagerProtocol (
    VOID
    )
{
    EFI_STATUS  Status;

    if (gAmiWifiManager == NULL) {
        Status = gBS->LocateProtocol (
                        &gAmiWifiWifiManagerProtocolGuid,
                        NULL,
                        (VOID **) &gAmiWifiManager
                        );
        if (EFI_ERROR (Status)) {
            WIFI_DEBUG (
                DEBUG_ERROR,
                "[%a] Get AmiWifiManagerProtocol %r\n",
                __FUNCTION__, Status
                );
            return Status;
        }
    }

    return EFI_SUCCESS;
}

/**
    This function updates the Progress Box.

    @param[in]      State   ProgressBox State.
    @param[in]      Title   Title name.
    @param[in]      Message Message name.
    @param[in]      Percent Progress number (0-100) to update.
    @param[in,out]  Handle  Out HANDLE. Valid Handle for update and close.
    @param[out]     OutKey  Out Key.

    @retval None

**/
STATIC
VOID
SetProgress (
    IN       UINT8             State,
    IN       CHAR16            *Title,
    IN       CHAR16            *Message,
    IN       UINTN             Percent,
    IN  OUT  VOID              **Handle,
        OUT  AMI_POST_MGR_KEY  *OutKey
    )
{
    EFI_STATUS Status;

    Status = CheckAmiPostManagerProtocol ();
    if (EFI_ERROR (Status)) {
        return;
    }

    gAmiPostMgr->DisplayProgress (
        State,
        Title,
        Message,
        NULL,
        Percent,
        Handle,
        OutKey
        );
}

/**
    Display message box with given string.

    @param[in]  HiiHandle    Handle of corresponding HII package list.
    @param[in]  TitleId      ID of the title string to be returned.
    @param[in]  InfoMsgId    ID of the info message string to be returned.
    @param[in]  StringId     The string ID to be merged with the information message.

    @retval EFI_SUCCESS Complete.
    @retval Other       Fail to display message box.

**/
EFI_STATUS
EFIAPI
DisplayInfoMsgBox (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  EFI_STRING_ID   TitleId,
    IN  EFI_STRING_ID   InfoMsgId,
    IN  EFI_STRING_ID   StringId
    )
{
    EFI_STATUS Status;
    CHAR16     *Title      = NULL;
    CHAR16     *InfoMsg    = NULL;

    Status = CheckAmiPostManagerProtocol ();
    if (EFI_ERROR (Status)) {
        return Status;
    }

    // String of Title
    Title = WifiSetupHiiGetString (
        HiiHandle,
        TitleId,
        NULL
        );
    if (Title == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Get Title Failed\n", __FUNCTION__);
        return EFI_DEVICE_ERROR;
    }

    // String of Info
    InfoMsg = WifiSetupHiiGetString (
        HiiHandle,
        InfoMsgId,
        NULL
        );
    if (InfoMsg == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Get Info Msg Failed\n", __FUNCTION__);
        FreePool (Title);
        return EFI_DEVICE_ERROR;
    }

    // Merge the string with the information message, when the string ID exists.
    if (StringId > 0) {
        CHAR16 MsgStr[MAX_MESSAGE_SIZE] = {0};
        CHAR16 *MergedMsg = NULL;

        MergedMsg = WifiSetupHiiGetString (
            gWifiHiiHandle,
            StringId,
            NULL
            );
        if (MergedMsg == NULL) {
            WIFI_DEBUG (DEBUG_ERROR, "[%a] Get Merged Msg Failed\n", __FUNCTION__);
            FreePool (Title);
            FreePool (InfoMsg);
            return EFI_DEVICE_ERROR;
        }

        UnicodeSPrint (
            MsgStr,
            sizeof (MsgStr),
            InfoMsg,
            MergedMsg
            );

        Status = gAmiPostMgr->DisplayMsgBox (
            Title,
            MsgStr,
            MSGBOX_TYPE_OK,
            NULL
            );

        FreePool (MergedMsg);

    } else {
        Status = gAmiPostMgr->DisplayMsgBox (
            Title,
            InfoMsg,
            MSGBOX_TYPE_OK,
            NULL
            );
    }

    // Free the strings which are allocated using AllocatePool() by HiiGetString().
    FreePool (Title);
    FreePool (InfoMsg);

    return Status;
}

/**
    Display message check box with given string.

    @param[in]  HiiHandle    Handle of corresponding HII package list.
    @param[in]  TitleId      ID of the title string to be returned.
    @param[in]  InfoMsgId    ID of the info message string to be returned.
    @param[in]  FormatString The string to be merged with the information message.

    @retval TRUE  Message box 'No' button is chosen.
    @retval FALSE Message box 'Yes' button is chosen.

**/
STATIC
UINT8
DisplayInfoMsgCheckBox (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  EFI_STRING_ID   TitleId,
    IN  EFI_STRING_ID   InfoMsgId,
    IN  CHAR16          *FormatString OPTIONAL
    )
{
    EFI_STATUS Status;
    CHAR16     *Title      = NULL;
    CHAR16     *InfoMsg    = NULL;
    UINT8      MsgCheckKey = MSGBOX_NO;

    Status = CheckAmiPostManagerProtocol ();
    if (EFI_ERROR (Status)) {
        return MsgCheckKey;
    }

    // String of Title
    Title = WifiSetupHiiGetString (
        HiiHandle,
        TitleId,
        NULL
        );
    if (Title == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Get Title Failed\n", __FUNCTION__);
        return MsgCheckKey;
    }

    // String of Info
    InfoMsg = WifiSetupHiiGetString (
        HiiHandle,
        InfoMsgId,
        NULL
        );
    if (InfoMsg == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Get Info Msg Failed\n", __FUNCTION__);
        FreePool (Title);
        return MsgCheckKey;
    }

    // Merge the string with the information message, when the string is not NULL.
    if (FormatString != NULL) {
        CHAR16 MsgStr[MAX_MESSAGE_SIZE] = {0};

        UnicodeSPrint (
            MsgStr,
            sizeof (MsgStr),
            InfoMsg,
            FormatString
            );

        gAmiPostMgr->DisplayMsgBox (
            Title,
            MsgStr,
            MSGBOX_TYPE_YESNO,
            &MsgCheckKey
            );
    } else {
        gAmiPostMgr->DisplayMsgBox (
            Title,
            InfoMsg,
            MSGBOX_TYPE_YESNO,
            &MsgCheckKey
            );
    }

    // Free the strings which are allocated using AllocatePool() by HiiGetString().
    FreePool (Title);
    FreePool (InfoMsg);

    return MsgCheckKey;
}

/**
    This function waits for the device to finish operation 
    and updates the Progress Box. It will return if waiting for timeout.

    @param[in]  TokenStatus     The pointer to the device operation status.
    @param[in]  Title           Title name.
    @param[in]  Msg             Message name.
    @param[in]  Timeout         The timeout.
    @param[in]  ShowProgressBox Indicates whether the Setup shows the progress box.

    @retval None

**/
STATIC
VOID
WifiSetupOperatingProgressBox (
    IN  EFI_STATUS  *TokenStatus,
    IN  CHAR16      *Title,
    IN  CHAR16      *Msg,
    IN  UINTN       Timeout,
    IN  BOOLEAN     ShowProgressBox
    )
{
    VOID              *DisplayHandle;
    AMI_POST_MGR_KEY  OutKey;
    UINTN PercentNum = 0;
    UINTN TimeCount  = 0;

    if (TokenStatus == NULL) {
        return;
    }

    if (ShowProgressBox) {
        SetProgress (AMI_PROGRESS_BOX_INIT, Title, Msg, PercentNum, &DisplayHandle, &OutKey);
    }

    do {
        if (!EFI_ERROR (gBS->CheckEvent (gTimerTickEvent))) {
            if (ShowProgressBox) {
                PercentNum = (TimeCount * 100) / Timeout;
                SetProgress (AMI_PROGRESS_BOX_UPDATE, Title, Msg, PercentNum, &DisplayHandle, &OutKey);
            }
            if (TimeCount++ >= Timeout) {
                break;
            }
        }
    } while (*TokenStatus == EFI_NOT_READY);
    if (ShowProgressBox) {
        SetProgress (AMI_PROGRESS_BOX_UPDATE, Title, Msg, 100, &DisplayHandle, &OutKey);
        SetProgress (AMI_PROGRESS_BOX_CLOSE, Title, NULL, 0, &DisplayHandle, &OutKey);
    }
}

/**
    This function waits for the device to finish the operation of stopping reconnection
    and updates the Progress Box. It will return EFI_NOT_READY if waiting for timeout.

    @param  None

    @retval EFI_SUCCESS   The device finishes the operation of stopping reconnection.
    @retval EFI_NOT_READY The device operation timed out.

**/
STATIC
EFI_STATUS
WifiSetupStopReconnectProgressBox (
    VOID
    )
{
    EFI_STATUS Status  = EFI_SUCCESS;
    AMI_POST_MGR_KEY  OutKey;
    VOID   *DisplayHandle;
    CHAR16 *Title      = NULL;
    CHAR16 *Msg        = NULL;
    UINTN  PercentNum  = 0;
    UINTN  TimeCount   = 0;

    // String of Title "Clear Connection"
    Title = WifiSetupHiiGetString (
        gWifiHiiHandle,
        gStrTokenWifiSetup[StrTokenDisconnectActionTitle],
        NULL
        );
    if (Title == NULL) {
        Status = EFI_INVALID_PARAMETER;
        goto EXIT;
    }

    // String of Message "Stopping..."
    Msg = WifiSetupHiiGetString (
        gWifiHiiHandle,
        gStrTokenWifiSetup[StrTokenStopReconnectMessage],
        NULL
        );
    if (Msg == NULL) {
        Status = EFI_INVALID_PARAMETER;
        goto EXIT;
    }

    SetProgress (AMI_PROGRESS_BOX_INIT, Title, Msg, PercentNum, &DisplayHandle, &OutKey);

    do {
        if (!EFI_ERROR (gBS->CheckEvent (gTimerTickEvent))) {
            PercentNum = (TimeCount * 100) / WIFI_PROCESSING_CHECK_TIMEOUT;
            SetProgress (AMI_PROGRESS_BOX_UPDATE, Title, Msg, PercentNum, &DisplayHandle, &OutKey);
            if (TimeCount++ >= WIFI_PROCESSING_CHECK_TIMEOUT) {
                gConnectState = WIFI_CONNECT_STATE_BUSY;
                Status = EFI_NOT_READY;
                break;
            }
        }
    } while (gConnectState != WIFI_CONNECT_STATE_SUCCESS && \
                gConnectState != WIFI_CONNECT_STATE_INIT);

    SetProgress (AMI_PROGRESS_BOX_UPDATE, Title, Msg, 100, &DisplayHandle, &OutKey);
    SetProgress (AMI_PROGRESS_BOX_CLOSE, Title, NULL, 0, &DisplayHandle, &OutKey);

EXIT:
    // Free the strings which are allocated using AllocatePool() by HiiGetString().
    if (Title != NULL) {
        FreePool (Title);
    }
    if (Msg != NULL) {
        FreePool (Msg);
    }

    return Status;
}

/**
    Internal subroutine to update Wi-Fi Setup page.

    @param  None

    @retval None

**/
STATIC
VOID
WifiSetupBrowserUpdate (
    VOID
    )
{
    WIFI_SETUP_CONFIGURATION  HiiWifiSetupVar;
    UINT8 NvramAutoConnectSupport;
    UINT8 NvramTimeOut;
    UINT8 NvramMaxRetry;
    UINTN ConnectStateSize = sizeof (UINT8);

    gAmiWifiManager->SetConfigData (
            gAmiWifiManager,
            AmiWifiManagerDataTypeWifiConnectState,
            &gConnectState,
            ConnectStateSize
            );

    gWifiSetupVar.ConnectState = gConnectState;

    gRT->SetVariable (
            WIFI_SETUP_VARIABLE_NAME,
            &gSetupGuid,
            gVariableAttributes,
            sizeof (WIFI_SETUP_CONFIGURATION),
            &gWifiSetupVar
            );

    HiiGetBrowserData(
        &gSetupGuid,
        WIFI_SETUP_VARIABLE_NAME,
        sizeof (WIFI_SETUP_CONFIGURATION),
        (UINT8 *) &HiiWifiSetupVar
        );

    NvramAutoConnectSupport = gWifiSetupVar.AutoConnectSupport;
    NvramTimeOut = gWifiSetupVar.ConnectTimeout;
    NvramMaxRetry = gWifiSetupVar.MaxRetry;

    gWifiSetupVar.AutoConnectSupport = HiiWifiSetupVar.AutoConnectSupport;
    gWifiSetupVar.ConnectTimeout = HiiWifiSetupVar.ConnectTimeout;
    gWifiSetupVar.MaxRetry = HiiWifiSetupVar.MaxRetry;
    gWifiSetupVar.EapMethod = HiiWifiSetupVar.EapMethod;
    gWifiSetupVar.EapPhase2Auth = HiiWifiSetupVar.EapPhase2Auth;

    HiiSetBrowserData (
        &gSetupGuid,
        WIFI_SETUP_VARIABLE_NAME,
        sizeof (WIFI_SETUP_CONFIGURATION),
        (UINT8 *) &gWifiSetupVar,
        NULL
        );

    gWifiSetupVar.AutoConnectSupport = NvramAutoConnectSupport;
    gWifiSetupVar.ConnectTimeout = NvramTimeOut;
    gWifiSetupVar.MaxRetry = NvramMaxRetry;

}

/**
    Set the flag of the user control.

    @param[in]  UserControl  User control.

    @retval EFI_SUCCESS  Set up successfully.
    @retval Other        Failed to set up user control.

**/
STATIC
EFI_STATUS
WifiSetupSwitchUserControl (
    BOOLEAN UserControl
    )
{

    return gAmiWifiManager->SetConfigData (
            gAmiWifiManager,
            AmiWifiManagerDataTypeWifiUserControl,
            &UserControl,
            sizeof (BOOLEAN)
            );
}

/**
    Set the no connection message to current connection state.

    @param  None

    @retval EFI_SUCCESS      Complete.
    @retval EFI_DEVICE_ERROR Get clear string Failed.

**/
STATIC
EFI_STATUS
SetNoConnectionMsg (
    VOID
    )
{
    CHAR16 *ClearState = NULL;

    ClearState = WifiSetupHiiGetString (
        gWifiHiiHandle,
        gStrTokenWifiSetup[StrTokenClearStateMessage],
        NULL
        );
    if (ClearState == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Get clear string Failed\n", __FUNCTION__);
        return EFI_DEVICE_ERROR;
    }

    HiiSetString (
        gWifiHiiHandle,
        gStrTokenWifiSetup[StrTokenCurrentConnectState],
        ClearState,
        NULL
        );

    FreePool (ClearState);

    return EFI_SUCCESS;
}

/**
    Clear Setup display for current connection State.

    @param  None

    @retval EFI_SUCCESS Complete.
    @retval Other       Fail to clear connection.

**/
STATIC
EFI_STATUS
ClearConnectionState (
    VOID
    )
{

    // Disconnect success, clear current connection
    if (EFI_ERROR (SetNoConnectionMsg ())) {
        return EFI_DEVICE_ERROR;
    }

    WifiSetupResetCurrentConnectTitle (gWifiHiiHandle);

    // Clear connection information
    gConnectState = WIFI_CONNECT_STATE_INIT;

    if (WIFI_REMEMBER_LAST_CONNECTION == 0) {
        WifiCfgDelete (WIFI_SETUP_RECENT_CONNECT_INFO_VARIABLE_NAME);
    }

    if (gProperty != NULL) {
        FreePool (gProperty);
        gProperty = NULL;
    }

    if (gCurConnectIdx != -1) {
        gWifiSetupVar.ValidList[gCurConnectIdx] = TRUE;
    }

    WifiSetupBrowserUpdate ();

    return EFI_SUCCESS;
}

/**
    Callback function to clear connection state in Setup.

    @param[in]  Event The signaled event.
    @param[in]  Data  Context of the callback event.

    @retval None

**/
VOID
EFIAPI
WifiDisconnectNetworkNotify (
    IN  EFI_EVENT  Event,
    IN  VOID       *Data
    )
{
    EFI_80211_DISCONNECT_NETWORK_TOKEN *Token = NULL;

    if (Data == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Error - No Data\n", __FUNCTION__);
        return;
    }

    Token = (EFI_80211_DISCONNECT_NETWORK_TOKEN *) Data;

    if (EFI_ERROR (Token->Status)) {
        WIFI_DEBUG (
            DEBUG_ERROR,
            "[%a] Disconnect fail (%r)\n",
            __FUNCTION__, Token->Status
            );
        return;
    }

    ClearConnectionState();

    gBS->CloseEvent (Event);
}

/**
    Sends a disconnection request for current connection.

    @param  ShowProgressBox  Indicates whether the Setup shows the progress box.

    @retval EFI_SUCCESS The operation started successfully.
    @retval Other       Disconnection failed.

**/
STATIC
EFI_STATUS
SendDisconnectionRequest (
    IN BOOLEAN ShowProgressBox
    )
{
    EFI_STATUS Status;
    EFI_80211_DISCONNECT_NETWORK_TOKEN *Token = NULL;
    CHAR16 *Title = NULL;
    CHAR16 *Msg   = NULL;

    Status = CheckAndGetWifiManagerProtocol ();
    if (EFI_ERROR (Status)) {
        return Status; 
    }

    if (ShowProgressBox) {
        // String of Title
        Title = WifiSetupHiiGetString (
            gWifiHiiHandle,
            gStrTokenWifiSetup[StrTokenDisconnectActionTitle],
            NULL
            );
        if (Title == NULL) {
            WIFI_DEBUG (DEBUG_ERROR, "[%a] Get Title Failed\n", __FUNCTION__);
            Status = EFI_INVALID_PARAMETER;
            goto EXIT;
        }

        Msg = WifiSetupHiiGetString (
            gWifiHiiHandle,
            gStrTokenWifiSetup[StrTokenDisconnectMessage],
            NULL
            );
        if (Msg == NULL) {
            WIFI_DEBUG (DEBUG_ERROR, "[%a] Get Msg Failed\n", __FUNCTION__);
            Status = EFI_INVALID_PARAMETER;
            goto EXIT;
        }
    }

    Token = (EFI_80211_DISCONNECT_NETWORK_TOKEN *)
        AllocateZeroPool (sizeof (EFI_80211_DISCONNECT_NETWORK_TOKEN));
    if (Token == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] AllocatePool Fail\n", __FUNCTION__);
        Status = EFI_OUT_OF_RESOURCES;
        goto EXIT;
    }

    Status = gBS->CreateEvent (
        EVT_NOTIFY_SIGNAL,
        TPL_CALLBACK,
        WifiDisconnectNetworkNotify,
        Token,
        &Token->Event
        );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (
            DEBUG_ERROR,
            "[%a] Create DisconnectNetwork Event %r\n",
            __FUNCTION__, Status
            );
        goto EXIT;
    }

    Token->Status = EFI_NOT_READY;

    Status = gAmiWifiManager->EfiWifi2Protocol->DisconnectNetwork (
                gAmiWifiManager->EfiWifi2Protocol,
                Token
                );

    if (!EFI_ERROR (Status)) {
        // Wait for disconnecting finish.
        WifiSetupOperatingProgressBox (&Token->Status, Title, Msg, WIFI_PROCESSING_CHECK_TIMEOUT, ShowProgressBox);
        Status = Token->Status;
    }

    if (EFI_ERROR (Status)) {
        if (Status == EFI_NOT_FOUND) {
            Status = ClearConnectionState ();
        } else {
            WIFI_DEBUG (DEBUG_ERROR, "[%a] Disconnect %r\n", __FUNCTION__, Status);
        }
    }

EXIT:
    if (ShowProgressBox) {
        if (Title != NULL) {
            FreePool (Title);
        }
        if (Msg != NULL) {
            FreePool (Msg);
        }
    }

    if (Token != NULL) {
        if (Token->Event != NULL) {
            gBS->CloseEvent (Token->Event);
        }
        FreePool (Token);
    }

    return Status;
}

/**
    This feature checks if the device is in operation and
    waits for its operation to complete. If the connection status
    is successful, the disconnection procedure will be executed.
    It will return if waiting for timeout.

    @param  None

    @retval EFI_SUCCESS   The device finishes the operation.
    @retval EFI_NOT_READY The device operation timed out.
    @retval others        The device operation failed.

**/
STATIC
EFI_STATUS
WifiSetupDeviceCheckProgressBox (
    VOID
    )
{
    EFI_STATUS Status  = EFI_SUCCESS;
    AMI_POST_MGR_KEY  OutKey;
    VOID   *DisplayHandle;
    CHAR16 *Title      = NULL;
    CHAR16 *Msg        = NULL;
    UINTN  PercentNum  = 0;
    UINTN  TimeCount   = 0;

    if (
         (gConnectState != WIFI_CONNECT_STATE_SCANNING)   &&
         (gConnectState != WIFI_CONNECT_STATE_CONNECTING) &&
         (gConnectState != WIFI_CONNECT_STATE_SUCCESS)
       ) {
        Status = EFI_SUCCESS;
        goto EXIT;
    }

    // String of Title "Device Status Check"
    Title = WifiSetupHiiGetString (
        gWifiHiiHandle,
        gStrTokenWifiSetup[StrTokenCheckDeviceTitle],
        NULL
        );
    if (Title == NULL) {
        Status = EFI_INVALID_PARAMETER;
        goto EXIT;
    }

    // String of Message "Checking..."
    Msg = WifiSetupHiiGetString (
        gWifiHiiHandle,
        gStrTokenWifiSetup[StrTokenCheckDeviceMessage],
        NULL
        );
    if (Msg == NULL) {
        Status = EFI_INVALID_PARAMETER;
        goto EXIT;
    }

    SetProgress (AMI_PROGRESS_BOX_INIT, Title, Msg, PercentNum, &DisplayHandle, &OutKey);

    do {
        if (!EFI_ERROR (gBS->CheckEvent (gTimerTickEvent))) {
            PercentNum = (TimeCount * 100) / WIFI_PROCESSING_CHECK_TIMEOUT;
            if (gConnectState == WIFI_CONNECT_STATE_SUCCESS) {
                Status = SendDisconnectionRequest (FALSE);
                if (EFI_ERROR (Status)) {
                    SetProgress (AMI_PROGRESS_BOX_CLOSE, Title, NULL, 0, &DisplayHandle, &OutKey);
                    DisplayInfoMsgBox (
                        gWifiHiiHandle,
                        gStrTokenWifiSetup[StrTokenDisconnectActionTitle],
                        gStrTokenWifiSetup[StrTokenClearConnectionErrorMessage],
                        0
                        );
                    goto EXIT;
                }
                break;
            } else if (TimeCount++ >= WIFI_PROCESSING_CHECK_TIMEOUT) {
                Status = EFI_NOT_READY;
                gConnectState = WIFI_CONNECT_STATE_BUSY;
                break;
            }
            SetProgress (AMI_PROGRESS_BOX_UPDATE, Title, Msg, PercentNum, &DisplayHandle, &OutKey);
        }
    } while (
              (gConnectState == WIFI_CONNECT_STATE_SCANNING)   || \
              (gConnectState == WIFI_CONNECT_STATE_CONNECTING) || \
              (gConnectState == WIFI_CONNECT_STATE_SUCCESS)
            );

    SetProgress (AMI_PROGRESS_BOX_UPDATE, Title, Msg, 100, &DisplayHandle, &OutKey);
    SetProgress (AMI_PROGRESS_BOX_CLOSE, Title, NULL, 0, &DisplayHandle, &OutKey);

EXIT:
    // Free the strings which are allocated using AllocatePool() by HiiGetString().
    if (Title != NULL) {
        FreePool (Title);
    }
    if (Msg != NULL) {
        FreePool (Msg);
    }

    return Status;
}

/**
    Get password from user input and use EfiSupplicantProtocol to set the password data.

    @param[in]  HiiHandle  Handle of corresponding HII package list.
    @param[in]  SSId       Which SSId for setting.

    @retval EFI_SUCCESS  Complete.
    @retval Other        Fail to set password.

**/
STATIC
EFI_STATUS
GetAndSetPasswordData (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  EFI_80211_SSID  *SSId
    )
{
    EFI_STATUS                 Status;
    CHAR16                     UserInputtedPassword[MAX_USER_PASSWORD_SIZE];
    CHAR8                      Password[MAX_USER_PASSWORD_SIZE];
    UINTN                      PasswordSize    = 0;
    TEXT_INPUT_TEMPLATE        PasswordText[1] =
        {
            { 0, MAX_USER_PASSWORD_LENGTH, TSE_FILTER_KEY_NULL, TRUE, NULL }
        };

    if ((HiiHandle == NULL) || (SSId == NULL)) {
        return EFI_INVALID_PARAMETER;
    }

    ZeroMem (UserInputtedPassword, sizeof (UserInputtedPassword));
    ZeroMem (Password, sizeof (Password));

    Status = CheckAndGetWifiManagerProtocol ();
    if (EFI_ERROR (Status)) {
        return Status;
    }

    Status = CheckAmiPostManagerProtocol ();
    if (EFI_ERROR (Status)) {
        return Status;
    }

    PasswordText[0].Value = UserInputtedPassword;
    Status = gAmiPostMgr->DisplayTextBox (
        HiiHandle,
        gStrTokenWifiSetup[StrTokenPasswordTitle],
        PasswordText,
        1,
        NULL
        );

    WIFI_DEBUG (
        DEBUG_INFO,
        "[%a] Password from input (%s) %r\n",
        __FUNCTION__, PasswordText[0].Value, Status
        );

    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Get Password %r\n", __FUNCTION__, Status);
        goto EXIT;
    }
    if (!StrLen (UserInputtedPassword)) { // password is empty
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenConnectTitle],
            gStrTokenWifiSetup[StrTokenPasswordEmptyMessage],
            0
            );
        return EFI_INVALID_PARAMETER;
    }

    Status = gAmiWifiManager->EfiSupplicantProtocol->SetData (
                gAmiWifiManager->EfiSupplicantProtocol,
                EfiSupplicant80211TargetSSIDName,
                (VOID *)SSId,
                sizeof (EFI_80211_SSID)
                );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (
            DEBUG_ERROR,
            "[%a] SetData() TargetSSIDName %r\n",
            __FUNCTION__, Status
            );
      goto EXIT;
    }

    UnicodeStrToAsciiStrS (UserInputtedPassword, Password, MAX_USER_PASSWORD_SIZE);
    PasswordSize = AsciiStrSize (Password);

    WIFI_DEBUG (
        DEBUG_INFO,
        "[%a] Convert Password to Asciistr (%a) Size (%d) \n",
        __FUNCTION__, Password, PasswordSize
        );

    Status = gAmiWifiManager->EfiSupplicantProtocol->SetData (
                gAmiWifiManager->EfiSupplicantProtocol,
                EfiSupplicant80211PskPassword,
                Password,
                PasswordSize
                );
    if (!EFI_ERROR (Status)) {
        ZeroMem (gProperty->Data.Wpa2Psk.Password, MAX_USER_PASSWORD_SIZE);
        CopyMem (gProperty->Data.Wpa2Psk.Password, Password, PasswordSize);

        gProperty->Hdr.BufSize = (UINT32)SIZE_PADDING (sizeof (WIFI_PROPERTY_DATA_WPA2_PSK), 4);
        gProperty->Hdr.Checksum = CalculateSum32 ((UINT32 *)gProperty->Data.BufAddr, (UINTN)gProperty->Hdr.BufSize);
    }

EXIT:

    if (EFI_ERROR (Status)) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenConnectTitle],
            gStrTokenWifiSetup[StrTokenPasswordSetFaildMessage],
            0
            );
    }

    return Status;
}

/**
    To compare if the EAP method is in the supported method list.

    @param[in]  EapMethodCount Indicates the number of suite selectors that are
                               contained in the supported suite list.
    @param[in]  EapMethod      The EAP method to be compared.
    @param[in]  EapMethodList  A array of the supported list.

    @retval EFI_SUCCESS     This EAP method is supported.
    @retval EFI_UNSUPPORTED This EAP method is unsupported.

**/
STATIC
EFI_STATUS
WifiSetupCompareEapMethod (
    IN UINTN        EapMethodCount,
    IN EFI_EAP_TYPE EapMethod,
    IN EFI_EAP_TYPE *EapMethodList
    )
{
    UINT16 SupportedIndex;

    if (EapMethodList == NULL) {
        return EFI_UNSUPPORTED;
    }

    for (SupportedIndex = 0; SupportedIndex < EapMethodCount; SupportedIndex++) {
        if (EapMethodList[SupportedIndex] == EapMethod) {
            return EFI_SUCCESS;
        }
    }
    return EFI_UNSUPPORTED;
}

/**
    Get EAP configuration from WIFI_PROPERTY and use EfiSupplicantProtocol to set the configuration.

    @param[in]  HiiHandle  Handle of corresponding HII package list.
    @param[in]  Property   Wifi property information.

    @retval EFI_SUCCESS  Complete.
    @retval Other        Fail to set configuration.

**/
STATIC
EFI_STATUS
SetEapConfig (
    IN  EFI_HII_HANDLE   HiiHandle,
    IN  WIFI_PROPERTY    *Property
    )
{
    EFI_STATUS Status;
    UINTN TableCount;
    UINTN EapMethodIndex;

    AMI_WIFI_EAP_CONFIG_TABLE AmiWifiSetEapConfigTable[] = 
    {
        {WIFI_EAP_METHOD_TLS,  WifiSetEapTlsMethod},
        {WIFI_EAP_METHOD_TTLS, WifiSetEapTtlsPeapMethod},
        {WIFI_EAP_METHOD_PEAP, WifiSetEapTtlsPeapMethod}
    };

    if (gAmiWifiManager->EfiEapConfigProtocol == NULL) {
        return EFI_UNSUPPORTED;
    }

    // Confirm that this EAP method is in the support list.
    Status = WifiSetupCompareEapMethod (
                gSupportedAuthTypes.EfiEapMethodCount,
                Property->Data.CommonEap.EapMethod,
                gSupportedAuthTypes.EfiEapMethodList
                );
    if (EFI_ERROR (Status)) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenConnectTitle],
            gStrTokenWifiSetup[StrTokenEapMethodUnsupported],
            0
            );
        return Status;
    }

    Status = gAmiWifiManager->EfiEapConfigProtocol->SetData (
                gAmiWifiManager->EfiEapConfigProtocol,
                EFI_EAP_TYPE_ATTRIBUTE,
                EfiEapConfigEapAuthMethod,
               (VOID *) &Property->Data.CommonEap.EapMethod,
               sizeof (Property->Data.CommonEap.EapMethod)
               );
    if (EFI_ERROR(Status)) {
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
        /* WifiDataDump (DEBUG_INFO, Property->Data.CommonEap.Id, AsciiStrLen (Property->Data.CommonEap.Id)); */
        if (EFI_ERROR (Status)) {
            return Status;
        }
    } else if (Property->Data.CommonEap.EapMethod != WIFI_EAP_METHOD_TLS) {
        return EFI_INVALID_PARAMETER;
    }

    TableCount = sizeof (AmiWifiSetEapConfigTable) / sizeof (AMI_WIFI_EAP_CONFIG_TABLE);

    for (EapMethodIndex = 0; EapMethodIndex < TableCount; EapMethodIndex++) {
        if (AmiWifiSetEapConfigTable[EapMethodIndex].EapMethod == gWifiSetupVar.EapMethod) {
            Status = AmiWifiSetEapConfigTable[EapMethodIndex].SetEapMethod (
                        gAmiWifiManager->EfiEapConfigProtocol,
                        Property
                        );
            break;
        } else {
            Status = EFI_NOT_FOUND;
        }
    }

    return Status;
}

/**
    Get the Wi-Fi Setup string from user input.

    @param[in]  HiiHandle  Handle of corresponding HII package list.
    @param[in]  String     The pointer to the string.
    @param[in]  Hidden     Indicates whether the Setup replaces the string with asterisks.

    @retval EFI_SUCCESS  Complete.
    @retval Other        Fail to set configuration.

**/
STATIC
EFI_STATUS
GetWifiSetupString (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  CHAR16          *String,
    IN  BOOLEAN         Hidden
    )
{
    EFI_STATUS                  Status;
    TEXT_INPUT_TEMPLATE         DataText[1]    =
        {
            { 0, MAX_USER_PASSWORD_LENGTH, TSE_FILTER_KEY_NULL, TRUE, NULL }
        };

    if (HiiHandle == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    Status = CheckAmiPostManagerProtocol ();
    if (EFI_ERROR (Status)) {
        return Status;
    }

    DataText[0].Hidden = Hidden;
    DataText[0].Value = String;
    Status = gAmiPostMgr->DisplayTextBox (
        HiiHandle,
        (!DataText[0].Hidden)? \
        gStrTokenWifiSetup[StrTokenEapEnterIdentityTitle]: gStrTokenWifiSetup[StrTokenPasswordTitle],
        DataText,
        1,
        NULL
        );

    WIFI_DEBUG (
        DEBUG_INFO,
        "[%a] String from input (%s) %r\n",
        __FUNCTION__, DataText[0].Value, Status
        );

    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        return Status;
    }
    if (!StrLen (DataText[0].Value)) { // Input is empty
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenEapErrorTitle],
            (!DataText[0].Hidden)? \
            gStrTokenWifiSetup[StrTokenEapIdentityEmptyMessage] : gStrTokenWifiSetup[StrTokenPasswordEmptyMessage],
            0
            );
    }

    return Status;
}

/**
    Clean up the allocated buffer of the EAP file information.

    @param[in]  EapFileInfo Wifi EAP file information.

    @retval None

**/
STATIC
VOID
WifiFreeEapFileBuffer (
    IN WIFI_SETUP_EAP_FILE_INFO *EapFileInfo
    )
{
    if (EapFileInfo == NULL) {
        return;
    }

    if (EapFileInfo->File != NULL) {
        FreePool (EapFileInfo->File);
        EapFileInfo->File = NULL;
    }
    if (EapFileInfo->FileName != NULL) {
        FreePool (EapFileInfo->FileName);
        EapFileInfo->FileName = NULL;
    }
    EapFileInfo->FileSize = 0;
}

/**
    Callback function to list APs in Setup.

    @param[in]  Event The signaled event.
    @param[in]  Data  Context of the callback event.

    @retval None

**/
VOID
EFIAPI
WifiScanNetworkNotify (
    IN  EFI_EVENT  Event,
    IN  VOID       *Data
    )
{
    EFI_STATUS Status;
    EFI_80211_GET_NETWORKS_TOKEN    *Token      = NULL;
    UINTN                           Index       = 0;
    UINTN                           Count       = 0;
    CHAR16                          EncryptTypeString[0x100];
    CHAR16                          HiiString[MAX_MESSAGE_SIZE];
    CHAR8                           SsidString[MAX_SSID_SIZE];

    // Clear Setup Browser
    for (Index = 0; Index < MAX_VALID_NODES_COUNT; Index++) {
        gWifiSetupVar.ValidList[Index]      = FALSE;
        gWifiSetupVar.SupportList[Index]    = FALSE;
    }

    // Clear Scan Data for re-scan
    if (gScannedList != NULL) {
        FreePool (gScannedList);
        gScannedList = NULL;
        gScannedListCount = 0;
    }

    if (Data == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Error - No Data\n", __FUNCTION__);
        WifiSetupBrowserUpdate ();
        return;
    }

    Token = (EFI_80211_GET_NETWORKS_TOKEN *) Data;
    if (EFI_ERROR (Token->Status)) {
        WIFI_DEBUG (
            DEBUG_ERROR,
            "[%a] GetNetwork Error %r\n",
            __FUNCTION__, Token->Status
            );
        WifiSetupBrowserUpdate ();
        return;
    }

    gConnectState = WIFI_CONNECT_STATE_INIT;

    if (Token->Result == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Error - No Scan Result Data\n", __FUNCTION__);
        WifiSetupBrowserUpdate ();
        return;
    }

    WifiSortSsidScanList (Token->Result);

    Count = (Token->Result->NumOfNetworkDesc) > MAX_VALID_NODES_COUNT ?
        MAX_VALID_NODES_COUNT:(Token->Result->NumOfNetworkDesc);
    if (Count == 0) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Error - AP NOT Found\n", __FUNCTION__);
        WifiSetupBrowserUpdate ();
        return;
    }

    gScannedList = (WIFI_SCANNED_INFO *)
        AllocateZeroPool (Count * sizeof (WIFI_SCANNED_INFO));
    if (gScannedList == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] AllocatePool Fail\n", __FUNCTION__);
        return;
    }
    Count = WifiStoreScanDescData (
        gScannedList,
        Token->Result->NetworkDesc,
        Token->Result->NumOfNetworkDesc
        );

    for (Index = 0; Index < Count; Index++) {

        ZeroMem (EncryptTypeString, sizeof (EncryptTypeString));
        AddSsidNullTerminator (
                (CHAR8 *)DESC_SSID_STR (gScannedList[Index].Desc),
                DESC_SSID_LEN (gScannedList[Index].Desc),
                SsidString
                );

        WIFI_DEBUG (
            DEBUG_INFO,
            "[%a] DescInfo[%d] = %a / %d%% \n",
            __FUNCTION__,
            Index,
            SsidString,
            DESC_QUALITY (gScannedList[Index].Desc)
            );

        Status = WifiCheckEncryptType (&gScannedList[Index], &gSupportedAuthTypes);
        if (
             EFI_ERROR (Status) ||
             (gScannedList[Index].EncryptType == EncryptTypeUnsupported) ||
             (gScannedList[Index].EncryptType == EncryptTypeWpa1Enterprise)
           ) {
            gWifiSetupVar.SupportList[Index] = FALSE;
        } else {
            gWifiSetupVar.SupportList[Index] = TRUE;
        }

        switch (gScannedList[Index].EncryptType) {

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

        ZeroMem (HiiString, sizeof (HiiString));
        if (DESC_SSID_LEN (gScannedList[Index].Desc) > MAX_DISPLAY_SSID_LEN) {
            CHAR8 ShortSsidString[MAX_DISPLAY_SSID_SIZE];

            ZeroMem (ShortSsidString, sizeof (ShortSsidString));
            CopyMem (ShortSsidString, SsidString, MAX_DISPLAY_SSID_LEN);

            UnicodeSPrint (
                HiiString,
                sizeof (HiiString),
                L"%-1a%-20a.. [%3d%%] %15s",
                L"",
                ShortSsidString,
                DESC_QUALITY (gScannedList[Index].Desc),
                EncryptTypeString
                );
            HiiSetString (gWifiHiiHandle, gStrTokenWifiValidList[Index], HiiString, NULL);

        } else {
            UnicodeSPrint (
                HiiString,
                sizeof (HiiString),
                L"%-1a%-22a [%3d%%] %15s",
                L"",
                SsidString,
                DESC_QUALITY (gScannedList[Index].Desc),
                EncryptTypeString
                );
            HiiSetString (gWifiHiiHandle, gStrTokenWifiValidList[Index], HiiString, NULL);
        }

        gWifiSetupVar.ValidList[Index] = TRUE;
    }

    gScannedListCount = Count;
    WifiSetupBrowserUpdate ();
    gBS->CloseEvent (Event);
}

/**
    Start to survey Wi-Fi network for finding Wi-Fi nodes.

    @param[in]  HiiHandle HII handle of formset.
    @param[in]  Class     Class of formset.
    @param[in]  SubClass  Subclass of formset.
    @param[in]  Key       Id of setup control.

    @retval None

**/
VOID
EFIAPI
WifiScanCallbackImpl (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          Class,
    IN  UINT16          SubClass,
    IN  UINT16          Key
    )
{
    EFI_STATUS          Status;
    CHAR16              *Title         = NULL;
    CHAR16              *Msg           = NULL;
    BOOLEAN             ScanErrorMsg   = FALSE;

#if (WIFI_NETWORK_STACK_CHECK == 1)
    Status = AmiNetworkStackCheck ();
    if (Status == EFI_NOT_FOUND){
        return;
    } else if (Status == EFI_NOT_READY) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenScanTitle],
            gStrTokenWifiSetup[StrTokenNetworkStackDisableWarn],
            0
            );
        return;
    }
#endif

    HiiSetString (
        gWifiHiiHandle,
        gStrTokenWifiSetup[StrTokenScanList],
        L" ",
        NULL
        );

    // To free the GetNetworkToken allocated by the last scan. 
    if (gGetNetworkToken != NULL) {
        WifiFreeGetNetworksToken (gGetNetworkToken);
        gGetNetworkToken = NULL;
    }

    Status = CheckAndGetWifiManagerProtocol ();
    if (EFI_ERROR (Status)) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenScanTitle],
            gStrTokenWifiSetup[StrTokenNoDeviceMessage],
            0
            );
        return;
    } else if (gConnectState == WIFI_CONNECT_STATE_BUSY) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenScanTitle],
            gStrTokenWifiSetup[StrTokenDeviceBusyMessage],
            0
            );
        return;
    }

    Status = WifiSetupSwitchUserControl (TRUE);
    if (EFI_ERROR (Status)) {
        ScanErrorMsg = TRUE;
        goto EXIT;
    }

    // Clear connection before re-scan
    if (gConnectState == WIFI_CONNECT_STATE_SUCCESS) {
        if (DisplayInfoMsgCheckBox (
                 HiiHandle,
                 gStrTokenWifiSetup[StrTokenScanTitle],
                 gStrTokenWifiSetup[StrTokenConnectingAndRetryMessage],
                 NULL
                 )
            ) {
            goto EXIT;
        }
        Status = SendDisconnectionRequest (TRUE);
        if (EFI_ERROR (Status)) {
            DisplayInfoMsgBox (
                HiiHandle,
                gStrTokenWifiSetup[StrTokenDisconnectActionTitle],
                gStrTokenWifiSetup[StrTokenClearConnectionErrorMessage],
                0
                );
            goto EXIT;
        }
    }

    if (gProperty != NULL) {
        FreePool (gProperty);
        gProperty = NULL;
    }

    Status = SetNoConnectionMsg ();
    if (EFI_ERROR (Status)) {
        ScanErrorMsg = TRUE;
        goto EXIT;
    }

    WifiSetupResetCurrentConnectTitle (gWifiHiiHandle);

    // Checking device status.
    Status = WifiSetupDeviceCheckProgressBox ();
    if (Status == EFI_NOT_READY) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenScanTitle],
            gStrTokenWifiSetup[StrTokenDeviceBusyMessage],
            0
            );
        goto EXIT;
    } else if (EFI_ERROR (Status)) {
        ScanErrorMsg = TRUE;
        goto EXIT;
    }

    gGetNetworkToken = (EFI_80211_GET_NETWORKS_TOKEN *)
        AllocateZeroPool (sizeof (EFI_80211_GET_NETWORKS_TOKEN));
    if (gGetNetworkToken == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] AllocatePool Fail\n", __FUNCTION__);
        ScanErrorMsg = TRUE;
        goto EXIT;
    }

    gGetNetworkToken->Data = (EFI_80211_GET_NETWORKS_DATA *)
        AllocateZeroPool (sizeof (EFI_80211_GET_NETWORKS_DATA));
    if (gGetNetworkToken->Data == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] AllocatePool Fail\n", __FUNCTION__);
        ScanErrorMsg = TRUE;
        goto EXIT;
    }

    gGetNetworkToken->Data->NumOfSSID = 0;
    gGetNetworkToken->Status = EFI_NOT_READY;

    Status = gBS->CreateEvent (
        EVT_NOTIFY_SIGNAL,
        TPL_CALLBACK,
        WifiScanNetworkNotify,
        gGetNetworkToken,
        &gGetNetworkToken->Event
        );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (
            DEBUG_ERROR,
            "[%a] Create GetNetworks Event %r\n",
            __FUNCTION__, Status
            );
        ScanErrorMsg = TRUE;
        goto EXIT;
    }

    // String of Title "Scan Wi-Fi Nodes"
    Title = WifiSetupHiiGetString (
        gWifiHiiHandle,
        gStrTokenWifiSetup[StrTokenScanTitle],
        NULL
        );
    if (Title == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Get Title Failed\n", __FUNCTION__);
        ScanErrorMsg = TRUE;
        goto EXIT;
    }

    // String of Message "Scanning..."
    Msg = WifiSetupHiiGetString (
        gWifiHiiHandle,
        gStrTokenWifiSetup[StrTokenScanMessage],
        NULL
        );
    if (Msg == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Get Msg Failed\n", __FUNCTION__);
        ScanErrorMsg = TRUE;
        goto EXIT;
    }

    Status = gAmiWifiManager->EfiWifi2Protocol->GetNetworks (
                gAmiWifiManager->EfiWifi2Protocol,
                gGetNetworkToken
                );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR,"[%a] Scan %r\n", __FUNCTION__, Status);
        ScanErrorMsg = TRUE;
        goto EXIT;
    }

    // Wait for scanning finish.
    WifiSetupOperatingProgressBox (&gGetNetworkToken->Status, Title, Msg, WIFI_PROCESSING_CHECK_TIMEOUT, TRUE);

    if (gGetNetworkToken->Status == EFI_NOT_FOUND) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenScanTitle],
            gStrTokenWifiSetup[StrTokenNoApMessage],
            0
            );
    } else if (gGetNetworkToken->Status == EFI_NOT_READY) {
        WIFI_DEBUG (DEBUG_ERROR,"[%a] Scan Protocol %r\n", __FUNCTION__, Status);
        gConnectState = WIFI_CONNECT_STATE_BUSY;
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenScanTitle],
            gStrTokenWifiSetup[StrTokenOperationTimeoutMessage],
            0
            );
    } else if (EFI_ERROR (gGetNetworkToken->Status)) {
        WIFI_DEBUG (DEBUG_ERROR,"[%a] Scan Protocol %r\n", __FUNCTION__, Status);
        ScanErrorMsg = TRUE;
    } else { // Success
        HiiSetString (
            gWifiHiiHandle,
            gStrTokenWifiSetup[StrTokenScanList],
            gStrScanList,
            NULL
            );
    }

EXIT:
    // Free the strings which are allocated using AllocatePool() by HiiGetString().
    if (Title != NULL) {
        FreePool (Title);
    }
    if (Msg != NULL) {
        FreePool (Msg);
    }

    WifiSetupSwitchUserControl (FALSE);
    WifiSetupBrowserUpdate ();

    if (ScanErrorMsg) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenScanTitle],
            gStrTokenWifiSetup[StrTokenScanErrorMessage],
            0
            );
    }

    return;
}

/**
    Callback function to display current connection in Setup.

    @param[in]  Event The signaled event.
    @param[in]  Data  Context of the callback event.

    @retval None

**/
VOID
EFIAPI
WifiConnectNetworkNotify (
    IN  EFI_EVENT  Event,
    IN  VOID       *Data
    )
{
    EFI_80211_CONNECT_NETWORK_TOKEN *Token  = NULL;
    UINTN                           Index   = 0;
    CHAR16                          HiiString[MAX_MESSAGE_SIZE];
    CHAR8                           SsidString[MAX_SSID_SIZE];

    if (Data == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Error - No Data\n", __FUNCTION__);
        WifiSetupBrowserUpdate ();
        gBS->CloseEvent (Event);
        return;
    }

    if (gScannedList == NULL || gCurConnectIdx < 0) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] No Setup Data\n", __FUNCTION__);
        WifiSetupBrowserUpdate ();
        gBS->CloseEvent (Event);
        return;
    }

    Token = (EFI_80211_CONNECT_NETWORK_TOKEN *) Data;

    WIFI_DEBUG (
        DEBUG_INFO,
        "[%a] connect to AP (ssid=%a)\n",
        __FUNCTION__, NET_SSID_STR (Token->Data->Network)
        );

    if ((EFI_ERROR (Token->Status)) || (Token->ResultCode != ConnectSuccess)) {
        WIFI_DEBUG (
            DEBUG_ERROR,
            "[%a] Connect fail (%r)\n",
            __FUNCTION__, Token->Status
            );
        WifiSetupBrowserUpdate ();
        gBS->CloseEvent (Event);
        return;
    }

    // Restore the scanned APs list and refresh to Setup
    for (Index = 0; Index < gScannedListCount; Index++) {
        gWifiSetupVar.ValidList[Index] = 1;
    }

    // Suppress the connected AP that is displayed in scan list section
    gWifiSetupVar.ValidList[gCurConnectIdx] = 0;

    WifiSetupResetCurrentConnectTitle (gWifiHiiHandle);

    AddSsidNullTerminator (gProperty->Data.Common.SSID, EFI_MAX_SSID_LEN, SsidString);
    ZeroMem (HiiString, sizeof (HiiString));
    AsciiStrToUnicodeStrS (SsidString, HiiString, sizeof (HiiString));

    HiiSetString (
        gWifiHiiHandle,
        gStrTokenWifiSetup[StrTokenCurrentConnectState],
        HiiString,
        NULL
        );

    gConnectState = WIFI_CONNECT_STATE_SUCCESS;
    gAmiWifiManager->SetConfigData (
        gAmiWifiManager,
        AmiWifiManagerDataTypeWifiProperty,
        gProperty,
        gProperty->Hdr.BufSize + sizeof (WIFI_PROPERTY_HDR)
        );
    WifiCfgWrite (
            WIFI_SETUP_RECENT_CONNECT_INFO_VARIABLE_NAME,
            gProperty,
            gProperty->Hdr.BufSize + sizeof (WIFI_PROPERTY_HDR)
            );

    if (gProperty->Data.Common.EncryptType == EncryptTypeWpa2Enterprise) {
        ZeroMem (gEapInfo.EapId, sizeof (gEapInfo.EapId));
        ZeroMem (gEapInfo.EapPwd, sizeof (gEapInfo.EapPwd));
        ZeroMem (gEapInfo.PrivKeyPwd, sizeof (gEapInfo.PrivKeyPwd));
        WifiFreeEapFileBuffer (&gEapInfo.CaCertFileInfo);
        WifiFreeEapFileBuffer (&gEapInfo.ClientCertFileInfo);
        WifiFreeEapFileBuffer (&gEapInfo.PrivKeyFileInfo);
    }

    WifiSetupBrowserUpdate ();
    gBS->CloseEvent (Event);
}

/**
    Compose the Wifi WPA2-enterprise WIFI_PROPERTY.

    @param[in]  Property      Wifi property information.
    @param[in]  EapMethod     The EAP authentication method.
    @param[in]  EapPhase2Auth The EAP phase 2 authentication.
    @param[in]  EapInfoSet    Wifi EAP information set.

    @retval EFI_SUCCESS The Wifi property successfully composed.
    @retval Other       Fail to compose the Wifi property.

**/
STATIC
EFI_STATUS
WifiComposeEntProp (
    IN OUT   WIFI_PROPERTY          *Property,
    IN       UINT8                  EapMethod,
    IN       UINT8                  EapPhase2Auth,
    IN       WIFI_SETUP_EAP_INFO_SET *EapInfoSet
    )
{
    CHAR8 EapId[64];
    UINTN BufferSize;

    if ((EapInfoSet == NULL) || (Property == NULL)) {
        return EFI_INVALID_PARAMETER;
    }
    // Common Eap Info
    Property->Data.CommonEap.EapMethod = EapMethod;

    if (StrLen ((CHAR16 *)EapInfoSet->EapId) != 0) {
        ZeroMem (EapId, sizeof (EapId));
        UnicodeStrToAsciiStrS ((CHAR16 *)EapInfoSet->EapId, EapId, 64);
        CopyMem (Property->Data.CommonEap.Id, EapId, AsciiStrSize (EapId));
    } else if (EapMethod != WIFI_EAP_METHOD_TLS) {
        return EFI_INVALID_PARAMETER;
    }

    if (EapMethod == WIFI_EAP_METHOD_TLS) {
        CHAR8 EapPrivKeyPwd[64];

        if (
             EapInfoSet->CaCertFileInfo.File == NULL || \
             EapInfoSet->ClientCertFileInfo.File == NULL || \
             EapInfoSet->PrivKeyFileInfo.File == NULL
           ) {
            return EFI_INVALID_PARAMETER;
        }

        // Ca Cert
        Property->Data.Wpa2EntTls.FileSizeCaCert = (UINT32)EapInfoSet->CaCertFileInfo.FileSize;
        CopyMem (
            Property->Data.Wpa2EntTls.Files,
            EapInfoSet->CaCertFileInfo.File,
            EapInfoSet->CaCertFileInfo.FileSize
            );
        // Client Cert
        Property->Data.Wpa2EntTls.FileSizeClientCert = (UINT32)EapInfoSet->ClientCertFileInfo.FileSize;
        CopyMem (
            Property->Data.Wpa2EntTls.Files + EapInfoSet->CaCertFileInfo.FileSize,
            EapInfoSet->ClientCertFileInfo.File,
            EapInfoSet->ClientCertFileInfo.FileSize
            );
        // Client PrivKey File
        Property->Data.Wpa2EntTls.FileSizeClientKey = (UINT32)EapInfoSet->PrivKeyFileInfo.FileSize;
        CopyMem (
            Property->Data.Wpa2EntTls.Files + EapInfoSet->CaCertFileInfo.FileSize + EapInfoSet->ClientCertFileInfo.FileSize,
            EapInfoSet->PrivKeyFileInfo.File,
            EapInfoSet->PrivKeyFileInfo.FileSize
            );
        // PrivKey File Password
        if (StrLen ((CHAR16 *)EapInfoSet->PrivKeyPwd) != 0) {
            ZeroMem (EapPrivKeyPwd, sizeof (EapPrivKeyPwd));
            UnicodeStrToAsciiStrS ((CHAR16 *)EapInfoSet->PrivKeyPwd, EapPrivKeyPwd, 64);
            CopyMem (Property->Data.Wpa2EntTls.PrivateKeyPassword, EapPrivKeyPwd, AsciiStrSize (EapPrivKeyPwd));
        }
        BufferSize = sizeof (WIFI_PROPERTY_DATA_WPA2_ENT_TLS) + \
                EapInfoSet->CaCertFileInfo.FileSize + \
                EapInfoSet->ClientCertFileInfo.FileSize + \
                EapInfoSet->PrivKeyFileInfo.FileSize;

    } else if (EapMethod == WIFI_EAP_METHOD_TTLS) {
        CHAR8 EapPwd[64];
        // EAP Password
        Property->Data.Wpa2EntTtls.EapPhase2Auth = EapPhase2Auth;
        if (StrLen ((CHAR16 *)EapInfoSet->EapPwd) == 0) {
            return EFI_INVALID_PARAMETER;
        }
        ZeroMem (EapPwd, sizeof (EapPwd));
        UnicodeStrToAsciiStrS ((CHAR16 *)EapInfoSet->EapPwd, EapPwd, 64);
        CopyMem (Property->Data.Wpa2EntTtls.IdPassword, EapPwd, AsciiStrSize (EapPwd));

        // Ca Cert
        if (EapInfoSet->CaCertFileInfo.File != NULL) {
            Property->Data.Wpa2EntTtls.FileSizeCaCert = (UINT32)EapInfoSet->CaCertFileInfo.FileSize;
            CopyMem (
                Property->Data.Wpa2EntTtls.FileCaCert,
                EapInfoSet->CaCertFileInfo.File,
                EapInfoSet->CaCertFileInfo.FileSize
                );
        }
        BufferSize = sizeof (WIFI_PROPERTY_DATA_WPA2_ENT_TTLS) + EapInfoSet->CaCertFileInfo.FileSize;
    } else if (EapMethod == WIFI_EAP_METHOD_PEAP) {
        CHAR8 EapPwd[64];
        // EAP Password
        Property->Data.Wpa2EntPeap.EapPhase2Auth = EapPhase2Auth;
        if (StrLen ((CHAR16 *)EapInfoSet->EapPwd) == 0) {
            return EFI_INVALID_PARAMETER;
        }
        ZeroMem (EapPwd, sizeof (EapPwd));
        UnicodeStrToAsciiStrS ((CHAR16 *)EapInfoSet->EapPwd, EapPwd, 64);
        CopyMem (Property->Data.Wpa2EntPeap.IdPassword, EapPwd, AsciiStrSize (EapPwd));

        // Ca Cert
        if (EapInfoSet->CaCertFileInfo.File != NULL) {
            Property->Data.Wpa2EntPeap.FileSizeCaCert = (UINT32)EapInfoSet->CaCertFileInfo.FileSize;
            CopyMem (
                Property->Data.Wpa2EntPeap.FileCaCert,
                EapInfoSet->CaCertFileInfo.File,
                EapInfoSet->CaCertFileInfo.FileSize
                );
        }
        BufferSize = sizeof (WIFI_PROPERTY_DATA_WPA2_ENT_PEAP) + EapInfoSet->CaCertFileInfo.FileSize;
    } else {
        return EFI_INVALID_PARAMETER;
    }
    Property->Hdr.BufSize = (UINT32)SIZE_PADDING (BufferSize, 4);
    Property->Hdr.Checksum = CalculateSum32 ((UINT32 *)Property->Data.BufAddr, (UINTN)Property->Hdr.BufSize);

    return EFI_SUCCESS;
}

/**
    Connect to Wi-Fi Node.

    @param[in]  HiiHandle       HII handle of formset.
    @param[in]  Class           Class of formset.
    @param[in]  SubClass        Subclass of formset.
    @param[in]  ScannedListIdx  Index of scanned list.

    @retval None

**/
VOID
EFIAPI
WifiConnectCallbackImpl (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          Class,
    IN  UINT16          SubClass,
    IN  UINTN           ScannedListIdx
    )
{
    EFI_STATUS        Status;
    CHAR16            *Title      = NULL;
    CHAR16            *Msg        = NULL;
    CHAR16            HiiString[MAX_MESSAGE_SIZE];
    BOOLEAN           ConnectErrorMsg = FALSE;
    CHAR8 SsidString[MAX_SSID_SIZE];

    Status = CheckAndGetWifiManagerProtocol ();
    if (EFI_ERROR (Status)) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenConnectTitle],
            gStrTokenWifiSetup[StrTokenNoDeviceMessage],
            0
            );
        return;
    } else if (gConnectState == WIFI_CONNECT_STATE_BUSY) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenConnectTitle],
            gStrTokenWifiSetup[StrTokenDeviceBusyMessage],
            0
            );
        return;
    }

    Status = WifiSetupSwitchUserControl (TRUE);
    if (EFI_ERROR (Status)) {
        ConnectErrorMsg = TRUE;
        goto EXIT;
    }

    // Clear connection before connect to other AP
    if (gConnectState == WIFI_CONNECT_STATE_SUCCESS) {
        if (DisplayInfoMsgCheckBox (
                 HiiHandle,
                 gStrTokenWifiSetup[StrTokenConnectTitle],
                 gStrTokenWifiSetup[StrTokenConnectingAndRetryMessage],
                 NULL
                 )
            ) {
            goto EXIT;
        }
        Status = SendDisconnectionRequest (TRUE);
        if (EFI_ERROR (Status)) {
            DisplayInfoMsgBox (
                HiiHandle,
                gStrTokenWifiSetup[StrTokenDisconnectActionTitle],
                gStrTokenWifiSetup[StrTokenClearConnectionErrorMessage],
                0
                );
            goto EXIT;
        }
    }

    // Checking device status.
    Status = WifiSetupDeviceCheckProgressBox ();
    if (Status == EFI_NOT_READY) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenConnectTitle],
            gStrTokenWifiSetup[StrTokenDeviceBusyMessage],
            0
            );
        goto EXIT;
    } else if (EFI_ERROR (Status)) {
        ConnectErrorMsg = TRUE;
        goto EXIT;
    }

    if (gScannedList == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] No Setup Data\n", __FUNCTION__);
        ConnectErrorMsg = TRUE;
        goto EXIT;
    }

    //
    // Start to store the connected network data
    //
    ZeroMem (&gConnectToken, sizeof (EFI_80211_CONNECT_NETWORK_TOKEN));
    ZeroMem (&gConnectData, sizeof (EFI_80211_CONNECT_NETWORK_DATA));
    gConnectToken.Data = &gConnectData;
    gConnectToken.Data->FailureTimeout = gWifiSetupVar.ConnectTimeout;
    gConnectToken.Data->Network = &(DESC_NETWORK (gScannedList[ScannedListIdx].Desc));

    gCurConnectIdx = ScannedListIdx; // record current connection

    gProperty = (WIFI_PROPERTY *) AllocateZeroPool (WIFI_PROPERTY_MAX_SIZE);
    if (gProperty == NULL) {
        ConnectErrorMsg = TRUE;
        goto EXIT;
    }
    gProperty->Hdr.Signature = WIFI_PROPERTY_SIGNATURE;
    gProperty->Data.Common.EncryptType = (UINT8) gScannedList[gCurConnectIdx].EncryptType;

    AddSsidNullTerminator (
            (CHAR8 *)DESC_SSID_STR (gScannedList[gCurConnectIdx].Desc),
            DESC_SSID_LEN (gScannedList[gCurConnectIdx].Desc),
            SsidString
            );

    CopyMem (
        gProperty->Data.Common.SSID,
        SsidString,
        AsciiStrLen (SsidString)
        );

    // Check if need to set password or EAP configuration.
    switch (gScannedList[ScannedListIdx].EncryptType) {
        case EncryptTypeNone:
            WifiSetupBrowserUpdate ();
            gProperty->Hdr.BufSize = (UINT32)SIZE_PADDING (sizeof (WIFI_PROPERTY_DATA_OPEN), 4);
            gProperty->Hdr.Checksum = CalculateSum32 ((UINT32 *)gProperty->Data.BufAddr, (UINTN)gProperty->Hdr.BufSize);
            break;

        case EncryptTypeWep:
        case EncryptTypeWpa1Personal:
        case EncryptTypeWpa2Personal:
            Status = GetAndSetPasswordData (HiiHandle, &(DESC_SSID (gScannedList[ScannedListIdx].Desc)));
            if (EFI_ERROR (Status)) {
                goto EXIT;
            }
            break;

        case EncryptTypeWpa2Enterprise:
            WifiSetupBrowserUpdate();
            Status =  WifiComposeEntProp (
                        gProperty,
                        gWifiSetupVar.EapMethod,
                        gWifiSetupVar.EapPhase2Auth,
                        &gEapInfo
                        );
            if (EFI_ERROR (Status)) {
                DisplayInfoMsgBox (
                    HiiHandle,
                    gStrTokenWifiSetup[StrTokenConnectTitle],
                    gStrTokenWifiSetup[StrTokenEapMissingParameters],
                    0
                    );
                goto EXIT;
            }

            Status = SetEapConfig (HiiHandle, gProperty);
            if (EFI_ERROR (Status)) {
                DisplayInfoMsgBox (
                    HiiHandle,
                    gStrTokenWifiSetup[StrTokenConnectTitle],
                    gStrTokenWifiSetup[StrTokenEapConfigurationFailed],
                    0
                    );
                goto EXIT;
            }
            break;

        case EncryptTypeWpa1Enterprise:
        case EncryptTypeUnsupported:
        default:
            ConnectErrorMsg = TRUE;
            goto EXIT;
    }

    // String of Title "Connect Wi-Fi Node"
    Title = WifiSetupHiiGetString (
        HiiHandle,
        gStrTokenWifiSetup[StrTokenConnectTitle],
        NULL
        );
    if (Title == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Get Title Failed\n", __FUNCTION__);
        ConnectErrorMsg = TRUE;
        goto EXIT;
    }

    // String of Message "Connecting..."
    Msg = WifiSetupHiiGetString (
        HiiHandle,
        gStrTokenWifiSetup[StrTokenConnectMessage],
        NULL
        );
    if (Msg == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Get Msg Failed\n", __FUNCTION__);
        ConnectErrorMsg = TRUE;
        goto EXIT;
    }

    gConnectToken.Status = EFI_NOT_READY;

    Status = gBS->CreateEvent (
        EVT_NOTIFY_SIGNAL,
        TPL_CALLBACK,
        WifiConnectNetworkNotify,
        &gConnectToken,
        &gConnectToken.Event
        );

    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (
            DEBUG_ERROR,
            "[%a] Create ConnectNetwork Event %r\n",
            __FUNCTION__, Status
            );
        ConnectErrorMsg = TRUE;
        goto EXIT;
    }

    Status = gAmiWifiManager->EfiWifi2Protocol->ConnectNetwork (
                gAmiWifiManager->EfiWifi2Protocol,
                &gConnectToken
                );

    // Wait for connecting finish.
    if (!EFI_ERROR (Status)) {
        WifiSetupOperatingProgressBox (&gConnectToken.Status, Title, Msg, gConnectToken.Data->FailureTimeout, TRUE);
        if ((!EFI_ERROR (gConnectToken.Status)) && (gConnectToken.ResultCode != ConnectSuccess)) {
            Status = EFI_ACCESS_DENIED;
        } else {
            Status = gConnectToken.Status;
        }
    }

    if (EFI_ERROR (Status)) {
        UINTN Index;
        CHAR16 *ErrorMsg = NULL;

        WIFI_DEBUG (
            DEBUG_INFO,
            "[%a] connect to AP (ssid=%a) Failed\n",
            __FUNCTION__, SsidString
            );

        // Restore the scanned APs list and refresh to Setup
        for (Index = 0; Index < gScannedListCount; Index++) {
            gWifiSetupVar.ValidList[Index] = TRUE;
        }

        // clear connection and connection information
        if (gConnectState == WIFI_CONNECT_STATE_SUCCESS) {
            SendDisconnectionRequest (FALSE);
        }

        // update connection state
        if (Status == EFI_NOT_READY) {
            gConnectState = WIFI_CONNECT_STATE_BUSY;

            DisplayInfoMsgBox (
                HiiHandle,
                gStrTokenWifiSetup[StrTokenConnectTitle],
                gStrTokenWifiSetup[StrTokenOperationTimeoutMessage],
                0
                );

            // String of Message "Device is Busy..."
            ErrorMsg = WifiSetupHiiGetString (
                gWifiHiiHandle,
                gStrTokenWifiSetup[StrTokenDeviceBusyMessage],
                NULL
                );

            SetNoConnectionMsg ();

            gAmiWifiManager->SetConfigData (
                gAmiWifiManager,
                AmiWifiManagerDataTypeWifiProperty,
                gProperty,
                gProperty->Hdr.BufSize + sizeof (WIFI_PROPERTY_HDR)
                );

        } else {
            gConnectState = WIFI_CONNECT_STATE_FAILED;
            ConnectErrorMsg = TRUE;

            // String of Message "Connection Failed"
            ErrorMsg = WifiSetupHiiGetString (
                gWifiHiiHandle,
                gStrTokenWifiSetup[StrTokenConnectionFailedMessage],
                NULL
                );

            ZeroMem (HiiString, sizeof (HiiString));
            AsciiStrToUnicodeStrS (SsidString, HiiString, sizeof (HiiString));

            HiiSetString (
                gWifiHiiHandle,
                gStrTokenWifiSetup[StrTokenCurrentConnectState],
                HiiString,
                NULL
                );
        }

        if (ErrorMsg == NULL) {
            WIFI_DEBUG (DEBUG_ERROR, "[%a] Get Msg Failed\n", __FUNCTION__);
            goto EXIT;
        }

        HiiSetString (
            gWifiHiiHandle,
            gStrTokenWifiSetup[StrTokenCurrentConnectTitle],
            ErrorMsg,
            NULL
            );

        // Free the strings which are allocated using AllocatePool() by HiiGetString().
        FreePool (ErrorMsg);
    }

EXIT:

    if (gConnectToken.Event != NULL) {
        gBS->CloseEvent (gConnectToken.Event);
    }

    // Free the strings which are allocated using AllocatePool() by HiiGetString().
    if (Title != NULL) {
        FreePool (Title);
    }
    if (Msg != NULL) {
        FreePool (Msg);
    }

    if (ConnectErrorMsg) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenConnectTitle],
            gStrTokenWifiSetup[StrTokenConnectErrorMessage],
            0
            );
    }

    WifiSetupSwitchUserControl (FALSE);
    WifiSetupBrowserUpdate ();

    return;
}

/**
    Disconnect the Wi-Fi Node.

    @param[in]  HiiHandle HII handle of formset.
    @param[in]  Class     Class of formset.
    @param[in]  SubClass  Subclass of formset.
    @param[in]  Key       Id of setup control.

    @retval None

**/
VOID
EFIAPI
WifiDisconnectCallbackImpl (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          Class,
    IN  UINT16          SubClass,
    IN  UINT16          Key
    )
{
    EFI_STATUS Status;
    CHAR16 HiiString[MAX_MESSAGE_SIZE];
    CHAR8  SsidString[MAX_SSID_SIZE];

    Status = CheckAndGetWifiManagerProtocol ();
    if (EFI_ERROR (Status)) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenDisconnectActionTitle],
            gStrTokenWifiSetup[StrTokenNoDeviceMessage],
            0
            );
        return;
    } else if (gConnectState == WIFI_CONNECT_STATE_BUSY) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenDisconnectActionTitle],
            gStrTokenWifiSetup[StrTokenDeviceBusyMessage],
            0
            );
        return;
    }

    if (gConnectState == WIFI_CONNECT_STATE_INIT) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenDisconnectActionTitle],
            gStrTokenWifiSetup[StrTokenConnectionLostMessage],
            0
            );
        WifiSetupBrowserUpdate ();
        return;
    }

    AddSsidNullTerminator (gProperty->Data.Common.SSID, EFI_MAX_SSID_LEN, SsidString);
    ZeroMem (HiiString, sizeof (HiiString));
    AsciiStrToUnicodeStrS (SsidString, HiiString, sizeof (HiiString));

    if (DisplayInfoMsgCheckBox (
             HiiHandle,
             gStrTokenWifiSetup[StrTokenDisconnectActionTitle],
             (gConnectState == WIFI_CONNECT_STATE_SUCCESS) ?\
             gStrTokenWifiSetup[StrTokenDisconnectActionMessage] :\
             gStrTokenWifiSetup[StrTokenStopReconnectActionMessage],
             HiiString
             )
        ) {
        return;
    }

    Status = WifiSetupSwitchUserControl (TRUE);
    if (EFI_ERROR (Status)) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenDisconnectActionTitle],
            gStrTokenWifiSetup[StrTokenDisconnectErrorMessage],
            0
            );
        return;
    }

    if (gConnectState != WIFI_CONNECT_STATE_SUCCESS) {
        Status = WifiSetupStopReconnectProgressBox ();
    }

    if (gConnectState == WIFI_CONNECT_STATE_SUCCESS) {
        // Disconnect Process.
        Status = SendDisconnectionRequest(TRUE);
    }

    if (Status == EFI_NOT_READY) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] DisconnectNetwork Protocol %r\n", __FUNCTION__, Status);
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenDisconnectActionTitle],
            gStrTokenWifiSetup[StrTokenOperationTimeoutMessage],
            0
            );
    } else if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] DisconnectNetwork Protocol %r\n", __FUNCTION__, Status);
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenDisconnectActionTitle],
            gStrTokenWifiSetup[StrTokenDisconnectErrorMessage],
            0
            );
    }

    WifiSetupSwitchUserControl (FALSE);
    WifiSetupBrowserUpdate ();

    return;
}

/**
    Refresh Wi-Fi Setup display when connection state changes.

    @param[in]  Event The signaled event.
    @param[in]  Data  Context of the callback event.

    @retval None

**/
VOID
EFIAPI
WifiSetupRefreshFunction (
    IN EFI_EVENT    Event,
    IN VOID         *Context
    )
{
    EFI_STATUS Status;
    WIFI_PROPERTY *Property = NULL;
    CHAR16  HiiString[MAX_MESSAGE_SIZE];
    CHAR16  *TitleMsg = NULL;
    BOOLEAN UserControl;
    UINT8   ConnectState;
    CHAR8   SsidString[MAX_SSID_SIZE];
    UINTN PropertySize = sizeof (WIFI_PROPERTY_DATA_COMMON) + sizeof (WIFI_PROPERTY_HDR);
    UINTN UserControlDataSize = sizeof (BOOLEAN);
    UINTN ConnectStateSize = sizeof (UINT8);

    Status = gAmiWifiManager->GetConfigData (
                gAmiWifiManager,
                AmiWifiManagerDataTypeWifiConnectState,
                &ConnectState,
                &ConnectStateSize
                );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Get Wifi Connection State %r\r\n", __FUNCTION__, Status);
        return;
    }

    Status = gAmiWifiManager->GetConfigData (
                gAmiWifiManager,
                AmiWifiManagerDataTypeWifiUserControl,
                &UserControl,
                &UserControlDataSize
                );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Get UserControl %r\r\n", __FUNCTION__, Status);
        return;
    }

    Property = (WIFI_PROPERTY *) AllocateZeroPool (PropertySize);
    if (Property == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return;
    }

    Status = gAmiWifiManager->GetConfigData (
                gAmiWifiManager,
                AmiWifiManagerDataTypeWifiProperty,
                Property,
                &PropertySize
                );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        FreePool (Property);
        return;
    }

    AddSsidNullTerminator (gProperty->Data.Common.SSID, EFI_MAX_SSID_LEN, SsidString);
    ZeroMem (HiiString, sizeof (HiiString));
    AsciiStrToUnicodeStrS (SsidString, HiiString, sizeof (HiiString));

    gConnectState = ConnectState;

    switch (ConnectState) {

    case WIFI_CONNECT_STATE_LOST:

        if (gWifiSetupVar.MaxRetry == 0) {
            TitleMsg = WifiSetupHiiGetString (
                gWifiHiiHandle,
                gStrTokenWifiSetup[StrTokenCurrentConnectTitle],
                NULL
                );
        } else {
            TitleMsg = WifiSetupHiiGetString (
                gWifiHiiHandle,
                gStrTokenWifiSetup[StrTokenReconnectingMessage],
                NULL
                );
        }

        HiiSetString (
            gWifiHiiHandle,
            gStrTokenWifiSetup[StrTokenCurrentConnectTitle],
            TitleMsg,
            NULL
            );

        HiiSetString (
            gWifiHiiHandle,
            gStrTokenWifiSetup[StrTokenCurrentConnectState],
            HiiString,
            NULL
            );
        break;

    case WIFI_CONNECT_STATE_SUCCESS:

        if (!UserControl) {

            WifiSetupResetCurrentConnectTitle (gWifiHiiHandle);

            HiiSetString (
                gWifiHiiHandle,
                gStrTokenWifiSetup[StrTokenCurrentConnectState],
                HiiString,
                NULL
                );
        }
        break;

    case WIFI_CONNECT_STATE_FAILED:

        if (!UserControl) {

            TitleMsg = WifiSetupHiiGetString (
                gWifiHiiHandle,
                gStrTokenWifiSetup[StrTokenConnectionFailedMessage],
                NULL
                );

            HiiSetString (
                gWifiHiiHandle,
                gStrTokenWifiSetup[StrTokenCurrentConnectTitle],
                TitleMsg,
                NULL
                );

            HiiSetString (
                gWifiHiiHandle,
                gStrTokenWifiSetup[StrTokenCurrentConnectState],
                HiiString,
                NULL
                );
        }
        break;
    case WIFI_CONNECT_STATE_INIT:

        ClearConnectionState ();
        break;

    default:
        if (Property != NULL) {
            FreePool (Property);
        }
        return;
    }

    WifiSetupBrowserUpdate ();

    if (Property != NULL) {
        FreePool (Property);
    }
    // Free the strings which are allocated using AllocatePool() by HiiGetString().
    if (TitleMsg != NULL) {
        FreePool (TitleMsg);
    }

}

/**
    Get the file handle through the input device path.

    @param[in]   FilePath    The Device path.
    @param[out]  FileHandle  The file handle for the input device path.

    @retval EFI_SUCESS       Get the file handle succeed.
    @retval Other            Fail to get the file handle.

**/
STATIC
EFI_STATUS
WifiGetFileHandle (
    IN  EFI_DEVICE_PATH_PROTOCOL  *FilePath,
    OUT EFI_FILE_HANDLE           *FileHandle
    )
{
    EFI_STATUS Status;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL  *FileSystem    = NULL;
    CHAR16                           *DevicePathStr = NULL;
    EFI_HANDLE                       DeviceHandle;
    EFI_FILE_HANDLE                  RootHandle;
    EFI_FILE_HANDLE                  TempHandle;

    if ((FilePath == NULL) || (FileHandle == NULL)) {
        return EFI_INVALID_PARAMETER;
    }

    Status = gBS->LocateDevicePath (
                    &gEfiSimpleFileSystemProtocolGuid,
                    &FilePath,
                    &DeviceHandle
                    );
    if (EFI_ERROR (Status)) {
        return Status;
    }

    DevicePathStr = ConvertDevicePathToText (FilePath, TRUE, TRUE);
    if (DevicePathStr == NULL) {
        return EFI_NOT_FOUND;
    }

    Status = gBS->OpenProtocol (
                    DeviceHandle,
                    &gEfiSimpleFileSystemProtocolGuid,
                    (VOID **) &FileSystem,
                    NULL,
                    NULL,
                    EFI_OPEN_PROTOCOL_GET_PROTOCOL
                    );
    if (EFI_ERROR (Status)) {
        return Status;
    }

    // Open the root directory.
    Status = FileSystem->OpenVolume (
                            FileSystem,
                            &RootHandle
                            );
    if (EFI_ERROR (Status)) {
        return Status;
    }

    // Open the specific file.
    Status = RootHandle->Open (
                RootHandle,
                &TempHandle,
                DevicePathStr,
                EFI_FILE_MODE_READ,
                0
                );
    if (!EFI_ERROR (Status)) {
        *FileHandle = TempHandle;
    }

    RootHandle->Close (RootHandle);

    return Status;
}

/**
    The function gets the EAP configuration and file name from the file,
    then sets the configuration to WIFI_SETUP_EAP_FILE_INFO.

    @param[in]  FileHandle   The File handle.
    @param[in]  EapFileInfo  Wifi EAP file information.

    @retval EFI_SUCCESS     The operation has completed successfully.
    @retval Others          The operation failed.

**/
STATIC
EFI_STATUS
WifiEapConfigByFile (
    IN EFI_FILE_HANDLE          FileHandle,
    IN WIFI_SETUP_EAP_FILE_INFO *EapFileInfo
    )
{
    EFI_STATUS Status;
    EFI_FILE_INFO *FileInfo;
    CHAR16        *FileName;
    UINTN         FileSize    = 0;
    VOID          *TempBuffer = NULL;

    if (EapFileInfo == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    Status = FileHandleGetSize (FileHandle, &FileSize);
    if (EFI_ERROR (Status)) {
        return Status;
    }

    TempBuffer = AllocateZeroPool (FileSize);
    if (TempBuffer == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    Status = FileHandleRead (
                FileHandle,
                &FileSize,
                TempBuffer
                );
    if (EFI_ERROR (Status)) {
        FreePool (TempBuffer);
        return Status;
    }

    FileInfo = FileHandleGetInfo (FileHandle);
    if (FileInfo == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    FileName = AllocateZeroPool (StrSize (FileInfo->FileName));
    if (FileName == NULL) {
        FreePool (FileInfo);
        return EFI_OUT_OF_RESOURCES;
    }

    CopyMem (FileName, FileInfo->FileName, StrSize (FileInfo->FileName));
    FreePool (FileInfo);

    EapFileInfo->File = TempBuffer;
    EapFileInfo->FileSize = FileSize;
    EapFileInfo->FileName = FileName;

    return Status;
}

/**
    Select the EAP configuration file in the specified directory 
    and set this configuration to WIFI_SETUP_EAP_FILE_INFO.

    @param  EapFileInfo     Wifi EAP file information.

    @retval EFI_SUCCESS  Select the file succeed.
    @retval Other        Select file failed.

**/
STATIC
EFI_STATUS
WifiSelectFile (
    IN WIFI_SETUP_EAP_FILE_INFO *EapFileInfo
    )
{
    EFI_STATUS Status;
    EFI_DEVICE_PATH_PROTOCOL *FileDevPath;
    EFI_FILE_HANDLE FileHandle = NULL;

    if (EapFileInfo == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    WifiFreeEapFileBuffer (EapFileInfo);

    Status = ChooseFile (NULL, NULL, NULL, &FileDevPath);
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Select file %r\n", __FUNCTION__, Status);
        return Status;
    }

    Status = WifiGetFileHandle (FileDevPath, &FileHandle);
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Get file handle %r\n", __FUNCTION__, Status);
        return Status;
    }

    // To determine if the file handle is a directory handle and if so, return error.
    Status = FileHandleIsDirectory (FileHandle);
    if (Status != EFI_NOT_FOUND) {
        return EFI_INVALID_PARAMETER;
    }

    Status = WifiEapConfigByFile (FileHandle, EapFileInfo);

    return Status;
}

/**
    Select the EAP related file in the specified directory.

    @param[in]  HiiHandle HII handle of formset.
    @param[in]  FileType  The EAP file type for Wifi Setup.
    @param[in]  AddConfig If TRUE, it is for Add Network Configuration;
                          if FALSE, it is for EAP Configuration.

    @retval None

**/
VOID
EFIAPI
WifiEapSelectFileCallbackImpl (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          FileType,
    IN  BOOLEAN         AddConfig
    )
{
    EFI_STATUS Status;
    WIFI_SETUP_EAP_INFO_SET  *EapInfoSet  = NULL;
    WIFI_SETUP_EAP_FILE_INFO *EapFileInfo = NULL;

    if (AddConfig) {
        EapInfoSet = &gAddEapInfo;
    } else {
        EapInfoSet = &gEapInfo;
    }

    switch (FileType) {

    case EapFileTypeCACert:
        EapFileInfo = &EapInfoSet->CaCertFileInfo;
        break;

    case EapFileTypeClientCert:
        EapFileInfo = &EapInfoSet->ClientCertFileInfo;
        break;

    case EapFileTypeClientCertPrivateKey:
        EapFileInfo = &EapInfoSet->PrivKeyFileInfo;
        break;

    default:
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenEapErrorTitle],
            gStrTokenWifiSetup[StrTokenEapGetFileFailed],
            0
            );
        return;
    }

    //
    // If the file already exists, the info check box is displayed
    // to let the user decide whether to overwrite it.
    //
    if (EapFileInfo->File != NULL) {
        if (StrLen (EapFileInfo->FileName) > MAX_DISPLAY_SSID_LEN) {
            CHAR16 ShortFileNameString[MAX_DISPLAY_SSID_SIZE];
            CHAR16 DisplayFileName[MAX_USER_PASSWORD_SIZE];

            ZeroMem (DisplayFileName, sizeof (DisplayFileName));
            ZeroMem (ShortFileNameString, sizeof (ShortFileNameString));
            CopyMem (ShortFileNameString, EapFileInfo->FileName, (sizeof (CHAR16) * MAX_DISPLAY_SSID_LEN));

            UnicodeSPrint (
                DisplayFileName,
                sizeof (DisplayFileName),
                L"%s...",
                ShortFileNameString
                );
            if (DisplayInfoMsgCheckBox (
                     HiiHandle,
                     gStrTokenWifiSetup[StrTokenEapConfiguration],
                     gStrTokenWifiSetup[StrTokenEapFileExistsMessage],
                     DisplayFileName
                     )
                ) {
                return;
            }
        } else {
            if (DisplayInfoMsgCheckBox (
                     HiiHandle,
                     gStrTokenWifiSetup[StrTokenEapConfiguration],
                     gStrTokenWifiSetup[StrTokenEapFileExistsMessage],
                     EapFileInfo->FileName
                     )
                ) {
                return;
            }
        }
    }

    Status = WifiSelectFile (EapFileInfo);
    if (EFI_ERROR (Status)) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenEapErrorTitle],
            gStrTokenWifiSetup[StrTokenEapGetFileFailed],
            0
            );
    }
}

/**
    Configure the string for Wi-Fi Setup.

    @param[in]  HiiHandle HII handle of formset.
    @param[in]  DataType  Data type for Wifi Setup.
    @param[in]  AddConfig If TRUE, it is for Add Network Configuration;
                          if FALSE, it is for EAP Configuration.

    @retval None

**/
VOID
EFIAPI
WifiStringCallbackImpl (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          DataType,
    IN  BOOLEAN         AddConfig
    )
{
    EFI_STATUS Status;
    BOOLEAN Hidden;
    CHAR16 *String = NULL;
    WIFI_SETUP_EAP_INFO_SET *EapInfo = NULL;

    if (AddConfig) {
        EapInfo = &gAddEapInfo;
    } else {
        EapInfo = &gEapInfo;
    }

    switch (DataType) {
    case DataTypeEapIdentity:
        Hidden = FALSE;
        String = EapInfo->EapId;
        break;

    case DataTypeEapPassword:
        Hidden = TRUE;
        String = EapInfo->EapPwd;
        break;

    case DataTypeEapPrivKeyPassword:
        Hidden = TRUE;
        String = EapInfo->PrivKeyPwd;
        break;

    case DataTypePskPassword:
        Hidden = TRUE;
        String = gAddPskPwd;
        break;
    default:
        return;
    }

    Status = GetWifiSetupString (HiiHandle, String, Hidden);
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
    }
}

/**
    Wi-Fi add network configuration.

    @param[in]  HiiHandle HII handle of formset.

    @retval EFI_SUCCESS Enter Wi-Fi Add Network Configuration form.
    @retval Other       Fail to enter the form.

**/
EFI_STATUS
EFIAPI
WifiAddNetworkConfigCallbackImpl (
    IN  EFI_HII_HANDLE  HiiHandle
    )
{
    EFI_STATUS Status;

    if (gWifiSetupVar.AutoConnectSupport == 0) {

        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenAddNetworkConfigTitle],
            gStrTokenWifiSetup[StrTokenAutoConnectDisableWarn],
            0
            );

        return EFI_DEVICE_ERROR;
    }

    Status = CheckAndGetWifiManagerProtocol ();
    if (EFI_ERROR (Status)) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenAddNetworkConfigTitle],
            gStrTokenWifiSetup[StrTokenNoDeviceMessage],
            0
            );
        return EFI_DEVICE_ERROR;
    }

    return Status;
}

/**
    Wi-Fi Add Network form initialization.

    @param[in]  HiiHandle HII handle of formset.

    @retval None

**/
VOID
EFIAPI
WifiAddNetworkCallbackImpl (
    IN  EFI_HII_HANDLE  HiiHandle
    )
{
    EFI_STATUS Status;

    Status = CheckAndGetWifiManagerProtocol ();
    if (EFI_ERROR (Status)) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenAddNetworkTitle],
            gStrTokenWifiSetup[StrTokenNoDeviceMessage],
            0
            );
        return;
    }

    if (gAddHiPriApProp != NULL) {
        FreePool (gAddHiPriApProp);
        gAddHiPriApProp = NULL;
    }

    WifiFreeEapFileBuffer (&gAddEapInfo.CaCertFileInfo);
    WifiFreeEapFileBuffer (&gAddEapInfo.ClientCertFileInfo);
    WifiFreeEapFileBuffer (&gAddEapInfo.PrivKeyFileInfo);
    ZeroMem (&gAddEapInfo, sizeof (WIFI_SETUP_EAP_INFO_SET));

    gAddHiPriApProp = (WIFI_PROPERTY *) AllocateZeroPool (WIFI_PROPERTY_MAX_SIZE);
    if (gAddHiPriApProp == NULL) {
        Status = EFI_OUT_OF_RESOURCES;
        ASSERT_EFI_ERROR (Status);
    }

    ZeroMem (gAddPskPwd, sizeof (gAddPskPwd));

    ZeroMem (&gWifiAddNetwork, sizeof (WIFI_SETUP_ADD_NETWORK));
    gWifiAddNetwork.EncryptType = EncryptTypeWpa2Personal;
    gWifiAddNetwork.EapPhase2Auth = EFI_EAP_TYPE_MSCHAPV2;
    gWifiAddNetwork.EapMethod = EFI_EAP_TYPE_EAPTLS;

    HiiSetBrowserData (
        &gSetupGuid,
        WIFI_SETUP_ADD_NETWORK_VARIABLE_NAME,
        sizeof (WIFI_SETUP_ADD_NETWORK),
        (UINT8 *) &gWifiAddNetwork,
        NULL
        );

    return;
}

/**
    Loop through the Wifi high priority AP variables and
    determine if it is empty, if so, return TRUE and it's number.

    @param[out]  EmptyApNum         The pointer to the returned number.
    @param[out]  HiPriApXXName[]    The pointer to array of CHAR16* high priority AP variable name.
    @param[in]   HiPriApXXNameSize  The string size of high priority AP variable name.

    @retval TRUE  Find the high priority AP variable that is empty.
    @retval FALSE None of the high priority AP variables are empty.

**/
STATIC
BOOLEAN
GetEmptyApNum (
       OUT UINT8  *EmptyApNum,
       OUT CHAR16 HiPriApXXName[],
    IN     UINTN  HiPriApXXNameSize
    )
{
    EFI_STATUS Status;
    UINT8 ApIdx;
    UINTN VarSize;

    for (ApIdx = 0; ApIdx < AMI_HI_PRI_APXX_MAX_COUNT; ApIdx++) {
        VarSize = 0;
        UnicodeSPrint (HiPriApXXName, HiPriApXXNameSize, AMI_HI_PRI_APXX_VARIABLE_NAME, ApIdx);
        HiPriApXXName[HiPriApXXNameSize - 1] = L'\0';

        Status = WifiCfgRead (
                    HiPriApXXName,
                    NULL,
                    &VarSize
                    );
        if (Status != EFI_BUFFER_TOO_SMALL || VarSize == 0) {
            *EmptyApNum = ApIdx;
            return TRUE;
        }
    }

    return FALSE;
}

/**
    Sets the value of the Wifi high priority AP order list variable.

    @param[in] HiPriApOrderList  The pointer to the Wifi high priority AP order list.

    @retval EFI_SUCCESS  The firmware has successfully stored the variable.
    @retval Other        Failed to store the variable.

**/
STATIC
EFI_STATUS
HiPriApOrderListSetVar (
    IN AMI_HI_PRI_AP_ORDER *HiPriApOrderList
    )
{
    EFI_STATUS Status;
    EFI_GUID CfgVarGuid = WIFI_CFG_VARIABLE_GUID;

    if (HiPriApOrderList == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    Status = gRT->SetVariable (
                AMI_HI_PRI_AP_ORDER_VARIABLE_NAME,
                &CfgVarGuid,
                gVariableAttributes,
                WifiHiPriApOrderTotalMemSize (HiPriApOrderList),
                HiPriApOrderList
                );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
    }

    return Status;
}

/**
    Update the new AP order content to the Wifi high priority AP order list,
    and push it to the first priority.

    @param[in] OldHiPriApOrderList  The pointer to the Wifi high priority AP order.
    @param[in] NewApOrderContent    The pointer to the new AP order content.

    @retval NewHiPriApOrderList  If update the list succeed.
    @retval NULL                 Failed to update the list.

**/
STATIC
AMI_HI_PRI_AP_ORDER *
PushToHiPriApOrderList (
    IN AMI_HI_PRI_AP_ORDER         *OldHiPriApOrderList,
    IN AMI_HI_PRI_AP_ORDER_CONTENT *NewApOrderContent
    )
{
    AMI_HI_PRI_AP_ORDER *NewHiPriApOrderList;

    if ((OldHiPriApOrderList == NULL) || (NewApOrderContent == NULL)) {
        return NULL;
    }

    if (OldHiPriApOrderList->Count >= AMI_HI_PRI_APXX_MAX_COUNT) {
        NewHiPriApOrderList = WifiHiPriApOrderCreate (AMI_HI_PRI_APXX_MAX_COUNT);
        if (NewHiPriApOrderList == NULL) {
            return NULL;
        }

        NewHiPriApOrderList->Enable = OldHiPriApOrderList->Enable;
        NewHiPriApOrderList->Count  = AMI_HI_PRI_APXX_MAX_COUNT;
        CopyMem (
            &NewHiPriApOrderList->Order[0],
            NewApOrderContent,
            sizeof (AMI_HI_PRI_AP_ORDER_CONTENT)
            );
        CopyMem (
            &NewHiPriApOrderList->Order[1],
            &OldHiPriApOrderList->Order[0],
            (sizeof (AMI_HI_PRI_AP_ORDER_CONTENT) * (AMI_HI_PRI_APXX_MAX_COUNT - 1))
            );
    } else {
        NewHiPriApOrderList = WifiHiPriApOrderCreate (OldHiPriApOrderList->Count + 1);
        if (NewHiPriApOrderList == NULL) {
            return NULL;
        }

        NewHiPriApOrderList->Enable = OldHiPriApOrderList->Enable;
        NewHiPriApOrderList->Count  = OldHiPriApOrderList->Count + 1;
        CopyMem (
            &NewHiPriApOrderList->Order[0],
            NewApOrderContent,
            sizeof (AMI_HI_PRI_AP_ORDER_CONTENT)
            );
        CopyMem (
            &NewHiPriApOrderList->Order[1],
            &OldHiPriApOrderList->Order[0],
            (sizeof (AMI_HI_PRI_AP_ORDER_CONTENT) * OldHiPriApOrderList->Count)
            );
    }

    return NewHiPriApOrderList;
}

/**
    Commit and save Wi-Fi Add Network configuration.

    @param[in]  HiiHandle HII handle of formset.

    @retval EFI_SUCCESS  The configuration saved successfully
    @retval Other        The configuration could not be saved.

**/
EFI_STATUS
EFIAPI
WifiAddNetworkSaveConfigCallbackImpl (
    IN  EFI_HII_HANDLE  HiiHandle
    )
{
    EFI_STATUS Status = EFI_SUCCESS;
    AMI_HI_PRI_AP_ORDER *HiPriApOrderList = NULL;
    WIFI_PROPERTY       *Property         = NULL;
    AMI_HI_PRI_AP_ORDER_CONTENT NewApOrderContent;
    CHAR16 HiPriApXXName[AMI_HI_PRI_APXX_VARIABLE_NAME_LEN];
    CHAR8 SsidString[MAX_SSID_SIZE];
    UINTN Index = 0;
    UINTN SsidLen = 0;
    UINT8 EmptyApNum;
    BOOLEAN GetBrowserData;
    BOOLEAN FindSameSsid = FALSE;

    GetBrowserData = HiiGetBrowserData(
        &gSetupGuid,
        WIFI_SETUP_ADD_NETWORK_VARIABLE_NAME,
        sizeof (WIFI_SETUP_ADD_NETWORK),
        (UINT8 *) &gWifiAddNetwork
        );
    if (!GetBrowserData) {
        Status = EFI_NOT_FOUND;
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        goto EXIT;
    }

    HiPriApOrderList = GetConfigDataFromWifiManager (
        gAmiWifiManager,
        AmiWifiManagerDataTypeWifiHiPriApOrderList
        );
    if (HiPriApOrderList == NULL) {
        Status = EFI_NOT_FOUND;
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        goto EXIT;
    }

    ZeroMem (SsidString, sizeof (SsidString));
    UnicodeStrToAsciiStrS ((CHAR16 *)gWifiAddNetwork.Ssid, SsidString, (sizeof (SsidString)));
    SsidLen = AsciiStrLen (SsidString);
    if (!SsidLen) {
        Status = EFI_INVALID_PARAMETER;
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        goto EXIT;
    }

    Property = gAddHiPriApProp;
    CopyMem (Property->Data.Common.SSID, SsidString, SsidLen);
    Property->Data.Common.EncryptType = gWifiAddNetwork.EncryptType;
    Property->Hdr.Signature = WIFI_PROPERTY_SIGNATURE;
    ZeroMem (&NewApOrderContent, sizeof (AMI_HI_PRI_AP_ORDER_CONTENT));

    switch (gWifiAddNetwork.EncryptType) {

    case EncryptTypeWpa2Personal:
        if (StrLen (gAddPskPwd) < 8) {
            Status = EFI_INVALID_PARAMETER;
            goto EXIT;
        }
        UnicodeStrToAsciiStrS (
                gAddPskPwd,
                Property->Data.Wpa2Psk.Password,
                64
                );

        Property->Hdr.BufSize = (UINT32)SIZE_PADDING (sizeof (WIFI_PROPERTY_DATA_WPA2_PSK), 4);
        Property->Hdr.Checksum = CalculateSum32 ((UINT32 *)Property->Data.BufAddr, (UINTN)Property->Hdr.BufSize);
        CopyMem (&NewApOrderContent.Data, &Property->Data, sizeof (WIFI_PROPERTY_DATA_COMMON));
        break;
    case EncryptTypeWpa2Enterprise:
        Status =  WifiComposeEntProp (
                    Property,
                    gWifiAddNetwork.EapMethod,
                    gWifiAddNetwork.EapPhase2Auth,
                    &gAddEapInfo
                    );
        if (EFI_ERROR (Status)) {
            WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
            goto EXIT;
        }
        CopyMem (&NewApOrderContent.Data, &Property->Data, sizeof (WIFI_PROPERTY_DATA_COMMON_EAP));
        break;
    case EncryptTypeNone:
    default:
        Status =  EFI_UNSUPPORTED;
        goto EXIT;
    }

    ZeroMem (HiPriApXXName, sizeof (HiPriApXXName));
    for (Index = 0; Index < HiPriApOrderList->Count; Index++) {
        if (AsciiStrLen (HiPriApOrderList->Order[Index].Data.Common.SSID) != SsidLen) {
            continue;
        }

        if (CompareMem (HiPriApOrderList->Order[Index].Data.Common.SSID, SsidString, SsidLen) != 0) {
            continue;
        }

        if (DisplayInfoMsgCheckBox (
                HiiHandle,
                gStrTokenWifiSetup[StrTokenAddNetworkTitle],
                gStrTokenWifiSetup[StrTokenAddSsidExistsWarn],
                (CHAR16 *)gWifiAddNetwork.Ssid
                )
           ) {
            Status = EFI_ABORTED;
            goto EXIT;
        }

        UnicodeSPrint (
            HiPriApXXName,
            sizeof (HiPriApXXName),
            AMI_HI_PRI_APXX_VARIABLE_NAME,
            HiPriApOrderList->Order[Index].Num
            );
        FindSameSsid = TRUE;
        break;
    }

    if (!FindSameSsid) {
        AMI_HI_PRI_AP_ORDER *NewHiPriApOrderList = NULL;
        if (HiPriApOrderList->Count < AMI_HI_PRI_APXX_MAX_COUNT) {// Create New

            if (GetEmptyApNum (&EmptyApNum, HiPriApXXName, sizeof (HiPriApXXName)) == FALSE) {
                WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
                goto EXIT;
            }

            NewApOrderContent.Num = EmptyApNum;
            NewHiPriApOrderList = PushToHiPriApOrderList (
                HiPriApOrderList,
                &NewApOrderContent
                );
            if (NewHiPriApOrderList == NULL) {
                WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
                goto EXIT;
            }
        } else {// Override the lowest priority Ap and move it to the highest priority.

            UnicodeSPrint (
                HiPriApXXName,
                sizeof (HiPriApXXName),
                AMI_HI_PRI_APXX_VARIABLE_NAME,
                HiPriApOrderList->Order[AMI_HI_PRI_APXX_MAX_INDEX].Num
                );

            NewHiPriApOrderList = PushToHiPriApOrderList (
                HiPriApOrderList,
                &NewApOrderContent
                );
            if (NewHiPriApOrderList == NULL) {
                WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
                goto EXIT;
            }
        }
        FreePool (HiPriApOrderList);
        HiPriApOrderList = NewHiPriApOrderList;
    }

    Status = HiPriApOrderListSetVar (HiPriApOrderList);
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        goto EXIT;
    }

    Status = WifiCfgWrite (
        HiPriApXXName,
        Property,
        ((UINTN)Property->Hdr.BufSize + sizeof (WIFI_PROPERTY_HDR))
        );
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

EXIT:
    if (HiPriApOrderList != NULL) {
        FreePool (HiPriApOrderList);
        HiPriApOrderList = NULL;
    }

    if (EFI_ERROR (Status)) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenAddNetworkTitle],
            gStrTokenWifiSetup[StrTokenAddCommitSaveFail],
            0
            );
    } else {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenAddNetworkTitle],
            gStrTokenWifiSetup[StrTokenAddCommitSaveSuccess],
            0
            );
    }

    return Status;
}

/**
    Display manually added SSID and order.

    @param[in]  HiiHandle               HII handle of formset.
    @param[in]  StrTokenManagerWifiList String token reference of Wi-Fi order list.

    @retval None

**/
VOID
EFIAPI
WifiManageNetworkCallbackImpl (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          *StrTokenManagerWifiList
    )
{
    BOOLEAN IsSuccess;
    WIFI_SETUP_MANAGE_NETWORK ManageNet;
    UINT8 Index;
    AMI_HI_PRI_AP_ORDER *HiPriApOrderList = NULL;

    ZeroMem (&ManageNet, sizeof (ManageNet));
    ManageNet.IsListEmpty = TRUE;
    ManageNet.ApDeletion = 5;

    HiPriApOrderList = GetConfigDataFromWifiManager (
        gAmiWifiManager,
        AmiWifiManagerDataTypeWifiHiPriApOrderList
        );
    if (HiPriApOrderList == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__);
        HiiSetBrowserData (
            &gSetupGuid,
            WIFI_SETUP_MANAGE_NETWORK_VARIABLE_NAME,
            sizeof (WIFI_SETUP_MANAGE_NETWORK),
            (UINT8 *) &ManageNet,
            NULL
            );
        return;
    }

    for (Index = 0; Index < sizeof (ManageNet.ApOption); Index++) {
        CHAR16 SsidString[MAX_SSID_SIZE];

        ZeroMem (SsidString, sizeof (SsidString));

        if (Index >= HiPriApOrderList->Count) {
            ManageNet.ApOption[Index] = 255;
            ManageNet.IsHideOption[Index] = TRUE;
            continue;
        }

        ManageNet.ApOption[Index]     = Index;
        ManageNet.IsListEmpty         = FALSE;
        ManageNet.IsHideOption[Index] = FALSE;
        AsciiStrToUnicodeStrS (
            HiPriApOrderList->Order[Index].Data.Common.SSID,
            SsidString,
            sizeof (SsidString)
            );
        HiiSetString (HiiHandle, StrTokenManagerWifiList[Index], SsidString, NULL);
    }

    IsSuccess = HiiSetBrowserData (
        &gSetupGuid,
        WIFI_SETUP_MANAGE_NETWORK_VARIABLE_NAME,
        sizeof (WIFI_SETUP_MANAGE_NETWORK),
        (UINT8 *) &ManageNet,
        NULL
        );
    if (!IsSuccess) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
    }

    FreePool (HiPriApOrderList);
}

/**
    Adjust the order of high priority Wi-Fi network connection.

    @param[in]  HiiHandle       HII handle of formset.
    @param[in]  SelectIndex     Selected index.
    @param[in]  ChangeOption    The option to be swapped.

    @retval None

**/
VOID
EFIAPI
WifiManageOptionCallbackImpl (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINTN           SelectIndex,
    IN  UINT8           ChangeOption
    )
{
    BOOLEAN AccessBrowserData;
    WIFI_SETUP_MANAGE_NETWORK ManageNet;
    UINTN Index;

    AccessBrowserData = HiiGetBrowserData(
        &gSetupGuid,
        WIFI_SETUP_MANAGE_NETWORK_VARIABLE_NAME,
        sizeof (WIFI_SETUP_MANAGE_NETWORK),
        (UINT8 *) &ManageNet
        );
    if (!AccessBrowserData) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return;
    }

    for (Index = 0; Index < AMI_HI_PRI_APXX_MAX_COUNT; Index++) {
        if (ManageNet.ApOption[Index] == ChangeOption) {
            //Swap with selected.
            ManageNet.ApOption[Index] = ManageNet.ApOption[SelectIndex];
            ManageNet.ApOption[SelectIndex] = ChangeOption;
            break;
        }
    }

    AccessBrowserData = HiiSetBrowserData(
        &gSetupGuid,
        WIFI_SETUP_MANAGE_NETWORK_VARIABLE_NAME,
        sizeof (WIFI_SETUP_MANAGE_NETWORK),
        (UINT8 *) &ManageNet,
        NULL
        );
    if (!AccessBrowserData) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
    }
}

/**
    Delete the selected SSID option.

    @param[in]  HiiHandle HII handle of formset.

    @retval None

**/
VOID
EFIAPI
WifiManageOptionDeletionCallbackImpl (
    IN  EFI_HII_HANDLE  HiiHandle
    )
{
    BOOLEAN AccessBrowserData;
    WIFI_SETUP_MANAGE_NETWORK ManageNet;
    AMI_HI_PRI_AP_ORDER *HiPriApOrderList = NULL;
    CHAR16 SsidString[MAX_SSID_SIZE];
    CHAR8  AsciiSsidString[MAX_SSID_SIZE];

    ZeroMem (SsidString, sizeof (SsidString));
    ZeroMem (AsciiSsidString, sizeof (AsciiSsidString));

    AccessBrowserData = HiiGetBrowserData(
        &gSetupGuid,
        WIFI_SETUP_MANAGE_NETWORK_VARIABLE_NAME,
        sizeof (WIFI_SETUP_MANAGE_NETWORK),
        (UINT8 *) &ManageNet
        );
    if (!AccessBrowserData) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        return;
    }

    if (ManageNet.ApDeletion == AMI_HI_PRI_APXX_MAX_COUNT) {
        return;
    }

    HiPriApOrderList = GetConfigDataFromWifiManager (
        gAmiWifiManager,
        AmiWifiManagerDataTypeWifiHiPriApOrderList
        );
    if (HiPriApOrderList == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__);
        return;
    }

    if (ManageNet.ApDeletion >= HiPriApOrderList->Count) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__);
        goto EXIT;
    }

    AsciiStrToUnicodeStrS (
        HiPriApOrderList->Order[ManageNet.ApDeletion].Data.Common.SSID,
        SsidString,
        sizeof (SsidString)
        );
    if (DisplayInfoMsgCheckBox (
             HiiHandle,
             gStrTokenWifiSetup[StrTokenManageNetwork],
             gStrTokenWifiSetup[StrTokenManageNetworkDelWarn],
             SsidString
             )
        ) {
        ManageNet.ApDeletion = AMI_HI_PRI_APXX_MAX_COUNT;
        AccessBrowserData = HiiSetBrowserData(
            &gSetupGuid,
            WIFI_SETUP_MANAGE_NETWORK_VARIABLE_NAME,
            sizeof (WIFI_SETUP_MANAGE_NETWORK),
            (UINT8 *) &ManageNet,
            NULL
            );
        if (!AccessBrowserData) {
            WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        }
        goto EXIT;
    }

    ManageNet.IsHideOption[ManageNet.ApDeletion] = TRUE;
    ManageNet.ApDeletion = AMI_HI_PRI_APXX_MAX_COUNT;
    AccessBrowserData = HiiSetBrowserData(
        &gSetupGuid,
        WIFI_SETUP_MANAGE_NETWORK_VARIABLE_NAME,
        sizeof (WIFI_SETUP_MANAGE_NETWORK),
        (UINT8 *) &ManageNet,
        NULL
        );
    if (!AccessBrowserData) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
    }

EXIT:
    if (HiPriApOrderList != NULL) {
        FreePool (HiPriApOrderList);
        HiPriApOrderList = NULL;
    }
}

/**
    Commit and save the adjusted high priority connection order.

    @param[in]  HiiHandle HII handle of formset.

    @retval EFI_SUCCESS  The configuration saved successfully
    @retval Other        The configuration could not be saved.

**/
EFI_STATUS
EFIAPI
WifiManageOptionSaveCallbackImpl (
    IN  EFI_HII_HANDLE  HiiHandle
    )
{
    EFI_STATUS Status;
    BOOLEAN AccessBrowserData;
    WIFI_SETUP_MANAGE_NETWORK ManageNet;
    AMI_HI_PRI_AP_ORDER *HiPriApOrderList = NULL;
    AMI_HI_PRI_AP_ORDER *NewHiPriApOrderList = NULL;
    CHAR16 HiPriApXXName[AMI_HI_PRI_APXX_VARIABLE_NAME_LEN];
    UINTN Index;
    UINTN NewIndex = 0;

    AccessBrowserData = HiiGetBrowserData(
        &gSetupGuid,
        WIFI_SETUP_MANAGE_NETWORK_VARIABLE_NAME,
        sizeof (WIFI_SETUP_MANAGE_NETWORK),
        (UINT8 *) &ManageNet
        );
    if (!AccessBrowserData) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d)\n", __FUNCTION__, __LINE__);
        Status = EFI_NOT_FOUND;
        goto EXIT;
    }

    HiPriApOrderList = GetConfigDataFromWifiManager (
        gAmiWifiManager,
        AmiWifiManagerDataTypeWifiHiPriApOrderList
        );
    if (HiPriApOrderList == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__);
        Status = EFI_NOT_FOUND;
        goto EXIT;
    }

    NewHiPriApOrderList = WifiHiPriApOrderCreate (HiPriApOrderList->Count);
    if (NewHiPriApOrderList == NULL) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__);
        Status = EFI_OUT_OF_RESOURCES;
        goto EXIT;
    }

    NewHiPriApOrderList->Enable = HiPriApOrderList->Enable;

    for (Index = 0; Index < AMI_HI_PRI_APXX_MAX_COUNT; Index++) {
        if (ManageNet.IsHideOption[Index] == FALSE) {
            CopyMem (
                &NewHiPriApOrderList->Order[NewIndex],
                &HiPriApOrderList->Order[ManageNet.ApOption[Index]],
                sizeof (AMI_HI_PRI_AP_ORDER_CONTENT)
                );
            NewIndex++;
            NewHiPriApOrderList->Count++;
        } else if (ManageNet.ApOption[Index] != 255) {
            //Need to delete APXX variable
            ZeroMem (HiPriApXXName, sizeof (HiPriApXXName));
            WIFI_DEBUG (
                DEBUG_INFO, "%a(%d) Deleted SSID %a\n",
                __FUNCTION__, __LINE__, HiPriApOrderList->Order[ManageNet.ApOption[Index]].Data.Common.SSID
                );
            UnicodeSPrint (
                HiPriApXXName,
                sizeof (HiPriApXXName),
                AMI_HI_PRI_APXX_VARIABLE_NAME,
                HiPriApOrderList->Order[ManageNet.ApOption[Index]].Num
                );

            Status = WifiCfgDelete (HiPriApXXName);
            if (EFI_ERROR (Status)) {
                WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
                goto EXIT;
            }
        }
    }

    Status = gAmiWifiManager->SetConfigData (
                gAmiWifiManager,
                AmiWifiManagerDataTypeWifiHiPriApOrderList,
                NewHiPriApOrderList,
                WifiHiPriApOrderTotalMemSize (NewHiPriApOrderList)
                );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
        goto EXIT;
    }

    Status = HiPriApOrderListSetVar (NewHiPriApOrderList);
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (DEBUG_ERROR, "%a(%d) %r\n", __FUNCTION__, __LINE__, Status);
    }

EXIT:
    if (HiPriApOrderList != NULL) {
        FreePool (HiPriApOrderList);
        HiPriApOrderList = NULL;
    }
    if (NewHiPriApOrderList != NULL) {
        FreePool (NewHiPriApOrderList);
        NewHiPriApOrderList = NULL;
    }
    if (EFI_ERROR (Status)) {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenManageNetwork],
            gStrTokenWifiSetup[StrTokenAddCommitSaveFail],
            0
            );
    } else {
        DisplayInfoMsgBox (
            HiiHandle,
            gStrTokenWifiSetup[StrTokenManageNetwork],
            gStrTokenWifiSetup[StrTokenAddCommitSaveSuccess],
            0
            );
    }
    return Status;

}

/**
    Initializes the Wi-Fi related setup option values.

    @param[in]  HiiHandle       Handle to HII database.
    @param[in]  Class           Indicates the setup class.
    @param[in]  SetupGuid       Guid of EFI setup.
    @param[in]  StWifiSetup     String token reference of Wi-Fi setup.
    @param[in]  StWifiValidList Wi-Fi valid node list.

    @retval None

**/
VOID
EFIAPI
InitWifiStringsImpl (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          Class,
    IN  EFI_GUID        *SetupGuid,
    IN  UINT16          *StWifiSetup,
    IN  UINT16          *StWifiValidList
    )
{
    EFI_STATUS Status   = EFI_NOT_READY;
    UINTN Index         = 0;
    UINTN VariableSize  = sizeof (WIFI_SETUP_CONFIGURATION);
    CHAR16 *ErrorMsg    = NULL;
    CHAR16 HiiString[MAX_MESSAGE_SIZE];
    CHAR8 SsidString[MAX_SSID_SIZE];

    ZeroMem (HiiString, sizeof (HiiString));

    gWifiHiiHandle = HiiHandle;

    gBS->CopyMem (
        &gSetupGuid, SetupGuid,
        sizeof (EFI_GUID)
        );
    gBS->CopyMem (
        gStrTokenWifiSetup, StWifiSetup,
        (StrTokenEnd * sizeof (UINT16))
        );
    gBS->CopyMem (
        gStrTokenWifiValidList, StWifiValidList,
        (MAX_VALID_NODES_COUNT * sizeof (UINT16))
        );

    Status = gRT->GetVariable (
                WIFI_SETUP_VARIABLE_NAME,
                &gSetupGuid,
                NULL,
                &VariableSize,
                &gWifiSetupVar
                );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (
            DEBUG_ERROR,
            "[%a] Get variable %r\n",
            __FUNCTION__, Status
            );
    }

    Status = gBS->LocateProtocol (
                    &gAmiWifiWifiManagerProtocolGuid,
                    NULL,
                    (VOID **) &gAmiWifiManager
                    );
    if (EFI_ERROR (Status)) {
        gWifiSetupVar.EapSupport = FALSE;
        gWifiSetupVar.ConnectState = WIFI_CONNECT_STATE_NO_DEVICE;
        WIFI_DEBUG (
            DEBUG_ERROR,
            "[%a] Get AmiWifiManagerProtocol %r\n",
            __FUNCTION__, Status
            );
    }

    gConnectState = gWifiSetupVar.ConnectState;
    if (!EFI_ERROR (Status)) {
        gProperty = GetConfigDataFromWifiManager (
            gAmiWifiManager,
            AmiWifiManagerDataTypeWifiProperty
            );
        if (gProperty != NULL) {
            AddSsidNullTerminator (gProperty->Data.Common.SSID, EFI_MAX_SSID_LEN, SsidString);
            AsciiStrToUnicodeStrS (SsidString, HiiString, sizeof (HiiString));
        }

        // Get supported authentication types.
        gWifiSetupVar.EapSupport = (gAmiWifiManager->EfiEapConfigProtocol != NULL);
        Status = WifiGetSupportedAuthTypes (
            &gSupportedAuthTypes,
            gAmiWifiManager->EfiSupplicantProtocol,
            gAmiWifiManager->EfiEapConfigProtocol
            );
        if (EFI_ERROR (Status)) {
            WIFI_DEBUG (
                DEBUG_ERROR,
                "[%a] Get Supported authentication types %r\n",
                __FUNCTION__, Status
                );
        }
    }

    Status = EfiNamedEventListen (
                &gWifiSetupRefreshGuid,
                TPL_CALLBACK,
                WifiSetupRefreshFunction,
                NULL,
                NULL
                );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (
            DEBUG_ERROR,
            "[%a] Create Refresh Event %r\n",
            __FUNCTION__, Status
            );
    }

    if (gTimerTickEvent == NULL) {
        Status = gBS->CreateEvent (
                    EVT_TIMER,
                    TPL_CALLBACK,
                    NULL,
                    NULL,
                    &gTimerTickEvent
                    );
        if (EFI_ERROR (Status)) {
            WIFI_DEBUG (
                DEBUG_ERROR,
                "[%a] Create Timer Event %r\n",
                __FUNCTION__, Status
                );
        } else {
            gBS->SetTimer (gTimerTickEvent, TimerPeriodic, EFI_TIMER_PERIOD_SECONDS(1));
        }
    }

    if (gConnectState == WIFI_CONNECT_STATE_SUCCESS) {

        WifiSetupResetCurrentConnectTitle (gWifiHiiHandle);

        HiiSetString (
            gWifiHiiHandle,
            gStrTokenWifiSetup[StrTokenCurrentConnectState],
            HiiString,
            NULL
            );

    } else if (gConnectState == WIFI_CONNECT_STATE_FAILED) {

        // String of Message "Connection Failed"
        ErrorMsg = WifiSetupHiiGetString (
            gWifiHiiHandle,
            gStrTokenWifiSetup[StrTokenConnectionFailedMessage],
            NULL
            );

        HiiSetString (
            gWifiHiiHandle,
            gStrTokenWifiSetup[StrTokenCurrentConnectTitle],
            ErrorMsg,
            NULL
            );

        HiiSetString (
            gWifiHiiHandle,
            gStrTokenWifiSetup[StrTokenCurrentConnectState],
            HiiString,
            NULL
            );

    } else if (gConnectState == WIFI_CONNECT_STATE_BUSY) {

        // String of Message "Device is Busy..."
        ErrorMsg = WifiSetupHiiGetString (
            gWifiHiiHandle,
            gStrTokenWifiSetup[StrTokenDeviceBusyMessage],
            NULL
            );

        HiiSetString (
            gWifiHiiHandle,
            gStrTokenWifiSetup[StrTokenCurrentConnectTitle],
            ErrorMsg,
            NULL
            );

        SetNoConnectionMsg ();

    }

    for (Index = 0; Index < MAX_VALID_NODES_COUNT; Index++) {
        gWifiSetupVar.ValidList[Index]      = FALSE;
        gWifiSetupVar.SupportList[Index]    = FALSE;
    }

    Status = CheckAmiPostManagerProtocol ();
    if (EFI_ERROR (Status)) {
        gAmiPostMgr = NULL;
    }

    // Keep original string
    gStrScanList = WifiSetupHiiGetString (
            gWifiHiiHandle,
            gStrTokenWifiSetup[StrTokenScanList],
            NULL
            );
    // Let the string is gone
    HiiSetString (
        gWifiHiiHandle,
        gStrTokenWifiSetup[StrTokenScanList],
        L" ",
        NULL
        );

    Status = gRT->SetVariable (
        WIFI_SETUP_VARIABLE_NAME,
        &gSetupGuid,
        gVariableAttributes,
        VariableSize,
        &gWifiSetupVar
        );
    if (EFI_ERROR (Status)) {
        WIFI_DEBUG (
            DEBUG_ERROR,
            "[%a] Set variable %r\n",
            __FUNCTION__, Status
            );
    }

    if (ErrorMsg != NULL) {
        FreePool (ErrorMsg);
    }
}

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
