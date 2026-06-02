
#ifdef SETUP_DATA_DEFINITION
UINT8   OemBoardID ;
UINT8   IntelSippSupport ; // Step2. Have ported function , wait for verifying
UINT8   ActiveProtectionSystem ; // Step2. Have ported function , wait for verifying
//EIP567547 Advanced Page Setup Layout >> ++
UINT8   EnableModernStandby;
UINT8   EnableSelfHeating;
UINT8   MeFlashDescriptorOverride;
//EIP567547 Advanced Page Setup Layout << ++
// Use CRB Value, UINT8   CpuCridSupport ;
// Use CRB Value, UINT8   ChipsetCridSupport ;
// Use LEM Value, UINT8   DustShieldAlert ;
#endif

#ifndef __OEM_SETUP_ADVANCED_OTHERS_H__
#define __OEM_SETUP_ADVANCED_OTHERS_H__

#define VALUE_INTEL_SIPP_SUPPORT_ENABLED    1
#define VALUE_INTEL_SIPP_SUPPORT_DISABLED   0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    IntelSippSupportEnabled     = VALUE_INTEL_SIPP_SUPPORT_ENABLED,
    IntelSippSupportDisabled    = VALUE_INTEL_SIPP_SUPPORT_DISABLED
} INTEL_SIPP_SUPPORT_SWITCH ;
#endif

#define VALUE_ACTIVE_PROTECTION_SYSTEM_ENABLED    1
#define VALUE_ACTIVE_PROTECTION_SYSTEM_DISABLED   0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    ActiveProtectionSystemEnabled     = VALUE_ACTIVE_PROTECTION_SYSTEM_ENABLED,
    ActiveProtectionSystemDisabled    = VALUE_ACTIVE_PROTECTION_SYSTEM_DISABLED
} ACTIVE_PROTECTION_SYSTEM_SWITCH ;
#endif

#define VALUE_CPU_CRID_SUPPORT_ENABLED      1
#define VALUE_CPU_CRID_SUPPORT_DISABLED     0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    CpuCridSupportEnabled     = VALUE_CPU_CRID_SUPPORT_ENABLED,
    CpuCridSupportDisabled    = VALUE_CPU_CRID_SUPPORT_DISABLED
} CPU_CRID_SUPPORT_SWITCH ;
#endif

#define VALUE_CHIP_CRID_SUPPORT_ENABLED     1
#define VALUE_CHIP_CRID_SUPPORT_DISABLED    0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    ChipCridSupportEnabled     = VALUE_CHIP_CRID_SUPPORT_ENABLED,
    ChipCridSupportDisabled    = VALUE_CHIP_CRID_SUPPORT_DISABLED
} CHIP_CRID_SUPPORT_SWITCH ;
#endif

#define VALUE_DUST_SHIELD_ALERT_ENABLED     1
#define VALUE_DUST_SHILED_ALERT_DISABLED    0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    DustShieldSupportEnabled     = VALUE_DUST_SHIELD_ALERT_ENABLED,
    DustShieldSupportDisabled    = VALUE_DUST_SHILED_ALERT_DISABLED
} DUST_SHIELD_SUPPORT_SWITCH ;
#endif

#endif
