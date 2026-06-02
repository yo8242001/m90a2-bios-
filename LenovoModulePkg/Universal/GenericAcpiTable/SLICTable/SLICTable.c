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
#include <OA2RomHoleData.h>
#include <Library\OEMEMLib.h>
#include <Protocol/AcpiSupport.h>
#include <Protocol/FirmwareVolume.h>
//LEM_D20140718_IG_LicenseSpecUpdate Start
#include <GenericVar.h>
//LEM_D20140718_IG_LicenseSpecUpdate End
#include <Library\SHA1Lib.h>
#include <Protocol\RomHoleReplacementProtocol.h>


//---------------------------------------------------------------------------
// Constants Definitions
//---------------------------------------------------------------------------
#define SLIC_SIG 0x43494c53  //"SLIC" Microsoft System Locked Preinstallation Table 2.0

//---------------------------------------------------------------------------
// Structure Definitions
//---------------------------------------------------------------------------

//<AMI_SHDR_START>
//----------------------------------------------------------------------------
// Name: EFI_ACPI_SLP
//
// Description:	This structure comes out of the document:
// OEM Activation version 2.0 for M$ Windows Vista (tm) Operating System
//
// Fields:   Name       Type                        Description
//          ------------------------------------------------------------------
//	     Header     EFI_ACPI_DESCRIPTION_HEADER Common ACPI table header
//           PubKey     OEM_PUBLIC_KEY_STRUCTURE    See above for description
//           WinMarker  WINDOWS_MARKER_STRUCTURE    See above for description
//
//----------------------------------------------------------------------------
//<AMI_SHDR_END>
#pragma pack(1)
typedef struct {
  ACPI_HDR Header;
  OEM_PUBLIC_KEY_STRUCTURE PubKey;
  WINDOWS_MARKER_STRUCTURE WinMarker;
} EFI_ACPI_SLP;
#pragma pack()


//---------------------------------------------------------------------------
// Global Variable declaration
//---------------------------------------------------------------------------

static EFI_ACPI_SLP gSlpTable;

static UINT8    T_ACPI_SLIC_OEM_ID[6];
static UINT8    T_ACPI_SLIC_OEM_TBL_ID[8];
//LEM_D20101207_SLP2_008 >>
//New Microsoft OEM Activation 2.1 Requirement.
static UINT8    T_ACPI_SLIC_OEM_TBL_ID_DUMMY[8];
static UINT8    T_ACPI_SLIC_OEM_TBL_ID_VOL[8];
//LEM_D20101207_SLP2_008 <<

//---------------------------------------------------------------------------
// External Variables
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// External functions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Function Prototypes
//---------------------------------------------------------------------------

EFI_STATUS LocateAndLoadRomHole(
  IN EFI_GUID *FfsGuid, 
  IN VOID *Address,
  IN UINTN Size
);

EFI_STATUS AddThisTableToXsdt(
  IN EFI_ACPI_SLP *SlpTable
);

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
        
    @param EFI_ACPI_SLP *SlpTable
    
    @retval EFI_STATUS
        EFI_UNSUPPORTED Only occures when cannot find the Acpi Support protocol
        Anything outside of these comes from SetAcpiTable function
        and invesitgation into that impelmentation would provide more information
        
    Notes : NO CALLS SHOULD BE MADE TO THIS OUTSIDE OF AMISLPSUPPORT
    
**/
EFI_STATUS 
AddThisTableToXsdt(
  IN EFI_ACPI_SLP *SlpTable
)
{
  EFI_ACPI_SUPPORT_PROTOCOL *Support;
  EFI_STATUS                Status;
  UINTN                     TableHandle = 0x0;
  
  
  Status = pBS->LocateProtocol (&gEfiAcpiSupportGuid, NULL, &Support);
  LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] Locate AcpiSupport = %r \n",Status));
  if(EFI_ERROR(Status))
  {
      LEM_DEBUG (( DEBUG_VERBOSE, "[SLIC]Unable to locate AcpiSupportProtocol\n"));
      return EFI_UNSUPPORTED;
  }

  Status = Support->SetAcpiTable (
			Support,
			SlpTable,
			TRUE,
            EFI_ACPI_TABLE_VERSION_ALL,
			&TableHandle);
  LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SetAcpiTable = %r \n",Status));

  if(EFI_ERROR(Status))
  {
      LEM_DEBUG (( DEBUG_VERBOSE, "[SLIC]SetAcpiTable failed\n"));
    return EFI_UNSUPPORTED;
  }
  return EFI_SUCCESS;
}

