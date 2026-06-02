//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file AmiOemPolicyUpdateDxeLibNull.c
    AmiOemPolicyUpdateDxeLib library to update RC policy during Dxe.

**/
#include <token.h>
#include <AmiCspLib.h>
//#include <AmiDxeLib.h>
#include <Protocol/SaPolicy.h>
#include <Protocol/PchPolicy.h>
#include <Protocol/CpuPolicyProtocol.h>

/**
    Oem hook library to update Sa policy during Dxe

    @param SaPolicy     The pointer to get SA Policy protocol instance
    @param BoardId      An unsigned integer represent the board id.
    @retval EFI_SUCCESS Update complete.
                     
**/

EFI_STATUS
EFIAPI
AmiOemUpdateDxeSaPolicy( 
    IN OUT  SA_POLICY_PROTOCOL  *SaPolicy,
    IN UINT16                   BoardId
)
{

    EFI_STATUS              Status;
    MEMORY_DXE_CONFIG       *MemoryDxeConfig= NULL;

    DEBUG((-1,"AmiOemUpdateDxeSaPolicy Entry.\n"));

    Status = GetConfigBlock((VOID *)SaPolicy, &gMemoryDxeConfigGuid, (VOID *)&MemoryDxeConfig);
    ASSERT_EFI_ERROR(Status);

    if ( !EFI_ERROR(Status)){
        MemoryDxeConfig->ChannelASlotMap = 0x01;
        MemoryDxeConfig->ChannelBSlotMap = 0x01;
    }
	
    return EFI_SUCCESS;
}



/** @file AmiOemUpdateDxePchPolicy.c
    AmiOemUpdateDxePchPolicy library to update Cpu policy during Dxe.

**/

/**
    Oem hook library to update Pch policy during Dxe

    @param PchPolicy The pointer to get PCH Policy protocol instance
    @param BoardId      An unsigned integer represent the board id.
    @retval EFI_SUCCESS Update complete.
                     
**/

EFI_STATUS
EFIAPI
AmiOemUpdateDxePchPolicy( 
    IN OUT  PCH_POLICY_PROTOCOL *PchPolicy,
    IN UINT16                       BoardId
)
{
    return EFI_SUCCESS;
}

/**
    Oem hook library to update Cpu policy during Dxe

    @param DxeCpuPolicy The pointer to get CPU Policy protocol instance
    @param BoardId      An unsigned integer represent the board id.
    @retval EFI_SUCCESS Update complete.
                     
**/

EFI_STATUS
EFIAPI
AmiOemUpdateDxeCpuPolicy( 
    IN OUT  DXE_CPU_POLICY_PROTOCOL *DxeCpuPolicy,
    IN UINT16                       BoardId
)
{
    return EFI_SUCCESS;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
