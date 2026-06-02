
#ifdef SETUP_DATA_DEFINITION
// Use CRB Value, UINT8   IntelSgxCtrl ;
UINT8   ChangeOwnerEpoch ; // Step2. Have ported function, wait for verifying function
#endif

#ifndef __OEM_SETUP_ADVANCED_INTEL_SGX_H__
#define __OEM_SETUP_ADVANCED_INTEL_SGX_H__

#define VALUE_INTEL_SGX_ENABLED             1
#define VALUE_INTEL_SGX_DISABLED            0
#define VALUE_INTEL_SGX_SOFT_CONTROLLED     2
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    IntelSgxEnabled     = VALUE_INTEL_SGX_ENABLED,
    IntelSgxDisabled    = VALUE_INTEL_SGX_DISABLED,
    IntelSgxSoftCtrl    = VALUE_INTEL_SGX_SOFT_CONTROLLED
} INTEL_SGX_SWITCH ;
#endif

#endif
