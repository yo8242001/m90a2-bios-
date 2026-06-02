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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Efi.h>
#include <Token.h>
#include <ACPI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
//#include    <MSDMHole.h>
#include <setup.h>
#include <MSDMTable.h>
#include <GenericVar.h>
#include <OA3RomHoleData.h>
#include <Protocol/AcpiSupport.h>
#include <Protocol/FirmwareVolume.h>
#include <Protocol\RomHoleReplacementProtocol.h>


//---------------------------------------------------------------------------
// Constants Definitions
//---------------------------------------------------------------------------
//-#define MSDM_SIG 0x4d44534d  //"MSDM" Microsoft System Locked Preinstallation Table 2.0

//---------------------------------------------------------------------------
// Structure Definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Global Variable declaration
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// External Variables
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// External functions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Function Prototypes
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
// Function Definitions
//---------------------------------------------------------------------------
EFI_STATUS
LocateAndLoadRomHole(
  IN EFI_GUID *FfsGuid, 
  IN VOID *Address,
  IN UINTN Size
)
{
  EFI_STATUS                   Status;
  EFI_HANDLE                   *HandleBuffer;
  UINTN                        NumberOfHandles;
  UINTN                        Index;
  EFI_FIRMWARE_VOLUME_PROTOCOL *FwVol;
  VOID                              *KeyBuffer=0;
  EFI_FV_FILETYPE                   FileType;
  EFI_GUID                          FileName;
  EFI_FV_FILE_ATTRIBUTES            Attributes;
  UINTN                             FileSize;
  VOID                              *FileBuffer;
  UINT32                            AuthenticationStatus;


  Status = pBS->LocateHandleBuffer (
        ByProtocol,
        &gEfiFirmwareVolume2ProtocolGuid,
        NULL,
        &NumberOfHandles,
        &HandleBuffer);
  if( EFI_ERROR (Status) ) return EFI_NOT_FOUND;

  Status = EFI_NOT_FOUND;
  for (Index = 0; Index < NumberOfHandles; Index++)
  {
    Status = pBS->HandleProtocol (
        HandleBuffer[Index],
        &gEfiFirmwareVolume2ProtocolGuid,
        &FwVol);
    if( EFI_ERROR (Status) ) continue;
    KeyBuffer = MallocZ (FwVol->KeySize);
    if (KeyBuffer == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

        do {
            FileType = EFI_FV_FILETYPE_RAW;
            Status = FwVol->GetNextFile (
                FwVol,
                KeyBuffer,
                &FileType,
                &FileName,
                &Attributes,
                &FileSize
                );
            if (!EFI_ERROR (Status) &&  
                MemCmp( &FileName, FfsGuid, sizeof(EFI_GUID)) == 0)
            {
                FileBuffer = NULL;
                Status = FwVol->ReadFile (
                    FwVol,
                    &FileName,
                    &FileBuffer,
                    &FileSize,
                    &FileType,
                    &Attributes,
                    &AuthenticationStatus
                    );
                ASSERT_EFI_ERROR (Status);
                if(EFI_ERROR(Status)) return Status;

                MemCpy(Address,FileBuffer,Size);

                pBS->FreePool (FileBuffer);
                goto Exit;
            }
        } while (!EFI_ERROR (Status));
    }

Exit:
    pBS->FreePool(HandleBuffer);
    if(KeyBuffer)
        pBS->FreePool (KeyBuffer);
    return Status;
}

/**
    AddThisTableToXsdt
        This function adds to the XSDT table the SLIC table
        
    @param EFI_ACPI_MSDM *MSDMTable
    
    @retval EFI_STATUS
        EFI_UNSUPPORTED Only occures when cannot find the Acpi Support protocol
        Anything outside of these comes from SetAcpiTable function
        and invesitgation into that impelmentation would provide more information
        
    Notes: NO CALLS SHOULD BE MADE TO THIS OUTSIDE OF AMISLPSUPPORT
    
**/
EFI_STATUS 
AddThisTableToXsdt(
  IN EFI_ACPI_MSDM *MSDMTable
)
{
  EFI_ACPI_SUPPORT_PROTOCOL *AcpiSupportProtocol;
  EFI_STATUS                Status;
  UINTN                     TableHandle = 0x0;

  Status = pBS->LocateProtocol (&gEfiAcpiSupportProtocolGuid, NULL, &AcpiSupportProtocol);
  if(EFI_ERROR(Status)) return EFI_UNSUPPORTED;

  Status = AcpiSupportProtocol->SetAcpiTable (
			AcpiSupportProtocol,
			MSDMTable,
			TRUE,
            EFI_ACPI_TABLE_VERSION_ALL,
			&TableHandle);
  
  return Status;
}

/**
    InstallMSDMTableMain
        
    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
InstallMSDMTableMain()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
	EFI_ACPI_MSDM               ACPIMSDMTable; 
	UINT8                       T_ACPI_MSDM_OEM_ID[6];
	UINT8                       T_ACPI_MSDM_OEM_TBL_ID[8];
    UINT8                       LenovoACPIMSDMOemId[] = CONVERT_TO_STRING(LENOVO_ACPI_SLIC_OEM_ID);
   	UINT8                       LenovoACPIMSDMOemTableId[] = CONVERT_TO_STRING(LENOVO_ACPI_SLIC_OEM_TBL_ID);
	UINT8                       SpecialDPK0[]= CONVERT_TO_STRING(SPECIAL_DPK_0);
	UINT8                       SpecialDPK1[]= CONVERT_TO_STRING(SPECIAL_DPK_1);
//	UINT8                       OA3BackDoorVariable = 0;
//    UINTN                       DataSize;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    UINTN                       RomHoleData_K0Size;
    Digital_Marker              *MSDMRomHoleData = NULL;
    
    
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] InstallMSDMTableMain Locate RomHoleReplace = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
    
    Status = gRomHoleReplacementProtocol->GetRomHoleReplacement(RomHoleReplaceMentOA3, &RomHoleData_K0Size, &MSDMRomHoleData);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] GetRomHoleReplace = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
    
    MemSet((void *)&ACPIMSDMTable, sizeof(EFI_ACPI_MSDM), 0);
    
	//Check table version .
    if (MSDMRomHoleData->Version == 0xFFFFFFFF) goto Exit;

	if (!MemCmp(MSDMRomHoleData->MSDMData, SpecialDPK0, 29))
	{
//		DataSize = sizeof(UINT8);
//		OA3BackDoorVariable = 1;
//		Status = pRS->SetVariable ( OA3BackDoorVarName, \
//									&gLenovoGlobalVariableGuid , \
//									EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,\
//	                                DataSize, \
//	                                &OA3BackDoorVariable 
//	                              );
//        
		Status = EFI_DEVICE_ERROR;
		goto Exit;
	}
	else
	{
//		DataSize = sizeof(UINT8);
//		OA3BackDoorVariable = 0;
//		Status = pRS->SetVariable ( OA3BackDoorVarName, \
//									&gLenovoGlobalVariableGuid , \
//									 EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,\
//	                                DataSize, \
//	                                &OA3BackDoorVariable 
//	                              );
	}
    
	if (!MemCmp(MSDMRomHoleData->MSDMData, SpecialDPK1, 29))
	{
	    Status = EFI_DEVICE_ERROR;
		goto Exit;
	}
    
 	MemSet(T_ACPI_MSDM_OEM_ID,6,' ');
    MemCpy(T_ACPI_MSDM_OEM_ID,LenovoACPIMSDMOemId,(sizeof(LenovoACPIMSDMOemId)>6 ? 6:(sizeof(LenovoACPIMSDMOemId)-1)));    

   	MemSet(T_ACPI_MSDM_OEM_TBL_ID,8,' ');
    MemCpy(T_ACPI_MSDM_OEM_TBL_ID,LenovoACPIMSDMOemTableId,(sizeof(LenovoACPIMSDMOemTableId)>8 ? 8:(sizeof(LenovoACPIMSDMOemTableId)-1))); 
    
	ACPIMSDMTable.Header.Signature       = MSDM_SIG;
    ACPIMSDMTable.Header.Length          = 0x55;
   	ACPIMSDMTable.Header.Revision        = 0x03;
    ACPIMSDMTable.Header.Checksum        = 0x00;
   	MemCpy (&(ACPIMSDMTable.Header.OemId), T_ACPI_MSDM_OEM_ID, 6);
    MemCpy (&(ACPIMSDMTable.Header.OemTblId ), T_ACPI_MSDM_OEM_TBL_ID, 8);
   	ACPIMSDMTable.Header.OemRev          = 0;
    ACPIMSDMTable.Header.CreatorId       = CREATOR_ID_AMI;
    ACPIMSDMTable.Header.CreatorRev      = CREATOR_REV_MS;
    
    MemSet(&(ACPIMSDMTable.DigitalMarker), sizeof(Digital_Marker), 0);
    MemCpy(&(ACPIMSDMTable.DigitalMarker), MSDMRomHoleData, sizeof(Digital_Marker));    
    
    Status = AddThisTableToXsdt(&ACPIMSDMTable);
    
Exit:
    if(MSDMRomHoleData) pBS->FreePool(MSDMRomHoleData);
    return Status;
}

/**
    InstallMSDMTableEntryPoint
        
    @param EFI_HANDLE        ImageHandle,
    @param EFI_SYSTEM_TABLE  *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS EFIAPI
InstallMSDMTableEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib (ImageHandle, SystemTable);
    
    Status = InstallMSDMTableMain();
    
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
