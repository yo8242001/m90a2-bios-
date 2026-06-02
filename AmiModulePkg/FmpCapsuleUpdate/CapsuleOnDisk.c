//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
/**
 * @file CapsuleOnDisk.c
 * @brief Implementation of UEFI Specification v2.4 section 32.2 7.5.5 and 7.5.6
 */

#include <Protocol/DevicePath.h>
#include <Protocol/BlockIo.h>
#include <Protocol/DevicePathToText.h>

#include <Library/UefiLib.h>
#include <Library/PrintLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DevicePathLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/AmiCapsuleUpdateLib.h>
#include <Guid/GlobalVariable.h>
#include <Guid/FmpCapsule.h>

#include <Capsule.h>
#include "FmpCapsuleUpdate.h"

/**
  Number of last NVRAM variable used to report capsule results
**/
static UINT16 LastVariable;

/**
  Capsule report variable guid
**/
static EFI_GUID gEfiCapsuleReportGuid = EFI_CAPSULE_REPORT_GUID;

static EFI_GUID gAmiFwCapsuleGuid   = APTIO_FW_CAPSULE_GUID;
static EFI_HANDLE CapsuleDevice;
static VOID *AmiFwImageFile = NULL;
static UINTN AmiFwImageFileSize = 0;
static CHAR16 *AmiFwImageFileName = NULL;

VOID * GetSortedFileList (VOID *Dir);

/**
 * @brief Checks if submitted image is main BIOS update image
 *
 * @param Image Pointer to image
 * @param FileName Image filename
 *
 * @return EFI_SUCCESS if image is main BIOS update image, EFI_NOT_FOUND otherwise
 */
EFI_STATUS ProcessAmiFwImage (EFI_CAPSULE_HEADER *Image, UINTN Size, CHAR16 *FileName)
{
    if (!AmiIsFwUpdateCapsule (Image))
        return EFI_NOT_FOUND;
    
    if (!BDS_FW_UPDATE_CAPSULE_LOAD) { //save name for PEI access
    	AmiFwImageFileName = (CHAR16 *)AllocatePool (StrSize (FileName));
    	StrCpy (AmiFwImageFileName, FileName);
        AmiFwImageFileSize = Size;
    } else { // save image for SMM access
    	AmiFwImageFile = Image;
    }
    return EFI_SUCCESS;
}

/**
 * @brief Search and process capsules on first boot device
 */
VOID ProcessCapsuleOnDisk (
    VOID
    )
{
    EFI_STATUS Status;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *Fs;
    EFI_FILE_PROTOCOL *Root;
    EFI_FILE_PROTOCOL *Dir;
    EFI_FILE_INFO *FileInfo;
    EFI_FILE_INFO **SortedFileList;
    BOOLEAN MainRomImage = FALSE;

    Status = CheckForMediaCapsule();
    if (EFI_ERROR(Status))
        return;

    CapsuleDevice = GetCapsuleDevice ();
    if (CapsuleDevice == NULL)
        return;
    
    Status = gBS->HandleProtocol (CapsuleDevice, &gEfiSimpleFileSystemProtocolGuid, &Fs);
    if (EFI_ERROR (Status))
        return;
    
    Status = Fs->OpenVolume (Fs, &Root);
    if (EFI_ERROR (Status))
        return;
    
    Status = Root->Open (Root, &Dir, L"\\EFI\\UpdateCapsule", EFI_FILE_MODE_READ, 0);
    if (EFI_ERROR (Status))
        return;

    SortedFileList = (EFI_FILE_INFO **)GetSortedFileList (Dir);
    while ((FileInfo = *SortedFileList++) != NULL) {
    	ProcessCapsuleFile (Dir, FileInfo);
    	FreePool (FileInfo);
    }
    Dir->Close (Dir);
    Root->Close (Root);
}

