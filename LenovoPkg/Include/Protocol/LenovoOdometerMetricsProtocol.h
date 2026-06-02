//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *

/** @file LenovoOdometerMetricsProtocol.h

**/
#ifndef _LENOVO_ODOMETER_METRICS_PROTOCOL_H_
#define _LENOVO_ODOMETER_METRICS_PROTOCOL_H_

//  {80D9D13B-67F1-459B-9422-A85DA8514D9E}
#define EFI_LENOVO_ODOMETER_PROTOCOL_GUID  \
    { 0x80d9d13b, 0x67f1, 0x459b, { 0x94, 0x22, 0xa8, 0x5d, 0xa8, 0x51, 0x4d, 0x9e } };

//  {a5714b9a-07a8-4ae0-8873-5877a1b98035} 
#define SMM_LENOVO_ODOMETER_PROTOCOL_GUID \
    { 0xa5714b9a, 0x07a8, 0x4ae0, { 0x88, 0x73, 0x58, 0x77, 0xa1, 0xb9, 0x80, 0x35 } };

typedef struct _EFI_LENOVO_ODOMETER_PROTOCOL EFI_LENOVO_ODOMETER_PROTOCOL;

/**
    Resets all Odometer metrics that have reset capability
    
    @param This - EFI_LENOVO_ODOMETER_PROTOCOL interface

    @return EFI_STATUS
**/
typedef
EFI_STATUS
(EFIAPI *RESET_METRICS)(
    IN  EFI_LENOVO_ODOMETER_PROTOCOL    *This
);

struct _EFI_LENOVO_ODOMETER_PROTOCOL{
    RESET_METRICS    ResetMetrics;
};

#endif
