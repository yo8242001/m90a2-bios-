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
#include <Protocol\LoadSecureWipeAppProtocol.h>
#include <Protocol/SMBios.h>
#include <Protocol/AmiSmbios.h>

void        *gImagePtr = NULL;
UINTN       gImageSize = 0;
EFI_HANDLE  ThisImageHandle = NULL; 
#define SECURE_WIPE_EFI_FFS_GUID \
        {0x8c3319e7, 0x2bf8, 0x4bf9, 0x8f, 0xd5, 0x3, 0x66, 0x41, 0xf6, 0x78, 0xd6}
#define SECURE_VARIALBE_LOGO_NAME L"SecureWipeGUI"

static EFI_GUID gOptROMSection=SECURE_WIPE_EFI_FFS_GUID;

//A Device Path is terminated by an End of Hardware Device Path node.
typedef struct {
  MEDIA_FW_VOL_FILEPATH_DEVICE_PATH   File;
  EFI_DEVICE_PATH_PROTOCOL            End;
} FV_FILEPATH_DEVICE_PATH;


/**
    Procedure: BuildFVDevicePath
    Description:This function builds the device path for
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
    
#if defined(LEM_DEBUG_ENABLE) && LEM_DEBUG_ENABLE    
    LEM_ABT_DEBUG (( DEBUG_VERBOSE, "[Secure Wipe] BuildFVDevicePath \n"));
#endif
    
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
                                    EFI_SECTION_PE32,//EFI_SECTION_RAW,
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
                LEM_ABT_DEBUG (( DEBUG_VERBOSE, "  DevicePathEnd \n"));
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
            
            LEM_ABT_DEBUG (( DEBUG_VERBOSE, "  after AppendDevicePath \n"));
            for( Node = FirstDevicePath; ; Node=NextDevicePathNode(Node) )
            {
                LEM_ABT_DEBUG (( DEBUG_VERBOSE, "  Type = %x, SubType = %x \n",Node->Type, Node->SubType));
                if(IsDevicePathEnd(Node))
                {
                    LEM_ABT_DEBUG (( DEBUG_VERBOSE, "  DevicePathEnd \n"));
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

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   GetSmbiosStringFieldFromType
//
// Description: Get string size and base address in smibios memory
//
// Input:       VOID         *SrcBase
//              UINT16       SrcSize
//              UINT8        *StrachBase
//              UINT16       SearchType
//              UINT16       FiledOffset
//
// Output:      VOID         **FieldBase
//              UINT8        *FieldSize
//
// Notes: 
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
GetSmbiosStringFieldFromType(
    IN      VOID        *SrcBase,
    IN      UINT16      SrcSize,
    IN      UINT16      SearchType,
    IN      UINT16      FiledOffset,
    OUT     VOID        **FieldBase,
    OUT     UINT8       *FieldSize
)
{
    UINT8     *BufferPtr = (UINT8*)SrcBase;
    UINT8     StringSize = 0, i = 0;

    if(FiledOffset<1)  return EFI_NOT_FOUND;
    
    BufferPtr += ((SMBIOS_STRUCTURE_HEADER *)BufferPtr)->Length;
    
    for (i = 1; i < FiledOffset; i++) {
        StringSize = (UINT8)(Strlen((char *)BufferPtr) + 1);       // Size including string NULL terminator
                
        BufferPtr += StringSize;
    }

    StringSize = (UINT8)(Strlen((char *)BufferPtr) + 1);

    pBS->AllocatePool(EfiBootServicesData, StringSize, FieldBase);
    MemCpy((UINT8*)*FieldBase,(UINT8*)BufferPtr,StringSize);
    *FieldSize=StringSize;

    return EFI_SUCCESS;
}
void CheckLenovoSKUNumberString(UINT8 *ThinkBrandType)
{
    EFI_STATUS Status = EFI_SUCCESS;
    AMI_SMBIOS_PROTOCOL *AmiSmbiosProtocol = NULL;
    EFI_GUID gAmiSmbiosProtocolGuid = AMI_SMBIOS_PROTOCOL_GUID;
    UINT8 *StructureFoundPtr = NULL;
    UINT16 StructureSize = 0;
    UINT8 *SkuNumberString = (UINT8 *)NULL;
    UINT8 SkuNumberStringLen = 0;
    UINT8 StringIndex = 0;
    char StrBuff[100] = {0};
    char *SkuSuffix_Think1 = "THINKCENTRE"; //don't forget using upper case!
    char *SkuSuffix_Think2 = "THINKSTATION"; //don't forget using upper case!
    char *p = (CHAR8 *)NULL;

    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, (VOID**)&AmiSmbiosProtocol);
    if(EFI_ERROR(Status))
        return;
    
    Status = AmiSmbiosProtocol->SmbiosUpdateHeader();
    if(EFI_ERROR(Status))
        return;
    
    Status = AmiSmbiosProtocol->SmbiosReadStrucByType(1, 1, &StructureFoundPtr, &StructureSize);
    if(EFI_ERROR(Status))
    {
        if(StructureFoundPtr) 
            pBS->FreePool(StructureFoundPtr);

        return;
    }
    
    //Get Sku Number string
    if(StructureFoundPtr)
    {
        StringIndex = (UINT8)*(StructureFoundPtr + 0x19);
        GetSmbiosStringFieldFromType((VOID *)StructureFoundPtr, StructureSize, 1, StringIndex, (VOID **)&SkuNumberString, &SkuNumberStringLen);
    }

    if(SkuNumberString && SkuNumberStringLen)
    {
        pBS->SetMem(StrBuff, sizeof(StrBuff) , 0);
        
        MemCpy((VOID *)StrBuff, (VOID *)SkuNumberString, Strlen((char *)SkuNumberString));
        Strupr(StrBuff);
    
        //Check brand name
        p = AsciiStrStr((const char *)StrBuff, (const char *)SkuSuffix_Think1);
        if(p)
            *ThinkBrandType = 1;
        else
        {
            p = AsciiStrStr((const char *)StrBuff, (const char *)SkuSuffix_Think2);
            if(p)
                *ThinkBrandType = 2;
            else
                *ThinkBrandType = 0;
        }
    }
    else
    {
        *ThinkBrandType = 0;
    }

    if(StructureFoundPtr)
        pBS->FreePool(StructureFoundPtr);

    if(SkuNumberString)
        pBS->FreePool(SkuNumberString);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] CheckLenovoSKUNumberString %x \n",*ThinkBrandType));

}

VOID
OnSecureWipeReadyToBoot (
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
     EFI_STATUS     Status;
     EFI_HANDLE     Handle;
     EFI_DEVICE_PATH_PROTOCOL *devicePath = NULL;
     UINT32          DStatus = 0;
   
     
     LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] OnSecureWipeReadyToBoot entry \n"));
   
     

    devicePath = BuildFVDevicePath();
    
    Status = pBS->LoadImage(FALSE, ThisImageHandle, devicePath, gImagePtr, gImageSize, &Handle);
    LEM_DEBUG ((DEBUG_VERBOSE, "[LEM] LoadImage SecureWipe.efi %r \n",Status));

    if(!EFI_ERROR(Status)){
        Status = pBS->StartImage(Handle, NULL, NULL);
        LEM_DEBUG ((DEBUG_VERBOSE, "[LEM] StartImage  SecureWipe.efi %r \n",Status));
    }
    
}

/**
    Procedure: LocateAndLoadRawData
    Description: This fills the PubKey and Marker structures of SLIC table.
    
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
    LEM_DEBUG ((DEBUG_VERBOSE, "[LEM]gEfiFirmwareVolume2Protocol status = %r,NumberOfHandles = %x \n",Status,NumberOfHandles));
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
                                               EFI_SECTION_PE32,//EFI_SECTION_RAW,
                                               0x0,
                                               Address,
                                               Size,
                                               &Authentication);
        LEM_DEBUG ((DEBUG_VERBOSE, "[LEM] LocateAndLoad Secure wipeImage status %r \n",Status));
        if (Status == EFI_SUCCESS) 
            break;
    }
    
    pBS->FreePool(HandleBuffer);
    return Status;
}

EFI_STATUS
LoadSecureWipeApp(){
    
      EFI_STATUS     Status;
      EFI_HANDLE     Handle;
      EFI_DEVICE_PATH_PROTOCOL *devicePath = NULL;
      UINT32          DStatus = 0;
      EFI_HANDLE                      mUsbHiddenProtocolHandle = NULL;
      SECUREWIPE_USB_HIDDEN_PROTOCOL  UsbdriveResource;
      EFI_GUID gSecurewipeUsbHiddenProtolGuid = SECUREWIPE_USB_HIDDEN_PROTOCOL_GUID;
      EFI_GUID gSecurewipeSkuAndFunctionGuid = {0x683daeda, 0xde22, 0x4a51, {0x9d,0xec,0x9a,0x15,0xbb,0x0c,0x10,0xb9}};
      UINTN     VariableSize;
      UINT32    Attributes = EFI_VARIABLE_RUNTIME_ACCESS|EFI_VARIABLE_BOOTSERVICE_ACCESS|EFI_VARIABLE_NON_VOLATILE;
      CHAR8     ThinkBrandType = 0;
        
      LEM_DEBUG (( DEBUG_VERBOSE, "[Secure Wipe] LoadSecureWipeApp entry \n"));
      
      // pick up which logo to display either SKU_TYPE_LENOVO_BRAND/SKU_TYPE_THINK_PRODUCT
      Status = pRS->GetVariable(SECURE_VARIALBE_LOGO_NAME, &gSecurewipeSkuAndFunctionGuid, &Attributes, &VariableSize, &ThinkBrandType);
      if (EFI_ERROR(Status)){
          CheckLenovoSKUNumberString(&ThinkBrandType);
          LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] LoadSecureWipeApp ThinkBrandType:%x \n",ThinkBrandType));
          
          VariableSize = sizeof(UINT8);
          Status = pRS->SetVariable(SECURE_VARIALBE_LOGO_NAME, 
                                   &gSecurewipeSkuAndFunctionGuid, 
                                   Attributes,
                                   VariableSize, 
                                   &ThinkBrandType);
         if (EFI_ERROR(Status)){
             LEM_DEBUG (( DEBUG_VERBOSE, "[Secure Wipe] LoadSecureWipeApp SetVariable error! \n"));
         }
      }

      
      UsbdriveResource.bShow = FALSE;
      // install a specific protocol to decide usb drive display or not....
        Status = pBS->InstallProtocolInterface (
                        &mUsbHiddenProtocolHandle,
                        &gSecurewipeUsbHiddenProtolGuid,
                        EFI_NATIVE_INTERFACE,
                        &UsbdriveResource
                        );
      
     devicePath = BuildFVDevicePath();
     Status = pBS->LoadImage(FALSE, ThisImageHandle, devicePath, gImagePtr, gImageSize, &Handle);
     LEM_DEBUG ((DEBUG_VERBOSE, "[Secure Wipe]LoadImage SecureWipe.efi %r \n",Status));

     if(!EFI_ERROR(Status)){
         Status = pBS->StartImage(Handle, NULL, NULL);
         LEM_DEBUG ((DEBUG_VERBOSE, "[Secure Wipe]StartImage SecureWipe.efi %r \n",Status));
     }
      
    return Status;
}


/**
    Procedure: LoadComputraceImageEntry
    Description: 
    
    @param   IN EFI_HANDLE        ImageHandle,
             IN EFI_SYSTEM_TABLE  *SystemTable
            
    @retval  
     
**/

