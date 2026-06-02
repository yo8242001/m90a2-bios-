//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file Sb.h
    South Bridge header file, define all the South Bridge
    specific equates and structures in this file.

**/

#ifndef  _SB_H_                  // To Avoid this header get compiled twice
#define  _SB_H_

#include <Token.h>
#include <Uefi.h>
#include <Protocol/PciRootBridgeIo.h>

//
// Output from Intel/ClientOneSiliconPkg/Fru/TglPch/IncludePrivate/Register/PchPcrRegs.h
//
#include <AmiPchReservedResources.h>
#include <AmiPchRegsPcr.h>
#include <AmiPchRegsLpc.h>
#include <AmiPchRegsPmc.h>
#include <AmiPchRegsPmcPlat.h>
#include <AmiPchRegsSata.h>
#include <AmiPchRegsPsf.h>
#include <AmiPchRegsPsfPlat.h>
#include <AmiPchRegsSpi.h>
#include <AmiPchPcrLib.h>

UINTN
CspGetPciExpressBaseAddress(
    VOID
);

#define SB_PCI_CFG_ADDRESS(bus, dev, func, reg) \
            (UINT64) ((((UINT8)(bus) << 24) + ((UINT8)(dev) << 16) + \
            ((UINT8)(func) << 8) + ((UINT8)(reg))) & 0xffffffff)

#ifdef PCIEX_BASE_ADDRESS
#define SB_PCIE_CFG_ADDRESS(bus, dev, func, reg) \
            ((UINTN)(PCIEX_BASE_ADDRESS + ((UINT8)(bus) << 20) + \
            ((UINT8)(dev) << 15) + ((UINT8)(func) << 12) + (reg)))

#define SMBUS_PCIE_CFG_ADDRESS(Register) \
    ( \
        (UINTN) PCIEX_BASE_ADDRESS + (UINTN) (SB_SMBUS_BUS << 20) + (UINTN) (SB_SMBUS_DEV << 15) + (UINTN) \
          (SB_SMBUS_FUN << 12) + (Register) \
    )
#endif

#ifndef PCIBUS_VERSION
#define PCIBUS_VERSION ( PCI_BUS_MAJOR_VER * 10000 + \
                         PCI_BUS_MINOR_VER * 100 + \
                         PCI_BUS_REVISION )
#endif

// 8259 Hardware definitions
#define LEGACY_MODE_BASE_VECTOR_MASTER                    0x08
#define LEGACY_MODE_BASE_VECTOR_SLAVE                     0x10
#define LEGACY_8259_CONTROL_REGISTER_MASTER               0x20
#define LEGACY_8259_MASK_REGISTER_MASTER                  0x21
#define LEGACY_8259_CONTROL_REGISTER_SLAVE                0xA0
#define LEGACY_8259_MASK_REGISTER_SLAVE                   0xA1
#define LEGACY_8259_EDGE_LEVEL_TRIGGERED_REGISTER_MASTER  0x4D0
#define LEGACY_8259_EDGE_LEVEL_TRIGGERED_REGISTER_SLAVE   0x4D1
#define LEGACY_8259_EOI                                   0x20

// 8254 Timer definitions
#define LEGACY_TIMER_0_COUNT    0x40
#define LEGACY_TIMER_1_COUNT    0x41
#define LEGACY_TIMER_CTRL       0x43

#define SLP_S5                  7       // Porting Required.

#define NUM_BITS_IN_ACPI_TIMER  24      // Programmed to 24 not 32
// This is the maximum possible bits in the timer.
// Currently this is 32 according to the spec.
#define MAX_ACPI_TIMER_BITS     32

typedef struct DMA_INIT_tag{
  UINT8  PortAddr;
  UINT8  Value;
} DMA_INIT;

#define SB_ASL_BUFFER_PTR_GUID \
    {0x1f33c25, 0x764d, 0x43ea, 0xae, 0xea, 0x6b, 0x5a, 0x41, 0xf3, 0xf3, 0xe8}

#define SB_ASL_BUFFER_PTR_VARIABLE L"SbAslBufferPtrVar"

typedef struct {
    UINT8   SbAslByte0;
    UINT8   SbAslByte1;
    UINT8   SbAslByte2;
    UINT8   SbAslByte3;
    UINT8   SbAslByte4;
    UINT8   SbAslByte5;
    UINT8   SbAslByte6;
    UINT8   SbAslByte7;
    UINT8   SbAslByte8;
    UINT8   SbAslByte9;
    UINT8   SbAslByte10;
    UINT8   SbAslByte11;
    UINT8   SbAslByte12;
    UINT8   SbAslByte13;
    UINT8   SbAslByte14;
    UINT8   SbAslByte15;
} SB_ASL_BUFFER;

#define SB_WARM_RESET_GUID \
    {0xb8cafa84, 0x4593, 0x4aa9, 0xae, 0xf7, 0x8e, 0x68, 0x6e, 0xb0, 0x73, 0x20}

#define SB_WARM_RESET_VARIABLE L"SbWarmResetVar"

#define SB_WARM_RESET_TAG 0x49735752 //'IsWR'

typedef enum _SB_RESET_TYPE
{
    HardReset = 0,
    SoftReset,
    ShutDown,
    FullReset = 0x80,
    GlobalReset
} SB_RESET_TYPE;

//----------------------------------------------------------------------------
// INTEL PCH Device Bus Number Equates
//----------------------------------------------------------------------------
#define SB_BUS                  0               // South Bridge Bus Number
#define SB_LPC_BUS              SB_BUS          // Low Pin Count Interface
#define SB_ESPI_BUS             SB_BUS          // Enhanced SPI(eSPI) Interface
#define SB_P2SB_BUS             SB_BUS          // Primary To Sideband Bridge Controller
#define SB_PMC_BUS              SB_BUS          // Power Management Controller
#define SB_HDA_BUS              SB_BUS          // High Definition Audio Controller Interface
#define SB_SMBUS_BUS            SB_BUS          // SMBus Controller Interface
#define SB_SPI_BUS              SB_BUS          // Generic Serial Peripheral Interface
#define SB_LAN_BUS              SB_BUS          // Gigabit LAN Controller
#define SB_TRACE_HUB_BUS        SB_BUS          // Trace Hub(North Peak) Controller
#define SB_SCS_UFS_BUS          SB_BUS          // SCS UFS Controller
#define SB_SPI2_BUS             SB_BUS          // Generic Serial Peripheral 2 Interface
#define SB_ISH_BUS              SB_BUS          // Integrated Sensor Hub
#define SB_XHCI_BUS             SB_BUS          // xHCI Controller
#define SB_XDCI_BUS             SB_BUS          // xDCI (OTG) USB Device Controller
#define SB_PMC_SSRAM_BUS        SB_BUS          // PMC SSRAM
#define SB_SIO_I2C0_BUS         SB_BUS          // Serial IO I2C 0 Controller
#define SB_SIO_I2C1_BUS         SB_BUS          // Serial IO I2C 1 Controller
#define SB_SIO_I2C2_BUS         SB_BUS          // Serial IO I2C 2 Controller
#define SB_SIO_I2C3_BUS         SB_BUS          // Serial IO I2C 3 Controller
#define SB_HECI_BUS             SB_BUS          // ME HECI Controller
#define SB_HECI2_BUS            SB_BUS          // ME HECI2 Controller
#define SB_HECI3_BUS            SB_BUS          // ME HECI3 Controller
#define SB_HECI4_BUS            SB_BUS          // ME HECI4 Controller
#define SB_IDER_BUS             SB_BUS          // ME IDER Controller
#define SB_KT_BUS               SB_BUS          // ME KT Controller
#define SB_SATA_BUS             SB_BUS          // Serial ATA Controller
#define SB_SIO_UART2_BUS        SB_BUS          // Serial IO UART 2 Interface
#define SB_SIO_I2C5_BUS         SB_BUS          // Serial IO I2C 5 Controller
#define SB_SIO_I2C4_BUS         SB_BUS          // Serial IO I2C 4 Controller
#define SB_PCIERP16_BUS         SB_BUS          // PCIE Root Port 16
#define SB_PCIERP17_BUS         SB_BUS          // PCIE Root Port 17
#define SB_PCIERP18_BUS         SB_BUS          // PCIE Root Port 18
#define SB_PCIERP19_BUS         SB_BUS          // PCIE Root Port 19
#define SB_PCIERP20_BUS         SB_BUS          // PCIE Root Port 20 
#define SB_PCIERP21_BUS         SB_BUS          // PCIE Root Port 21 
#define SB_PCIERP22_BUS         SB_BUS          // PCIE Root Port 22
#define SB_PCIERP23_BUS         SB_BUS          // PCIE Root Port 23
#define SB_PCIERP00_BUS         SB_BUS          // PCIE Root Port  0
#define SB_PCIERP01_BUS         SB_BUS          // PCIE Root Port  1
#define SB_PCIERP02_BUS         SB_BUS          // PCIE Root Port  2
#define SB_PCIERP03_BUS         SB_BUS          // PCIE Root Port  3
#define SB_PCIERP04_BUS         SB_BUS          // PCIE Root Port  4
#define SB_PCIERP05_BUS         SB_BUS          // PCIE Root Port  5
#define SB_PCIERP06_BUS         SB_BUS          // PCIE Root Port  6
#define SB_PCIERP07_BUS         SB_BUS          // PCIE Root Port  7
#define SB_PCIERP08_BUS         SB_BUS          // PCIE Root Port  8
#define SB_PCIERP09_BUS         SB_BUS          // PCIE Root Port  9
#define SB_PCIERP10_BUS         SB_BUS          // PCIE Root Port 10
#define SB_PCIERP11_BUS         SB_BUS          // PCIE Root Port 11
#define SB_PCIERP12_BUS         SB_BUS          // PCIE Root Port 12
#define SB_PCIERP13_BUS         SB_BUS          // PCIE Root Port 13
#define SB_PCIERP14_BUS         SB_BUS          // PCIE Root Port 14
#define SB_PCIERP15_BUS         SB_BUS          // PCIE Root Port 15
#define SB_SIO_UART0_BUS        SB_BUS          // Serial IO UART 0 Interface
#define SB_SIO_UART1_BUS        SB_BUS          // Serial IO UART 1 Interface
#define SB_SIO_GSPI0_BUS        SB_BUS          // Serial IO Generic SPI 0
#define SB_SIO_GSPI1_BUS        SB_BUS          // Serial IO Generic SPI 1
#define SB_SCS_EMMC_BUS         SB_BUS          // SCS eMMC Controller 
#define SB_SCS_SDCARD_BUS       SB_BUS          // SCS SDCARD Controller
#define SB_CNVI_WIFI_BUS        SB_BUS          // CNVI WIFI Controller

