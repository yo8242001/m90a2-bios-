//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
    @file WifiManagerImpl.c
    Implementation of AMI Wi-Fi Manager Protocol interfaces.
**/

#include "DxeWifiManagerDriver.h"
#include <Library/BaseMemoryLib.h>

/**
    A dummy function.

    @param[in]      AmiWifiManagerProtocol  A pointer to the AMI_WIFI_MANAGER_PROTOCOL instance.
    @param[in,out]  Data                    A pointer to the buffer of data that will be returned.
    @param[in,out]  DataSize                On input, indicates the size, in bytes, of the data
                                            buffer specified by Data. On output, indicates the amount
                                            of data actually returned.

    @retval EFI_UNSUPPORTED

**/
STATIC
EFI_STATUS
WifiManagerGetDataDummyMethod (
    IN     AMI_WIFI_MANAGER_PROTOCOL    *AmiWifiManagerProtocol,
    IN OUT VOID                         *Data,
    IN OUT UINTN                        *DataSize
    )
{
    return EFI_UNSUPPORTED;
}

/**
    A dummy function.

    @param[in]  AmiWifiManagerProtocol  A pointer to the AMI_WIFI_MANAGER_PROTOCOL instance.
    @param[in]  Data                    A pointer to the buffer of data that will be set.
    @param[in]  DataSize                Indicates the size, in bytes, of the data buffer specified by Data.

    @retval EFI_UNSUPPORTED

**/
STATIC
EFI_STATUS
WifiManagerSetDataDummyMethod (
    IN AMI_WIFI_MANAGER_PROTOCOL    *AmiWifiManagerProtocol,
    IN VOID                         *Data,
    IN UINTN                        DataSize
    )
{
    return EFI_UNSUPPORTED;
}

/**
    Gets whether the device is currently being operated by the user.

    @param[in]      AmiWifiManagerProtocol  A pointer to the AMI_WIFI_MANAGER_PROTOCOL instance.
    @param[in,out]  Data                    A pointer to the buffer of data that will be returned.
    @param[in,out]  DataSize                On input, indicates the size, in bytes, of the data
                                            buffer specified by Data. On output, indicates the amount
                                            of data actually returned.

    @retval EFI_SUCCESS             The configuration data is got successfully.
    @retval EFI_INVALID_PARAMETER   One or more of the following conditions is TRUE:
                                    AmiWifiManagerProtocol is NULL.
                                    DataSize is NULL.
                                    Data is NULL if *DataSize is not zero.
    @retval EFI_BUFFER_TOO_SMALL    The buffer is too small to hold the data.

**/
STATIC
EFI_STATUS
WifiManagerGetWifiUserControl (
    IN     AMI_WIFI_MANAGER_PROTOCOL    *AmiWifiManagerProtocol,
    IN OUT VOID                         *Data,
    IN OUT UINTN                        *DataSize
    )
{
    WIFI_MANAGER_DRIVER_PRIV_DATA *PrivData;
    BOOLEAN *UserControl;

    if (AmiWifiManagerProtocol == NULL || DataSize == NULL || (Data == NULL && *DataSize != 0)) {
        return EFI_INVALID_PARAMETER;
    }

    if (*DataSize < sizeof (BOOLEAN)) {
        *DataSize = sizeof (BOOLEAN);
        return EFI_BUFFER_TOO_SMALL;
    }

    PrivData = PRIV_DATA_FROM_AMI_WIFI_MANAGER_PROTO (AmiWifiManagerProtocol);

    UserControl = (BOOLEAN *) Data;

    *UserControl = PrivData->UserControl;

    return EFI_SUCCESS;

}