/**
  This function processes capsule stored in particular file

  @param[in] Dir        A pointer to directory where capsule file is present
  @param[in] FileInfo   A pointer to the capsule file information
  
**/
VOID ProcessCapsuleFile (
    IN EFI_FILE_PROTOCOL *Dir,
    IN EFI_FILE_INFO *FileInfo
    )
{
    EFI_FILE_PROTOCOL *File;
    VOID *FileBuffer;
    UINTN FileSize;
    EFI_STATUS Status;
    EFI_CAPSULE_HEADER *Capsule;
    
    if (FileInfo->Attribute & 0x1F) //check if file hidden/system/reserved/read-only/directory
        return;
    
    Status = Dir->Open (Dir, &File, FileInfo->FileName, EFI_FILE_MODE_READ | EFI_FILE_MODE_WRITE, 0);
    if (EFI_ERROR (Status))
        return;
    
    FileSize = (UINTN)FileInfo->FileSize;
    FileBuffer = AllocatePool (FileSize);
    if (FileBuffer == NULL)
        return;
    
    Status = File->Read (File, &FileSize, FileBuffer);
    if (EFI_ERROR (Status) || FileSize == 0) {  //error reading file
        FreePool (FileBuffer);
        return;
    }
    
    Capsule = (EFI_CAPSULE_HEADER *)FileBuffer;
    if (FileSize != Capsule->CapsuleImageSize) { //malformed capsule, do not process
        File->Delete (File);
        FreePool (FileBuffer);
        return;
    }

    Status = ProcessAmiFwImage (Capsule, FileSize, FileInfo->FileName);
    if (!EFI_ERROR (Status)) {       	    //this is main firmware update capsule
        if (BDS_FW_UPDATE_CAPSULE_LOAD)     //flash on current boot path - delete file
            File->Delete (File);
        else                                //flash after reset - free file buffer
            FreePool (FileBuffer);
    } else {
        FmpProcessCapsule (Capsule, FileInfo->FileName);
        File->Delete (File);
        FreePool (FileBuffer);
    }
}

/**
  This function returns handle of first boot device

  @return Handle of first device in boot order

**/
EFI_HANDLE GetCapsuleDevice (
    VOID
    )
{
    UINT8 *Var;
    EFI_LOAD_OPTION *BootOption;
    EFI_STATUS Status;
    CHAR16 BootOptionName[9];
    EFI_DEVICE_PATH_PROTOCOL *Dp;
    EFI_HANDLE Handle;
    
    Status = GetEfiGlobalVariable2 (L"BootNext", &Var, NULL);
    if (EFI_ERROR (Status)) {
        Status = GetEfiGlobalVariable2 (L"BootOrder", &Var, NULL);
        if (EFI_ERROR (Status))
            return NULL;
    }
    
    UnicodeSPrintAsciiFormat (BootOptionName, 18, "Boot%4X", *(UINT16 *) Var);
    gBS->FreePool (Var);
    
    Status = GetEfiGlobalVariable2 (BootOptionName, &BootOption, NULL);
    if (EFI_ERROR (Status))
        return NULL;
    
    Var = (UINT8 *) (BootOption + 1);
    Dp = (EFI_DEVICE_PATH_PROTOCOL *) (Var + StrSize ((CHAR16 *) Var));
    
    if (Dp->Type == MEDIA_DEVICE_PATH && Dp->SubType == MEDIA_HARDDRIVE_DP) {
        Handle = GetHddHandle (Dp);
    } else {
        Handle = GetNonHddHandle (Dp);
    }
    gBS->FreePool (BootOption);
    return Handle;
}

/**
  This function returns handle for given device path in case of HDD device

  @param[in] Dp        A pointer to device path of the device
  
  @return Handle of the device
**/
EFI_HANDLE GetHddHandle(
    EFI_DEVICE_PATH_PROTOCOL *Dp
    )
{
    EFI_STATUS Status;
    EFI_HANDLE *Handle;
    EFI_HANDLE Result = NULL;
    UINTN NoHandles;
    UINTN i;
    VOID *Interface;
    EFI_DEVICE_PATH_PROTOCOL *Hdp;
    EFI_DEVICE_PATH_PROTOCOL *Pdp;
    
    Status = gBS->LocateHandleBuffer (ByProtocol, &gEfiBlockIoProtocolGuid, NULL, &NoHandles, &Handle);
    if (EFI_ERROR (Status))
        return NULL;
    
    for (i = 0; i < NoHandles; i++) {
        Status = gBS->HandleProtocol (Handle[i], &gEfiSimpleFileSystemProtocolGuid, &Interface);
        if (EFI_ERROR (Status))
            continue;
        
        Status = gBS->HandleProtocol (Handle[i], &gEfiDevicePathProtocolGuid, &Hdp);
        if (EFI_ERROR (Status))
            continue;
        
        while (!IsDevicePathEnd(Hdp)) { //find partition node, that should be last one
            Pdp = Hdp;
            Hdp = NextDevicePathNode (Hdp);
        }
        
        if (!CompareMem (Pdp, Dp, DevicePathNodeLength (Pdp))) {
            Result = Handle[i];
            break;
        }
    }
    gBS->FreePool (Handle);
    return Result;
}

