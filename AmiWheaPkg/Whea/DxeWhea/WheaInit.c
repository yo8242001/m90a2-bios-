//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**        5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093      **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
//**********************************************************************
// $Header:
//
// $Date:
//**********************************************************************
// Revision History
// ----------------
// 
//
//
//**********************************************************************
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:  WheaInit.c
//
// Description:
//  Whea driver entry point and InitializationIt contains functions to register 
//  software ERST and EINJ SMI handlers for EINJ and ERST, Allocate Runtime memory
//  for WHEA private data and WHEA protocol interface.call the individual 
//  initialization functions.Install protocols,Register events to create acpi tables
//  just before Boot (Exit boot services & legacy boot event.Set BERT,EINJ,HEST,
//  ERST acpi table
//
//
//<AMI_FHDR_END>
//**********************************************************************

#include "WheaInit.h"
#include <Setup.h>


WHEA_MODULE_PRIVATE_DATA   *mWheaData;
WHEA_INTERFACE             *mWheaInterface;

EFI_EVENT                    gReadyToBootEvent;




//<AMI_PHDR_START>
//---------------------------------------------------------------------------
//
// Name : IsWheaEnabled
//
// Description:
//  Get the setup options from user for Whea and check if Whea support is required
//  or not
//
// Input:
//  None
//
// Output: 
//  TRUE  - If Whea is enabled  
//  FALSE - If whea is disabled
//
//---------------------------------------------------------------------------
//<AMI_PHDR_END>

BOOLEAN
IsWheaEnabled()
{
  EFI_STATUS    Status;
  EFI_GUID      gSetupGuid= SETUP_GUID;
  SETUP_DATA    SetupData;
  UINTN         VariableSize;

  VariableSize = sizeof (SETUP_DATA);
  Status = gST->RuntimeServices->GetVariable(L"Setup", &gSetupGuid, NULL, &VariableSize,
            &SetupData);

  if (EFI_ERROR(Status)) {
    SetupData.Whea = 1;  //Load default value
  }
  
  if (SetupData.Whea == 0) {
    return FALSE;
  } else {
    return TRUE;
  }

}


