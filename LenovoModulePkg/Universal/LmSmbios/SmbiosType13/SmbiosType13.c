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
#include <LEMTseEsa.h>
#include "SmbiosType13.h"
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
    Procedure:   SmbiosType13Main
    Description: SmbiosType13 Main
        
    @param void                          
    
    @retval EFI_STATUS
    
**/
VOID
EFIAPI
SmbiosType13Main(
    IN EFI_EVENT        Event,
    IN VOID             *Context
) 
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       StringNumber = 0;
    AMI_SMBIOS_PROTOCOL         *AmiSmbiosProtocol = NULL;
    EFI_SMBIOS_PROTOCOL         *gEfiSmbiosProtocol = NULL;
    UINT8                       *StructureFoundPtr = NULL;
    UINT16                      StructureSize = 0;
    UINT16                      Type13Handle = 0;
    CHAR8                       *TempString = NULL;
    CHAR8                       *String1 = "zh|TW|unicode";
    CHAR8                       *String2 = "zh|CN|unicode";
    UINT8                       i = 0,j = 0;
    
    
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if(EFI_ERROR(Status)) return;
    
    Status = AmiSmbiosProtocol->SmbiosUpdateHeader();
    if(EFI_ERROR(Status)) return;
    
    Status = pBS->LocateProtocol(&gEfiSmbiosProtocolGuid, NULL, &gEfiSmbiosProtocol);
    if(EFI_ERROR(Status)) return;
    
    Status = AmiSmbiosProtocol->SmbiosReadStrucByType(13, 1, &StructureFoundPtr, &StructureSize);
    if(!EFI_ERROR(Status)){
        Type13Handle = ((SMBIOS_STRUCTURE_HEADER *)(StructureFoundPtr))->Handle;
        Status = pBS->AllocatePool(EfiBootServicesData, 0x20, &TempString);
        pBS->SetMem(TempString, 0x20, 0);
        i = sizeof(SMBIOS_BIOS_LANG_INFO);
        while( i < StructureSize - 1 ){
            j = 0;
            while(StructureFoundPtr[i] != 0){
                TempString[j] = StructureFoundPtr[i];
                j++;
                i++;
            }
            TempString[j] = 0;
            
            if(Strcmp(TempString,String1) == 0){
                Strcpy((CHAR8*)(&StructureFoundPtr[ i - j ]),String2);
                Status = AmiSmbiosProtocol->SmbiosWriteStructure(Type13Handle,StructureFoundPtr,StructureSize);
                break;
            }
            i++;
        }
        if(TempString) pBS->FreePool(TempString);
    }
    
    if(StructureFoundPtr) pBS->FreePool(StructureFoundPtr);
    
    return;
}

/**
    Procedure:   SmbiosType13_EntryPoint
    Description:  SmbiosType13 driver entry point
    
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmbiosType13_EntryPoint(
	IN EFI_HANDLE           ImageHandle,
	IN EFI_SYSTEM_TABLE     *SystemTable
)
{
    EFI_STATUS  Status = EFI_SUCCESS ;
    EFI_EVENT   SmbiosType13MainEvent ;
    VOID        *SmbiosType13MainRegistration ;
    EFI_GUID    AfterReadyToBootGuid = LENOVO_AFTER_READY_TO_BOOT_GUID ;

    InitAmiLib(ImageHandle, SystemTable);

    Status = RegisterProtocolCallback (
                &AfterReadyToBootGuid ,
                SmbiosType13Main ,
                NULL ,
                &SmbiosType13MainEvent ,
                &SmbiosType13MainRegistration
                ) ;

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
