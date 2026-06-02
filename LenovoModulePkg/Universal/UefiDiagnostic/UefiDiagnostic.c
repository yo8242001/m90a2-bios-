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
// $Header: /Lenovo/OEMEM/UefiDiagnostic/UefiDiagnostic.c      12/11/27 3:54p Carolgao $
//
// $Revision: 1 $
//
// $Date: 12/11/27 3:54p $
//******************************************************************************
// Revision History
// ----------------
// $Log: /Lenovo/OEMEM/UefiDiagnostic/UefiDiagnostic.c  $
// 
// 1     12/11/27 3:54p  Carolgao
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  UefiDiagnostic.c
//
// Description:	This is the source of the UefiDiagnostic Technology driver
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
#include <OA2RomHoleData.h>
#include <Protocol/LoadedImage.h>
#include <Protocol\DevicePath.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Library/OEMEMLib.h>
#include <Protocol/FirmwareVolume2.h>
#include <Protocol\RomHoleReplacementProtocol.h>
#include <Protocol\LoadDiagnosticAppProtocol.h>//EIP575251++


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

EFI_GUID                gInitEmbeddedSection = 
    {0x550ca2b8, 0x4e82, 0x41ff, 0xaa, 0xc6, 0xb6, 0x37, 0x3d, 0x5d, 0xf7, 0x7f};

VOID		            *gImageAddr = NULL;
UINTN		            gImageSize = 0;
EFI_HANDLE              Handle;
EFI_GUID                gSetupGuid = SETUP_GUID;
EFI_HANDLE              gImageHandle;

/**
    Procedure:   FuncSupport
    Description: Support this function or not
        
    @param void                          
    
    @retval BOOLEAN   - TRUE(1)  support
                      - FALSE(0) not support
**/
BOOLEAN
FuncSupport()
{
	EFI_STATUS	            Status;
	UINTN                   VariableSize = 0;
	SETUP_DATA              SetupData;
    UINT8                   PcDoctorFlag = 0;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
    
    VariableSize = sizeof(SETUP_DATA);
    
    Status = pRS->GetVariable (L"Setup",
                    &gSetupGuid,
                    NULL,
                    &VariableSize,
                    &SetupData);
    if(EFI_ERROR(Status)) return FALSE;
    
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(!EFI_ERROR(Status))
    {
        Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
        if(!EFI_ERROR(Status))
        {
            if(SysManuSetting.reserved3)
                return FALSE;
        }
    }
    
    VariableSize=sizeof(UINT8);
	Status = pRS->GetVariable(L"pcdoctorflag",
			&gLenovoGlobalVariableGuid,
			NULL,
			&VariableSize,
			&PcDoctorFlag
	        );
    if(EFI_ERROR(Status)) return FALSE;
	return (((BOOLEAN)PcDoctorFlag == 0x55) && ((BOOLEAN)SetupData.PcDoctorSupport) && (Status == EFI_SUCCESS));
}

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
    Procedure:   BuildFVDevicePath
    Description: This function builds the device path for
                 loading image loader which type is EFI application.
        
    @param void                          
    
    @retval void
    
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
                     &gInitEmbeddedSection,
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
        MemCpy( &gFvFile.FvFileName, &gInitEmbeddedSection, sizeof(EFI_GUID) );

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
    Procedure: BadgingCommunicateFlashInterface
    Description: 

    @param   *FfsGuid    - Pointer to GUID of the FFS file to read
             *Address    - Address of the buffer to read data into
             *Size       - Size of the buffer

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
//EIP575251>>++
/**
    Procedure: LoadDiagnosticApp
    Description: This function is invoked when load Lenovo diagnostic App
    
    @param     
    @retval  
     
**/
VOID
LoadDiagnosticApp(){
    EFI_STATUS                  Status = EFI_SUCCESS; 
    EFI_DEVICE_PATH_PROTOCOL    *devicePath = NULL;
    
    Status = LocateAndLoadRawData(
            &gInitEmbeddedSection,
            &gImageAddr,
            &gImageSize);
    if(EFI_ERROR(Status)) return ;
    
    devicePath = BuildFVDevicePath();
    
    Status = pBS->LoadImage(FALSE, gImageHandle, devicePath, gImageAddr, gImageSize, &Handle);
    LEM_DEBUG ((DEBUG_VERBOSE, "[LEM] LoadImage DiagnosticApp.efi %r \n",Status));
    if(EFI_ERROR(Status)) return ;
    
    pBS->RaiseTPL(TPL_HIGH_LEVEL);
    pBS->RestoreTPL(TPL_APPLICATION);
    Status = pBS->StartImage(Handle, NULL, NULL);
    
    pRS->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);