//<AMI_PHDR_START>
//---------------------------------------------------------------------------
//
// Name : AddBertErrorRecord
//
// Description:
//  Adds new error record to BERT table
//
// Input:
//  IN EFI_WHEA_PROTOCOL    *This         - Whea protocol instance
//  IN UINT8                *ErrRecord    - Address of the memory where error record is present
//  IN UINT32                Size         - Size of the error record
//  IN UINT8                 ErrorType    - Type of the error to be added.
//  IN UINT8                 SeverityType - Severity of the error.
//
// Output:
//  EFI_STATUS
//  EFI_SUCCESS             Error record has been added to BERT table
//  EFI_OUT_OF_RESOURCES    Could not allocate memory
//  EFI_VOLUME_FULL         Cannot add one more error record
//
// Notes :Related Definition
//  Error Type      1 = Raw data, 2 = Generic Data
//  Severity Type   1 = correctable, 2 = Non correctable
//---------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
AddBertErrorRecord(
  IN EFI_WHEA_PROTOCOL    *This,
  IN UINT8                *ErrRecord,
  IN UINT32                Size,
  IN UINT8                 ErrorType,
  IN UINT8                 SeverityType
)
{
  EFI_STATUS                   Status;
  WHEA_BERT_ACPI_TABLE         *BertAcpiTablePtr;
  WHEA_BOOT_ERROR_REGION_TABLE *BertTablePtr;
  WHEA_BOOT_ERROR_REGION_TABLE *OrgBertTablePtr;
  WHEA_INTERFACE               *WheaInterface;

  WheaInterface = WHEA_INTERFACE_INSTANCE_FROM_THIS(This);

  BertAcpiTablePtr = WheaInterface->WheaData->Bert;
  OrgBertTablePtr = (WHEA_BOOT_ERROR_REGION_TABLE*)BertAcpiTablePtr->BertContext.BootErrRegPtr;

  if( (OrgBertTablePtr->BlockStatus & 0x3ff0) == 0x3ff0) {
    return EFI_VOLUME_FULL;
  }

  Status = gBS->AllocatePool(EfiACPIMemoryNVS,BertAcpiTablePtr->BertContext.BootErrRegLen + Size, (VOID **)&BertTablePtr);
  if (EFI_ERROR(Status)) {
    return Status;
  }

  //
  //1 = Raw data
  //
  if (ErrorType == 1) {
    gBS->CopyMem(BertTablePtr, OrgBertTablePtr, BertAcpiTablePtr->BertContext.BootErrRegLen);
    gBS->CopyMem((UINT8*)BertTablePtr+BertAcpiTablePtr->BertContext.BootErrRegLen, ErrRecord, Size);
    BertTablePtr->RawDataLen= OrgBertTablePtr->RawDataLen + Size;
  }

  //
  //2 = Generic data
  //
  if (ErrorType == 2) {
    gBS->CopyMem(BertTablePtr, OrgBertTablePtr, OrgBertTablePtr->RawDataOffset);
    gBS->CopyMem((UINT8*)BertTablePtr+OrgBertTablePtr->RawDataOffset, ErrRecord, Size);
    gBS->CopyMem((UINT8*)BertTablePtr+OrgBertTablePtr->RawDataOffset + Size, (UINT8*)OrgBertTablePtr+OrgBertTablePtr->RawDataOffset, OrgBertTablePtr->RawDataLen);

    BertTablePtr->RawDataOffset= OrgBertTablePtr->RawDataOffset + Size;
    BertTablePtr->GenericDataLen= OrgBertTablePtr->GenericDataLen + Size;

  }


  //
  //Error Severity 1=correctable 2=non-correctable
  //
  if (SeverityType==1 && (BertTablePtr->BlockStatus & 8) !=0x8 ) {

    if ( (BertTablePtr->BlockStatus & 2) == 0x2) {
      BertTablePtr->BlockStatus= BertTablePtr->BlockStatus | 8;
      BertTablePtr->BlockStatus= BertTablePtr->BlockStatus & 0xfffffffd;
    } else {
      BertTablePtr->BlockStatus= BertTablePtr->BlockStatus | 2;
    }

  }

  if (SeverityType==2 && (BertTablePtr->BlockStatus & 4) !=0x4) {

    if ((BertTablePtr->BlockStatus & 1) == 1) {
      BertTablePtr->BlockStatus= BertTablePtr->BlockStatus | 4;
      BertTablePtr->BlockStatus= BertTablePtr->BlockStatus & 0xfffffffe;
    } else {
      BertTablePtr->BlockStatus= BertTablePtr->BlockStatus | 1;
    }


  }

  BertTablePtr->BlockStatus= BertTablePtr->BlockStatus + 0x10;

  BertAcpiTablePtr->BertContext.BootErrRegPtr= (UINT64)((UINTN)BertTablePtr);
  BertAcpiTablePtr->BertContext.BootErrRegLen= BertAcpiTablePtr->BertContext.BootErrRegLen + Size;
  gBS->FreePool(OrgBertTablePtr);


  return EFI_SUCCESS;

}


//<AMI_PHDR_START>
//---------------------------------------------------------------------------
//
// Name :  UpdateWheaAslObject
//
// Description:
//  This function will update the Whea ASL object based on Whea
//  setup option.
//
// Input:
//  None
//
// Output:
//  EFI_STATUS
//  EFI_SUCCESS: Whea ASL object updated.
//
//---------------------------------------------------------------------------
//<AMI_PHDR_END>

EFI_STATUS
UpdateWheaAslObject (VOID)
{
  EFI_STATUS                Status;
  EFI_PHYSICAL_ADDRESS      DsdtAddr;

  Status = LibGetDsdt(&DsdtAddr, EFI_ACPI_TABLE_VERSION_ALL);
  if (EFI_ERROR(Status)){
      TRACE((-1,"WHEA: Failed to get DSDT", Status));
      return Status;
  }

  Status = UpdateAslNameObject((void *)DsdtAddr, (UINT8*) "WHEA", 0);

  return Status;
}


