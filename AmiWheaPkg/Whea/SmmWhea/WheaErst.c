//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
// $Header: /Alaska/Projects/Intel/SandyBridge/Romley/RoseCity_4651_CRB_0ABYV/CORE/EM/WHEA/WheaErst.c 2     2/21/12 10:45a Stacyh $
//
// $Revision: 2 $
//
// $Date: 2/21/12 10:45a $
//**********************************************************************
// Revision History
// ----------------
// $Log: /Alaska/Projects/Intel/SandyBridge/Romley/RoseCity_4651_CRB_0ABYV/CORE/EM/WHEA/WheaErst.c $
// 
// 2     2/21/12 10:45a Stacyh
// [TAG]  		EIP80135
// [Description]  	Knoppix Live Boot test failed_0ABYV015_BQA
// [Files]  		Whea.h, WheaErst.c, WheaErst.h
// 
// 10    9/21/11 2:45a Manishj
// [TAG]  		EIP69326
// [Description]  	WHEA hardcoded to set up ICH registers for Error
// Injection.
// Moved the implementation of BiosWriteAccess() function from the porting
// section to the Generic part of the code.
// [Files]  		SbEinj.c
// WheaEinj.h
// WheaErst.h
// WheaErst.c
// 
// 9     7/25/11 2:25a Manishj
// [TAG]  		EIP63203
// [Category]  	Bug Fix
// [Severity]  	Minor
// [Symptom]  	Redhat Linux 6.1 reports APEI: Can not request iomem region
// <0000000079b3003e-0000000079b3003f> for GARs.
// [RootCause]  	Use of memory type as EfiACPIMemoryNVS to allocate memory
// for error records and addresses in the ERST.
// [Solution]  	Change memory type allocated error records and addresses
// in the ERST is changed from EfiACPIMemoryNVS to EfiReservedMemoryType.
// This resolved the error message. 
// [Files]  		WheaHest.c
// WheaErst.h
// WheaErst.c
// WheaEinj.c
// Whea.h
// 
// 1     4/13/07 5:14p Koti
//
//**********************************************************************

//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name: WheaErst.c
//
// Description: 
//   Provides OS the interface to write read and clear dummy write
//   operation for storing and retrieving  hardware error record
//   to and from a persistent storage.
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#include "WheaErst.h"
#include <Library/AmiBufferValidationLib.h>

extern WHEA_MODULE_PRIVATE_DATA  *mWheaData;

//
// Including Flash Protocol for using flash services
//
FLASH_PROTOCOL   *Flash = NULL;
FLASH_PROTOCOL   *Flash;

WHEA_ERST_REGISTERS        *mErstReg;

UINT8                      *mPersistentStoreBufferPtr;
UINT32                      mFreeSpaceInPersistentStore;
UINT16                      mTotalErrorRecord = 0;


UEFI_ERROR_RECORD_HEADER     *mElarPtr;


