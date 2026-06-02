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
// $Header:LenovoPkg\Universal\LmSmbios\SmbiosType3\SmbiosType3.c   2013/11/07 14:22:11 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/11/07 10:22:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\LmSmbios\SmbiosType3\SmbiosType3.c $
//
// 1. 2013/11/07 10:22:11 Cliff $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SmbiosType3.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

#include <AmiDxeLib.h>
#include <Token.h>
#include <Efi.h>
#include "FFS.h"
#include <Setup.h>
#include "Protocol\SMBios.h"
#include "Protocol\SmbiosGetFlashDataProtocol.h"
#include "Protocol\FirmwareVolume.h"
#include "SmbiosType3.h"
#include <Protocol\AmiSmbios.h>
#include "Smbios\SmbiosDmiEdit\SmbiosDmiEdit.h"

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
    Procedure:   GetStringFieldFromType
    Description: Get string size and base address in smibios memory
        
    @param [in]   VOID        *SrcBase,                  
    @param [in]   UINT16      SrcSize,                 
    @param [in]   UINT16      SearchType,                
    @param [in]   UINT16      FiledOffset,                
    @param [out]  VOID        **FieldBase,               
    @param [out]  UINT8       *FieldSize                 
    
    @retval VOID         **FieldBase
            UINT8        *FieldSize
**/
EFI_STATUS
GetStringFieldFromType(
    IN      VOID        *SrcBase,
    IN      UINT16      SrcSize,
    IN      UINT16      SearchType,
    IN      UINT16      FiledOffset,
    OUT     VOID        **FieldBase,
    OUT     UINT8       *FieldSize
)
{
    UINT8     *BufferPtr = (UINT8*)SrcBase;
    UINT8     StringSize,i;

    if(FiledOffset<1)  return EFI_NOT_FOUND;
    
    BufferPtr += ((SMBIOS_STRUCTURE_HEADER *)BufferPtr)->Length;
    
    for (i = 1; i < FiledOffset; i++) {
        StringSize = (UINT8)(Strlen(BufferPtr) + 1);       // Size including string NULL terminator
                
        BufferPtr += StringSize;
    }

    StringSize = (UINT8)(Strlen(BufferPtr) + 1);

    pBS->AllocatePool(EfiBootServicesData, StringSize, FieldBase);
    MemCpy((UINT8*)*FieldBase,(UINT8*)BufferPtr,StringSize);
    *FieldSize=StringSize;
    return EFI_SUCCESS;
}

/**
    Procedure:   UserHasUpdateType3SS
    Description: Check if user has update the SS or not
        
    @param[in]  AMI_SMBIOS_PROTOCOL     *AmiSmbiosProtocol                     
    
    @retval BOOLEAN
    
**/
BOOLEAN
UserHasUpdateType3SS(
  IN    AMI_SMBIOS_PROTOCOL     *AmiSmbiosProtocol
)
{
    //EIP674926- CHAR8           *DefaultSerialNumber = CONVERT_TO_STRING(LEM_TPYE3_DEFAULT_SS);
    CHAR8           *DefaultSerialNumber = "                        ";//SYS_CHASSIS_SERIAL_NUM_1 //EIP674926+
    CHAR8           *InvalidStr = "INVALID"; //EIP674926+
    UINT8           *StructureFoundPtr = NULL;
    UINT16          StructureSize = 0;
    VOID            *FieldBase=NULL;
    UINT8           FieldSize=0;
    
    if(!EFI_ERROR(AmiSmbiosProtocol->SmbiosReadStrucByType(3, 1, &StructureFoundPtr, &StructureSize))){
        //Get ss
        GetStringFieldFromType(StructureFoundPtr,StructureSize,3,3,&FieldBase,&FieldSize);
        //EIP674926- if(!Strcmp((CHAR8*)FieldBase,DefaultSerialNumber)) {
        if(!Strcmp((CHAR8*)FieldBase,DefaultSerialNumber) || !Strcmp((CHAR8*)FieldBase,InvalidStr)) { //EIP674926+
            pBS->FreePool(FieldBase);
            pBS->FreePool(StructureFoundPtr);
            return FALSE;
        }
    }
    
    if(FieldBase) pBS->FreePool(FieldBase);
    if(StructureFoundPtr) pBS->FreePool(StructureFoundPtr);
    return TRUE;
}

/**
    Procedure:   SmbiosType3Main
    Description: SmbiosType3 Main
        
    @param void                          
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmbiosType3Main()
{
    EFI_STATUS  Status=EFI_SUCCESS;
    UINT8   *StructureFoundPtr1 = NULL,*StructureFoundPtr3 = NULL;
    UINT16  StructureSize = 0;
    VOID    *FieldBase=NULL;
    UINT8   FieldSize=0;
    CHAR8   SerialNumber[32];
    UINT16  Type3Handle = 0;
    UINTN   StringNumber;
    AMI_SMBIOS_PROTOCOL     *AmiSmbiosProtocol;
    EFI_SMBIOS_PROTOCOL     *gEfiSmbiosProtocol = NULL;
    
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if (EFI_ERROR(Status)) return Status;
    
    //check if user update type 3 SS ,update then go
    if(UserHasUpdateType3SS(AmiSmbiosProtocol)) return Status;
    
    Status = pBS->LocateProtocol(&gEfiSmbiosProtocolGuid, NULL, &gEfiSmbiosProtocol);
    if(EFI_ERROR(Status)) gEfiSmbiosProtocol = NULL;
    
    AmiSmbiosProtocol->SmbiosReadStrucByType(1, 1, &StructureFoundPtr1, &StructureSize);
    
    //get SS from type 1
    GetStringFieldFromType(StructureFoundPtr1,StructureSize,1,4,&FieldBase,&FieldSize);
    if(FieldBase==NULL) return  EFI_NOT_FOUND;
    
    pBS->SetMem(SerialNumber, sizeof(SerialNumber) , 0);
    
    Strcpy(SerialNumber,(CHAR8*)FieldBase);
    
    AmiSmbiosProtocol->SmbiosReadStrucByType(3, 1, &StructureFoundPtr3, &StructureSize);
    
    Type3Handle = ((EFI_SMBIOS_TABLE_HEADER *)(StructureFoundPtr3))->Handle;
    
    //override type 3 SS with SS reside in type 1
    //only override smbios memory
    if(gEfiSmbiosProtocol){
        StringNumber = 3;
        Status = gEfiSmbiosProtocol->UpdateString(gEfiSmbiosProtocol, &Type3Handle, &StringNumber, SerialNumber);
    }

    AmiSmbiosProtocol->SmbiosUpdateHeader();
    
    if(FieldBase) pBS->FreePool(FieldBase);
    
    if(StructureFoundPtr1) pBS->FreePool(StructureFoundPtr1);
    if(StructureFoundPtr3) pBS->FreePool(StructureFoundPtr3);
    
    return Status;
}

/**
    Procedure:   SmbiosType3_EntryPoint
    Description:  SmbiosType3 driver entry pointf
                  The Type 3 (Serial Number Field) is not specified by the user 
                  (Through the flash utility or other means), 
                  BIOS should copy the serial number out of the Type 1 Serial Number field 
                  Into the Type 3 Serial Number Field of the DMI structures that it build in the RAM each boot cycle.
  
 
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmbiosType3_EntryPoint(
    IN EFI_HANDLE         ImageHandle,
    IN EFI_SYSTEM_TABLE   *SystemTable 
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    Status = SmbiosType3Main();
    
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
