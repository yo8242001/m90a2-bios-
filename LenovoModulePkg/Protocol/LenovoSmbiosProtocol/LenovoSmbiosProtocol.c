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
#include <Protocol\Smbios.h>
#include <Protocol\AmiSmbios.h>
#include <Protocol\LenovoSmbios.h>
#include <Library\LnvSmbiosLib.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

// Function Definitions
//------------------------------------------------------------------------------

/**
    CutOffStringToLimitedLength

    @param LENOVO_SMBIOS_PROTOCOL *This,
    @param UINT8                  Type,
    @param UINT8                  Instance,
    @param UINTN                  StringNumber,
    @param UINTN                  Length
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CutOffStringToLimitedLength(
    IN CONST LENOVO_SMBIOS_PROTOCOL *This,
    IN       UINT8                  Type,
    IN       UINT8                  Instance,
    IN       UINTN                  StringNumber,
    IN       UINTN                  Length
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    AMI_SMBIOS_PROTOCOL             *gAmiSmbiosProtocol = NULL;
    EFI_SMBIOS_PROTOCOL             *gEfiSmbiosProtocol = NULL;
    UINT8                           *BufferPtr = NULL;
    UINT16                          BufferSize = 0;
    UINT16                          EfiHandle;
    UINTN                           StringNum = StringNumber;
    UINTN                           OemStrLength = Length + 1;  //null-terminated
    CHAR8                           *OemString = NULL;
    
    
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &gAmiSmbiosProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = gAmiSmbiosProtocol->SmbiosUpdateHeader();
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol(&gEfiSmbiosProtocolGuid, NULL, &gEfiSmbiosProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = gAmiSmbiosProtocol->SmbiosReadStrucByType(Type, Instance, &BufferPtr, &BufferSize);
    if(EFI_ERROR(Status)) return Status;
    
    EfiHandle = ((SMBIOS_STRUCTURE_HEADER *)BufferPtr)->Handle;
    if(!LnvFindString(&BufferPtr, (UINT8)StringNum)) return EFI_NOT_FOUND;
    
    if(Strlen((char*)BufferPtr) <= Length) return EFI_ALREADY_STARTED;
    
    Status = pBS->AllocatePool(EfiBootServicesData, OemStrLength, &OemString);
    pBS->SetMem(OemString, OemStrLength, 0);
    MemCpy(OemString, BufferPtr, Length);
    
    Status = gEfiSmbiosProtocol->UpdateString(gEfiSmbiosProtocol, &EfiHandle, &StringNum, OemString);
    
    if(BufferPtr != NULL) pBS->FreePool(BufferPtr);
    if(OemString != NULL) pBS->FreePool(OemString);
    
    Status = gAmiSmbiosProtocol->SmbiosUpdateHeader();
    if(EFI_ERROR(Status)) return Status;
    
    return Status;
}

/**
    LenovoSmbiosProtocolEntry

    @param EFI_HANDLE       ImageHandle,
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LenovoSmbiosProtocolEntry(
  IN EFI_HANDLE       ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_HANDLE                      Handle = NULL;
    LENOVO_SMBIOS_PROTOCOL          *gLenovoSmbiosProtocol = NULL;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LENOVO_SMBIOS_PROTOCOL), (VOID**)&gLenovoSmbiosProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    gLenovoSmbiosProtocol->CutOffStringToLimitedLength = CutOffStringToLimitedLength;
    
    // install protocol
    Status = pBS->InstallProtocolInterface (
                        &Handle,
                        &gLenovoSmbiosProtocolGuid, 
                        EFI_NATIVE_INTERFACE,
                        gLenovoSmbiosProtocol
                    );
    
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
