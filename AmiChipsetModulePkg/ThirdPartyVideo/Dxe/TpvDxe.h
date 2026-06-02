//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
#ifndef _TPV_DXE_H_
#define _TPV_DXE_H_
#include <Efi.h>
#include <Token.h>
#include <Dxe.h>
#include <AmiDxeLib.h>
#include <AmiCspLib.h>
#include <AmiHobs.h>
#include <SetupVariable.h>
#include <AmiSaRegsHostBridge.h>
#if ( defined(CSM_SUPPORT) && (CSM_SUPPORT != 0) )
#include <Protocol/LegacyBios.h>
#endif
#include <Library/UefiLib.h>
#include <SaConfigHob.h>
#include <Guid/HobList.h>
#include <Library/HobLib.h>
#include <Library/PchInfoLib.h>
#include <Library/AmiChipsetIoLib.h>
#include <CommonDefinitions.h>
#include <Protocol/SaNvsArea.h>
#include <Protocol/PlatformNvsArea.h>
#include <Library/PcdLib.h>
#include <PcieRegs.h>

#include <TpvAcpiTables.h>
#include <TpvAcpiS3Save.h>
#include <TpvDgpuVbios.h>

//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)
#define NVIDIA_VID              0x10DE
#define NVOPT_SSID_OFFSET       0x40

#define AMD_SVID_OFFSET         0x4C
#define AMD_SDID_OFFSET         0x4E
#define AMD_VID                 0x1002

#endif

