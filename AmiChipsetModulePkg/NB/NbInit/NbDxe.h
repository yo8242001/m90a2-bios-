//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file NbDxe.h
    North Bridge Dxe header file.

**/
#ifndef __AMI_NB_DXE_H__
#define __AMI_NB_DXE_H__

#include <Token.h>
#include <AmiDxeLib.h>
#include <Acpi20.h>
#include <Nb.h>
#include <NbCspLib.h>
#include <AmiCspVariables.h>
#include <IndustryStandard/Pci.h>
#include <Protocol/AcpiTable.h>
#include <Protocol/NBPlatformData.h>
#include <Protocol/ConsoleControl.h>
#include <Protocol/PciEnumerationComplete.h>
#include <Protocol/AmiCsmOpromPolicy.h>
#include <Protocol/LegacyBiosExt.h>
#include <Protocol/VariableLock.h>
#include <Protocol/LegacyBiosPlatform.h>
#include <Protocol/EdidActive.h>

#include <Protocol/SaPolicy.h>
#if defined AMIUSB_SUPPORT && AMIUSB_SUPPORT == 1
#include <Protocol/AmiUsbHcMemRecordProtocol.h>
#endif

#include <Library/DebugLib.h>
#include <Library/CpuCspLib.h>
#include <Library/PcdLib.h>
#include <Library/PchInfoLib.h>
#include <Library/AslUpdateLib.h>
#include <Library/IoLib.h>
#include <Library/PciSegmentLib.h>
#include <Library/SaPlatformLib.h>
#include <Library/UefiLib.h>

#include <Guid/NbChipsetGuid.h>
#include <Guid/HobList.h>

#include <SetupVariable.h>
#include <Setup/SaSetup.h>

#include <CpuRegs.h>
#include <Register/SaRegsHostBridge.h>
#include <Register/SaPcieDmiRegs.h>
#include <Register/UsbRegs.h>
#include <Register/CpuPcieRegs.h>
#include <PlatformBoardId.h>
#include <AcpiOemElinks.h>
#include <AmiSaRegsHostBridge.h>
#include <AmiIgdRegs.h>
#include <DmaRemappingTable.h>

#if defined(ENABLE_CLEAR_IGFX_FRAME_BUFFER) && (ENABLE_CLEAR_IGFX_FRAME_BUFFER == 1)
#include <AmiPcieRegs.h>
#endif

#if NB_ERROR_LOG_SUPPORT
#include <Pci.h>
#include <PciE.h>
#include <Library/SbCspLib.h>
#include <AmiModulePkg/RtErrorLogging/RtErrorLoggingLib.h>
#endif

#ifndef SMM_SUPPORT
  #define SMM_SUPPORT 0
#endif // SMM_SUPPORT

#ifdef __SA_SETUP_H__
  //
  // For Extended Tould adjustment items.
  //
  #define MAX_TOLUD_0_5G       20
  #define MAX_TOLUD_0_75G      21
#endif // __SA_SETUP_H__

#if defined(ENABLE_CLEAR_IGFX_FRAME_BUFFER) && (ENABLE_CLEAR_IGFX_FRAME_BUFFER == 1)
  #define MIN_EDID_BUFFER_SIZE           128
  #define HORIZONTAL_ACTIVE_OFFSET_3A    0x3A
  #define HORIZONTAL_ACTIVE_OFFSET_38    0x38
  #define HORIZONTAL_ACTIVE_OFFSET_3D    0x3D
  #define HORIZONTAL_ACTIVE_OFFSET_3B    0x3B
  #define RGB_32_BIT                     4
#ifndef R_SA_IGD_CMD
  #define R_SA_IGD_CMD 0x04
#endif
#endif

#ifndef AMI_SA_VTD_RMRR_USB_LENGTH
#define AMI_SA_VTD_RMRR_USB_LENGTH  0x20000
#endif

// Type Definition(s)
typedef struct {
    UINT8 Bus;
    UINT8 Dev;
    UINT8 Fun;
    VOID  *Process;
} DEVICES_AFTER_PCIIO;

//
// Defines DimmProfile from MRC (MrcProfile) so avoid having to include MrcInterface.h
// Reference: MrcInterface.h
//
typedef enum {
  NB_STD_PROFILE,            ///< Standard DIMM profile select.
  NB_USER_PROFILE,           ///< User specifies various override values.
  NB_XMP_PROFILE1,           ///< XMP enthusiast settings select (XMP profile #1).
  NB_XMP_PROFILE2,           ///< XMP extreme settings select (XMP profile #2).
  NB_MAX_PROFILE             ///< Delimiter
} DimmProfile;

// Function Prototype(s)
VOID
ReportNbDxeError (
    IN EFI_STATUS       Status
);

EFI_STATUS 
NbDxeBoardInit (
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
);

VOID
EFIAPI
NbInitAfterDeviceInstall(
    IN EFI_EVENT        Event,
    IN VOID             *Context
);

VOID
EFIAPI
NbInitEndOfDxe(
    IN EFI_EVENT        Event,
    IN VOID             *Context
);

VOID
EFIAPI
InitNbRegsBeforeBoot(
    IN EFI_EVENT        Event,
    IN VOID             *Context
);

EFI_STATUS
CreateNbAcpiComponent (
    VOID
);

EFI_STATUS 
NbSmmInit (
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
);

VOID
EFIAPI
NbSetupNvramUpdatedCallback(
    IN EFI_EVENT        Event,
    IN VOID             *Context
);

VOID
EFIAPI
NbAmiConOutStartedProtocolCallback(
    IN EFI_EVENT        Event,
    IN VOID             *Context
);

EFI_STATUS
NbDxeShadowRam (
    VOID
);

EFI_STATUS 
CreateNbPlatformInfo (
    VOID
);

VOID
EFIAPI
NbVariableToLock(
    IN EFI_EVENT        Event,
    IN VOID             *Context
);

#if NB_PCIE_ERROR_LOG_SUPPORT
VOID 
NbPciExpressDeviceInitialize (
    IN UINT64 Address
);
#endif // NB_PCIE_ERROR_LOG_SUPPORT

VOID
EFIAPI
SaPamLock(
    IN EFI_EVENT Event,
    IN VOID      *Context
);

#endif // __AMI_NB_DXE_H__
