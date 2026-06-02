//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file NvmeRstPwdIncludes.h
    Header file for the Ahci Bus Driver
**/

#ifndef _NvmeRstPwdIncludes_
#define _NvmeRstPwdIncludes_

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/UefiLib.h>
#include <Protocol/PciIo.h>
#include <Protocol/NvmExpressPassthru.h>

#define NVME_SECURITY_LOCK_MASK     0x004
#define SECURITY_SEND               0x81
#define SECURITY_RECEIVE            0x82

#ifndef     NVME_COMMAND_TIMEOUT
#define     NVME_COMMAND_TIMEOUT            0x01
#endif

#define NVME_MEMORY_PAGE_SIZE     0x1000

#define RST_PWD_SIGNATURE  SIGNATURE_32 ('$','R','S','T')

#define NVME_RST_PASSWORD_PROTOCOL_GUID \
        {0x8f91b30f, 0x622f, 0x4b96,{ 0x82, 0xe6, 0xbb, 0xc0, 0xce, 0xd3, 0x68, 0xa0}}

#define PEI_TO_TCG_SEC_SMM_DATA_GUID \
        {0x04cfa531, 0x651e, 0x4db9, {0xa9, 0xf8, 0x2d, 0x88, 0x28, 0x4b, 0xa1, 0xe5}}

#define PEI_TO_HDD_SEC_SMM_DATA_GUID \
        {0xc263929b, 0x69cd, 0x411a, {0x93, 0x4f, 0x7d, 0x20, 0x53, 0x84, 0xfe, 0xf6}}

#define HDD_SEC_LOCK_BOX_DATA_GUID \
        {0x8dd26f6a, 0x401a, 0x4d2a, {0xa3, 0x75, 0x22, 0x8c, 0xd, 0x65, 0xc8, 0x48}}

#define TCG_SEC_LOCK_BOX_DATA_GUID \
        {0xd1331b9b, 0xfd4d, 0x4c6b, {0xa5, 0x1b, 0x11, 0x9b, 0xba, 0xd3, 0xd6, 0xc1}}

#pragma pack(1)
typedef struct {
    UINT8    Reserved;
    UINT8    SecRecvBufferSize;  // Nvme Security Receive Data Size
    UINT16   SecEraseTime;       // Security erase Time MSB value
    UINT16   EnhancedSecEraseT;  // Enhanced Security erase Time MSB value
    UINT16   MasterPwdIdentifier;
    UINT16   NvmeSecStatus;
    UINT16   Reserved1[3];
} NVME_RST_SECURITY_RECEIVE_BUFFER;

typedef
struct {
    UINT32                           Signature;
    EFI_PCI_IO_PROTOCOL              *PciIO;
    VOID                             *EfiStorageSecInterface;
    VOID                             *EfiNvmExpressPassThru;    
    UINT16                            OACS;
    VOID                             *SecurityInterface;               // Pointer to AMI_HDD_SECURITY_INTERFACE structure
    NVME_RST_SECURITY_RECEIVE_BUFFER  SecReceiveBuffer;
    EFI_UNICODE_STRING_TABLE          *UDeviceName;
    UINT32                            RstNamespaceId;
    BOOLEAN                           RstControlled;
    EFI_HANDLE                        RstControllerHandle;
    EFI_HANDLE                        ControllerHandle;
    VOID                              *OpalConfig;                         // Pointer to OPAL_DEVICE
    UINT16                            HBAPortNumber;
    UINT16                            PortMultiplierPortNumber;
    EFI_HANDLE                        RstDeviceHandle;
//Lenovo_eModule_Files_Override Start
    VOID                              *IdentifyData;        //NVME_ADMIN_CONTROLLER_DATA *
//Lenovo_eModule_Files_Override End
}NVME_RST_INTERFACE;

typedef struct{
    UINT8            Bus;
    UINT8            Device;
    UINT8            Function;
    UINT16           Port;
    UINT16           PortMultiplierPort;
    UINT64           MmioBase;
    UINT32           Signature;
} REMAPPED_NVME_DATA;

typedef struct {
    UINT8            Bus;
    UINT8            Device;
    UINT8            Function;
    UINT16           Port;
    UINT16           PortMultiplierPort;
    BOOLEAN          IsTcgPwd;
} NVME_LOCK_BOX_DATA;
#pragma pack()

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif

#endif
