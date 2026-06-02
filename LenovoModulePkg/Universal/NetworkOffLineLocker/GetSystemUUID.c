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

//******************************************************************************
// $Header:\LenovoPkg\Universal\NetworkOffLineLocker\GetSystemUUID.c   2013/02/07 13:23:16 lucifer $
//
// $Revision: 1 $
//
// $Date: 2013/02/07 13:23:16
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\NetworkOffLineLocker\GetSystemUUID.c $
//
// 1. 2013/02/07 13:23:16    lucifer
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: GetSystemUUID.c
//
// Description: 
//        
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\SMBios.h>
#include <Protocol\AmiSmbios.h>
#include <Library\LnvSmbiosLib.h>

//----------------------------------------------------------------------
// External Function/Variable Declaration
//---------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------
 
/**
    Procedure:   GetSystemUUID
    Description:  
    
    @param[in] EFI_GUID *uuid
    
    @retval     

**/
EFI_STATUS GetSystemUUID( EFI_GUID *uuid)
{
    EFI_STATUS  Status = EFI_NOT_FOUND;
    UINT8       *StructureFoundPtr = NULL;
    UINT8       *DataPtr = NULL;
    UINT8       *SmbiosDataTable = NULL;
    AMI_SMBIOS_PROTOCOL         *AmiSmbiosProtocol = NULL;
    SMBIOS_TABLE_ENTRY_POINT    *SmbiosTableEntryPoint = NULL;

    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if (EFI_ERROR(Status)) return Status;

    SmbiosTableEntryPoint = AmiSmbiosProtocol->SmbiosGetTableEntryPoint();
    if(SmbiosTableEntryPoint == NULL){
        ASSERT(FALSE);
        return EFI_NOT_READY;
    }
    SmbiosDataTable = (UINT8*)SmbiosTableEntryPoint->TableAddress;

    //get SMBIOS UUID (type 1)
    if (LnvFindStructureType(&SmbiosDataTable, &StructureFoundPtr, 1, 1)) { 
        DataPtr = StructureFoundPtr;
        DataPtr += 0x8; //offset 8 : UUID
        pBS->CopyMem(uuid, DataPtr, sizeof(EFI_GUID));
        Status = EFI_SUCCESS;
    }
    return Status;
}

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