//<AMI_PHDR_START>
//---------------------------------------------------------------------------
//
// Name : AddHestErrorRecord
//
// Description:
//  Adds new error record to HEST table
//
// Input: 
//  ErrSource  -  Address of the memory where error source is present
//  Size       -  Size of the error source
//  Flags
//
// Output: 
//  EFI_SUCCESS           Error Source has been added to HEST table
//  EFI_OUT_OF_RESOURCES  Could not allocate memory
//
//
//---------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
AddHestErrorRecord(
  IN EFI_WHEA_PROTOCOL    	*This,
  IN UINT8                *ErrSource,
  IN UINT32			Flags,
  IN WHEA_ERROR_SOURCE_TYPE     WheaErrType
)
{

  WHEA_HEST_ACPI_TABLE  *HestAcpiTablePtr,*NewHestAcpiTablePtr;
  UINT8			*NextSrcPtr,Banks;
  PCI_EXPRESS_AER_COMMON	*PcieAerCommon;
  UINT32			Size;
  UINT64                MaxErrorStatusSize;
  GEN_HW_ERRSOURCE	*GenSrc;
  GEN_HW_ERRSOURCE      *GenSrcEntry;
  XPF_COMMON XpfCommon;
  XPF_CMC_SOURCE *CmcSource;
  XPF_MCE_SOURCE  *MceSource;
  EFI_STATUS		Status;
  WHEA_INTERFACE		*WheaInterface;

  WheaInterface = WHEA_INTERFACE_INSTANCE_FROM_THIS(This);
  HestAcpiTablePtr = WheaInterface->WheaData->Hest;

  //
  // Check Error source type being added.
  //
  switch (WheaErrType) {
    case GenericHw :

      //
      //ReAllocate memory for the additional error source added
      //
      Status = gBS->AllocatePool (EfiBootServicesData, HestAcpiTablePtr->Header.Length+sizeof(GEN_HW_ERRSOURCE), (VOID **)&NewHestAcpiTablePtr);
      if (EFI_ERROR(Status)) {
        return Status;
      }
      gBS->SetMem(NewHestAcpiTablePtr,HestAcpiTablePtr->Header.Length+sizeof(GEN_HW_ERRSOURCE),0);
      gBS->CopyMem(NewHestAcpiTablePtr, HestAcpiTablePtr, HestAcpiTablePtr->Header.Length);
      //
      // Get the location to add error source
      //
      NextSrcPtr = (UINT8 *)NewHestAcpiTablePtr + NewHestAcpiTablePtr->Header.Length;

      Size = sizeof(GEN_HW_ERRSOURCE);
      GenSrc = (GEN_HW_ERRSOURCE*)ErrSource;
      GenSrcEntry = (GEN_HW_ERRSOURCE *)NextSrcPtr;

     // Find maximum Error status block size required
      MaxErrorStatusSize = GenSrc->MaxRawDataLen;    // Raw data size
      if (GenSrc->ErrStsBlockLen > MaxErrorStatusSize) {
        MaxErrorStatusSize = GenSrc->ErrStsBlockLen;    // Error Status size
      }
   
      // Now allocate and adjust global ErrorStatusBlock
      GenSrc->RegisterRegion.Address = (UINT64)WheaInterface->WheaData->ErrorStatusBlock;
   
      //
      // Fill ACPI GAS
      //
      *(UINT64 *)WheaInterface->WheaData->ErrorStatusBlock = (UINT64) (UINTN)((UINT8 *)WheaInterface->WheaData->ErrorStatusBlock + sizeof(UINT64));
      GenSrc->RegisterRegion.AddressSpaceId = WHEA_ENTRY_ADDRID_SYSMEM;      // System memory
      GenSrc->RegisterRegion.RegisterBitWidth = REG_BIT_WIDTH_QWORD;     
      GenSrc->RegisterRegion.RegisterBitOffset = REG_BIT_OFFSET0;
      GenSrc->RegisterRegion.AccessSize = WHEA_ACCESS_QWORD; // qword access
       
      
      WheaInterface->WheaData->ErrorStatusBlock = (VOID *)((UINT8 *)WheaInterface->WheaData->ErrorStatusBlock + MaxErrorStatusSize + sizeof(UINT64));
   
      GenSrcEntry->Type = WheaErrType;
      GenSrcEntry->SourceID =(UINT16) (NewHestAcpiTablePtr->HestErrSourceCount);
      GenSrcEntry->RelatedID = GenSrc->RelatedID;
      GenSrcEntry->Flags = 0x00;
      GenSrcEntry->Enabled    = ERR_SOURCE_ENABLED;
      GenSrcEntry->NumRecPreallo = RECORDS_PREALLOCATE1;
      GenSrcEntry->MaxSection = SECTIONS_PER_RECORD1;
      GenSrcEntry->MaxRawDataLen = 4096;
      gBS->CopyMem(&GenSrcEntry->RegisterRegion, &GenSrc->RegisterRegion, sizeof(EFI_ACPI_3_0_GAS));
      gBS->CopyMem(&GenSrcEntry->NotificationStruc, &GenSrc->NotificationStruc, sizeof(HW_ERR_NOTIFY));
      GenSrcEntry->ErrStsBlockLen = GenSrc->ErrStsBlockLen;
      break;


    case XpfMce:
      MceSource = (XPF_MCE_SOURCE*)ErrSource;
        //
       //ReAllocate memory for the additional error source added
       //
      Status = gBS->AllocatePool (EfiBootServicesData, HestAcpiTablePtr->Header.Length+sizeof(EFI_ACPI_WHEA_XPF_MCE_SOURCE)\
         +((MceSource->NoOfHwBanks)*(sizeof(XPF_MC_BANK))), (VOID **)&NewHestAcpiTablePtr);
       if (EFI_ERROR(Status)) {
          SERVER_WHEA_DEBUG((-1,"WHEA: Failed to Allocate for XPFMCE", Status));
          return Status;
       }
       
       gBS->SetMem(NewHestAcpiTablePtr,HestAcpiTablePtr->Header.Length+sizeof(EFI_ACPI_WHEA_XPF_MCE_SOURCE)
           +((MceSource->NoOfHwBanks)*(sizeof(XPF_MC_BANK))),0);    
       gBS->CopyMem(NewHestAcpiTablePtr, HestAcpiTablePtr, HestAcpiTablePtr->Header.Length);

       //
       // Get the location to add error source
       //
       NextSrcPtr = (UINT8 *)NewHestAcpiTablePtr + NewHestAcpiTablePtr->Header.Length;
       Size = sizeof(EFI_ACPI_WHEA_XPF_MCE_SOURCE)+((MceSource->NoOfHwBanks)*(sizeof(XPF_MC_BANK)));

       XpfCommon.Type = WheaErrType;
       XpfCommon.SourceId = (UINT16)(NewHestAcpiTablePtr->HestErrSourceCount);
       XpfCommon.Flags = (UINT8)Flags;
       XpfCommon.Enabled    = ERR_SOURCE_ENABLED;
       XpfCommon.NumRecPreallo = RECORDS_PREALLOCATE1;
       XpfCommon.MaxSection = SECTIONS_PER_RECORD1;
   
       gBS->CopyMem(NextSrcPtr,&XpfCommon, sizeof(XPF_COMMON)); 
       NextSrcPtr += sizeof(XPF_COMMON);
       
       gBS->CopyMem(NextSrcPtr, ErrSource, sizeof(XPF_MCE_SOURCE));
       ErrSource += sizeof(XPF_MCE_SOURCE);
       NextSrcPtr    +=  sizeof(XPF_MCE_SOURCE) ;

      //
      //Add Banks based on No of Hardware Banks in Mcesource
      //
      for (Banks=0;Banks<MceSource->NoOfHwBanks;Banks++) {       
        gBS->CopyMem(NextSrcPtr, ErrSource, sizeof(XPF_MC_BANK)); 
        NextSrcPtr += sizeof(XPF_MC_BANK);
        ErrSource += sizeof(XPF_MC_BANK);
      }

      break;

    case XpfCmc:
      CmcSource = (XPF_CMC_SOURCE*)ErrSource;

       //
       //ReAllocate memory for the additional error source added
       //
     Status = gBS->AllocatePool (EfiBootServicesData, HestAcpiTablePtr->Header.Length+sizeof(EFI_ACPI_WHEA_XPF_CMC_SOURCE)\
       +((CmcSource->NoOfHwBanks)*(sizeof(XPF_MC_BANK))), (VOID **)&NewHestAcpiTablePtr);
     if (EFI_ERROR(Status)) {
        return Status;
     }

    gBS->SetMem(NewHestAcpiTablePtr,HestAcpiTablePtr->Header.Length+sizeof(EFI_ACPI_WHEA_XPF_CMC_SOURCE)
        +((CmcSource->NoOfHwBanks)*(sizeof(XPF_MC_BANK))),0);  
    gBS->CopyMem(NewHestAcpiTablePtr, HestAcpiTablePtr, HestAcpiTablePtr->Header.Length);

    // 
    // Get the location to add error source
    //
    NextSrcPtr = (UINT8 *)NewHestAcpiTablePtr + NewHestAcpiTablePtr->Header.Length;
    Size = sizeof(EFI_ACPI_WHEA_XPF_CMC_SOURCE)+((CmcSource->NoOfHwBanks)*(sizeof(XPF_MC_BANK)));
      
    XpfCommon.Type = WheaErrType;
    XpfCommon.SourceId = (UINT16) (NewHestAcpiTablePtr->HestErrSourceCount);
    XpfCommon.Flags = (UINT8)Flags;
    XpfCommon.Enabled    = ERR_SOURCE_ENABLED;
    XpfCommon.NumRecPreallo = RECORDS_PREALLOCATE1;
    XpfCommon.MaxSection = SECTIONS_PER_RECORD1;
     
    gBS->CopyMem(NextSrcPtr, &XpfCommon, sizeof(XPF_COMMON));
    NextSrcPtr += sizeof(XPF_COMMON);
       
    gBS->CopyMem(NextSrcPtr, ErrSource, sizeof(XPF_CMC_SOURCE));
    ErrSource     += sizeof(XPF_CMC_SOURCE);
    NextSrcPtr    +=  sizeof(XPF_CMC_SOURCE) ;

    //
    //Add Banks based on No of Hardware Banks in Cmcsource
    //
    for (Banks=0;Banks<CmcSource->NoOfHwBanks;Banks++) {
        gBS->CopyMem(NextSrcPtr, ErrSource, sizeof(XPF_MC_BANK)); 
        NextSrcPtr += sizeof(XPF_MC_BANK);
        ErrSource  += sizeof(XPF_MC_BANK);
    }

      break;

    case XpfNmi:
      // *** not required for now.. os will have it's native handler.
      return EFI_UNSUPPORTED;
    
    case PcieRootAer:
    case PcieDeviceAer:
    case PcieBridgeAer:
	     // Assigning maximum PCIe structure among root,bridge, device size to allocate pool.
	     //  
	      Status = gBS->AllocatePool (EfiBootServicesData, HestAcpiTablePtr->Header.Length+sizeof(PCI_EXPRESS_AER_COMMON)+sizeof(PCI_EXPRESS_BRIDGE_AER), (VOID **)&NewHestAcpiTablePtr);
	       if (EFI_ERROR(Status)) {
	         return Status;
	       }
	       gBS->SetMem(NewHestAcpiTablePtr,HestAcpiTablePtr->Header.Length+sizeof(PCI_EXPRESS_AER_COMMON)+sizeof(PCI_EXPRESS_BRIDGE_AER),0);
	       gBS->CopyMem(NewHestAcpiTablePtr, HestAcpiTablePtr, HestAcpiTablePtr->Header.Length);


    //
    // Get the location to add error source
    //
      NextSrcPtr = (UINT8 *)NewHestAcpiTablePtr + NewHestAcpiTablePtr->Header.Length;   
      PcieAerCommon = (PCI_EXPRESS_AER_COMMON *)NextSrcPtr;
      gBS->SetMem(PcieAerCommon ,sizeof (PCI_EXPRESS_AER_COMMON),0);
      PcieAerCommon->Type = WheaErrType;
      PcieAerCommon->SourceId = (UINT16)NewHestAcpiTablePtr->HestErrSourceCount;
      PcieAerCommon->Flags = (UINT8)Flags;
      PcieAerCommon->Enabled = ERR_SOURCE_ENABLED;
      PcieAerCommon->NumRecPrealloc = RECORDS_PREALLOCATE1;
      PcieAerCommon->MaxSecPerRec = SECTIONS_PER_RECORD1;
      switch (WheaErrType) {
          case PcieRootAer:
            Size = sizeof (PCI_EXPRESS_ROOT_PORT_AER);
            break;
          case PcieDeviceAer:
            Size = sizeof (PCI_EXPRESS_DEVICE_AER);
            break;
          case PcieBridgeAer:
          default:
            Size = sizeof (PCI_EXPRESS_BRIDGE_AER);
               break;
        }
      gBS->CopyMem((UINT8*)(PcieAerCommon) + sizeof(PCI_EXPRESS_AER_COMMON), ErrSource,(UINTN) Size);
      Size += sizeof(PCI_EXPRESS_AER_COMMON);
      break;
    default:
      return EFI_UNSUPPORTED;
  }
  
  // Ok, adjust the HEST size & Error entry count;

  NewHestAcpiTablePtr->HestErrSourceCount++;
  NewHestAcpiTablePtr->Header.Length += (UINT32) Size;
  WheaInterface->WheaData->Hest= NewHestAcpiTablePtr;
  gBS->FreePool(HestAcpiTablePtr);

  return EFI_SUCCESS;

}