// AmiChipsetModulePkg Template definition
#define SB_PCIE_BUS             SB_BUS
#define LPC_BUS                 SB_LPC_BUS

//----------------------------------------------------------------------------
// INTEL PCH Device Device Number Equates
//----------------------------------------------------------------------------
#define SB_DEV                  0x1F            // South Bridge Device Number
#define SB_LPC_DEV              SB_DEV          // Low Pin Count Interface
#define SB_ESPI_DEV             SB_DEV          // Enhanced SPI(eSPI) Interface
#define SB_P2SB_DEV             0x1F            // Primary To Sideband Bridge Controller
#define SB_PMC_DEV              0x1F            // Power Management Controller
#define SB_HDA_DEV              0x1F            // High Definition Audio Controller Interface
#define SB_SMBUS_DEV            0x1F            // SMBus Controller Interface
#define SB_SPI_DEV              0x1F            // Generic Serial Peripheral Interface
#define SB_LAN_DEV              0x1F            // Gigabit LAN Controller
#define SB_TRACE_HUB_DEV        0x1F            // Trace Hub(North Peak) Controller
#define SB_SCS_UFS_DEV          0x12            // SCS UFS Controller
#define SB_SPI2_DEV             0x12            // Generic Serial Peripheral 2 Interface
#define SB_ISH_DEV              0x12            // Integrated Sensor Hub
#define SB_XHCI_DEV             0x14            // xHCI Controller
#define SB_XDCI_DEV             0x14            // xDCI (OTG) USB Device Controller
#define SB_PMC_SSRAM_DEV        0x14            // PMC SSRAM
#define SB_CNVI_WIFI_DEV        0x14            // CNVI WIFI Controller
#define SB_SCS_SDCARD_DEV       0x14            // SCS SDCARD Controller
#define SB_SIO_I2C0_DEV         0x15            // Serial IO I2C 0 Controller
#define SB_SIO_I2C1_DEV         0x15            // Serial IO I2C 1 Controller
#define SB_SIO_I2C2_DEV         0x15            // Serial IO I2C 2 Controller
#define SB_SIO_I2C3_DEV         0x15            // Serial IO I2C 3 Controller
#define SB_HECI_DEV             0x16            // ME HECI Controller
#define SB_HECI2_DEV            0x16            // ME HECI2 Controller
#define SB_HECI3_DEV            0x16            // ME HECI3 Controller
#define SB_HECI4_DEV            0x16            // ME HECI4 Controller
#define SB_IDER_DEV             0x16            // ME IDER Controller
#define SB_KT_DEV               0x16            // ME KT Controller
#define SB_SATA_DEV             0x17            // Serial ATA Controller
#define SB_SIO_UART2_DEV        0x19            // Serial IO UART 2 Interface
#define SB_SIO_I2C5_DEV         0x19            // Serial IO I2C 5 Controller
#define SB_SIO_I2C4_DEV         0x19            // Serial IO I2C 4 Controller
#define SB_SCS_EMMC_DEV         0x1A            // SCS eMMC Controller 
#define SB_PCIERP16_DEV         0x1B            // PCIE Root Port 16 
#define SB_PCIERP17_DEV         0x1B            // PCIE Root Port 17 
#define SB_PCIERP18_DEV         0x1B            // PCIE Root Port 18
#define SB_PCIERP19_DEV         0x1B            // PCIE Root Port 19
#define SB_PCIERP20_DEV         0x1B            // PCIE Root Port 20 
#define SB_PCIERP21_DEV         0x1B            // PCIE Root Port 21 
#define SB_PCIERP22_DEV         0x1B            // PCIE Root Port 22
#define SB_PCIERP23_DEV         0x1B            // PCIE Root Port 23
#define SB_PCIERP00_DEV         0x1C            // PCIE Root Port  0
#define SB_PCIERP01_DEV         0x1C            // PCIE Root Port  1
#define SB_PCIERP02_DEV         0x1C            // PCIE Root Port  2
#define SB_PCIERP03_DEV         0x1C            // PCIE Root Port  3
#define SB_PCIERP04_DEV         0x1C            // PCIE Root Port  4
#define SB_PCIERP05_DEV         0x1C            // PCIE Root Port  5
#define SB_PCIERP06_DEV         0x1C            // PCIE Root Port  6
#define SB_PCIERP07_DEV         0x1C            // PCIE Root Port  7
#define SB_PCIERP08_DEV         0x1D            // PCIE Root Port  8
#define SB_PCIERP09_DEV         0x1D            // PCIE Root Port  9
#define SB_PCIERP10_DEV         0x1D            // PCIE Root Port 10
#define SB_PCIERP11_DEV         0x1D            // PCIE Root Port 11
#define SB_PCIERP12_DEV         0x1D            // PCIE Root Port 12
#define SB_PCIERP13_DEV         0x1D            // PCIE Root Port 13
#define SB_PCIERP14_DEV         0x1D            // PCIE Root Port 14
#define SB_PCIERP15_DEV         0x1D            // PCIE Root Port 15
#define SB_SIO_UART0_DEV        0x1E            // Serial IO UART 0 Interface
#define SB_SIO_UART1_DEV        0x1E            // Serial IO UART 1 Interface
#define SB_SIO_GSPI0_DEV        0x1E            // Serial IO Generic SPI 0
#define SB_SIO_GSPI1_DEV        0x1E            // Serial IO Generic SPI 1

// AmiChipsetModulePkg Template definition
#define LPC_DEVICE              SB_LPC_DEV

//----------------------------------------------------------------------------
// INTEL PCH Device Function Number Equates
//----------------------------------------------------------------------------
#define SB_FUN                  0x00            // South Bridge Function Number
#define SB_LPC_FUN              SB_FUN          // Low Pin Count Interface
#define SB_ESPI_FUN             SB_FUN          // Enhanced SPI(eSPI) Interface
#define SB_P2SB_FUN             0x01            // Primary To Sideband Bridge Controller
#define SB_PMC_FUN              0x02            // Power Management Controller
#define SB_HDA_FUN              0x03            // High Definition Audio Controller Interface
#define SB_SMBUS_FUN            0x04            // SMBus Controller Interface
#define SB_SPI_FUN              0x05            // Generic Serial Peripheral Interface
#define SB_LAN_FUN              0x06            // Gigabit LAN Controller
#define SB_TRACE_HUB_FUN        0x07            // Trace Hub(North Peak) Controller
#define SB_SCS_UFS_FUN          0x05            // SCS UFS Controller
#define SB_SPI2_FUN             0x06            // Generic Serial Peripheral 2 Interface
#define SB_N_SPI2_FUN           0x00            // For PCH N, Generic Serial Peripheral 2 Interface
#define SB_ISH_FUN              0x00            // Integrated Sensor Hub
#define SB_XHCI_FUN             0x00            // xHCI Controller
#define SB_XDCI_FUN             0x01            // xDCI (OTG) USB Device Controller
#define SB_PMC_SSRAM_FUN        0x02            // PMC SSRAM
#define SB_CNVI_WIFI_FUN        0x03            // CNVI WIFI Controller
#define SB_SCS_SDCARD_FUN       0x05            // SCS SDCARD Controller
#define SB_SIO_I2C0_FUN         0x00            // Serial IO I2C 0 Controller
#define SB_SIO_I2C1_FUN         0x01            // Serial IO I2C 1 Controller
#define SB_SIO_I2C2_FUN         0x02            // Serial IO I2C 2 Controller
#define SB_SIO_I2C3_FUN         0x03            // Serial IO I2C 3 Controller
#define SB_HECI_FUN             0x00            // ME HECI Controller
#define SB_HECI2_FUN            0x01            // ME HECI2 Controller
#define SB_HECI3_FUN            0x04            // ME HECI3 Controller
#define SB_HECI4_FUN            0x05            // ME HECI4 Controller
#define SB_IDER_FUN             0x02            // ME IDER Controller
#define SB_KT_FUN               0x03            // ME KT Controller
#define SB_SATA_FUN             0x00            // Serial ATA Controller
#define SB_SIO_I2C4_FUN         0x00            // Serial IO I2C 4 Controller
#define SB_SIO_I2C5_FUN         0x01            // Serial IO I2C 5 Controller
#define SB_SIO_UART2_FUN        0x02            // Serial IO UART 2 Interface
#define SB_SCS_EMMC_FUN         0x00            // SCS eMMC Controller 
#define SB_PCIERP16_FUN         0x00            // PCIE Root Port 16 
#define SB_PCIERP17_FUN         0x01            // PCIE Root Port 17 
#define SB_PCIERP18_FUN         0x02            // PCIE Root Port 18
#define SB_PCIERP19_FUN         0x03            // PCIE Root Port 19
#define SB_PCIERP20_FUN         0x04            // PCIE Root Port 20 
#define SB_PCIERP21_FUN         0x05            // PCIE Root Port 21 
#define SB_PCIERP22_FUN         0x06            // PCIE Root Port 22
#define SB_PCIERP23_FUN         0x07            // PCIE Root Port 23
#define SB_PCIERP00_FUN         0x00            // PCIE Root Port  0
#define SB_PCIERP01_FUN         0x01            // PCIE Root Port  1
#define SB_PCIERP02_FUN         0x02            // PCIE Root Port  2
#define SB_PCIERP03_FUN         0x03            // PCIE Root Port  3
#define SB_PCIERP04_FUN         0x04            // PCIE Root Port  4
#define SB_PCIERP05_FUN         0x05            // PCIE Root Port  5
#define SB_PCIERP06_FUN         0x06            // PCIE Root Port  6
#define SB_PCIERP07_FUN         0x07            // PCIE Root Port  7
#define SB_PCIERP08_FUN         0x00            // PCIE Root Port  8
#define SB_PCIERP09_FUN         0x01            // PCIE Root Port  9
#define SB_PCIERP10_FUN         0x02            // PCIE Root Port 10
#define SB_PCIERP11_FUN         0x03            // PCIE Root Port 11
#define SB_PCIERP12_FUN         0x04            // PCIE Root Port 12
#define SB_PCIERP13_FUN         0x05            // PCIE Root Port 13
#define SB_PCIERP14_FUN         0x06            // PCIE Root Port 14
#define SB_PCIERP15_FUN         0x07            // PCIE Root Port 15
#define SB_SIO_UART0_FUN        0x00            // Serial IO UART 0 Interface
#define SB_SIO_UART1_FUN        0x01            // Serial IO UART 1 Interface
#define SB_SIO_GSPI0_FUN        0x02            // Serial IO Generic SPI 0
#define SB_SIO_GSPI1_FUN        0x03            // Serial IO Generic SPI 1

