//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#ifndef  __CERTIFICATE_STORAGE___H__
#define  __CERTIFICATE_STORAGE___H__

#include <Token.h>
#include <Library/DebugLib.h>
#include <Library/PcdLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Protocol/SmmCommunication.h>
#include <Protocol/LenovoCertificateStorageProtocol.h>


#define LENOVO_CERTIFICATE_STORAGE_SMM_COMMUNICATE_GUID \
    {0x1b932bca, 0xb4f5, 0x4f1c, {0x91, 0x1a, 0xc4, 0x1c, 0xf4, 0xe6, 0x37, 0x31}} //EIP593260[USI][Lenovo-AIO][M90a-2] "CertStrg.efi -e" test fail**

#define LENOVO_CERTIFICATE_STORAGE_WMI_ACPI_MEM_ADDRESS_NVRAM_GUID \
    {0x59b254d2, 0xc76f, 0x4a9c, {0xbe, 0x72, 0x48, 0x25, 0xdc, 0x5d, 0x8e, 0x71}}

#define LENOVO_CERTIFICATE_STORAGE_SECURE_KEY_NVRAM_GUID \
    {0x0aa0713d, 0x6c83, 0x4338, {0xab, 0x51, 0x21, 0xbb, 0xbc, 0x56, 0x49, 0x32}}

#define WRITE_PROTECTED_CERT        BIT0
#define READ_PROTECTED_CERT         BIT1
#define CERT_STORAGE_PROTOCOL_SMI_SIGNATURE  (UINT64)SIGNATURE_64('C', 'S', 'S', 'M', 'I', 'U', 'E', 'F')
#define CERT_STORAGE_WMI_SMI_SIGNATURE       (UINT64)SIGNATURE_64('C', 'S', 'S', 'M', 'I', 'W', 'M', 'I')

EFI_GUID gLenovoCertificateStorageSmiHandlerGuid = LENOVO_CERTIFICATE_STORAGE_SMM_COMMUNICATE_GUID;
EFI_GUID gLenovoCertStorageWmiAcpiMemAddrNvramGuid = LENOVO_CERTIFICATE_STORAGE_WMI_ACPI_MEM_ADDRESS_NVRAM_GUID;
EFI_GUID gLenovoCertStorageSecureKeyNvramGuid = LENOVO_CERTIFICATE_STORAGE_SECURE_KEY_NVRAM_GUID;

typedef enum {
    SetCertificateDataOpcode,
    GetCertificateDataOpcode,
    EnumerateCertifcateDataOpcode,
    GetAvailableSlotCountOpcode,
} CERTIFICATE_STORAGE_OPERATION;

typedef struct {
    UINT64     Signature;
    UINT8      Opcode;
    UINTN      Result;
    UINT8      Data[1];
} CERT_STORAGE_OPERATION_HEADER;

typedef struct {
    EFI_GUID   Guid;
    UINT32     Type;
    UINT8      Auth[SETUP_PASSWORD_LENGTH];
    UINT32     AuthSize;
    UINT32     CertificateSize;
    UINT8      Data[1];
} GET_SET_CERTIFICATE_DATA;

typedef struct {
   UINT32       AvailableCertSlotCount;
   UINT32       CertificateDataSetSize;
   UINT8        CertificateDataSets[1];
} GET_CERTIFICATE_DATA_SET;

#pragma pack (push,1)
// Note: If below structure is modified, certificate storage operation
// region defined(CSOR) in ASL file should be modified accordingly.
typedef struct {
    UINT8           Opcode;
    UINT8           Err;
    UINT64          Signature; 
    UINT32          Aslt;
    UINT8           Guid[16];
    UINT32          Type;
    UINT8           Pwty;
    UINT8           Wenc;
    UINT8           Wkbd;
    UINT8           Apwd[129]; // Allocate max authentication password size.
    UINT32          Csze;
    UINT8           Cert[MAX_CERTIFICATE_SIZE];
} CERT_STORAGE_WMI_OPERATION_REGION;

#pragma pack(pop)
#endif    // __CERTIFICATE_STORAGE___H__
