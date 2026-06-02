//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#ifndef __CERTIFICATE_STORAGE_SMM__H__
#define __CERTIFICATE_STORAGE_SMM__H__

#include <Token.h>
#include <PiSmm.h>
#include <AMIVfr.h>
#include "CertificateStorageCommon.h"
#include <Library/SmmServicesTableLib.h>
#include <Library/AmiBufferValidationLib.h>
#include <Library/BaseCryptLib.h>
#include <Library/AmiFlashLib.h>
#include <Library/RngLib.h>
#include <Protocol/SmmSwDispatch2.h>
#include <Protocol/SmmExitBootServices.h>
#include <Protocol/SmmVariable.h>
#include <openssl/sha.h>
#include <openssl/evp.h>
// Lenovo defined protocols.
#include <Protocol/LEMPostFlagProtocol.h>
#include <Protocol/LEMPasswordStoreProtocol.h>
#include <Protocol/PasswordEncodeProtocol.h>

// Represent an empty slot
#define CERT_SLOT_EMPTY             0xFFFFFFFF

//Represent a valid slot. 
#define CERT_SLOT_VALID             0xFFFFFFFE

// Represent a transition state, will be changed into CERT_SLOT_INVALID 
#define CERT_SLOT_IN_TRANSITION     0xFFFFFFFC

// Represent a invalid state, the slot with this  state will be erased at POST. 
#define CERT_SLOT_INVALID           0x0

#define CERT_SLOT_SIZE                           (UINT32)SIZE_4KB

#define RESERVED_CERT_STORAGE_FV_HEADER_SIZE     (UINT32)SIZE_4KB

#define SECURE_KEY_SIZE                          (UINT8)8

#define MAX_SUCCESSFUL_WRITE_OPERATION_COUNT     1

#define INT_SIZE                                  sizeof(INTN)

#define AMI_FLASH_PROPERTY_NON_MEMORY_MAPPED_ON_WRITE_DISABLE    BIT1

#define AES_128_CBC_KEY_SIZE 16

// This flag is used to record that this operation is an erase operation.
#define CS_OP_ERASE_OPERATION_FLAG 0x00000001

// This flag is used to record completely consistent certificate operations
#define CS_OP_OVERW_IDENTICAL_CERT_FLAG 0x00000010

#pragma pack(push,1)

typedef struct {
    UINT32       State;
    EFI_GUID     CertificateGuid;
    UINT32       Type;
    UINT32       DataSize;
    UINT8        Iv[16];
    UINT8        Reserved[120];
    UINT8        HeaderClone[160];
    UINT8        CertificationData[MAX_CERTIFICATE_SIZE];
    UINT8        Hash[SHA256_DIGEST_SIZE];
} CERTIFICATE_STORAGE_SLOT;

#pragma pack(pop)

typedef struct {
    UINT8                   CertSlotCount;
    UINT32                  CertStorageFlashAddress;
    UINT32                  ReservedFvHeaderSize;
    UINT8                   WriteOperationCount;
    UINT8                   SlotsUsedForOverwriteCount;
    BOOLEAN                 FlashDeviceNonMemoryMappedonWriteDis;
    BOOLEAN                 FlashDeviceNonMemoryMappedonWriteEn;
    BOOLEAN                 AtRuntime;
    UINT8                   AesCbcEncKey[32];
    BOOLEAN                 SetCertWmiFirstCall;
    EFI_STATUS              SetCertLastStatus;
    UINT32                  OperationFlag;
} CERTIFICATE_STORAGE_SMM_INTERFACE;

typedef enum {
    CsWmiOperationSuccess,
    CsWmiInvalidParameter,
    CsInvalidCertType,
    CsInvalidPwdFormat,
    CsPasswordTooLong,
    CsWmiPwdRetryCountExceeded,
    CsWmiPwdInvalid,
    CsWmiOperationAborted,
    CsWmiNoFreeSlot,
    CsWmiCertNotFound,
    CsWmiInternalError
}CERT_STORAGE_WMI_ERROR_CODES;

#endif    // __CERTIFICATE_STORAGE_SMM__H__
