//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
    @file DxeWifiManagerDriver.h
    Declaration of structures and functions for Wi-Fi manager driver.
**/
#ifndef __WIFI_MANAGER_DRIVER_H__
#define __WIFI_MANAGER_DRIVER_H__

#include <Uefi.h>
#include <Token.h>
#include <Library/UefiLib.h>
#include <Protocol/DriverBinding.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>
#include "WifiAutoConnect.h"
#include "AmiWifiManagerProtocol.h"
#include "WifiManagerImpl.h"

#define WIFI_MANAGER_DRIVER_DXE_VERSION  0x01
#define WIFI_MANAGER_DRIVER_SIGNATURE    SIGNATURE_32 ('W', 'M', 'D', 'S')

#define PRIV_DATA_FROM_AMI_WIFI_MANAGER_PROTO(a)  CR (a, WIFI_MANAGER_DRIVER_PRIV_DATA, AmiWifiManagerProtocol, WIFI_MANAGER_DRIVER_SIGNATURE)

typedef struct {
    UINT32                      Signature;
    EFI_HANDLE                  ControllerHandle;
    AMI_WIFI_MANAGER_PROTOCOL   AmiWifiManagerProtocol;
    EFI_EVENT                   Event;
    BOOLEAN                     UserControl;
    UINTN                       HiPriApOrderListSize;
    struct {
        UINT8                   State;
        WIFI_PROPERTY           *Property;
    } Connect;
    AMI_HI_PRI_AP_ORDER         *HiPriApOrderList;
} WIFI_MANAGER_DRIVER_PRIV_DATA;

/**
    Test to see if this driver supports ControllerHandle. This service
    is called by the EFI boot service ConnectController(). In
    order to make drivers as small as possible, there are a few calling
    restrictions for this service. ConnectController() must
    follow these calling restrictions. If any other agent wishes to call
    Supported() it must also follow these calling restrictions.

    @param[in]  This                 Protocol instance pointer.
    @param[in]  ControllerHandle     Handle of device to test.
    @param[in]  DevicePath           Optional parameter use to pick a specific
                                     child device to start.

    @retval EFI_SUCCESS              This driver supports this device.
    @retval EFI_ALREADY_STARTED      This driver is already running on this device.
    @retval Others                   This driver does not support this device.

**/
EFI_STATUS
EFIAPI
WifiManagerDriverBindingSupported (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   ControllerHandle,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath OPTIONAL
    );

/**
    Start this driver on ControllerHandle. This service is called by the
    EFI boot service ConnectController(). In order to make
    drivers as small as possible, there are a few calling restrictions for
    this service. ConnectController() must follow these
    calling restrictions. If any other agent wishes to call Start() it
    must also follow these calling restrictions.

    @param[in]  This                 Protocol instance pointer.
    @param[in]  ControllerHandle     Handle of device to bind driver to.
    @param[in]  RemainingDevicePath  Optional parameter use to pick a specific child
                                     device to start.

    @retval EFI_SUCCESS          This driver is added to ControllerHandle
    @retval other                This driver does not support this device

**/
EFI_STATUS
EFIAPI
WifiManagerDriverBindingStart (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   ControllerHandle,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath OPTIONAL
    );

/**
    Stop this driver on ControllerHandle. This service is called by the
    EFI boot service DisconnectController(). In order to
    make drivers as small as possible, there are a few calling
    restrictions for this service. DisconnectController()
    must follow these calling restrictions. If any other agent wishes
    to call Stop() it must also follow these calling restrictions.

    @param[in]  This              Protocol instance pointer.
    @param[in]  ControllerHandle  Handle of device to stop driver on
    @param[in]  NumberOfChildren  Number of Handles in ChildHandleBuffer. If number of
                                  children is zero stop the entire bus driver.
    @param[in]  ChildHandleBuffer List of Child Handles to Stop.

    @retval EFI_SUCCESS       This driver is removed ControllerHandle
    @retval other             This driver was not removed from this device

**/
EFI_STATUS
EFIAPI
WifiManagerDriverBindingStop (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   ControllerHandle,
    IN UINTN                        NumberOfChildren,
    IN EFI_HANDLE                   *ChildHandleBuffer OPTIONAL
    );