// AmiChipsetModulePkg Template definition
#define LPC_FUNC                SB_LPC_FUN

//----------------------------------------------------------------------------
// INTEL PCH PCI Bus/Device/Function/Register Number Macros
//----------------------------------------------------------------------------
#define SB_LPC_REG(Reg)                 SB_PCI_CFG_ADDRESS(SB_LPC_BUS, SB_LPC_DEV, \
                                                           SB_LPC_FUN, Reg)
#define SB_P2SB_REG(Reg)                SB_PCI_CFG_ADDRESS(SB_P2SB_BUS, SB_P2SB_DEV, \
                                                           SB_P2SB_FUN, Reg)
#define SB_SPI_REG(Reg)                 SB_PCI_CFG_ADDRESS(SB_SPI_BUS, SB_SPI_DEV, \
                                                           SB_SPI_FUN, Reg)
#define SB_PMC_REG(Reg)                 SB_PCI_CFG_ADDRESS(SB_PMC_BUS, SB_PMC_DEV, \
                                                           SB_PMC_FUN, Reg)
#define SB_HDA_REG(Reg)                 SB_PCI_CFG_ADDRESS(SB_HDA_BUS, SB_HDA_DEV, \
                                                           SB_HDA_FUN, Reg)
#define SB_SMBUS_REG(Reg)               SB_PCI_CFG_ADDRESS(SB_SMBUS_BUS, SB_SMBUS_DEV, \
                                                           SB_SMBUS_FUN, Reg)
#define SB_LAN_REG(Reg)                 SB_PCI_CFG_ADDRESS(SB_LAN_BUS, SB_LAN_DEV, \
                                                           SB_LAN_FUN, Reg)
#define SB_ISH_REG(Reg)                 SB_PCI_CFG_ADDRESS(SB_ISH_BUS, SB_ISH_DEV, \
                                                           SB_ISH_FUN, Reg)
#define SB_HECI_REG(Reg)                SB_PCI_CFG_ADDRESS(SB_HECI_BUS, SB_HECI_DEV, \
                                                           SB_HECI_FUN, Reg)
#define SB_HECI2_REG(Reg)               SB_PCI_CFG_ADDRESS(SB_HECI2_BUS, SB_HECI2_DEV, \
                                                           SB_HECI2_FUN, Reg)
#define SB_HECI3_REG(Reg)               SB_PCI_CFG_ADDRESS(SB_HECI3_BUS, SB_HECI3_DEV, \
                                                           SB_HECI3_FUN, Reg)
#define SB_HECI4_REG(Reg)               SB_PCI_CFG_ADDRESS(SB_HECI4_BUS, SB_HECI4_DEV, \
                                                           SB_HECI4_FUN, Reg)
#define SB_IDER_REG(Reg)                SB_PCI_CFG_ADDRESS(SB_IDER_BUS, SB_IDER_DEV, \
                                                           SB_IDER_FUN, Reg)
#define SB_KT_REG(Reg)                  SB_PCI_CFG_ADDRESS(SB_KT_BUS, SB_KT_DEV, \
                                                           SB_KT_FUN, Reg)
#define SB_XHCI_REG(Reg)                SB_PCI_CFG_ADDRESS(SB_XHCI_BUS, SB_XHCI_DEV, \
                                                           SB_XHCI_FUN, Reg)
#define SB_XDCI_REG(Reg)                SB_PCI_CFG_ADDRESS(SB_XDCI_BUS, SB_XDCI_DEV, \
                                                           SB_XDCI_FUN, Reg)
#define SB_PMC_SSRAM_REG(Reg)           SB_PCI_CFG_ADDRESS(SB_PMC_SSRAM_BUS, SB_PMC_SSRAM_DEV, \
                                                           SB_PMC_SSRAM_FUN, Reg)
#define SB_SATA_REG(Reg)                SB_PCI_CFG_ADDRESS(SB_SATA_BUS, SB_SATA_DEV, \
                                                           SB_SATA_FUN, Reg)
#define SB_PCIERP0_REG(Reg)             SB_PCI_CFG_ADDRESS(SB_PCIERP00_BUS, SB_PCIERP00_DEV, \
                                                           SB_PCIERP00_FUN, Reg)
#define SB_PCIERP1_REG(Reg)             SB_PCI_CFG_ADDRESS(SB_PCIERP01_BUS, SB_PCIERP01_DEV, \
                                                           SB_PCIERP01_FUN, Reg)
#define SB_PCIERP2_REG(Reg)             SB_PCI_CFG_ADDRESS(SB_PCIERP02_BUS, SB_PCIERP02_DEV, \
                                                           SB_PCIERP02_FUN, Reg)
#define SB_PCIERP3_REG(Reg)             SB_PCI_CFG_ADDRESS(SB_PCIERP03_BUS, SB_PCIERP03_DEV, \
                                                           SB_PCIERP03_FUN, Reg)
#define SB_PCIERP4_REG(Reg)             SB_PCI_CFG_ADDRESS(SB_PCIERP04_BUS, SB_PCIERP04_DEV, \
                                                           SB_PCIERP04_FUN, Reg)
#define SB_PCIERP5_REG(Reg)             SB_PCI_CFG_ADDRESS(SB_PCIERP05_BUS, SB_PCIERP05_DEV, \
                                                           SB_PCIERP05_FUN, Reg)
#define SB_PCIERP6_REG(Reg)             SB_PCI_CFG_ADDRESS(SB_PCIERP06_BUS, SB_PCIERP06_DEV, \
                                                           SB_PCIERP06_FUN, Reg)
#define SB_PCIERP7_REG(Reg)             SB_PCI_CFG_ADDRESS(SB_PCIERP07_BUS, SB_PCIERP07_DEV, \
                                                           SB_PCIERP07_FUN, Reg)
#define SB_PCIERP8_REG(Reg)             SB_PCI_CFG_ADDRESS(SB_PCIERP08_BUS, SB_PCIERP08_DEV, \
                                                           SB_PCIERP08_FUN, Reg)
#define SB_PCIERP9_REG(Reg)             SB_PCI_CFG_ADDRESS(SB_PCIERP09_BUS, SB_PCIERP09_DEV, \
                                                           SB_PCIERP09_FUN, Reg)
#define SB_PCIERP10_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_PCIERP10_BUS, SB_PCIERP10_DEV, \
                                                           SB_PCIERP10_FUN, Reg)
#define SB_PCIERP11_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_PCIERP11_BUS, SB_PCIERP11_DEV, \
                                                           SB_PCIERP11_FUN, Reg)
#define SB_PCIERP12_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_PCIERP12_BUS, SB_PCIERP12_DEV, \
                                                           SB_PCIERP12_FUN, Reg)
#define SB_PCIERP13_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_PCIERP13_BUS, SB_PCIERP13_DEV, \
                                                           SB_PCIERP13_FUN, Reg)
#define SB_PCIERP14_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_PCIERP14_BUS, SB_PCIERP14_DEV, \
                                                           SB_PCIERP14_FUN, Reg)
#define SB_PCIERP15_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_PCIERP15_BUS, SB_PCIERP15_DEV, \
                                                           SB_PCIERP15_FUN, Reg)
#define SB_PCIERP16_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_PCIERP16_BUS, SB_PCIERP16_DEV, \
                                                           SB_PCIERP16_FUN, Reg)
#define SB_PCIERP17_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_PCIERP17_BUS, SB_PCIERP17_DEV, \
                                                           SB_PCIERP17_FUN, Reg)
#define SB_PCIERP18_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_PCIERP18_BUS, SB_PCIERP18_DEV, \
                                                           SB_PCIERP18_FUN, Reg)
#define SB_PCIERP19_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_PCIERP19_BUS, SB_PCIERP19_DEV, \
                                                           SB_PCIERP19_FUN, Reg)
#define SB_PCIERP20_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_PCIERP20_BUS, SB_PCIERP20_DEV, \
                                                           SB_PCIERP20_FUN, Reg)
#define SB_PCIERP21_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_PCIERP21_BUS, SB_PCIERP21_DEV, \
                                                           SB_PCIERP21_FUN, Reg)
#define SB_PCIERP22_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_PCIERP22_BUS, SB_PCIERP22_DEV, \
                                                           SB_PCIERP22_FUN, Reg)
#define SB_PCIERP23_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_PCIERP23_BUS, SB_PCIERP23_DEV, \
                                                           SB_PCIERP23_FUN, Reg)                                                           

#define SB_SIO_UART0_REG(Reg)           SB_PCI_CFG_ADDRESS(SB_SIO_UART0_BUS, SB_SIO_UART0_DEV, \
                                                           SB_SIO_UART0_FUN, Reg)
