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
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\Universal\LegacyRegionPlus\BiosVerPlus.c   2013/9/2 13:56:27    DerekLun $
//
// $Revision: 1 $
//
// $Date: 2013/9/2 13:56:38 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\LegacyRegionPlus\BiosVerPlus.c $
//
// 1. 2013/9/2 13:56:50	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: BiosVerPlus.c
//
// Description: 
//		This file will plus the bios version to F seg when csm off..
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <AmiDxeLib.h>
#if defined RsdpPlus_SUPPORT && RsdpPlus_SUPPORT == 1   
#include <Protocol\ManageShadowProtocol.h>
#endif 
#include <Protocol\LegacyBios.h>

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
    Procedure:   BiosVerPlusEntryPoint
    Description: Entry point for BiosVerPlus initialization.
                 Will put a string as "xxkt00a 0.0" to F0000 on EFI boot.
    
    @param IN EFI_HANDLE ImageHandle,
    @param IN EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS BiosVerPlusEntryPoint(
	IN EFI_HANDLE ImageHandle,
	IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS	Status = EFI_NOT_FOUND;
#if defined RsdpPlus_SUPPORT && RsdpPlus_SUPPORT == 1   
    MANAGE_SHADOW_RAM_PROTOCOL	*ManageShadowRamProtocol;
    EFI_LEGACY_BIOS_PROTOCOL *LegacyBiosProtocol=NULL;
    EFI_GUID gManageShadowRamProtocolGuid = MANAGE_SHADOW_RAM_PROTOCOL_GUID;
    EFI_GUID gEfiLegacyBiosProtocolGuid = EFI_LEGACY_BIOS_PROTOCOL_GUID;
    UINT8       LenovoVersionString[] = CONVERT_TO_STRING(BB_NAME);
    UINT8       DummyString[] = " 0.0";
//LEM_D20140918_IG_AddAMISignature Start
    UINT8       AMIString[] = "AMIBIOS";
//LEM_D20140918_IG_AddAMISignature End
    UINT8       *str = NULL;
    UINTN       size;
    UINT32      Align = 16;  
    BOOLEAN                     ExitToSetupFlag;
    UINTN                       DataSize;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    DataSize = sizeof(ExitToSetupFlag);
    Status = pRS->GetVariable(
                 L"Exitflag",
                 &gManageShadowRamProtocolGuid,
                 NULL,
                 &DataSize,
                 &ExitToSetupFlag);
    if(!EFI_ERROR(Status)) return EFI_ALREADY_STARTED;
    
    //CSM ON
	Status = pBS->LocateProtocol(&gEfiLegacyBiosProtocolGuid, NULL, &LegacyBiosProtocol);
	if(!EFI_ERROR(Status)) return Status;

    Status = pBS->LocateProtocol(&gManageShadowRamProtocolGuid,NULL,&ManageShadowRamProtocol);
    if(EFI_ERROR(Status)) return  Status;   

    size = sizeof(LenovoVersionString)+sizeof(DummyString);
 
    Status = pBS->AllocatePool( EfiBootServicesData, size, &str );
    if(EFI_ERROR(Status) || str==NULL) return Status;
    
    pBS->SetMem( (VOID*)str, size , 0);
  
    pBS->CopyMem( str, LenovoVersionString, sizeof(LenovoVersionString)-1);
    pBS->CopyMem( str+sizeof(LenovoVersionString)-1, DummyString, sizeof(DummyString)-1);
  
    Status = ManageShadowRamProtocol->HeapToF000((UINT8*)str, Align ,size , NULL);
//LEM_D20140918_IG_AddAMISignature Start    
    size = sizeof(AMIString);
    
    Status = ManageShadowRamProtocol->HeapToF000((UINT8*)AMIString, Align ,size , NULL);
//LEM_D20140918_IG_AddAMISignature End
    pBS->FreePool(str);
	
#endif 
    return Status;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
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
