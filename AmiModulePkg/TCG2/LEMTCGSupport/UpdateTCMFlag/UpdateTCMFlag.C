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
#include <Protocol\ACPISupport.h>
#include <ACPI.h>
#include <AmiTcg\TcgCommon12.h>

EFI_STATUS TcgUpdateAslNameObject(ACPI_HDR *PDsdt, UINT8 *ObjName, UINT64 Value);
EFI_STATUS TcgLibGetDsdt(EFI_PHYSICAL_ADDRESS *DsdtAddr, EFI_ACPI_TABLE_VERSION Version);
UINT8 ChsumTbl(UINT8* TblStart, UINT32 BytesCount);

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   Lenovo_VirDevice_Entry
//
// Description: Update virtual device flag
//
// Input:
//      command
// Output:
//      EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
UpdateFlageEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    ACPI_HDR                    *PDsdt;
    EFI_PHYSICAL_ADDRESS        DsdtAddr;
    UINT8                       TpmfName[5] = CONVERT_TO_STRING(TPMFNAME);
    UINT8                       TcmfName[5] = CONVERT_TO_STRING(TCMFNAME);

    Status = TcgLibGetDsdt(&DsdtAddr, EFI_ACPI_TABLE_VERSION_NONE);

    if(EFI_ERROR(Status)) {
        return  Status;
    }
    if(IsTcmSupportType()){
        PDsdt = (ACPI_HDR*)DsdtAddr;
        Status = TcgUpdateAslNameObject(PDsdt, TcmfName, 1);
        Status = TcgUpdateAslNameObject(PDsdt, TpmfName, 1);
        PDsdt->Checksum=0;
        PDsdt->Checksum=ChsumTbl((UINT8*)PDsdt,PDsdt->Length);
    }
    return  Status;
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

