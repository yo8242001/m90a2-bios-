//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\LoadedImage.h>
#include <Protocol\DevicePath.h>
#include <Library/UefiLib.h>
#include <Library\DevicePathLib.h>
#include <Protocol\SmBus.h>
#include <GenericVar.h>
#include <Protocol/FirmwareVolume2.h>
#include <Guid/GlobalVariable.h>
#include "..\ComputraceLib.h"
#include <LEMTseEsa.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
void	    *gImagePtr = NULL;
UINTN	    gImageSize = 0;
EFI_HANDLE  ThisImageHandle = NULL; 

//A Device Path is terminated by an End of Hardware Device Path node.
typedef struct {
  MEDIA_FW_VOL_FILEPATH_DEVICE_PATH   File;
  EFI_DEVICE_PATH_PROTOCOL            End;
} FV_FILEPATH_DEVICE_PATH;

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

//LEM_D20140620_SecureBootEnableLoadImageFail   start

/**
    Procedure: BuildFVDevicePath
    Description:
            This function builds the device path for
            loading image loader which type is EFI application.
    @param 
    @retval  
    
**/
EFI_DEVICE_PATH_PROTOCOL *
BuildFVDevicePath(VOID)
{
    EFI_STATUS  Status;
    EFI_HANDLE  *HandleBuffer;
    EFI_DEVICE_PATH_PROTOCOL        *DevicePath = NULL;
    EFI_DEVICE_PATH_PROTOCOL        *FilePath = NULL;
    EFI_FIRMWARE_VOLUME2_PROTOCOL   *FwVol;
    FV_FILEPATH_DEVICE_PATH         FvDevicePath;
    UINT32      i, Authentication;
    UINTN       Count,DataSize;
    UINT8       *Buffer = NULL;
    EFI_DEVICE_PATH_PROTOCOL *Node = NULL;
    EFI_DEVICE_PATH_PROTOCOL *FirstDevicePath = NULL;
    EFI_GUID    gLEMDevicePathSkipSecureBootGuid = LEM_DEVICEPATH_SKIP_SECURE_BOOT_GUID;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] BuildFVDevicePath \n"));
    
    Status = pBS->LocateHandleBuffer(ByProtocol,
                                     &gEfiFirmwareVolume2ProtocolGuid,
                                     NULL,
                                     &Count,
                                     &HandleBuffer);
    
    if (EFI_ERROR(Status)) return FilePath;

    for (i = 0; i < (UINT32)Count; i++)
    {
        Status = pBS->HandleProtocol(HandleBuffer[i],
                                     &gEfiFirmwareVolume2ProtocolGuid,
                                     (VOID **)&FwVol);
        if (EFI_ERROR(Status)) continue;
        
        Status = FwVol->ReadSection(FwVol,
                                    &gOptROMSection,
                                    EFI_SECTION_RAW,
                                    0,
                                    &Buffer,
                                    &DataSize,
                                    &Authentication);
        if (EFI_ERROR(Status)) continue;
        
        Status = pBS->HandleProtocol(HandleBuffer[i],
                                     &gEfiDevicePathProtocolGuid,
                                     &DevicePath);
        if (EFI_ERROR(Status)) return FilePath;
        
#if defined(LEM_DEBUG_ENABLE) && LEM_DEBUG_ENABLE
        FirstDevicePath = (EFI_DEVICE_PATH_PROTOCOL *)DevicePath;
        
        LEM_DEBUG (( DEBUG_VERBOSE, "  before AppendDevicePath \n"));
        for( Node = FirstDevicePath; ; Node=NextDevicePathNode(Node) )
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "  Type = %x, SubType = %x \n",Node->Type, Node->SubType));
            if(IsDevicePathEnd(Node))
            {
                LEM_DEBUG (( DEBUG_VERBOSE, "  DevicePathEnd \n"));
                break;
            }
        }