/**
  This function returns handle for given device path in case of Non-HDD device

  @param[in] Dp        A pointer to device path of the device
  
  @return Handle of the device
**/
EFI_HANDLE GetNonHddHandle(
    EFI_DEVICE_PATH_PROTOCOL *Dp
    )
{
    EFI_STATUS Status;
    EFI_HANDLE Handle;
    
    Status = gBS->LocateDevicePath(&gEfiSimpleFileSystemProtocolGuid, &Dp, &Handle);
    return (EFI_ERROR(Status)) ? NULL : Handle;
}

/**
  This function creates NVRAM variable with results of capsule execution

  @param[in] Capsule        A pointer to the capsule which execution results are populated
  @param[in] PayloadBuffer  A pointer to the payload within capsule that was processed
  @param[in] PayloadIndex   Index of the payload that was processed
  @param[in] Status         Payload execution status
  @param[in] FileName       Pointer to the filename - capsule origin
  
**/
VOID ReportResults (
    EFI_CAPSULE_HEADER *Capsule,
    VOID *PayloadBuffer,
    UINT16 PayloadIndex,
    EFI_STATUS Status,
    CHAR16 *FileName
    )
{
    EFI_CAPSULE_RESULT_VARIABLE_HEADER Header;
    EFI_CAPSULE_RESULT_VARIABLE_FMP    ExtHeader;
    EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER *Payload = 
        (EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER *)PayloadBuffer;
    CHAR16 *DpText;
    UINTN Size = sizeof (EFI_CAPSULE_RESULT_VARIABLE_HEADER) + 
                 sizeof (EFI_CAPSULE_RESULT_VARIABLE_FMP);
    UINTN DpTextSize;
    UINTN FileNameSize;
    UINT8 *Walker;
    VOID *Var;
    CHAR16 VarName[12];
    
    LastVariable = GetCapsuleReportLastVariable();
    
    Header.Reserved = 0;
    Header.CapsuleGuid = Capsule->CapsuleGuid;
    Header.CapsuleStatus = Status;
    gRT->GetTime (&Header.CapsuleProcessed, NULL);
    
    FileNameSize = (FileName == NULL) ? 2 : StrSize (FileName);
    
    DpText = GetDpText (Payload);
    DpTextSize = (DpText == NULL) ? 2 : StrSize (DpText);
    
    Size += DpTextSize + FileNameSize;
    
    ExtHeader.Version = 1;
    ExtHeader.PayloadIndex = (UINT8) PayloadIndex;
    ExtHeader.UpdateImageIndex = Payload->UpdateImageIndex;
    ExtHeader.UpdateImageTypeId = Payload->UpdateImageTypeId;
    
    Walker = AllocatePool (Size);
    if (Walker == NULL)
        return;
    
    Var = (VOID *)Walker;
    
    Header.VariableTotalSize = (UINT32)Size;
    
    CopyMem (Walker, &Header, sizeof (EFI_CAPSULE_RESULT_VARIABLE_HEADER));
    Walker += sizeof (EFI_CAPSULE_RESULT_VARIABLE_HEADER);
    CopyMem (Walker, &ExtHeader, sizeof (EFI_CAPSULE_RESULT_VARIABLE_FMP));
    Walker += sizeof (EFI_CAPSULE_RESULT_VARIABLE_FMP);
    
    if (FileName == NULL) {
        *(UINT16 *)Walker = 0;
        Walker += 2;
    } else {
        CopyMem (Walker, FileName, FileNameSize);
        Walker += FileNameSize;
    }
    
    if (DpText == NULL) {
        *(UINT16 *)Walker = 0;
        Walker += 2;
    } else {
        CopyMem (Walker, DpText, DpTextSize);
        gBS->FreePool (DpText);
    }
    
    UnicodeSPrintAsciiFormat (VarName, 24, "Capsule%4X", LastVariable);
    gRT->SetVariable (VarName, 
            &gEfiCapsuleReportGuid, 
            EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
            Size,
            Var);
    LastVariable++;
    if (LastVariable > CAPSULE_MAX_VALUE)
        LastVariable = 0;                   //we reset LastCapsuleVariable value once CAPSULE_MAX_VALUE is reached
    FreePool (Var);
}