#define SB_SIO_UART1_REG(Reg)           SB_PCI_CFG_ADDRESS(SB_SIO_UART1_BUS, SB_SIO_UART1_DEV, \
                                                           SB_SIO_UART1_FUN, Reg)
#define SB_SIO_GSPI0_REG(Reg)           SB_PCI_CFG_ADDRESS(SB_SIO_GSPI0_BUS, SB_SIO_GSPI0_DEV, \
                                                           SB_SIO_GSPI0_FUN, Reg)
#define SB_SIO_GSPI1_REG(Reg)           SB_PCI_CFG_ADDRESS(SB_SIO_GSPI1_BUS, SB_SIO_GSPI1_DEV, \
                                                           SB_SIO_GSPI1_FUN, Reg)
#define SB_SCS_EMMC_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_SCS_EMMC_BUS, SB_SCS_EMMC_DEV, \
                                                           SB_SCS_EMMC_FUN, Reg)
#define SB_SCS_SDCARD_REG(Reg)          SB_PCI_CFG_ADDRESS(SB_SCS_SDCARD_BUS, SB_SCS_SDCARD_DEV, \
                                                           SB_SCS_SDCARD_FUN, Reg)
#define SB_CNVI_WIFI_REG(Reg)           SB_PCI_CFG_ADDRESS(SB_CNVI_WIFI_BUS, SB_CNVI_WIFI_DEV, \
                                                           SB_CNVI_WIFI_FUN, Reg)
#define SB_SIO_I2C0_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_SIO_I2C0_BUS, SB_SIO_I2C0_DEV, \
                                                           SB_SIO_I2C0_FUN, Reg)
#define SB_SIO_I2C1_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_SIO_I2C1_BUS, SB_SIO_I2C1_DEV, \
                                                           SB_SIO_I2C1_FUN, Reg)
#define SB_SIO_I2C2_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_SIO_I2C2_BUS, SB_SIO_I2C2_DEV, \
                                                           SB_SIO_I2C2_FUN, Reg)
#define SB_SIO_I2C3_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_SIO_I2C3_BUS, SB_SIO_I2C3_DEV, \
                                                           SB_SIO_I2C3_FUN, Reg)
#define SB_SIO_I2C4_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_SIO_I2C4_BUS, SB_SIO_I2C4_DEV, \
                                                           SB_SIO_I2C4_FUN, Reg)
#define SB_SIO_I2C5_REG(Reg)            SB_PCI_CFG_ADDRESS(SB_SIO_I2C5_BUS, SB_SIO_I2C5_DEV, \
                                                           SB_SIO_I2C5_FUN, Reg)

#define SB_LPC_MMIO_REG(Reg)            SB_PCIE_CFG_ADDRESS(SB_LPC_BUS, SB_LPC_DEV, \
                                                            SB_LPC_FUN, Reg)
#define SB_P2SB_MMIO_REG(Reg)           SB_PCIE_CFG_ADDRESS(SB_P2SB_BUS, SB_P2SB_DEV, \
                                                            SB_P2SB_FUN, Reg)
#define SB_PMC_MMIO_REG(Reg)            SB_PCIE_CFG_ADDRESS(SB_PMC_BUS, SB_PMC_DEV, \
                                                            SB_PMC_FUN, Reg)
#define SB_HDA_MMIO_REG(Reg)            SB_PCIE_CFG_ADDRESS(SB_HDA_BUS, SB_HDA_DEV, \
                                                            SB_HDA_FUN, Reg)
#define SB_SMBUS_MMIO_REG(Reg)          SB_PCIE_CFG_ADDRESS(SB_SMBUS_BUS, SB_SMBUS_DEV, \
                                                            SB_SMBUS_FUN, Reg)
#define SB_SPI_MMIO_REG(Reg)            SB_PCIE_CFG_ADDRESS(SB_SPI_BUS, SB_SPI_DEV, \
                                                            SB_SPI_FUN, Reg)
#define SB_LAN_MMIO_REG(Reg)            SB_PCIE_CFG_ADDRESS(SB_LAN_BUS, SB_LAN_DEV, \
                                                            SB_LAN_FUN, Reg)
#define SB_TRACE_HUB_MMIO_REG(Reg)      SB_PCIE_CFG_ADDRESS(SB_TRACE_HUB_BUS, SB_TRACE_HUB_DEV, \
                                                            SB_TRACE_HUB_FUN, Reg)
#define SB_ISH_MMIO_REG(Reg)            SB_PCIE_CFG_ADDRESS(SB_ISH_BUS, SB_ISH_DEV, \
                                                            SB_ISH_FUN, Reg)
#define SB_XHCI_MMIO_REG(Reg)           SB_PCIE_CFG_ADDRESS(SB_XHCI_BUS, SB_XHCI_DEV, \
                                                            SB_XHCI_FUN, Reg)
#define SB_XDCI_MMIO_REG(Reg)           SB_PCIE_CFG_ADDRESS(SB_XDCI_BUS, SB_XDCI_DEV, \
                                                            SB_XDCI_FUN, Reg)
#define SB_PMC_SSRAM_MMIO_REG(Reg)      SB_PCIE_CFG_ADDRESS(SB_PMC_SSRAM_BUS, SB_PMC_SSRAM_DEV, \
                                                            SB_PMC_SSRAM_FUN, Reg)
#define SB_SIO_I2C0_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_SIO_I2C0_BUS, SB_SIO_I2C0_DEV, \
                                                            SB_SIO_I2C0_FUN, Reg)
#define SB_SIO_I2C1_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_SIO_I2C1_BUS, SB_SIO_I2C1_DEV, \
                                                            SB_SIO_I2C1_FUN, Reg)
#define SB_SIO_I2C2_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_SIO_I2C2_BUS, SB_SIO_I2C2_DEV, \
                                                            SB_SIO_I2C2_FUN, Reg)
#define SB_SIO_I2C3_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_SIO_I2C3_BUS, SB_SIO_I2C3_DEV, \
                                                            SB_SIO_I2C3_FUN, Reg)
#define SB_HECI_MMIO_REG(Reg)           SB_PCIE_CFG_ADDRESS(SB_HECI_BUS, SB_HECI_DEV, \
                                                            SB_HECI_FUN, Reg)
#define SB_HECI2_MMIO_REG(Reg)          SB_PCIE_CFG_ADDRESS(SB_HECI2_BUS, SB_HECI2_DEV, \
                                                            SB_HECI2_FUN, Reg)
#define SB_HECI3_MMIO_REG(Reg)          SB_PCIE_CFG_ADDRESS(SB_HECI3_BUS, SB_HECI3_DEV, \
                                                            SB_HECI3_FUN, Reg)
#define SB_HECI4_MMIO_REG(Reg)          SB_PCIE_CFG_ADDRESS(SB_HECI4_BUS, SB_HECI4_DEV, \
                                                            SB_HECI4_FUN, Reg)
#define SB_IDER_MMIO_REG(Reg)           SB_PCIE_CFG_ADDRESS(SB_IDER_BUS, SB_IDER_DEV, \
                                                            SB_IDER_FUN, Reg)
#define SB_KT_MMIO_REG(Reg)             SB_PCIE_CFG_ADDRESS(SB_KT_BUS, SB_KT_DEV, \
                                                            SB_KT_FUN, Reg)
#define SB_SATA_MMIO_REG(Reg)           SB_PCIE_CFG_ADDRESS(SB_SATA_BUS, SB_SATA_DEV, \
                                                            SB_SATA_FUN, Reg)
#define SB_SIO_UART2_MMIO_REG(Reg)      SB_PCIE_CFG_ADDRESS(SB_KT_BUS, SB_KT_DEV, \
                                                            SB_KT_FUN, Reg)
#define SB_SIO_I2C5_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_SIO_I2C5_BUS, SB_SIO_I2C5_DEV, \
                                                            SB_SIO_I2C5_FUN, Reg)
#define SB_SIO_I2C4_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_SIO_I2C4_BUS, SB_SIO_I2C4_DEV, \
                                                            SB_SIO_I2C4_FUN, Reg)
#define SB_PCIERP16_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP16_BUS, SB_PCIERP16_DEV, \
                                                            SB_PCIERP16_FUN, Reg)
#define SB_PCIERP17_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP17_BUS, SB_PCIERP17_BUS, \
                                                            SB_PCIERP17_FUN, Reg)
#define SB_PCIERP18_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP18_BUS, SB_PCIERP18_DEV, \
                                                            SB_PCIERP18_FUN, Reg)
#define SB_PCIERP19_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP19_BUS, SB_PCIERP19_DEV, \
                                                            SB_PCIERP19_FUN, Reg)
#define SB_PCIERP20_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP20_BUS, SB_PCIERP20_DEV, \
                                                            SB_PCIERP20_FUN, Reg)
#define SB_PCIERP21_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP21_BUS, SB_PCIERP21_DEV, \
                                                            SB_PCIERP21_FUN, Reg)
#define SB_PCIERP22_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP22_BUS, SB_PCIERP22_DEV, \
                                                            SB_PCIERP22_FUN, Reg)
#define SB_PCIERP23_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP23_BUS, SB_PCIERP23_DEV, \
                                                            SB_PCIERP23_FUN, Reg)
#define SB_PCIERP00_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP00_BUS, SB_PCIERP00_DEV, \
                                                            SB_PCIERP00_FUN, Reg)
#define SB_PCIERP01_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP01_BUS, SB_PCIERP01_DEV, \
                                                            SB_PCIERP01_FUN, Reg)
#define SB_PCIERP02_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP02_BUS, SB_PCIERP02_DEV, \
                                                            SB_PCIERP02_FUN, Reg)
#define SB_PCIERP03_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP03_BUS, SB_PCIERP03_DEV, \
                                                            SB_PCIERP03_FUN, Reg)
#define SB_PCIERP04_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP04_BUS, SB_PCIERP04_DEV, \
                                                            SB_PCIERP04_FUN, Reg)
#define SB_PCIERP05_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP05_BUS, SB_PCIERP05_DEV, \
                                                            SB_PCIERP05_FUN, Reg)