//<AMI_PHDR_START>
//---------------------------------------------------------------------------
//
// Name : SetWheaAcpiTables
//
// Description:
//  This function will create EINJ,ERST,HEST,BERT Acpi tabels 
//  when ACPI Support Protocol is available 
//
// Input:
//      IN EFI_EVENT    Event
//      IN VOID         *Context
//
// Output:
//  None
//
//---------------------------------------------------------------------------
//<AMI_PHDR_END>

VOID
SetWheaAcpiTables (
  IN EFI_EVENT                      Event,
  IN VOID                           *Context
  )
{

  EFI_ACPI_TABLE_PROTOCOL    *AcpiTable = NULL;
  EFI_STATUS                 Status=EFI_SUCCESS;
  UINTN                      EinjTblHandle = 0;
  UINTN                      ErstTblHandle = 0;
  UINTN                      HestTblHandle = 0;
  UINTN                      BertTblHandle = 0; 

 Status = gBS->LocateProtocol (&gEfiAcpiTableProtocolGuid, NULL, (VOID **)&AcpiTable);
 if(EFI_ERROR(Status)) {
  return;
  }
 
  //
  //Add EINJ table 
  //

  Status=AcpiTable->InstallAcpiTable(AcpiTable,mWheaData->Einj,sizeof (WHEA_EINJ_ACPI_TABLE),&EinjTblHandle);
  DEBUG((EFI_D_INFO, "EINJ: AcpiTable->InstallAcpiTable(EINJ) = %r\n", Status));
  ASSERT_EFI_ERROR(Status);
    

  //
  //Add ERST table 
  //
  Status=AcpiTable->InstallAcpiTable(AcpiTable, mWheaData->Erst,sizeof (WHEA_ERST_ACPI_TABLE),&ErstTblHandle);
  DEBUG((EFI_D_INFO, "ERST: AcpiTable->InstallAcpiTable(ERST) = %r\n", Status));
  ASSERT_EFI_ERROR(Status);

  //
  //Add BERT table
  //
  Status=AcpiTable->InstallAcpiTable(AcpiTable, mWheaData->Bert,sizeof (WHEA_BERT_ACPI_TABLE),&BertTblHandle);
  DEBUG((EFI_D_INFO, "BERT: AcpiTable->InstallAcpiTable(BERT) = %r\n", Status));
  ASSERT_EFI_ERROR(Status);

  //
  //Add HEST table 
  //
  Status=AcpiTable->InstallAcpiTable(AcpiTable, mWheaData->Hest,mWheaData->Hest->Header.Length,&HestTblHandle);
  DEBUG((EFI_D_INFO, "HEST: AcpiTable->InstallAcpiTable(HEST) = %r\n", Status));
  ASSERT_EFI_ERROR(Status);

  // Close all the events
  gBS->CloseEvent(gReadyToBootEvent);


}

