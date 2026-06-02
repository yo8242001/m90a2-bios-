//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************

/** @file
  Launch the Driver which install Firmware Management Protocol for device.
  Load the driver in the memory at first and then start it if no error.

**/

#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/DevicePathLib.h>
#include <Protocol/FirmwareManagement.h>
#include <Guid/FmpCapsule.h>
#include <Token.h>

/**
  Launch the Driver which install Firmware Management Protocol for device.

  @param[in] FmpCapHdr Pointer to the location in which the package is placed.
  @param[in] DevsHandle Pointer to the buffer in which the handle will be
                stored. the caller should provide the buffer.

  @return  EFI_STATUS
           return the protocol return status
**/
EFI_STATUS
LaunchDevFmpDriver (
    IN OUT EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER   *FmpCapHdr ,
    IN OUT EFI_HANDLE                               *DevsHandle
)
{
    EFI_STATUS                  Status = EFI_SUCCESS ;
    MEMMAP_DEVICE_PATH          MemMapNode ;
    EFI_DEVICE_PATH_PROTOCOL    *DriverDevicePath ;
    EFI_HANDLE                  FmpImageHandle ;
    UINTN                       ExitDataSize = 0 ;
    UINT16                      ImgIndex = 0;
    UINT8                       *ImageBase ;
    UINTN                       ImageSize ;
    LEM_DEBUG (( DEBUG_INFO, "[LDEVFWUPD] %a Running\n", __FUNCTION__ )) ;

    do
    {
        ImageBase = (UINT8*)FmpCapHdr + *((UINT64*)(FmpCapHdr + 1) + ImgIndex) ;
        ImageSize = *((UINT64*)(FmpCapHdr + 1) + ImgIndex+1) -
                        *((UINT64*)(FmpCapHdr + 1) + ImgIndex) ;

        SetDevicePathNodeLength ( &MemMapNode.Header , sizeof(MemMapNode) ) ;
        MemMapNode.Header.Type     = HARDWARE_DEVICE_PATH ;
        MemMapNode.Header.SubType  = HW_MEMMAP_DP ;
        MemMapNode.MemoryType      = EfiBootServicesCode ;
        MemMapNode.StartingAddress = (EFI_PHYSICAL_ADDRESS)(UINTN)ImageBase ;
        MemMapNode.EndingAddress   = (EFI_PHYSICAL_ADDRESS)(UINTN)(ImageBase + ImageSize) ;
        DriverDevicePath = AppendDevicePathNode ( NULL , &MemMapNode.Header ) ;
        if ( DriverDevicePath == NULL )
        {
            Status = EFI_OUT_OF_RESOURCES;
            continue ;
        }

        Status = gBS->LoadImage (
                            FALSE ,
                            gImageHandle ,
                            DriverDevicePath ,
                            ImageBase ,
                            ImageSize ,
                            &FmpImageHandle
                            ) ;
        LEM_DEBUG (( DEBUG_INFO,
                    "[LDEVFWUPD] %a LoadImage return %r\n" , __FUNCTION__ , Status )) ;
        if ( EFI_ERROR(Status) )
            continue ;

        Status = gBS->StartImage (
                            FmpImageHandle ,
                            &ExitDataSize ,
                            NULL
                            ) ;
        LEM_DEBUG (( DEBUG_INFO,
                    "[LDEVFWUPD] %a StartImage return %r\n" , __FUNCTION__ , Status )) ;
        if ( EFI_ERROR(Status) )
          continue ;
        DevsHandle[ImgIndex] = FmpImageHandle ;
    } while ( ++ImgIndex < FmpCapHdr->EmbeddedDriverCount ) ;

    return Status ;
}

/**
  Unload the driver and the firmware management protocol in the driver.

  @param[in] DrvsHandle Pointer to the array in which the handles will be
                stored.
  @param[in] DrvsCount The count of the drivers handle.

  @retval EFI_SUCCESS Only this status will be return currently.
**/
EFI_STATUS
UnloadCapFmpDriver (
    IN EFI_HANDLE   *DrvsHandle ,
    IN UINT16       DrvsCount
)
{
    UINT16                              DrvIndex ;
    EFI_STATUS                          Status ;
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL    *FmpInstance ;

    for ( DrvIndex = 0 ; DrvIndex < DrvsCount ; ++DrvIndex )
    {
        Status = gBS->HandleProtocol (
                        DrvsHandle[DrvIndex] ,
                        &gEfiFirmwareManagementProtocolGuid ,
                        (VOID*)&FmpInstance ) ;
        if ( EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_WARN ,
                    "[LDEVFWUPD] Warning: Handle(%p) haven't been install FMP\n" ,
                    DrvsHandle[DrvIndex])) ;
        }

        Status = gBS->UninstallProtocolInterface (
                        DrvsHandle[DrvIndex] ,
                        &gEfiFirmwareManagementProtocolGuid ,
                        FmpInstance
                        ) ;
        LEM_DEBUG (( DEBUG_VERBOSE , "[LDEVFWUPD] Uninstall FMP %r\n" , Status )) ;

        /// @todo can't unload image, it will result in that load image fail,
        /// need to figure out why encounter this symptom
        //Status = gBS->UnloadImage ( DrvsHandle[DrvIndex] ) ;
        //LEM_DEBUG (( DEBUG_VERBOSE , "[LDEVFWUPD] Unload image %r\n" , Status )) ;
    }

    return EFI_SUCCESS ;
}
