//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file
  This file contains Reflash driver ESRT table related code

**/

#include <AmiHobs.h>
#include <Capsule.h>
#include <Ppi/FwVersion.h>
#include <Protocol/AmiReflashProtocol.h>
#include <Protocol/FirmwareVolume2.h>
#include <Protocol/EsrtManagement.h>
#include <Library/HobLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Guid/SystemResourceTable.h>
#include <Library/DebugLib.h>
#include "ReFlash.h"
//Lenovo_eModule_Files_Override Start
#include <GenericVar.h>
#include <Library/OEMEMLib.h>
#include <Library/LnvCapsuleUpdateLib.h>
#include <AmiModulePkg/Ofbd/Ofbd.h>
//Lenovo_eModule_Files_Override End

#define FID_FFS_FILE_NAME_GUID \
    { 0x3fd1d3a2, 0x99f7, 0x420b, { 0xbc, 0x69, 0x8b, 0xb1, 0xd4, 0x92, 0xa3, 0x32 }}

#define FID_FFS_FILE_SECTION_GUID \
    { 0x2EBE0275, 0x6458, 0x4AF9, { 0x91, 0xED, 0xD3, 0xF4, 0xED, 0xB1, 0x00, 0xAA }}

EFI_GUID SystemFirmwareUpdateClass = W8_FW_UPDATE_IMAGE_CAPSULE_GUID;
static W8_IMAGE_CAPSULE *Image;
extern EFI_GUID gAmiGlobalVariableGuid;


EFI_STATUS EFIAPI GetDisplayImage(
    IN EFI_REFLASH_PROTOCOL *This,
    OUT UINTN               *CoordinateX,
    OUT UINTN               *CoordinateY,
    OUT VOID                **ImageAddress
);

EFI_STATUS EFIAPI FwUpdate(
        IN EFI_REFLASH_PROTOCOL *This
);

EFI_REFLASH_PROTOCOL AmiReflashProtocol = {
    FwUpdate,
    GetDisplayImage
};

UINT32 GetFirmwareVersion(
    VOID *Image OPTIONAL
);

/**
  This function returns current FID descriptor
  
  @param Fid     Pointer where to store FID descriptor

  @retval EFI_SUCCESS Layout returned successfully
  @retval other       error occured during execution

**/
EFI_STATUS GetFidFromFv(
    OUT VOID *Fid
)
{
    static EFI_GUID FidFileName = FID_FFS_FILE_NAME_GUID;
    EFI_STATUS Status;
    EFI_HANDLE *FvHandle;
    UINTN FvCount;
    UINTN i;
    UINTN BufferSize;
    VOID *Buffer;

    Status = gBS->LocateHandleBuffer(ByProtocol, &gEfiFirmwareVolume2ProtocolGuid, NULL, &FvCount, &FvHandle);
    if (EFI_ERROR(Status)) 
        return Status;

    for(i = 0; i < FvCount; i++) {
        EFI_FIRMWARE_VOLUME_PROTOCOL *Fv;
        UINT32 AuthStatus;
        
        Status = gBS->HandleProtocol(FvHandle[i], &gEfiFirmwareVolume2ProtocolGuid, (VOID **)&Fv);
        if (EFI_ERROR(Status)) 
            continue;
            
        Buffer = 0;
        BufferSize = 0;
        Status = Fv->ReadSection(Fv, &FidFileName, EFI_SECTION_FREEFORM_SUBTYPE_GUID, 0, &Buffer, &BufferSize, &AuthStatus);
        if (!EFI_ERROR(Status)) { 
            DEBUG((DEBUG_INFO, "extracted section with guid %g\n", (EFI_GUID *)Buffer));
            Buffer = (UINT8 *)Buffer + sizeof(EFI_GUID);
            CopyMem(Fid, Buffer, sizeof(FW_VERSION));
            Buffer = (UINT8 *)Buffer - sizeof(EFI_GUID);
            gBS->FreePool(Buffer);
            return EFI_SUCCESS;
        }
    }
    gBS->FreePool(FvHandle);
    return EFI_NOT_FOUND;
}