#define SB_PCIERP06_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP06_BUS, SB_PCIERP06_DEV, \
                                                            SB_PCIERP06_FUN, Reg)
#define SB_PCIERP07_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP07_BUS, SB_PCIERP07_DEV, \
                                                            SB_PCIERP07_FUN, Reg)
#define SB_PCIERP08_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP08_BUS, SB_PCIERP08_DEV, \
                                                            SB_PCIERP08_FUN, Reg)
#define SB_PCIERP09_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP09_BUS, SB_PCIERP09_DEV, \
                                                            SB_PCIERP09_FUN, Reg)
#define SB_PCIERP10_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP10_BUS, SB_PCIERP10_DEV, \
                                                            SB_PCIERP10_FUN, Reg)
#define SB_PCIERP11_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP11_BUS, SB_PCIERP11_DEV, \
                                                            SB_PCIERP11_FUN, Reg)
#define SB_PCIERP12_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP12_BUS, SB_PCIERP12_DEV, \
                                                            SB_PCIERP12_FUN, Reg)
#define SB_PCIERP13_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP13_BUS, SB_PCIERP13_DEV, \
                                                            SB_PCIERP13_FUN, Reg)
#define SB_PCIERP14_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP14_BUS, SB_PCIERP14_DEV, \
                                                            SB_PCIERP14_FUN, Reg)
#define SB_PCIERP15_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_PCIERP15_BUS, SB_PCIERP15_DEV, \
                                                            SB_PCIERP15_FUN, Reg)
#define SB_SIO_UART0_MMIO_REG(Reg)      SB_PCIE_CFG_ADDRESS(SB_SIO_UART0_BUS, SB_SIO_UART0_DEV, \
                                                            SB_SIO_UART0_FUN, Reg)
#define SB_SIO_UART1_MMIO_REG(Reg)      SB_PCIE_CFG_ADDRESS(SB_SIO_UART1_BUS, SB_SIO_UART1_DEV, \
                                                            SB_SIO_UART1_FUN, Reg)
#define SB_SIO_GSPI0_MMIO_REG(Reg)      SB_PCIE_CFG_ADDRESS(SB_SIO_GSPI0_BUS, SB_SIO_GSPI0_DEV, \
                                                            SB_SIO_GSPI0_FUN, Reg)
#define SB_SIO_GSPI1_MMIO_REG(Reg)      SB_PCIE_CFG_ADDRESS(SB_SIO_GSPI1_BUS, SB_SIO_GSPI1_DEV, \
                                                            SB_SIO_GSPI1_FUN, Reg)
#define SB_SCS_EMMC_MMIO_REG(Reg)       SB_PCIE_CFG_ADDRESS(SB_SCS_EMMC_BUS, SB_SCS_EMMC_DEV, \
                                                            SB_SCS_EMMC_FUN, Reg)
#define SB_SCS_SDCARD_MMIO_REG(Reg)     SB_PCIE_CFG_ADDRESS(SB_SCS_SDCARD_BUS, SB_SCS_SDCARD_DEV, \
                                                            SB_SCS_SDCARD_FUN, Reg)
#define SB_CNVI_WIFI_MMIO_REG(Reg)      SB_PCIE_CFG_ADDRESS(SB_CNVI_WIFI_BUS, SB_CNVI_WIFI_DEV, \

//----------------------------------------------------------------------------
// INTEL PCH PCI Bus/Device/Function Number Macros
//----------------------------------------------------------------------------
#define SB_HECI_BUS_DEV_FUN         SB_HECI_REG(0)
#define SB_HECI2_BUS_DEV_FUN        SB_HECI2_REG(0)
#define SB_IDER_BUS_DEV_FUN         SB_IDER_REG(0)
#define SB_KT_BUS_DEV_FUN           SB_KT_REG(0)
#define SB_BUS_DEV_FUN              SB_LPC_REG(0)
#define SB_ISH_BUS_DEV_FUN          SB_ISH_REG(0)
#define SB_XHCI_BUS_DEV_FUN         SB_XHCI_REG(0)
#define SB_XDCI_BUS_DEV_FUN         SB_XDCI_REG(0)
#define SB_PMC_SSRAM_BUS_DEV_FUN    SB_PMC_SSRAM_REG(0)
#define SB_SATA_BUS_DEV_FUN         SB_SATA_REG(0)
#define SB_SMBUS_BUS_DEV_FUN        SB_SMBUS_REG(0)
#define SB_HDA_BUS_DEV_FUN          SB_HDA_REG(0)
#define SB_LAN_BUS_DEV_FUN          SB_LAN_REG(0)
#define SB_CIO2_BUS_DEV_FUN         SB_CIO2_REG(0)
#define SB_HECI3_BUS_DEV_FUN        SB_HECI3_REG(0)
#define SB_HECI4_BUS_DEV_FUN        SB_HECI4_REG(0)

#define SB_PCIERP00_BUS_DEV_FUN     SB_PCIERP0_REG(0)
#define SB_PCIERP01_BUS_DEV_FUN     SB_PCIERP1_REG(0)
#define SB_PCIERP02_BUS_DEV_FUN     SB_PCIERP2_REG(0)
#define SB_PCIERP03_BUS_DEV_FUN     SB_PCIERP3_REG(0)
#define SB_PCIERP04_BUS_DEV_FUN     SB_PCIERP4_REG(0)
#define SB_PCIERP05_BUS_DEV_FUN     SB_PCIERP5_REG(0)
#define SB_PCIERP06_BUS_DEV_FUN     SB_PCIERP6_REG(0)
#define SB_PCIERP07_BUS_DEV_FUN     SB_PCIERP7_REG(0)
#define SB_PCIERP08_BUS_DEV_FUN     SB_PCIERP8_REG(0)

#define SB_PCIERP09_BUS_DEV_FUN     SB_PCIERP9_REG(0)
#define SB_PCIERP10_BUS_DEV_FUN     SB_PCIERP10_REG(0)
#define SB_PCIERP11_BUS_DEV_FUN     SB_PCIERP11_REG(0)
#define SB_PCIERP12_BUS_DEV_FUN     SB_PCIERP12_REG(0)
#define SB_PCIERP13_BUS_DEV_FUN     SB_PCIERP13_REG(0)
#define SB_PCIERP14_BUS_DEV_FUN     SB_PCIERP14_REG(0)
#define SB_PCIERP15_BUS_DEV_FUN     SB_PCIERP15_REG(0)
#define SB_PCIERP16_BUS_DEV_FUN     SB_PCIERP16_REG(0)
#define SB_PCIERP17_BUS_DEV_FUN     SB_PCIERP17_REG(0)
#define SB_PCIERP18_BUS_DEV_FUN     SB_PCIERP18_REG(0)
#define SB_PCIERP19_BUS_DEV_FUN     SB_PCIERP19_REG(0)
#define SB_PCIERP20_BUS_DEV_FUN     SB_PCIERP20_REG(0)
#define SB_PCIERP21_BUS_DEV_FUN     SB_PCIERP21_REG(0)
#define SB_PCIERP22_BUS_DEV_FUN     SB_PCIERP22_REG(0)
#define SB_PCIERP23_BUS_DEV_FUN     SB_PCIERP23_REG(0)

#define SB_SIO_I2C0_BUS_DEV_FUN     SB_SIO_I2C0_REG(0)
#define SB_SIO_I2C1_BUS_DEV_FUN     SB_SIO_I2C1_REG(0)
#define SB_SIO_I2C2_BUS_DEV_FUN     SB_SIO_I2C2_REG(0)
#define SB_SIO_I2C3_BUS_DEV_FUN     SB_SIO_I2C3_REG(0)
#define SB_SIO_I2C4_BUS_DEV_FUN     SB_SIO_I2C4_REG(0)
#define SB_SIO_I2C5_BUS_DEV_FUN     SB_SIO_I2C5_REG(0)
#define SB_SIO_GSPI0_BUS_DEV_FUN    SB_SIO_GSPI0_REG(0)
#define SB_SIO_GSPI1_BUS_DEV_FUN    SB_SIO_GSPI1_REG(0)
#define SB_SIO_UART0_BUS_DEV_FUN    SB_SIO_UART0_REG(0)
#define SB_SIO_UART1_BUS_DEV_FUN    SB_SIO_UART1_REG(0)
#define SB_SIO_UART2_BUS_DEV_FUN    SB_KT_REG(0)
#define SB_SCS_EMMC_BUS_DEV_FUN     SB_SCS_EMMC_REG(0)
#define SB_SCS_SDCARD_BUS_DEV_FUN   SB_SCS_SDCARD_REG(0)
#define SB_CNVI_WIFI_BUS_DEV_FUN    SB_CNVI_WIFI_REG(0)
#define SB_P2SB_BUS_DEV_FUN         SB_P2SB_REG(0)
#define SB_PMC_BUS_DEV_FUN          SB_PMC_REG(0)
#define SB_SPI_BUS_DEV_FUN          SB_SPI_REG(0)

