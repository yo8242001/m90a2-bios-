//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file OdometerMetrics.c

**/
#include <OdometerMetrics.h>
#include <Library/ManufactureLib.h>		//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail +

/**
  @internal
  
    Publishes Smbios Table Type 141 with Odometer Metrics data
    
    @param MetricNumber
    @param Buffer
    @param BufferSize

    @return EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
PublishOdometerSmbiosTable (
    UINT32      MetricNumber,
    VOID        *Buffer,
    UINT8       BufferSize
)
{
    EFI_STATUS             Status;
    SMBIOS_TABLE_TYPE_141  *SmbiosTableData;
    UINT8                  TotalSize = OFFSET_OF(SMBIOS_TABLE_TYPE_141, MetricData) + BufferSize;
    EFI_SMBIOS_PROTOCOL    *Smbios;

    
    DEBUG((DEBUG_INFO, "[LVIF-Odometer] MetricNumber: 0x%x, BufferSize - %d\n", MetricNumber, BufferSize));
    
    Status = gBS->LocateProtocol( &gEfiSmbiosProtocolGuid, 
                                  NULL, 
                                  (VOID **)&Smbios );
    if(EFI_ERROR(Status)) {
        return Status;
    }
    
    SmbiosTableData = AllocateZeroPool(TotalSize + 2); //Smbios alignment rule needs to add 2
    if(SmbiosTableData == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }
    
    SmbiosTableData->Header.Type = ODOMETER_METRIC_SMBIOS_TABLE_TYPE;
    SmbiosTableData->Header.Length = TotalSize;
    SmbiosTableData->Header.Handle = SMBIOS_HANDLE_PI_RESERVED;
    
    SmbiosTableData->Signature = ODOMETER_METRIC_SMBIOS_TABLE_SIGNATURE;
    SmbiosTableData->Version = 0;
    SmbiosTableData->FunctionNumber = 0; // Denotes Odometer data
    SmbiosTableData->MetricNumber = MetricNumber;
    
    CopyMem((VOID*)SmbiosTableData->MetricData, Buffer, BufferSize);
    
    
    Status = Smbios->Add( Smbios,
                          NULL,
                          &SmbiosTableData->Header.Handle,
                          (EFI_SMBIOS_TABLE_HEADER*)SmbiosTableData );
    DEBUG((DEBUG_INFO, "[LVIF-Odometer] Smbios Add Table Status - %r\n", Status));
    
    FreePool(SmbiosTableData);
    return Status;
}

/**
  @internal
  
    Gets CPU Up time from EC and publishs Smbios Table Type 141
    
    @param None

    @return EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
PublishSystemS0TimeMetric()
{
    EFI_STATUS Status;
    UINT32     S0Time;
    
    Status = OemPlatformGetS0Time(&S0Time);
    if(EFI_ERROR(Status)) {
        return Status;
    }
    
    Status = PublishOdometerSmbiosTable( SYSTEM_S0_TIME_METRIC_NUMBER, 
                                         &S0Time, 
                                         sizeof(S0Time) );
    return Status;
}

/**
  @internal
  
    Gets Vibration Shock event count from EC and publishs Smbios Table Type 141
    
    @param None

    @return EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
PublishVibrationShockMetric()
{
    EFI_STATUS Status;
    UINT32     VibrationShock;
    
    Status = OemPlatformGetVibrationShock(&VibrationShock);
    if(EFI_ERROR(Status)) {
        return Status;
    }
    
    Status = PublishOdometerSmbiosTable( VIBRATION_SHOCK_METRIC_NUMBER, 
                                         &VibrationShock,
                                         sizeof(VibrationShock) );
    return Status;
}

/**
  @internal
  
    Gets Thermal Throttling events count from EC and publishs Smbios Table Type 141
    
    @param None

    @return EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
PublishThermalThrottlingEventsMetric()
{
    EFI_STATUS Status;
    UINT32     ThermalThrottling;
    
    Status = OemPlatformGetThermalThrottlingEvents(&ThermalThrottling);
    if(EFI_ERROR(Status)) {
        return Status;
    }
    
    Status = PublishOdometerSmbiosTable( THERMAL_THROTTLING_EVENTS_METRIC_NUMBER, 
                                         &ThermalThrottling, 
                                         sizeof(ThermalThrottling) );
    return Status;
}

/**
  @internal
  
    Gets Battery cycles from EC and publishs Smbios Table Type 141
    
    @param None

    @return EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
PublishBatteryCyclesMetric()
{
    EFI_STATUS Status;
    UINT8      BatteryCount = 0;
    UINT32     *BatteryCycles;
    UINT8      Index;
    
    BatteryCount = OemPlatformGetBatteryCount();
    if(!BatteryCount) {
        return EFI_NOT_FOUND;
    }
    
    BatteryCycles = AllocateZeroPool(BatteryCount * sizeof(UINT32));
    if(BatteryCycles == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }
    
    for(Index=0; Index < BatteryCount; Index++) {
        BatteryCycles[Index] = OemPlatformGetBatteryCycles(Index);
    }
    
    Status = PublishOdometerSmbiosTable( BATTERY_CYCLES_METRIC_NUMBER, 
                                         BatteryCycles, 
                                         BatteryCount * sizeof(UINT32) );
    FreePool(BatteryCycles);
    return Status;
}

/**
    Resets all Odometer metrics that have reset capability
    
    @param This - EFI_LENOVO_ODOMETER_PROTOCOL interface

    @return EFI_STATUS
**/
EFI_STATUS
EFIAPI
OdometerResetMetrics(
    IN  EFI_LENOVO_ODOMETER_PROTOCOL    *This
)
{
    return OemPlatformResetLockMetrics(FALSE);
}