/**
  This function populates MaxCapsuleVariable number and LastCapsuleVariable number
**/
VOID PopulateVariables (
    VOID
    )
{
    CHAR16 Var[12];
    UINTN DataSize = 11 * sizeof (CHAR16);
    
    UnicodeSPrintAsciiFormat (Var, 24, "Capsule%4X", CAPSULE_MAX_VALUE);
    gRT->SetVariable (L"CapsuleMax", 
            &gEfiCapsuleReportGuid, 
            EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
            DataSize,
            Var);
    
    UnicodeSPrintAsciiFormat (Var, 24, "Capsule%4X", LastVariable - 1);
    gRT->SetVariable (L"CapsuleLast", 
            &gEfiCapsuleReportGuid, 
            EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
            DataSize,
            Var);
    
}

/**
  This function returns LastCapsuleVariable number from previous reports

  @return Number of LastCapsuleVariable
**/
UINT16 GetCapsuleReportLastVariable (
    VOID
    )
{
    EFI_STATUS Status;
    CHAR16 Var[12];
    UINTN DataSize = 11 * sizeof (CHAR16);
    UINT16 Result;
    
    Status = gRT->GetVariable (L"CapsuleLast", 
                &gEfiCapsuleReportGuid, 
                NULL,
                &DataSize,
                Var);
    if (EFI_ERROR (Status))
        return 0;
    
    Var[11] = 0;
    Result = (UINT16) StrHexToUintn (&Var[7]);  //Skip "Capsule" word from CapsuleXXXX string
    return Result;
}

/**
  This function returns text representation of device path of the device for which 
  capsule update was intended

  @param[in] Payload        A pointer to capsule payload
  
  @return A pointer to the text representation of device path
**/
CHAR16 *GetDpText (
    EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER *Payload
    )
{
    EFI_HANDLE Handle;
    EFI_STATUS Status;
    EFI_DEVICE_PATH_PROTOCOL *Dp;
    EFI_DEVICE_PATH_TO_TEXT_PROTOCOL *Dpt;
    UINTN Idx = 0;
    UINT64 HwInstance;
    
    HwInstance = (Payload->Version < 2) ? 0 : Payload->UpdateHardwareInstance;
    Handle = GetFmpHandle (&Idx, &Payload->UpdateImageTypeId, HwInstance);
    if (Handle == NULL)
        return NULL;
    
    Status = gBS->HandleProtocol (Handle, &gEfiDevicePathProtocolGuid, &Dp);
    if (EFI_ERROR (Status))
        return NULL;
    
    Status = gBS->LocateProtocol (&gEfiDevicePathToTextProtocolGuid, NULL, &Dpt);
    if (EFI_ERROR (Status))
        return NULL;
    
    return Dpt->ConvertDevicePathToText (Dp, FALSE, FALSE);
}

/**
  This function checks if capsule on media device is present

  @retval EFI_SUCCESS - capsule is present
  @retval EFI_NOT_FOUND - capsule is not present
**/
EFI_STATUS CheckForMediaCapsule (
    VOID
    )
{
    EFI_STATUS Status;
    UINT64 OsInd;
    UINTN Size = sizeof (UINT64);
    UINT32 Attr;
    
    Status = gRT->GetVariable (
            EFI_OS_INDICATIONS_VARIABLE_NAME,
            &gEfiGlobalVariableGuid,
            &Attr,
            &Size,
            (VOID *)&OsInd );
    if (EFI_ERROR(Status) || !(OsInd & EFI_OS_INDICATIONS_FILE_CAPSULE_DELIVERY_SUPPORTED))
        return EFI_NOT_FOUND;
    
    OsInd &= ~EFI_OS_INDICATIONS_FILE_CAPSULE_DELIVERY_SUPPORTED;   //clear bit
    Status = gRT->SetVariable (
            EFI_OS_INDICATIONS_VARIABLE_NAME,
            &gEfiGlobalVariableGuid,
            Attr,
            Size,
            (VOID *)&OsInd );
    return Status;
}

