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
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//*************************************************************************
// $Header: \Lenovo\OEMEM\UefiDMBM\UefiDMBMLib.c   2012/11/1 10:16:56 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/11/1 10:17:01  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\Lenovo\OEMEM\UefiDMBM\UefiDMBMLib.c $
// 
// 1. 2012/11/1 10:17:05    lucifer
//   Create    
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: UefiDMBMLib.c
//
// Description: 
//        POST UEFI DMBM functions
//
//<AMI_FHDR_END>
//**********************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <token.h>
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\SimpleFileSystem.h>
#include <Protocol\DevicePath.h>
#include <Protocol\GraphicsOutput.h>
#include <Protocol\AcpiTable.h>
#include <ACPI.H>
#include <GenericVar.H>
#include "AMIVfr.h"
#include "UefiDMBMLib.h"
#if defined(LenovoTSE_SUPPORT) && (LenovoTSE_SUPPORT==1)
#include <LEMTseEsa.h>
#endif
#include <Protocol\LEMPostFlagProtocol.h>
#include <Library\DevicePathLib.h>

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------
extern UINTN   gTableKey;
extern VOID    *gBgrtSafeBuffer; //EIP 58954 For BGRT table support
extern EFI_HANDLE    gImageHandle;
extern EFI_EVENT     gShellLaunchEvent;
extern VOID  InvalidateStatusInBgrtWrapper (VOID);  //LEM_D20150918_FL_UefiDmbmLogoShift
UINT8 CalculateChecksum (VOID *AcpiTable, UINT8 TableSize);
VOID SetGetBgrtCoordinates (
    UINTN    *DestX,
    UINTN    *DestY,
    UINTN   *Width,
    UINTN   *Height,
    BOOLEAN Command
    );
EFI_DEVICE_PATH_PROTOCOL* _DiscoverPartition(EFI_DEVICE_PATH_PROTOCOL *DevicePath);

EFI_DEVICE_PATH_PROTOCOL *
EfiFileDevicePath (
  IN EFI_HANDLE               Device  OPTIONAL,
  IN CHAR16                   *FileName
);

VOID _RegisterShellGuid (VOID);
EFI_STATUS
EfiLibNamedEventSignal (
  IN EFI_GUID            *Name
  );

BOOLEAN     OKR9EfiPresent = FALSE;
//LEM_D20180306_CZ_RNRResolution Start
BOOLEAN     RNRInvoke = FALSE;
//LEM_D20180306_CZ_RNRResolution End
//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------
EFI_HANDLE  gLRSHandle = NULL;
CHAR16     *gLRSFileName = NULL;
UINT32      BackupGOPMode = 0;


//!!! 
//!!! NOTE: BGRT_TABLE struct is from EDK\MiniSetup\BootOnly\postmgmt.c
//!!!
#pragma pack (1)
typedef struct                    //Structure for forming BGRT Table
{
    UINT16  Version;
    UINT8   Status;
    UINT8   ImageType;
    UINT64  ImageAddress;
    UINT32  ImageOffsetX;
    UINT32  ImageOffsetY;
}BGRT_TABLE;
#pragma pack()

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------

