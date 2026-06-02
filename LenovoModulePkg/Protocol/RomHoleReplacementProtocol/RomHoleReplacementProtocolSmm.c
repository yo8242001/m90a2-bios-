//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\RomHoleReplacementProtocol.h>
#include "RomHoleReplacement.h"
#include <OA2RomHoleData.h>
#include <OA3RomHoleData.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------ 

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------


/**
    InSmmFunction

    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
InSmmFunction(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  Handle = NULL;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    LE_SLP20_ROMHOLE_DATA       *RomHoleReplaceBuff = NULL;
    UINTN                       RomHoleReplaceSize = 0;
    
    
    InitAmiSmmLib( ImageHandle, SystemTable );
    
    Status = RomHoleReplaceAllocatePool(sizeof(ROMHOLE_REPLACEMENT_PROTOCOL), &gRomHoleReplacementProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    gRomHoleReplacementProtocol->GetRomHoleReplacement = GetRomHoleReplacement;
    gRomHoleReplacementProtocol->SetRomHoleReplacement = SetRomHoleReplacement;
    gRomHoleReplacementProtocol->ResetRomHoleReplacement = ResetRomHoleReplacement;
    gRomHoleReplacementProtocol->GetSysManuSetting = GetSysManuSetting;
    
    // install AssetId protocol 
    Status = pSmst->SmmInstallProtocolInterface (
	                 &Handle,
	                 &gRomHoleReplacementSmmProtocolGuid, 
	                 EFI_NATIVE_INTERFACE,
	                 gRomHoleReplacementProtocol
                    );
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]RomHoleReplacementProtocolSmmEntry InstallProtocolInterface = %r \n", Status));
    
    return Status;
}

/**
    RomHoleReplacementProtocolSmmEntry
        Entry point for RomHole Replacement Protocol Smm

    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
RomHoleReplacementProtocolSmmEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    InitAmiLib(ImageHandle, SystemTable);
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
