//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
    @file DxeWifiSetupImplLib.h
    AMI Wi-Fi Setup library header file.
**/

#ifndef __WIFI_SETUP_IMPL_LIB_H__
#define __WIFI_SETUP_IMPL_LIB_H__

#include "../Wifi.h"
#include "WifiSetup.h"
#include "../DxeWifiMiscLib.h"
#include "../AmiWifiManagerProtocol.h"
#include "../WifiCfgRwLib.h"

#define WIFI_PROCESSING_CHECK_TIMEOUT           30

#define WIFI_DEFAULT_LANGUAGE                   "en-US"

/**
    Wifi Setup string token for HiiSetString dynamically.
**/
enum WIFI_SETUP_STRING_TOKEN {
    StrTokenScanTitle,
    StrTokenScanMessage,
    StrTokenScanErrorMessage,
    StrTokenScanList,
    StrTokenConnectTitle,
    StrTokenConnectMessage,
    StrTokenCurrentConnectTitle,
    StrTokenCurrentConnectMessage,
    StrTokenCurrentConnectState,
    StrTokenConnectErrorMessage,
    StrTokenClearStateMessage,
    StrTokenDisconnectMessage,
    StrTokenDisconnectActionTitle,
    StrTokenDisconnectActionMessage,
    StrTokenDisconnectErrorMessage,
    StrTokenClearConnectionErrorMessage,
    StrTokenNoDeviceMessage,
    StrTokenConnectingAndRetryMessage,
    StrTokenPasswordTitle,
    StrTokenPasswordEmptyMessage,
    StrTokenPasswordSetFaildMessage,
    StrTokenNoApMessage,
    StrTokenStopReconnectActionMessage,
    StrTokenStopReconnectMessage,
    StrTokenCheckDeviceTitle,
    StrTokenCheckDeviceMessage,
    StrTokenEapConfiguration,
    StrTokenEapMethod,
    StrTokenEap2ndAuthMethod,
    StrTokenEapIdentity,
    StrTokenEapPassword,
    StrTokenEapCaCert,
    StrTokenEapClientCert,
    StrTokenEapPrivateKey,
    StrTokenEapPrivKeyPwd,
    StrTokenEapErrorTitle,
    StrTokenEapIdentityEmptyMessage,
    StrTokenEapMissingParameters,
    StrTokenEapMethodUnsupported,
    StrTokenEapConfigurationFailed,
    StrTokenEapGetFileFailed,
    StrTokenEapEnterIdentityTitle,
    StrTokenEapFileExistsMessage,
    StrTokenOperationTimeoutMessage,
    StrTokenDeviceBusyMessage,
    StrTokenConnectionFailedMessage,
    StrTokenReconnectingMessage,
    StrTokenConnectionLostMessage,
    StrTokenAddNetworkConfigTitle,
    StrTokenAddNetworkTitle,
    StrTokenAddCommitSaveSuccess,
    StrTokenAddCommitSaveFail,
    StrTokenAddSsidExistsWarn,
    StrTokenManageNetwork,
    StrTokenManageNetworkDelWarn,
    StrTokenAutoConnectDisableWarn,
    StrTokenNetworkStackDisableWarn,
    StrTokenEnd
};

/**
    EAP file type for Wifi Setup.
**/
enum WIFI_SETUP_EAP_FILE_TYPE {
    EapFileTypeCACert = 0x0,
    EapFileTypeClientCert,
    EapFileTypeClientCertPrivateKey,
    EapFileTypeMax
};

/**
    Data type for Wifi Setup.
**/
enum WIFI_SETUP_DATA_TYPE {
    DataTypeEapIdentity = 0x0,
    DataTypeEapPassword,
    DataTypeEapPrivKeyPassword,
    DataTypePskPassword,
    DataTypeSsid
};

/**
    Wifi EAP file information.
**/
typedef struct {
    UINTN                   FileSize;
    CHAR16                  *FileName;
    UINT8                   *File;
} WIFI_SETUP_EAP_FILE_INFO;

/**
    Wifi EAP information set.
**/
typedef struct {
    CHAR16                        EapId[64];
    CHAR16                        EapPwd[64];
    CHAR16                        PrivKeyPwd[64];
    WIFI_SETUP_EAP_FILE_INFO      CaCertFileInfo;
    WIFI_SETUP_EAP_FILE_INFO      ClientCertFileInfo;
    WIFI_SETUP_EAP_FILE_INFO      PrivKeyFileInfo;
} WIFI_SETUP_EAP_INFO_SET;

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
    );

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
    );

/**
    Connect to Wi-Fi Node.

    @param[in]  HiiHandle HII handle of formset.
    @param[in]  Class     Class of formset.
    @param[in]  SubClass  Subclass of formset.
    @param[in]  Index     Index of wifi setup desc info.

    @retval None

**/
VOID
EFIAPI
WifiConnectCallbackImpl (
    IN  EFI_HII_HANDLE  HiiHandle,
    IN  UINT16          Class,
    IN  UINT16          SubClass,
    IN  UINTN           Index
    );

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
    );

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
    );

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
    );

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
    );

/**
    Wi-Fi Add Network form initialization.

    @param[in]  HiiHandle HII handle of formset.

    @retval None

**/
VOID
EFIAPI
WifiAddNetworkCallbackImpl (
    IN  EFI_HII_HANDLE  HiiHandle
    );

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
    );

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
    );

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
    );

/**
    Delete the selected SSID option.

    @param[in]  HiiHandle HII handle of formset.

    @retval None

**/
VOID
EFIAPI
WifiManageOptionDeletionCallbackImpl (
    IN  EFI_HII_HANDLE  HiiHandle
    );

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
    );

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
    );

/****** DO NOT WRITE BELOW THIS LINE *******/
#endif //__WIFI_SETUP_IMPL_LIB_H__

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