#endif
        
        EfiInitializeFwVolDevicepathNode (&FvDevicePath.File, &gLEMDevicePathSkipSecureBootGuid);
        SetDevicePathEndNode (&FvDevicePath.End);
        
        FilePath = AppendDevicePath (
                (EFI_DEVICE_PATH_PROTOCOL *)&FvDevicePath,
                DevicePath
                );
        
        if (FilePath != NULL)
        {
#if defined(LEM_DEBUG_ENABLE) && LEM_DEBUG_ENABLE
            FirstDevicePath = (EFI_DEVICE_PATH_PROTOCOL *)FilePath;
            
            LEM_DEBUG (( DEBUG_VERBOSE, "  after AppendDevicePath \n"));
            for( Node = FirstDevicePath; ; Node=NextDevicePathNode(Node) )
            {
                LEM_DEBUG (( DEBUG_VERBOSE, "  Type = %x, SubType = %x \n",Node->Type, Node->SubType));
                if(IsDevicePathEnd(Node))
                {
                    LEM_DEBUG (( DEBUG_VERBOSE, "  DevicePathEnd \n"));
                    break;
                }
            }
#endif
            
            break;
        }
    }
    
    pBS->FreePool(HandleBuffer);
    return FilePath;
}
//LEM_D20140620_SecureBootEnableLoadImageFail   end

/**
    Procedure: LocateAndLoadRawData
    Description:This fills the PubKey and Marker structures of SLIC table.
    
    @param  *FfsGuid    - Pointer to GUID of the FFS file to read
            *Address    - Address of the buffer to read data into
            Size        - Size of the buffer
            
    @retval EFI_STATUS    - Successful
            EFI_NOT_FOUND - Couldn't find the binaries
    
**/
EFI_STATUS LocateAndLoadRawData(
    IN EFI_GUID  *FfsGuid,
    IN VOID      *Address,
    IN UINTN     *Size 
)
{
    EFI_STATUS                    Status;
    EFI_HANDLE                    *HandleBuffer = NULL;
    UINTN                         NumberOfHandles;
    UINTN                         Index;
    UINT32                        Authentication;
    EFI_FIRMWARE_VOLUME2_PROTOCOL *FwVolumeProtocol = NULL;

    // Locate the Firmware volume protocol
    Status = pBS->LocateHandleBuffer(ByProtocol,
                                     &gEfiFirmwareVolume2ProtocolGuid, 
                                     NULL,
                                     &NumberOfHandles,
                                     &HandleBuffer);
    if (EFI_ERROR(Status)) 
        return Status;
    
    // Find and read raw data
    for(Index = 0; Index < NumberOfHandles; Index++) 
    {
    	Status = pBS->HandleProtocol(HandleBuffer[Index],
                                     &gEfiFirmwareVolume2ProtocolGuid,
                                     &FwVolumeProtocol);
        if(EFI_ERROR(Status)) 
            continue;
        
        Status = FwVolumeProtocol->ReadSection(FwVolumeProtocol,
                                               FfsGuid,
                                               EFI_SECTION_RAW,
                                               0x0,
                                               Address,
                                               Size,
                                               &Authentication);
        if (Status == EFI_SUCCESS) 
            break;
    }
    
    pBS->FreePool(HandleBuffer);
    return Status;
}

/**
    Procedure: OnComputraceReadyToBoot
    Description:This function is invoked when READY_TO_BOOT event is signaled.
                It will:
                1) initial Computrace variable
                2) initial DMI type11
                    if Computrace vraiable = empty
                        use default DMI type11 value
                    else
                        fill DMI type11 by using Computrace variable
                3) initial DMI type12
                    if Computrace vraiable = empty
                        use alternate seed string
                    else
                        use device serial number for DMI type12 
    
    @param  IN EFI_EVENT    Event,
            IN VOID         *Context  
            
    @retval  
    
**/
VOID
OnComputraceReadyToBoot (
	IN EFI_EVENT	Event,
	IN VOID		    *Context
)
{
     EFI_STATUS		Status;
     UINTN   		Size;
     EFI_HANDLE     Handle;//Robin
     EFI_DEVICE_PATH_PROTOCOL *devicePath = NULL;
     UINT32          DStatus = 0;
    
     
     PERF_START (NULL,"ComputraceDxeBootEvent", NULL, 0);
     
     LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] OnComputraceReadyToBoot entry \n"));
     
     Size = sizeof(UINT32);   //LUFT_V4 Lastrunsts clear
     Status = pRS->GetVariable(L"Sub1LastRun",
                               &gLenovoGlobalVariableGuid,
                               NULL,
                               &Size,
                               &DStatus);
    
     Size = sizeof(UINT32);   //LUFT_V4 Lastrunsts clear
     DStatus = 0;
     Status = pRS->SetVariable(L"Sub1LastRun",
                               &gLenovoGlobalVariableGuid,
                               EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                               Size,
                               &DStatus);  
     
