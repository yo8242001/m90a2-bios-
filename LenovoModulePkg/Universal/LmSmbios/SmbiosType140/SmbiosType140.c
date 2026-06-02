//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <AmiDxeLib.h>
#include <Protocol/AmiSmbios.h>
#include <SmbiosType140.h>
#include <Token.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
AMI_SMBIOS_PROTOCOL          *AmiSmbiosProtocol = NULL;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:   CreateDmiType140_ECInfo
    Description:  
        
    @param void                          
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CreateDmiType140_ECInfo()
{
    EFI_STATUS                   Status = EFI_SUCCESS;
    LNV_EC_INFO                  *ECInfo = NULL;
    UINTN                        ECBuildIDSize = 0,ECBuildDateSize = 0;
    UINT8                        *ECBuildID = NULL;
    EFI_TIME                     *ECBuildDate = NULL;
    UINT16                       ECInfoSize = 0;
    CHAR8                        *DefaultBuildID = "INVALID";
    CHAR8                        *DefaultBuildDate = "00/00/0000";
    UINT8                        *TempAddress = NULL;
    
    Status = pBS->AllocatePool(EfiBootServicesData, 100, &(VOID*)ECInfo);
    if(EFI_ERROR(Status))return Status;
    pBS->SetMem ((VOID*)ECInfo, 100, 0);
 
    ECInfo->Header.Header.Type = 0x8C; // Type 140
    ECInfo->Header.Header.Length = sizeof(LNV_EC_INFO);
    ECInfo->Header.Header.Handle = 0;
    ECInfo->Header.Offset = 0x0b; // Offset to the Lenovo unique OEM Structure.
    pBS->CopyMem (
            ECInfo->Header.Signature,
            LNV_OEM_STRUCTURE_SIGNATURE,
            sizeof(LNV_OEM_STRUCTURE_SIGNATURE)-1 
            );
    
    ECInfo->StructNO = EC_INFO_STRUCTURE;
    ECInfo->Revision = 0x01;
    ECInfo->BuildID = 0x01;   // String number of the EC Build ID
    ECInfo->BuildDate = 0x02; // String number of the EC Build Date
    
    TempAddress = (UINT8*)ECInfo + sizeof(LNV_EC_INFO);
    
    // EC Information
    Status = pRS->GetVariable(L"ECBuildID",
                            &gLenovoGlobalVariableGuid,
                            NULL,
                            &ECBuildIDSize,
                            ECBuildID
                            );
    if( EFI_BUFFER_TOO_SMALL == Status)
    {
        Status = pBS->AllocatePool(EfiBootServicesData, ECBuildIDSize, (VOID**)&ECBuildID);  
        Status = pRS->GetVariable (L"ECBuildID", &gLenovoGlobalVariableGuid, NULL, &ECBuildIDSize, ECBuildID);
        LEM_DEBUG((DEBUG_INFO,"[LEM] 'ECBuildID' VarSize is %x \n" ,ECBuildIDSize));
    }
    
    if(EFI_ERROR(Status)){
        Strcpy((CHAR8*)ECBuildID,DefaultBuildID);
        ECBuildIDSize = Strlen(DefaultBuildID);
        LEM_DEBUG((DEBUG_INFO,"[LEM] ECBuildIDSize is %x \n" ,ECBuildIDSize));
    }
    
    pBS->CopyMem(TempAddress,ECBuildID,ECBuildIDSize);
    
    TempAddress += ECBuildIDSize + 1;
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(EFI_TIME), &(VOID*)ECBuildDate);
    if(EFI_ERROR(Status))return Status;
    pBS->SetMem ((VOID*)ECBuildDate, sizeof(EFI_TIME), 0);
    
    ECBuildDateSize = sizeof(EFI_TIME);
    Status = pRS->GetVariable(L"ECBuildDate",
                            &gLenovoGlobalVariableGuid,
                            NULL,
                            &ECBuildDateSize,
                            ECBuildDate
                            );
    if(!EFI_ERROR(Status)){
        *TempAddress = (ECBuildDate->Month / 10) + 0x30;
        *(TempAddress + 1) = (ECBuildDate->Month % 10) + 0x30;
        *(TempAddress + 2) = 0x2F;
        *(TempAddress + 3) = (ECBuildDate->Day / 10) + 0x30;
        *(TempAddress + 4) = (ECBuildDate->Day % 10) + 0x30;
        *(TempAddress + 5) = 0x2F;
        *(TempAddress + 6) = ( ECBuildDate->Year / 1000) + 0x30;
        *(TempAddress + 7) = ((ECBuildDate->Year % 1000) / 100) + 0x30;
        *(TempAddress + 8) = ((ECBuildDate->Year % 100) / 10) + 0x30;
        *(TempAddress + 9) = ( ECBuildDate->Year % 10) + 0x30;
        ECBuildDateSize = 10;
    }else{
        Strcpy((CHAR8*)TempAddress,DefaultBuildDate);
        ECBuildDateSize = Strlen(DefaultBuildDate);
    }
    
    ECInfoSize = sizeof(LNV_EC_INFO) + (UINT16)ECBuildIDSize + 1 + (UINT16)ECBuildDateSize + 2;
    
    Status = AmiSmbiosProtocol->SmbiosAddStructure((UINT8*)ECInfo, ECInfoSize);
    
    LEM_DEBUG((DEBUG_INFO,"[LEM] Create Type140 ECInfo is %r \n" ,Status));
    
    if(ECBuildID) pBS->FreePool((VOID*)ECBuildID);
    if(ECBuildDate) pBS->FreePool((VOID*)ECBuildDate);
    if(ECInfo) pBS->FreePool((VOID*)ECInfo);
    
    return Status;
}