/**
    Procedure:  RecalculateBgrtImageXYByScreenResolution
    Description:   When screen resolution changed, the BGRT image X,Y need to be 
                    recalcalated to avoid BGRT logo is showed abnormal. 
        
    @param[in]  UINT32 HorizontalResolution,
    @param[in]  UINT32 VerticalResolution
    
    @retval  VOID
    
**/
VOID RecalculateBgrtImageXYByScreenResolution (    
    IN  UINT32 HorizontalResolution,
    IN  UINT32 VerticalResolution
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_GUID    AcpiTableProtocolGuid = EFI_ACPI_TABLE_PROTOCOL_GUID;
    BGRT_TABLE  *BgrtTable;
    EFI_ACPI_TABLE_PROTOCOL *AcpiTableInstance = NULL;
    UINTN    TableSize = 0;
#if TSE_USE_EDK_LIBRARY
    UINT8     AcpiHdrSize = sizeof (EFI_ACPI_DESCRIPTION_HEADER);
    EFI_ACPI_DESCRIPTION_HEADER *AcpiHdr;
#else
    UINT8 AcpiHdrSize = sizeof (ACPI_HDR);
    ACPI_HDR *AcpiHdr;
#endif
    UINT8    Checksum = 0;
    UINTN    SourceX ,SourceY;
    UINTN    LogoWidth = DEFAULT_LENOVO_LOGO_WIDTH ;
    UINTN    LogoHeight = DEFAULT_LENOVO_LOGO_HEIGHT;

    LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] In RecalculateBgrtImageXY \n"));
    if (NULL == gBgrtSafeBuffer)        //EIP 58954 For BGRT table support
    {
        return;
    }

    //Get the BGRT logo resolutions
    SetGetBgrtCoordinates (&SourceX, &SourceY, &LogoWidth, &LogoHeight, FALSE);        

    BgrtTable = (BGRT_TABLE  *)((UINT8 *)gBgrtSafeBuffer + AcpiHdrSize);
    BgrtTable->Status = 0;
//[MOD]LEM_D20120827_LL_LENOVO_LOGO_RESOLUTION start
    BgrtTable->ImageOffsetX = ((INTN)(HorizontalResolution-(UINT32)LogoWidth))/2;
    //BgrtTable->ImageOffsetY = ((((INTN)(HorizontalResolution - (UINT32)LogoWidth))/2)/5)*4;
    BgrtTable->ImageOffsetY = ((((INTN)(VerticalResolution - (UINT32)LogoHeight))/2)/5)*4; //Adjust BGRT Logo position. 
//[MOD]LEM_D20120827_LL_LENOVO_LOGO_RESOLUTION end    

#if TSE_USE_EDK_LIBRARY
    AcpiHdr = (EFI_ACPI_DESCRIPTION_HEADER *)gBgrtSafeBuffer;
#else
    AcpiHdr = (ACPI_HDR *)gBgrtSafeBuffer;
#endif

    Checksum = CalculateChecksum (&AcpiHdr, AcpiHdrSize);
    Checksum += CalculateChecksum (&BgrtTable, (UINT8)sizeof (BGRT_TABLE));
    AcpiHdr->Checksum = Checksum;

    Status = pBS->LocateProtocol (&AcpiTableProtocolGuid, NULL, &AcpiTableInstance);
    if (EFI_SUCCESS != Status)
    {
        return;
    }
    Status = AcpiTableInstance->UninstallAcpiTable (AcpiTableInstance, gTableKey);
    if (EFI_SUCCESS != Status)
    {
        return;
    }
    gTableKey = 0;        //If not set to 0 then ACPI table is not created again
    TableSize = AcpiHdrSize + sizeof(BGRT_TABLE);
    Status = AcpiTableInstance->InstallAcpiTable (AcpiTableInstance, gBgrtSafeBuffer, TableSize, &gTableKey);
}

/**
    Procedure:  BeforeLaunchLRSImage
    Description:   Before Launch LRS.efi ,need to set screen resolution to 1024*768 due
                    to if use native screen resolution , the font may be very small.. 
        
    @param[in]  
    
    @retval  VOID
    
**/
VOID BeforeLaunchLRSImage(){
    EFI_STATUS                                Status;
    UINTN                                   SizeOfInfo;
    UINT32                                  i;
    EFI_GRAPHICS_OUTPUT_PROTOCOL            *GOP = NULL;
    EFI_GRAPHICS_OUTPUT_MODE_INFORMATION    *pModeInfo = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] BeforeLaunchLRSImage entry \n" )) ;
    
    Status = pBS->LocateProtocol(
                &gEfiGraphicsOutputProtocolGuid,
                NULL, 
                &GOP                    
                );
    LEM_DEBUG (( DEBUG_VERBOSE , "  LocateProtocol gEfiGraphicsOutputProtocolGuid %r \n",Status )) ;
    if(EFI_ERROR(Status)) return ;
    
