//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file OdometerMetrics.h

**/
#ifndef _ODOMETER_METRICS_H_
#define _ODOMETER_METRICS_H_

#include <Uefi.h>
#include <Setup.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiLib.h>
#include <Library/HobLib.h>
#include <Library/DebugLib.h>
#include <Protocol/Smbios.h>
#include <Protocol/AtaPassThru.h>
#include <Protocol/NvmExpressPassthru.h>
#include <IndustryStandard/Atapi.h>
#include <IndustryStandard/Nvme.h>
#include <Protocol\LenovoOdometerMetricsProtocol.h>

#define ODOMETER_METRIC_SMBIOS_TABLE_TYPE       141
#define ODOMETER_METRIC_SMBIOS_TABLE_SIGNATURE  SIGNATURE_32('T','H','N','K')

#define SYSTEM_S0_TIME_METRIC_NUMBER                0x00000000
#define VIBRATION_SHOCK_METRIC_NUMBER               0x00000010
#define THERMAL_THROTTLING_EVENTS_METRIC_NUMBER     0x00000030
#define BATTERY_CYCLES_METRIC_NUMBER                0x00000040
#define SSD_READ_WRITE_COUNT_METRIC_NUMBER          0x00000050

#define ATA_SMART_DEVICE_STATISTICS_LOG_ADDRESS     0x4
#define ATA_SMART_GENERAL_STATISTICS_LOG_PAGE_ID    0x1
#define MASK_LOWER_48_BITS                          0xFFFFFFFFFFFF

#pragma pack(1)
typedef struct {
    SMBIOS_STRUCTURE    Header;
    UINT32              Signature;
    UINT8               Version;
    UINT8               FunctionNumber;
    UINT32              MetricNumber;
    UINT8               MetricData[1];
} SMBIOS_TABLE_TYPE_141;

typedef struct {
    UINT64  ReadCount;
    UINT64  WriteCount;
}SSD_READ_WRITE_COUNT;

typedef struct {
    UINT64  Header;
    UINT64  LifeTimePowerOnResets;
    UINT64  PowerOnHours;
    UINT64  LogicalSectorsWritten;
    UINT64  NumberOfWriteCommands;
    UINT64  LogicalSectorsRead;
    UINT64  NumberOfReadCommands;
    UINT64  TimeStamp;
    UINT8   Reserved[448];
}ATA_SMART_GENERAL_STATISTICS_LOG;
#pragma pack()

EFI_STATUS
PublishOdometerSmbiosTable (
    UINT32      MetricNumber,
    VOID        *Buffer,
    UINT8       BufferSize
);

EFI_STATUS
PublishSsdReadWriteCountMetric();

EFI_STATUS
OemPlatformGetS0Time(
    UINT32     *S0Time
);

EFI_STATUS
OemPlatformGetVibrationShock(
    UINT32     *VibrationShock
);

EFI_STATUS
OemPlatformGetThermalThrottlingEvents(
    UINT32     *ThermalThrottling
);

UINT8
OemPlatformGetBatteryCount();

UINT32
OemPlatformGetBatteryCycles(
    UINT8      BatteryIndex
);

//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail >>--
//BOOLEAN
//OemPlatformBootModeCheck(
//    EFI_BOOT_MODE   BootMode
//);
//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail <<--

EFI_STATUS
OemPlatformResetLockMetrics(
    BOOLEAN  LockMetrics
);

#endif