WHEA_ERST_ACPI_TABLE ErstAcpiTable = {
  //
  //AcpiHeader ,OEMTABLEID -AMI ERST 
  //
  {ERST_SIG,sizeof(WHEA_ERST_ACPI_TABLE),1,0,"AMIER",0x545352452E494D41,0,0x2E494D41,0},

  //
  //WheaSerialHeader
  //
  {12, 0, WHEA_ERST_INSTR_ENTRIES},

  //
  //ErstBeginWriteEntry [0]
  //
  {
    {ERST_BEGIN_WRITE_OPERATION, ERST_WRITE_REGISTER_VALUE, WHEA_CLEAR_FLAG, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_BYTE, REG_BIT_OFFSET0, WHEA_ACCESS_BYTE, 0,
     ERST_BEGIN_WRITE_OPERATION, WHEA_BYTE_MASK   },

    //
    //ErstBeginReadEntry [1]
    //
    {ERST_BEGIN_READ_OPERATION, ERST_WRITE_REGISTER_VALUE, WHEA_CLEAR_FLAG, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSMEM,  REG_BIT_WIDTH_BYTE, REG_BIT_OFFSET0, WHEA_ACCESS_BYTE, 0,
     ERST_BEGIN_READ_OPERATION, WHEA_BYTE_MASK },

    //
    //ErstBeginClearEntry [2]
    //
    {ERST_BEGIN_CLEAR_OPERATION, ERST_WRITE_REGISTER_VALUE, WHEA_CLEAR_FLAG, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_BYTE, REG_BIT_OFFSET0, WHEA_ACCESS_BYTE, 0,
     ERST_BEGIN_CLEAR_OPERATION, WHEA_BYTE_MASK  },

    //
    //ErstEndOperationEntry [3]
    //
    {ERST_END_OPERATION, ERST_WRITE_REGISTER_VALUE, WHEA_CLEAR_FLAG, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_BYTE, REG_BIT_OFFSET0, WHEA_ACCESS_BYTE, 0,
     ERST_END_OPERATION, WHEA_BYTE_MASK          },

    //
    //ErstSetRecOffsetEntry [4]
    //
    {ERST_SET_RECORD_OFFSET, ERST_WRITE_REGISTER, WHEA_CLEAR_FLAG, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_DWORD, REG_BIT_OFFSET0, WHEA_ACCESS_DWORD, 0,
     0x0, WHEA_DWORD_MASK                 },

    //
    //ErstExecOperEntry [5]
    //
    {ERST_EXECUTE_OPERATION, ERST_WRITE_REGISTER_VALUE, WHEA_CLEAR_FLAG, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSIO, REG_BIT_WIDTH_BYTE, REG_BIT_OFFSET0, WHEA_ACCESS_BYTE,SMIPORT,
     ERST_EXECUTE_OPERATION_CMD, WHEA_BYTE_MASK                     },

    //
    //ErstCheckBusyEntry [6]
    //
    {ERST_CHECK_BUSY_STATUS, ERST_READ_REGISTER_VALUE, WHEA_CLEAR_FLAG, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSMEM,REG_BIT_WIDTH_BYTE, REG_BIT_OFFSET0, WHEA_ACCESS_BYTE, 0,
     ERST_BUSY_STS_VALUE, WHEA_BYTE_MASK         },

    //
    //ErstGetOperationStatusEntry [7]
    //
    {ERST_GET_OPERATION_STATUS, ERST_READ_REGISTER, WHEA_CLEAR_FLAG, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSMEM,  REG_BIT_WIDTH_BYTE, REG_BIT_OFFSET0, WHEA_ACCESS_BYTE, 0,
     0, WHEA_BYTE_MASK                       },

    //
    //ErstGetRecordIdentifierEntry [8]
    //
    {ERST_GET_RECORD_IDENTIFIER, ERST_READ_REGISTER, WHEA_CLEAR_FLAG, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_QWORD, REG_BIT_OFFSET0, WHEA_ACCESS_QWORD, 0,
     0, WHEA_QWORD_MASK    },

    //
    //ErstSetRecordIdentifierEntry [9]
    //
    {ERST_SET_RECORD_IDENTIFIER, ERST_WRITE_REGISTER, WHEA_CLEAR_FLAG, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_QWORD, REG_BIT_OFFSET0, WHEA_ACCESS_QWORD, 0,
     0, WHEA_QWORD_MASK     },

    //
    //ErstGetRecordCountEntry [10]
    //
    {ERST_GET_RECORD_COUNT, ERST_READ_REGISTER, WHEA_CLEAR_FLAG, WHEA_RESERVED, 
     WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_WORD, REG_BIT_OFFSET0, WHEA_ACCESS_WORD, 0 ,
     0, WHEA_WORD_MASK              },

    //
    //ErstBeginDummeyWriteEntry [11]
    //
    {ERST_BEGIN_DUMMY_WRITE_OPERATION, ERST_WRITE_REGISTER_VALUE, 0x0, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_BYTE, REG_BIT_OFFSET0, WHEA_ACCESS_BYTE, 0,
     ERST_BEGIN_DUMMY_WRITE_OPERATION, WHEA_BYTE_MASK       },

     //
    //Reserved [12]
    //
    {ERST_RESERVED, ERST_NOOP, WHEA_CLEAR_FLAG, WHEA_RESERVED,
    WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_BYTE, REG_BIT_OFFSET0, WHEA_ACCESS_BYTE, 0,
    0, WHEA_BYTE_MASK    },

    //
    //ErstGetElar [13]
    //
    {ERST_GET_ERROR_LOG_ADDRESS_RANGE, ERST_READ_REGISTER, WHEA_CLEAR_FLAG, WHEA_RESERVED,
    WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_QWORD, REG_BIT_OFFSET0, WHEA_ACCESS_QWORD, 0,
    0, WHEA_QWORD_MASK    },

    //
    //ErstGetElarLength [14]
    //
    {ERST_GET_ERROR_LOG_ADDRESS_LENGTH, ERST_READ_REGISTER, WHEA_CLEAR_FLAG, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_DWORD, REG_BIT_OFFSET0, WHEA_ACCESS_DWORD, 0, 0, 0xffffffff         },

    //
    //ErstGetElarAttributes [15]
    //
    {ERST_GET_ERROR_LOG_ADDRESS_ATTR, ERST_READ_REGISTER, WHEA_CLEAR_FLAG, WHEA_RESERVED, 
     WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_BYTE, REG_BIT_OFFSET0, WHEA_ACCESS_BYTE, 0, 
     0, WHEA_BYTE_MASK              },
  }
};


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Name :  InitFlash
//
// Description:
//  Initializes services required for Flash Functions
//
// Input:
//  None
//
// Output:
//  EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
InitFlash (
)
{  
  BOOLEAN InSmm = FALSE;
  EFI_SMM_BASE2_PROTOCOL    *mSmmBase2;
  EFI_STATUS Status;

  Status = gBS->LocateProtocol (
                  &gEfiSmmBase2ProtocolGuid,
                  NULL,
                  (VOID **) &mSmmBase2
                  );

  if(!EFI_ERROR(Status)) {

     mSmmBase2->InSmm (mSmmBase2, &InSmm);
  } else {

      return EFI_NOT_FOUND;
  }
  
  if(InSmm) { 
    return gBS->LocateProtocol (
                 &gFlashSmmProtocolGuid,
                 NULL,
                 (VOID**)&Flash );


  } else {
    return gBS->LocateProtocol (
                 &gFlashProtocolGuid,
                 NULL,
                 (VOID**)&Flash );
  }
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Name :  WheaErstInit
//
// Description:
//  Creates Error Log Address Range to be used by ERST serial instruction and 
//  Persistent Store Buffer.Update ERST Table, Copy ERST ACPI table to boot memory
//  space and Update WHEA private data structure
//
// Input:
//  VOID
//
// Output:
//  EFI_STATUS 
//
// Notes:
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS 
WheaErstInit (
)
{

  EFI_STATUS              Status;
  PERSISTENT_ERROR_RECORD *PersistentErrorRecordPtr;
  WHEA_ERST_ACPI_TABLE    *ErstAcpiTablePtr;
  UINT64                  TempAddr;
  VOID                    *FvWheaBase;

  TempAddr = FV_WHEA_BASE;
  FvWheaBase = (VOID*)TempAddr;

  InitFlash();

  //
  //Create Error Log Address Range to be used by ERST serial instruction
  //
  Status = gBS->AllocatePool (EfiReservedMemoryType,ELAR_SIZE + sizeof(WHEA_ERST_REGISTERS), (VOID**)&mElarPtr);
  if (EFI_ERROR(Status)) {
    return Status;
  }
  WheaZeroMemory(mElarPtr, ELAR_SIZE + sizeof(WHEA_ERST_REGISTERS) );

  mErstReg = (WHEA_ERST_REGISTERS*)mElarPtr;
  mElarPtr = (UEFI_ERROR_RECORD_HEADER*)((UINT8*)mElarPtr + sizeof(WHEA_ERST_REGISTERS));

  //
  //Create Persistent Store Buffer
  //
  Status = gSmst->SmmAllocatePool(EfiRuntimeServicesData,FV_WHEA_SIZE,(VOID**)&mPersistentStoreBufferPtr);
  if (EFI_ERROR(Status)) {
    return Status;
  }
  WheaZeroMemory(mPersistentStoreBufferPtr, FV_WHEA_SIZE );

  //
  //Update ERST Table
  //
  ErstAcpiTable.SerializationInstEntry[0].RegisterRegion.Address= (UINT64)((UINTN)&mErstReg->CmdReg);
  ErstAcpiTable.SerializationInstEntry[1].RegisterRegion.Address= (UINT64)((UINTN)&mErstReg->CmdReg);
  ErstAcpiTable.SerializationInstEntry[2].RegisterRegion.Address= (UINT64)((UINTN)&mErstReg->CmdReg);
  ErstAcpiTable.SerializationInstEntry[11].RegisterRegion.Address= (UINT64)((UINTN)&mErstReg->CmdReg);

  ErstAcpiTable.SerializationInstEntry[3].RegisterRegion.Address= (UINT64)((UINTN)&mErstReg->EndOperation);
  ErstAcpiTable.SerializationInstEntry[4].RegisterRegion.Address= (UINT64)((UINTN)&mErstReg->RecordOffset);

  ErstAcpiTable.SerializationInstEntry[6].RegisterRegion.Address = (UINT64)((UINTN)&mErstReg->BusyStatus);


  ErstAcpiTable.SerializationInstEntry[7].RegisterRegion.Address= (UINT64)((UINTN)&mErstReg->OperationStatus);
  ErstAcpiTable.SerializationInstEntry[8].RegisterRegion.Address= (UINT64)((UINTN)&mErstReg->ValidRecordIdentifier);
  ErstAcpiTable.SerializationInstEntry[9].RegisterRegion.Address= (UINT64)((UINTN)&mErstReg->OSRecordIdentifier);
  ErstAcpiTable.SerializationInstEntry[10].RegisterRegion.Address= (UINT64)((UINTN)&mErstReg->RecordCount);

  ErstAcpiTable.SerializationInstEntry[13].RegisterRegion.Address= (UINT64)((UINTN)&mErstReg->ElarAddress);
  ErstAcpiTable.SerializationInstEntry[14].RegisterRegion.Address= (UINT64)((UINTN)&mErstReg->ElarLength);
  ErstAcpiTable.SerializationInstEntry[15].RegisterRegion.Address= (UINT64)((UINTN)&mErstReg->ElarAttributes);

  mErstReg->ElarAddress= (UINT64)((UINTN)mElarPtr);
  mErstReg->ElarLength= ELAR_SIZE;
  mErstReg->ElarAttributes= 0;

  //
  //Copy ERST ACPI table to boot memory space
  //
  Status = gBS->AllocatePool (EfiBootServicesData, sizeof(WHEA_ERST_ACPI_TABLE), (VOID**)&ErstAcpiTablePtr);
  if (EFI_ERROR(Status)) {
    return Status;
  }
  gBS->CopyMem(ErstAcpiTablePtr, &ErstAcpiTable, sizeof(WHEA_ERST_ACPI_TABLE));

  //
  //Update WHEA private data structure
  //
  mWheaData->Erst= ErstAcpiTablePtr;
  mWheaData->ErrorLogAddressRange= mElarPtr;
  mWheaData->PersistentStoreBuffer= mPersistentStoreBufferPtr;

  //
  // Copy persistent store buffer. Update RecordCount , FirmRecordIdentifier
  // and mFreeSpaceInPersistentStore.
  // mFreeSpaceInPersistentStore will be updated by the end of this function
  //
  mFreeSpaceInPersistentStore= FV_WHEA_SIZE;
  mErstReg->RecordCount= 0;
  mErstReg->ValidRecordIdentifier= 0xffffffffffffffff;

  gBS->CopyMem(mPersistentStoreBufferPtr, FvWheaBase, FV_WHEA_SIZE);

  PersistentErrorRecordPtr= (PERSISTENT_ERROR_RECORD*)mPersistentStoreBufferPtr;

  if (PersistentErrorRecordPtr->NvPrependData.MagicNum == WHEA_PREPEND_MAGIC_NUMBER) {

    while ( (PersistentErrorRecordPtr->NvPrependData.MagicNum == WHEA_PREPEND_MAGIC_NUMBER)
              && ((UINT64)((UINTN)PersistentErrorRecordPtr) < (UINT64)((UINTN)mPersistentStoreBufferPtr+FV_WHEA_SIZE-PS_PREPEND_DATA_SIZE)))
    {

      if (PersistentErrorRecordPtr->NvPrependData.RecordValidity == FLASH_ERASE_VALUE) {

         mErstReg->ValidRecordIdentifier= PersistentErrorRecordPtr->UefiErrorRecord.RecordID;
         mErstReg->RecordCount= mErstReg->RecordCount+1;
      }

      mTotalErrorRecord= mTotalErrorRecord + 1;
      mFreeSpaceInPersistentStore= mFreeSpaceInPersistentStore-(PersistentErrorRecordPtr->UefiErrorRecord.RecLength+PS_PREPEND_DATA_SIZE+PS_APPEND_DATA_SIZE);
      PersistentErrorRecordPtr= (PERSISTENT_ERROR_RECORD*)((UINT8*)PersistentErrorRecordPtr +(PersistentErrorRecordPtr->UefiErrorRecord.RecLength+PS_PREPEND_DATA_SIZE+PS_APPEND_DATA_SIZE));

    }

  }

  return EFI_SUCCESS;
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Name : GetNextValidRecord
//
// Description:
//  Find valid record
// 
// Input:
//   VOID
//
// Output: 
//   UINT8 FoundValidRecord ( 0 or 1 )
//
// Notes:
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

UINT8
GetNextValidRecord (
  UINT16                   *NumOfRecords,
  PERSISTENT_ERROR_RECORD  *PersErrorRecordPtr,
  PERSISTENT_ERROR_RECORD  **PersErrorRecordPtr2 )
{

  UINT8 FoundValidRecord=0;

  for (*NumOfRecords=*NumOfRecords-1; *NumOfRecords>0; *NumOfRecords=*NumOfRecords-1) {

  //
  //Modified to update the record pointer to point for the next record every time
  //
  PersErrorRecordPtr = (PERSISTENT_ERROR_RECORD*)((UINT8*)PersErrorRecordPtr + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE  + PS_APPEND_DATA_SIZE);

    if (PersErrorRecordPtr->NvPrependData.RecordValidity ==  FLASH_ERASE_VALUE) {
      *PersErrorRecordPtr2 = PersErrorRecordPtr;
      FoundValidRecord= 1;
      break;
    }
    mTotalErrorRecord = mTotalErrorRecord - 1;
    mFreeSpaceInPersistentStore = mFreeSpaceInPersistentStore
                                 + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE + PS_APPEND_DATA_SIZE;

  }

  return FoundValidRecord;

}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Name: DeleteMarkedErrorRecord
//
// Description:
//   Deletes error record from peristent store
//
// Input:
//   None
//
// Output:
//   None
//
// Notes:
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID
DeleteMarkedErrorRecord ( void )
{
    PERSISTENT_ERROR_RECORD  *PersErrorRecordPtr;
    PERSISTENT_ERROR_RECORD  *PersErrorRecordPtr2;
    EFI_STATUS                Status;
    UINT16                    NumOfRecords;
    UINT8                     PersistentStoreModified=0;
    UINT64                    TempAddress;
    VOID                     *FvWheaBase;
    UINT32                    TotalRecToCopy,RecBefDel=0;
    const UINT8              *EndOfPersistentRecordBuffer = (UINT8*)mPersistentStoreBufferPtr + FV_WHEA_SIZE; 

    TempAddress = FV_WHEA_BASE;
    FvWheaBase = (VOID*)TempAddress;

    PersErrorRecordPtr  = (PERSISTENT_ERROR_RECORD*)mPersistentStoreBufferPtr;

    for (NumOfRecords=mTotalErrorRecord; NumOfRecords>0; NumOfRecords--) {
        
        /// AmiValidateSmramBuffer(): Restricting UefiErrorRecord.RecLength for access to any value outside of SMRAM.
        Status = AmiValidateSmramBuffer((UINT8*)PersErrorRecordPtr, PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE);
        if (EFI_ERROR(Status)){
            DEBUG((DEBUG_ERROR, "%a() Exit-1: PersErrorRecordPtr: RecLength outside of SMRAM\n", __FUNCTION__));
            break;
        }
        
        /// Restricting that UefiErrorRecord.RecLength should not cross the WHEA Buffer.
        if(((UINT8*)PersErrorRecordPtr + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE) < EndOfPersistentRecordBuffer) {

            //
            // Checking if record is marked for delete. If so, free that space used by this record, 
            // decrease rec count by one and calculate total record to be finally copied to pstore.
            //
            if (PersErrorRecordPtr->NvPrependData.RecordValidity ==  MARKED_AS_DELETE ) {
                PersistentStoreModified = 1;
                mTotalErrorRecord = mTotalErrorRecord - 1;
                mFreeSpaceInPersistentStore = mFreeSpaceInPersistentStore
                                         + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE + PS_APPEND_DATA_SIZE;
                TotalRecToCopy = FV_WHEA_SIZE - mFreeSpaceInPersistentStore - RecBefDel;
                
                //
                // Get next valid record from remaining records in pstore
                //
                if (GetNextValidRecord(&NumOfRecords, PersErrorRecordPtr, &PersErrorRecordPtr2) == 1) {
                    
                    /// Restricting RecLength of next record should not cross the WHEA Buffer.
                    if(((UINT8*)PersErrorRecordPtr2 + PersErrorRecordPtr2->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE ) > EndOfPersistentRecordBuffer) {
                        DEBUG((DEBUG_ERROR, "Exit-3: PersErrorRecordPtr2: RecLength Went out of Bounds\n"));
                        break;
                    }
                
                    if ( mFreeSpaceInPersistentStore <= FV_WHEA_SIZE ) {
                     TotalRecToCopy = FV_WHEA_SIZE - mFreeSpaceInPersistentStore - RecBefDel;
                     PersistentStoreModified = 1;
                     
                     /// AmiValidateSmramBuffer(): Restricting TotalRecToCopy for access to any value outside of SMRAM.
                     Status = AmiValidateSmramBuffer((UINT8*)PersErrorRecordPtr2, TotalRecToCopy);
                     if (EFI_ERROR(Status)){
                         DEBUG((DEBUG_ERROR, "%a() Exit-4: TotalRecToCopy: RecLength outside of SMRAM\n", __FUNCTION__));
                         break;
                     }
					 
					 /// Restricting RecLength of next record should not cross the WHEA Buffer.
                     if(((UINT8*)PersErrorRecordPtr2 + TotalRecToCopy ) > EndOfPersistentRecordBuffer) {
                         DEBUG((DEBUG_ERROR, "Exit-5: TotalRecToCopy: RecLength Went out of Bounds\n"));
                         break;
                     }

                     //
                     // PersErrorRecordPtr2 will contain updated pstore error records from GetNextValidRecord method.
                     //
                     MemCpy(PersErrorRecordPtr, PersErrorRecordPtr2, TotalRecToCopy);
                     PersErrorRecordPtr = (PERSISTENT_ERROR_RECORD*)((UINT8*)PersErrorRecordPtr + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE  + PS_APPEND_DATA_SIZE);
                    }
                }
                break;
                }
                RecBefDel = RecBefDel + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE + PS_APPEND_DATA_SIZE;
                PersErrorRecordPtr = (PERSISTENT_ERROR_RECORD*)((UINT8*)PersErrorRecordPtr + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE + PS_APPEND_DATA_SIZE);
        } else {
            DEBUG((DEBUG_ERROR, "Exit-2: PersErrorRecordPtr: RecLength outside of SMRAM\n"));
            break;
        }
    }

    if (PersistentStoreModified == 1) {
      if ( mFreeSpaceInPersistentStore <= FV_WHEA_SIZE ) {

        //
        // Erasing block from base upto whea size
        //
        Status = Flash->Erase((UINT8*)FvWheaBase,(UINTN)FV_WHEA_SIZE);

        //
        // Writing record only if Erase is successful
        //
        if( Status == EFI_SUCCESS ) {

          //
          // Checking if record count register is not having zero and free space variable does not exceed FV_WHEA_SIZE
          //
          if ( mErstReg->RecordCount != 0 ) {
            Flash->Write((UINT8*)FvWheaBase, FV_WHEA_SIZE - mFreeSpaceInPersistentStore ,(UINT8*)mPersistentStoreBufferPtr);
          }
        }
      }
    }
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Name: ClearErrorRecord
//
// Description:
//   Searches the persistent store for given record id.If found then
//   mark the error record as cleared.Subtract RecordCount by 1, if
//   GetRecordId is pointing to SetRecordId, then make sure GetRecordId
//   points to a valid error record
//
// Input:
//   UINT64 RecordId
//
// Output:
//   UINT8 Command Status
//
// Notes:
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

UINT8
ClearErrorRecord (
  UINT64 RecordId )
{

    PERSISTENT_ERROR_RECORD *PersErrorRecordPtr;
    EFI_STATUS               Status;
    UINT16                   NumOfRecords;
    UINT16                   TmpNumOfRecords;
    UINT8                    CommandStatus = ERST_RECORD_NOT_FOUND;
    const UINT8              *EndOfPersistentRecordBuffer = (UINT8*)mPersistentStoreBufferPtr + FV_WHEA_SIZE;

    UINT64                   TempAddress;
    VOID                    *FvWheaBase; 

    TempAddress = FV_WHEA_BASE;
    FvWheaBase = (VOID*)TempAddress;

    PersErrorRecordPtr = (PERSISTENT_ERROR_RECORD*)mPersistentStoreBufferPtr;

    for (NumOfRecords=mTotalErrorRecord;NumOfRecords>0;NumOfRecords--) {
        
        /// AmiValidateSmramBuffer(): Restricting UefiErrorRecord.RecLength for access to any value outside of SMRAM.
        Status = AmiValidateSmramBuffer((UINT8*)PersErrorRecordPtr, PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE);
        if (EFI_ERROR(Status)){
            CommandStatus = ERST_FAILED;
            DEBUG((DEBUG_ERROR, "%a() Exit-1: PersErrorRecordPtr: Buffer outside of SMRAM\n", __FUNCTION__));
            break;
        }
        
        /// Restricting that UefiErrorRecord.RecLength should not cross the WHEA Buffer.
        if(((UINT8*)PersErrorRecordPtr + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE) > EndOfPersistentRecordBuffer) {
            DEBUG((DEBUG_ERROR, "%a() Exit-2: PersErrorRecordPtr: RecLength outside of SMRAM\n", __FUNCTION__));
            CommandStatus = ERST_FAILED;
            break;
        }

      if (PersErrorRecordPtr->UefiErrorRecord.RecordID == RecordId && PersErrorRecordPtr->NvPrependData.RecordValidity ==  FLASH_ERASE_VALUE) {

        mErstReg->RecordCount = mErstReg->RecordCount-1;
        PersErrorRecordPtr->NvPrependData.RecordValidity = MARKED_AS_DELETE;
        Status = Flash->Write((UINT8*)FvWheaBase+ ((UINT64)(UINTN)&PersErrorRecordPtr->NvPrependData.RecordValidity) - (UINT64)((UINTN)mPersistentStoreBufferPtr),1, (UINT8*)(&PersErrorRecordPtr->NvPrependData.RecordValidity));

        if( EFI_ERROR(Status) ) {
          CommandStatus = ERST_FAILED;  // Clearing failed
          break;
        }

        if (RecordId == mErstReg->ValidRecordIdentifier) {
          if ( mErstReg->RecordCount == 0) {
            mErstReg->ValidRecordIdentifier = 0xffffffffffffffff;
          } else {

              PersErrorRecordPtr = (PERSISTENT_ERROR_RECORD*)((UINT8*)PersErrorRecordPtr + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE + PS_APPEND_DATA_SIZE);
              NumOfRecords = NumOfRecords-1;
              TmpNumOfRecords = NumOfRecords;
              for (;NumOfRecords>0;NumOfRecords--) {
                if (PersErrorRecordPtr->NvPrependData.RecordValidity ==  FLASH_ERASE_VALUE) {
                  mErstReg->ValidRecordIdentifier = PersErrorRecordPtr->UefiErrorRecord.RecordID;
                  break;
                }
              }
              if( RecordId == mErstReg->ValidRecordIdentifier) {
                PersErrorRecordPtr = (PERSISTENT_ERROR_RECORD*)mPersistentStoreBufferPtr;
                for (;TmpNumOfRecords>0;TmpNumOfRecords--) {
                  if (PersErrorRecordPtr->NvPrependData.RecordValidity ==  FLASH_ERASE_VALUE) {
                    mErstReg->ValidRecordIdentifier = PersErrorRecordPtr->UefiErrorRecord.RecordID;
                    break;
                  }
                }
              }
          }
        }
        CommandStatus = ERST_SUCCESS;
        break;
      }
    PersErrorRecordPtr = (PERSISTENT_ERROR_RECORD*)((UINT8*)PersErrorRecordPtr + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE + PS_APPEND_DATA_SIZE);

    }

    return CommandStatus;
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Name: ErstWriteErrorRecord
//
// Description:
//   Clears the given error record if it is already available in the persistent store,
//   If there is no space in persistent store then delete all records marked as clear,
//   Check again if there is free space in persistent store to write a error record, 
//   If so append the error record to the persistent store.Increment RecordCount by 1,
//   If previously persistent store is empty, then GetRecordId should point to the 
//   newly written record, Gets error record from error log address range,if its a
//   valid record write the error record to persistent store
//
// Input:
//   None
//
// Output:
//   None
//
// Notes:
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID
ErstWriteErrorRecord ( void )
{
    UEFI_ERROR_RECORD_HEADER  *ErrorRecordPtr;
    EFI_STATUS                 Status;
    UINT8                      CommandStatus = ERST_SUCCESS;
    PERSISTENT_ERROR_RECORD   *PersistentErrorRecordPtr;
    NV_APPEND_DATA            *NvAppendDataPtr;

    UINT64                     TempAddress;
    VOID                      *FvWheaBase;
    const UINT8                *EndOfElarRegionBuffer = (UINT8*)mElarPtr + ELAR_SIZE; 

    TempAddress = FV_WHEA_BASE;
    FvWheaBase = (VOID*)TempAddress;

    //
    //Set Busy Status
    //
    mErstReg->BusyStatus = 1;

    /// Restricting RecordOffset should not be outside ELAR Region.
    if (((UINT8*)mElarPtr + mErstReg->RecordOffset) > EndOfElarRegionBuffer) {
        DEBUG((DEBUG_ERROR, "%a() Exit-1: mErstReg->RecordOffset: outside of ELAR Region\n", __FUNCTION__));
        CommandStatus = ERST_FAILED;
        goto Exit;
    }
    
    //
    //Get Error Record from Error Log Address Range
    //
    ErrorRecordPtr = (UEFI_ERROR_RECORD_HEADER*)((UINT8*)mElarPtr + mErstReg->RecordOffset);

    /// Restricting RecLength should not be outside ELAR Region.
    if (((UINT8*)ErrorRecordPtr + ErrorRecordPtr->RecLength) > EndOfElarRegionBuffer) {
        DEBUG((DEBUG_ERROR, "%a() Exit-2: ErrorRecordPtr->RecLength: outside of ELAR Region\n", __FUNCTION__));
        CommandStatus = ERST_FAILED;
        goto Exit;
    }
    
    //
    //Check if Error Record is a valid error record
    //
    if (ErrorRecordPtr->SignatureStart  == (SIGNATURE_32 ('C','P','E','R')) && ErrorRecordPtr->SignatureEnd == 0xffffffff) {

      //
      // Checks if record is already present in pstore. If so, then it will be cleared and this new record will be written instead.
      //
      ClearErrorRecord(mErstReg->OSRecordIdentifier);

      //
      // Checks for free space in pstore. If free space is not available, records marked for delete will
      // will be permanently removed from pstore.
      //
      if (mFreeSpaceInPersistentStore < (ErrorRecordPtr->RecLength+PS_PREPEND_DATA_SIZE+PS_APPEND_DATA_SIZE)) {
        DeleteMarkedErrorRecord();
      }

      //
      // Check if free space is exceeding flash whea size allocated and free space is enough to hold the current record size
      //
      if ( ( mFreeSpaceInPersistentStore >= (ErrorRecordPtr->RecLength+PS_PREPEND_DATA_SIZE+PS_APPEND_DATA_SIZE) ) && ( mFreeSpaceInPersistentStore <= FV_WHEA_SIZE ) ) {

        //
        // For the first valid record to be written, update ValidRecordIdentifier field with current record's id
        //
        if (mErstReg->ValidRecordIdentifier == 0xffffffffffffffff) {
          mErstReg->ValidRecordIdentifier = ErrorRecordPtr->RecordID;
        }

        //mErstReg->RecordCount = mErstReg->RecordCount + 1;
        //mTotalErrorRecord = mTotalErrorRecord + 1;
		
        Status = AmiValidateMemoryBuffer((UINT8*)ErrorRecordPtr,  ErrorRecordPtr->RecLength);
        if (EFI_ERROR(Status)){
            DEBUG((DEBUG_ERROR, "%a() Exit-3: ErrorRecordPtr->RecLength: outside of ELAR Region\n", __FUNCTION__));
            CommandStatus = ERST_FAILED;
            goto Exit;
        }
        
        //
        // Update persistent store buffer with header and footer(Magic Num, RecordValidity field)
        //
        CopyMem ((UINT8*)mPersistentStoreBufferPtr + (FV_WHEA_SIZE - mFreeSpaceInPersistentStore+PS_PREPEND_DATA_SIZE), ErrorRecordPtr, ErrorRecordPtr->RecLength);
        PersistentErrorRecordPtr = (PERSISTENT_ERROR_RECORD*)((UINT8*)mPersistentStoreBufferPtr + (FV_WHEA_SIZE - mFreeSpaceInPersistentStore));
        PersistentErrorRecordPtr->NvPrependData.MagicNum = WHEA_PREPEND_MAGIC_NUMBER;
        PersistentErrorRecordPtr->NvPrependData.RecordValidity = FLASH_ERASE_VALUE;
        NvAppendDataPtr = (NV_APPEND_DATA*)((UINT8*)PersistentErrorRecordPtr + ErrorRecordPtr->RecLength + PS_PREPEND_DATA_SIZE);
        NvAppendDataPtr->MagicNum = WHEA_APPEND_MAGIC_NUMBER;
        if( ( mFreeSpaceInPersistentStore <= FV_WHEA_SIZE ) ) {
          Status = Flash->Write((UINT8*)FvWheaBase+(FV_WHEA_SIZE - mFreeSpaceInPersistentStore), ErrorRecordPtr->RecLength + PS_PREPEND_DATA_SIZE + PS_APPEND_DATA_SIZE, (UINT8*)PersistentErrorRecordPtr);
          //  DEBUG ((0xffffffff, "EXIT ErstWriteErrorRecordflash %r\n", Status));
          if( !(EFI_ERROR(Status)) ) {
           
            //Increment number of records, total records and modifying free space in pstore only if write to flash is successful
           
            mErstReg->RecordCount = mErstReg->RecordCount + 1;
            mTotalErrorRecord = mTotalErrorRecord + 1;
            mFreeSpaceInPersistentStore = mFreeSpaceInPersistentStore - (ErrorRecordPtr->RecLength + PS_PREPEND_DATA_SIZE + PS_APPEND_DATA_SIZE);
          } else {
              CommandStatus = ERST_FAILED;
          }
        } 
      } else {
          CommandStatus = ERST_NOT_ENOUGH_SPACE;
      }

    } else {
        CommandStatus = ERST_RECORD_NOT_FOUND;
    }
    
Exit: 
    mErstReg->OperationStatus = CommandStatus;
    mErstReg->BusyStatus = 0;
    return;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Name : ErstReadErrorRecord
//
// Description: 
//   Search the persistent store for given record id.If the error record is found
//   then transfer the record to the error log address range update GetRecordId
//   register to point to next error record
//
// Input:
//   None
//
// Output:
//   None
//
// Notes:
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID
ErstReadErrorRecord ( void )
{

    PERSISTENT_ERROR_RECORD          *PersErrorRecordPtr;
    UINT16                            NumOfRecords;
    UINT16                            TmpNumOfRecords;
    UINT8                             CommandStatus = ERST_RECORD_NOT_FOUND;
    BOOLEAN                           RecFound = FALSE, ValidIdSet = FALSE;
    ERROR_RECORD_SERIALIZATION_INFO  *ErrorRecordSerInfoPtr;
    UEFI_ERROR_RECORD_HEADER         *UefiErrorRecordPtr;
    EFI_STATUS                        Status;
    const UINT8                      *EndOfPersistentRecordBuffer = (UINT8*)mPersistentStoreBufferPtr + FV_WHEA_SIZE; 
    const UINT8                      *EndOfElarRegionBuffer = (UINT8*)mElarPtr + ELAR_SIZE; 
//
// 1. ACPI SPEC50  - 18.5.5.2 Reading
// Sets some internal state to indicate that it is busy. OSPM polls by executing a
// CHECK_BUSY_STATUS action until the operation is completed.
//
    //
    //Set Busy Status
    //
    mErstReg->BusyStatus = 1;

//
// 2.a. ACPI SPEC50  - 18.5.5.2 Reading
// If the identifier is 0x0 (unspecified), the platform reads the `first' error record from its persistent store. 
// First, is first valid error record in pstore.
//
    PersErrorRecordPtr = (PERSISTENT_ERROR_RECORD*)mPersistentStoreBufferPtr;

    if (mErstReg->OSRecordIdentifier==0 && mErstReg->RecordCount != 0) {

      for (NumOfRecords=mTotalErrorRecord;NumOfRecords>0;NumOfRecords--) {
          
          /// AmiValidateSmramBuffer(): Restricting UefiErrorRecord.RecLength for access to any value outside of SMRAM.
          Status = AmiValidateSmramBuffer((UINT8*)PersErrorRecordPtr, PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE);
          if (EFI_ERROR(Status)){
              CommandStatus = ERST_FAILED;
              DEBUG((DEBUG_ERROR, "%a() Exit-1: PersErrorRecordPtr: Buffer outside of SMRAM\n", __FUNCTION__));
              break;
          }          
          /// Restricting that UefiErrorRecord.RecLength should not cross the WHEA Buffer.
          if(((UINT8*)PersErrorRecordPtr + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE) > EndOfPersistentRecordBuffer) {
              DEBUG((DEBUG_ERROR, "%a() Exit-2: PersErrorRecordPtr: RecLength outside of SMRAM\n", __FUNCTION__));
              CommandStatus = ERST_FAILED;
              break;
          }
          
        if (PersErrorRecordPtr->NvPrependData.RecordValidity ==  FLASH_ERASE_VALUE) {
            
            /// Restricting RecordOffset outside ELAR Region. It should avoid underflow as well.
            if (((UINT8*)mElarPtr + mErstReg->RecordOffset) > EndOfElarRegionBuffer) {
                DEBUG((DEBUG_ERROR, "%a() Exit-2: RecordOffset: outside of ELAR Region\n", __FUNCTION__));
                CommandStatus = ERST_FAILED;
                break;
            }
          if ( PcdGet16(PcdElarSize) - mErstReg->RecordOffset >=  PersErrorRecordPtr->UefiErrorRecord.RecLength) {
              Status = AmiValidateMemoryBuffer((UINT8*)mElarPtr + mErstReg->RecordOffset, PersErrorRecordPtr->UefiErrorRecord.RecLength);
              if (EFI_ERROR(Status)){
                  CommandStatus = ERST_FAILED;
                  break;
              }
              CopyMem ((UINT8*)mElarPtr + mErstReg->RecordOffset, &PersErrorRecordPtr->UefiErrorRecord, PersErrorRecordPtr->UefiErrorRecord.RecLength);
              RecFound = TRUE;
              CommandStatus = ERST_SUCCESS;
              break;
          } else {

              CommandStatus = ERST_NOT_ENOUGH_SPACE;
              break;
          }
        }
        PersErrorRecordPtr = (PERSISTENT_ERROR_RECORD*)((UINT8*)PersErrorRecordPtr + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE + PS_APPEND_DATA_SIZE);
      }

//
// 2.b. ACPI SPEC50  - 18.5.5.2 Reading
// If the identifier is non-zero, the platform attempts to locate the specified error record on the persistent store.
//
    } else {

        for (NumOfRecords=mTotalErrorRecord; NumOfRecords>0; NumOfRecords--) {
            
            /// Restricting that UefiErrorRecord.RecLength should not cross the WHEA Buffer.
            if(((UINT8*)PersErrorRecordPtr + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE) > EndOfPersistentRecordBuffer) {
                DEBUG((DEBUG_ERROR, "%a() Exit-3: PersErrorRecordPtr: RecLength outside of SMRAM\n", __FUNCTION__));
                CommandStatus = ERST_FAILED;
                break;
            }
            
            /// Restricting RecordOffset outside ELAR Region. It should avoid underflow as well.
            if (((UINT8*)mElarPtr + mErstReg->RecordOffset) > EndOfElarRegionBuffer) {
                DEBUG((DEBUG_ERROR, "%a() Exit-4: RecordOffset: outside of ELAR Region\n", __FUNCTION__));
                CommandStatus = ERST_FAILED;
                break;
            }
            
          if (PersErrorRecordPtr->UefiErrorRecord.RecordID == mErstReg->OSRecordIdentifier && PersErrorRecordPtr->NvPrependData.RecordValidity ==  FLASH_ERASE_VALUE) {

            if ( PcdGet16(PcdElarSize)- mErstReg->RecordOffset >=  PersErrorRecordPtr->UefiErrorRecord.RecLength) {
//
// 3. ACPI SPEC50  - 18.5.5.2 Reading
// Transfer the record from the persistent store to the offset specified by OSPM from the base of
// the Error Log Address Range.
//
                Status = AmiValidateMemoryBuffer((UINT8*)mElarPtr + mErstReg->RecordOffset, PersErrorRecordPtr->UefiErrorRecord.RecLength);
                if (EFI_ERROR(Status)){
                    CommandStatus = ERST_FAILED;
                    break;
                }
              CopyMem ((UINT8*)mElarPtr + mErstReg->RecordOffset, &PersErrorRecordPtr->UefiErrorRecord, PersErrorRecordPtr->UefiErrorRecord.RecLength);
              RecFound = TRUE;
              CommandStatus = ERST_SUCCESS;
              break;
            } else {
                CommandStatus = ERST_NOT_ENOUGH_SPACE;
                break;
            }
          }
         PersErrorRecordPtr = (PERSISTENT_ERROR_RECORD*)((UINT8*)PersErrorRecordPtr + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE + PS_APPEND_DATA_SIZE);
        }

    } // End of else

//
//  4. ACPI SPEC50  - 18.5.5.2 Reading
//  Record the Identifier of the `next' valid error record that resides on the persistent store.
//
        if ( (RecFound == TRUE) && (mErstReg->OSRecordIdentifier == mErstReg->ValidRecordIdentifier) ) {
              TmpNumOfRecords= mTotalErrorRecord - NumOfRecords;

              //
              // Looping from record following current record till end of pstore
              //
              for (;(NumOfRecords-1)>0;NumOfRecords--) {
			  	  	
                  /// Restricting that UefiErrorRecord.RecLength should not cross the WHEA Buffer.
                  if(((UINT8*)PersErrorRecordPtr + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE) > EndOfPersistentRecordBuffer) {
                      DEBUG((DEBUG_ERROR, "%a() Exit-5: PersErrorRecordPtr: RecLength outside of SMRAM\n", __FUNCTION__));
                      break;
                  }
                  
                PersErrorRecordPtr = (PERSISTENT_ERROR_RECORD*)((UINT8*)PersErrorRecordPtr + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE + PS_APPEND_DATA_SIZE);
                if (PersErrorRecordPtr->NvPrependData.RecordValidity ==  FLASH_ERASE_VALUE) {
                  mErstReg->ValidRecordIdentifier = PersErrorRecordPtr->UefiErrorRecord.RecordID;
                  ValidIdSet = TRUE;
                  break;
                }
              }

              //
              // If search from current record to remaining records is done and no valid record was found,
              // move pointer again to beg of pstore and begin search for valid rec.
              //
              if( ValidIdSet == FALSE ) {
                  
                  PersErrorRecordPtr = (PERSISTENT_ERROR_RECORD*)mPersistentStoreBufferPtr;
                  for (;TmpNumOfRecords>0;TmpNumOfRecords--) {

                      /// Restricting that UefiErrorRecord.RecLength should not cross the WHEA Buffer.
                      if(((UINT8*)PersErrorRecordPtr + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE) > EndOfPersistentRecordBuffer) {
                          DEBUG((DEBUG_ERROR, "%a() Exit-6: PersErrorRecordPtr: RecLength outside of SMRAM\n", __FUNCTION__));
                          break;
                      }
                    
                      if ( PersErrorRecordPtr->NvPrependData.RecordValidity ==  FLASH_ERASE_VALUE ) {
                        mErstReg->ValidRecordIdentifier = PersErrorRecordPtr->UefiErrorRecord.RecordID;
                        ValidIdSet = TRUE;
                        break;
                      }
                      PersErrorRecordPtr = (PERSISTENT_ERROR_RECORD*)((UINT8*)PersErrorRecordPtr + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE + PS_APPEND_DATA_SIZE);
                  }
              }

              //
              // If ValidId is still false, it means there are no valid records in pstore other than the currently read one.
              //
              if( ValidIdSet == FALSE ) {
                mErstReg->ValidRecordIdentifier = 0xffffffffffffffff;
              }
        } // End if RecFound == TRUE

//
// 2.d. Reading ACPI SPEC50
//If the specified error record does not exist, set the status register
//Status to Record Not Found (0x05), and update the status register's Identifier field with the identifier of the first error record.
//
        if ( ( CommandStatus == ERST_RECORD_NOT_FOUND ) && ( mErstReg->RecordCount != 0 ) ){
             PersErrorRecordPtr = (PERSISTENT_ERROR_RECORD*)mPersistentStoreBufferPtr;
             TmpNumOfRecords= mTotalErrorRecord;
                for (;TmpNumOfRecords>0;TmpNumOfRecords--) {
                    
                    
                    /// Restricting that UefiErrorRecord.RecLength should not cross the WHEA Buffer.
                    if(((UINT8*)PersErrorRecordPtr + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE) > EndOfPersistentRecordBuffer) {
                        DEBUG((DEBUG_ERROR, "%a() Exit-7: PersErrorRecordPtr: RecLength outside of SMRAM\n", __FUNCTION__));
                        break;
                    }
                    
                    if (PersErrorRecordPtr->NvPrependData.RecordValidity ==  FLASH_ERASE_VALUE) {
                        mErstReg->ValidRecordIdentifier = PersErrorRecordPtr->UefiErrorRecord.RecordID;
                        ValidIdSet = TRUE;
                        break;
                     }
                     PersErrorRecordPtr = (PERSISTENT_ERROR_RECORD*)((UINT8*)PersErrorRecordPtr + PersErrorRecordPtr->UefiErrorRecord.RecLength + PS_PREPEND_DATA_SIZE + PS_APPEND_DATA_SIZE);
               }
			   
        }

            //
            //BUG FIX
            //
            //Windows 2008 server rc1 BUG, windows 2008 server expects Atributes field to be 0.
            //This bug may be fixed in future version of windows, until then need this code here.
            //
            if (((UINT8*)mElarPtr + mErstReg->RecordOffset) <  EndOfElarRegionBuffer) {
                
                UefiErrorRecordPtr= (UEFI_ERROR_RECORD_HEADER*)((UINT8*)mElarPtr + mErstReg->RecordOffset);
                ErrorRecordSerInfoPtr = (ERROR_RECORD_SERIALIZATION_INFO *) &UefiErrorRecordPtr->OSReserved;
            if((UINT8*)(ErrorRecordSerInfoPtr + sizeof(ERROR_RECORD_SERIALIZATION_INFO)) < EndOfElarRegionBuffer ) {
                ErrorRecordSerInfoPtr->Attributes = 0;
            } else {
                DEBUG((DEBUG_ERROR, "%a() Exit-9: RecordOffset: outside of ELAR Region\n", __FUNCTION__));
            }
        } else {
                DEBUG((DEBUG_ERROR, "%a() Exit-8: RecordOffset: outside of ELAR Region\n", __FUNCTION__));
            	CommandStatus = ERST_FAILED;
        }
        

    if (mErstReg->RecordCount == 0) {
      mErstReg->OperationStatus = ERST_RECORD_STORE_EMPTY;
    } else {
        mErstReg->OperationStatus = CommandStatus;
    }
    mErstReg->BusyStatus = 0;

}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Name : ErstClearErrorRecord
//
// Description:
//   Clears the Error record from persistent store.Calls ClearErrorRecord function
//
// Input:
//   None
//
// Output:
//   None
//
// Notes:
//   See ClearErrorRecord function description for more details
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID 
ErstClearErrorRecord ( void )
{

    UINT8                CommandStatus;

    //
    //Set Busy Status
    //
    mErstReg->BusyStatus = 1;
    CommandStatus = ClearErrorRecord(mErstReg->OSRecordIdentifier);
    mErstReg->OperationStatus = CommandStatus;
    mErstReg->BusyStatus = 0;

}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Name : ErstDummyWriteErrorRecord
//
// Description:
//   Writes a dummy error record to from persitent store
//
// Input:
//   None
//
// Output:
//   None
//
// Notes:
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID 
ErstDummyWriteErrorRecord ( void )
{

    mErstReg->OperationStatus = ERST_SUCCESS;
    mErstReg->BusyStatus = 0;

}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Name : ErstSWSMIHandler
//
// Description:
//   SMI handler for ERST
//
// Input:
//   DispatchHandle  - EFI Handle
//   DispatchContext - Pointer to the EFI_SMM_SW_DISPATCH_CONTEXT
//
// Output:
//   None
//
// Notes:
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

EFI_STATUS 
EFIAPI
ErstSWSMIHandler(
  IN EFI_HANDLE                        DispatchHandle,
  IN CONST EFI_SMM_SW_REGISTER_CONTEXT *RegisterContext,
  IN OUT EFI_SMM_SW_CONTEXT            *SwContext,
  IN OUT UINTN                         *CommBufferSize
)
{

    if (mErstReg->CmdReg == ERST_BEGIN_WRITE_OPERATION) {
      ErstWriteErrorRecord();

    } else if(mErstReg->CmdReg == ERST_BEGIN_READ_OPERATION) {
       ErstReadErrorRecord();

    } else if(mErstReg->CmdReg == ERST_BEGIN_CLEAR_OPERATION) {
       ErstClearErrorRecord();

    } else if(mErstReg->CmdReg == ERST_BEGIN_DUMMY_WRITE_OPERATION) {
       ErstDummyWriteErrorRecord();
    }
  return EFI_SUCCESS;

}
