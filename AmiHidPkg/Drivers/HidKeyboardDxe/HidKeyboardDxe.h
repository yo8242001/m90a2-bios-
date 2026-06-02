//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file HidKeyboardDxe.h
    AMI Hid Service driver header file.

**/

#ifndef _HID_KEYBOARD_DXE_H_
#define _HID_KEYBOARD_DXE_H_

#include <Uefi.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiDriverEntryPoint.h>
#include <Library/UefiLib.h>
#include <Protocol/DriverBinding.h>
#include <Protocol/ComponentName2.h>
#include <Protocol/ComponentName.h>
#include <Library/BaseLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Protocol/AmiHidDevice.h>

#ifdef AMI_KEYCODE_SUPPORT
#include <Protocol/AmiKeycode.h>
#endif

#define TIMER_MSEC                  10000
#define HID_KB_REPEAT_DELAY         (500 * TIMER_MSEC)
#define HID_KB_REPEAT_RATE          (33 * TIMER_MSEC)

#define HID_L_CTRL_BIT_MASK         BIT0
#define HID_L_SFT_BIT_MASK          BIT1
#define HID_L_ALT_BIT_MASK          BIT2
#define HID_L_GUI_BIT_MASK          BIT3
#define HID_R_CTRL_BIT_MASK         BIT4
#define HID_R_SFT_BIT_MASK          BIT5
#define HID_R_ALT_BIT_MASK          BIT6
#define HID_R_GUI_BIT_MASK          BIT7

#define HID_MAX_KB_BUFFER           32

typedef struct {
   UINT8    MaskBit;
   UINT8    ModKeyCode;
} HID_KB_MOD_TBL;

typedef struct  {
    UINT8                   HidKeyCode;
    UINT16                  ScanCode;
    CHAR16                  Unicode;
    CHAR16                  ShiftedUnicode;
    EFI_KEY                 EfiKey;
    UINT8                   PS2ScanCode;
    UINT32                  ShiftState;
    EFI_KEY_TOGGLE_STATE    ToggleState;
} HID_KEY_MAP;

typedef struct {
    UINT8       NumLock    : 1;
    UINT8       CapsLock   : 1;
    UINT8       ScrollLock : 1;
    UINT8       Reserved   : 5;
} HID_LED_MAP;

typedef struct {
    UINT8       KeyCode;
    BOOLEAN     Pressed;
} HID_KEY;

typedef struct {
    HID_KEY     Buffer[HID_MAX_KB_BUFFER];
    UINT8       Head;
    UINT8       Tail;
} HID_KEY_BUFFER;

typedef enum {
    MOD_KEY_FIELD = 0,
    GENERAL_KEY_FIELD,
    HID_KB_LED_FIELD ,
    MAX_KEY_FIELDS   ,
} HID_KEY_FIELD_TYPE;

typedef struct {
    UINTN                                 Signature;
    EFI_KEY_DATA                          KeyData;
    EFI_KEY_NOTIFY_FUNCTION               KeyNotificationFn;
    EFI_EVENT                             KeyNotifyProcessEvent;
    LIST_ENTRY                            NotifyEntry;
} KEYBOARD_CONSOLE_IN_EX_NOTIFY;

typedef struct {
    UINTN                               Signature;
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL      SimpleInput;
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL   SimpleInputEx;

#ifdef AMI_KEYCODE_SUPPORT
    AMI_EFIKEYCODE_PROTOCOL             KeycodeInput;
#endif

    LIST_ENTRY                          NotifyList;

    EFI_EVENT                           HidKeyRepeatEvent;
    EFI_EVENT                           HidLedEvent;
    EFI_EVENT                           ResetSystemEvent;
    HID_KEY                             RepeatKey;
    HID_LED_MAP                         KbLedMap;
    BOOLEAN                             IsSupportPartialKey;
    EFI_KEY_STATE                       KeyState;
    EFI_KEY_STATE                       NewKeyState;

    HID_KEY_BUFFER                      HidKeyBuffer;
    AMI_HID_DEVICE_PROTOCOL             *HidDevice;


    HID_REPORT                          *HidReport[HID_REPORT_TYPES_MAX];
    UINT8                               ReportId;
    HID_REPORT_FIELD                    *KeyFiled[MAX_KEY_FIELDS];
    UINT8                               *PrevKeyCodeArray[MAX_KEY_FIELDS];
} HID_KB_DEV;

