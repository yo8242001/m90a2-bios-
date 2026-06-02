
#ifdef SETUP_DATA_DEFINITION
UINT8   EnhancedPwrSaveMode ; // Step2. Have ported funciont , wait for verifying
UINT8   SmartPowerOn ; // Step 2. Geogore have ported function, verified fail.
                       // it will result hang in eSPI MB, disable it first.
#endif

#ifndef __OEM_SETUP_POWER_OTHERS_H__
#define __OEM_SETUP_POWER_OTHERS_H__

#define VALUE_POWER_ENHANCED_SAVE_MODE_ON   4
#define VALUE_POWER_ENHANCED_SAVE_MODE_OFF  0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    EnhancedPowerSaveModeOn     = VALUE_POWER_ENHANCED_SAVE_MODE_ON,
    EnhancedPowerSaveModeOff    = VALUE_POWER_ENHANCED_SAVE_MODE_OFF
} ENHANCED_POWER_SAVE_MODE_SWITCH ;
#endif

#define VALUE_POWER_SMART_ON    1
#define VALUE_POWER_SMART_OFF   0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    SmartPowerOn    = VALUE_POWER_SMART_ON,
    SmartPowerOff   = VALUE_POWER_SMART_OFF
} SMART_POWER_SWITCH ;
#endif

#endif
