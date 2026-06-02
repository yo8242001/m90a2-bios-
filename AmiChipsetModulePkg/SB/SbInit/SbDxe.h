//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SbDxe.h
    South Bridge Dxe header file.

**/
#ifndef __AMI_SB_DXE_H__
#define __AMI_SB_DXE_H__

#include <Token.h>
#include <AMIVfr.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <SetupVariable.h>
#include <Nb.h>
#include <Sb.h>
#include <SbCspLib.h>
#include <Library/CpuCspLib.h>
#include <SbDxeInitElink.h>
#include <AmiHobs.h>
#include <Protocol/AmiCspGlobalNvsAreaProtocol.h>
#include <Library/AmiHpetApicLib.h>
#include <Protocol/PlatformDriverOverride.h>
#include <Protocol/LoadedImage.h>
#include <Protocol/PciIo.h>
#include <Protocol/PciRootBridgeIo.h>
#include <Protocol/AcpiTable.h>
#include <Protocol/LegacyBiosExt.h>
#include <Protocol/RealTimeClock.h>
#include <Protocol/WatchdogTimer.h>
#if defined SB_8259_PROTOCOL_SUPPORT && SB_8259_PROTOCOL_SUPPORT == 1
#include <Protocol/Legacy8259.h>
#endif
#include <Protocol/PlatformNvsArea.h>
#include <Protocol/AmiCsmOpromPolicy.h>
#include <Protocol/AmiHddSecurity.h>
#if (defined(SMBIOS_SUPPORT) && (SMBIOS_SUPPORT == 1))
#include <Protocol/AmiSmbios.h>
#endif

#include <Library/UefiLib.h>
#include <Library/PcdLib.h>
#include <Library/HobLib.h>
#include <Library/DebugLib.h>
#include <Library/ConfigBlockLib.h>
#include <Library/PchFiaLib.h>
#include <Library/PchInfoLib.h>
#include <Library/PchPcieRpLib.h>
#include <Library/AmiSbMiscLib.h>
#include <Library/UsbLib.h>

#include <IndustryStandard/Pci.h>
#include <Register/PchRegs.h>
#include <Register/SmbusRegs.h>
#include <Register/UsbRegs.h>
#include <PchPolicyCommon.h>
#include <Library/DxeInstallNhltTableLib.h>
#include <Library/DxeHdaNhltLib.h>
#include <Protocol/PchNvsArea.h>
#include <SiConfigHob.h>
#include <PchConfigHob.h>
#include <Library/SataSocLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/AslUpdateLib.h>
#include <Library/AmiCapsuleUpdateLib.h>

#if ACPI_SUPPORT
#include <AcpiRes.h>
#include <Protocol/AcpiSystemDescriptionTable.h>
#endif

#if SecureMod_SUPPORT
#include <Flash.h>
#endif

#if defined AMIUSB_SUPPORT && AMIUSB_SUPPORT == 1
#include <Protocol/AmiUsbController.h>
#include <Protocol/UsbPolicy.h>
#include <Library/DxeAmiUsbBdsLib.h>
#ifndef USB_FLAG_CSM_ENABLED
#define USB_FLAG_CSM_ENABLED                    0x80000          // BIT 19
#endif
#endif

#if (defined(AHCI_SUPPORT) && (AHCI_SUPPORT != 0))
#include <Protocol/AmiAhciBus.h>
#endif

#include <Pci.h>

#if defined SB_PCIE_ERROR_LOG_SUPPORT && SB_PCIE_ERROR_LOG_SUPPORT == 1
#include <AmiModulePkg/RtErrorLogging/RtErrorLoggingLib.h>
#endif
//---------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//---------------------------------------------------------------------------
#define PCH_DEVICE_ENABLE  1
#define PCH_DEVICE_DISABLE 0

#ifndef SMM_SUPPORT
#define SMM_SUPPORT 0
#endif

// Timer Constants
#define SYSTEM_TIMER_IRQ 0

// Timer Period
#define TIMER_TICK 838 // ns

//8259 PIC defines
#define ICW1            0x11    // Slave exists and ICW4 required.
#define ICW3_M          1 << 2  // IRQ 2 connects to slave
#define ICW3_S          2       // IRQ 2 connects to master
#define ICW4            1       // Bit 4 Normal Nested Mode
                                // Bit 3 Non-buffered Mode
                                // Bit 2 Unused with non-buffered mode
                                // Bit 1 Set manual EOI instead of automatic
                                // Bit 0 8086/8088 mode
#define OCW1_M          0xff    // Master Mask
#define OCW1_S          0xff    // Slave Mask
#define EOI_COMMAND     0x20    // EOI Command

#define ONE_MILLISECOND   1000
#define OEM_USB_PER_PORT_DISABLE_TIMEOUT_MS 300

#define ACPI_PATH_MACRO \
    {{ACPI_DEVICE_PATH,ACPI_DP,ACPI_DEVICE_PATH_LENGTH}, EISA_PNP_ID(0x0A03),0}

#define PCI_PATH_MACRO(Device,Function) \
    {{HARDWARE_DEVICE_PATH, HW_PCI_DP, HW_PCI_DEVICE_PATH_LENGTH}, (Function),(Device)}

#define END_PATH_MACRO \
    {END_DEVICE_PATH,END_ENTIRE_SUBTYPE,END_DEVICE_PATH_LENGTH}

#if RaidDriver_SUPPORT
#define PCH_EFI_RAID_DRIVER_EXECUTION_GUID \
    {0x99D5757C, 0xD906, 0x11E0, 0x8D, 0x78, 0x8D, 0xE4, 0x48, 0x24, 0x01, 0x9B}
#endif