//<AMI_PHDR_START>
//---------------------------------------------------------------------------
//
// Name : InitializeWheaLib
//
// Description: This function will initialize pointers
//
// Input:
//  IN EFI_HANDLE           ImageHandle  - The firmware allocated handle for the EFI image.
//  IN EFI_SYSTEM_TABLE     *SystemTable - A pointer to the EFI System Table.
//
// Output: 
//  EFI_STATUS
//  EFI_SUCCESS - returned always
//
//---------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
InitializeWheaLib( 
IN EFI_HANDLE           ImageHandle,
IN EFI_SYSTEM_TABLE     *SystemTable
)
{
  if ((SystemTable != NULL) && (SystemTable->BootServices != NULL)) {
    gST = SystemTable;
    gBS=pBS = SystemTable->BootServices;
    gRT = SystemTable->RuntimeServices;
  }  
  return EFI_SUCCESS; 
}

//<AMI_PHDR_START>
//---------------------------------------------------------------------------
//
// Name : InitializeWhea
//
// Description:
//  Entry point for Whea driver.If Whea is enabled in setup,installs the
//  Wheaprotocol.Initialize respective WHEA components
//
// Input:
//  IN EFI_HANDLE           ImageHandle  - The firmware allocated handle for the EFI image.
//  IN EFI_SYSTEM_TABLE     *SystemTable - A pointer to the EFI System Table.
//
// Output:
//  EFI_STATUS
//  EFI_SUCCESS - returned always
//
//---------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
InitializeWhea (
  IN EFI_HANDLE             ImageHandle,
  IN EFI_SYSTEM_TABLE       *SystemTable
  )
{

  EFI_STATUS         Status;
  EFI_HANDLE         NewHandle = NULL;
  BOOLEAN            WheaSupport;


  //
  // Initialize the EFI Runtime Library
  //
  InitializeWheaLib(ImageHandle, SystemTable);
  WheaSupport = IsWheaEnabled ();
  if (!WheaSupport){
    //
    //Update WHEA ASL Object
    //
    Status = UpdateWheaAslObject();
    if (EFI_ERROR(Status)){
      TRACE((-1,"Failed to update WHEA ASL Object\n"));
    }
    return EFI_SUCCESS;
  }


  Status = gBS->AllocatePool(EfiRuntimeServicesData,sizeof(WHEA_MODULE_PRIVATE_DATA),(VOID**)&mWheaData);
  if (EFI_ERROR(Status)) {
      return Status;
  }

  Status = gBS->AllocatePool(EfiRuntimeServicesData,sizeof(WHEA_INTERFACE),(VOID**)&mWheaInterface);
  if (EFI_ERROR(Status)) {
    return Status;
  }

  //
  //Initialize HEST and BERT
  //
  WheaHestInit();
  WheaBertInit();

  mWheaInterface->WheaData= mWheaData;
  mWheaInterface->EfiWheaProtocol.AddBertErrorRecord = &AddBertErrorRecord;
  mWheaInterface->EfiWheaProtocol.AddHestErrorSource = &AddHestErrorRecord;
  mWheaInterface->EfiWheaProtocol.WheaErrLog         = 0;
  mWheaInterface->Signature = EFI_WHEA_INTERFACE_SIGNATURE;

  Status = gBS->InstallProtocolInterface (
                   &NewHandle,
                   &gEfiWheaProtocolGuid,
                   EFI_NATIVE_INTERFACE,
                   &(mWheaInterface->EfiWheaProtocol)
                   );

  //
  // Register events to create acpitables just before Boot.
  //
  EfiCreateEventReadyToBootEx (
        TPL_CALLBACK,
        SetWheaAcpiTables,
        NULL,
        &gReadyToBootEvent
        );

  return EFI_SUCCESS;

}
//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**        5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093      **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