/**
  This function returns FID descriptor stored in provided buffer
  
  @param Fid     Pointer where to store FID descriptor
  @param Buffer  Pointer to the buffer to be searched

  @retval EFI_SUCCESS       Layout returned successfully
  @retval EFI_NOT_FOUND     There is no FID descriptor in buffer

**/
EFI_STATUS GetFidFromBuffer(
    IN VOID *Buffer,
    OUT VOID *Fid
)
{
    static EFI_GUID FidSectionGuid = FID_FFS_FILE_SECTION_GUID;
    UINT32 Signature;
    UINT32 *SearchPointer;

    SearchPointer = (UINT32 *)((UINT8 *)Buffer - sizeof(EFI_GUID) + FLASH_SIZE);
    Signature = FidSectionGuid.Data1;

    do {
        if(*SearchPointer == Signature) {
            if(CompareGuid(&FidSectionGuid, (EFI_GUID *)SearchPointer)) {
                SearchPointer = (UINT32 *)((UINT8 *)SearchPointer + sizeof(EFI_GUID));
                CopyMem(Fid, SearchPointer, sizeof(FW_VERSION));
                return EFI_SUCCESS;
            }
        }
    } while(SearchPointer-- >= (UINT32 *)Buffer);

    return EFI_NOT_FOUND;
}

/**
  This function returns firmware version from FID descriptor
  
  @param Image   Pointer to the recovery image (or NULL if current
                 image to be used)

  @return Firmware version

**/
UINT32 GetVersionFromFid(
    VOID *FvImage OPTIONAL
)
{
    FW_VERSION Fid;
    EFI_STATUS Status;
    CHAR16 cs[5];

    if(Image == NULL)
        Status = GetFidFromFv(&Fid);
    else
        Status = GetFidFromBuffer(FvImage, &Fid);

    if(EFI_ERROR(Status))
        return 0;

    cs[0] = Fid.ProjectMajorVersion[0];
    cs[1] = Fid.ProjectMajorVersion[1];
    cs[2] = Fid.ProjectMinorVersion[0];
    cs[3] = Fid.ProjectMinorVersion[1];
    cs[4] = 0;
//EIP638464 [USI][Lenovo-AIO][M90a2] After SIT stage, WFU ESRT data has error. >>*     
    //return (UINT32)StrDecimalToUintn(cs);
    return (UINT32)(StrDecimalToUintn(cs) | 0x00010000);
//EIP638464 [USI][Lenovo-AIO][M90a2] After SIT stage, WFU ESRT data has error. <<*     
}

UINT32 GetErrorCode(
    IN UINT32 VerificationStatus
)
{
    switch(VerificationStatus) {
        case 1:
            return LAST_ATTEMPT_STATUS_ERROR_INVALID_FORMAT;
        case 2:
            return LAST_ATTEMPT_STATUS_ERROR_AUTH_ERROR;
        case 3:
            return LAST_ATTEMPT_STATUS_ERROR_AUTH_ERROR;
        case 4:
            return LAST_ATTEMPT_STATUS_ERROR_INCORRECT_VERSION;
        case 5:
            return LAST_ATTEMPT_STATUS_ERROR_PWR_EVT_AC;
        case 6:
            return LAST_ATTEMPT_STATUS_ERROR_PWR_EVT_BATT;
        default:
            break;
    }
    return LAST_ATTEMPT_STATUS_ERROR_UNSUCCESSFUL;
}
//Lenovo_eModule_Files_Override Start
//WFU_20150619_2 +
//static
BOOLEAN CheckWFUPAPErrorFlag()
{
#if SUPPORT_ESRT
    EFI_STATUS   	Status = EFI_SUCCESS;
    UINTN        	VariableSize = 0;
    UINT8        	WFUPAPErrorFlag =0;
//    SETUP_DATA   SetupData;
//    EFI_GUID     gSetupGuid  = SETUP_GUID;
    extern EFI_GUID gAmiGlobalVariableGuid;
                                              
            VariableSize = sizeof(UINT8);
            Status = pRS->GetVariable(
                                L"WFUPAPError",
                                &gAmiGlobalVariableGuid,
                                NULL,
                                &VariableSize,
                                &WFUPAPErrorFlag
                                );  
	if ((!EFI_ERROR(Status)) && (WFUPAPErrorFlag == 1)) return TRUE;
#endif
	return FALSE;
}
//WFU_20150619_2 -
    