#define HID_KB_DEV_SIGNATURE  SIGNATURE_32('H','I','D','K')
#define HID_KB_DEV_FROM_THIS(a,b) \
    CR(a, HID_KB_DEV, b, HID_KB_DEV_SIGNATURE)

#define HID_KB_CONSOLE_IN_EX_NOTIFY_SIGNATURE    SIGNATURE_32 ('H', 'K', 'B', 'X')

/**
    Retrieves a Unicode string that is the user readable name of the driver.

    This function retrieves the user readable name of a driver in the form of a
    Unicode string. If the driver specified by This has a user readable name in
    the language specified by Language, then a pointer to the driver name is
    returned in DriverName, and EFI_SUCCESS is returned. If the driver specified
    by This does not support the language specified by Language,
    then EFI_UNSUPPORTED is returned.

    @param  This                  A pointer to the EFI_COMPONENT_NAME2_PROTOCOL or
                                  EFI_COMPONENT_NAME_PROTOCOL instance.
    @param  Language              A pointer to a Null-terminated ASCII string
                                  array indicating the language. This is the
                                  language of the driver name that the caller is
                                  requesting, and it must match one of the
                                  languages specified in SupportedLanguages. The
                                  number of languages supported by a driver is up
                                  to the driver writer. Language is specified
                                  in RFC 4646 or ISO 639-2 language code format.
    @param  DriverName            A pointer to the Unicode string to return.
                                  This Unicode string is the name of the
                                  driver specified by This in the language
                                  specified by Language.

    @retval EFI_SUCCESS           The Unicode string for the Driver specified by
                                  This and the language specified by Language was
                                  returned in DriverName.
    @retval EFI_INVALID_PARAMETER Language is NULL.
    @retval EFI_INVALID_PARAMETER DriverName is NULL.
    @retval EFI_UNSUPPORTED       The driver specified by This does not support
                                  the language specified by Language.

**/
EFI_STATUS
EFIAPI
AmiHidKeyboardGetDriverName (
    IN  EFI_COMPONENT_NAME2_PROTOCOL  *This,
    IN  CHAR8                        *Language,
    OUT CHAR16                       **DriverName
    );

/**
    Retrieves a Unicode string that is the user readable name of the controller
    that is being managed by a driver.

    This function retrieves the user readable name of the controller specified by
    ControllerHandle and ChildHandle in the form of a Unicode string. If the
    driver specified by This has a user readable name in the language specified by
    Language, then a pointer to the controller name is returned in ControllerName,
    and EFI_SUCCESS is returned.  If the driver specified by This is not currently
    managing the controller specified by ControllerHandle and ChildHandle,
    then EFI_UNSUPPORTED is returned.  If the driver specified by This does not
    support the language specified by Language, then EFI_UNSUPPORTED is returned.

    @param  This                  A pointer to the EFI_COMPONENT_NAME2_PROTOCOL or
                                  EFI_COMPONENT_NAME_PROTOCOL instance.
    @param  ControllerHandle      The handle of a controller that the driver
                                  specified by This is managing.  This handle
                                  specifies the controller whose name is to be
                                  returned.
    @param  ChildHandle           The handle of the child controller to retrieve
                                  the name of.  This is an optional parameter that
                                  may be NULL.  It will be NULL for device
                                  drivers.  It will also be NULL for a bus drivers
                                  that wish to retrieve the name of the bus
                                  controller.  It will not be NULL for a bus
                                  driver that wishes to retrieve the name of a
                                  child controller.
    @param  Language              A pointer to a Null-terminated ASCII string
                                  array indicating the language.  This is the
                                  language of the driver name that the caller is
                                  requesting, and it must match one of the
                                  languages specified in SupportedLanguages. The
                                  number of languages supported by a driver is up
                                  to the driver writer. Language is specified in
                                  RFC 4646 or ISO 639-2 language code format.
    @param  ControllerName        A pointer to the Unicode string to return.
                                  This Unicode string is the name of the
                                  controller specified by ControllerHandle and
                                  ChildHandle in the language specified by
                                  Language from the point of view of the driver
                                  specified by This.

    @retval EFI_SUCCESS           The Unicode string for the user readable name in
                                  the language specified by Language for the
                                  driver specified by This was returned in
                                  DriverName.
    @retval EFI_INVALID_PARAMETER ControllerHandle is NULL.
    @retval EFI_INVALID_PARAMETER ChildHandle is not NULL and it is not a valid
                                  EFI_HANDLE.
    @retval EFI_INVALID_PARAMETER Language is NULL.
    @retval EFI_INVALID_PARAMETER ControllerName is NULL.
    @retval EFI_UNSUPPORTED       The driver specified by This is not currently
                                  managing the controller specified by
                                  ControllerHandle and ChildHandle.
    @retval EFI_UNSUPPORTED       The driver specified by This does not support
                                  the language specified by Language.

**/
EFI_STATUS
EFIAPI
AmiHidKeyboardGetControllerName (
    IN  EFI_COMPONENT_NAME2_PROTOCOL                     *This,
    IN  EFI_HANDLE                                      ControllerHandle,
    IN  EFI_HANDLE                                      ChildHandle        OPTIONAL,
    IN  CHAR8                                           *Language,
    OUT CHAR16                                          **ControllerName
    );
