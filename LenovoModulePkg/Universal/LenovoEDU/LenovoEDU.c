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
// $Header:\LenovoPkg\Universal\LenovoEDU\LenovoEDU.c   2013/02/07 13:23:16 lucifer $
//
// $Revision: 1 $
//
// $Date: 2013/02/07 13:23:16
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LenovoEDU\LenovoEDU.c $
//
// 1. 2013/02/07 13:23:16    lucifer
//   Initial Version.
//
//******************************************************************************
/**
    Name: LenovoEDU.c
    Description:
    
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include <DXE.h>
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <OA2RomHoleData.h>
#include <Library\LEMBSPLib.h>
#include <Library\OEMEMLib.h>
#include <Protocol\Variable.h>
#include <Protocol\AmiSmbios.h>
#include "LenovoEDU.h"
#include "GenericVar.h"
#include <Protocol\RomHoleReplacementProtocol.h>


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
    Procedure:   SetOEMString
    Description: A string flag which is defined as "scre++" should be filled in SMBIOS type 12
       
    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SetOEMType12String(
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT16                          Type12Handle = 0; 
    UINTN                           NewType12StructSize = 0;
    UINT8                           *OldType12Buffer = NULL;
    UINT16                          OldType12Size = 0;
    CHAR8                           *Type12String = "scre++";
    CHAR8                           *StringPtr = NULL;
    EFI_GUID                        gAmiSmbiosProtocolGuid  = AMI_SMBIOS_PROTOCOL_GUID;
    AMI_SMBIOS_PROTOCOL             *AmiSmbiosProtocol = NULL;
    SMBIOS_TYPE12_STRUCTURE         *NewType12Buffer = NULL;
    
    
    Status = pBS->LocateProtocol(&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = AmiSmbiosProtocol->SmbiosUpdateHeader();
    if(EFI_ERROR(Status)) return Status;
    
    Status = AmiSmbiosProtocol->SmbiosReadStrucByType(12, 1, &OldType12Buffer, &OldType12Size);
    if(EFI_ERROR(Status)) return Status;
    
    Type12Handle = ((SMBIOS_STRUCTURE_HEADER *)(OldType12Buffer))->Handle; //get handle
    
    // Allocate new type 12 buffer
    NewType12StructSize = sizeof(SMBIOS_TYPE12_STRUCTURE)+ Strlen(Type12String) + 2;  // +2 for double zero terminator
    Status = pBS->AllocatePool(EfiBootServicesData, NewType12StructSize, (VOID**)&NewType12Buffer);
    if(EFI_ERROR(Status)){
        NewType12Buffer = NULL;
        NewType12StructSize = 0;
        
        LEM_DEBUG (( DEBUG_VERBOSE, "Memory allocation failed. Exit\n"));
        return EFI_OUT_OF_RESOURCES;
    }
    MemSet(NewType12Buffer, NewType12StructSize, 0x00); //clear new type 12 memory
    
    // Fill new Type12 structure
    NewType12Buffer->Header.Type = 12;
    NewType12Buffer->Header.Length = sizeof(SMBIOS_TYPE12_STRUCTURE);
    NewType12Buffer->Header.Handle = Type12Handle;
    NewType12Buffer->Count = 1;  //string count is 1
    StringPtr = (CHAR8*)((UINT32)NewType12Buffer + NewType12Buffer->Header.Length);
    MemCpy(StringPtr , Type12String , Strlen(Type12String));
    
    // Add new type12 structure
    Status = AmiSmbiosProtocol->SmbiosWriteStructure(Type12Handle, (UINT8*)NewType12Buffer, (UINT16)NewType12StructSize);
    
    if(NewType12Buffer) pBS->FreePool(NewType12Buffer);
    
    return Status;
}

/**
    Procedure:   SetEDUSupportVAR
    Description: the variable will be used in security.vfr
       
    @param [in] UINT8 Data
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SetEDUSupportVAR(
  IN  UINT8 Data
)
{
    EFI_STATUS   Status;
    LEM_EDU_SUPPORT  EDUSupport;
    
    EDUSupport.EduSupportFlag = Data;
    
    Status = pRS->SetVariable( \
    			LemEDUSupportVar, \
                &gLenovoGlobalVariableGuid, \
                VARATTRIBUTES_NV_BS,\
                sizeof(LEM_EDU_SUPPORT),
                &EDUSupport
                );

    return  Status;
}

/**
    Procedure:   EDUSupportSet
    Description: lenovo bit15 of System Manufacturing Setting Data to identify this platform is EDU PC or not
       
    @param
    
    @retval EFI_STATUS
    
**/
BOOLEAN
IsLenovoEDUSupported(
)
{
    EFI_STATUS                      Status;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
    
    
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(!EFI_ERROR(Status))
    {
        Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
        if(!EFI_ERROR(Status))
        {
            return (BOOLEAN)(SysManuSetting.EDUcation_Mode);
        }
    }
    
    return FALSE;
}

/**
    Procedure:   LenovoEDUMain
    Description: lenovo EDU Main
       
    @param VOID
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LenovoEDUMain()
{
    EFI_STATUS  Status;
    
    
//    if(LEMIsCsmOff())  return EFI_SUCCESS;
    
    // set the string scre++ for some AP
    Status = SetOEMType12String();
    
    // checck bit15 of System Manufacturing Setting Data
    if(!(IsLenovoEDUSupported())) 
    {
        Status = SetEDUSupportVAR(0x00);
        return EFI_SUCCESS;
    }
    
    // Set EDU support variable
    Status = SetEDUSupportVAR(0x01); 
    
    return  EFI_SUCCESS;
}

/**
    Procedure:   LenovoEDUEntry
    Description: lenovo EDU support entry
       
    @param [in]EFI_HANDLE       ImageHandle,
    @param [in]EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LenovoEDUEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = LenovoEDUMain();
    
    return EFI_SUCCESS;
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