BOOLEAN
IsLiunxUpdate(
)
{
    VOID *HobStart;
    EFI_HOB_UEFI_CAPSULE *Hob;
    EFI_CAPSULE_HEADER *Capsule = NULL;
    static EFI_GUID ImageCapsuleGuid = OEM_ESRT_FIRMWARE_GUID;
    static EFI_GUID ImageCapsuleGuidBG = APTIO_FW_CAPSULE_GUID;  //EIP521149 +
    //EFI_STATUS Status;
    BOOLEAN ImageHobFound = FALSE;
    
    HobStart = GetHobList ();
    if (HobStart == NULL)
        return FALSE;

//EIP521149_ Fix capsule update >>+
    {
	
    EFI_STATUS              Status = EFI_UNSUPPORTED;
    UINT32                  Command = 0;
    UINTN                   VariableSize = sizeof(UINT32);  
        
    Status = pRS->GetVariable ( L"AfudosCommandFlag",
                                &gLenovoGlobalVariableGuid,
                                NULL,
                                &VariableSize,
                                &Command);
   //Status = EFI_NOT_FOUND ->LVFS
   //Status = EFI_SUCCESS   ->AFU update
    
    if((Command & OFBD_TC_CFG_CAPSULE)) //Check Capsule update BIT23
        return FALSE;
    }
//EIP521149 Fix capsule update <<+
    
    do {
        Hob = (EFI_HOB_UEFI_CAPSULE *) GetNextHob (EFI_HOB_TYPE_UEFI_CAPSULE, HobStart);
        if(Hob != NULL) { 
            Capsule = (EFI_CAPSULE_HEADER *)(VOID *)(UINTN)Hob->BaseAddress;
            
            LEM_DEBUG (( DEBUG_VERBOSE , "[IH] Capsule->CapsuleGuid = %g \n",Capsule->CapsuleGuid));
            if( CompareGuid(&(Capsule->CapsuleGuid), &ImageCapsuleGuid) ||
                CompareGuid(&(Capsule->CapsuleGuid), &ImageCapsuleGuidBG) ||  //EIP521149 +
                    LnvDevListFound(&Capsule->CapsuleGuid) )
            {
                ImageHobFound = TRUE ;
                break;
            }
            Hob = GET_NEXT_HOB (Hob);
        }
        HobStart = Hob;
    } while(HobStart != NULL);
    
    if(!ImageHobFound)   //no image hob - we're not on OS FW update path
        return FALSE;
    
    return TRUE;
}
//Lenovo_eModule_Files_Override End

EFI_STATUS InstallEsrtTable(
    VOID
)
{
    EFI_STATUS Status;
    UINTN Size = sizeof(AMI_FW_UPDATE_STATUS);
    EFI_SYSTEM_RESOURCE_ENTRY Entry;
    EFI_SYSTEM_RESOURCE_ENTRY Cached;
    ESRT_MANAGEMENT_PROTOCOL *EsrtMp;
    AMI_FW_UPDATE_STATUS FwStatus;
    static EFI_GUID InvalidGuid = INVALID_GUID;
    
    if(!PcdGetBool(AmiPcdInstallEsrtTable))
        return EFI_UNSUPPORTED;
    
    if (CompareGuid (&InvalidGuid, &SystemFirmwareUpdateClass))
        return EFI_UNSUPPORTED;
    
    Status = gBS->LocateProtocol (&gEsrtManagementProtocolGuid, NULL, (VOID **)&EsrtMp);
    if (EFI_ERROR (Status))
        return Status;

    Entry.FwClass = SystemFirmwareUpdateClass;
    Entry.FwType = ESRT_FW_TYPE_SYSTEMFIRMWARE;
    Entry.FwVersion = GetFirmwareVersion(NULL);
    Entry.LowestSupportedFwVersion = Entry.FwVersion;     //no rollback allowed
    Entry.CapsuleFlags = CAPSULE_FLAGS_PERSIST_ACROSS_RESET | CAPSULE_FLAGS_INITIATE_RESET;

    Status = gRT->GetVariable(FW_VERSION_VARIABLE, &gAmiGlobalVariableGuid, NULL, &Size, &FwStatus);
    if(!EFI_ERROR(Status)) {
        Entry.LastAttemptVersion = FwStatus.Version;
        Entry.LastAttemptStatus = GetErrorCode(FwStatus.Status);
    } else {
        Entry.LastAttemptVersion = Entry.FwVersion;
        Entry.LastAttemptStatus = LAST_ATTEMPT_STATUS_SUCCESS;
    }
//Lenovo_eModule_Files_Override Start    
	if(CheckWFUPAPErrorFlag()) Entry.LastAttemptStatus = LAST_ATTEMPT_STATUS_ERROR_AUTH_ERROR;//WFU_20150619_2
//Lenovo_eModule_Files_Override End

    Status = EsrtMp->GetEsrtEntry (&SystemFirmwareUpdateClass, &Cached);
    if (EFI_ERROR (Status)) {   //entry not found in cache
        Status = EsrtMp->RegisterEsrtEntry (&Entry);
    } else {
        if (CompareMem (&Cached, &Entry, sizeof (EFI_SYSTEM_RESOURCE_ENTRY)))
            Status = EsrtMp->UpdateEsrtEntry (&Entry);
    }
    return Status;
}

