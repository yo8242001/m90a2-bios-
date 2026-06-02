//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
    @file WifiManagerImpl.h
    The declaration of AMI Wi-Fi Manager Protocol functions.
**/

#include "AmiWifiManagerProtocol.h"

#ifndef __WIFI_MANAGER_IMPL_H__
#define __WIFI_MANAGER_IMPL_H__

/**
    Gets Wifi configuration data according to configuration data type.

    @param[in]  AmiWifiManagerProtocol  A pointer to the AMI_WIFI_MANAGER_PROTOCOL instance.
    @param[in]  Data                    A pointer to the buffer of data that will be returned.
    @param[in]  DataSize                On input, indicates the size, in bytes, of the data
                                        buffer specified by Data. On output, indicates the amount
                                        of data actually returned.

    @retval EFI_SUCCESS             The configuration data is got successfully.
    @retval EFI_INVALID_PARAMETER   One or more of the following conditions is TRUE:
                                    AmiWifiManagerProtocol is NULL.
                                    DataSize is NULL.
                                    Data is NULL if *DataSize is not zero.
    @retval EFI_BUFFER_TOO_SMALL    The buffer is too small to hold the data.

**/
typedef
EFI_STATUS
(EFIAPI *WIFI_MANAGER_GET_DATA_TYPE_METHOD) (
    IN     AMI_WIFI_MANAGER_PROTOCOL *AmiWifiManagerProtocol,
    IN OUT VOID                      *Data,
    IN OUT UINTN                     *DataSize
    );

/**
    Sets Wifi configuration data according to configuration data type.

    @param[in]  AmiWifiManagerProtocol  A pointer to the AMI_WIFI_MANAGER_PROTOCOL instance.
    @param[in]  Data                    A pointer to the buffer of data that will be set.
    @param[in]  DataSize                Indicates the size, in bytes, of the data buffer specified by Data.

    @retval EFI_SUCCESS             The configuration data is set successfully.
    @retval EFI_INVALID_PARAMETER   One or more of the following conditions is TRUE:
                                    AmiWifiManagerProtocol is NULL.
                                    Data is NULL.
    @retval EFI_BAD_BUFFER_SIZE     The DataSize does not match the size of the type indicated by DataType.

**/
typedef
EFI_STATUS
(EFIAPI *WIFI_MANAGER_SET_DATA_TYPE_METHOD) (
    IN AMI_WIFI_MANAGER_PROTOCOL *AmiWifiManagerProtocol,
    IN VOID                      *Data,
    IN UINTN                     DataSize
    );

/**
    Get data type table for Wifi manager protocol.
**/
typedef struct
{
    AMI_WIFI_MANAGER_DATA_TYPE          DataType;
    WIFI_MANAGER_GET_DATA_TYPE_METHOD   GetDataTypeMethod;
} WIFI_MANAGER_GET_DATA_TYPE_TABLE;

/**
    Set data type table for Wifi manager protocol.
**/
typedef struct
{
    AMI_WIFI_MANAGER_DATA_TYPE          DataType;
    WIFI_MANAGER_SET_DATA_TYPE_METHOD   SetDataTypeMethod;
} WIFI_MANAGER_SET_DATA_TYPE_TABLE;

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
    );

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
    );

#endif //__WIFI_MANAGER_IMPL_H__

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
