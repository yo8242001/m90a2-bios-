
#ifdef SETUP_DATA_DEFINITION
// Use CRB Value, UINT8   EistSupport ;
// Use CRB Value, UINT8   HyperThreadingSupport ;
// Use CRB Value, UINT8   CoreMultiSupport ;
// Use CRB Value, UINT8   ExecDisBitSupport ;
// Use CRB Value, UINT8   VirturalTechSupport ;
// Use CRB Value, UINT8   VtdSupport ;
// Use CRB Value, UINT8   TxtSupport ;
// Use CRB Value, UINT8   EnhancedC1Support ;
// Use CRB Value, UINT8   CstateMode ;
// Use CRB Value, UINT8   TurboModeSupport ;
#endif

#ifndef __OEM_SETUP_ADVANCED_CPU_SETUP_H__
#define __OEM_SETUP_ADVANCED_CPU_SETUP_H__

#define VALUE_EIST_ENABLED             1
#define VALUE_EIST_DISABLED            0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    EistEnabled     = VALUE_EIST_ENABLED,
    EistDisabled    = VALUE_EIST_DISABLED
} ESIT_SUPPORT_SWITCH ;
#endif

#define VALUE_INTEL_HT_ENABLED             1
#define VALUE_INTEL_HT_DISABLED            0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    IntelHtEnabled     = VALUE_INTEL_HT_ENABLED,
    IntelHtDisabled    = VALUE_INTEL_HT_DISABLED
} INTEL_HT_SWITCH ;
#endif

#define VALUE_CORE_MULTI_ENABLED             0
#define VALUE_CORE_MULTI_DISABLED            1
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    CoreMultiEnabled     = VALUE_CORE_MULTI_ENABLED,
    CoreMultiDisabled    = VALUE_CORE_MULTI_DISABLED
} CORE_MULTI_SWITCH ;
#endif

#define VALUE_EXEC_DIS_BIT_ENABLED             1
#define VALUE_EXEC_DIS_BIT_DISABLED            0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    ExecDisBitEnabled     = VALUE_EXEC_DIS_BIT_ENABLED,
    ExecDisBitDisabled    = VALUE_EXEC_DIS_BIT_DISABLED
} EXEC_DIS_BIT_SWITCH ;
#endif

#define VALUE_INTEL_VT_ENABLED             1
#define VALUE_INTEL_VT_DISABLED            0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    IntelVtEnabled     = VALUE_INTEL_VT_ENABLED,
    IntelVtDisabled    = VALUE_INTEL_VT_DISABLED
} INTEL_VT_SWITCH ;
#endif

#define VALUE_INTEL_VTD_ENABLED             1
#define VALUE_INTEL_VTD_DISABLED            0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    IntelVtdEnabled     = VALUE_INTEL_VTD_ENABLED,
    IntelVtdDisabled    = VALUE_INTEL_VTD_DISABLED
} INTEL_VTD_SWITCH ;
#endif

#define VALUE_INTEL_TXT_ENABLED             1
#define VALUE_INTEL_TXT_DISABLED            0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    IntelTxtEnabled     = VALUE_INTEL_TXT_ENABLED,
    IntelTxtDisabled    = VALUE_INTEL_TXT_DISABLED
} INTEL_TXT_SWITCH ;
#endif

#define VALUE_INTEL_C1E_ENABLED             1
#define VALUE_INTEL_C1E_DISABLED            0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    IntelC1eEnabled     = VALUE_INTEL_C1E_ENABLED,
    IntelC1eDisabled    = VALUE_INTEL_C1E_DISABLED
} INTEL_C1E_SWITCH ;
#endif

#define VALUE_INTEL_CSTATE_C1               0
#define VALUE_INTEL_CSTATE_C1C3             2
#define VALUE_INTEL_CSTATE_C1C3C6           3
#define VALUE_INTEL_CSTATE_C1C3C6C7         5
#define VALUE_INTEL_CSTATE_C1C3C6C7C8       6
#define VALUE_INTEL_CSTATE_C1C3C6C7C8C10    8
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    IntelCstateC1               = VALUE_INTEL_CSTATE_C1,
    IntelCstateC1C3             = VALUE_INTEL_CSTATE_C1C3,
    IntelCstateC1C3C6           = VALUE_INTEL_CSTATE_C1C3C6,
    IntelCstateC1C3C6C7         = VALUE_INTEL_CSTATE_C1C3C6C7,
    IntelCstateC1C3C6C7C8       = VALUE_INTEL_CSTATE_C1C3C6C7C8,
    IntelCstateC1C3C6C7C8C10    = VALUE_INTEL_CSTATE_C1C3C6C7C8C10
} INTEL_CSTATE_MODE ;
#endif

#define VALUE_TURBO_MODE_ENABLED             1
#define VALUE_TURBO_MODE_DISABLED            0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    TurboModeEnabled     = VALUE_TURBO_MODE_ENABLED,
    TurboModeDisabled    = VALUE_TURBO_MODE_DISABLED
} TURBO_MODE_SWITCH ;
#endif

#endif