/**
  @internal
  
    Installs Odometer protocol which has API to reset the metrics
    
    @param None

    @return EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
InstallOdometerProtocol()
{
    EFI_STATUS                   Status;
    EFI_LENOVO_ODOMETER_PROTOCOL *OdometerProtocol;
    EFI_HANDLE                   Handle = NULL;
    EFI_GUID                     OdometerProtocolGuid = EFI_LENOVO_ODOMETER_PROTOCOL_GUID;
    
    
    OdometerProtocol = AllocatePool(sizeof(EFI_LENOVO_ODOMETER_PROTOCOL));
    if(OdometerProtocol == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }
    
    OdometerProtocol->ResetMetrics = OdometerResetMetrics;
    
    Status = gBS->InstallMultipleProtocolInterfaces ( &Handle,
                                                      &OdometerProtocolGuid,
                                                      OdometerProtocol,
                                                      NULL );
    return Status;
}

/**
    1. Installs Odometer Protocol
    2. Gathers Odometer Metrics data from EC and SSD. Then publishes
       Smbios Table Type 141 
    
    @param Event
    @param Context

    @retval   VOID
**/
VOID
EFIAPI
GetOdometerMetricsData (
    EFI_EVENT  Event,
    VOID       *Context
)
{
//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail >>*
    DEBUG((DEBUG_INFO, "[LVIF-Odometer] GetOdometerMetricsData Callback\n"));

    if( !CheckMfgDone() ) {    
//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail <<*
        InstallOdometerProtocol();
    }
    
    PublishSystemS0TimeMetric();
    PublishVibrationShockMetric();
    PublishThermalThrottlingEventsMetric();
    PublishBatteryCyclesMetric();
    PublishSsdReadWriteCountMetric();
    
    gBS->CloseEvent(Event);
}

/**
   ReadyToBoot event to lock odometer metrics

   @param Event
   @param Context
   
   @return None
**/
VOID
EFIAPI
OdometerLockMetrics(
    EFI_EVENT   Event, 
    VOID        *Context
)
{
	//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail >>++
    if ( CheckMfgDone() )
    {
    OemPlatformResetLockMetrics(TRUE);
        DEBUG((DEBUG_INFO,"LVIF-[Odometer] Lock Metrics\n"));
    }
	//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail <<++
    gBS->CloseEvent(Event);
    return;
}

/**
    Check SETUP Odometer option enabled or disabled
  
    @retval BOOLEAN
**/
BOOLEAN
EFIAPI
IsSetupOptionEnable()
{
    EFI_STATUS   Status;
    SETUP_DATA   gSetupData;
    UINTN        SetupDataSize = sizeof(SETUP_DATA);
    EFI_GUID     gSetupGuid = SETUP_GUID;
    BOOLEAN      OptionStatus = FALSE;
    
    Status = gRT->GetVariable( L"Setup",
                               &gSetupGuid,
                               NULL,
                               &SetupDataSize,
                               &gSetupData
                               );
    if(EFI_ERROR(Status))
        DEBUG((DEBUG_INFO,"LVIF-[Odometer] Get LNVOdometer Error\n"));
    
    if(gSetupData.LNVOdometer == 1)
        OptionStatus = TRUE;
    
    return OptionStatus;
}

/**
    Entry Point for OdometerMetrics driver

    @param  ImageHandle
    @param  SystemTable

    @retval EFI_STATUS
**/
EFI_STATUS
EFIAPI
OdometerMetricsEntry (
    IN  EFI_HANDLE          ImageHandle,
    IN  EFI_SYSTEM_TABLE    *SystemTable
)
{
    EFI_STATUS      Status;
    EFI_EVENT       Event;
    
    //Check Odometer Switch in SETUP
    if (!IsSetupOptionEnable())
        return EFI_SUCCESS;
    
    DEBUG((DEBUG_INFO,"[LVIF-Odometer] OdometerMetricsEntry()\n"));
    Status = EfiCreateEventReadyToBootEx( TPL_CALLBACK, 
                                          OdometerLockMetrics, 
                                          NULL, 
                                          &Event );
    
    Status = EfiNamedEventListen( &gAmiBdsAllDriversConnectedProtocolGuid,
                                  TPL_CALLBACK,
                                  GetOdometerMetricsData,
                                  NULL,
                                  NULL );
    return Status;
}