EFI_STATUS
LoadSecureWipeImageEntry(
    IN EFI_HANDLE        ImageHandle,
    IN EFI_SYSTEM_TABLE  *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_EVENT                   ReadyToBootEvent = NULL;
    EFI_HANDLE                  NewHandle;
    EFI_GUID   LoadSecureWipeAppProtocolGuid = LOAD_SECURE_WIPE_APP_PROTOCOL_GUID;
    LOAD_SECURE_WIPE_APP_PROTOCOL * LoadSecureWipeAppProtocol= NULL;
           

     LEM_DEBUG ((DEBUG_VERBOSE, "[secure Wipe]LoadSecureWipeImageEntry \n"));
     
     InitAmiLib(ImageHandle, SystemTable);
     ThisImageHandle = ImageHandle;
     
     Status = LocateAndLoadRawData(&gOptROMSection, &gImagePtr, &gImageSize);
     LEM_DEBUG ((DEBUG_VERBOSE, "[secure Wipe]LocateAndLoadRawData status = %r ,gImagePtr = %x gImageSize = %x\n",Status,gImagePtr,gImageSize));
     

       
         
         //allocate buffer and initial NECWlanPromptProtocol
         Status = pBS->AllocatePool(
                         EfiBootServicesData,
                         sizeof(LOAD_SECURE_WIPE_APP_PROTOCOL),
                         &LoadSecureWipeAppProtocol);
         if (EFI_ERROR(Status)) return Status;
        
         LoadSecureWipeAppProtocol->LoadSecureWipeApp=LoadSecureWipeApp;
         
         //install NECWlanPromptProtocol
         NewHandle = NULL; 
         Status = pBS->InstallProtocolInterface (
                         &NewHandle,
                         &LoadSecureWipeAppProtocolGuid, 
                         EFI_NATIVE_INTERFACE,
                         LoadSecureWipeAppProtocol
                         );
         LEM_DEBUG (( DEBUG_VERBOSE, "[Secure Wipe] Install LoadSecureWipeAppProtocol %r \n",Status));
     
     
         //Status = CreateReadyToBootEvent(TPL_CALLBACK,
          //                                        OnSecureWipeReadyToBoot,
         //                                         NULL,
         //                                         &ReadyToBootEvent );
              
     return Status;
  
}