/**
    Tests to see if this driver supports a given controller. If a child device is provided,
    it further tests to see if this driver supports creating a handle for the specified child device.

    This function checks to see if the driver specified by This supports the device specified by
    ControllerHandle. Drivers will typically use the device path attached to
    ControllerHandle and/or the services from the bus I/O abstraction attached to
    ControllerHandle to determine if the driver supports ControllerHandle. This function
    may be called many times during platform initialization. In order to reduce boot times, the tests
    performed by this function must be very small, and take as little time as possible to execute. This
    function must not change the state of any hardware devices, and this function must be aware that the
    device specified by ControllerHandle may already be managed by the same driver or a
    different driver. This function must match its calls to AllocatePages() with FreePages(),
    AllocatePool() with FreePool(), and OpenProtocol() with CloseProtocol().
    Since ControllerHandle may have been previously started by the same driver, if a protocol is
    already in the opened state, then it must not be closed with CloseProtocol(). This is required
    to guarantee the state of ControllerHandle is not modified by this function.

    @param[in]  This                 A pointer to the EFI_DRIVER_BINDING_PROTOCOL instance.
    @param[in]  ControllerHandle     The handle of the controller to test. This handle
                                     must support a protocol interface that supplies
                                     an I/O abstraction to the driver.
    @param[in]  RemainingDevicePath  A pointer to the remaining portion of a device path.  This
                                     parameter is ignored by device drivers, and is optional for bus
                                     drivers. For bus drivers, if this parameter is not NULL, then
                                     the bus driver must determine if the bus controller specified
                                     by ControllerHandle and the child controller specified
                                     by RemainingDevicePath are both supported by this
                                     bus driver.

    @retval EFI_SUCCESS              The device specified by ControllerHandle and
                                     RemainingDevicePath is supported by the driver specified by This.
    @retval EFI_ALREADY_STARTED      The device specified by ControllerHandle and
                                     RemainingDevicePath is already being managed by the driver
                                     specified by This.
    @retval EFI_ACCESS_DENIED        The device specified by ControllerHandle and
                                     RemainingDevicePath is already being managed by a different
                                     driver or an application that requires exclusive access.
                                     Currently not implemented.
    @retval EFI_UNSUPPORTED          The device specified by ControllerHandle and
                                     RemainingDevicePath is not supported by the driver specified by This.
**/
EFI_STATUS
EFIAPI
AmiHidKeyboardSupported (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath
    );

/**
    Starts a device controller or a bus controller.

    The Start() function is designed to be invoked from the EFI boot service ConnectController().
    As a result, much of the error checking on the parameters to Start() has been moved into this
    common boot service. It is legal to call Start() from other locations,
    but the following calling restrictions must be followed or the system behavior will not be deterministic.
    1. ControllerHandle must be a valid EFI_HANDLE.
    2. If RemainingDevicePath is not NULL, then it must be a pointer to a naturally aligned
       EFI_DEVICE_PATH_PROTOCOL.
    3. Prior to calling Start(), the Supported() function for the driver specified by This must
       have been called with the same calling parameters, and Supported() must have returned EFI_SUCCESS.

    @param[in]  This                 A pointer to the EFI_DRIVER_BINDING_PROTOCOL instance.
    @param[in]  ControllerHandle     The handle of the controller to start. This handle
                                     must support a protocol interface that supplies
                                     an I/O abstraction to the driver.
    @param[in]  RemainingDevicePath  A pointer to the remaining portion of a device path.  This
                                     parameter is ignored by device drivers, and is optional for bus
                                     drivers. For a bus driver, if this parameter is NULL, then handles
                                     for all the children of Controller are created by this driver.
                                     If this parameter is not NULL and the first Device Path Node is
                                     not the End of Device Path Node, then only the handle for the
                                     child device specified by the first Device Path Node of
                                     RemainingDevicePath is created by this driver.
                                     If the first Device Path Node of RemainingDevicePath is
                                     the End of Device Path Node, no child handle is created by this
                                     driver.

    @retval EFI_SUCCESS              The device was started.
    @retval EFI_DEVICE_ERROR         The device could not be started due to a device error.Currently not implemented.
    @retval EFI_OUT_OF_RESOURCES     The request could not be completed due to a lack of resources.
    @retval Others                   The driver failded to start the device.

**/
EFI_STATUS
EFIAPI
AmiHidKeyboardStart (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath
    );