//LEM_D20180306_CZ_RNRResolution Start    
//    if(OKR9EfiPresent){
//    if(OKR9EfiPresent||RNRInvoke){
//LEM_D20180306_CZ_RNRResolution End        
        InvalidateStatusInBgrtWrapper();    //LEM_D20150918_FL_UefiDmbmLogoShift    //Don't Recalculate Resolution, which may cause Logo shift
        
//        LEM_DEBUG (( DEBUG_VERBOSE , "  OKR9EfiPresent %x, RNRInvoke %x, call InvalidateStatusInBgrtWrapper \n",OKR9EfiPresent, RNRInvoke )) ;
        return ;                            //LEM_D20150918_FL_UefiDmbmLogoShift
//    }
    
    BackupGOPMode = GOP->Mode->Mode;

    for(i = 0; i < GOP->Mode->MaxMode; i++) {
        Status = GOP->QueryMode(GOP, i, &SizeOfInfo, &pModeInfo);
        if (!EFI_ERROR(Status)){
            if ( pModeInfo->HorizontalResolution == UEFI_DMBM_resolution_HorRes && \
                 pModeInfo->VerticalResolution == UEFI_DMBM_resolution_VerRes ) 
            {
                LEM_DEBUG (( DEBUG_VERBOSE , "  RecalculateBgrtImageXYByScreenResolution %d * %d \n", pModeInfo->HorizontalResolution, pModeInfo->VerticalResolution )) ;
                RecalculateBgrtImageXYByScreenResolution(
                                pModeInfo->HorizontalResolution,
                                pModeInfo->VerticalResolution);
                GOP->SetMode (GOP, i);
                break;
            }
        }    
    }
}

/**
    Procedure:  AfterLaunchLRSImage
    Description: If Launch LRS.efi failed ,need to restore the screen resolution.
        
    @param[in]  
    
    @retval  VOID
    
**/
VOID AfterLaunchLRSImage(){
    EFI_STATUS                     Status;
    EFI_GRAPHICS_OUTPUT_PROTOCOL *GOP = NULL;
    UINTN                        SizeOfInfo;
    EFI_GRAPHICS_OUTPUT_MODE_INFORMATION    *pModeInfo = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] AfterLaunchLRSImage entry \n" )) ;
    
    Status = pBS->LocateProtocol(
                &gEfiGraphicsOutputProtocolGuid,
                NULL, 
                &GOP                    
                );
    LEM_DEBUG (( DEBUG_VERBOSE , "  LocateProtocol gEfiGraphicsOutputProtocolGuid %r \n",Status )) ;
    if(EFI_ERROR(Status)) return ;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  OKR9EfiPresent %x, RNRInvoke %x \n",OKR9EfiPresent, RNRInvoke )) ;
    
    return;
    
    if(OKR9EfiPresent) return ;    //LEM_D20150918_FL_UefiDmbmLogoShift
//LEM_D20180306_CZ_RNRResolution Start    
    if(RNRInvoke)  return ; 
//LEM_D20180306_CZ_RNRResolution End 
    
    if( GOP->Mode->Mode != BackupGOPMode){
        GOP->SetMode (GOP, BackupGOPMode);
        Status = GOP->QueryMode(GOP, GOP->Mode->Mode, &SizeOfInfo, &pModeInfo);
        LEM_DEBUG (( DEBUG_VERBOSE , "  restore GOP Back RecalculateBgrtImageXYByScreenResolution %d * %d \n",pModeInfo->HorizontalResolution, pModeInfo->VerticalResolution )) ;
        RecalculateBgrtImageXYByScreenResolution(
                        pModeInfo->HorizontalResolution,
                        pModeInfo->VerticalResolution);
    }
}

