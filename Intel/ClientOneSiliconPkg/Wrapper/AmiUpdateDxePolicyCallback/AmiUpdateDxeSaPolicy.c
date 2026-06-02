//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiUpdateDxeSaPolicy.c
    AmiUpdateDxeSaPolicy driver to update Sa policy during Dxe.

**/

#include <Efi.h>
#include <Token.h>
#include <Setup.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiLib.h>
#include <Library/CpuPlatformLib.h>
#include <Library/IoLib.h>
#include <Library/AmiBoardInfoLib.h>
#include <Library/AmiOemUpdateDxePolicyLib.h>
#include <Protocol/SaPolicy.h>
#include <Register/SaRegsHostBridge.h>
#include <CpuRegs.h>

/**
    Ami DXE driver to update Sa policy during Dxe

    @param[in]  Event                  The Event this notify function registered to.
    @param[in]  Context                Pointer to the context data.
    @retval EFI_SUCCESS Update complete.
                     
**/

EFI_STATUS
EFIAPI
AmiUpdateDxeSaPolicy(
    IN EFI_EVENT                Event,
    IN VOID                     *Context
)
{
    EFI_STATUS              Status;
    UINT16                  BoardId;
    SA_POLICY_PROTOCOL      *SaPolicy;
    MEMORY_DXE_CONFIG       *MemoryDxeConfig= NULL;
    CPU_SKU                 CpuSku;

    DEBUG ((EFI_D_INFO, "AmiUpdateDxeSaPolicy Start.\n"));

    Status = AmiGetBoardInfo(&BoardId);
    ASSERT_EFI_ERROR(Status);

    Status = gBS->LocateProtocol (&gSaPolicyProtocolGuid, NULL, (VOID **) &SaPolicy);
    ASSERT_EFI_ERROR(Status); 

    Status = GetConfigBlock((VOID *)SaPolicy, &gMemoryDxeConfigGuid, (VOID *)&MemoryDxeConfig);
    ASSERT_EFI_ERROR(Status);

    CpuSku = GetCpuSku ();

    if ((CpuSku == EnumCpuUlx) || (CpuSku == EnumCpuUlt)) {
        MemoryDxeConfig->ChannelASlotMap = 0x01;
        MemoryDxeConfig->ChannelBSlotMap = 0x01;
    } else {
        MemoryDxeConfig->ChannelASlotMap = 0x03;
        MemoryDxeConfig->ChannelBSlotMap = 0x03;
    }
    DEBUG ((EFI_D_INFO, "Override MemoryDxeConfig->ChannelASlotMap: %X\n",MemoryDxeConfig->ChannelASlotMap));
    DEBUG ((EFI_D_INFO, "Override MemoryDxeConfig->ChannelBSlotMap: %X\n",MemoryDxeConfig->ChannelBSlotMap));

#ifndef AMI_CRB_EC_SUPPORT_FLAG
    if (NB_DIMM_SMBUS_ADDRESS_OVERRIDE) {
        MemoryDxeConfig->SpdAddressTable[0] = NB_DIMM0_SMBUS_ADDRESS;
        MemoryDxeConfig->SpdAddressTable[1] = NB_DIMM1_SMBUS_ADDRESS;
        MemoryDxeConfig->SpdAddressTable[2] = NB_DIMM2_SMBUS_ADDRESS;
        MemoryDxeConfig->SpdAddressTable[3] = NB_DIMM3_SMBUS_ADDRESS;
        DEBUG ((EFI_D_INFO, "Override MemoryDxeConfig->SpdAddressTable[0]: %X\n",MemoryDxeConfig->SpdAddressTable[0]));
        DEBUG ((EFI_D_INFO, "Override MemoryDxeConfig->SpdAddressTable[1]: %X\n",MemoryDxeConfig->SpdAddressTable[1]));
        DEBUG ((EFI_D_INFO, "Override MemoryDxeConfig->SpdAddressTable[2]: %X\n",MemoryDxeConfig->SpdAddressTable[2]));
        DEBUG ((EFI_D_INFO, "Override MemoryDxeConfig->SpdAddressTable[3]: %X\n",MemoryDxeConfig->SpdAddressTable[3]));
    }
#endif
    
    AmiOemUpdateDxeSaPolicy(SaPolicy, BoardId);

    DEBUG ((EFI_D_INFO, "AmiUpdateDxeSaPolicy End.\n"));

    gBS->CloseEvent (Event);
    
    return EFI_SUCCESS;
}