/**
    Sets user control setting.

    @param[in]  AmiWifiManagerProtocol  A pointer to the AMI_WIFI_MANAGER_PROTOCOL instance.
    @param[in]  Data                    A pointer to the buffer of data that will be set.
    @param[in]  DataSize                Indicates the size, in bytes, of the data buffer specified by Data.

    @retval EFI_SUCCESS             The configuration data is set successfully.
    @retval EFI_INVALID_PARAMETER   One or more of the following conditions is TRUE:
                                    AmiWifiManagerProtocol is NULL.
                                    Data is NULL.
    @retval EFI_BAD_BUFFER_SIZE     The DataSize does not match the size of the type indicated by UserControl.

**/
STATIC
EFI_STATUS
WifiManagerSetWifiUserControl (
    IN AMI_WIFI_MANAGER_PROTOCOL    *AmiWifiManagerProtocol,
    IN VOID                         *Data,
    IN UINTN                        DataSize
    )
{
    WIFI_MANAGER_DRIVER_PRIV_DATA *PrivData;
    BOOLEAN *UserControl;

    if (AmiWifiManagerProtocol == NULL || Data  == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    if (DataSize != sizeof (BOOLEAN)) {
        return EFI_BAD_BUFFER_SIZE;
    }

    PrivData = PRIV_DATA_FROM_AMI_WIFI_MANAGER_PROTO (AmiWifiManagerProtocol);

    UserControl = (BOOLEAN *) Data;

    PrivData->UserControl = *UserControl;

    return EFI_SUCCESS;

}

/**
    Gets the connection state in the Wifi manager.

    @param[in]      AmiWifiManagerProtocol  A pointer to the AMI_WIFI_MANAGER_PROTOCOL instance.
    @param[in,out]  Data                    A pointer to the buffer of data that will be returned.
    @param[in,out]  DataSize                On input, indicates the size, in bytes, of the data
                                            buffer specified by Data. On output, indicates the amount
                                            of data actually returned.

    @retval EFI_SUCCESS             The configuration data is got successfully.
    @retval EFI_INVALID_PARAMETER   One or more of the following conditions is TRUE:
                                    AmiWifiManagerProtocol is NULL.
                                    DataSize is NULL.
                                    Data is NULL if *DataSize is not zero.
    @retval EFI_BUFFER_TOO_SMALL    The buffer is too small to hold the data.

**/
STATIC
EFI_STATUS
WifiManagerGetWifiConnectState (
    IN     AMI_WIFI_MANAGER_PROTOCOL    *AmiWifiManagerProtocol,
    IN OUT VOID                         *Data,
    IN OUT UINTN                        *DataSize
    )
{
    WIFI_MANAGER_DRIVER_PRIV_DATA *PrivData;
    UINT8 *ConnectState;

    if (AmiWifiManagerProtocol == NULL || DataSize == NULL || (Data == NULL && *DataSize != 0)) {
        return EFI_INVALID_PARAMETER;
    }

    if (*DataSize < sizeof (UINT8)) {
        *DataSize = sizeof (UINT8);
        return EFI_BUFFER_TOO_SMALL;
    }

    PrivData = PRIV_DATA_FROM_AMI_WIFI_MANAGER_PROTO (AmiWifiManagerProtocol);

    ConnectState = (UINT8 *) Data;

    *ConnectState = PrivData->Connect.State;

    return EFI_SUCCESS;

}

/**
    Sets the connection state to the Wifi manager.

    @param[in]  AmiWifiManagerProtocol  A pointer to the AMI_WIFI_MANAGER_PROTOCOL instance.
    @param[in]  Data                    A pointer to the buffer of data that will be set.
    @param[in]  DataSize                Indicates the size, in bytes, of the data buffer specified by Data.

    @retval EFI_SUCCESS             The configuration data is set successfully.
    @retval EFI_INVALID_PARAMETER   One or more of the following conditions is TRUE:
                                    AmiWifiManagerProtocol is NULL.
                                    Data is NULL.
    @retval EFI_BAD_BUFFER_SIZE     The DataSize does not match the size of the type indicated by UserControl.

**/
STATIC
EFI_STATUS
WifiManagerSetWifiConnectState (
    IN AMI_WIFI_MANAGER_PROTOCOL    *AmiWifiManagerProtocol,
    IN VOID                         *Data,
    IN UINTN                        DataSize
    )
{
    WIFI_MANAGER_DRIVER_PRIV_DATA *PrivData;
    UINT8 *ConnectState;

    if (AmiWifiManagerProtocol == NULL || Data  == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    if (DataSize != sizeof (UINT8)) {
        return EFI_BAD_BUFFER_SIZE;
    }

    PrivData = PRIV_DATA_FROM_AMI_WIFI_MANAGER_PROTO (AmiWifiManagerProtocol);

    ConnectState = (UINT8 *) Data;

    PrivData->Connect.State = *ConnectState;

    return EFI_SUCCESS;

}

/**
    Gets Wifi connection property.

    @param[in]  AmiWifiManagerProtocol  A pointer to the AMI_WIFI_MANAGER_PROTOCOL instance.
    @param[in]  Data                    A pointer to the buffer of data that will be returned.
    @param[in]  DataSize                On input, indicates the size, in bytes, of the data
                                        buffer specified by Data. On output, indicates the amount
                                        of data actually returned.

    @retval EFI_SUCCESS             The Wifi connection information is got successfully.
    @retval EFI_INVALID_PARAMETER   One or more of the following conditions is TRUE:
                                    AmiWifiManagerProtocol is NULL.
                                    DataSize is NULL.
                                    Data is NULL if *DataSize is not zero.
    @retval EFI_BUFFER_TOO_SMALL    The buffer is too small to hold the data.

**/
STATIC
EFI_STATUS
WifiManagerGetWifiProperty (
    IN     AMI_WIFI_MANAGER_PROTOCOL    *AmiWifiManagerProtocol,
    IN OUT VOID                         *Data,
    IN OUT UINTN                        *DataSize
    )
{
    WIFI_MANAGER_DRIVER_PRIV_DATA *PrivData;
    UINTN PropSize;

    if (AmiWifiManagerProtocol == NULL || DataSize == NULL || (Data == NULL && *DataSize != 0)) {
        return EFI_INVALID_PARAMETER;
    }

    PrivData = PRIV_DATA_FROM_AMI_WIFI_MANAGER_PROTO (AmiWifiManagerProtocol);
    if (PrivData->Connect.Property == NULL) {
        return EFI_NOT_FOUND;
    }

    if (Data != NULL && *DataSize == (sizeof (WIFI_PROPERTY_DATA_COMMON) + sizeof (WIFI_PROPERTY_HDR))) {

        PropSize = sizeof (WIFI_PROPERTY_DATA_COMMON) + sizeof (WIFI_PROPERTY_HDR);

    } else if (Data != NULL && *DataSize == (sizeof (WIFI_PROPERTY_DATA_COMMON_EAP) + sizeof (WIFI_PROPERTY_HDR))) {
        if (PrivData->Connect.Property->Data.Common.EncryptType != EncryptTypeWpa2Enterprise) {
            return EFI_INVALID_PARAMETER;
        }

        PropSize = sizeof (WIFI_PROPERTY_DATA_COMMON_EAP) + sizeof (WIFI_PROPERTY_HDR);

    } else if (*DataSize < (PrivData->Connect.Property->Hdr.BufSize + sizeof (WIFI_PROPERTY_HDR))) {

        *DataSize = PrivData->Connect.Property->Hdr.BufSize + sizeof (WIFI_PROPERTY_HDR);
        return EFI_BUFFER_TOO_SMALL;

    } else {

        PropSize = (UINTN)PrivData->Connect.Property->Hdr.BufSize + sizeof (WIFI_PROPERTY_HDR);

    }

    CopyMem (Data, PrivData->Connect.Property, PropSize);

    return EFI_SUCCESS;

}

/**
    Gets Wi-Fi high priority AP order list.

    @param[in]  AmiWifiManagerProtocol  A pointer to the AMI_WIFI_MANAGER_PROTOCOL instance.
    @param[in]  Data                    A pointer to the buffer of data that will be returned.
    @param[in]  DataSize                On input, indicates the size, in bytes, of the data
                                        buffer specified by Data. On output, indicates the amount
                                        of data actually returned.

    @retval EFI_SUCCESS             The Wi-Fi high priority AP order list is got successfully.
    @retval EFI_INVALID_PARAMETER   One or more of the following conditions is TRUE:
                                    AmiWifiManagerProtocol is NULL.
                                    DataSize is NULL.
                                    Data is NULL if *DataSize is not zero.
    @retval EFI_BUFFER_TOO_SMALL    The buffer is too small to hold the data.

**/
STATIC
EFI_STATUS
WifiManagerGetWifiHiPriApOrderList (
    IN     AMI_WIFI_MANAGER_PROTOCOL    *AmiWifiManagerProtocol,
    IN OUT VOID                         *Data,
    IN OUT UINTN                        *DataSize
    )
{
    WIFI_MANAGER_DRIVER_PRIV_DATA *PrivData;

    if (AmiWifiManagerProtocol == NULL || DataSize == NULL || (Data == NULL && *DataSize != 0)) {
        return EFI_INVALID_PARAMETER;
    }

    PrivData = PRIV_DATA_FROM_AMI_WIFI_MANAGER_PROTO (AmiWifiManagerProtocol);

    if (*DataSize < PrivData->HiPriApOrderListSize) {
        *DataSize = PrivData->HiPriApOrderListSize;
        return EFI_BUFFER_TOO_SMALL;
    }

    CopyMem (Data, PrivData->HiPriApOrderList, PrivData->HiPriApOrderListSize);

    return EFI_SUCCESS;

}

/**
    Sets Wifi connection property.

    @param[in]  AmiWifiManagerProtocol  A pointer to the AMI_WIFI_MANAGER_PROTOCOL instance.
    @param[in]  Data                    A pointer to the buffer of data that will be set.
    @param[in]  DataSize                Indicates the size, in bytes, of the data buffer specified by Data.

    @retval EFI_SUCCESS             The configuration data is set successfully.
    @retval EFI_INVALID_PARAMETER   One or more of the following conditions is TRUE:
                                    AmiWifiManagerProtocol is NULL.
                                    Data is NULL.
    @retval EFI_BAD_BUFFER_SIZE     The DataSize does not match the size of the type indicated by WIFI_CONNECTION_INFO.

**/
STATIC
EFI_STATUS
WifiManagerSetWifiProperty (
    IN AMI_WIFI_MANAGER_PROTOCOL    *AmiWifiManagerProtocol,
    IN VOID                         *Data,
    IN UINTN                        DataSize
    )
{
    WIFI_MANAGER_DRIVER_PRIV_DATA *PrivData;
    WIFI_PROPERTY *Property;
    WIFI_PROPERTY *NewProperty;

    if (AmiWifiManagerProtocol == NULL || Data == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    Property = (WIFI_PROPERTY *) Data;
    if (Property->Hdr.Signature != WIFI_PROPERTY_SIGNATURE) {
        return EFI_INVALID_PARAMETER;
    }

    PrivData = PRIV_DATA_FROM_AMI_WIFI_MANAGER_PROTO (AmiWifiManagerProtocol);

    NewProperty = (WIFI_PROPERTY *) AllocateZeroPool (DataSize);
    if (NewProperty == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    // Free previous Property.
    if (PrivData->Connect.Property != NULL) {
        FreePool (PrivData->Connect.Property);
        PrivData->Connect.Property = NULL;
    }

    // Assign a new Property.
    CopyMem (NewProperty, Property, DataSize);
    PrivData->Connect.Property = NewProperty;

    return EFI_SUCCESS;

}

/**
    Sets Wi-Fi high priority AP order list.

    @param[in]  AmiWifiManagerProtocol  A pointer to the AMI_WIFI_MANAGER_PROTOCOL instance.
    @param[in]  Data                    A pointer to the buffer of data that will be set.
    @param[in]  DataSize                Indicates the size, in bytes, of the data buffer specified by Data.

    @retval EFI_SUCCESS             The Wi-Fi high priority AP order list is set successfully.
    @retval EFI_INVALID_PARAMETER   One or more of the following conditions is TRUE:
                                    AmiWifiManagerProtocol is NULL.
                                    Data is NULL.
    @retval EFI_BAD_BUFFER_SIZE     The DataSize does not match the minimum size of the type
                                    indicated by WIFI_HI_PRI_AP_ORDER_LIST.

**/
STATIC
EFI_STATUS
WifiManagerSetWifiHiPriApOrderList (
    IN AMI_WIFI_MANAGER_PROTOCOL    *AmiWifiManagerProtocol,
    IN VOID                         *Data,
    IN UINTN                        DataSize
    )
{
    WIFI_MANAGER_DRIVER_PRIV_DATA *PrivData;

    if (AmiWifiManagerProtocol == NULL || Data == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    if (DataSize < sizeof (AMI_HI_PRI_AP_ORDER)) {
        return EFI_BAD_BUFFER_SIZE;
    }

    PrivData = PRIV_DATA_FROM_AMI_WIFI_MANAGER_PROTO (AmiWifiManagerProtocol);

    if (PrivData->HiPriApOrderList != NULL) {
        FreePool (PrivData->HiPriApOrderList);
        PrivData->HiPriApOrderList = NULL;
        PrivData->HiPriApOrderListSize = 0;
    }

    PrivData->HiPriApOrderList = AllocatePool (DataSize);
    if (PrivData->HiPriApOrderList == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    PrivData->HiPriApOrderListSize = DataSize;
    CopyMem (PrivData->HiPriApOrderList, Data, DataSize);

    return EFI_SUCCESS;

}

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
EFI_STATUS
EFIAPI
WifiManagerGetConfigData (
    IN     AMI_WIFI_MANAGER_PROTOCOL       *This,
    IN     AMI_WIFI_MANAGER_DATA_TYPE      DataType, 
    IN OUT VOID                            *Data,
    IN OUT UINTN                           *DataSize
    )
{
    WIFI_MANAGER_GET_DATA_TYPE_TABLE GetDataTypeTable[] = 
    {
        {AmiWifiManagerDataTypeWifiUserControl,         WifiManagerGetWifiUserControl},
        {AmiWifiManagerDataTypeWifiConnectState,        WifiManagerGetWifiConnectState},
        {AmiWifiManagerDataTypeWifiProperty,            WifiManagerGetWifiProperty},
        {AmiWifiManagerDataTypeWifiHiPriApOrderList,    WifiManagerGetWifiHiPriApOrderList},
        {AmiWifiManagerDataTypeMaximum,                 WifiManagerGetDataDummyMethod}
    };

    return GetDataTypeTable[DataType].GetDataTypeMethod(This, Data, DataSize);
}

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
EFI_STATUS
EFIAPI
WifiManagerSetConfigData (
    IN AMI_WIFI_MANAGER_PROTOCOL       *This,
    IN AMI_WIFI_MANAGER_DATA_TYPE      DataType,
    IN VOID                            *Data,
    IN UINTN                           DataSize
    )
{
    WIFI_MANAGER_SET_DATA_TYPE_TABLE SetDataTypeTable[] = 
    {
        {AmiWifiManagerDataTypeWifiUserControl,         WifiManagerSetWifiUserControl},
        {AmiWifiManagerDataTypeWifiConnectState,        WifiManagerSetWifiConnectState},
        {AmiWifiManagerDataTypeWifiProperty,            WifiManagerSetWifiProperty},
        {AmiWifiManagerDataTypeWifiHiPriApOrderList,    WifiManagerSetWifiHiPriApOrderList},
        {AmiWifiManagerDataTypeMaximum,                 WifiManagerSetDataDummyMethod}
    };

    return SetDataTypeTable[DataType].SetDataTypeMethod(This, Data, DataSize);
}

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