/**
    Stops a device controller or a bus controller.

    The Stop() function is designed to be invoked from the EFI boot service DisconnectController().
    As a result, much of the error checking on the parameters to Stop() has been moved
    into this common boot service. It is legal to call Stop() from other locations,
    but the following calling restrictions must be followed or the system behavior will not be deterministic.
    1. ControllerHandle must be a valid EFI_HANDLE that was used on a previous call to this
       same driver's Start() function.
    2. The first NumberOfChildren handles of ChildHandleBuffer must all be a valid
       EFI_HANDLE. In addition, all of these handles must have been created in this driver's
       Start() function, and the Start() function must have called OpenProtocol() on
       ControllerHandle with an Attribute of EFI_OPEN_PROTOCOL_BY_CHILD_CONTROLLER.

    @param[in]  This              A pointer to the EFI_DRIVER_BINDING_PROTOCOL instance.
    @param[in]  ControllerHandle  A handle to the device being stopped. The handle must
                                  support a bus specific I/O protocol for the driver
                                  to use to stop the device.
    @param[in]  NumberOfChildren  The number of child device handles in ChildHandleBuffer.
    @param[in]  ChildHandleBuffer An array of child handles to be freed. May be NULL
                                  if NumberOfChildren is 0.

    @retval EFI_SUCCESS           The device was stopped.
    @retval EFI_DEVICE_ERROR      The device could not be stopped due to a device error.

**/
EFI_STATUS
EFIAPI
AmiHidKeyboardStop (
    IN  EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN  EFI_HANDLE                   Controller,
    IN  UINTN                        NumberOfChildren,
    IN  EFI_HANDLE                   *ChildHandleBuffer
    );

/**
    Install the related protocols for keyboard.
    1). EFI_SIMPLE_TEXT_INPUT_PROTOCOL
    2). EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL
    3). AMI_EFIKEYCODE_PROTOCOL

    @param[in]  This                 A pointer to the EFI_DRIVER_BINDING_PROTOCOL instance.
    @param[in]  Controller     The handle of the controller to start. This handle
                                     must support a protocol interface that supplies
                                     an I/O abstraction to the driver.
    @param[in]  RemainingDevicePath  A pointer to the remaining portion of a device path.  This
                                     parameter is ignored by device drivers, and is optional for bus
                                     drivers. For a bus driver, if this parameter is NULL, then handles
                                     for all the children of Controller are created by this driver.
                                     If this parameter is not NULL and the first Device Path Node is
                                     not the End of Device Path Node, then only the handle for the
                                     child device specified by the first Device Path Node of
                                     RemainingDevicePath is created by this driver.
                                     If the first Device Path Node of RemainingDevicePath is
                                     the End of Device Path Node, no child handle is created by this
                                     driver.

    @retval EFI_SUCCESS              Success to install keyboard protocol.
    @retval Others                   Fail to install keyboard protocol.

**/
EFI_STATUS
EFIAPI
InstallKeyboardProtocol(
    IN  EFI_DRIVER_BINDING_PROTOCOL      *This,
    IN  EFI_HANDLE                       Controller,
    IN  EFI_DEVICE_PATH_PROTOCOL         *DevicePath,
    IN  HID_KB_DEV                       *HidKeyboardDev,
    IN  AMI_HID_DEVICE_PROTOCOL          *HidDevice
    );

extern EFI_COMPONENT_NAME_PROTOCOL   gAmiHidKeyboardComponentName;
extern EFI_COMPONENT_NAME2_PROTOCOL  gAmiHidKeyboardComponentName2;

#endif
//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
