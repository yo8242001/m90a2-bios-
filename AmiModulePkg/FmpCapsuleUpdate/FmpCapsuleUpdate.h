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
  This file contains data structures and functions definitions

**/

#ifndef __FMP_CAPSULE_UPDATE__H__
#define __FMP_CAPSULE_UPDATE__H__
#ifdef __cplusplus
extern "C" {
#endif

#include <Guid/FileInfo.h>
#include <Protocol/FirmwareManagement.h>
#include <Protocol/SimpleFileSystem.h>

/**
  Guid of "All drivers connected" event
**/
#define BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID \
    { 0xdbc9fd21, 0xfad8, 0x45b0, 0x9e, 0x78, 0x27, 0x15, 0x88, 0x67, 0xcc, 0x93 }

/**
  Guid of Capsule variable to report capsule update results
**/
#define EFI_CAPSULE_REPORT_GUID \
    { 0x39b68c46, 0xf7fb, 0x441b, 0xb6, 0xec, 0x16, 0xb0, 0xf6, 0x98, 0x21, 0xf3 }

/**
  Maximum number for capsule report variable "CapsuleXXXX"
**/
#define CAPSULE_MAX_VALUE 100

/**
  Structure to define capsule processing results format
**/
typedef struct {
    UINT32      VariableTotalSize;          //!< Results variable total size
    UINT32      Reserved;                   //!< Alignment field, must be 0
    EFI_GUID    CapsuleGuid;                //!< GUID of the capsule to whom publised result belongs
    EFI_TIME    CapsuleProcessed;           //!< Time capsule was processed
    EFI_STATUS  CapsuleStatus;              //!< Result of capsule processing
} EFI_CAPSULE_RESULT_VARIABLE_HEADER;

/**
  Structure to define capsule processing results format for firmware management capsules
**/
typedef struct {
    UINT16 Version;                 //!< Version of the image
    UINT8 PayloadIndex;             //!< Index of the payload within capsule
    UINT8 UpdateImageIndex;         //!< Index of the image within payload
    EFI_GUID UpdateImageTypeId;     //!< Image type GUID
    // CHAR16 CapsuleFileName[];
    // CHAR16 CapsuleTarget[];
} EFI_CAPSULE_RESULT_VARIABLE_FMP;

typedef
VOID 
( *AMI_FIRMWARE_MANAGEMENT_INIT_SCREEN )(
        CHAR16 *Title,
        CHAR16 *Message
        );

typedef
VOID 
( *AMI_FIRMWARE_MANAGEMENT_RESTORE_SCREEN )(
        VOID
        );

typedef
VOID 
( *AMI_FIRMWARE_MANAGEMENT_REPORT_ERROR )(
        CHAR16 *Title,
        CHAR16 *Error
        );

/**
  Structure to define AMI firmware management progress report protocol
**/
typedef struct {
    AMI_FIRMWARE_MANAGEMENT_INIT_SCREEN InitScreen;                 //!< Function that inits the output screen
    AMI_FIRMWARE_MANAGEMENT_RESTORE_SCREEN RestoreScreen;           //!< Function that restores screen to its previous state
    AMI_FIRMWARE_MANAGEMENT_REPORT_ERROR ReportError;               //!< Function that shows error messages during capsule processing
    EFI_FIRMWARE_MANAGEMENT_UPDATE_IMAGE_PROGRESS ShowProgress;     //!< Function that shows progress of firmware update
} AMI_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL;

VOID FmpCapsuleUpdateCallback(
    IN EFI_EVENT Event,
    IN VOID *Context
);

VOID FmpProcessCapsule(
    IN EFI_CAPSULE_HEADER *Capsule,
    IN CHAR16 *FileName
);

BOOLEAN IsImageConsistant(
    IN EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER *Image,
    IN UINT64 ImageEnd
);

VOID FmpProcessDriver(
    IN VOID *Buffer,
    IN UINTN Size
);

EFI_STATUS FmpProcessPayload(
    IN VOID *Buffer,
    IN UINTN Size
);

VOID ProcessCapsuleOnDisk (
        VOID
        );

VOID ProcessCapsuleFile (
        IN EFI_FILE_PROTOCOL *Dir,
        IN EFI_FILE_INFO *FileInfo
        );

EFI_HANDLE GetCapsuleDevice (
        VOID
        );

EFI_HANDLE GetHddHandle(
        EFI_DEVICE_PATH_PROTOCOL *Dp
        );

EFI_HANDLE GetNonHddHandle(
        EFI_DEVICE_PATH_PROTOCOL *Dp
        );

VOID ProcessCapsuleInMemory (
        VOID
        );

EFI_STATUS SetFmpImage (
        IN EFI_HANDLE FmpHandle,
        IN EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER *Payload
        );

VOID ReportResults (
        EFI_CAPSULE_HEADER *Capsule,
        VOID *PayloadBuffer,
        UINT16 PayloadIndex,
        EFI_STATUS Status,
        CHAR16 *FileName
        );

VOID PopulateVariables (
        VOID
        );

VOID AmiNullInitScreen (
        CHAR16 *Title,
        CHAR16 *Message
        );

VOID AmiNullRestoreScreen (
        VOID
        );

VOID AmiNullReportError (
        CHAR16 *Title,
        CHAR16 *Error
        );

EFI_STATUS AmiNullShowProgress (
        UINTN Completion
        );

VOID AmiPostMgrInitScreen (
        CHAR16 *Title,
        CHAR16 *Message
        );

VOID AmiPostMgrRestoreScreen (
        VOID
        );

VOID AmiPostMgrReportError (
        CHAR16 *Title,
        CHAR16 *Error
        );

EFI_STATUS AmiPostMgrShowProgress (
        UINTN Completion
        );

UINT16 GetCapsuleReportLastVariable (
        VOID
        );

CHAR16 *GetDpText (
        EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER *Payload
        );

EFI_HANDLE GetFmpHandle (
        IN OUT UINTN *Idx,
        IN EFI_GUID *ImageTypeId,
        IN UINT64 HwInstance
        );

EFI_STATUS CheckForMediaCapsule (
        VOID
        );

BOOLEAN CompareHwInstance (
        IN UINT64 PayloadInstance,
        IN UINT64 FmpInstance,
        IN UINT32 DescVer
        );

VOID PopulateAmiFwImage (VOID);

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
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
