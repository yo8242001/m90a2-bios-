//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
    @file WifiCfgRwLib.h
    The declaration of Wi-Fi configuration read/write functions.
**/

#ifndef __WIFI_CFG_R_W_LIB_H__
#define __WIFI_CFG_R_W_LIB_H__

#define AES_KEY_BITS_CONVERT(size) (size << 3)
#define MAX_AES_IVEC_BLK_SIZE      16

#define PSEUDO_KEY \
    { \
        0xAC, 0x4F, 0xDA, 0x0E, 0x2C, 0xB8, 0x11, 0xE7, \
        0xA7, 0x82, 0x67, 0x8F, 0x34, 0xF5, 0x55, 0xA1, \
        0xEB, 0xF4, 0x1E, 0x46, 0xB6, 0xE6, 0xCD, 0x4A, \
        0xB4, 0x4A, 0x55, 0x26, 0xEE, 0x49, 0x9B, 0x6D  \
    }

/**
    Read Wifi configuration data from the specific storage.

    @param[in]      DataName        Configuration data name.
    @param[in,out]  Data            A pointer to the buffer of data that will be returned.
    @param[in,out]  DataSize        On input, the size in bytes of the return Data buffer.
                                    On output, indicates the amount
                                    of data actually returned.

    @retval EFI_SUCCESS             The configuration data is got successfully.
    @retval Others                  The operation failed.

**/
EFI_STATUS
EFIAPI
WifiCfgRead (
    IN     CHAR16                      *DataName,
    IN OUT VOID                        *Data,
    IN OUT UINTN                       *DataSize
    );

/**
    Write Wifi configuration data to the specific storage.

    @param[in]  DataName            Configuration data name.
    @param[in]  Data                A pointer to the buffer of data that will be set.
    @param[in]  DataSize            Indicates the size, in bytes, of the data buffer specified by Data.

    @retval EFI_SUCCESS             The configuration data is successfully stored.
    @retval Others                  The operation failed.

**/
EFI_STATUS
EFIAPI
WifiCfgWrite (
    IN CHAR16                          *DataName,
    IN VOID                            *Data,
    IN UINTN                           DataSize
    );

/**
    Delete Wifi configuration data.

    @param[in]  DataName            Configuration data name.

    @retval EFI_SUCCESS             The configuration data has been deleted successfully.
    @retval Others                  The operation failed.

**/
EFI_STATUS
EFIAPI
WifiCfgDelete (
    IN     CHAR16                      *DataName
    );

#endif //__WIFI_CFG_R_W_LIB_H__

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
