//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

//*************************************************************************
// Revision History
// ----------------
// 
//**********************************************************************
#include "Efi.h"
#include "token.h"
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\ACPISupport.h>
#include <ACPI.h>
#include "Include\OA2RomHoleData.h"
#include <Protocol\RomHoleReplacementProtocol.h>


EFI_STATUS LibGetDsdt(EFI_PHYSICAL_ADDRESS *DsdtAddr, EFI_ACPI_TABLE_VERSION Version);
EFI_STATUS	UpdateAslNameObject(ACPI_HDR *PDsdt, UINT8 *ObjName, UINT64 Value);
UINT8 ChsumTbl(UINT8* TblStart, UINT32 BytesCount);


EFI_STATUS
GetFFSDataAddress(
 IN EFI_GUID    Guid,
 IN UINTN       FvAddress,
 OUT UINTN     *DateAddress,
 OUT UINTN      *DateSize
);

/**
    Procedure:   GetVirDeviceFlag
    Description:  
        
    @param void                          
    
    @retval BOOLEAN
    
**/
BOOLEAN
GetVirDeviceFlag(
)
{
    EFI_STATUS                  Status;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
    
    
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(!EFI_ERROR(Status))
    {
        Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
        if(!EFI_ERROR(Status))
            return  (BOOLEAN)SysManuSetting.Virtual_Device_Support; 
    }
    
	return FALSE;
}

/**
    Procedure:   LenovoVirtualDeviceMain
    Description: Virtual Device Main
        
    @param void                          
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LenovoVirtualDeviceMain()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    ACPI_HDR 					*PDsdt;
	EFI_PHYSICAL_ADDRESS		DsdtAddr;
    UINT8  Data = 0x1;
    
    
    //check virtual device support flag in rom hole
    if(!GetVirDeviceFlag())  return Status;   

    Status = LibGetDsdt(&DsdtAddr, EFI_ACPI_TABLE_VERSION_NONE);
  //  ASSERT_EFI_ERROR (Status);
	if(EFI_ERROR(Status)) {
        return  Status;
    }

    PDsdt = (ACPI_HDR*)DsdtAddr;
    Status = UpdateAslNameObject(PDsdt, "VDFG", Data);

    PDsdt->Checksum=0;
    PDsdt->Checksum=ChsumTbl((UINT8*)PDsdt,PDsdt->Length);
    
    return  Status;
}

/**
    Procedure:   Lenovo_VirDevice_Entry
    Description:  Update virtual device flag
        
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
Lenovo_VirDevice_Entry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = LenovoVirtualDeviceMain();
    
    return Status;
}
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

