//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file UpdateMemoryRecord.h

**/

#ifndef __UPDATE_MEMORY_RECORD_H__
#define __UPDATE_MEMORY_RECORD_H__

#include <UefiHii.h>
#include <Protocol/AmiSmbios.h>

// @todo remove and use the MdePkg\Include\Pi\PiHob.h
#if !defined(_PEI_HOB_H_) && !defined(__PI_HOB_H__)
#ifndef __HOB__H__
typedef struct _EFI_HOB_GENERIC_HEADER {
  UINT16  HobType;
  UINT16  HobLength;
  UINT32  Reserved;
} EFI_HOB_GENERIC_HEADER;

typedef struct _EFI_HOB_GUID_TYPE {
  EFI_HOB_GENERIC_HEADER  Header;
  EFI_GUID                Name;
  ///
  /// Guid specific data goes here
  ///
} EFI_HOB_GUID_TYPE;
#endif
#endif

#define SMBIOS_NOT_FOUND        0xFFFF
#define SMBIOS_UNKNOWN          0xFFFF
#define SMBIOS_NOT_PROVIDE      0xFFFE
#define MAX_HANDLES             0x10
#define SMBIOS_FOR_ALL          0xFF

typedef enum {
  DIMM_ENABLED,           ///< DIMM/rank Pair is enabled, presence TBD
  DIMM_DISABLED,          ///< DIMM/rank Pair is disabled, regardless of presence.
  DIMM_PRESENT,           ///< There is a DIMM present in the slot/rank pair and it will be used.
  DIMM_NOT_PRESENT,       ///< There is no DIMM present in the slot/rank pair.
  MAX_DIMM_STATUS         ///< Delimiter
} MrcDimmSts;

#define EFI_MEMORY_SUBCLASS_DRIVER_GUID \
  { 0x1767CEED, 0xDB82, 0x47cd, 0xBF, 0x2B, 0x68, 0x45, 0x8A, 0x8C, 0xCF, 0xFF }

// EdkCompatibilityPkg\Foundation\Library\Dxe\UefiEfiIfrSupportLib\UefiIfrLibrary.h
#define IFR_LIB_DEFAULT_STRING_SIZE 0x200
#define RFC_3066_ENTRY_SIZE         (42 + 1)

// Intel/ClientOneSiliconPkg/SystemAgent/LibraryPrivate/DxeSmbiosMemoryLib/SmbiosMemory.h
#define MAX_RANK_CAPACITY (4 * 1024 * 1024)

// Intel/ClientOneSiliconPkg/IpBlock/MemoryInit/Rkl/Library/PeiMemPolicyLib/MrcOemPlatform.c
#define SPD_PAGE_ADDRESS_0           (0x6C)
#define SPD_PAGE_ADDRESS_1           (0x6E)

// Intel/ClientOneSiliconPkg/IpBlock/MemoryInit/Rkl/Include/MrcInterface.h
#ifndef _MrcInterface_h_
#define MAX_CONTROLLERS          (1)       ///< The maximum number of memory controllers per CPU socket.
#define MAX_CHANNEL              (2)       ///< The maximum number of channels per memory controller.
#define MAX_DIMMS_IN_CHANNEL     (2)       ///< The maximum number of DIMMs per channel.
///
/// Define the frequencies that may be possible in the memory controller.
/// Note that not all these values may be supported.
///
#define fNoInit     (0)
#define f533        (533)
#define f800        (800)
#define f1000       (1000)
#define f1067       (1067)
#define f1100       (1100)
#define f1200       (1200)
#define f1300       (1300)
#define f1333       (1333)
#define f1400       (1400)
#define f1467       (1467)
#define f1500       (1500)
#define f1600       (1600)
#define f1700       (1700)
#define f1733       (1733)
#define f1800       (1800)
#define f1867       (1867)
#define f1900       (1900)
#define f2000       (2000)
#define f2100       (2100)
#define f2133       (2133)
#define f2200       (2200)
#define f2267       (2267)
#define f2300       (2300)
#define f2400       (2400)
#define f2500       (2500)
#define f2533       (2533)
#define f2600       (2600)
#define f2667       (2667)
#define f2700       (2700)
#define f2800       (2800)
#define f2900       (2900)
#define f2933       (2933)
#define f3000       (3000)
#define f3067       (3067)
#define f3100       (3100)
#define f3200       (3200)
#define f3300       (3300)
#define f3333       (3333)
#define f3400       (3400)
#define f3467       (3467)
#define f3500       (3500)
#define f3600       (3600)
#define f3700       (3700)
#define f3733       (3733)
#define f3800       (3800)
#define f3867       (3867)
#define f3900       (3900)
#define f4000       (4000)
#define f4100       (4100)
#define f4133       (4133)
#define f4200       (4200)
#define f4267       (4267)
#define f4300       (4300)
#define f4400       (4400)
#define f4500       (4500)
#define f4533       (4533)
#define f4600       (4600)
#define f4667       (4667)
#define f4700       (4700)
#define f4800       (4800)
#define f4900       (4900)
#define f4933       (4933)
#define f5000       (5000)
#define f5067       (5067)
#define f5100       (5100)
#define f5200       (5200)
#define f5300       (5300)
#define f5333       (5333)
#define f5400       (5400)
#define f5467       (5467)
#define f5500       (5500)
#define f5600       (5600)
#define f5700       (5700)
#define f5733       (5733)
#define f5800       (5800)
#define f5867       (5867)
#define f5900       (5900)
#define f6000       (6000)
#define f6100       (6100)
#define f6133       (6133)
#define f6200       (6200)
#define f6267       (6267)
#define f6300       (6300)
#define f6400       (6400)
#define f6500       (6500)
#define f6533       (6533)
#define f6600       (6600)
#define f6667       (6667)
#define f6700       (6700)
#define f6800       (6800)
#define f6900       (6900)
#define f6933       (6933)
#define f7000       (7000)
#define f7067       (7067)
#define f7100       (7100)
#define f7200       (7200)
#define f7300       (7300)
#define f7333       (7333)
#define f7400       (7400)
#define f7467       (7467)
#define f7500       (7500)
#define f7600       (7600)
#define f7700       (7700)
#define f7733       (7733)
#define f7800       (7800)
#define f7867       (7867)
#define f7900       (7900)
#define f8000       (8000)
#define f8100       (8100)
#define f8133       (8133)
#define f8200       (8200)
#define f8267       (8267)
#define fInvalid    (0x7FFFFFFF)
#endif

typedef struct {
  UINT8   tCKmin;
  UINT8   VDD;
} NB_TYPE17_EXTRA_DATA;

typedef struct {
  NB_TYPE17_EXTRA_DATA NbSpdData[MAX_CONTROLLERS * MAX_CHANNEL * MAX_DIMMS_IN_CHANNEL];
} NB_SMBIOS_TYPE_17_CUSTOMIZATION_DATA;

UINT16
SMBIOS_FindStructureHandle(
    IN UINT8	Type,
    IN UINT8	Index
);

UINTN
SMBIOS_DeleteStructureByType(
    UINT8	Type,
    UINT8	Index
);

UINT16
SMBIOS_GetStructureTotalSize(
    IN UINT8	*BufferStart
);

VOID
SMBIOS_FixHandleLink(
    IN VOID    *SmbiosBuffer
);

#endif