VOID
IfOkr9Present(
  IN  EFI_HANDLE  LRSHandle
)
{
    EFI_STATUS                  Status;
    EFI_HANDLE                  Handle = LRSHandle;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL    *FileSystem = NULL;
    EFI_FILE_PROTOCOL           *pRootFile=NULL;
    EFI_FILE_PROTOCOL           *pFile=NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] IfOkr9Present entry \n" )) ;
    if(LRSHandle == NULL) return;
    
    Status=pBS->HandleProtocol(Handle,&gEfiSimpleFileSystemProtocolGuid, &FileSystem);
    if (EFI_ERROR (Status)) return;
    
    Status=FileSystem->OpenVolume(FileSystem,&pRootFile);
    if (EFI_ERROR (Status)) return;
    
    Status =pRootFile->Open(pRootFile,&pFile,L"EFI\\BOOT\\okr9.efi",EFI_FILE_MODE_READ,0);
    if (!EFI_ERROR (Status)){
        LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] found okr9.efi, set flag OKR9EfiPresent to TRUE \n" )) ;
        OKR9EfiPresent = TRUE;
    }
    if(pFile) {
        pFile->Close(pFile);     
        pFile = NULL;
    }
    if(pRootFile)pRootFile->Close(pRootFile);
    
    return;
}

/**
    Procedure:  SetPostFlagLRSNotLoaded
    Description: Lenovo Referenced EFI System OKR / EDU
        
    @param[in]  UINT8 Value
                     0: LRS Loaded
                     others: LRS Not Loaded
    
    @retval  VOID
    
**/
void
SetPostFlagLRSNotLoaded(
  UINT8 Value
)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    EFI_GUID      gEfiLEMPostFlagProtocolGuid = EFI_LEM_POST_FLAG_PROTOCOL_GUID;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    UINT8         LRSNotLoaded = Value;
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if((EFI_ERROR(Status)) || (PostFlagProtocol == NULL)) return;
    
    POST_FLAG_WRITE_MARCO(PostFlagProtocol, LRSNotLoaded, sizeof(UINT8), &LRSNotLoaded);
    
    return;
}

/**
    Procedure:  LaunchLRSImage
    Description: This routine will invoke the uefi dmbm .efi file
        
    @param[in]  EFI_HANDLE  LRSHandle,
    @param[in]  CHAR16      *ImageName
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
LaunchLRSImage(
  IN  EFI_HANDLE  LRSHandle,
  IN  CHAR16      *ImageName
)
{
    EFI_STATUS                  Status;
    EFI_HANDLE                  handle;
    EFI_TPL                     CurrentTpl;
    EFI_DEVICE_PATH_PROTOCOL    *FilePath = NULL;
    EFI_GUID    Bootguid = AMITSE_EVENT_BEFORE_BOOT_GUID;

    LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] LaunchLRSImage \n")); 
    
    FilePath = EfiFileDevicePath( LRSHandle, ImageName );

    if(FilePath == NULL)    return    EFI_NOT_FOUND;
    
    IfOkr9Present(LRSHandle);

    CurrentTpl = pBS->RaiseTPL( TPL_HIGH_LEVEL );
    pBS->RestoreTPL( TPL_APPLICATION );
    if (FilePath->Type==MEDIA_DEVICE_PATH && FilePath->SubType==MEDIA_HARDDRIVE_DP)
    {
        FilePath = _DiscoverPartition(FilePath);
    }

    Status = pBS->LoadImage( TRUE, gImageHandle, FilePath, NULL, 0, &handle );
    LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] LoadImage = %r \n", Status)); 
    
    if (!EFI_ERROR(Status)){

        // Signal AMITSE_EVENT_BEFORE_BOOT_GUID Event;
        EfiLibNamedEventSignal (&Bootguid);

        _RegisterShellGuid ();

        BeforeLaunchLRSImage();
        LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] StartImage \n")); 
        SetPostFlagLRSNotLoaded(0);
        Status = pBS->StartImage( handle, NULL, NULL );
        SetPostFlagLRSNotLoaded(1);
        AfterLaunchLRSImage();

        if (NULL != gShellLaunchEvent)                //EIP 77400 Close the event if it is not the shell boot
        {
            pBS->CloseEvent (gShellLaunchEvent);
        }
    }

    return    Status;
}

/**
    Procedure:  BootLRSImage
    Description:  This routine will boot to OKR/EDU 
        
    @param[in]   EFI_EVENT    Event,
    @param[in]   VOID       *Context
    
    @retval  EFI_STATUS
    
**/
VOID BootLRSImage (
    IN EFI_EVENT    Event,
    IN VOID       *Context
)
{
    if(gLRSHandle==NULL || gLRSFileName==NULL) return;

    LaunchLRSImage(gLRSHandle,gLRSFileName);
    pBS->CloseEvent(Event);
}

