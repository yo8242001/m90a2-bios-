
#ifdef SETUP_DATA_DEFINITION
// Use CRB Value, UINT8   SataCtrl ;
// Use CRB Value, UINT8   SataDrive[4] ;
// Use CRB Value, UINT8   SataDriveHotPlug ;
// Use CRB Value, UINT8   SataConfigMode ;
UINT8   SataRstCtrl ; // Step1. Wait for Porting function
UINT8   OemSataMode;
// Use LEM Value, UINT8   SataHddPreDelay ; 
#endif

#ifndef __OEM_SETUP_DEVICES_ATA_H__
#define __OEM_SETUP_DEVICES_ATA_H__

#define VALUE_SATA_DISABLED  0
#define VALUE_SATA_ENABLED   1
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
        SataDisabled  = VALUE_SATA_DISABLED,
        SataEnabled   = VALUE_SATA_ENABLED
} SATA_SWITCH ;
#endif

#define VALUE_SATA_CONFIG_MODE_AHCI      0
#define VALUE_SATA_CONFIG_MODE_OPTANE    1
#define VALUE_SATA_CONFIG_MODE_RAID      2
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
        SataConfigModeAhci      = VALUE_SATA_CONFIG_MODE_AHCI,
        SataConfigModeOptane    = VALUE_SATA_CONFIG_MODE_OPTANE,
        SataConfigModeRaid      = VALUE_SATA_CONFIG_MODE_RAID
}   SATA_CONFIG_MODE ;
#endif

#define VALUE_SATA_RST_SWITCH_ON     0
#define VALUE_SATA_RST_SWITCH_OFF    1
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
        SataRstSwitchOn     = VALUE_SATA_RST_SWITCH_ON,
        SataRstSwitchOff    = VALUE_SATA_RST_SWITCH_OFF
}   SATA_RST_SWITCH ;
#endif

#define VALUE_SATA_HDD_PRE_DELAY_DISABLED     0
#define VALUE_SATA_HDD_PRE_DELAY_3S           3
#define VALUE_SATA_HDD_PRE_DELAY_6S           6
#define VALUE_SATA_HDD_PRE_DELAY_9S           9
#define VALUE_SATA_HDD_PRE_DELAY_12S          12
#define VALUE_SATA_HDD_PRE_DELAY_15S          15
#define VALUE_SATA_HDD_PRE_DELAY_21S          21
#define VALUE_SATA_HDD_PRE_DELAY_30S          30
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum    {
        SataHddPreDelayDisabled     = VALUE_SATA_HDD_PRE_DELAY_DISABLED,
        SataHddPreDelay3S           = VALUE_SATA_HDD_PRE_DELAY_3S,
        SataHddPreDelay6S           = VALUE_SATA_HDD_PRE_DELAY_6S,
        SataHddPreDelay9S           = VALUE_SATA_HDD_PRE_DELAY_9S,
        SataHddPreDelay12S          = VALUE_SATA_HDD_PRE_DELAY_12S,
        SataHddPreDelay15S          = VALUE_SATA_HDD_PRE_DELAY_15S,
        SataHddPreDelay21S          = VALUE_SATA_HDD_PRE_DELAY_21S,
        SataHddPreDelay30S          = VALUE_SATA_HDD_PRE_DELAY_30S
}   SATA_HDD_PRE_DELAY ;
#endif

#endif
