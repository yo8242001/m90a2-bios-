//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <AmiDxeLib.h>
#include <AmiLib.h>
#include <EFI.h>
#include <Protocol\LoadedImage.h>
#include <Protocol\DevicePath.h>
#include "minisetup.h"
#include <Protocol\FirmwareVolume2.h>
#include "Elabel.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    EFI_DEVICE_PATH_PROTOCOL_AddNode

    @param  EFI_DEVICE_PATH_PROTOCOL *pDp1,
            EFI_DEVICE_PATH_PROTOCOL *pDp2
            
    @retval VOID*
**/
VOID* EFI_DEVICE_PATH_PROTOCOL_AddNode (
    IN EFI_DEVICE_PATH_PROTOCOL *pDp1,
    IN EFI_DEVICE_PATH_PROTOCOL *pDp2
)
{
    UINTN                           L1;
    UINT8                           *NewDp;
    UINT8                           *p;
    
    
    EFI_DEVICE_PATH_PROTOCOL EndOfDevicePathNode = {
        END_DEVICE_PATH,
        END_ENTIRE_SUBTYPE,
        { sizeof(EFI_DEVICE_PATH_PROTOCOL), 0 }
    };
    
    if ( !pDp2 )
    {
        return (pDp1)? DPCopy(pDp1) : DPCopy(&EndOfDevicePathNode);
    }
    
    L1 = pDp1 ? DPLength(pDp1)-sizeof(EFI_DEVICE_PATH_PROTOCOL) : 0;
    NewDp = Malloc( L1+NODE_LENGTH(pDp2)+sizeof(EFI_DEVICE_PATH_PROTOCOL) );
    p = NewDp;
    
    if ( L1 )
    {
        MemCpy( p, pDp1, L1 );
        p += L1;
    }
    
    MemCpy( p, pDp2, NODE_LENGTH(pDp2) );
    p += NODE_LENGTH(pDp2);
    *( (EFI_DEVICE_PATH_PROTOCOL *)p ) = EndOfDevicePathNode;
    
    return NewDp;
}

/**
    BuildFVDevicePath

    @param  VOID
            
    @retval EFI_DEVICE_PATH_PROTOCOL *
**/
EFI_DEVICE_PATH_PROTOCOL *BuildFVDevicePath( VOID )
{
    EFI_STATUS                      Status;
    EFI_HANDLE                      *HandleBuffer;
    EFI_DEVICE_PATH_PROTOCOL        *DevicePath = NULL;
    EFI_DEVICE_PATH_PROTOCOL        *FilePath = NULL;
    EFI_FIRMWARE_VOLUME2_PROTOCOL   *FwVol;
    MEDIA_FW_VOL_FILEPATH_DEVICE_PATH    gFvFile;
    UINT32                          i, Authentication;
    UINTN                           Count,DataSize;
    UINT8                           *Buffer = NULL;
    EFI_GUID                         gOneKeyLabelAppGuid = LENOVO_ONE_KEY_LABEL_APP_GUID;
    
    
    Status = pBS->LocateHandleBuffer(
                     ByProtocol,
                     &gEfiFirmwareVolume2ProtocolGuid,
                     NULL,
                     &Count,
                     &HandleBuffer
                 );
    if(EFI_ERROR(Status)) return FilePath;
    
    for( i = 0 ; i < (UINT32)Count ; i++ ){
        Status = pBS->HandleProtocol(
                         HandleBuffer[i],
                         &gEfiFirmwareVolume2ProtocolGuid,
                         (VOID **)&FwVol
                     );
        if (EFI_ERROR(Status)) continue;
        
        Status = FwVol->ReadSection (
                         FwVol,
                         &gOneKeyLabelAppGuid,
                         EFI_SECTION_RAW,
                         0,
                         &Buffer,
                         &DataSize,
                         &Authentication
                     );
        if ( EFI_ERROR( Status ) )
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "BuildFVDevicePath: FFS not read in FV[%d].....\n", i));
            continue;
        }
        
        Status = pBS->HandleProtocol(
                         HandleBuffer[i],
                         &gEfiDevicePathProtocolGuid,
                         &DevicePath
                     );
        if ( EFI_ERROR( Status ) )
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "BuildFVDevicePath: HandleProtocol fail.....\n"));
            return FilePath;
        }
        
        //Create device path
        gFvFile.Header.Type = MEDIA_DEVICE_PATH;
        gFvFile.Header.SubType = MEDIA_FV_FILEPATH_DP;
        gFvFile.Header.Length[0] = (UINT8) ( sizeof(MEDIA_FW_VOL_FILEPATH_DEVICE_PATH) );
        gFvFile.Header.Length[1] = (UINT8) (  ( sizeof(MEDIA_FW_VOL_FILEPATH_DEVICE_PATH) ) >> 8  );
        MemCpy( &gFvFile.FvFileName, &gOneKeyLabelAppGuid, sizeof(EFI_GUID) );
        
        FilePath = (EFI_DEVICE_PATH_PROTOCOL *)EFI_DEVICE_PATH_PROTOCOL_AddNode( DevicePath, (EFI_DEVICE_PATH_PROTOCOL *)&gFvFile );
        if ( FilePath != NULL )
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "BuildFVDevicePath: UEFI device path find in FV[%d].....\n", i));
            break;
        }
    }
    
    pBS->FreePool(HandleBuffer);
    return FilePath;
}