#define SB_LPC_MMIO_BUS_DEV_FUN             SB_LPC_MMIO_REG(0)
#define SB_P2SB_MMIO_BUS_DEV_FUN            SB_P2SB_MMIO_REG(0)
#define SB_PMC_MMIO_BUS_DEV_FUN             SB_PMC_MMIO_REG(0)
#define SB_HDA_MMIO_BUS_DEV_FUN             SB_HDA_MMIO_REG(0)
#define SB_SMBUS_MMIO_BUS_DEV_FUN           SB_SMBUS_MMIO_REG(0)
#define SB_SPI_MMIO_BUS_DEV_FUN             SB_SPI_MMIO_REG(0)
#define SB_LAN_MMIO_BUS_DEV_FUN             SB_LAN_MMIO_REG(0)
#define SB_TRACE_HUB_MMIO_BUS_DEV_FUN       SB_TRACE_HUB_MMIO_REG(0)
#define SB_ISH_MMIO_BUS_DEV_FUN             SB_ISH_MMIO_REG(0)
#define SB_XHCI_MMIO_BUS_DEV_FUN            SB_XHCI_MMIO_REG(0)
#define SB_XDCI_MMIO_BUS_DEV_FUN            SB_XDCI_MMIO_REG(0)
#define SB_PMC_SSRAM_MMIO_BUS_DEV_FUN       SB_PMC_SSRAM_MMIO_REG(0)
#define SB_THERMAL_MMIO_BUS_DEV_FUN         SB_THERMAL_MMIO_REG(0)
#define SB_SIO_I2C0_MMIO_BUS_DEV_FUN        SB_SIO_I2C0_MMIO_REG(0)
#define SB_SIO_I2C1_MMIO_BUS_DEV_FUN        SB_SIO_I2C1_MMIO_REG(0)
#define SB_SIO_I2C2_MMIO_BUS_DEV_FUN        SB_SIO_I2C2_MMIO_REG(0)
#define SB_SIO_I2C3_MMIO_BUS_DEV_FUN        SB_SIO_I2C3_MMIO_REG(0)
#define SB_HECI_MMIO_BUS_DEV_FUN            SB_HECI_MMIO_REG(0)
#define SB_HECI2_MMIO_BUS_DEV_FUN           SB_HECI2_MMIO_REG(0)
#define SB_HECI3_MMIO_BUS_DEV_FUN           SB_HECI3_MMIO_REG(0)
#define SB_HECI4_MMIO_BUS_DEV_FUN           SB_HECI4_MMIO_REG(0)
#define SB_IDER_MMIO_BUS_DEV_FUN            SB_IDER_MMIO_REG(0)
#define SB_KT_MMIO_BUS_DEV_FUN              SB_KT_MMIO_REG(0)
#define SB_SATA_MMIO_BUS_DEV_FUN            SB_SATA_MMIO_REG(0)
#define SB_SIO_UART2_MMIO_BUS_DEV_FUN       SB_SIO_UART2_MMIO_REG(0)
#define SB_SIO_I2C5_MMIO_BUS_DEV_FUN        SB_SIO_I2C5_MMIO_REG(0)
#define SB_SIO_I2C4_MMIO_BUS_DEV_FUN        SB_SIO_I2C4_MMIO_REG(0)
#define SB_PCIERP16_MMIO_BUS_DEV_FUN        SB_PCIERP16_MMIO_REG(0)
#define SB_PCIERP17_MMIO_BUS_DEV_FUN        SB_PCIERP17_MMIO_REG(0)
#define SB_PCIERP18_MMIO_BUS_DEV_FUN        SB_PCIERP18_MMIO_REG(0)
#define SB_PCIERP19_MMIO_BUS_DEV_FUN        SB_PCIERP19_MMIO_REG(0)
#define SB_PCIERP20_MMIO_BUS_DEV_FUN        SB_PCIERP20_MMIO_REG(0)
#define SB_PCIERP21_MMIO_BUS_DEV_FUN        SB_PCIERP21_MMIO_REG(0)
#define SB_PCIERP22_MMIO_BUS_DEV_FUN        SB_PCIERP22_MMIO_REG(0)
#define SB_PCIERP23_MMIO_BUS_DEV_FUN        SB_PCIERP23_MMIO_REG(0)
#define SB_PCIERP00_MMIO_BUS_DEV_FUN        SB_PCIERP00_MMIO_REG(0)
#define SB_PCIERP01_MMIO_BUS_DEV_FUN        SB_PCIERP01_MMIO_REG(0)
#define SB_PCIERP02_MMIO_BUS_DEV_FUN        SB_PCIERP02_MMIO_REG(0)
#define SB_PCIERP03_MMIO_BUS_DEV_FUN        SB_PCIERP03_MMIO_REG(0)
#define SB_PCIERP04_MMIO_BUS_DEV_FUN        SB_PCIERP04_MMIO_REG(0)
#define SB_PCIERP05_MMIO_BUS_DEV_FUN        SB_PCIERP05_MMIO_REG(0)
#define SB_PCIERP06_MMIO_BUS_DEV_FUN        SB_PCIERP06_MMIO_REG(0)
#define SB_PCIERP07_MMIO_BUS_DEV_FUN        SB_PCIERP07_MMIO_REG(0)
#define SB_PCIERP08_MMIO_BUS_DEV_FUN        SB_PCIERP08_MMIO_REG(0)
#define SB_PCIERP09_MMIO_BUS_DEV_FUN        SB_PCIERP09_MMIO_REG(0)
#define SB_PCIERP10_MMIO_BUS_DEV_FUN        SB_PCIERP10_MMIO_REG(0)
#define SB_PCIERP11_MMIO_BUS_DEV_FUN        SB_PCIERP11_MMIO_REG(0)
#define SB_PCIERP12_MMIO_BUS_DEV_FUN        SB_PCIERP12_MMIO_REG(0)
#define SB_PCIERP13_MMIO_BUS_DEV_FUN        SB_PCIERP13_MMIO_REG(0)
#define SB_PCIERP14_MMIO_BUS_DEV_FUN        SB_PCIERP14_MMIO_REG(0)
#define SB_PCIERP15_MMIO_BUS_DEV_FUN        SB_PCIERP15_MMIO_REG(0)
#define SB_SIO_UART0_MMIO_BUS_DEV_FUN       SB_SIO_UART0_MMIO_REG(0)
#define SB_SIO_UART1_MMIO_BUS_DEV_FUN       SB_SIO_UART1_MMIO_REG(0)
#define SB_SIO_GSPI0_MMIO_BUS_DEV_FUN       SB_SIO_GSPI0_MMIO_REG(0)
#define SB_SIO_GSPI1_MMIO_BUS_DEV_FUN       SB_SIO_GSPI1_MMIO_REG(0)
#define SB_SCS_EMMC_MMIO_BUS_DEV_FUN        SB_SCS_EMMC_MMIO_REG(0)
#define SB_SCS_SDCARD_MMIO_BUS_DEV_FUN      SB_SCS_SDCARD_MMIO_REG(0)
#define SB_CNVI_WIFI_MMIO_BUS_DEV_FUN       SB_CNVI_WIFI_MMIO_REG(0)

/**
 Prefixes:
    Definitions beginning with "R_" are registers
    Definitions beginning with "B_" are bits within registers
    Definitions beginning with "V_" are meaningful values within the bits
    Definitions beginning with "S_" are register sizes
    Definitions beginning with "N_" are the bit position
**/
//----------------------------------------------------------------------------
// INTEL PCH Integrated Sensor Hub Controller (D18:F0) Equates
//----------------------------------------------------------------------------
#define R_SB_ISH_PCICMD             0x04    // PCI Command Register
#define R_SB_ISH_BAR                0x10    // Memory Base Address Register
#define R_SB_ISH_BAR_HIGH           0x14    // Memory Base Address Register High
#define R_SB_ISH_SVID               0x2C    // Subsystem Vendor IDs Reg.
#define R_SB_ISH_INTR_LN            0x3C    // Interrupt Line Register

//----------------------------------------------------------------------------
// INTEL PCH USB 3.0 Controller (D20:F0) Equates
//----------------------------------------------------------------------------
#define R_SB_XHCI_VID               0x00    // Vendor ID Reg.
#define R_SB_XHCI_DEVID             0x02    // Device ID Reg.
#define R_SB_XHCI_PCICMD            0x04    // PCI Command Register
#define R_SB_XHCI_RID               0x08    // Revision Identification Register
#define R_SB_XHCI_SVID              0x2C    // USB 3.0 System Vendor ID register

//----------------------------------------------------------------------------
// INTEL PCH xDCI (OTG) USB Device Controller (D20:F1) Equates
//----------------------------------------------------------------------------
#define R_SB_XDCI_SVID              0x2C    // Subsystem Vendor IDs Reg.

//----------------------------------------------------------------------------
// INTEL PCH Camera IO Host Controller (D20:F3) Equates
//----------------------------------------------------------------------------
#define R_SB_CIO2_SVID              0x2C    // Subsystem Vendor IDs Reg.

//----------------------------------------------------------------------------
// INTEL PCH ME HECIx Controller (D22:F0/F1/F2/F3) Equates
//----------------------------------------------------------------------------
#define R_SB_ME_VID                 0x00    // PCI Vendor ID Register
#define ICH_REG_ME_VID              R_SB_ME_VID
#define R_SB_ME_PCICMD              0x04    // PCI Command Register
#define ICH_REG_ME_PCICMD           R_SB_ME_PCICMD
#define R_SB_ME_HECI_MBAR           0x10    // HECI MMIO Base Address Register
#define ICH_REG_ME_HECI0_BAR        R_SB_ME_HECI_MBAR
#define R_SB_ME_HECI_EXT_BAR        0x14
#define ICH_REG_ME_HECI0_EXT_BAR    R_SB_ME_HECI_EXT_BAR
#define R_SB_ME_SVID                0x2c    // Sub-Vendor/SubSystem IDs Register
#define R_SB_ME_HIDM                0xA0
#define ICH_REG_ME_HIDM             R_SB_ME_HIDM

//----------------------------------------------------------------------------
// INTEL PCH Serial ATA Controller (D23:F0) Equates
//----------------------------------------------------------------------------
#define R_SB_SATA_DEVID             0x02    // Device ID Reg.
#define R_SB_SATA_PCICMD            0x04    // Command Register
#define R_SB_SATA_RID               0x08    // Revision ID Reg.
#define R_SB_SATA_PI                0x09    // Programming Interface Register
#define R_SB_SATA_SUB_CLASS_CODE    0x0A    // Sub Class Code Register
#define R_SB_SATA_PCMD_BAR          0x10    // Primary Command Block Base Address Register
#define R_SB_SATA_PCNL_BAR          0x14    // Primary Control Block Base Address Register
#define R_SB_SATA_SCMD_BAR          0x18    // Secondary Command Block Base Address Register
#define R_SB_SATA_SCNL_BAR          0x1C    // Secondary Control Block Base Address Register
#define R_SB_SATA_BM_BASE           0x20    // Bus Master Base Address Register
#define R_SB_SATA_ABAR              0x24    // AHCI Base Address Register
#define R_SB_SATA_SVID              0x2C    // Sub-Vendor/SubSystem IDs register
#define R_SB_SATA_INTR_LN           0x3C    // Interrupt Line Register

