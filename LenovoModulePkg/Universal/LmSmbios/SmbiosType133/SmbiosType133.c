//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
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
// $Header:\LenovoPkg\Universal\LmSmbios\SmbiosType133\SmbiosType133.c   2013/7/18 10:03:37    Ivan $
//
// $Revision: 1.0 $
//
// $Date:2013/7/18 10:03:37  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LmSmbios\SmbiosType133\SmbiosType133.c $
//
// 1. 2013/7/18 10:03:37    Ivan
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SmbiosType133.c
//
// Description: 
//      create smbios type 133 table
//
//<AMI_FHDR_END>
//******************************************************************************


//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Efi.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <Protocol\AmiSmbios.h>
#include "SmbiosType133.h"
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
    Procedure:   SmbiosType133Main
    Description: SmbiosType133  Main
        
    @param void                          
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SmbiosType133Main()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    WIRELESS_DEVICE_AUTHEN  Smbios133;
    AMI_SMBIOS_PROTOCOL     *AmiSmbiosProtocol = NULL;
    UINT8   DescriptionStr [14] =
                        { 'K', 'H', 'O', 'I', 'H', 'G', 'I', 'U', 'C', 'C', 'H', 'H', 'I', 'I' };
    
    
    Smbios133.Type = 0x85;
    Smbios133.Length = 0x5;
    Smbios133.Handle = 0;
    Smbios133.Description = 1;
    Smbios133.Zero = 0000;

    MemCpy ( Smbios133.DescriptionStr, \
             DescriptionStr, \
             sizeof(DescriptionStr) );
    
    Status = pBS->LocateProtocol (  &gAmiSmbiosProtocolGuid, \
                                    NULL, \
                                    &AmiSmbiosProtocol);
    
    Status = AmiSmbiosProtocol->SmbiosAddStructure(   (UINT8 *)&Smbios133, \
                                                    sizeof(WIRELESS_DEVICE_AUTHEN) );
    
    return  Status;
}

/**
    Procedure:   SmbiosType133_EntryPoint
    Description:  when supported wireless device plugged ,bios will
                  create smbios type 133 table
                  
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SmbiosType133_EntryPoint(
    IN EFI_HANDLE         ImageHandle,
    IN EFI_SYSTEM_TABLE   *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    Status = SmbiosType133Main();
    
    return Status;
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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
