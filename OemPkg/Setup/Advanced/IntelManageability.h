
#ifdef SETUP_DATA_DEFINITION
// Use CRB Value, UINT8   IntelMeSupport ;
// Use CRB Value, UINT8   IntelMeReset ;
UINT8   IntelMebxEnter ; // Step3. Have ported function, have verified pass
UINT8   IntelSolMode ; // Step1. Wait for porting function
// Use CRB Value, UINT8   IntelUsbProv ;
#endif

#ifndef __OEM_SETUP_ADVANCED_MANAGEABILITY_SETUP_H__
#define __OEM_SETUP_ADVANCED_MANAGEABILITY_SETUP_H__

#define VALUE_INTEL_ME_ENABLED             1
#define VALUE_INTEL_ME_DISABLED            0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    IntelMeEnabled     = VALUE_INTEL_ME_ENABLED,
    IntelMeDisabled    = VALUE_INTEL_ME_DISABLED
} INTEL_ME_SWITCH ;
#endif

#define VALUE_INTEL_ME_RESET_ENABLED             1
#define VALUE_INTEL_ME_RESET_DISABLED            0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    IntelMeResetEnabled     = VALUE_INTEL_ME_RESET_ENABLED,
    IntelMeResetDisabled    = VALUE_INTEL_ME_RESET_DISABLED
} INTEL_ME_RESET_SWITCH ;
#endif

#define VALUE_INTEL_ME_ENTER_ENABLED             1
#define VALUE_INTEL_ME_ENTER_DISABLED            0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    IntelMeEnterEnabled     = VALUE_INTEL_ME_ENTER_ENABLED,
    IntelMeEnterDisabled    = VALUE_INTEL_ME_ENTER_DISABLED
} INTEL_ME_ENTER_SWITCH ;
#endif

#define VALUE_INTEL_SOL_VT100             1
#define VALUE_INTEL_SOL_VT100_8BIT        0
#define VALUE_INTEL_SOL_PC_ANSI_7BIT      2
#define VALUE_INTEL_SOL_PC_ANSI           3
#define VALUE_INTEL_SOL_VT100P            4
#define VALUE_INTEL_SOL_VT_UTF8           5
#define VALUE_INTEL_SOL_ASCII             6
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    IntelSolVt100      = VALUE_INTEL_SOL_VT100,
    IntelSolVt1008Bit  = VALUE_INTEL_SOL_VT100_8BIT,
    IntelSolPcAnsi7Bit = VALUE_INTEL_SOL_PC_ANSI_7BIT,
    IntelSolPcAnsi     = VALUE_INTEL_SOL_PC_ANSI,
    IntelSolVt100P     = VALUE_INTEL_SOL_VT100P,
    IntelSolVtUtf8     = VALUE_INTEL_SOL_VT_UTF8,
    IntelSolAscii      = VALUE_INTEL_SOL_ASCII
} INTEL_SOL_MODE ;
#endif

#define VALUE_INTEL_USB_PROV_ENABLED             1
#define VALUE_INTEL_USB_PROV_DISABLED            0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    IntelUsbProvEnabled     = VALUE_INTEL_USB_PROV_ENABLED,
    IntelUsbProvDisabled    = VALUE_INTEL_USB_PROV_DISABLED
} INTEL_USB_PROV_SWITCH ;
#endif

#endif