/**
    InstallSLICTableMain
        
    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
InstallSLICTableMain()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
//LEM_D20101207_SLP2_008 >>
//New Microsoft OEM Activation 2.1 Requirement.
//    UINT8                     *TempPtr;
//    UINT8                     NoDataStr[] = "NO DATA";
//LEM_D20101207_SLP2_008 <<
    UINT8                       LenovoACPISLICOemId[] = CONVERT_TO_STRING(LENOVO_ACPI_SLIC_OEM_ID);
    UINT8                       LenovoACPISLICOemTableId[] = CONVERT_TO_STRING(LENOVO_ACPI_SLIC_OEM_TBL_ID);
//LEM_D20101207_SLP2_008 >>
//New Microsoft OEM Activation 2.1 Requirement.
    UINT8                       LenovoACPISLICOemTableId_MUMMY[] = CONVERT_TO_STRING(LENOVO_ACPI_SLIC_OEM_TBL_ID_DUMMY);
    UINT8                       LenovoACPISLICOemTableId_VOL[] = CONVERT_TO_STRING(LENOVO_ACPI_SLIC_OEM_TBL_ID_VOL);
//LEM_D20101207_SLP2_008 <<
//LEM_D20140718_IG_LicenseSpecUpdate Start
    UINT8                        OA21Flag = 0;
    UINTN                        VariableSize;
//LEM_D20140718_IG_LicenseSpecUpdate End
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    UINTN                       RomHoleData_K0Size;
    LE_SLP20_ROMHOLE_DATA       *RomHoleData_K0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] InstallSLICTableMain entry \n"));
    
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] Locate RomHoleReplace = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
    
    MemSet((void *)&gSlpTable, sizeof(EFI_ACPI_SLP), 0);
    
//LEM_D20140718_IG_LicenseSpecUpdate Start    
    VariableSize = sizeof(UINT8);
    OA21Flag = 0;
    pRS->SetVariable( L"OA2.1MarkerStatus",
            &gLenovoGlobalVariableGuid,
            EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
            VariableSize,
            &OA21Flag
            );
//LEM_D20140718_IG_LicenseSpecUpdate End

    MemSet(T_ACPI_SLIC_OEM_ID,6,' ');
    MemCpy(T_ACPI_SLIC_OEM_ID,LenovoACPISLICOemId,(sizeof(LenovoACPISLICOemId)>6 ? 6:(sizeof(LenovoACPISLICOemId)-1)));    

    MemSet(T_ACPI_SLIC_OEM_TBL_ID,8,' ');
    MemCpy(T_ACPI_SLIC_OEM_TBL_ID,LenovoACPISLICOemTableId,(sizeof(LenovoACPISLICOemTableId)>8 ? 8:(sizeof(LenovoACPISLICOemTableId)-1)));  

//LEM_D20101207_SLP2_008 >>
//New Microsoft OEM Activation 2.1 Requirement.
    MemSet(T_ACPI_SLIC_OEM_TBL_ID_DUMMY,8,' ');
    MemCpy(T_ACPI_SLIC_OEM_TBL_ID_DUMMY,LenovoACPISLICOemTableId_MUMMY,(sizeof(LenovoACPISLICOemTableId_MUMMY)>8 ? 8:(sizeof(LenovoACPISLICOemTableId_MUMMY)-1)));  
    MemSet(T_ACPI_SLIC_OEM_TBL_ID_VOL,8,' ');
    MemCpy(T_ACPI_SLIC_OEM_TBL_ID_VOL,LenovoACPISLICOemTableId_VOL,(sizeof(LenovoACPISLICOemTableId_VOL)>8 ? 8:(sizeof(LenovoACPISLICOemTableId_VOL)-1)));  
//LEM_D20101207_SLP2_008 << 
    
    gSlpTable.Header.Signature       = SLIC_SIG;
    gSlpTable.Header.Length          = sizeof(EFI_ACPI_SLP);
    gSlpTable.Header.Revision        = 0x01;
    gSlpTable.Header.Checksum        = 0x00;
    MemCpy (&(gSlpTable.Header.OemId), T_ACPI_SLIC_OEM_ID, 6);
    MemCpy (&(gSlpTable.Header.OemTblId ), T_ACPI_SLIC_OEM_TBL_ID, 8);
    gSlpTable.Header.OemRev          = ACPI_OEM_REV;
    gSlpTable.Header.CreatorId       = CREATOR_ID_AMI;
    gSlpTable.Header.CreatorRev      = CREATOR_REV_MS;
    
    Status = gRomHoleReplacementProtocol->GetRomHoleReplacement(RomHoleReplaceMentOA2, &RomHoleData_K0Size, &RomHoleData_K0);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] GetRomHoleReplace = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
    
    MemCpy((UINT8*)&gSlpTable.PubKey, (UINT8*)&(RomHoleData_K0->PubKey), sizeof(gSlpTable.PubKey));
    MemCpy((UINT8*)&gSlpTable.WinMarker,(UINT8*)&(RomHoleData_K0->WinMarker),sizeof(gSlpTable.WinMarker));
    
    if(RomHoleData_K0->Random_Number[0] != 0xff) {
        //encode when update RomHoleReplacement Data, need decode here
        Sha1Decodefile(RomHoleData_K0->Random_Number, (UINT8*)&gSlpTable.WinMarker, sizeof(gSlpTable.WinMarker));
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] OemId = %s \n",gSlpTable.WinMarker.sOEMID));
    //If oem id is not same,return error.
    if (MemCmp(gSlpTable.WinMarker.sOEMID, gSlpTable.Header.OemId, 6)){
        Status = EFI_DEVICE_ERROR;
        goto Exit;
    }

//LEM_D20101207_SLP2_008 >>
//New Microsoft OEM Activation 2.1 Requirement.
//    if (MemCmp(gSlpTable.WinMarker.sOEMTABLEID,gSlpTable.Header.OemTblId,8)) return EFI_DEVICE_ERROR;
//
//    for(TempPtr=(UINT8*)&gSlpTable.WinMarker;TempPtr<((UINT8*)&gSlpTable.WinMarker+sizeof(gSlpTable.WinMarker));TempPtr++)
//      {if(*TempPtr != 0) break;}   
//
//    for(TempPtr=(UINT8*)&gSlpTable.WinMarker;TempPtr<((UINT8*)&gSlpTable.WinMarker+sizeof(gSlpTable.WinMarker)-7);TempPtr++)
//      {if(!MemCmp(TempPtr,NoDataStr,7)) return EFI_DEVICE_ERROR;} 

    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] TABLEID = %s \n",gSlpTable.WinMarker.sOEMTABLEID));
    //If oem table id is same as VOL,return error.
    if (!MemCmp(gSlpTable.WinMarker.sOEMTABLEID,T_ACPI_SLIC_OEM_TBL_ID_VOL,8)){
        Status = EFI_DEVICE_ERROR;
        goto Exit;
    }

    //If oem table id is same as DUMMY,set public key 0xFF.
    if (!MemCmp(gSlpTable.WinMarker.sOEMTABLEID,T_ACPI_SLIC_OEM_TBL_ID_DUMMY,8)) {
        MemSet((UINT8*)&gSlpTable.PubKey, sizeof(gSlpTable.PubKey), 0xFF);
    }
//LEM_D20101207_SLP2_008 <<

    LEM_DEBUG (( DEBUG_VERBOSE, "[SLIC]SLP20Marker address is:%x \n",&gSlpTable.WinMarker));
//LEM_D20140718_IG_LicenseSpecUpdate Start    
    Status = AddThisTableToXsdt(&gSlpTable);
    
    if(!EFI_ERROR (Status)){
        VariableSize = sizeof(UINT8);
        OA21Flag = 1;
        pRS->SetVariable(
                L"OA2.1MarkerStatus",
                &gLenovoGlobalVariableGuid,
                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                VariableSize,
                &OA21Flag
                );
    }
    
Exit:
    if(RomHoleData_K0) pBS->FreePool(RomHoleData_K0);
    
    return Status;
//LEM_D20140718_IG_LicenseSpecUpdate End
}

/**
    InstallSLICTableEntryPoint
        
    @param EFI_HANDLE        ImageHandle,
    @param EFI_SYSTEM_TABLE  *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS EFIAPI
InstallSLICTableEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib (ImageHandle, SystemTable);
    
    Status = InstallSLICTableMain();
    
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
