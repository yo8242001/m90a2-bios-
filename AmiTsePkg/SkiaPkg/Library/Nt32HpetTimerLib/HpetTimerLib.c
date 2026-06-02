/** @file
  A non-functional instance of the Timer Library.

  Copyright (c) 2007 - 2010, Intel Corporation. All rights reserved.<BR>
  This program and the accompanying materials
  are licensed and made available under the terms and conditions of the BSD License
  which accompanies this distribution.  The full text of the license may be found at
  http://opensource.org/licenses/bsd-license.php.

  THE PROGRAM IS DISTRIBUTED UNDER THE BSD LICENSE ON AN "AS IS" BASIS,
  WITHOUT WARRANTIES OR REPRESENTATIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED.

**/
#include "Hpet.h"
#include <Uefi.h>
#include <IndustryStandard/Acpi.h>
#include <IndustryStandard/HighPrecisionEventTimerTable.h>
#include <Library/BaseLib.h>
#include <Library/IoLib.h>
#include <Library/TimerLib.h>


#if     _MSC_VER   
unsigned __int64 __rdtsc(void);
#else           
UINT64 __rdtsc ( VOID );
#endif

extern EFI_BOOT_SERVICES  *gBS;


/**
  Stalls the CPU for at least the given number of nanoseconds.

  Stalls the CPU for the number of nanoseconds specified by NanoSeconds.

  @param  NanoSeconds The minimum number of nanoseconds to delay.

  @return The value of NanoSeconds inputted.

**/
#if     _MSC_VER  // Multiple definitions
UINTN
EFIAPI
NanoSecondDelay (
  IN      UINTN                     NanoSeconds
  )
{
  // TODO: Implement
  return NanoSeconds;
}
#endif // Multiple definitions

/**
  Stalls the CPU for at least the given number of microseconds.

  Stalls the CPU for the number of microseconds specified by MicroSeconds.

  @param  MicroSeconds  The minimum number of microseconds to delay.

  @return The value of MicroSeconds inputted.

**/
#if     _MSC_VER  // Multiple definitions
UINTN
EFIAPI
MicroSecondDelay (
  IN      UINTN                     MicroSeconds
  )
{
  return NanoSecondDelay (MicroSeconds * 1000);
}
#endif // Multiple definitions

/**
  Retrieves the current value of a 64-bit free running performance counter.

  The counter can either count up by 1 or count down by 1. If the physical
  performance counter counts by a larger increment, then the counter values
  must be translated. The properties of the counter can be retrieved from
  GetPerformanceCounterProperties().

  @return The current value of the free running performance counter.

**/
#if     _MSC_VER  // 
UINT64
EFIAPI
GetPerformanceCounter (
  VOID
  )
{

    return __rdtsc();
}
#endif 

/**
  Retrieves the 64-bit frequency in Hz and the range of performance counter
  values.

  If StartValue is not NULL, then the value that the performance counter starts
  with immediately after is it rolls over is returned in StartValue. If
  EndValue is not NULL, then the value that the performance counter end with
  immediately before it rolls over is returned in EndValue. The 64-bit
  frequency of the performance counter in Hz is always returned. If StartValue
  is less than EndValue, then the performance counter counts up. If StartValue
  is greater than EndValue, then the performance counter counts down. For
  example, a 64-bit free running counter that counts up would have a StartValue
  of 0 and an EndValue of 0xFFFFFFFFFFFFFFFF. A 24-bit free running counter
  that counts down would have a StartValue of 0xFFFFFF and an EndValue of 0.

  @param  StartValue  The value the performance counter starts with when it
                      rolls over.
  @param  EndValue    The value that the performance counter ends with before
                      it rolls over.

  @return The frequency in Hz.

**/
#if     _MSC_VER  // 
UINT64
EFIAPI
GetPerformanceCounterProperties (
  OUT      UINT64                    *StartValue,  OPTIONAL
  OUT      UINT64                    *EndValue     OPTIONAL
  )
{  
  // TODO: Verify
  UINT64          Frequency;
//  UINT64			StartTick;
//  UINT64			EndTick;

  
  if (StartValue != NULL) {
    *StartValue = 0ULL;
  }
  if (EndValue != NULL) {
    *EndValue = (UINT64)-1LL;
  }
  /*
  StartTick = GetPerformanceCounter();
  gBS->Stall(1000);	// 1 milli Delay
  EndTick = GetPerformanceCounter();
  // Period will be in fs so we must take 10^15 / clock period for Hz
  Frequency = MultU64x32 ((EndTick-StartTick),1000);
*/
  Frequency = 2600000000;
  
  return Frequency;
}
#endif