/**
    Procedure:  CreateLaunchLRSImageEvent
    Description:  This routine will create ready to boot event to boot to OKR/EDU 
        
    @param[in]   EFI_HANDLE  LRSHandle,
    @param[in]   CHAR16      *ImageName
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
CreateLaunchLRSImageEvent(
    IN    EFI_HANDLE  LRSHandle,
    IN  CHAR16      *ImageName
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
#if defined(LenovoTSE_SUPPORT) && (LenovoTSE_SUPPORT==1)
    EFI_EVENT   AfterReadyToBootEvent;
    VOID       *AfterReadyToBootReg = NULL;
    EFI_GUID    gAfteReadyToBootGuid = LENOVO_AFTER_READY_TO_BOOT_GUID;
    
#endif  
    
    if(LRSHandle==NULL || ImageName==NULL) return EFI_INVALID_PARAMETER;

    gLRSHandle = LRSHandle;
    gLRSFileName = ImageName;

#if defined(LenovoTSE_SUPPORT) && (LenovoTSE_SUPPORT==1)
    Status = RegisterProtocolCallback(
        &gAfteReadyToBootGuid, BootLRSImage,
        NULL,&AfterReadyToBootEvent, &AfterReadyToBootReg
        );
    LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] AfteReadyToBoot = %r \n", Status)); 
#endif
    
    return    Status;
}

/**
    Procedure:  CheckIfIsMbrPartition
    Description:  This routine will the if this FS is from MBR partition
        
    @param[in]   EFI_HANDLE Handle
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
CheckIfIsMbrPartition(
    IN    EFI_HANDLE Handle
)
{
    EFI_STATUS    Status;
    EFI_DEVICE_PATH_PROTOCOL *DevicePathNode,*PreDevicePathNode=NULL;
    HARDDRIVE_DEVICE_PATH     *HdDevicePath=NULL;

    EFI_GUID    gEfiDevicePathProtocolGuid = EFI_DEVICE_PATH_PROTOCOL_GUID;
//    EFI_GUID    gLeOsGuid = gLRS_ESP_GUID;

    Status = pBS->HandleProtocol(Handle, &gEfiDevicePathProtocolGuid, &DevicePathNode);
    if(EFI_ERROR(Status))    return    Status;

    while (!IsDevicePathEnd (DevicePathNode)) {
        //
        // Find the MBR partition
        //
        if (DevicePathType (DevicePathNode) == MEDIA_DEVICE_PATH &&
          DevicePathSubType (DevicePathNode) == MEDIA_HARDDRIVE_DP) {
            HdDevicePath = (HARDDRIVE_DEVICE_PATH *) DevicePathNode;
            //
            // Check whether it is a MBR partition or not
            //                           
            if (PreDevicePathNode != NULL &&
                HdDevicePath->MBRType == MBR_TYPE_MASTER_BOOT_RECORD && 
                HdDevicePath->SignatureType == SIGNATURE_TYPE_MBR/* &&
                !MemCmp(HdDevicePath->Signature,&gLeOsGuid,16)*/) 
            {
                LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] Find MBR partition\n" ));   
                return    EFI_SUCCESS; 
            }
        }
        PreDevicePathNode = DevicePathNode;
        DevicePathNode    = NextDevicePathNode (DevicePathNode);
    }
    return    EFI_NOT_FOUND;
}
 