/**
    Retrieves a string that is the user readable name of
    the EFI Driver.

    @param[in]  This        A pointer to the
                            EFI_COMPONENT_NAME2_PROTOCOL instance.
    @param[in]  Language    A pointer to a Null-terminated ASCII string
                            array indicating the language. This is the
                            language of the driver name that the caller
                            is requesting, and it must match one of the
                            languages specified in SupportedLanguages.
                            The number of languages supported by a
                            driver is up to the driver writer. Language
                            is specified in RFC 4646 language code
                            format.
    @param[out]  DriverName A pointer to the string to return.
                            This string is the name of the
                            driver specified by This in the language
                            specified by Language.

    @retval EFI_SUCCESS           The string for the
                                  Driver specified by This and the
                                  language specified by Language
                                  was returned in DriverName.
    @retval EFI_INVALID_PARAMETER Language is NULL.
    @retval EFI_INVALID_PARAMETER DriverName is NULL.
    @retval EFI_UNSUPPORTED       The driver specified by This
                                  does not support the language
                                  specified by Language.

**/
EFI_STATUS
EFIAPI
WifiManagerGetDriverName (
    IN EFI_COMPONENT_NAME2_PROTOCOL  *This,
    IN  CHAR8                        *Language,
    OUT CHAR16                       **DriverName
    );

/**
    Retrieves a string that is the user readable name of
    the controller that is being managed by an EFI Driver.

    @param[in]  This              A pointer to the
                                  EFI_COMPONENT_NAME2_PROTOCOL instance.
    @param[in]  ControllerHandle  The handle of a controller that the
                                  driver specified by This is managing.
                                  This handle specifies the controller
                                  whose name is to be returned.
    @param[in]  ChildHandle       The handle of the child controller to
                                  retrieve the name of.  This is an
                                  optional parameter that may be NULL.
                                  It will be NULL for device drivers.
                                  It will also be NULL for bus
                                  drivers that wish to retrieve the
                                  name of the bus controller.  It will
                                  not be NULL for a bus driver that
                                  wishes to retrieve the name of a
                                  child controller.
    @param[in]  Language          A pointer to a Null-terminated ASCII
                                  string array indicating the language.
                                  This is the language of the driver
                                  name that the caller is requesting,
                                  and it must match one of the
                                  languages specified in
                                  SupportedLanguages. The number of
                                  languages supported by a driver is up
                                  to the driver writer. Language is
                                  specified in RFC 4646 language code
                                  format.
    @param[out]  ControllerName   A pointer to the string to return.
                                  This string is the name of the controller
                                  specified by ControllerHandle and ChildHandle
                                  in the language specified by Language
                                  from the point of view of the driver
                                  specified by This.

    @retval EFI_SUCCESS           The string for the user
                                  readable name in the language
                                  specified by Language for the
                                  driver specified by This was
                                  returned in DriverName.
    @retval EFI_INVALID_PARAMETER ControllerHandle is NULL.
    @retval EFI_INVALID_PARAMETER ChildHandle is not NULL and it
                                  is not a valid EFI_HANDLE.
    @retval EFI_INVALID_PARAMETER Language is NULL.
    @retval EFI_INVALID_PARAMETER ControllerName is NULL.
    @retval EFI_UNSUPPORTED       The driver specified by This is
                                  not currently managing the
                                  controller specified by
                                  ControllerHandle and
                                  ChildHandle.
    @retval EFI_UNSUPPORTED       The driver specified by This
                                  does not support the language
                                  specified by Language.

**/
EFI_STATUS
EFIAPI
WifiManagerGetControllerName (
    IN  EFI_COMPONENT_NAME2_PROTOCOL  *This,
    IN  EFI_HANDLE                    ControllerHandle,
    IN  EFI_HANDLE                    ChildHandle        OPTIONAL,
    IN  CHAR8                         *Language,
    OUT CHAR16                        **ControllerName
    );

#endif //__WIFI_MANAGER_DRIVER_H__

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