//---------------------------------------------------------------------------
// Function Prototype(s)
//---------------------------------------------------------------------------
EFI_STATUS
EFIAPI
RegisterHandler (
    IN EFI_WATCHDOG_TIMER_ARCH_PROTOCOL  *This,
    IN EFI_WATCHDOG_TIMER_NOTIFY         NotifyFunction
);

EFI_STATUS
EFIAPI
WatchdogSetTimerPeriod (
    IN EFI_WATCHDOG_TIMER_ARCH_PROTOCOL  *This,
    IN UINT64                            TimerPeriod
);

EFI_STATUS
EFIAPI WatchdogGetTimerPeriod (
    IN EFI_WATCHDOG_TIMER_ARCH_PROTOCOL  *This,
    IN UINT64                            *TimerPeriod
    );

#if ACPI_SUPPORT
EFI_STATUS
UpdateDsdtAcpiTable (
	VOID
);

VOID RpFunctionSwapDsdtUpdate (
    IN EFI_ACPI_SDT_HEADER   *DsdtPtr
);
#endif

#if defined SB_8259_PROTOCOL_SUPPORT && SB_8259_PROTOCOL_SUPPORT == 1
EFI_STATUS
EFIAPI
SetVectorBase (
    IN EFI_LEGACY_8259_PROTOCOL *This,
    IN UINT8                    MasterBase,
    IN UINT8                    SlaveBase 
);

EFI_STATUS
EFIAPI
GetMask (
    IN EFI_LEGACY_8259_PROTOCOL *This,
    OUT UINT16                  *LegacyMask         OPTIONAL,
    OUT UINT16                  *LegacyEdgeLevel    OPTIONAL,
    OUT UINT16                  *ProtectedMask      OPTIONAL,
    OUT UINT16                  *ProtectedEdgeLevel OPTIONAL 
);

EFI_STATUS
EFIAPI
SetMask (
    IN EFI_LEGACY_8259_PROTOCOL *This,
    IN UINT16                   *LegacyMask         OPTIONAL,
    IN UINT16                   *LegacyEdgeLevel    OPTIONAL,
    IN UINT16                   *ProtectedMask      OPTIONAL,
    IN UINT16                   *ProtectedEdgeLevel OPTIONAL 
);

EFI_STATUS
EFIAPI
SetMode (
    IN EFI_LEGACY_8259_PROTOCOL *This,
    IN EFI_8259_MODE            Mode,
    IN UINT16                   *Mask       OPTIONAL,
    IN UINT16                   *EdgeLevel  OPTIONAL 
);

EFI_STATUS
EFIAPI
GetVector (
    IN EFI_LEGACY_8259_PROTOCOL *This,
    IN EFI_8259_IRQ             Irq,
    OUT UINT8                   *Vector 
);

EFI_STATUS
EFIAPI
EnableIrq (
    IN EFI_LEGACY_8259_PROTOCOL *This,
    IN EFI_8259_IRQ             Irq,
    IN BOOLEAN                  LevelTriggered 
);

EFI_STATUS
EFIAPI
DisableIrq (
    IN EFI_LEGACY_8259_PROTOCOL *This,
    IN EFI_8259_IRQ             Irq 
);

EFI_STATUS
EFIAPI
GetInterruptLine (
    IN EFI_LEGACY_8259_PROTOCOL *This,
    IN EFI_HANDLE               PciHandle,
    OUT UINT8                   *Vector 
);

EFI_STATUS
EFIAPI
EndOfInterrupt (
    IN EFI_LEGACY_8259_PROTOCOL     *This,
    IN EFI_8259_IRQ                 Irq 
);
#endif

VOID
SbUpdateNvsArea (
	VOID
);

VOID
PatchSbNvsAreaAddress (
	VOID
);

//---------------------------------------------------------------------------
// Variable and External Declaration(s)
//---------------------------------------------------------------------------
typedef struct {
    UINT8       Bus;
    UINT8       Dev;
    UINT8       Fun;
    VOID        *Process;
} DEVICES_AFTER_PCIIO;

#if defined AMIUSB_SUPPORT && AMIUSB_SUPPORT == 1
typedef struct {
    ACPI_HID_DEVICE_PATH        Acpi;
    PCI_DEVICE_PATH             Pci;
    EFI_DEVICE_PATH_PROTOCOL    End;
} SMM_USB_DEVICE_PATH;
#endif

#if (defined(SMBIOS_SUPPORT) && (SMBIOS_SUPPORT == 1))
#pragma pack (1)
typedef struct {
    SMBIOS_STRUCTURE_HEADER     Header;
    UINT16                      OemInfo;
    UINT16                      Zero;   //terminator
} EFI_MISC_OEM_TYPE_0x88;
#pragma pack ()
#endif

//
// SB NVS Area Protocol GUID
//
#pragma pack (push,1)
typedef struct {  
	UINT8    PIR[8]; ///< Offset 0     PIRQA -> IRQx mapping
                     ///< Offset 1     PIRQB -> IRQx mapping
                     ///< Offset 2     PIRQC -> IRQx mapping
                     ///< Offset 3     PIRQD -> IRQx mapping
                     ///< Offset 4     PIRQE -> IRQx mapping
                     ///< Offset 5     PIRQF -> IRQx mapping
                     ///< Offset 6     PIRQG -> IRQx mapping
                     ///< Offset 7     PIRQH -> IRQx mapping    
} SB_NVS_AREA;
#pragma pack(pop)

typedef struct _SB_NVS_AREA_PROTOCOL {
	SB_NVS_AREA     *Area;
} SB_NVS_AREA_PROTOCOL;

#endif // __AMI_SB_DXE_H__
