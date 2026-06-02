//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
    @file WifiSetup.c
    AMI Wi-Fi Setup file.
**/

#include "WifiSetup.h"
#include "DxeWifiSetupImplLib.h"

#include <Setup.h>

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
WifiScanCallback (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          Class,
    IN  UINT16          SubClass,
    IN  UINT16          Key
    )
{
    CALLBACK_PARAMETERS *Callback = NULL;

    Callback = GetCallbackParameters ();

    if (!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING)
        return;

    // Call the real implementations
    WifiScanCallbackImpl (HiiHandle, Class, SubClass, Key);
}

/**
    Connect to Wi-Fi Node.

    @param[in]  HiiHandle HII handle of formset.
    @param[in]  Class     Class of formset.
    @param[in]  SubClass  Subclass of formset.
    @param[in]  Key       Id of setup control.

    @retval None

**/
VOID
EFIAPI
WifiConnectCallback (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          Class,
    IN  UINT16          SubClass,
    IN  UINT16          Key
    )
{
    CALLBACK_PARAMETERS *Callback = NULL;
    UINTN               Index     = 0;

    Callback = GetCallbackParameters ();

    if (!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING)
        return;

    switch (Key) {
    case WIFI_VALID_NODE_1_KEY :
        Index = 0;
        break;
    case WIFI_VALID_NODE_2_KEY :
        Index = 1;
        break;
    case WIFI_VALID_NODE_3_KEY :
        Index = 2;
        break;
    case WIFI_VALID_NODE_4_KEY :
        Index = 3;
        break;
    case WIFI_VALID_NODE_5_KEY :
        Index = 4;
        break;
    case WIFI_VALID_NODE_6_KEY :
        Index = 5;
        break;
    case WIFI_VALID_NODE_7_KEY :
        Index = 6;
        break;
    case WIFI_VALID_NODE_8_KEY :
        Index = 7;
        break;
    case WIFI_VALID_NODE_9_KEY :
        Index = 8;
        break;
    case WIFI_VALID_NODE_10_KEY :
        Index = 9;
        break;
    case WIFI_VALID_NODE_11_KEY :
        Index = 10;
        break;
    case WIFI_VALID_NODE_12_KEY :
        Index = 11;
        break;
    case WIFI_VALID_NODE_13_KEY :
        Index = 12;
        break;
    case WIFI_VALID_NODE_14_KEY :
        Index = 13;
        break;
    case WIFI_VALID_NODE_15_KEY :
        Index = 14;
        break;
    case WIFI_VALID_NODE_16_KEY :
        Index = 15;
        break;
    case WIFI_VALID_NODE_17_KEY :
        Index = 16;
        break;
    case WIFI_VALID_NODE_18_KEY :
        Index = 17;
        break;
    case WIFI_VALID_NODE_19_KEY :
        Index = 18;
        break;
    case WIFI_VALID_NODE_20_KEY :
        Index = 19;
        break;

    default :
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Wifi Connect Key Error\n", __FUNCTION__);
        return;
    }

    // Call the real implementations
    WifiConnectCallbackImpl (HiiHandle, Class, SubClass, Index);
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
WifiDisconnectCallback (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          Class,
    IN  UINT16          SubClass,
    IN  UINT16          Key
    )
{
    CALLBACK_PARAMETERS *Callback = NULL;

    Callback = GetCallbackParameters ();

    if (!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING)
        return;

    // Call the real implementations
    WifiDisconnectCallbackImpl (HiiHandle, Class, SubClass, Key);
}

/**
    Select the EAP related file in the specified directory.

    @param[in]  HiiHandle HII handle of formset.
    @param[in]  Class     Class of formset.
    @param[in]  SubClass  Subclass of formset.
    @param[in]  Key       Id of setup control.

    @retval None

**/
VOID
EFIAPI
WifiEapSelectFileCallback (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          Class,
    IN  UINT16          SubClass,
    IN  UINT16          Key
    )
{
    CALLBACK_PARAMETERS *Callback = NULL;
    UINT16 FileType;
    BOOLEAN AddConfig = FALSE;

    Callback = GetCallbackParameters ();

    if (!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING)
        return;

    switch (Key) {

    case WIFI_SELECT_CA_CERT_FILE:
        FileType = EapFileTypeCACert;
        break;
    case WIFI_SELECT_CLIENT_CERT_FILE:
        FileType = EapFileTypeClientCert;
        break;
    case WIFI_EAP_PRIVATE_KEY:
        FileType = EapFileTypeClientCertPrivateKey;
        break;
    case WIFI_ADD_SELECT_CA_CERT_FILE:
        FileType = EapFileTypeCACert;
        AddConfig = TRUE;
        break;
    case WIFI_ADD_SELECT_CLIENT_CERT_FILE:
        FileType = EapFileTypeClientCert;
        AddConfig = TRUE;
        break;
    case WIFI_ADD_EAP_PRIVATE_KEY:
        FileType = EapFileTypeClientCertPrivateKey;
        AddConfig = TRUE;
        break;
    default:
        return;
    }
    // Call the real implementations
    WifiEapSelectFileCallbackImpl (HiiHandle, FileType, AddConfig);
}

/**
    Configure the string for Wi-Fi Setup.

    @param[in]  HiiHandle HII handle of formset.
    @param[in]  Class     Class of formset.
    @param[in]  SubClass  Subclass of formset.
    @param[in]  Key       Id of setup control.

    @retval None

**/
VOID
EFIAPI
WifiStringCallback (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          Class,
    IN  UINT16          SubClass,
    IN  UINT16          Key
    )
{
    CALLBACK_PARAMETERS *Callback = NULL;
    UINT16 DataType;
    BOOLEAN AddConfig = FALSE;

    Callback = GetCallbackParameters ();

    if (!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING)
        return;

    switch (Key) {

    case WIFI_EAP_IDENTITY:
        DataType = DataTypeEapIdentity;
        break;
    case WIFI_EAP_PASSWORD:
        DataType = DataTypeEapPassword;
        break;
    case WIFI_EAP_PRIVATE_KEY_PASSWORD:
        DataType = DataTypeEapPrivKeyPassword;
        break;
    case WIFI_ADD_EAP_IDENTITY:
        DataType = DataTypeEapIdentity;
        AddConfig = TRUE;
        break;
    case WIFI_ADD_EAP_PASSWORD:
        DataType = DataTypeEapPassword;
        AddConfig = TRUE;
        break;
    case WIFI_ADD_EAP_PRIVATE_KEY_PASSWORD:
        DataType = DataTypeEapPrivKeyPassword;
        AddConfig = TRUE;
        break;
    case WIFI_ADD_PASSWORD:
        DataType = DataTypePskPassword;
        AddConfig = TRUE;
        break;
    default:
        return;
    }
    // Call the real implementations
    WifiStringCallbackImpl (HiiHandle, DataType, AddConfig);
}

/**
    Wi-Fi add network configuration.

    @param[in]  HiiHandle HII handle of formset.
    @param[in]  Class     Class of formset.
    @param[in]  SubClass  Subclass of formset.
    @param[in]  Key       Id of setup control.

    @retval EFI_SUCCESS Enter Wi-Fi Add Network Configuration form.
    @retval Other       Fail to enter the form.

**/
EFI_STATUS
EFIAPI
WifiAddNetworkConfigCallback (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          Class,
    IN  UINT16          SubClass,
    IN  UINT16          Key
    )
{
    CALLBACK_PARAMETERS *Callback = NULL;

    Callback = GetCallbackParameters ();

    if (!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING)
        return EFI_NOT_READY;

    // Call the real implementations
    return WifiAddNetworkConfigCallbackImpl (HiiHandle);
}

/**
    Wi-Fi Add Network form initialization.

    @param[in]  HiiHandle HII handle of formset.
    @param[in]  Class     Class of formset.
    @param[in]  SubClass  Subclass of formset.
    @param[in]  Key       Id of setup control.

    @retval None

**/
VOID
EFIAPI
WifiAddNetworkCallback (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          Class,
    IN  UINT16          SubClass,
    IN  UINT16          Key
    )
{

    CALLBACK_PARAMETERS *Callback = NULL;

    Callback = GetCallbackParameters ();

    if (!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING)
        return;

    // Call the real implementations
    WifiAddNetworkCallbackImpl (HiiHandle);

}

/**
    Display manually added SSID and order.

    @param[in]  HiiHandle HII handle of formset.
    @param[in]  Class     Class of formset.
    @param[in]  SubClass  Subclass of formset.
    @param[in]  Key       Id of setup control.

    @retval None

**/
VOID
EFIAPI
WifiManageNetworkCallback (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          Class,
    IN  UINT16          SubClass,
    IN  UINT16          Key
    )
{
    CALLBACK_PARAMETERS *Callback = NULL;
    UINT16   StrTokenManagerWifiList[AMI_HI_PRI_APXX_MAX_COUNT]  =
    {
        STRING_TOKEN (STR_WIFI_AP_OPTION0),
        STRING_TOKEN (STR_WIFI_AP_OPTION1),
        STRING_TOKEN (STR_WIFI_AP_OPTION2),
        STRING_TOKEN (STR_WIFI_AP_OPTION3),
        STRING_TOKEN (STR_WIFI_AP_OPTION4)
    };

    Callback = GetCallbackParameters ();

    if (!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING)
        return;

    // Call the real implementations
    WifiManageNetworkCallbackImpl (HiiHandle, StrTokenManagerWifiList);
}

/**
    Adjust the order of high priority Wi-Fi network connection.

    @param[in]  HiiHandle HII handle of formset.
    @param[in]  Class     Class of formset.
    @param[in]  SubClass  Subclass of formset.
    @param[in]  Key       Id of setup control.

    @retval None

**/
VOID
EFIAPI
WifiManageOptionCallback (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          Class,
    IN  UINT16          SubClass,
    IN  UINT16          Key
    )
{
    CALLBACK_PARAMETERS *Callback = NULL;
    UINTN               SelectIndex;

    Callback = GetCallbackParameters ();

    if (!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING)
        return;

    switch (Key) {
    case WIFI_AP_OPTION0_KEY:
        SelectIndex = 0;
        break;
    case WIFI_AP_OPTION1_KEY:
        SelectIndex = 1;
        break;
    case WIFI_AP_OPTION2_KEY:
        SelectIndex = 2;
        break;
    case WIFI_AP_OPTION3_KEY:
        SelectIndex = 3;
        break;
    case WIFI_AP_OPTION4_KEY:
        SelectIndex = 4;
        break;
    default :
        WIFI_DEBUG (DEBUG_ERROR, "[%a] Wifi Connect Key Error\n", __FUNCTION__);
        return;
    }

    // Call the real implementations
    WifiManageOptionCallbackImpl (HiiHandle, SelectIndex, Callback->Value->u8);
}

/**
    Delete the selected SSID option.

    @param[in]  HiiHandle HII handle of formset.
    @param[in]  Class     Class of formset.
    @param[in]  SubClass  Subclass of formset.
    @param[in]  Key       Id of setup control.

    @retval None

**/
VOID
EFIAPI
WifiManageOptionDeletionCallback (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          Class,
    IN  UINT16          SubClass,
    IN  UINT16          Key
    )
{
    CALLBACK_PARAMETERS *Callback = NULL;

    Callback = GetCallbackParameters ();

    if (!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGED)
        return;

    // Call the real implementations
    WifiManageOptionDeletionCallbackImpl (HiiHandle);
}

/**
    Commit and save the adjusted high priority connection order.

    @param[in]  HiiHandle HII handle of formset.
    @param[in]  Class     Class of formset.
    @param[in]  SubClass  Subclass of formset.
    @param[in]  Key       Id of setup control.

    @retval None

**/
VOID
EFIAPI
WifiManageOptionSaveCallback (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          Class,
    IN  UINT16          SubClass,
    IN  UINT16          Key
    )
{
    EFI_STATUS Status;
    CALLBACK_PARAMETERS *Callback = NULL;

    UINT16   StrTokenManagerWifiList[5]  =
    {
        STRING_TOKEN (STR_WIFI_AP_OPTION0),
        STRING_TOKEN (STR_WIFI_AP_OPTION1),
        STRING_TOKEN (STR_WIFI_AP_OPTION2),
        STRING_TOKEN (STR_WIFI_AP_OPTION3),
        STRING_TOKEN (STR_WIFI_AP_OPTION4)
    };

    Callback = GetCallbackParameters ();

    if (!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING)
        return;

    // Call the real implementations
    Status = WifiManageOptionSaveCallbackImpl (HiiHandle);
    if (EFI_ERROR (Status)) {
        return;
    }

    WifiManageNetworkCallbackImpl (HiiHandle, StrTokenManagerWifiList);

}

/**
    Commit and save Wi-Fi Add Network configuration.

    @param[in]  HiiHandle HII handle of formset.
    @param[in]  Class     Class of formset.
    @param[in]  SubClass  Subclass of formset.
    @param[in]  Key       Id of setup control.

    @retval None

**/
VOID
EFIAPI
WifiAddNetworkSaveConfigCallback (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          Class,
    IN  UINT16          SubClass,
    IN  UINT16          Key
    )
{
    EFI_STATUS Status;
    CALLBACK_PARAMETERS *Callback = NULL;

    Callback = GetCallbackParameters ();

    if (!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING)
        return;

    // Call the real implementations
    Status = WifiAddNetworkSaveConfigCallbackImpl (HiiHandle);
    if (EFI_ERROR (Status)) {
        return;
    }

    WifiAddNetworkCallbackImpl (HiiHandle);

}

/**
    Initializes the Wi-Fi related setup option values.

    @param[in]  HiiHandle Handle to HII database.
    @param[in]  Class     Indicates the setup class.

    @retval None

**/
VOID
EFIAPI
InitWifiStrings (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          Class
    )
{

    EFI_GUID SetupGuid  = SETUP_GUID;
    UINT16 StrTokenWifiSetup[StrTokenEnd] =
    {
        // Please match WIFI_SETUP_STRING_TOKEN in DxeWifiSetupImplLib.h
        STRING_TOKEN(STR_WIFI_SCAN_TITLE),
        STRING_TOKEN(STR_WIFI_SCAN_MESSAGE),
        STRING_TOKEN(STR_WIFI_SCAN_ERROR_MESSAGE),
        STRING_TOKEN(STR_WIFI_SCAN_LIST),
        STRING_TOKEN(STR_WIFI_CONNECT_TITLE),
        STRING_TOKEN(STR_WIFI_CONNECT_MESSAGE),
        STRING_TOKEN(STR_WIFI_CURRENT_CONNECT_TITLE),
        STRING_TOKEN(STR_WIFI_CURRENT_CONNECT_MESSAGE),
        STRING_TOKEN(STR_WIFI_CURRENT_CONNECT_STATE),
        STRING_TOKEN(STR_WIFI_CONNECT_ERROR_MESSAGE),
        STRING_TOKEN(STR_WIFI_CLEAR_STATE_MESSAGE),
        STRING_TOKEN(STR_WIFI_DISCONNECT_MESSAGE),
        STRING_TOKEN(STR_WIFI_DISCONNECT_ACTION_TITLE),
        STRING_TOKEN(STR_WIFI_DISCONNECT_ACTION_MESSAGE),
        STRING_TOKEN(STR_WIFI_DISCONNECT_ERROR_MESSAGE),
        STRING_TOKEN(STR_WIFI_CLEAR_CONNECTION_ERROR_MESSAGE),
        STRING_TOKEN(STR_WIFI_NO_DEVICE_MESSAGE),
        STRING_TOKEN(STR_WIFI_CONNECTING_AND_RETRY_MESSAGE),
        STRING_TOKEN(STR_WIFI_PASSWORD_TITLE),
        STRING_TOKEN(STR_WIFI_PASSWORD_EMPTY_MESSAGE),
        STRING_TOKEN(STR_WIFI_PASSWORD_SET_FAILD_MESSAGE),
        STRING_TOKEN(STR_WIFI_NO_AP_MESSAGE),
        STRING_TOKEN(STR_WIFI_STOP_RECONNECT_ACTION_MESSAGE),
        STRING_TOKEN(STR_WIFI_STOP_RECONNECT_MESSAGE),
        STRING_TOKEN(STR_WIFI_CHECK_DEVICE_TITLE),
        STRING_TOKEN(STR_WIFI_CHECK_DEVICE_MESSAGE),
        STRING_TOKEN(STR_WIFI_EAP_CONFIGURATION),
        STRING_TOKEN(STR_WIFI_EAP_METHOD_TITLE),
        STRING_TOKEN(STR_WIFI_EAP_PHASE2_AUTH_TITLE),
        STRING_TOKEN(STR_WIFI_EAP_IDENTITY_TITLE),
        STRING_TOKEN(STR_WIFI_EAP_PASSWORD),
        STRING_TOKEN(STR_WIFI_EAP_CA_CERT),
        STRING_TOKEN(STR_WIFI_EAP_CLIENT_CERT),
        STRING_TOKEN(STR_WIFI_EAP_PRIVATE_KEY),
        STRING_TOKEN(STR_WIFI_EAP_PRIVATE_KEY_PWD),
        STRING_TOKEN(STR_WIFI_EAP_ERROR_TITLE),
        STRING_TOKEN(STR_WIFI_EAP_IDENTITY_EMPTY_MESSAGE),
        STRING_TOKEN(STR_WIFI_EAP_MISSING_PARAMETERS),
        STRING_TOKEN(STR_WIFI_EAP_METHOD_UNSUPPORTED),
        STRING_TOKEN(STR_WIFI_EAP_CONFIGURATION_FAILED),
        STRING_TOKEN(STR_WIFI_EAP_GET_FILE_FAILED),
        STRING_TOKEN(STR_WIFI_EAP_ENTER_IDENTITY_TITLE),
        STRING_TOKEN(STR_WIFI_EAP_FILE_EXISTS_MESSAGE),
        STRING_TOKEN(STR_WIFI_OPERATION_TIMEOUT_MESSAGE),
        STRING_TOKEN(STR_WIFI_DEVICE_BUSY_MESSAGE),
        STRING_TOKEN(STR_WIFI_CONNECTION_FAILED_MESSAGE),
        STRING_TOKEN(STR_WIFI_RECONNECTING_MESSAGE),
        STRING_TOKEN(STR_WIFI_CONNECTION_LOST_MESSAGE),
        STRING_TOKEN(STR_WIFI_ADD_NETWORK_CONFIG_TITLE),
        STRING_TOKEN(STR_WIFI_ADD_NETWORK),
        STRING_TOKEN(STR_WIFI_ADD_COMMIT_AND_SAVE_SUCCESS),
        STRING_TOKEN(STR_WIFI_ADD_COMMIT_AND_SAVE_FAIL),
        STRING_TOKEN(STR_WIFI_ADD_SSID_EXISTS_MESSAGE),
        STRING_TOKEN(STR_WIFI_MANAGE_NETWORK),
        STRING_TOKEN(STR_WIFI_MANAGE_NETWORK_DELETE_WARNING),
        STRING_TOKEN(STR_WIFI_AUTO_CONNECT_DISABLE_WARNING),
        STRING_TOKEN(STR_WIFI_NETWORK_STACK_DISABLE_WARNING)
    };

    UINT16 StrTokenWifiValidList[MAX_VALID_NODES_COUNT] =
    {
        STRING_TOKEN (STR_WIFI_VALID_NODE_1),  STRING_TOKEN (STR_WIFI_VALID_NODE_2),
        STRING_TOKEN (STR_WIFI_VALID_NODE_3),  STRING_TOKEN (STR_WIFI_VALID_NODE_4),
        STRING_TOKEN (STR_WIFI_VALID_NODE_5),  STRING_TOKEN (STR_WIFI_VALID_NODE_6),
        STRING_TOKEN (STR_WIFI_VALID_NODE_7),  STRING_TOKEN (STR_WIFI_VALID_NODE_8),
        STRING_TOKEN (STR_WIFI_VALID_NODE_9),  STRING_TOKEN (STR_WIFI_VALID_NODE_10),
        STRING_TOKEN (STR_WIFI_VALID_NODE_11), STRING_TOKEN (STR_WIFI_VALID_NODE_12),
        STRING_TOKEN (STR_WIFI_VALID_NODE_13), STRING_TOKEN (STR_WIFI_VALID_NODE_14),
        STRING_TOKEN (STR_WIFI_VALID_NODE_15), STRING_TOKEN (STR_WIFI_VALID_NODE_16),
        STRING_TOKEN (STR_WIFI_VALID_NODE_17), STRING_TOKEN (STR_WIFI_VALID_NODE_18),
        STRING_TOKEN (STR_WIFI_VALID_NODE_19), STRING_TOKEN (STR_WIFI_VALID_NODE_20),
    };

    // Call the real implementations
    InitWifiStringsImpl (HiiHandle, Class, &SetupGuid, StrTokenWifiSetup, StrTokenWifiValidList);
}

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