/**
    LocateAndLoadRawData

    @param  EFI_GUID *FfsGuid,
            VOID     *Address,
            UINTN    *Size
            
    @retval EFI_STATUS
**/
EFI_STATUS
LocateAndLoadRawData(
    IN EFI_GUID *FfsGuid,
    IN VOID     *Address,
    IN UINTN    *Size
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_HANDLE                      *HandleBuffer = NULL;
    UINTN                           NumberOfHandles;
    UINTN                           Index;
    UINT32                          Authentication;
    EFI_FIRMWARE_VOLUME2_PROTOCOL   *FwVolumeProtocol = NULL;
    
    
    // Locate the Firmware volume protocol
    Status = pBS->LocateHandleBuffer(
                    ByProtocol,
                    &gEfiFirmwareVolume2ProtocolGuid, 
                    NULL,
                    &NumberOfHandles,
                    &HandleBuffer
                );
    if (EFI_ERROR(Status)) return Status;
    
    // Find and read raw data
    for(Index = 0; Index < NumberOfHandles; Index++){
        Status = pBS->HandleProtocol(
                        HandleBuffer[Index],
                        &gEfiFirmwareVolume2ProtocolGuid,
                        &FwVolumeProtocol
                    );
        if (EFI_ERROR(Status)) continue;
        
        Status = FwVolumeProtocol->ReadSection(
                                    FwVolumeProtocol,
                                    FfsGuid,
                                    EFI_SECTION_RAW,
                                    0x0,
                                    Address,
                                    Size,
                                    &Authentication
                                );
        if(Status == EFI_SUCCESS) break;
    }
    
    pBS->FreePool(HandleBuffer);
    return Status;
}

/**
    LoadOneKeyLabelImage

    @param  EFI_EVENT  Event,
            VOID       *Context
            
    @retval VOID
**/
VOID
LoadOneKeyLabelImage(
  IN EFI_EVENT  Event,
  IN VOID       *Context
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_DEVICE_PATH_PROTOCOL        *gDevicePath = NULL;
    EFI_HANDLE                      Handle;
    VOID                            *gElabelImageAddr = NULL;
    UINTN                           ggElabelImageSize = 0;
    EFI_GUID                        gOneKeyLabelAppGuid = LENOVO_ONE_KEY_LABEL_APP_GUID;
    
    
    if(Event) pBS->CloseEvent(Event);
    
    Status = LocateAndLoadRawData(&gOneKeyLabelAppGuid, &gElabelImageAddr, &ggElabelImageSize);
    if(EFI_ERROR(Status)) return;
    
    gDevicePath = BuildFVDevicePath();
    
    Status = pBS->LoadImage(FALSE, gImageHandle, gDevicePath, gElabelImageAddr, ggElabelImageSize, &Handle);
    if(EFI_ERROR(Status)) return;
    
    pBS->RaiseTPL(TPL_HIGH_LEVEL);
    pBS->RestoreTPL(TPL_APPLICATION);
    Status = pBS->StartImage(Handle, NULL, NULL);
    
    // We should never get this far
    pRS->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);
    EFI_DEADLOOP();
}

/**
    This function is a hook called Load OneKeyLabel Image

    @param BOOT_FLOW *bootFlowPtr

    @retval EFI_STATUS

**/
EFI_STATUS
LoadOneKeyLabelImageHook(
    BOOT_FLOW *bootFlowPtr
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    
    
    LoadOneKeyLabelImage(NULL, NULL);
    //
    // Add code here on enabling SETUP_OEM_KEY1_ENABLE for callback
    
    return EFI_SUCCESS;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
