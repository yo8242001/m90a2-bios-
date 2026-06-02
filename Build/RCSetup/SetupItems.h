
//
// Definitions
//
#ifndef MAX_CUSTOM_P_STATES
#define MAX_CUSTOM_P_STATES 40
#endif // MAX_CUSTOM_P_STATES
#ifndef MAX_16_CUSTOM_P_STATES
#define MAX_16_CUSTOM_P_STATES 16
#endif // MAX_16_CUSTOM_P_STATES

#define MAX_IIO_PCI_EXPRESS_ROOT_PORTS    4
#define MAX_PCI_ROOT_BRIDGES              1
#define SATA_MODE_AHCI                    0
#define SATA_MODE_RAID                    1
#define SATA_TEST_MODE_ENABLE             1
#define NON_CS_DEVICES                    9
#define I2C0_SENSOR_DEVICES               7
#define I2C1_SENSOR_DEVICES               13
#define SERIAL_IO_I2C0                    0x0
#define SERIAL_IO_I2C1                    0x1
#define SERIAL_IO_I2C2                    0x2
#define SERIAL_IO_I2C3                    0x3
#define SERIAL_IO_I2C4                    0x4
#define SERIAL_IO_I2C5                    0x5
#define SERIAL_IO_I2C6                    0x6
#define SERIAL_IO_I2C7                    0x7

#define SERIAL_IO_SPI0                    0x0
#define SERIAL_IO_SPI1                    0x1
#define SERIAL_IO_SPI2                    0x2
#define SERIAL_IO_SPI3                    0x3
#define SERIAL_IO_SPI4                    0x4
#define SERIAL_IO_SPI5                    0x5
#define SERIAL_IO_SPI6                    0x6

#define SERIAL_IO_UART0                   0x0
#define SERIAL_IO_UART1                   0x1
#define SERIAL_IO_UART2                   0x2
#define SERIAL_IO_UART3                   0x3
#define SERIAL_IO_UART4                   0x4
#define SERIAL_IO_UART5                   0x5
#define SERIAL_IO_UART6                   0x6

//
// This is 8 Bits Map of I2C Devices for combined use in BoardConfigPatchTable.h and in PchSetup.hfr
//
#define SERIAL_IO_I2C_TOUCHPAD            0x1
#define SERIAL_IO_I2C_TOUCHPANEL          0x2
#define SERIAL_IO_I2C_UCMC                0x4 // PD01
#define SERIAL_IO_I2C_PD02                0x8 // PD02
//#define 5TH_SERIAL_IO_I2C_DEVICE       0x10
//#define 6TH_SERIAL_IO_I2C_DEVICE       0x20
//#define 7TH_SERIAL_IO_I2C_DEVICE       0x40
//#define 8TH_SERIAL_IO_I2C_DEVICE       0x80

//
// This is 8 Bits Map of SPI Devices for combined use in BoardConfigPatchTable.h and in PchSetup.hfr
//
#define SERIAL_IO_SPI_FINGERPRINT         0x1
//#define 2nd_SERIAL_IO_SPI_DEVICE       0x02
//#define 3rd_SERIAL_IO_SPI_DEVICE       0x04
//#define 4TH_SERIAL_IO_SPI_DEVICE       0x08
//#define 5TH_SERIAL_IO_SPI_DEVICE       0x10
//#define 6TH_SERIAL_IO_SPI_DEVICE       0x20
//#define 7TH_SERIAL_IO_SPI_DEVICE       0x40
//#define 8TH_SERIAL_IO_SPI_DEVICE       0x80

#define HDAUDIO_FEATURES                    9
#define HDAUDIO_PP_MODULES                  32
#define HDAUDIO_DMIC_CLOCK_SELECT_BOTH      0
#define HDAUDIO_DMIC_CLOCK_SELECT_CLKA      1
#define HDAUDIO_DMIC_CLOCK_SELECT_CLKB      2

#define GUID_CHARS_NUMBER                   37 // 36 GUID chars + null termination
#define FIVR_RAIL_S0IX_SX_STATES_MAX       5  // Number of availabe S0ix/Sx policy bits in FIVR Rail configuration
#define FIVR_RAIL_EXT_VOLTAGE_STATES_MAX   4  // Number of supported voltage settings for FIVR Rail configuration

#define SETUP_MAX_USB2_PORTS              16
#define SETUP_MAX_USB3_PORTS              10

#define OPROM_EFI                         1
#define OPROM_LEGACY                      0

#define MIPICAM_I2C_DEVICES_COUNT         12
#define MIPICAM_GPIO_COUNT                4
#define MIPICAM_MODULE_NAME_LENGTH        16
#define MIPICAM_HID_LENGTH                9
#define DTBT_CONTROLLER_SUPPORTED         2
#define ITBT_ROOT_PORTS_SUPPORTED         6
#define ITBT_HOST_DMA_SUPPORTED           3
#define CPU_FM_TGL_ULT_ULX 0x000006C0
#define CPU_FM_RKL_DT_HALO 0x00000670
#define CPU_FM_RKL_ULT_ULX 0x00000680
#define CPU_FM_CML_DT_HALO 0x00000650

#define IBECC_REGIONS_MAX                 8

//
// Max number of VF point offset
//
#ifndef CPU_OC_MAX_VF_POINTS
#define CPU_OC_MAX_VF_POINTS   0xF
#endif

//
// Max number of cores
//
#ifndef CPU_MAX_10CORES
#define CPU_MAX_10CORES   10
#endif

#ifndef TURBO_RATIO_LIMIT_ARRAY_SIZE
#define TURBO_RATIO_LIMIT_ARRAY_SIZE 8
#endif

//
// Number of Voltage regulator
//
#define MAX_NUM_VR_INDEX 0x4

