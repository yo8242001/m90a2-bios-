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

//******************************************************************************
// $Header: /LenovoPkg\Universal\uefiDMBM\EmbeddedUefiOkr\EmbeddedUefiOkrProtocol.c      12/11/27 3:54p  $
//
// $Revision: 1 $
//
// $Date: 12/11/27 3:54p $
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  EmbeddedUefiOkrProtocol.c
//
//
//<AMI_FHDR_END>
//******************************************************************************
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <AmiDxeLib.h>
#include <AmiLib.h>
#include <EFI.h>
#include <Protocol\Smbios.h>
#include <Protocol\AmiSmbios.h>
#include <Protocol/LoadedImage.h>
#include <Protocol\DevicePath.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Library/OEMEMLib.h>
#include <Protocol/FirmwareVolume2.h>
#include "EmbeddedUefiOkrProtocol.h"
#include <Library\LnvSmbiosLib.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

EFI_HANDLE              gImageHandle;
EFI_GUID                gEmbeddedUefiOkrSection = EMBEDDED_UEFI_OKR_SECTION_GUID;

CHAR8                       *EmbeddedUefiOkrLicense[] = {
                                "OKRFORSERVICE",
                                "ONEKEYRECOVERY",
                                NULL
                            };

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
VOID* EFI_DEVICE_PATH_PROTOCOL_AddNode (
    IN EFI_DEVICE_PATH_PROTOCOL *pDp1,
    IN EFI_DEVICE_PATH_PROTOCOL *pDp2
)
{
    UINTN L1;
    UINT8 *NewDp;
    UINT8 *p;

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
    Procedure:    BuildFVDevicePath
    Description:  This function builds the device path for loading image loader which type is EFI application.
        
    @param[in] 
    
    @retval VOID
    
**/
EFI_DEVICE_PATH_PROTOCOL *BuildFVDevicePath( VOID )
{
    EFI_STATUS  Status;
    EFI_HANDLE  *HandleBuffer;
    
    EFI_DEVICE_PATH_PROTOCOL    *DevicePath = NULL;
    EFI_DEVICE_PATH_PROTOCOL    *FilePath = NULL;
    EFI_FIRMWARE_VOLUME2_PROTOCOL *FwVol;
    MEDIA_FW_VOL_FILEPATH_DEVICE_PATH    gFvFile;
    UINT32      i, Authentication;
    UINTN       Count,DataSize;
    UINT8       *Buffer = NULL;
    
    
    Status = pBS->LocateHandleBuffer(
                 ByProtocol,
                 &gEfiFirmwareVolume2ProtocolGuid,
                 NULL,
                 &Count,
                 &HandleBuffer
             );
    
    if ( EFI_ERROR( Status ) )
    {
        return FilePath;
    }
    
    for ( i = 0 ; i < (UINT32)Count ; i++ )
    {
        Status = pBS->HandleProtocol(
                     HandleBuffer[i],
                     &gEfiFirmwareVolume2ProtocolGuid,
                     (VOID **)&FwVol
                 );
        if ( EFI_ERROR( Status ) )
        {
            continue;
        }
        
        Status = FwVol->ReadSection (
                     FwVol,
                     &gEmbeddedUefiOkrSection,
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
        MemCpy( &gFvFile.FvFileName, &gEmbeddedUefiOkrSection, sizeof(EFI_GUID) );
        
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
    Procedure:    LocateAndLoadRawData
    Description:  This function builds the device path for loading image loader which type is EFI application.
        
    @param[in]EFI_GUID *FfsGuid    - Pointer to GUID of the FFS file to read
    @param[in]VOID *Address    - Address of the buffer to read data into
    @param[in] UINTN*Size       - Size of the buffer
    
    @retval EFI_STATUS    - Successful
            EFI_NOT_FOUND - Couldn't find the binaries
    
**/
EFI_STATUS LocateAndLoadRawData(
    IN EFI_GUID *FfsGuid,
    IN VOID     *Address,
    IN UINTN    *Size )
{
    EFI_STATUS                   Status;
    EFI_HANDLE                   *HandleBuffer = NULL;
    UINTN                        NumberOfHandles;
    UINTN                        Index;
    UINT32                       Authentication;
    EFI_FIRMWARE_VOLUME2_PROTOCOL *FwVolumeProtocol = NULL;
    
    // Locate the Firmware volume protocol
    Status = pBS->LocateHandleBuffer(
        ByProtocol,
        &gEfiFirmwareVolume2ProtocolGuid, 
        NULL,
        &NumberOfHandles,
        &HandleBuffer
    );
    if (EFI_ERROR(Status)) 
        return Status;
    
    // Find and read raw data
    for (Index = 0; Index < NumberOfHandles; Index++) {
        
        Status = pBS->HandleProtocol(
            HandleBuffer[Index],
            &gEfiFirmwareVolume2ProtocolGuid,
            &FwVolumeProtocol
        );
        if (EFI_ERROR(Status)) 
            continue;
        
        Status = FwVolumeProtocol->ReadSection(
            FwVolumeProtocol,
            FfsGuid,
            EFI_SECTION_RAW,
            0x0,
            Address,
            Size,
            &Authentication
        );
        if (Status == EFI_SUCCESS) 
            break;
    }
    
    pBS->FreePool(HandleBuffer);
    return Status;
}

/**
    Procedure:    LaunchEmbeddedUefiOKR
    Description:  
        
    @param[in] 
    
    @retval  
    
**/
EFI_STATUS
LaunchEmbeddedUefiOKR()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_DEVICE_PATH_PROTOCOL    *devicePath = NULL;
    EFI_HANDLE                  Handle;
    VOID                        *gImageAddr = NULL;
    UINTN                       gImageSize = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[Embedded Uefi OKR] LaunchEmbeddedUefiOKR entry \n"));
    
    Status = LocateAndLoadRawData(
                &gEmbeddedUefiOkrSection,
                &gImageAddr,
                &gImageSize
                );
    if(EFI_ERROR(Status)) return Status;
    
    devicePath = BuildFVDevicePath();
    
    Status = pBS->LoadImage(FALSE, gImageHandle, devicePath, gImageAddr, gImageSize, &Handle);
    LEM_DEBUG (( DEBUG_VERBOSE, "  LoadImage %r \n",Status));
    if(EFI_ERROR(Status)) return Status;
    
    pBS->RaiseTPL(TPL_HIGH_LEVEL);
    pBS->RestoreTPL(TPL_APPLICATION);
    Status = pBS->StartImage(Handle, NULL, NULL);
    LEM_DEBUG (( DEBUG_VERBOSE, "  StartImage %r \n",Status));
    
    EFI_DEADLOOP();
    
    return Status;
}

/**
    Procedure:    EmbeddedUefiOKRSupported
    Description:  
        
    @param[in] 
    
    @retval  BOOLEAN
    
**/
BOOLEAN
EmbeddedUefiOKRSupported()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    AMI_SMBIOS_PROTOCOL         *gAmiSmbiosProtocol = NULL;
    EFI_SMBIOS_PROTOCOL         *gEfiSmbiosProtocol = NULL;
    UINT8                       *BufferPtr = NULL;
    UINT16                      BufferSize = 0;
    UINT8                       StringNum = 5;
    BOOLEAN                     LicensePresent = FALSE;
    UINT8                       i = 0;
    UINTN                       StrLength = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[Embedded Uefi OKR] EmbeddedUefiOKRSupported entry \n"));
    
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &gAmiSmbiosProtocol);
    if(EFI_ERROR(Status)) goto Exit;
    
    Status = gAmiSmbiosProtocol->SmbiosUpdateHeader();
    if(EFI_ERROR(Status)) goto Exit;
    
    Status = pBS->LocateProtocol(&gEfiSmbiosProtocolGuid, NULL, &gEfiSmbiosProtocol);
    if(EFI_ERROR(Status)) goto Exit;
    
    Status = gAmiSmbiosProtocol->SmbiosReadStrucByType(11, 1, &BufferPtr, &BufferSize);
    if(EFI_ERROR(Status)) goto Exit;
    
    if(!LnvFindString(&BufferPtr, StringNum)) goto Exit;
    Strupr(BufferPtr);
    StrLength = Strlen((char*)BufferPtr);
    
    for(i=0;;i++){
        if(EmbeddedUefiOkrLicense[i] == NULL) break;
        if(Strlen(EmbeddedUefiOkrLicense[i]) != StrLength) continue;
        
        //same
        if(MemCmp(BufferPtr, EmbeddedUefiOkrLicense[i], StrLength) == 0){
            LicensePresent = TRUE;
            break;
        }
    }
    
Exit:
    if(BufferPtr) pBS->FreePool(BufferPtr);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[Embedded Uefi OKR] LicensePresent %x \n",LicensePresent));
    return LicensePresent;
}

/**
    Procedure:    InstallEmbeddedUefiOkrProtocol
    Description:  
        
    @param[in] EFI_HANDLE ImageHandle,
    @param[in] EFI_SYSTEM_TABLE *SystemTable
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS InstallEmbeddedUefiOkrProtocol(
	IN EFI_HANDLE ImageHandle,
	IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EMBEDDED_UEFI_OKR_PROTOCOL  *gEmbeddedUefiOkrProtocol = NULL;
    EFI_GUID                    EmbeddedUefiOkrProtocolGuid  = EMBEDDED_UEFI_OKR_PROTOCOL_GUID;
    EFI_HANDLE                  Handle = NULL;
    
    
    InitAmiLib(ImageHandle,SystemTable); 
    
    gImageHandle = ImageHandle;
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(EMBEDDED_UEFI_OKR_PROTOCOL), &gEmbeddedUefiOkrProtocol);
    if(EFI_ERROR(Status)) return Status;
    gEmbeddedUefiOkrProtocol->EmbeddedUefiOKRSupported = EmbeddedUefiOKRSupported;
    gEmbeddedUefiOkrProtocol->LaunchEmbeddedUefiOKR = LaunchEmbeddedUefiOKR;
    
    //install protocol
    Status = pBS->InstallProtocolInterface(
        &Handle,
        &EmbeddedUefiOkrProtocolGuid,
        EFI_NATIVE_INTERFACE,
        gEmbeddedUefiOkrProtocol
    );
    
    return Status;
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
