#ifdef SETUP_DATA_DEFINITION
UINT8   AspmSupport ; // Step1. Wait for porting function
// UINT8   PcieSlotSpeedX16 ; // Use CRB Value to replace OEM Value
// UINT8   PcieSlotSpeedX4 ; // Use CRB Value to replace OEM Value
//UINT8   PcieSlotSpeedX1[2] ; // Use CRB Value to replace OEM Value
#endif

#ifndef __OEM_SETUP_DEVICES_PCIE_H__
#define __OEM_SETUP_DEVICES_PCIE_H__

#define VALUE_PCIE_ASPM_AUTO        55
#define VALUE_PCIE_ASPM_DISABLED    0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    PcieAspmAuto = VALUE_PCIE_ASPM_AUTO ,
    PcieAspmDisabled = VALUE_PCIE_ASPM_DISABLED
};
#endif

#define VALUE_PCIE_SLOT_SPEED_AUTO  0
#define VALUE_PCIE_SLOT_SPEED_GEN1  1
#define VALUE_PCIE_SLOT_SPEED_GEN2  2
#define VALUE_PCIE_SLOT_SPEED_GEN3  3
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    PcieSlotSpeedAuto   = VALUE_PCIE_SLOT_SPEED_AUTO,
    PcieSlotSpeedGen1   = VALUE_PCIE_SLOT_SPEED_GEN1,
    PcieSlotSpeedGen2   = VALUE_PCIE_SLOT_SPEED_GEN2,
    PcieSlotSpeedGen3   = VALUE_PCIE_SLOT_SPEED_GEN3
} PCIE_SLOT_SPEED_MODE ;
#endif

#endif