#define R_SB_SATA_PC                R_SATA_CFG_PC
#define R_SB_SATA_PMCS              R_SATA_CFG_PMCS
#define R_SB_SATA_MAP               R_SATA_CFG_MAP
#define R_SB_SATA_PCS               R_SATA_CFG_PCS

//----------------------------------------------------------------------------
// INTEL PCH PCI Express Root Port (D28/29:F0/1/2/3/4/5/6/7, D27:F0/1/2/3) Equates
//----------------------------------------------------------------------------
#define R_SB_PCIE_SVID              0x94    // Subsystem Vendor IDs Reg.
#define ICH_REG_PCIE_BNUM           0x018
#define ICH_REG_PCIE_PCICMD         0x004
#define ICH_REG_PCIE_SLCAP          0x054

//----------------------------------------------------------------------------
// INTEL PCH Storage and Communication Subsystem Equates
//----------------------------------------------------------------------------
#define R_SB_SCS_SVID               0x2C    // Subsystem Vendor IDs Reg.

//----------------------------------------------------------------------------
// INTEL PCH LPC Bridge / eSPI (D31:F0) Equates
//----------------------------------------------------------------------------
#define ICH_REG_LPC_VID             0x00
#define R_SB_LPC_SVID               0x2C    // Subsystem Vendor IDs Reg.

#define R_SB_LPC_IOD                R_LPC_CFG_IOD
#define R_SB_LPC_IOE                R_LPC_CFG_IOE

#define R_SB_LPC_GEN1_DEC           R_LPC_CFG_GEN1_DEC
#define R_SB_LPC_GEN2_DEC           R_LPC_CFG_GEN2_DEC
#define R_SB_LPC_GEN3_DEC           R_LPC_CFG_GEN3_DEC
#define R_SB_LPC_GEN4_DEC           R_LPC_CFG_GEN4_DEC
#define B_SB_LPC_GENX_DEC_EN        B_LPC_CFG_GENX_DEC_EN       ///**** PORTING REQUIRED ****
#define B_SB_LPC_GENX_DEC_BASE      B_LPC_CFG_GENX_DEC_IOBAR    ///**** PORTING REQUIRED ****
#define B_SB_LPC_GENX_DEC_MASK      B_LPC_CFG_GENX_DEC_IODRA    ///**** PORTING REQUIRED ****

// AmiChipsetModulePkg Template definition
#define SB_REG_GEN1_DEC             R_SB_LPC_GEN1_DEC
#define SB_REG_GEN2_DEC             R_SB_LPC_GEN2_DEC
#define SB_REG_GEN3_DEC             R_SB_LPC_GEN3_DEC
#define SB_REG_GEN4_DEC             R_SB_LPC_GEN4_DEC

//----------------------------------------------------------------------------
// INTEL PCH Primary To Sideband Bridge Controller(P2SB) (D31:F1) Equates
//----------------------------------------------------------------------------
#define R_SB_P2SB_SVID              0x2C    // Subsystem Vendor IDs Reg.

#define SB_PCR_ADDRESS(Pid, Offset) PCH_PCR_ADDRESS(Pid, Offset)

//----------------------------------------------------------------------------
// INTEL PCH Power Management Controller(PMC) (D31:F2) Equates
//----------------------------------------------------------------------------
#define R_SB_PMC_PCICMD             0x04    // PCI Command Register
#define R_SB_PMC_SVID               0x2C    // Subsystem Vendor IDs Reg.

#define B_SB_ACPI_GPE0_STS_127_96_GPIO_TIER2_SCI BIT15
#define B_SB_ACPI_GPE0_EN_127_96_GPIO_TIER2_SCI  BIT15

//----------------------------------------------------------------------------
// INTEL PCH Legacy Power Management I/O Registers
//----------------------------------------------------------------------------
#define ICH_IOREG_APMC              0xb2    // APM Control I/O Address
#define ICH_IOREG_APMS              0xb3    // APM Status I/O Address

//----------------------------------------------------------------------------
// INTEL PCH High Definition Audio Controller (D31:F3) Equates
//----------------------------------------------------------------------------
#define R_SB_HDA_COMMAND            0x04    // 
#define R_SB_HDA_HDBARL             0x10    // HD Audio Base Lower Address
#define R_SB_HDA_HDBARU             0x14    // HD Audio Base Upper Address
#define R_SB_HDA_SVID               0x2c    // Subsystem Vendor ID Reg.

//----------------------------------------------------------------------------
// INTEL PCH SMBus Controller (D31:F4) Equates             
//----------------------------------------------------------------------------
#define R_SB_SMBUS_DEVID            0x02    // Device ID Reg.
#define R_SB_SMBUS_PCICMD           0x04    // PCI Command Register
#define R_SB_SMBUS_RID              0x08    // Revision Identification Register
#define R_SB_SMBUS_MBASE0_ADDR      0x10    // SMBus Memory base 0 address register 
#define R_SB_SMBUS_MBASE1_ADDR      0x14    // SMBus Memory base 1 address register 
#define R_SB_SMBUS_BASE_ADDR        0x20    // SMBus I/O base address register
#define R_SB_SMBUS_SVID             0x2c    // SMBus System Vendor ID register
#define R_SB_SMBUS_INTR_LN          0x3c    // Interrupt Line Register
#define R_SB_SMBUS_HOST_CONFIG      0x40    // SMBUS Host Configuration register
#define R_SB_SMBUS_TCOBASE                   0x50
#define B_SB_SMBUS_TCOBASE_BAR               0x0000FFE0
#define R_SB_SMBUS_TCOCTL                    0x54
#define B_SB_SMBUS_TCOCTL_TCO_BASE_EN        BIT8
#define B_SB_SMBUS_TCOCTL_TCO_BASE_LOCK      BIT0
#define R_SB_SMBUS_80                        0x80

//----------------------------------------------------------------------------
// INTEL PCH System Management TCO I/O Registers
//----------------------------------------------------------------------------
#define TCO_IOREG_RLD               0x00    // TCO Timer Reload and Current Value
#define TCO_IOREG_DAT_IN            0x02    // TCO Data In Reg.
#define TCO_IOREG_DAT_OUT           0x03    // TCO Data Out Reg.
#define TCO_IOREG_STS1              0x04    // TCO Status 1 Reg.
#define ICH_IOREG_TCO1_STS          TCO_IOREG_STS1
#define TCO_IOREG_STS2              0x06    // TCO Status 2 Reg.
#define TCO_IOREG_CNT1              0x08    // TCO Control 1 Reg.
#define TCO_IOREG_CNT2              0x0a    // TCO Control 2 Reg.
#define TCO_IOREG_MESSAGE1          0x0c    // TCO Message 1 Reg.
#define TCO_IOREG_MESSAGE2          0x0d    // TCO Message 2 Reg.
#define TCO_IOREG_WDCNT             0x0e    // TCO Watchdog Control Reg.
#define TCO_IOREG_SWIRQ_GEN         0x10    // Software IRQ Generation Reg.
#define TCO_IOREG_TMR               0x12    // TCO Timer Initial Value Reg

//----------------------------------------------------------------------------
// INTEL PCH SPI Controller (D31:F5) Equates                (Porting Required)
//----------------------------------------------------------------------------
#define R_SB_SPI_BAR0                   R_SPI_CFG_BAR0
#define R_SB_SPI_CFG_BAR0               (SPI_BAR0_PCI_ADDRESS & 0x000000FF)
#define B_SB_SPI_BAR0_MASK              B_SPI_CFG_BAR0_MASK 
#define R_SB_SPI_SVID                   0x2C                            // Subsystem Vendor IDs Reg.
#define R_SB_SPI_BDE                    R_SPI_CFG_BDE                   // BIOS Decode Enable
#define R_SB_SPI_BC                     R_SPI_CFG_BC                    // BIOS Control

// BIOS Flash Program Registers (based on SPI_BAR0)
//
#define R_SB_SPI_HSFSC                  R_SPI_MEM_HSFSC                 // Hardware Sequencing Flash Status and Control Register(32bits)
#define B_SB_SPI_HSFSC_FSMIE            B_SPI_MEM_HSFSC_FSMIE           // Flash SPI SMI# Enable
#define B_SB_SPI_HSFSC_CYCLE_FGO        B_SPI_MEM_HSFSC_CYCLE_FGO       // Flash Cycle Go.
#define B_SB_SPI_HSFSC_FLOCKDN          B_SPI_MEM_HSFSC_FLOCKDN         // Flash Configuration Lock-Down
#define B_SB_SPI_HSFSC_FDV              B_SPI_MEM_HSFSC_FDV             // Flash Descriptor Valid, once valid software can use hareware sequencing regs
#define B_SB_SPI_HSFSC_FDOPSS           B_SPI_MEM_HSFSC_FDOPSS          // Flash Descriptor Override Pin-Strap Status
#define B_SB_SPI_HSFSC_PRR34_LOCKDN     B_SPI_MEM_HSFSC_PRR34_LOCKDN    // PRR3 PRR4 Lock-Down
#define B_SB_SPI_HSFSC_SAF_CE           B_SPI_MEM_HSFSC_SAF_CE          // SAF ctype error
#define B_SB_SPI_HSFSC_SAF_MODE_ACTIVE  B_SPI_MEM_HSFSC_SAF_MODE_ACTIVE // Indicates flash is attached either directly to the PCH via the SPI bus or EC/BMC
#define B_SB_SPI_HSFSC_SAF_LE           B_SPI_MEM_HSFSC_SAF_LE          // SAF link error
#define B_SB_SPI_HSFSC_SCIP             B_SPI_MEM_HSFSC_SCIP            // SPI cycle in progress
#define B_SB_SPI_HSFSC_SAF_DLE          B_SPI_MEM_HSFSC_SAF_DLE         // SAF Data length error
#define B_SB_SPI_HSFSC_SAF_ERROR        B_SPI_MEM_HSFSC_SAF_ERROR       // SAF Error
#define B_SB_SPI_HSFSC_AEL              B_SPI_MEM_HSFSC_AEL             // Access Error Log
#define B_SB_SPI_HSFSC_FCERR            B_SPI_MEM_HSFSC_FCERR           // Flash Cycle Error
#define B_SB_SPI_HSFSC_FDONE            B_SPI_MEM_HSFSC_FDONE           // Flash Cycle Done