//    SBLib_ResetSystem(EfiResetWarm);
    EFI_DEADLOOP();
}

EFI_STATUS
InstallLoadDiagnosticAppProtocol()
{
    EFI_STATUS                    Status = EFI_SUCCESS;
    EFI_HANDLE                    Handle = NULL;
    EFI_GUID                      LoadDiagnosticAppProtocolGuid = LOAD_DIAGNOSTIC_APP_PROTOCOL_GUID;
    LOAD_DIAGNOSTIC_APP_PROTOCOL  *LoadDiagnosticAppProtocol= NULL;
    
    LEM_DEBUG ((DEBUG_VERBOSE, "[LEM] InstallLoadDiagnosticAppProtocol Entry \n"));
    
    Status = pBS->AllocatePool(
                    EfiBootServicesData,
                    sizeof(LOAD_DIAGNOSTIC_APP_PROTOCOL),
                    &LoadDiagnosticAppProtocol);
    if (EFI_ERROR(Status)) return Status;
    
    LoadDiagnosticAppProtocol->LoadDiagnosticApp = LoadDiagnosticApp;
    
    Status = pBS->InstallProtocolInterface (
                    &Handle,
                    &LoadDiagnosticAppProtocolGuid, 
                    EFI_NATIVE_INTERFACE,
                    LoadDiagnosticAppProtocol
                    );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] Install LoadDiagnosticAppProtocol %r \n",Status));
    
    return Status;
}
//EIP575251<<++

/**
    Procedure: OnDiagnosticFunReadyToBoot
    Description: This function is invoked when READY_TO_BOOT event is signaled.
                    It will:
                    1)to diagnose hardware

    @param     IN EFI_EVENT  Event,
               IN VOID       *Context

    @retval  
     
**/
VOID
OnDiagnosticFunReadyToBoot(
  IN EFI_EVENT  Event,
  IN VOID       *Context
)
{
    //EIP575251>>--
/*    EFI_STATUS                  Status; 
    EFI_DEVICE_PATH_PROTOCOL    *devicePath = NULL;
    
    
    if (!FuncSupport()) return;
    
    Status = LocateAndLoadRawData(
            &gInitEmbeddedSection,
            &gImageAddr,
            &gImageSize);
    
    if(EFI_ERROR(Status)) return;
    
    devicePath = BuildFVDevicePath();
    
    Status = pBS->LoadImage(FALSE, gImageHandle, devicePath, gImageAddr, gImageSize, &Handle);
    if(EFI_ERROR(Status)) return;
    
    pBS->RaiseTPL(TPL_HIGH_LEVEL);
    pBS->RestoreTPL(TPL_APPLICATION);
    Status = pBS->StartImage(Handle, NULL, NULL);
    
    pRS->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);
//    SBLib_ResetSystem(EfiResetWarm);
    EFI_DEADLOOP(); */
//EIP575251<<--

//EIP575251>>++
    if(Event) pBS->CloseEvent (Event);

    if (!FuncSupport()) return;
    
    LoadDiagnosticApp();
    
    return;
//EIP575251<<++
    
}
 
/**
    Procedure: UefiDiagnosticEntryPoint
    Description:UefiDiagnostic Technology entry point

    @param   IN EFI_HANDLE ImageHandle,
             IN EFI_SYSTEM_TABLE *SystemTable

    @retval  EFI_STATUS
     
**/
EFI_STATUS UefiDiagnosticEntryPoint(
	IN EFI_HANDLE ImageHandle,
	IN EFI_SYSTEM_TABLE *SystemTable
)
{
	EFI_STATUS      Status = EFI_SUCCESS;
    EFI_EVENT       ReadyToBootEvent;
    
    
    InitAmiLib(ImageHandle,SystemTable); 

    gImageHandle = ImageHandle;
    //EIP575251>>++
    //Install Load Diagnostic App Protocol,it's used in F12 APP menu
    InstallLoadDiagnosticAppProtocol();
    //EIP575251<<++

    // create ready to boot event
    Status = CreateReadyToBootEvent(
            TPL_CALLBACK,
            OnDiagnosticFunReadyToBoot,
            NULL,
            &ReadyToBootEvent );
    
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