/**
  This function checks if we're on Windows 8 firmware update boot path
  
  @retval TRUE   We're on Windows 8 firmware update boot path
  @retval FALSE  We're not on Windows 8 firmware update boot path

**/
BOOLEAN IsWin8Update(EFI_STATUS Verification)
{
    VOID *HobStart;
    EFI_HOB_UEFI_CAPSULE *Hob;
    EFI_CAPSULE_HEADER *Capsule = NULL;
    static EFI_GUID ImageCapsuleGuid = W8_SCREEN_IMAGE_CAPSULE_GUID;
    static EFI_GUID guidBootFlow = BOOT_FLOW_VARIABLE_GUID;
    EFI_HANDLE Handle = NULL;
    EFI_STATUS Status;
    UINT32 BootFlow = BOOT_FLOW_CONDITION_OS_UPD_CAP;
    BOOLEAN ImageHobFound = FALSE;

//Lenovo_eModule_Files_Override Start
#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT
#if defined LNV_SCCM_BOOT_FLOW_CONDITION_OS_UPD_CAP && LNV_SCCM_BOOT_FLOW_CONDITION_OS_UPD_CAP == 0
    //afu /capsule:0 + restart
    //Bios flash update under (F1) setup
    if(IsAmiCapsuleOnDiskUpdate(NULL)) return FALSE;
#endif
#endif
//Lenovo_eModule_Files_Override End
    
    HobStart = GetHobList ();
    if (HobStart == NULL)
        return FALSE;

    do {
        Hob = (EFI_HOB_UEFI_CAPSULE *) GetNextHob (EFI_HOB_TYPE_UEFI_CAPSULE, HobStart);
        if(Hob != NULL) { 
            Capsule = (EFI_CAPSULE_HEADER *)(VOID *)(UINTN)Hob->BaseAddress;
            if(CompareGuid(&(Capsule->CapsuleGuid), &ImageCapsuleGuid)) {
                ImageHobFound = TRUE;
                break;
            }
            Hob = GET_NEXT_HOB (Hob);
        }
        HobStart = Hob;
    } while(HobStart != NULL);

//Lenovo_eModule_Files_Override Start
#if (LenovoModulePKG_SUPPORT == 1)
    if(!(IsLiunxUpdate() || ImageHobFound))
#else
//Lenovo_eModule_Files_Override End
    if(!ImageHobFound)   //no image hob - we're not on Windows FW update path
//Lenovo_eModule_Files_Override Start
#endif
//Lenovo_eModule_Files_Override End
        return FALSE;

    if (!EFI_ERROR (Verification)) {
    //save image capsule pointer
        Image = (W8_IMAGE_CAPSULE *)Capsule;
    //install reflash protocol
        Status = gBS->InstallMultipleProtocolInterfaces(
                                    &Handle,
                                    &gAmiReflashProtocolGuid, 
                                    &AmiReflashProtocol,
                                    NULL);
        if(!EFI_ERROR(Status))
            //set boot flow
            gRT->SetVariable(L"BootFlow", &guidBootFlow, EFI_VARIABLE_BOOTSERVICE_ACCESS, sizeof(BootFlow), &BootFlow);
    }

    return TRUE;
}

/**
  This function returns Windows 8 firmware update image attributes
  
  @param This           Pointer to the EFI_REFLASH_PROTOCOL instance
  @param CoordinateX    Pointer where to store image left corner horisontal coordinate
  @param CoordinateY    Pointer where to store image left corner vertical coordinate
  @param ImageAddress   Pointer where to store pointer to image data

  @retval EFI_SUCCESS   Image returned successfully
  @retval other         There is some error occured during execution

**/
EFI_STATUS EFIAPI GetDisplayImage(
    IN EFI_REFLASH_PROTOCOL *This,
    OUT UINTN               *CoordinateX,
    OUT UINTN               *CoordinateY,
    OUT VOID                **ImageAddress
)
{
    if(CoordinateX == NULL ||
       CoordinateY == NULL ||
       ImageAddress == NULL)
        return EFI_INVALID_PARAMETER;

    *CoordinateX = Image->ImageOffsetX;
    *CoordinateY = Image->ImageOffsetY;
    *ImageAddress = Image->Image;
    return EFI_SUCCESS;
}

/**
  This function performs Windows 8 firmware update
  
  @param This           Pointer to the EFI_REFLASH_PROTOCOL instance

  @retval EFI_SUCCESS   Firmware updated successfully
  @retval other         There is some error occured during execution

**/
EFI_STATUS EFIAPI FwUpdate(
        IN EFI_REFLASH_PROTOCOL *This
)
{
    EFI_STATUS Status;

    Status = Prologue(FALSE, TRUE);
    if(EFI_ERROR(Status))
        gRT->ResetSystem(EfiResetCold, Status, 0, NULL);

    Status = FlashControlFlow(&esrt_progress);
    if(EFI_ERROR(Status))
        gRT->ResetSystem(EfiResetCold, Status, 0, NULL);

    Status = Epilogue(TRUE);
    return Status;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