#define R_SB_SPI_FRAP                   R_SPI_MEM_FRAP                  // SPI Flash Regions Access Permisions Register
#define R_SB_SPI_PR0                    R_SPI_MEM_PR0                   // Protected Region 0 Register
#define R_SB_SPI_PR1                    R_SPI_MEM_PR1                   // Protected Region 1 Register
#define R_SB_SPI_PR2                    R_SPI_MEM_PR2                   // Protected Region 2 Register
#define R_SB_SPI_PR3                    R_SPI_MEM_PR3                   // Protected Region 3 Register
#define R_SB_SPI_PR4                    R_SPI_MEM_PR4                   // Protected Region 4 Register
#define S_SB_SPI_PRX                    S_SPI_MEM_PRX                   // Protected Region X Register size
#define B_SB_SPI_PRX_WPE                B_SPI_MEM_PRX_WPE               // Write Protection Enable
#define B_SB_SPI_PRX_PRL_MASK           B_SPI_MEM_PRX_PRL_MASK          // Protected Range Limit Mask, [30:16] here represents upper limit of address [26:12]
#define N_SB_SPI_PRX_PRL                N_SPI_MEM_PRX_PRL               // Protected Range Limit bit position
#define B_SB_SPI_PRX_RPE                B_SPI_MEM_PRX_RPE               // Read Protection Enable
#define B_SB_SPI_PRX_PRB_MASK           B_SPI_MEM_PRX_PRB_MASK          // Protected Range Base Mask, [14:0] here represents base limit of address [26:12]
#define N_SB_SPI_PRX_PRB                N_SPI_MEM_PRX_PRB               // Protected Range Base bit position

#define R_SB_SPI_FDOC                   R_SPI_MEM_FDOC                  // Flash Descriptor Observability Control Register(32 bits)
#define R_SB_SPI_FDOD                   R_SPI_MEM_FDOD                  // Flash Descriptor Observability Data Register(32 bits)
#define R_SB_SPI_SFDP0_LVSCC            R_SPI_MEM_SFDP0_VSCC0           // Vendor Specific Component Capabilities Register(32 bits)
#define R_SB_SPI_SFDP1_UVSCC            R_SPI_MEM_SFDP1_VSCC1           // Vendor Specific Component Capabilities Register(32 bits)

//----------------------------------------------------------------------------
// INTEL PCH Gigabit LAN Controller (D31:F6) Equates
//----------------------------------------------------------------------------
#define R_SB_LAN_MBARA              0x10    // Memory Base Address Register A
#define R_SB_LAN_MBARB              0x14    // Memory Base Address Register B
#define R_SB_LAN_SVID               0x2C    // Subsystem Vendor ID register

//----------------------------------------------------------------------------
// INTEL PCH Trace Hub(North Peak) Controller (D31:F7) Equates
//----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// INTEL Serial IO I2C Device Controller Equates
//----------------------------------------------------------------------------
#define R_SB_SIO_I2C_SVID           0x2C    // Subsystem Vendor IDs Reg.
//----------------------------------------------------------------------------
// INTEL Serial IO UART Device Controller Equates
//----------------------------------------------------------------------------
#define R_SB_SIO_UART_SVID          0x2C    // Subsystem Vendor IDs Reg.
//----------------------------------------------------------------------------
// INTEL Serial IO GSPI Device Controller Equates
//----------------------------------------------------------------------------
#define R_SB_SIO_GSPI_SVID          0x2C    // Subsystem Vendor IDs Reg.

//----------------------------------------------------------------------------
// INTEL PCH System Management Bus I/O Space Equates
//----------------------------------------------------------------------------
#define SMB_IOREG_HST_STS        0x00   // Host Status Reg.
#define     HST_STS_HOST_BUSY        0x01    // R/WC
#define     HST_STS_INTR             0x02    // R/WC
#define     HST_STS_DEV_ERR          0x04    // R/WC
#define     HST_STS_BUS_ERR          0x08    // R/WC
#define     HST_STS_FAILED           0x10    // R/WC
#define     HST_STS_SMBALERT_STS     0x20    // R/WC
#define     HST_STS_INUSE_STS        0x40    // R/WC
#define     HST_STS_BDS              0x80    // R/WC
#define     HST_STS_ALL              0xff    // R/WC
#define     HST_STS_ERROR            0x1c    // R/WC
#define SMB_IOREG_HST_CNT        0x02   // Host Control Reg.
#define     HST_CNT_INTREN           0x01    // RW
#define     HST_CNT_KILL             0x02    // RW
#define     HST_CNT_SMB_CMD          0x1C    // RW
#define         SMB_CMD_BYTE             0x04
#define         SMB_CMD_BYTE_DATA        0x08
#define         SMB_CMD_WORD_DATA        0x0c
#define         SMB_CMD_BLOCK            0x14
#define     HST_CNT_LAST_BYTE        0x20    // RW
#define     HST_CNT_START            0x40    // RW
#define     HST_CNT_PEC_EN           0x80    // RW
#define SMB_IOREG_HST_CMD        0x03   // Host Command Reg.
#define SMB_IOREG_XMIT_SLVA      0x04   // Transmit Slave Address Reg.
#define     XMIT_SLVA_RW             0x01    // RW
#define SMB_IOREG_HST_D0         0x05   // Host Data 0
#define SMB_IOREG_HST_D1         0x06   // Host Data 1
#define SMB_IOREG_HOST_BLOCK_DB  0x07   // Host Block Data Byte Reg.
#define SMB_IOREG_PEC            0x08   // Packet Error Check Reg.
#define SMB_IOREG_RCV_SLVA       0x09   // Receive Slave Address Reg.
#define SMB_IOREG_SLV_DATA0      0x0a   // Receive Slave Data 0 Reg.
#define SMB_IOREG_SLV_DATA1      0x0b   // Receive Slave Data 1 Reg.
#define SMB_IOREG_AUX_STS        0x0c   // Auxiliary Status Reg.
#define     AUX_STS_CRC_ERR          0x01    // R/WC
#define     AUX_STS_STCO             0x02    // RO
#define SMB_IOREG_AUX_CTL        0x0d   // Auxiliary Control Reg.
#define     AUX_CTL_AAC              0x01    // R/W
#define     AUX_CTL_E32B             0x02    // R/W
#define SMB_IOREG_SMLINK_PIN_CTL 0x0e   // SMLink Pin Control Reg.
#define SMB_IOREG_SMBUS_PIN_CTL  0x0f   // SMBus Pin Control Reg.
#define SMB_IOREG_SLV_STS        0x10   // Slave Status Reg.
#define SMB_IOREG_SLV_CMD        0x11   // Slave Command Reg.
#define SMB_IOREG_NOTIFY_DADDR   0x14   // Notify Device Address Reg.
#define SMB_IOREG_NOTIFY_DLOW    0x16   // Notify Data Low Reg.
#define SMB_IOREG_NOTIFY_DHIGH   0x17   // Notify Data High Reg.

#ifndef SMBUS_NUM_RESERVED
#define SMBUS_NUM_RESERVED      21      // Number of device addresses
                                        // that are reserved by the
                                        // SMBus spec.
#endif

#define SMBUS_DEVICE_DEFAULT_ADDRESS    0xc2 >> 1
#define PREPARE_TO_ARP                  0x01
#define GET_UDID_DIRECTED               0x01
#define RESET_DEVICE_GENERAL            0x02
#define GET_UDID_GENERAL                0x03
#define ASSIGN_ADDRESS                  0x04
#define GET_UDID_DATA_LENGTH            0x11    // 16 byte UDID + 1 byte address

//----------------------------------------------------------------------------
// PSFx PCRs definitions
//----------------------------------------------------------------------------
#define R_SB_PCR_PSFX_T0_SHDW_PCIEN                 R_PCH_PSFX_PCR_T0_SHDW_PCIEN

// PSF1 PCH-LP Specific Base Address
#define R_SB_LP_PCR_PSF1_T0_SHDW_HECI1_REG_BASE     R_VER2_PCH_LP_PSF1_PCR_T0_SHDW_HECI1_REG_BASE
// PSF1 PCH-H Specific Base Address
#define R_SB_H_PCR_PSF1_T0_SHDW_HECI1_REG_BASE      R_VER2_PCH_H_PSF1_PCR_T0_SHDW_HECI1_REG_BASE

//----------------------------------------------------------------------------
// INTEL PCH Misc. I/O Registers
//----------------------------------------------------------------------------
#define KBC_IO_DATA             0x60    // Keyboard Controller Data Port
#define PORTB_IO_CNTL           0x61    // Port B control Register
#define KBC_IO_STS              0x64    // Keyboard Controller Status Port
#define RTC_IO_INDEX            0x70    // CMOS I/O Index Port
#define CMOS_IO_EXT_INDEX       0x72    // CMOS I/O Extended Index Port
#define CMOS_IO_EXT_DATA        0x73    // CMOS I/O Extended Data Port
#define CMOS_IO_INDEX_BACKDOOR  0x74    // RTC I/O Index Port (Back Door)
#define CMOS_IO_DATA_BACKDOOR   0x75    // RTC I/O Data Port (Back Door)
#define RESET_PORT              0x0CF9
#define     COLD_RESET          0x02    // Set bit 1 for cold reset.
#define     RST_CPU             0x04    // Setting this bit triggers a
                                        // reset of the CPU.
#define     FULL_RESET          0x08    // Set bit 3 for full reset.
#define IO_DELAY_PORT           0xed    // Use for I/O delay

#define ONE_SECOND              1000000 // The stall PPI is defined in 
                                        // microseconds, this should be
                                        // one second in microseconds.
#endif 
