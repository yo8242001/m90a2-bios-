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
// $Header:LenovoPkg\Universal\LmSmbios\SmbiosType11\SmbiosType11.c   2013/12/16 13:24:58    CliffZhu $
//
// $Revision: 1 $
//
// $Date:2013/12/16 13:24:58  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\LmSmbios\SmbiosType11\SmbiosType11.c $
// 
// 1. 2013/12/16 13:24:58	CliffZhu
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SmbiosType11.c
//
// Description: 
//		add a Smbios Type11
//
//<AMI_FHDR_END>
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
#include "SmbiosType11.h"
#include <Library\OEMEMLib.h>
#include <Include\LEMBuildNamingFFS.h>
#include <Setup.h>
#include <OA2RomHoleData.h>
#include <GenericVar.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#if (BuildNaming_SUPPORT)
typedef struct {
   UINT8 BBMinV1;
   UINT8 BBMinV2;
} BBVersionHob;

// {08838476-4FB4-4b74-B097-410C600646D7}
#define LEM_BB_VERSION_HOB_GUID \
        {0x8838476, 0x4fb4, 0x4b74, 0xb0, 0x97, 0x41, 0xc, 0x60, 0x6, 0x46, 0xd7}
#endif
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:   SmbiosType11Main
    Description: SmbiosType11 Main  
        
    @param void                          
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmbiosType11Main()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
	AMI_SMBIOS_PROTOCOL         *AmiSmbiosProtocol = NULL;
    EFI_SMBIOS_PROTOCOL         *gEfiSmbiosProtocol = NULL;
    UINTN                       StringNumber = 0;
    UINT8                       *StructureFoundPtr = NULL;
    UINT16                      StructureSize = 0;
    
    UINTN                       VarSize;
    UINT16                      Type11Handle = 0;
    
    CHAR8                       *OemString1 = NULL;
    CHAR8                       *String1_1 = "LENOVO ThinkCentre Embedded Controller"; 
    CHAR8                       *String1_2 = "LENOVO ThinkCentre Embedded Controller -[N/A]-";
    UINT8                       EcMajorVersion = 'A', EcMinorVersion = 0;
    UINT8                       ECMinV1 = 0, ECMinV2 = 0;
    CHAR8                       *ECVersion = CONVERT_TO_STRING(Lenovo_EC_VERSION);
    CHAR8                       *ECSubVersion = CONVERT_TO_STRING(Lenovo_EC_SubVersion);
    
    CHAR8                       *OemString2 = NULL;
    CHAR8                       *String2 = "LENOVO ThinkCentre BIOS Boot Block Revision";
    UINT8                       BBMajorVersion = 0,BBMinV1 = 0,BBMinV2 = 0;
    
    //LSE
    CHAR8                       *OemString3 = NULL;
    CHAR8                       *String3_1 = "Lenovo Service Engine Not Supported";
    CHAR8                       *String3_2 = "Lenovo Service Engine Enabled";
    CHAR8                       *String3_3 = "Lenovo Service Engine Disabled";
#if (BuildNaming_SUPPORT)    
    BBVersionHob                *LEMBBVersionHob = NULL;
    EFI_HOB_GUID_TYPE           *Hob;
    EFI_GUID                    gLEMBBVersionHobGuid = LEM_BB_VERSION_HOB_GUID;
    EFI_GUID                    guidHobList = HOB_LIST_GUID;
    VOID                        *pHobList = NULL;
