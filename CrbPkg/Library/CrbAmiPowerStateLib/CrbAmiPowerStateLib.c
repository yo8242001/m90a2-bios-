//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file
  Implementation of the AmiPowerStateLib library NULL instance
*/

#include <Library/AmiPowerStateLib.h>

/**
  Returns Platform power state

  @param AcConnected Pointer to where return AC connected state (TRUE - platform is connected to AC, FALSE otherwise)
  @param BatteryCharge Pointer to where return Battery charge (0 - no battery, 1..100 - battery charge in percents)

  @retval  EFI_SUCCESS  Returned power state is valid
  @retval  Other        Error occured during operation
*/
EFI_STATUS AmiGetPowerState (
	OUT BOOLEAN *AcConnected, 
	OUT UINT16 *BatteryCharge
)
{
    if (AcConnected != NULL)
        *AcConnected = TRUE;
        
    if (BatteryCharge != NULL)
        *BatteryCharge = 0;
    return EFI_SUCCESS;
}