//LEM_D20140620_SecureBootEnableLoadImageFail   start
    devicePath = BuildFVDevicePath();
    
    Status = pBS->LoadImage(FALSE, ThisImageHandle, devicePath, gImagePtr, gImageSize, &Handle);
    LEM_DEBUG ((DEBUG_VERBOSE, "[LEM] LoadImage computrace efiinstnats64.efi %r \n",Status));
//LEM_D20140620_SecureBootEnableLoadImageFail end
    if(!EFI_ERROR(Status)){
        LEM_DEBUG (( DEBUG_VERBOSE, "Before Lenovo efiinstnats64.efi \n"));
        Status = pBS->StartImage(Handle, NULL, NULL);
        LEM_DEBUG ((DEBUG_VERBOSE, "[LEM] StartImage computrace efiinstnats64.efi %r \n",Status));
        LEM_DEBUG (( DEBUG_VERBOSE, "After Lenovo efiinstnats64.efi \n"));
    }
    
    //ASSERT_EFI_ERROR(Status);//LEM_D20140620_SecureBootEnableLoadImageFail
    PERF_END (NULL,"ComputraceDxeBootEvent", NULL, 0);
//LEM_D20140328_CZ_LUFT    }
    
    return;
}
 
/**
    Procedure: LoadComputraceImageEntry
    Description: 
    
    @param  IN EFI_HANDLE        ImageHandle,
            IN EFI_SYSTEM_TABLE  *SystemTable
            
    @retval EFI_STATUS
    
**/
EFI_STATUS
LoadCptImageEntry(
	IN EFI_HANDLE        ImageHandle,
	IN EFI_SYSTEM_TABLE  *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_EVENT                   ReadyToBootEvent = NULL;
//#if defined(LenovoTSE_SUPPORT) && (LenovoTSE_SUPPORT == 1)
//    EFI_EVENT                   AfterReadyToBootEvent;
//    VOID                        *AfterReadyToBootReg = NULL;
//    EFI_GUID                    gAfteReadyToBootGuid = LENOVO_AFTER_READY_TO_BOOT_GUID;
//#endif
    
    
    InitAmiLib(ImageHandle, SystemTable);
    ThisImageHandle = ImageHandle;
    
    Status = LocateAndLoadRawData(&gOptROMSection, &gImagePtr, &gImageSize);
    LEM_DEBUG ((DEBUG_VERBOSE, "[LEM] LocateAndLoad computrace efiinstnats64.efi %r \n",Status));
    if(EFI_ERROR(Status)) return Status;	
    
    LEM_DEBUG (( DEBUG_VERBOSE, "----- Robin debug here ---gImagePtr:%r \n",*(UINT16 *)gImagePtr));
    LEM_DEBUG (( DEBUG_VERBOSE, "----- Robin debug here ---gImageSize:%r \n",gImageSize));
    
//#if defined(LenovoTSE_SUPPORT) && (LenovoTSE_SUPPORT == 1)
//    Status = RegisterProtocolCallback(
//            &gAfteReadyToBootGuid,
//            OnComputraceReadyToBoot,
//            NULL,
//            &AfterReadyToBootEvent,
//            &AfterReadyToBootReg
//        );
//#else
	Status = CreateReadyToBootEvent(TPL_CALLBACK,
			                        OnComputraceReadyToBoot,
			                        NULL,
			                        &ReadyToBootEvent );
//#endif
    if(EFI_ERROR(Status))
    {
        //LEM_DEBUG (( DEBUG_VERBOSE,"\n [Ivan Debug] Error hook 2 create computrace event %x\n",Status));     
    }
    ASSERT_EFI_ERROR(Status);
    
    return Status;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
