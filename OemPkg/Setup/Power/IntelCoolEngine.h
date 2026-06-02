
#ifdef SETUP_DATA_DEFINITION
UINT8   IcePerfMode ;     // Step21. Have ported function , but have some problem , so disable it first
UINT8   IceThermalAlert ; // Step21. Have ported function , but have some problem , so disable it first
#endif

#ifndef __OEM_SETUP_POWER_ICE_H__
#define __OEM_SETUP_POWER_ICE_H__

#define VALUE_ICE_PERF_MODE_ACOUSTIC    0
#define VALUE_ICE_PERF_MODE_THERMAL     1
#define VALUE_ICE_PERF_MODE_FULL        2
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    IcePerfModeAcoustic = VALUE_ICE_PERF_MODE_ACOUSTIC,
    IcePerfModeThermal  = VALUE_ICE_PERF_MODE_THERMAL,
    IcePerfModeFull     = VALUE_ICE_PERF_MODE_FULL
} ICE_PERF_MODE ;
#endif

#define VALUE_ICE_THERMAL_ALERT_OFF     0
#define VALUE_ICE_THERMAL_ALERT_ON      1
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    IceThermalAlertOff  = VALUE_ICE_THERMAL_ALERT_OFF,
    IceThermalAlertOn   = VALUE_ICE_THERMAL_ALERT_ON
} ICE_THERMAL_ALERT ;
#endif

#endif
