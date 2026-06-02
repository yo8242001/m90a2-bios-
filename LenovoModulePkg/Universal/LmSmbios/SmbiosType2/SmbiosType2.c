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
// $Header:LenovoPkg\Universal\LmSmbios\SmbiosType11\SmbiosType2.c   2017/01/16 13:24:58 $
//******************************************************************************
// Revision History
// ----------------
// 1. 2017/01/16 19:20:58   init
// 2.  
// 
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <Efi.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\Smbios.h>
#include <Protocol\AmiSmbios.h>
#include <Setup.h>
#include <GenericVar.h>
#include "SmbiosType2.h"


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
    Procedure:   SmbiosType2Main
    Description: SmbiosType2  Main
        
    @param void                          
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SmbiosType2Main()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       StringNumber = 0;
    AMI_SMBIOS_PROTOCOL         *AmiSmbiosProtocol = NULL;
    EFI_SMBIOS_PROTOCOL         *gEfiSmbiosProtocol = NULL;
    UINT8                       *StructureFoundPtr = NULL;
    UINT16                      StructureSize = 0;
    UINT16                      Type2Handle = 0;
    CHAR8                       *Type2Product = CONVERT_TO_STRING(SmbiosType2_Product);
    CHAR8                       *Type2String2 = NULL;
    
    
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = AmiSmbiosProtocol->SmbiosUpdateHeader();
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol(&gEfiSmbiosProtocolGuid, NULL, &gEfiSmbiosProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    if(!EFI_ERROR(AmiSmbiosProtocol->SmbiosReadStrucByType(2, 1, &StructureFoundPtr, &StructureSize))){
        Type2Handle = ((SMBIOS_STRUCTURE_HEADER *)(StructureFoundPtr))->Handle;
        
        //Update Offset 05h Product
        Status = pBS->AllocatePool(EfiBootServicesData, 0x100, &Type2String2);
        pBS->SetMem(Type2String2, 0x100, 0);
        
        //BoardId
        //Type2Product = "4567";
        
        Sprintf(Type2String2, "%s", Type2Product);
        
        StringNumber = 2;
        Status = gEfiSmbiosProtocol->UpdateString(gEfiSmbiosProtocol, &Type2Handle, &StringNumber, Type2String2);
        if(Type2String2) pBS->FreePool(Type2String2);
    }
    
    if(StructureFoundPtr) pBS->FreePool(StructureFoundPtr);
    
    return EFI_SUCCESS;
}

/**
    Procedure:   SmbiosType2_EntryPoint
    Description: SmbiosType2 driver entry point
        
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmbiosType2_EntryPoint(
	IN EFI_HANDLE           ImageHandle,
	IN EFI_SYSTEM_TABLE     *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    Status = SmbiosType2Main();
    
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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
