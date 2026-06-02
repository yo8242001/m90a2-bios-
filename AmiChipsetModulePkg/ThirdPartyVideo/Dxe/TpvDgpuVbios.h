//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
#ifndef _TPV_DGPU_VBIOS_H_
#define _TPV_DGPU_VBIOS_H_

///
/// Switchable Graphics defines.
///
#define OPTION_ROM_SIGNATURE    0xAA55

// Function Prototype(s)
VOID 
EFIAPI
TpvDgpuVbios (
  IN EFI_EVENT        Event,
  IN VOID             *Context
);

#endif