typedef struct {
    HARDDRIVE_DEVICE_PATH pdp;
    CHAR16 fname[256];
    UINT32 fsize;
} AMI_CAPSULE_FILENAME;

/**
 * @brief Save partition node of filesystem device where capsule is located
 *
 * @param pdp Pointer where to save
 *
 * @return Status of operation
 */
EFI_STATUS FillHdpNode (HARDDRIVE_DEVICE_PATH *pdp)
{
    EFI_STATUS st;
    EFI_DEVICE_PATH_PROTOCOL *dp;
    
    st = gBS->HandleProtocol (CapsuleDevice, &gEfiDevicePathProtocolGuid, &dp);
    if (st)
        return st;
	
    while (!IsDevicePathEndType (dp)) {
    	if (MEDIA_DEVICE_PATH == DevicePathType (dp) &&
            MEDIA_HARDDRIVE_DP == DevicePathSubType (dp)) {
            CopyMem (pdp, dp, sizeof (HARDDRIVE_DEVICE_PATH));
            return EFI_SUCCESS;
    	}
        dp = NextDevicePathNode (dp);
    }
    return EFI_NOT_FOUND;
}

/**
 * @brief Save full file name of capsule file
 *
 * @param dst Pointer where to save
 *
 * @return Status of operation
 */
EFI_STATUS FillFileName (CHAR16 *dst)
{
	static CHAR16 CapsuleDir[] = L"EFI/UpdateCapsule/";
	UINTN maxlen;
	
	maxlen = StrLen (CapsuleDir) + StrLen (AmiFwImageFileName);
	if (maxlen > 255)
		return EFI_BUFFER_TOO_SMALL;
	dst[0] = 0;
	StrCat (dst, CapsuleDir);
	StrCat (dst, AmiFwImageFileName);
	return EFI_SUCCESS;
}

/**
 * @brief Set NVRAM variable with capsule location
 *
 * @param var Pointer to capsule location description
 */
VOID SetCmmVar (AMI_CAPSULE_FILENAME *var)
{
    #define CMM_FLASH_UPDATE_VAR_GUID \
        {0xa4ea2f68, 0x5778, 0x40aa, 0xb1, 0xd7, 0x60, 0x0e, 0x6e, 0x16, 0xb3, 0xcc}

    static CHAR16 CmmFlashUpdateVarName[] = L"FlashUpdateImageName";
    static EFI_GUID CmmFlashUpdateVarGuid = CMM_FLASH_UPDATE_VAR_GUID;
    
    EFI_STATUS st;
    
    st = gRT->SetVariable (CmmFlashUpdateVarName, &CmmFlashUpdateVarGuid,
        EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE,
        sizeof (*var), var);
    if (!st)
        gRT->ResetSystem (EfiResetWarm, EFI_SUCCESS, 0, NULL);
}

/**
 * @brief Set flag that main BIOS update capsule is present
 */
VOID PopulateAmiFwImage (VOID)
{
    EFI_STATUS st;
    EFI_HANDLE h = NULL;
    AMI_CAPSULE_FILENAME var;
    
    if (BDS_FW_UPDATE_CAPSULE_LOAD && AmiFwImageFile != NULL) {
        gBS->InstallProtocolInterface (&h, &gAmiFwCapsuleGuid, EFI_NATIVE_INTERFACE, AmiFwImageFile);
    } else if (!BDS_FW_UPDATE_CAPSULE_LOAD && AmiFwImageFileName != NULL) {
        var.fsize = (UINT32)AmiFwImageFileSize;
        st = FillHdpNode (&var.pdp);
        if (!st)
            st = FillFileName (&var.fname[0]);
        if (!st)
            SetCmmVar (&var);
    }
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