/**
  Converts elapsed ticks of performance counter to time in nanoseconds.

  This function converts the elapsed ticks of running performance counter to
  time value in unit of nanoseconds.

  @param  Ticks     The number of elapsed ticks of running performance counter.

  @return The elapsed time in nanoseconds.

**/
UINT64
EFIAPI
GetTimeInNanoSecond (
  IN      UINT64                     Ticks
  )
{
  UINT64  Frequency;
  UINT64  NanoSeconds;
  UINT64  Remainder;
  INTN    Shift;

  Frequency = GetPerformanceCounterProperties (NULL, NULL);
  
  //
  //          Ticks
  // Time = --------- x 1,000,000,000
  //        Frequency
  //
  NanoSeconds = MultU64x32 (DivU64x64Remainder (Ticks, Frequency, &Remainder), 1000000000u);
  
  //
  // Ensure (Remainder * 1,000,000,000) will not overflow 64-bit.
  // Since 2^29 < 1,000,000,000 = 0x3B9ACA00 < 2^30, Remainder should < 2^(64-30) = 2^34,
  // i.e. highest bit set in Remainder should <= 33.
  //
  Shift = MAX (0, HighBitSet64 (Remainder) - 33);
  Remainder = RShiftU64 (Remainder, (UINTN) Shift);
  Frequency = RShiftU64 (Frequency, (UINTN) Shift);
  NanoSeconds += DivU64x64Remainder (MultU64x32 (Remainder, 1000000000u), Frequency, NULL);
  
  return NanoSeconds;
}

/*
static
UINTN
GetHpetBaseAddress (
  VOID
  )
{
  EFI_STATUS                                        Status;
  EFI_ACPI_SUPPORT_PROTOCOL                         *As;
  INTN                                              Index;
  EFI_ACPI_DESCRIPTION_HEADER                       *pDescHeader;
  EFI_ACPI_HIGH_PRECISION_EVENT_TIMER_TABLE_HEADER  *pHpetTableHeader;
  EFI_ACPI_TABLE_VERSION                            TableVersion;
  UINTN                                             TableHandle;
  BOOLEAN                                           TableFound;

  TableFound = FALSE;
  As = NULL;
  pDescHeader = NULL;
  pHpetTableHeader = NULL;

  #if APTIO
  gBS = pBS;
  #endif

  Status = gBS->LocateProtocol (
                  &gEfiAcpiSupportProtocolGuid,
                  NULL,
                  (VOID**) &As
                  );
  
  if (!EFI_ERROR (Status)) {
    for (Index = 0; !EFI_ERROR (Status) && !TableFound; ++Index) {
      Status = As->GetAcpiTable (
                     As,
                     Index,
                     (VOID**) &pDescHeader,
                     &TableVersion,
                     &TableHandle
                     );
      
      if (!EFI_ERROR (Status)) {
        if (EFI_ACPI_3_0_HIGH_PRECISION_EVENT_TIMER_TABLE_SIGNATURE == pDescHeader->Signature) {
          TableFound = TRUE;
        }
      }
    }
  }

  if (TableFound) {
    UINTN  HpetBaseAddress;
    pHpetTableHeader = (EFI_ACPI_HIGH_PRECISION_EVENT_TIMER_TABLE_HEADER*) pDescHeader;
    HpetBaseAddress = pHpetTableHeader->BaseAddressLower32Bit.Address;
    return HpetBaseAddress;
  }
  
  return 0;
}

static
VOID
HpetInit (
  VOID
  )
{
  // $$RG$$ modified begin
  // TODO: Do not hard-code
//  mHpetBaseAddress = GetHpetBaseAddress ();
  mHpetBaseAddress = HPET_BASE_ADDRESS;
  // $$RG$$ modified end

  //
  // Enable HPET Up-Counter
  //
  mHpetGeneralConfiguration.Uint64 = MmioRead64 (mHpetBaseAddress + HPET_GENERAL_CONFIGURATION_OFFSET);
  mHpetGeneralConfiguration.Bits.MainCounterEnable = 0x1;
  MmioWrite64 (mHpetBaseAddress + HPET_GENERAL_CONFIGURATION_OFFSET, mHpetGeneralConfiguration.Uint64);

  mTimerInitialized = TRUE;
}
*/