#endif    
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM] SmbiosType11Main entry \n" ));
    
    Status = pBS->LocateProtocol(&gEfiSmbiosProtocolGuid, NULL, &gEfiSmbiosProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = AmiSmbiosProtocol->SmbiosUpdateHeader();
    if(EFI_ERROR(Status)) return Status;
    
    VarSize = sizeof(EcMajorVersion);
    // Get EC version from ECRev1 & ECRev2 variables
    Status = pRS->GetVariable( L"ECRev1",   //'A' ~ 'Z'
                               &gLenovoGlobalVariableGuid,
                               NULL,
                               &VarSize,
                               &EcMajorVersion );
    LEM_DEBUG((DEBUG_VERBOSE,"  GetVariable ECRev1 %r, EcMajorVersion %x \n",Status, EcMajorVersion ));
    
    VarSize = sizeof(EcMinorVersion);
    Status = pRS->GetVariable( L"ECRev2",   //00 ~ 99
                               &gLenovoGlobalVariableGuid,
                               NULL,
                               &VarSize,
                               &EcMinorVersion );
    LEM_DEBUG((DEBUG_VERBOSE,"  GetVariable ECRev2 %r, EcMinorVersion %x \n",Status, EcMinorVersion ));
    
    if (!EFI_ERROR(AmiSmbiosProtocol->SmbiosReadStrucByType(11, 1, &StructureFoundPtr, &StructureSize))) {
        Type11Handle = ((SMBIOS_STRUCTURE_HEADER *)(StructureFoundPtr))->Handle;
    }
    if(Type11Handle == 0) return EFI_NOT_FOUND;
    if(StructureFoundPtr) pBS->FreePool(StructureFoundPtr);
    
    //OemString1
    Status = pBS->AllocatePool(EfiBootServicesData, 0x100, &OemString1);
    pBS->SetMem(OemString1, 0x100, 0);
    if(!EC_ON_BOARD){//Is EC on board ?
        Sprintf(OemString1,"%s",String1_2);
    }else{
//        EcMajorVersion += 0x30;//X:EC Major version,0~9
//        ECMinV1 = EcMinorVersion / 10 + 0x30;//YY:EC minor version,00~99
//        ECMinV2 = EcMinorVersion % 10 + 0x30;
        
        //                                                     xxxCT                       A                   
#if SHIP_SUPPORT == 0
        Sprintf(OemString1,"%s -[%s%02d%c-0.%02d]-",String1_1,ECVersion,EcMinorVersion,EcMajorVersion,EcMinorVersion);
#else
        Sprintf(OemString1,"%s -[%s%02d%c-1.%02d]-",String1_1,ECVersion,EcMinorVersion,EcMajorVersion,EcMinorVersion);
#endif
    }
    
    //OemString2
    //Status = GetFFSDataAddress(gBuildNamingFfsGuid,BuildNaming_FV_ADDRESS, &DataAddr, &DataSize);//YY:Boot Block minor version,00~99.
    //if (!EFI_ERROR(Status)) {
    //    BBMinV1 = ((UINT8*)DataAddr)[2]; 
    //    BBMinV2 = ((UINT8*)DataAddr)[3];
    //}
    Status = pBS->AllocatePool(EfiBootServicesData, 0x100, &OemString2);
    pBS->SetMem(OemString2, 0x100, 0);
#if (BuildNaming_SUPPORT)    
    pHobList = GetEfiConfigurationTable(pST, &guidHobList);
    if (pHobList) {
        Hob = (EFI_HOB_GUID_TYPE*)pHobList;  
        while (!EFI_ERROR(Status = FindNextHobByType(EFI_HOB_TYPE_GUID_EXTENSION, &Hob)))  {    
            if (guidcmp(&Hob->Name, &gLEMBBVersionHobGuid)==0) {
                LEMBBVersionHob = (BBVersionHob*)(Hob + 1);
                BBMinV1 = LEMBBVersionHob->BBMinV1;
                BBMinV2 = LEMBBVersionHob->BBMinV2;
                break;
            }
        }
    }
#endif    
    BBMajorVersion = (BOOT_BLOCK_MAJOR_VERSION + 0x30); //X:Boot Block Major version,0/1.
    Status = pBS->AllocatePool(EfiBootServicesData, 0x100, &OemString2);
    pBS->SetMem(OemString2, 0x100, 0);
    
    Sprintf(OemString2,"%s %c.%c%c",String2,BBMajorVersion,BBMinV1,BBMinV2);
    
    //OemString3
    Status = pBS->AllocatePool(EfiBootServicesData, 0x100, &OemString3);
    pBS->SetMem(OemString3, 0x100, 0);
    Sprintf(OemString3,"%s",String3_1);
    
    
    //UpdateString
    StringNumber = 1;
    Status = gEfiSmbiosProtocol->UpdateString(gEfiSmbiosProtocol, &Type11Handle, &StringNumber, OemString1);
    StringNumber = 2;
    Status = gEfiSmbiosProtocol->UpdateString(gEfiSmbiosProtocol, &Type11Handle, &StringNumber, OemString2);
    StringNumber = 3;
    Status = gEfiSmbiosProtocol->UpdateString(gEfiSmbiosProtocol, &Type11Handle, &StringNumber, OemString3);
    
    pBS->FreePool(OemString1);
    pBS->FreePool(OemString2);
    pBS->FreePool(OemString3);
    
    return EFI_SUCCESS;
}

/**
    Procedure:   SmbiosType11_EntryPoint
    Description: SmbiosType11 driver entry point
        
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmbiosType11_EntryPoint(
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    Status = SmbiosType11Main();
    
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