/**
    Procedure:  CheckIfIsGptPartition
    Description:  This routine will invoke the uefi dmbm .efi file 
        
    @param[in]   EFI_HANDLE Handle
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
CheckIfIsGptPartition(
    IN    EFI_HANDLE Handle
)
{
    EFI_STATUS    Status;
    EFI_DEVICE_PATH_PROTOCOL *DevicePathNode,*PreDevicePathNode=NULL;
    HARDDRIVE_DEVICE_PATH     *HdDevicePath=NULL;

    EFI_GUID    gEfiDevicePathProtocolGuid = EFI_DEVICE_PATH_PROTOCOL_GUID;
    EFI_GUID    gLeOsGuid = LRS_ESP_GUID;


    Status = pBS->HandleProtocol(Handle, &gEfiDevicePathProtocolGuid, &DevicePathNode);
    if(EFI_ERROR(Status))    return    Status;

    while (!IsDevicePathEnd (DevicePathNode)) {
        //
        // Find the Gpt partition
        //
        if (DevicePathType (DevicePathNode) == MEDIA_DEVICE_PATH &&
          DevicePathSubType (DevicePathNode) == MEDIA_HARDDRIVE_DP) {
            HdDevicePath = (HARDDRIVE_DEVICE_PATH *) DevicePathNode;
            //
            // Check whether it is a gpt partition or not
            //                           
            if (PreDevicePathNode != NULL &&
                HdDevicePath->MBRType == MBR_TYPE_EFI_PARTITION_TABLE_HEADER && 
                HdDevicePath->SignatureType == SIGNATURE_TYPE_GUID/* &&
                !MemCmp(HdDevicePath->Signature,&gLeOsGuid,16)*/) 
            {
                LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] --Find GPT partition -- \n" ));   
                return    EFI_SUCCESS; 
            }
        }
        PreDevicePathNode = DevicePathNode;
        DevicePathNode    = NextDevicePathNode (DevicePathNode);
    }
    return    EFI_NOT_FOUND;
}