/**
    Procedure:   CreateDmiType140_BIOSInterfaceInfo
    Description:  
        
    @param void                          
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CreateDmiType140_BIOSInterfaceInfo()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LNV_BIOS_INTERFACE_INFO     *BiosInterfaceInfo = NULL;
    
    Status = pBS->AllocatePool(EfiBootServicesData, 100, &(VOID*)BiosInterfaceInfo);
    if (EFI_ERROR(Status)) return Status;
    pBS->SetMem ((VOID*)BiosInterfaceInfo, 100, 0);
    
    BiosInterfaceInfo->Header.Header.Type = 0x8c; //SMBIOS entry type (Type = 140)
    BiosInterfaceInfo->Header.Header.Handle = 0;
    BiosInterfaceInfo->Header.Header.Length = sizeof(LNV_BIOS_INTERFACE_INFO);
    BiosInterfaceInfo->Header.Offset = 0x0b; //Offset to the Lenovo unique OEM Structure.
    pBS->CopyMem (
            BiosInterfaceInfo->Header.Signature,
            LNV_OEM_STRUCTURE_SIGNATURE,
            sizeof(LNV_OEM_STRUCTURE_SIGNATURE)-1 
            );
    
    //BIOS Interface Information
    BiosInterfaceInfo->StructNO = BIOS_INTERFACE_INFO_STRUCTURE;
    BiosInterfaceInfo->Revision = 0x01; //Initial revision
    BiosInterfaceInfo->Signature = 0x534d;
    BiosInterfaceInfo->SoftSMIPort = SW_SMI_IO_ADDRESS;
    BiosInterfaceInfo->FuncNumber = 0x20;
    BiosInterfaceInfo->Reserved = 0x0;
    
    Status = AmiSmbiosProtocol->SmbiosAddStructure((UINT8 *)BiosInterfaceInfo, sizeof(LNV_BIOS_INTERFACE_INFO) + 2);
    LEM_DEBUG((DEBUG_INFO,"[LEM] Create Type140 BIOSInterfaceInfo is %r \n" ,Status));
    
    if(BiosInterfaceInfo) pBS->FreePool((VOID*)BiosInterfaceInfo);
    
    return Status;
}
/**
    Procedure:  SmbiosType140ECInfoMain
    Description: 
        
    @param void                          
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmbiosType140Main()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if (EFI_ERROR(Status)) return Status;
    
    LEM_DEBUG((DEBUG_INFO,"[LEM] SmbiosType140Main entry \n" ));
    
//---------------------------------------------------------------------------
//  BIOS interface Information
//---------------------------------------------------------------------------
    Status = CreateDmiType140_BIOSInterfaceInfo();
    
//---------------------------------------------------------------------------
//  EC Information
//---------------------------------------------------------------------------
    Status = CreateDmiType140_ECInfo();

    
    return Status;
}

/**
    Procedure:  SmbiosType140ECInfo_EntryPoint
    Description:   
        
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmbiosType140_EntryPoint(
	IN EFI_HANDLE ImageHandle,
	IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    
	InitAmiLib(ImageHandle,SystemTable);
	
	Status = SmbiosType140Main();
	
	return Status;
}