#ifdef SETUP_DATA_DEFINITION
//
// Intel Setup items
//
  UINT8   StartOfSetupData;
  UINT8   Revision;
  UINT8   FirmwareConfiguration;
  UINT8   PciExpNative;
  UINT8   NativeAspmEnable;
  UINT8   PtidSupport;
  // AcpiDebug Setup Options
  UINT8   AcpiDebug;
  UINT32  AcpiDebugAddress;
  UINT8   PciDelayOptimizationEcr;
  // S5 RTC wakeup setup options
  UINT8   WakeOnRTCS5;
  UINT8   PeciAccessMethod;
  UINT8   LowPowerS0Idle;
  UINT8   PepCpu;
  UINT8   PepGfx;
  UINT8   PepSataContraints;
  UINT8   PepUart;
  UINT8   PepI2c0;
  UINT8   PepI2c1;
  UINT8   PepI2c2;
  UINT8   PepI2c3;
  UINT8   PepI2c4;
  UINT8   PepI2c5;
  UINT8   PepSpi;
  UINT8   PepXhci;
  UINT8   PepAudio;
  UINT8   PepEmmc;
  UINT8   PepSdxc;
  UINT8   PepGna;
  UINT8   PepCsme;
  UINT8   PepGbe;
  UINT8   PepThc0;
  UINT8   PepThc1;
  UINT8   PepTcss;
  UINT8   CSNotifyEC;
  UINT8   CSDebugLightEC;
  UINT8   EcLowPowerMode;
  UINT8   EcDebugLed;
  UINT8   ECBaseCsPwrPolicy;
  UINT8   SensorStandby;
  UINT8   PL1LimitCS;
  UINT16  PL1LimitCSValue;
  UINT8   TenSecondPowerButtonSupport;
  UINT8   TenSecondPowerButtonEnable;
  UINT8   LpitResidencyCounter;
  UINT8   IrmtConfiguration;
  // Reading SSDT table from file
  UINT8   LoadSSDTFromFile;
  //
  // On Screen Branding
  //
  UINT16  OperatingSystem;
  UINT16  OemBadgingBrand;
  UINT8   BootFirstToShell;

  UINT8   SensorHubType;
  UINT8   DebugUsbUartSupport;
  UINT8   DebugUsbUart;
  UINT8   EfiNetworkSupport;
  UINT8   Reserved; // Get rid of "EnableClockSpreadSpec"
  UINT8   UsbSensorHub;

  UINT8   HddAcousticPowerManagement;
  UINT8   HddAcousticMode;

  //
  // Recovery Configuration
  //
  UINT8   IsRecoveryJumper;

  //
  // MipiCam sensor configuration menu
  //
  UINT8   MipiCam_ControlLogic0;             // None/discrete/PMIC
  UINT8   MipiCam_ControlLogic1;             // None/discrete/PMIC
  UINT8   MipiCam_ControlLogic2;             // None/discrete/PMIC
  UINT8   MipiCam_ControlLogic3;             // None/discrete/PMIC
  UINT8   MipiCam_ControlLogic4;             // None/discrete/PMIC
  UINT8   MipiCam_ControlLogic5;             // None/discrete/PMIC

  UINT8   MipiCam_Link0;                     // Enabled / Disabled
  UINT8   MipiCam_Link1;                     // Enabled / Disabled
  UINT8   MipiCam_Link2;                     // Enabled / Disabled
  UINT8   MipiCam_Link3;                     // Enabled / Disabled
  UINT8   MipiCam_Link4;                     // Enabled / Disabled
  UINT8   MipiCam_Link5;                     // Enabled / Disabled

  UINT8   MipiCam4Enable;                    // Enable 5th camera
  UINT8   MipiCam5Enable;                    // Enable 6th camera

  UINT8   MipiCam_LanesClkDiv;

  UINT8   MipiCam_ControlLogic0_Type;
  UINT8   MipiCam_ControlLogic0_CrdVersion;
  UINT32  MipiCam_ControlLogic0_InputClock;
  UINT8   MipiCam_ControlLogic0_PchClockSource;
  UINT8   MipiCam_ControlLogic0_GpioPinsEnabled;
  UINT8   MipiCam_ControlLogic0_I2cChannel;
  UINT16  MipiCam_ControlLogic0_I2cAddress;
  UINT8   MipiCam_ControlLogic0_Pld;
  UINT8   MipiCam_ControlLogic0_Wled1FlashMaxCurrent;
  UINT8   MipiCam_ControlLogic0_Wled1TorchMaxCurrent;
  UINT8   MipiCam_ControlLogic0_Wled2FlashMaxCurrent;
  UINT8   MipiCam_ControlLogic0_Wled2TorchMaxCurrent;
  UINT8   MipiCam_ControlLogic0_SubPlatformId;
  UINT8   MipiCam_ControlLogic0_Wled1Type;
  UINT8   MipiCam_ControlLogic0_Wled2Type;
  UINT8   MipiCam_ControlLogic0_GpioGroupPadNumber[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic0_GpioGroupNumber[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic0_GpioFunction[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic0_GpioActiveValue[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic0_GpioInitialValue[MIPICAM_GPIO_COUNT];

  UINT8   MipiCam_ControlLogic1_Type;
  UINT8   MipiCam_ControlLogic1_CrdVersion;
  UINT32  MipiCam_ControlLogic1_InputClock;
  UINT8   MipiCam_ControlLogic1_PchClockSource;
  UINT8   MipiCam_ControlLogic1_GpioPinsEnabled;
  UINT8   MipiCam_ControlLogic1_I2cChannel;
  UINT16  MipiCam_ControlLogic1_I2cAddress;
  UINT8   MipiCam_ControlLogic1_Pld;
  UINT8   MipiCam_ControlLogic1_Wled1FlashMaxCurrent;
  UINT8   MipiCam_ControlLogic1_Wled1TorchMaxCurrent;
  UINT8   MipiCam_ControlLogic1_Wled2FlashMaxCurrent;
  UINT8   MipiCam_ControlLogic1_Wled2TorchMaxCurrent;
  UINT8   MipiCam_ControlLogic1_SubPlatformId;
  UINT8   MipiCam_ControlLogic1_Wled1Type;
  UINT8   MipiCam_ControlLogic1_Wled2Type;
  UINT8   MipiCam_ControlLogic1_GpioGroupPadNumber[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic1_GpioGroupNumber[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic1_GpioFunction[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic1_GpioActiveValue[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic1_GpioInitialValue[MIPICAM_GPIO_COUNT];

  UINT8   MipiCam_ControlLogic2_Type;
  UINT8   MipiCam_ControlLogic2_CrdVersion;
  UINT32  MipiCam_ControlLogic2_InputClock;
  UINT8   MipiCam_ControlLogic2_PchClockSource;
  UINT8   MipiCam_ControlLogic2_GpioPinsEnabled;
  UINT8   MipiCam_ControlLogic2_I2cChannel;
  UINT16  MipiCam_ControlLogic2_I2cAddress;
  UINT8   MipiCam_ControlLogic2_Pld;
  UINT8   MipiCam_ControlLogic2_Wled1FlashMaxCurrent;
  UINT8   MipiCam_ControlLogic2_Wled1TorchMaxCurrent;
  UINT8   MipiCam_ControlLogic2_Wled2FlashMaxCurrent;
  UINT8   MipiCam_ControlLogic2_Wled2TorchMaxCurrent;
  UINT8   MipiCam_ControlLogic2_SubPlatformId;
  UINT8   MipiCam_ControlLogic2_Wled1Type;
  UINT8   MipiCam_ControlLogic2_Wled2Type;
  UINT8   MipiCam_ControlLogic2_GpioGroupPadNumber[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic2_GpioGroupNumber[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic2_GpioFunction[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic2_GpioActiveValue[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic2_GpioInitialValue[MIPICAM_GPIO_COUNT];

  UINT8   MipiCam_ControlLogic3_Type;
  UINT8   MipiCam_ControlLogic3_CrdVersion;
  UINT32  MipiCam_ControlLogic3_InputClock;
  UINT8   MipiCam_ControlLogic3_PchClockSource;
  UINT8   MipiCam_ControlLogic3_GpioPinsEnabled;
  UINT8   MipiCam_ControlLogic3_I2cChannel;
  UINT16  MipiCam_ControlLogic3_I2cAddress;
  UINT8   MipiCam_ControlLogic3_Pld;
  UINT8   MipiCam_ControlLogic3_Wled1FlashMaxCurrent;
  UINT8   MipiCam_ControlLogic3_Wled1TorchMaxCurrent;
  UINT8   MipiCam_ControlLogic3_Wled2FlashMaxCurrent;
  UINT8   MipiCam_ControlLogic3_Wled2TorchMaxCurrent;
  UINT8   MipiCam_ControlLogic3_SubPlatformId;
  UINT8   MipiCam_ControlLogic3_Wled1Type;
  UINT8   MipiCam_ControlLogic3_Wled2Type;
  UINT8   MipiCam_ControlLogic3_GpioGroupPadNumber[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic3_GpioGroupNumber[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic3_GpioFunction[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic3_GpioActiveValue[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic3_GpioInitialValue[MIPICAM_GPIO_COUNT];

  UINT8   MipiCam_ControlLogic4_Type;
  UINT8   MipiCam_ControlLogic4_CrdVersion;
  UINT32  MipiCam_ControlLogic4_InputClock;
  UINT8   MipiCam_ControlLogic4_PchClockSource;
  UINT8   MipiCam_ControlLogic4_GpioPinsEnabled;
  UINT8   MipiCam_ControlLogic4_I2cChannel;
  UINT16  MipiCam_ControlLogic4_I2cAddress;
  UINT8   MipiCam_ControlLogic4_Pld;
  UINT8   MipiCam_ControlLogic4_Wled1FlashMaxCurrent;
  UINT8   MipiCam_ControlLogic4_Wled1TorchMaxCurrent;
  UINT8   MipiCam_ControlLogic4_Wled2FlashMaxCurrent;
  UINT8   MipiCam_ControlLogic4_Wled2TorchMaxCurrent;
  UINT8   MipiCam_ControlLogic4_SubPlatformId;
  UINT8   MipiCam_ControlLogic4_Wled1Type;
  UINT8   MipiCam_ControlLogic4_Wled2Type;
  UINT8   MipiCam_ControlLogic4_GpioGroupPadNumber[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic4_GpioGroupNumber[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic4_GpioFunction[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic4_GpioActiveValue[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic4_GpioInitialValue[MIPICAM_GPIO_COUNT];

  UINT8   MipiCam_ControlLogic5_Type;
  UINT8   MipiCam_ControlLogic5_CrdVersion;
  UINT32  MipiCam_ControlLogic5_InputClock;
  UINT8   MipiCam_ControlLogic5_PchClockSource;
  UINT8   MipiCam_ControlLogic5_GpioPinsEnabled;
  UINT8   MipiCam_ControlLogic5_I2cChannel;
  UINT16  MipiCam_ControlLogic5_I2cAddress;
  UINT8   MipiCam_ControlLogic5_Pld;
  UINT8   MipiCam_ControlLogic5_Wled1FlashMaxCurrent;
  UINT8   MipiCam_ControlLogic5_Wled1TorchMaxCurrent;
  UINT8   MipiCam_ControlLogic5_Wled2FlashMaxCurrent;
  UINT8   MipiCam_ControlLogic5_Wled2TorchMaxCurrent;
  UINT8   MipiCam_ControlLogic5_SubPlatformId;
  UINT8   MipiCam_ControlLogic5_Wled1Type;
  UINT8   MipiCam_ControlLogic5_Wled2Type;
  UINT8   MipiCam_ControlLogic5_GpioGroupPadNumber[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic5_GpioGroupNumber[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic5_GpioFunction[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic5_GpioActiveValue[MIPICAM_GPIO_COUNT];
  UINT8   MipiCam_ControlLogic5_GpioInitialValue[MIPICAM_GPIO_COUNT];

  UINT8   MipiCam_Link0_SensorModel;         // IMX135 / OV5693 / IMX179 / OV8858 / OV2740-IVCAM / IMX208 / OV9728 / IMX188 / User0
  UINT16  MipiCam_Link0_UserHid[MIPICAM_HID_LENGTH];
  UINT8   MipiCam_Link0_CameraPhysicalLocation;
  UINT16  MipiCam_Link0_ModuleName[MIPICAM_MODULE_NAME_LENGTH];
  UINT8   MipiCam_Link0_I2cDevicesEnabled;   // number of I2C devices defined for this link
  UINT8   MipiCam_Link0_I2cChannel;
  UINT16  MipiCam_Link0_I2cAddress[MIPICAM_I2C_DEVICES_COUNT];
  UINT8   MipiCam_Link0_I2cDeviceType[MIPICAM_I2C_DEVICES_COUNT];
  UINT8   MipiCam_Link0_DriverData_Version;
  UINT8   MipiCam_Link0_DriverData_CrdVersion;
  UINT8   MipiCam_Link0_DriverData_LinkUsed;
  UINT8   MipiCam_Link0_DriverData_LaneUsed;
  UINT8   MipiCam_Link0_DriverData_EepromType;
  UINT8   MipiCam_Link0_DriverData_VcmType;
  UINT8   MipiCam_Link0_DriverData_CustomData[4];
  UINT32  MipiCam_Link0_DriverData_Mclk;
  UINT8   MipiCam_Link0_DriverData_ControlLogic;
  UINT8   MipiCam_Link0_DriverData_FlashSupport;
  UINT8   MipiCam_Link0_DriverData_PrivacyLed;
  UINT8   MipiCam_Link0_DriverData_Degree;
  UINT8   MipiCam_Link0_DriverData_PmicPosition;
  UINT8   MipiCam_Link0_DriverData_VoltageRail;
  UINT8   MipiCam_Link0_DriverData_PprValue;
  UINT8   MipiCam_Link0_DriverData_PprUnit;
  UINT8   MipiCam_Link0_FlashDriverSelection;

  UINT8   MipiCam_Link1_SensorModel;         // IMX135 / OV5693 / IMX179 / OV8858 / OV2740-IVCAM / IMX208 / OV9728 / IMX188 / User1
  UINT16  MipiCam_Link1_UserHid[MIPICAM_HID_LENGTH];
  UINT8   MipiCam_Link1_CameraPhysicalLocation;
  UINT16  MipiCam_Link1_ModuleName[MIPICAM_MODULE_NAME_LENGTH];
  UINT8   MipiCam_Link1_I2cDevicesEnabled;   // number of I2C devices defined for this link
  UINT8   MipiCam_Link1_I2cChannel;
  UINT16  MipiCam_Link1_I2cAddress[MIPICAM_I2C_DEVICES_COUNT];
  UINT8   MipiCam_Link1_I2cDeviceType[MIPICAM_I2C_DEVICES_COUNT];
  UINT8   MipiCam_Link1_DriverData_Version;
  UINT8   MipiCam_Link1_DriverData_LinkUsed;
  UINT8   MipiCam_Link1_DriverData_CrdVersion;
  UINT8   MipiCam_Link1_DriverData_LaneUsed;
  UINT8   MipiCam_Link1_DriverData_EepromType;
  UINT8   MipiCam_Link1_DriverData_VcmType;
  UINT8   MipiCam_Link1_DriverData_CustomData[4];
  UINT32  MipiCam_Link1_DriverData_Mclk;
  UINT8   MipiCam_Link1_DriverData_ControlLogic;
  UINT8   MipiCam_Link1_DriverData_FlashSupport;
  UINT8   MipiCam_Link1_DriverData_PrivacyLed;
  UINT8   MipiCam_Link1_DriverData_Degree;
  UINT8   MipiCam_Link1_DriverData_PmicPosition;
  UINT8   MipiCam_Link1_DriverData_VoltageRail;
  UINT8   MipiCam_Link1_DriverData_PprValue;
  UINT8   MipiCam_Link1_DriverData_PprUnit;
  UINT8   MipiCam_Link1_FlashDriverSelection;

  UINT8   MipiCam_Link2_SensorModel;         // IMX135 / OV5693 / IMX179 / OV8858 / OV2740-IVCAM / IMX208 / OV9728 / IMX188 / User2
  UINT16  MipiCam_Link2_UserHid[MIPICAM_HID_LENGTH];
  UINT8   MipiCam_Link2_CameraPhysicalLocation;
  UINT16  MipiCam_Link2_ModuleName[MIPICAM_MODULE_NAME_LENGTH];
  UINT8   MipiCam_Link2_I2cDevicesEnabled;   // number of I2C devices defined for this link
  UINT8   MipiCam_Link2_I2cChannel;
  UINT16  MipiCam_Link2_I2cAddress[MIPICAM_I2C_DEVICES_COUNT];
  UINT8   MipiCam_Link2_I2cDeviceType[MIPICAM_I2C_DEVICES_COUNT];
  UINT8   MipiCam_Link2_DriverData_Version;
  UINT8   MipiCam_Link2_DriverData_CrdVersion;
  UINT8   MipiCam_Link2_DriverData_LinkUsed;
  UINT8   MipiCam_Link2_DriverData_LaneUsed;
  UINT8   MipiCam_Link2_DriverData_EepromType;
  UINT8   MipiCam_Link2_DriverData_VcmType;
  UINT8   MipiCam_Link2_DriverData_CustomData[4];
  UINT32  MipiCam_Link2_DriverData_Mclk;
  UINT8   MipiCam_Link2_DriverData_ControlLogic;
  UINT8   MipiCam_Link2_DriverData_FlashSupport;
  UINT8   MipiCam_Link2_DriverData_PrivacyLed;
  UINT8   MipiCam_Link2_DriverData_Degree;
  UINT8   MipiCam_Link2_DriverData_PmicPosition;
  UINT8   MipiCam_Link2_DriverData_VoltageRail;
  UINT8   MipiCam_Link2_DriverData_PprValue;
  UINT8   MipiCam_Link2_DriverData_PprUnit;
  UINT8   MipiCam_Link2_FlashDriverSelection;

  UINT8   MipiCam_Link3_SensorModel;         // IMX135 / OV5693 / IMX179 / OV8858 / OV2740-IVCAM / IMX208 / OV9728 / IMX188 / User3
  UINT16  MipiCam_Link3_UserHid[MIPICAM_HID_LENGTH];
  UINT8   MipiCam_Link3_CameraPhysicalLocation;
  UINT16  MipiCam_Link3_ModuleName[MIPICAM_MODULE_NAME_LENGTH];
  UINT8   MipiCam_Link3_I2cDevicesEnabled;   // number of I2C devices defined for this link
  UINT8   MipiCam_Link3_I2cChannel;
  UINT16  MipiCam_Link3_I2cAddress[MIPICAM_I2C_DEVICES_COUNT];
  UINT8   MipiCam_Link3_I2cDeviceType[MIPICAM_I2C_DEVICES_COUNT];
  UINT8   MipiCam_Link3_DriverData_Version;
  UINT8   MipiCam_Link3_DriverData_CrdVersion;
  UINT8   MipiCam_Link3_DriverData_LinkUsed;
  UINT8   MipiCam_Link3_DriverData_LaneUsed;
  UINT8   MipiCam_Link3_DriverData_EepromType;
  UINT8   MipiCam_Link3_DriverData_VcmType;
  UINT8   MipiCam_Link3_DriverData_CustomData[4];
  UINT32  MipiCam_Link3_DriverData_Mclk;
  UINT8   MipiCam_Link3_DriverData_ControlLogic;
  UINT8   MipiCam_Link3_DriverData_FlashSupport;
  UINT8   MipiCam_Link3_DriverData_PrivacyLed;
  UINT8   MipiCam_Link3_DriverData_Degree;
  UINT8   MipiCam_Link3_DriverData_PmicPosition;
  UINT8   MipiCam_Link3_DriverData_VoltageRail;
  UINT8   MipiCam_Link3_DriverData_PprValue;
  UINT8   MipiCam_Link3_DriverData_PprUnit;
  UINT8   MipiCam_Link3_FlashDriverSelection;

  UINT8   MipiCam_Link4_SensorModel;         // IMX135 / OV5693 / IMX179 / OV8858 / OV2740-IVCAM / IMX208 / OV9728 / IMX188 / User3
  UINT16  MipiCam_Link4_UserHid[MIPICAM_HID_LENGTH];
  UINT8   MipiCam_Link4_CameraPhysicalLocation;
  UINT16  MipiCam_Link4_ModuleName[MIPICAM_MODULE_NAME_LENGTH];
  UINT8   MipiCam_Link4_I2cDevicesEnabled;   // number of I2C devices defined for this link
  UINT8   MipiCam_Link4_I2cChannel;
  UINT16  MipiCam_Link4_I2cAddress[MIPICAM_I2C_DEVICES_COUNT];
  UINT8   MipiCam_Link4_I2cDeviceType[MIPICAM_I2C_DEVICES_COUNT];
  UINT8   MipiCam_Link4_DriverData_Version;
  UINT8   MipiCam_Link4_DriverData_CrdVersion;
  UINT8   MipiCam_Link4_DriverData_LinkUsed;
  UINT8   MipiCam_Link4_DriverData_LaneUsed;
  UINT8   MipiCam_Link4_DriverData_EepromType;
  UINT8   MipiCam_Link4_DriverData_VcmType;
  UINT8   MipiCam_Link4_DriverData_CustomData[4];
  UINT32  MipiCam_Link4_DriverData_Mclk;
  UINT8   MipiCam_Link4_DriverData_ControlLogic;
  UINT8   MipiCam_Link4_DriverData_FlashSupport;
  UINT8   MipiCam_Link4_DriverData_PrivacyLed;
  UINT8   MipiCam_Link4_DriverData_Degree;
  UINT8   MipiCam_Link4_DriverData_PmicPosition;
  UINT8   MipiCam_Link4_DriverData_VoltageRail;
  UINT8   MipiCam_Link4_DriverData_PprValue;
  UINT8   MipiCam_Link4_DriverData_PprUnit;
  UINT8   MipiCam_Link4_FlashDriverSelection;

  UINT8   MipiCam_Link5_SensorModel;         // IMX135 / OV5693 / IMX179 / OV8858 / OV2740-IVCAM / IMX208 / OV9728 / IMX188 / User3
  UINT16  MipiCam_Link5_UserHid[MIPICAM_HID_LENGTH];
  UINT8   MipiCam_Link5_CameraPhysicalLocation;
  UINT16  MipiCam_Link5_ModuleName[MIPICAM_MODULE_NAME_LENGTH];
  UINT8   MipiCam_Link5_I2cDevicesEnabled;   // number of I2C devices defined for this link
  UINT8   MipiCam_Link5_I2cChannel;
  UINT16  MipiCam_Link5_I2cAddress[MIPICAM_I2C_DEVICES_COUNT];
  UINT8   MipiCam_Link5_I2cDeviceType[MIPICAM_I2C_DEVICES_COUNT];
  UINT8   MipiCam_Link5_DriverData_Version;
  UINT8   MipiCam_Link5_DriverData_CrdVersion;
  UINT8   MipiCam_Link5_DriverData_LinkUsed;
  UINT8   MipiCam_Link5_DriverData_LaneUsed;
  UINT8   MipiCam_Link5_DriverData_EepromType;
  UINT8   MipiCam_Link5_DriverData_VcmType;
  UINT8   MipiCam_Link5_DriverData_CustomData[4];
  UINT32  MipiCam_Link5_DriverData_Mclk;
  UINT8   MipiCam_Link5_DriverData_ControlLogic;
  UINT8   MipiCam_Link5_DriverData_FlashSupport;
  UINT8   MipiCam_Link5_DriverData_PrivacyLed;
  UINT8   MipiCam_Link5_DriverData_Degree;
  UINT8   MipiCam_Link5_DriverData_PmicPosition;
  UINT8   MipiCam_Link5_DriverData_VoltageRail;
  UINT8   MipiCam_Link5_DriverData_PprValue;
  UINT8   MipiCam_Link5_DriverData_PprUnit;
  UINT8   MipiCam_Link5_FlashDriverSelection;

  UINT8   MipiCam_Flash0_Model;                                                    // LM3643 / Internal PMIC - WRC
  UINT16  MipiCam_Flash0_ModuleName[MIPICAM_MODULE_NAME_LENGTH];
  UINT8   MipiCam_Flash0_I2cChannel;
  UINT16  MipiCam_Flash0_I2cAddress;
  UINT8   MipiCam_Flash0_GpioGroupPadNumber;
  UINT16  MipiCam_Flash0_GpioGroupNumber;
  UINT8   MipiCam_Flash0_GpioActiveValue;
  UINT8   MipiCam_Flash0_GpioInitialValue;
  UINT8   MipiCam_Flash0_OperatingMode;

  UINT8   MipiCam_Flash1_Model;                                                    // LM3643 / Internal PMIC - WRC
  UINT16  MipiCam_Flash1_ModuleName[MIPICAM_MODULE_NAME_LENGTH];
  UINT8   MipiCam_Flash1_I2cChannel;
  UINT16  MipiCam_Flash1_I2cAddress;
  UINT8   MipiCam_Flash1_GpioGroupPadNumber;
  UINT16  MipiCam_Flash1_GpioGroupNumber;
  UINT8   MipiCam_Flash1_GpioActiveValue;
  UINT8   MipiCam_Flash1_GpioInitialValue;
  UINT8   MipiCam_Flash1_OperatingMode;

  UINT8   MipiCam_Flash2_Model;                                                    // LM3643 / Internal PMIC - WRC
  UINT16  MipiCam_Flash2_ModuleName[MIPICAM_MODULE_NAME_LENGTH];
  UINT8   MipiCam_Flash2_I2cChannel;
  UINT16  MipiCam_Flash2_I2cAddress;
  UINT8   MipiCam_Flash2_GpioGroupPadNumber;
  UINT16  MipiCam_Flash2_GpioGroupNumber;
  UINT8   MipiCam_Flash2_GpioActiveValue;
  UINT8   MipiCam_Flash2_GpioInitialValue;
  UINT8   MipiCam_Flash2_OperatingMode;

  UINT8   MipiCam_Flash3_Model;                                                    // LM3643 / Internal PMIC - WRC
  UINT16  MipiCam_Flash3_ModuleName[MIPICAM_MODULE_NAME_LENGTH];
  UINT8   MipiCam_Flash3_I2cChannel;
  UINT16  MipiCam_Flash3_I2cAddress;
  UINT8   MipiCam_Flash3_GpioGroupPadNumber;
  UINT16  MipiCam_Flash3_GpioGroupNumber;
  UINT8   MipiCam_Flash3_GpioActiveValue;
  UINT8   MipiCam_Flash3_GpioInitialValue;
  UINT8   MipiCam_Flash3_OperatingMode;

  UINT8   MipiCam_Flash4_Model;                                                    // LM3643 / Internal PMIC - WRC
  UINT16  MipiCam_Flash4_ModuleName[MIPICAM_MODULE_NAME_LENGTH];
  UINT8   MipiCam_Flash4_I2cChannel;
  UINT16  MipiCam_Flash4_I2cAddress;
  UINT8   MipiCam_Flash4_GpioGroupPadNumber;
  UINT16  MipiCam_Flash4_GpioGroupNumber;
  UINT8   MipiCam_Flash4_GpioActiveValue;
  UINT8   MipiCam_Flash4_GpioInitialValue;
  UINT8   MipiCam_Flash4_OperatingMode;

  UINT8   MipiCam_Flash5_Model;                                                    // LM3643 / Internal PMIC - WRC
  UINT16  MipiCam_Flash5_ModuleName[MIPICAM_MODULE_NAME_LENGTH];
  UINT8   MipiCam_Flash5_I2cChannel;
  UINT16  MipiCam_Flash5_I2cAddress;
  UINT8   MipiCam_Flash5_GpioGroupPadNumber;
  UINT16  MipiCam_Flash5_GpioGroupNumber;
  UINT8   MipiCam_Flash5_GpioActiveValue;
  UINT8   MipiCam_Flash5_GpioInitialValue;
  UINT8   MipiCam_Flash5_OperatingMode;

  UINT8   PchI2cSensorDevicePort[PCH_MAX_SERIALIO_I2C_CONTROLLERS];

  UINT8   PchI2cTouchPadType;
  UINT8   PchI2cTouchPadIrqMode;
  UINT8   PchI2cTouchPadBusAddress;
  UINT16  PchI2cTouchPadHidAddress;
  UINT8   PchI2cTouchPadSpeed;

  UINT8   PchI2cTouchPanelType;
  UINT8   PchI2cTouchPanelIrqMode;
  UINT8   PchI2cTouchPanelBusAddress;
  UINT16  PchI2cTouchPanelHidAddress;
  UINT8   PchI2cTouchPanelSpeed;

  UINT8   PchSpiSensorDevicePort[PCH_MAX_SERIALIO_SPI_CONTROLLERS];
  UINT8   PchSpiFingerPrintType;
  UINT8   PchSpiSensorIrqMode;

  UINT8   PchUart1SensorDevice;
  UINT8   PchUart2SensorDevice;
  UINT8   PchI2cWittDevice;
  UINT8   PchI2cWittVersion;
  UINT8   PchUartUtkDevice;
  UINT8   DiscreteBtModule;
  UINT8   DiscreteBtModuleIrqMode;

  UINT8   PchSerialIoUseTimingParameters;

  UINT16  PchSerialIoTimingSSH0;  // [SSH0] SSCN-HIGH for I2C0
  UINT16  PchSerialIoTimingSSL0;  // [SSL0] SSCN-LOW  for I2C0
  UINT16  PchSerialIoTimingSSD0;  // [SSD0] SSCN-HOLD for I2C0
  UINT16  PchSerialIoTimingFMH0;  // [FMH0] FMCN-HIGH for I2C0
  UINT16  PchSerialIoTimingFML0;  // [FML0] FMCN-LOW  for I2C0
  UINT16  PchSerialIoTimingFMD0;  // [FMD0] FMCN-HOLD for I2C0
  UINT16  PchSerialIoTimingFPH0;  // [FPH0] FPCN-HIGH for I2C0
  UINT16  PchSerialIoTimingFPL0;  // [FPL0] FPCN-LOW  for I2C0
  UINT16  PchSerialIoTimingFPD0;  // [FPD0] FPCN-HOLD for I2C0
  UINT16  PchSerialIoTimingHSH0;  // [HSH0] HSCN-HIGH for I2C0
  UINT16  PchSerialIoTimingHSL0;  // [HSL0] HSCN-LOW  for I2C0
  UINT16  PchSerialIoTimingHSD0;  // [HSD0] HSCN-HOLD for I2C0

  UINT16  PchSerialIoTimingSSH1;  // [SSH1] SSCN-HIGH for I2C1
  UINT16  PchSerialIoTimingSSL1;  // [SSL1] SSCN-LOW  for I2C1
  UINT16  PchSerialIoTimingSSD1;  // [SSD1] SSCN-HOLD for I2C1
  UINT16  PchSerialIoTimingFMH1;  // [FMH1] FMCN-HIGH for I2C1
  UINT16  PchSerialIoTimingFML1;  // [FML1] FMCN-LOW  for I2C1
  UINT16  PchSerialIoTimingFMD1;  // [FMD1] FMCN-HOLD for I2C1
  UINT16  PchSerialIoTimingFPH1;  // [FPH1] FPCN-HIGH for I2C1
  UINT16  PchSerialIoTimingFPL1;  // [FPL1] FPCN-LOW  for I2C1
  UINT16  PchSerialIoTimingFPD1;  // [FPD1] FPCN-HOLD for I2C1
  UINT16  PchSerialIoTimingHSH1;  // [HSH1] HSCN-HIGH for I2C1
  UINT16  PchSerialIoTimingHSL1;  // [HSL1] HSCN-LOW  for I2C1
  UINT16  PchSerialIoTimingHSD1;  // [HSD1] HSCN-HOLD for I2C1

  UINT16  PchSerialIoTimingSSH2;  // [SSH2] SSCN-HIGH for I2C2
  UINT16  PchSerialIoTimingSSL2;  // [SSL2] SSCN-LOW  for I2C2
  UINT16  PchSerialIoTimingSSD2;  // [SSD2] SSCN-HOLD for I2C2
  UINT16  PchSerialIoTimingFMH2;  // [FMH2] FMCN-HIGH for I2C2
  UINT16  PchSerialIoTimingFML2;  // [FML2] FMCN-LOW  for I2C2
  UINT16  PchSerialIoTimingFMD2;  // [FMD2] FMCN-HOLD for I2C2
  UINT16  PchSerialIoTimingFPH2;  // [FPH2] FPCN-HIGH for I2C2
  UINT16  PchSerialIoTimingFPL2;  // [FPL2] FPCN-LOW  for I2C2
  UINT16  PchSerialIoTimingFPD2;  // [FPD2] FPCN-HOLD for I2C2
  UINT16  PchSerialIoTimingHSH2;  // [HSH2] HSCN-HIGH for I2C2
  UINT16  PchSerialIoTimingHSL2;  // [HSL2] HSCN-LOW  for I2C2
  UINT16  PchSerialIoTimingHSD2;  // [HSD2] HSCN-HOLD for I2C2

  UINT16  PchSerialIoTimingSSH3;  // [SSH3] SSCN-HIGH for I2C3
  UINT16  PchSerialIoTimingSSL3;  // [SSL3] SSCN-LOW  for I2C3
  UINT16  PchSerialIoTimingSSD3;  // [SSD3] SSCN-HOLD for I2C3
  UINT16  PchSerialIoTimingFMH3;  // [FMH3] FMCN-HIGH for I2C3
  UINT16  PchSerialIoTimingFML3;  // [FML3] FMCN-LOW  for I2C3
  UINT16  PchSerialIoTimingFMD3;  // [FMD3] FMCN-HOLD for I2C3
  UINT16  PchSerialIoTimingFPH3;  // [FPH3] FPCN-HIGH for I2C3
  UINT16  PchSerialIoTimingFPL3;  // [FPL3] FPCN-LOW  for I2C3
  UINT16  PchSerialIoTimingFPD3;  // [FPD3] FPCN-HOLD for I2C3
  UINT16  PchSerialIoTimingHSH3;  // [HSH3] HSCN-HIGH for I2C3
  UINT16  PchSerialIoTimingHSL3;  // [HSL3] HSCN-LOW  for I2C3
  UINT16  PchSerialIoTimingHSD3;  // [HSD3] HSCN-HOLD for I2C3

  UINT16  PchSerialIoTimingSSH4;  // [SSH4] SSCN-HIGH for I2C4
  UINT16  PchSerialIoTimingSSL4;  // [SSL4] SSCN-LOW  for I2C4
  UINT16  PchSerialIoTimingSSD4;  // [SSD4] SSCN-HOLD for I2C4
  UINT16  PchSerialIoTimingFMH4;  // [FMH4] FMCN-HIGH for I2C4
  UINT16  PchSerialIoTimingFML4;  // [FML4] FMCN-LOW  for I2C4
  UINT16  PchSerialIoTimingFMD4;  // [FMD4] FMCN-HOLD for I2C4
  UINT16  PchSerialIoTimingFPH4;  // [FPH4] FPCN-HIGH for I2C4
  UINT16  PchSerialIoTimingFPL4;  // [FPL4] FPCN-LOW  for I2C4
  UINT16  PchSerialIoTimingFPD4;  // [FPD4] FPCN-HOLD for I2C4
  UINT16  PchSerialIoTimingHSH4;  // [HSH4] HSCN-HIGH for I2C4
  UINT16  PchSerialIoTimingHSL4;  // [HSL4] HSCN-LOW  for I2C4
  UINT16  PchSerialIoTimingHSD4;  // [HSD4] HSCN-HOLD for I2C4

  UINT16  PchSerialIoTimingSSH5;  // [SSH5] SSCN-HIGH for I2C5
  UINT16  PchSerialIoTimingSSL5;  // [SSL5] SSCN-LOW  for I2C5
  UINT16  PchSerialIoTimingSSD5;  // [SSD5] SSCN-HOLD for I2C5
  UINT16  PchSerialIoTimingFMH5;  // [FMH5] FMCN-HIGH for I2C5
  UINT16  PchSerialIoTimingFML5;  // [FML5] FMCN-LOW  for I2C5
  UINT16  PchSerialIoTimingFMD5;  // [FMD5] FMCN-HOLD for I2C5
  UINT16  PchSerialIoTimingFPH5;  // [FPH5] FPCN-HIGH for I2C5
  UINT16  PchSerialIoTimingFPL5;  // [FPL5] FPCN-LOW  for I2C5
  UINT16  PchSerialIoTimingFPD5;  // [FPD5] FPCN-HOLD for I2C5
  UINT16  PchSerialIoTimingHSH5;  // [HSH5] HSCN-HIGH for I2C5
  UINT16  PchSerialIoTimingHSL5;  // [HSL5] HSCN-LOW  for I2C5
  UINT16  PchSerialIoTimingHSD5;  // [HSD5] HSCN-HOLD for I2C5

  UINT16  PchSerialIoTimingM0C0;  // [M0C0] M0D3 for I2C0
  UINT16  PchSerialIoTimingM1C0;  // [M1C0] M1D3 for I2C0
  UINT16  PchSerialIoTimingM0C1;  // [M0C1] M0D3 for I2C1
  UINT16  PchSerialIoTimingM1C1;  // [M1C1] M1D3 for I2C1
  UINT16  PchSerialIoTimingM0C2;  // [M0C2] M0D3 for I2C2
  UINT16  PchSerialIoTimingM1C2;  // [M1C2] M1D3 for I2C2
  UINT16  PchSerialIoTimingM0C3;  // [M0C3] M0D3 for I2C3
  UINT16  PchSerialIoTimingM1C3;  // [M1C3] M1D3 for I2C3
  UINT16  PchSerialIoTimingM0C4;  // [M0C4] M0D3 for I2C4
  UINT16  PchSerialIoTimingM1C4;  // [M1C4] M1D3 for I2C4
  UINT16  PchSerialIoTimingM0C5;  // [M0C5] M0D3 for I2C5
  UINT16  PchSerialIoTimingM1C5;  // [M1C5] M1D3 for I2C5
  UINT16  PchSerialIoTimingM0C6;  // [M0C6] M0D3 for SPI0
  UINT16  PchSerialIoTimingM1C6;  // [M1C6] M1D3 for SPI0
  UINT16  PchSerialIoTimingM0C7;  // [M0C7] M0D3 for SPI1
  UINT16  PchSerialIoTimingM1C7;  // [M1C7] M1D3 for SPI1
  UINT16  PchSerialIoTimingM0C8;  // [M0C8] M0D3 for SPI2
  UINT16  PchSerialIoTimingM1C8;  // [M1C8] M1D3 for SPI2
  UINT16  PchSerialIoTimingM0C9;  // [M0C9] M0D3 for UART0
  UINT16  PchSerialIoTimingM1C9;  // [M1C9] M1D3 for UART0
  UINT16  PchSerialIoTimingM0CA;  // [M0CA] M0D3 for UART1
  UINT16  PchSerialIoTimingM1CA;  // [M1CA] M1D3 for UART1
  UINT16  PchSerialIoTimingM0CB;  // [M0CB] M0D3 for UART2
  UINT16  PchSerialIoTimingM1CB;  // [M1CB] M1D3 for UART2

  UINT8   Ps2KbMsEnable;
  UINT8   TouchPanelMuxSelector;

  UINT8   Ac1TripPoint;
  UINT8   Ac0TripPoint;
  UINT8   Ac1FanSpeed;
  UINT8   Ac0FanSpeed;
  UINT8   PassiveThermalTripPoint;
  UINT8   CriticalThermalTripPoint;
  UINT8   PassiveTc1Value;
  UINT8   PassiveTc2Value;
  UINT8   PassiveTspValue;
  UINT8   DisableActiveTripPoints;
  UINT8   DisablePassiveTripPoints;
  UINT8   DisableCriticalTripPoints;
  UINT8   PmicVccLevel;
  UINT8   PmicVddqLevel;
  UINT8   TwoComponents;

  UINT8   CPUTempReadEnable;
  UINT8   CPUEnergyReadEnable;
  UINT8   PCHTempReadEnable;
  UINT8   AlertEnableLock;
  UINT8   PchAlert;
  UINT8   DimmAlert;
  UINT8   CpuTemp;
  UINT8   CpuFanSpeed;

  //
  // Intel(R) Dynamic Tuning Technology SETUP items begin
  //
  UINT8   EnableDptf;
  UINT8   EnableDCFG;

  UINT8   EnableSaDevice;
  UINT32  PpccStepSize;

  UINT8   EnableFan1Device;

  UINT8   EnableChargerParticipant;
  UINT8   EnablePowerParticipant;
  UINT16  PowerParticipantPollingRate;

  UINT8   EnableBatteryParticipant;
  UINT8   EnableInt3400Device;

  UINT8   EnableSen1ParticipantSupport;
  UINT8   EnableSen1Participant;

  UINT8   EnableSen2Participant;

  UINT8   EnableSen3Participant;

  UINT8   EnableSen4Participant;

  UINT8   EnableSen5Participant;

  UINT8   EnablePchFivrParticipant;

  UINT8   PpccObject;
  UINT8   ArtgObject;
  UINT8   PmaxObject;
  UINT8   Tmp1Object;
  UINT8   Tmp2Object;
  UINT8   Tmp3Object;
  UINT8   Tmp4Object;
  UINT8   Tmp5Object;
  UINT8   Tmp6Object;
  UINT8   Tmp7Object;
  UINT8   Tmp8Object;
  UINT8   OptionalObjects;

  UINT8   OemDesignVariable0;
  UINT8   OemDesignVariable1;
  UINT8   OemDesignVariable2;
  UINT8   OemDesignVariable3;
  UINT8   OemDesignVariable4;
  UINT8   OemDesignVariable5;

  //
  // Intel(R) Dynamic Tuning Technology SETUP items end
  //
  UINT8   Rtd3Support;
  UINT8   Rtd3P0dl;
  UINT8   Rtd3UsbPt1;
  UINT8   Rtd3UsbPt2;
  UINT16  Rtd3AudioDelay;
  UINT16  Rtd3TouchPadDelay;
  UINT16  Rtd3TouchPanelDelay;
  UINT16  Rtd3SensorHub;
  UINT16  VRRampUpDelay;
  UINT8   PstateCapping;
  UINT8   Rtd3ZpoddSupport;
  UINT8   Rtd3Zpodd;
  UINT8   Rtd3WWAN;
  UINT8   Rtd3SataPort0;
  UINT8   Rtd3SataPort1;
  UINT8   Rtd3SataPort2;
  UINT8   Rtd3SataPort3;
  UINT8   Rtd3SataPort4;
  UINT8   Rtd3SataPort5;
  UINT8   Rtd3WaGpio;
  UINT8   Rtd3RemapCR1;
  UINT8   Rtd3RemapCR2;
  UINT8   Rtd3RemapCR3;
  UINT8   Rtd3I2CTouchPanel;

  UINT8   PowerSharingManagerEnable;
  UINT8   PsmSplcDomainType1;
  UINT32  PsmSplcPowerLimit1;
  UINT32  PsmSplcTimeWindow1;

  UINT8   PsmDplcDomainType1;
  UINT8   PsmDplcDomainPreference1;
  UINT16  PsmDplcPowerLimitIndex1;
  UINT16  PsmDplcDefaultPowerLimit1;
  UINT32  PsmDplcDefaultTimeWindow1;
  UINT16  PsmDplcMinimumPowerLimit1;
  UINT16  PsmDplcMaximumPowerLimit1;
  UINT16  PsmDplcMaximumTimeWindow1;

  UINT8   WifiEnable;
  UINT8   WifiDomainType1;
  UINT16  WifiPowerLimit1;
  UINT32  WifiTimeWindow1;
  UINT8   TRxDelay0;
  UINT8   TRxCableLength0;
  UINT8   TRxDelay1;
  UINT8   TRxCableLength1;
  UINT8   WrddDomainType1;
  UINT16  WrddCountryIndentifier1;
  UINT8   WrddDomainType2;
  UINT16  WrddCountryIndentifier2;
  UINT8   WrdsWiFiSarEnable;
  UINT8   WrdsWiFiSarTxPowerSet1Limit1;
  UINT8   WrdsWiFiSarTxPowerSet1Limit2;
  UINT8   WrdsWiFiSarTxPowerSet1Limit3;
  UINT8   WrdsWiFiSarTxPowerSet1Limit4;
  UINT8   WrdsWiFiSarTxPowerSet1Limit5;
  UINT8   WrdsWiFiSarTxPowerSet1Limit6;
  UINT8   WrdsWiFiSarTxPowerSet1Limit7;
  UINT8   WrdsWiFiSarTxPowerSet1Limit8;
  UINT8   WrdsWiFiSarTxPowerSet1Limit9;
  UINT8   WrdsWiFiSarTxPowerSet1Limit10;

  UINT8   EwrdWiFiDynamicSarEnable;
  UINT8   EwrdWiFiDynamicSarRangeSets;
  UINT8   EwrdWiFiSarTxPowerSet2Limit1;
  UINT8   EwrdWiFiSarTxPowerSet2Limit2;
  UINT8   EwrdWiFiSarTxPowerSet2Limit3;
  UINT8   EwrdWiFiSarTxPowerSet2Limit4;
  UINT8   EwrdWiFiSarTxPowerSet2Limit5;
  UINT8   EwrdWiFiSarTxPowerSet2Limit6;
  UINT8   EwrdWiFiSarTxPowerSet2Limit7;
  UINT8   EwrdWiFiSarTxPowerSet2Limit8;
  UINT8   EwrdWiFiSarTxPowerSet2Limit9;
  UINT8   EwrdWiFiSarTxPowerSet2Limit10;
  UINT8   EwrdWiFiSarTxPowerSet3Limit1;
  UINT8   EwrdWiFiSarTxPowerSet3Limit2;
  UINT8   EwrdWiFiSarTxPowerSet3Limit3;
  UINT8   EwrdWiFiSarTxPowerSet3Limit4;
  UINT8   EwrdWiFiSarTxPowerSet3Limit5;
  UINT8   EwrdWiFiSarTxPowerSet3Limit6;
  UINT8   EwrdWiFiSarTxPowerSet3Limit7;
  UINT8   EwrdWiFiSarTxPowerSet3Limit8;
  UINT8   EwrdWiFiSarTxPowerSet3Limit9;
  UINT8   EwrdWiFiSarTxPowerSet3Limit10;
  UINT8   EwrdWiFiSarTxPowerSet4Limit1;
  UINT8   EwrdWiFiSarTxPowerSet4Limit2;
  UINT8   EwrdWiFiSarTxPowerSet4Limit3;
  UINT8   EwrdWiFiSarTxPowerSet4Limit4;
  UINT8   EwrdWiFiSarTxPowerSet4Limit5;
  UINT8   EwrdWiFiSarTxPowerSet4Limit6;
  UINT8   EwrdWiFiSarTxPowerSet4Limit7;
  UINT8   EwrdWiFiSarTxPowerSet4Limit8;
  UINT8   EwrdWiFiSarTxPowerSet4Limit9;
  UINT8   EwrdWiFiSarTxPowerSet4Limit10;
  UINT8   WgdsWiFiSarDeltaGroup1PowerMax1;
  UINT8   WgdsWiFiSarDeltaGroup1PowerChainA1;
  UINT8   WgdsWiFiSarDeltaGroup1PowerChainB1;
  UINT8   WgdsWiFiSarDeltaGroup1PowerMax2;
  UINT8   WgdsWiFiSarDeltaGroup1PowerChainA2;
  UINT8   WgdsWiFiSarDeltaGroup1PowerChainB2;
  UINT8   WgdsWiFiSarDeltaGroup2PowerMax1;
  UINT8   WgdsWiFiSarDeltaGroup2PowerChainA1;
  UINT8   WgdsWiFiSarDeltaGroup2PowerChainB1;
  UINT8   WgdsWiFiSarDeltaGroup2PowerMax2;
  UINT8   WgdsWiFiSarDeltaGroup2PowerChainA2;
  UINT8   WgdsWiFiSarDeltaGroup2PowerChainB2;
  UINT8   WgdsWiFiSarDeltaGroup3PowerMax1;
  UINT8   WgdsWiFiSarDeltaGroup3PowerChainA1;
  UINT8   WgdsWiFiSarDeltaGroup3PowerChainB1;
  UINT8   WgdsWiFiSarDeltaGroup3PowerMax2;
  UINT8   WgdsWiFiSarDeltaGroup3PowerChainA2;
  UINT8   WgdsWiFiSarDeltaGroup3PowerChainB2;
  UINT8   WiFiDynamicSarAntennaACurrentSet;
  UINT8   WiFiDynamicSarAntennaBCurrentSet;

  UINT8   BluetoothSar;
  UINT8   BluetoothSarBr;
  UINT8   BluetoothSarEdr2;
  UINT8   BluetoothSarEdr3;
  UINT8   BluetoothSarLe;
  UINT8   BluetoothSarLe2Mhz;
  UINT8   BluetoothSarLeLr;

  UINT8   AntennaDiversity;
  UINT8   CoExistenceManager;
  UINT8   PrebootBleEnable;
  UINT16  BleReconnectionDelay;
  UINT8   UsbFnEnable;

  UINT8   FanControl;
  UINT8   CpuFanControl;
  UINT8   LowestFanSpeed;

  //
  // Thunderbolt(TM)
  //
  UINT8   TbtSetupFormSupport;
  UINT8   TbtSetupDTbtPegTypeSupport;
  UINT8   DiscreteTbtSupport;
  UINT8   IntegratedTbtSupport;
  UINT8   TbtPcieSupport;
  UINT8   TbtUsbOn;
  UINT8   TbtBootOn;
  UINT8   TbtWakeupSupport;
  UINT8   Gpio3ForcePwr;
  UINT16  Gpio3ForcePwrDly;
  UINT8   CallSmiBeforeBoot;
  UINT8   Gpio5Filter;
  UINT8   TBTHotNotify;
  UINT8   EnableMsiInFadt;
  UINT8   DTbtController[DTBT_CONTROLLER_SUPPORTED];
  UINT8   DTbtControllerType[DTBT_CONTROLLER_SUPPORTED];
  UINT8   TBTSetClkReq;
  UINT8   TbtAspm;
  UINT8   TbtLtr;
  UINT8   DTbthostRouterPortNumber[DTBT_CONTROLLER_SUPPORTED];
  UINT8   DTbtPcieExtraBusRsvd[DTBT_CONTROLLER_SUPPORTED];
  UINT16  DTbtPcieMemRsvd[DTBT_CONTROLLER_SUPPORTED];
  UINT8   DTbtPcieIoRsvd[DTBT_CONTROLLER_SUPPORTED];
  UINT8   DTbtPcieMemAddrRngMax[DTBT_CONTROLLER_SUPPORTED];
  UINT16  DTbtPciePMemRsvd[DTBT_CONTROLLER_SUPPORTED];
  UINT8   DTbtPciePMemAddrRngMax[DTBT_CONTROLLER_SUPPORTED];
  UINT8   Win10Support;
  UINT8   TrOsup;
  UINT8   TbtL1SubStates;
  UINT8   TbtPtm;
  UINT8   OsNativeResourceBalance;
  UINT8   TbtAcDcSwitch;
  UINT8   TbtLegacyModeSupport;
  // ITBT Specific Setup Options
  UINT8   ITbtPcieRootPortSupported[ITBT_ROOT_PORTS_SUPPORTED];
  UINT8   ITbtRootPort[ITBT_ROOT_PORTS_SUPPORTED];
  UINT8   ITbtPcieExtraBusRsvd[ITBT_ROOT_PORTS_SUPPORTED];
  UINT16  ITbtPcieMemRsvd[ITBT_ROOT_PORTS_SUPPORTED];
  UINT8   ITbtPcieMemAddrRngMax[ITBT_ROOT_PORTS_SUPPORTED];
  UINT16  ITbtPciePMemRsvd[ITBT_ROOT_PORTS_SUPPORTED];
  UINT8   ITbtPciePMemAddrRngMax[ITBT_ROOT_PORTS_SUPPORTED];
  UINT16  ITbtForcePowerOnTimeoutInMs;
  UINT16  ITbtConnectTopologyTimeoutInMs;
  UINT16  ReserveMemoryPerSlot;
  UINT16  ReservePMemoryPerSlot;
  UINT8   ReserveIoPerSlot;
  UINT8   TbtSkipPciOprom; // Deprecated from Revision 15
  UINT8   TbtAcpiRemovalSupport;

  UINT8   OcWdtEnabled;
  UINT8   IccLockRegisters;
  UINT8   IccProfile;
  UINT8   ShowProfile;
  UINT8   NumProfiles;
  UINT8   IccPllShutdownEnabled; // Deprecated from Revision 11

  UINT8   PlatformUnstable;
  UINT8   IsOcDefaultsInitalized;

  UINT8   SecureEraseModeRealMode;
  UINT8   ForceSecureErase;

  UINT8   HidEventFilterDriverEnable;


  UINT8   PmicSlpS0VmSupport;
  UINT8   HebcValueSupport;
  UINT32  HebcValue;

  UINT8   I2cSarResetDelay;

  UINT8   WwanEnable;

  UINT8   UsbcBiosTcssHandshake;
  // EC - BIOS handshake timeouts
  UINT32  UsbConnStatusTimeout;
  UINT32  UsbcSxEntryTimeout;
  UINT32  UsbcSxExitTimeout;

  UINT8   VtioSupport;                     // Deprecated from Revision 19
  UINT8   SdevCio2Entry;                   // Deprecated from Revision 19
  UINT8   SdevIspEntry;                    // Deprecated from Revision 19
  UINT8   SdevHeciEntry;                   // Deprecated from Revision 19
  UINT8   SdevSpi1Entry;                   // Deprecated from Revision 19
  UINT8   SdevSpi2Entry;                   // Deprecated from Revision 19
  UINT8   SdevXhciEntry;                   // Deprecated from Revision 19
  UINT16  SdevNumberOfSensors[5];          // Deprecated from Revision 19
  UINT16  SdevSensorEntry1[5];             // Deprecated from Revision 19
  UINT16  SdevSensorEntry2[5];             // Deprecated from Revision 19

  UINT8   EcChargingMethod;
  UINT8   AlternateModeSynchDelay;
  UINT8   WakeOnWiGigSupport;

  UINT8   SystemTimeAndAlarmSource; // Select source for system time and alarm

  UINT8   TrustedDeviceSetupBoot;
  UINT8   TestUsbUnlockForNoa;

  UINT8   EnableCrashLog;
  UINT8   CrashLogOnAllReset;
  UINT8   CrashLogClearEnable;

  UINT8   SysFwUpdateLoadDefault;
  UINT8   SysFwUpdateSkipPowerCheck;

  UINT8   BoardReworkComplainceEnable;
  UINT8   ItpxdpMuxSupport;
  UINT8   ItpxdpMux;


  UINT8   OsDnx;

  UINT8   PepPeg0;
  // Option to slect UCMC/UCSI device
  UINT8   TcssUcmDevice;
  UINT8   PepPcieStorage;
  UINT8   TbtVtdBaseSecurity;
  UINT8   KernelDebugPatch;
  UINT8   ITbtRtd3;
  UINT16  ITbtRtd3ExitDelay;
  UINT8   AuxOriOverrideSupport;
  UINT8   AuxOriOverride;
  UINT8   TccMode;

  UINT8   BclkSource;
  UINT8   PowermeterDeviceEnable; // powermeter enabling
  UINT8   WwanResetWorkaround;

  UINT8   SdevXhciNumberOfDevices;         // Deprecated from Revision 19
  UINT8   SdevXhciDeviceAttributes[2];     // Deprecated from Revision 19
  UINT8   SdevXhciRootPortNumber[2];       // Deprecated from Revision 19
  UINT16  SdevXhciVendorId[2];             // Deprecated from Revision 19
  UINT16  SdevXhciProductId[2];            // Deprecated from Revision 19
  UINT16  SdevXhciRevision[2];             // Deprecated from Revision 19
  UINT8   SdevXhciInterfaceNumber[2];      // Deprecated from Revision 19
  UINT8   SdevXhciClass[2];                // Deprecated from Revision 19
  UINT8   SdevXhciSubClass[2];             // Deprecated from Revision 19
  UINT8   SdevXhciProtocol[2];             // Deprecated from Revision 19
  UINT16  SdevXhciAcpiPathStringOffset[2]; // Deprecated from Revision 19
  UINT16  SdevXhciAcpiPathStringLength[2]; // Deprecated from Revision 19
  UINT64  SdevXhciFirmwareHashDevice1[4];  // Deprecated from Revision 19
  UINT64  SdevXhciFirmwareHashDevice2[4];  // Deprecated from Revision 19
  UINT16  SdevXhciAcpiPathNameDevice1[49]; // Deprecated from Revision 19
  UINT16  SdevXhciAcpiPathNameDevice2[49]; // Deprecated from Revision 19

  //
  // TBT current security level
  //
  UINT8   CurrentSecurityMode;

  UINT8   ControlIommu;

  UINT8   SdevFlags[5];                   // Deprecated from Revision 19
  UINT8   SdevXhciFlags;                  // Deprecated from Revision 19
  UINT8   DevicePasswordSupport;
  UINT8   PepVmd;
  UINT8   DTbtRtd3;
  UINT16  DTbtRtd3OffDelay;
  UINT32  DTbtRtd3ClkReq;
  UINT16  DTbtRtd3ClkReqDelay;
  /**
  Disable PCIE Tunneling Over USB4
  <b>0: Disabled</b>, 5: Enabled
  **/
  UINT8   DisablePcieTunnelingOverUsb4;
  UINT8   CpuPcieGen3Compatability;
  // @todo decouple Board related variables from SETUP_DATA
  UINT16 FabId;
  UINT16 BoardBomId;
//  UINT8  PchGeneration;
  BOOLEAN EcPresent;
  UINT8   EcEspiFlashSharingMode;
  UINT8   EcMajorRevision;
  UINT8   EcMinorRevision;
  UINT16  BoardId;
  BOOLEAN SpdPresent;
  UINT8   PlatformGeneration;
  UINT8   CnvExtClock;
  UINT8   WifiAntGainEnale;
  UINT8   WifiAntGain2400ChainA;
  UINT8   WifiAntGain5150ChainA;
  UINT8   WifiAntGain5350ChainA;
  UINT8   WifiAntGain5470ChainA;
  UINT8   WifiAntGain5725ChainA;
  UINT8   WifiAntGain2400ChainB;
  UINT8   WifiAntGain5150ChainB;
  UINT8   WifiAntGain5350ChainB;
  UINT8   WifiAntGain5470ChainB;
  UINT8   WifiAntGain5725ChainB;
  UINT8   PepSataEnumeration;
  UINT8   EnableFan2Device;
  UINT8   EnableFan3Device;
  UINT8   EnableDgpuParticipant;

  UINT8   WifiActiveChannelSrd;
  UINT8   WifiIndonesia5GhzSupport;
  UINT32  WifiUltraHighBandSupport;
  UINT8   WrdsWiFiSarTxPowerSet1Limit11;
  UINT8   WrdsWiFiSarTxPowerSet1Limit12;
  UINT8   WrdsWiFiSarTxPowerSet1Limit13;
  UINT8   WrdsWiFiSarTxPowerSet1Limit14;
  UINT8   WrdsWiFiSarTxPowerSet1Limit15;
  UINT8   WrdsWiFiSarTxPowerSet1Limit16;
  UINT8   WrdsWiFiSarTxPowerSet1Limit17;
  UINT8   WrdsWiFiSarTxPowerSet1Limit18;
  UINT8   WrdsWiFiSarTxPowerSet1Limit19;
  UINT8   WrdsWiFiSarTxPowerSet1Limit20;
  UINT8   WrdsWiFiSarTxPowerSet1Limit21;
  UINT8   WrdsWiFiSarTxPowerSet1Limit22;
  UINT8   EwrdWiFiSarTxPowerSet2Limit11;
  UINT8   EwrdWiFiSarTxPowerSet2Limit12;
  UINT8   EwrdWiFiSarTxPowerSet2Limit13;
  UINT8   EwrdWiFiSarTxPowerSet2Limit14;
  UINT8   EwrdWiFiSarTxPowerSet2Limit15;
  UINT8   EwrdWiFiSarTxPowerSet2Limit16;
  UINT8   EwrdWiFiSarTxPowerSet2Limit17;
  UINT8   EwrdWiFiSarTxPowerSet2Limit18;
  UINT8   EwrdWiFiSarTxPowerSet2Limit19;
  UINT8   EwrdWiFiSarTxPowerSet2Limit20;
  UINT8   EwrdWiFiSarTxPowerSet2Limit21;
  UINT8   EwrdWiFiSarTxPowerSet2Limit22;
  UINT8   EwrdWiFiSarTxPowerSet3Limit11;
  UINT8   EwrdWiFiSarTxPowerSet3Limit12;
  UINT8   EwrdWiFiSarTxPowerSet3Limit13;
  UINT8   EwrdWiFiSarTxPowerSet3Limit14;
  UINT8   EwrdWiFiSarTxPowerSet3Limit15;
  UINT8   EwrdWiFiSarTxPowerSet3Limit16;
  UINT8   EwrdWiFiSarTxPowerSet3Limit17;
  UINT8   EwrdWiFiSarTxPowerSet3Limit18;
  UINT8   EwrdWiFiSarTxPowerSet3Limit19;
  UINT8   EwrdWiFiSarTxPowerSet3Limit20;
  UINT8   EwrdWiFiSarTxPowerSet3Limit21;
  UINT8   EwrdWiFiSarTxPowerSet3Limit22;
  UINT8   EwrdWiFiSarTxPowerSet4Limit11;
  UINT8   EwrdWiFiSarTxPowerSet4Limit12;
  UINT8   EwrdWiFiSarTxPowerSet4Limit13;
  UINT8   EwrdWiFiSarTxPowerSet4Limit14;
  UINT8   EwrdWiFiSarTxPowerSet4Limit15;
  UINT8   EwrdWiFiSarTxPowerSet4Limit16;
  UINT8   EwrdWiFiSarTxPowerSet4Limit17;
  UINT8   EwrdWiFiSarTxPowerSet4Limit18;
  UINT8   EwrdWiFiSarTxPowerSet4Limit19;
  UINT8   EwrdWiFiSarTxPowerSet4Limit20;
  UINT8   EwrdWiFiSarTxPowerSet4Limit21;
  UINT8   EwrdWiFiSarTxPowerSet4Limit22;

  UINT8   WifiAntGain5945ChainA;
  UINT8   WifiAntGain6165ChainA;
  UINT8   WifiAntGain6405ChainA;
  UINT8   WifiAntGain6525ChainA;
  UINT8   WifiAntGain6705ChainA;
  UINT8   WifiAntGain6865ChainA;
  UINT8   WifiAntGain5945ChainB;
  UINT8   WifiAntGain6165ChainB;
  UINT8   WifiAntGain6405ChainB;
  UINT8   WifiAntGain6525ChainB;
  UINT8   WifiAntGain6705ChainB;
  UINT8   WifiAntGain6865ChainB;

  UINT8   WgdsWiFiSarDeltaGroup1PowerMax3;
  UINT8   WgdsWiFiSarDeltaGroup1PowerChainA3;
  UINT8   WgdsWiFiSarDeltaGroup1PowerChainB3;
  UINT8   WgdsWiFiSarDeltaGroup2PowerMax3;
  UINT8   WgdsWiFiSarDeltaGroup2PowerChainA3;
  UINT8   WgdsWiFiSarDeltaGroup2PowerChainB3;
  UINT8   WgdsWiFiSarDeltaGroup3PowerMax3;
  UINT8   WgdsWiFiSarDeltaGroup3PowerChainA3;
  UINT8   WgdsWiFiSarDeltaGroup3PowerChainB3;
  UINT8   PepHeci3;
  UINT8   PuisEnable;
  UINT8   DeepestUSBSleepWakeCapability;

  // Rkls PD Interrupt Pin rework
  UINT8   RklsPdIntRw;
  // Option to enable/disable PD PS_ON feature
  UINT8   TcssPdPsOnEnable;
  UINT8   PepPcieLan;
  UINT8   PepPcieWlan;
  UINT8   PepPcieGfx;
  UINT8   PepPcieOther;
  //jane
  UINT8   PepPciePeg2;
  UINT8   PepPciePeg3;  
  //jane
  UINT8   WifiTASSelection;
  UINT8   WifiTASListEntries;
  UINT16  WTASBlockedList[16];
  UINT8   PlnEnable;
  UINT8   EndOfSetupData;

#endif