/**
    Procedure:  GetDMBMHOTKey
    Description:  This routine will get the L"DMBMHOTKey"
        
    @param[in]  UINT8 *pDMBMHOTKey
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
GetDMBMHOTKey(
    IN     UINT8 *pDMBMHOTKey
)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINT8         DMBMHOTKey = 0;
    EFI_GUID      gEfiLEMPostFlagProtocolGuid = EFI_LEM_POST_FLAG_PROTOCOL_GUID;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
//LEM_FL_D20150608_DMBMHOTKey Start
    UINT8         VarDMBMHOTKey = 0;
    UINTN         VariableSize = sizeof(UINT8);
    UINT8         CmosParaData = 0;
    
    
    IoWrite8(0x70, CMOS_PARA_OFFSET);
    CmosParaData = IoRead8(0x71);
    IoWrite8(0x70, CMOS_PARA_OFFSET);
    IoWrite8(0x71, 0);
    
    Status = pRS->GetVariable(
            L"DMBMHOTKey",
            &gLenovoDmVariableGuid,
            NULL,
            &VariableSize,
            &VarDMBMHOTKey
            );
    if(!EFI_ERROR(Status) && VarDMBMHOTKey != UEFI_DMBM_NO_KEYPRESSED){
        *pDMBMHOTKey = VarDMBMHOTKey;
        return EFI_SUCCESS;
    }
//LEM_FL_D20150608_DMBMHOTKey End
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)|| (PostFlagProtocol==NULL)) return EFI_NOT_FOUND;
    
    POST_FLAG_READ_MARCO(PostFlagProtocol, DMBMHOTKey, sizeof(UINT8), &DMBMHOTKey);
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] GetDMBMHOTKey = %x \n" ,DMBMHOTKey)); 
    if(DMBMHOTKey == POST_FLAG_DEFAULT_VALUE) DMBMHOTKey = 0;
    
    if(DMBMHOTKey == 0){
        DMBMHOTKey = CmosParaData;
        SetDMBMHOTKey(DMBMHOTKey);
    }
    
    *pDMBMHOTKey = DMBMHOTKey;
    
    return  EFI_SUCCESS;
}
 
/**
    Procedure:  SetDMBMHOTKey
    Description:  This routine will Set the L"DMBMHOTKey"
        
    @param[in]  UINT8 DMBMHOTKey
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
SetDMBMHOTKey(
    IN     UINT8 DMBMHOTKey
)
{
    EFI_STATUS    Status;
    UINTN        VariableSize;
    
    //Lenovo Dual Mode Design Notes
    //DMBMHOTKey: based variable(BS, RT attribute)
    VariableSize = sizeof(UINT8);
    Status = pRS->SetVariable(
            L"DMBMHOTKey",
            &gLenovoDmVariableGuid,
            EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
            VariableSize,
            &DMBMHOTKey
            );
    return    Status;
}
 
/**
    Procedure:  GetDMBMBootKey
    Description:  This routine will get the L"DMBMBootKey"
        
    @param[in]  UINT8 *pDMBMBootKey
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
GetDMBMBootKey(
    IN     UINT8 *pDMBMBootKey
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINTN                           VariableSize;
    
    
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable(
            L"DMBMBootKey",
            &gLenovoDmVariableGuid,
            NULL,
            &VariableSize,
            pDMBMBootKey
            );
    if(EFI_ERROR(Status)) *pDMBMBootKey = UEFI_DMBM_NO_KEYPRESSED;
    
//    if(EFI_ERROR(Status) || *pDMBMBootKey == 0){
//        IoWrite8(0x70, CMOS_PARA_OFFSET);
//        *pDMBMBootKey = IoRead8(0x71);
//    }
    
    return Status;
}
 
/**
    Procedure:  SetDMBMBootKey
    Description:  This routine will Set the L"DMBMBootKey"
        
    @param[in]  UINT8  DMBMBootKey
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
SetDMBMBootKey(
    IN     UINT8 DMBMBootKey
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINTN                           VariableSize;
    
    
    VariableSize = sizeof(UINT8);
    //Windows AP SetFirmWareVariable DMBMBootKey as 0x08(the same value as while F2 Key pressed during POST)
    Status = pRS->SetVariable(
            L"DMBMBootKey",
            &gLenovoDmVariableGuid,
            EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_RUNTIME_ACCESS,
            VariableSize,
            &DMBMBootKey
            );
    
//    IoWrite8(0x70, CMOS_PARA_OFFSET);
//    IoWrite8(0x71, DMBMBootKey);
    
    return Status;
}
 
/**
    Procedure:  FilterHotKeyWhenErrorShown
    Description:  This routine will filter F2 when critical error shown
        
    @param[in]  
    
    @retval  BOOLEAN
    
**/
BOOLEAN
FilterHotKeyWhenErrorShown(
)
{
    EFI_STATUS    Status;
    UINT8         AvoidRunDMBM = 0;
    EFI_GUID      gEfiLEMPostFlagProtocolGuid = EFI_LEM_POST_FLAG_PROTOCOL_GUID;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)|| (PostFlagProtocol==NULL)) return FALSE;
    
    POST_FLAG_READ_MARCO(PostFlagProtocol, AvoidRunDMBM, sizeof(UINT8), &AvoidRunDMBM);
    
    if(AvoidRunDMBM == POST_FLAG_DEFAULT_VALUE) AvoidRunDMBM = 0;
    
    if(AvoidRunDMBM != 0x01)  return FALSE;

    return   TRUE;
}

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
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************