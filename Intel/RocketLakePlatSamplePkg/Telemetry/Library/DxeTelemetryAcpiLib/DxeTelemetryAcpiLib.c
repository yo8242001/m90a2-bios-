/** @file
  This file implements firmware version information.

  Copyright (c) 2018 - 2020, Intel Corporation. All rights reserved.<BR>
  This program and the accompanying materials
  are licensed and made available under the terms and conditions of the BSD License
  which accompanies this distribution.  The full text of the license may be found at
  http://opensource.org/licenses/bsd-license.php

  THE PROGRAM IS DISTRIBUTED UNDER THE BSD LICENSE ON AN "AS IS" BASIS,
  WITHOUT WARRANTIES OR REPRESENTATIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED.

**/
#include "DxeTelemetryAcpiLib.h"
#include "DxeTelemetryHwErrRec.h"

BOOLEAN  mPtdtInstalled = FALSE;
UINTN    mTableKey;

GLOBAL_REMOVE_IF_UNREFERENCED EFI_ACPI_TABLE_PROTOCOL  *mAcpiTableProtocol          = NULL;
EFI_RSC_HANDLER_PROTOCOL                               *mRscHandlerProtocol         = NULL;

GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID  *mDriverHealthSupportList[] = {
  &gEfiAdapterInfoMotherBoardHealthGuid,
  &gEfiAdapterInfoCsmeGuid,
  &gEfiAdapterInfoMrcGuid,
  &gEfiAdapterInfoNvmeHealthGuid,
  NULL
};

/**
  This function calculates and updates an UINT8 checksum.

  @param  Buffer          Pointer to buffer to checksum
  @param  Size            Number of bytes to checksum

**/
VOID
AcpiPlatformChecksum (
  IN UINT8      *Buffer,
  IN UINTN      Size
  )
{
  UINTN ChecksumOffset;

  ChecksumOffset = OFFSET_OF (EFI_ACPI_DESCRIPTION_HEADER, Checksum);

  //
  // Set checksum to 0 first
  //
  Buffer[ChecksumOffset] = 0;

  //
  // Update checksum value
  //
  Buffer[ChecksumOffset] = CalculateCheckSum8(Buffer, Size);
}

/**
  Collect driver health information by CommponentID(Guid).

  @param[in]       ComponentID          The unique GUID associated with this device.
  @param[out]      AcpiDataBlock        Point to the buffer of driver health Acpi record
  @param[out]      AcpiDataSize         length of driver health Acpi record

  @retval EFI_SUCCESS                   All driver health info was collected successfully
  @retval EFI_NOT_FOUND                 No handles match the search or no record was found.
  @retval EFI_OUT_OF_RESOURCES          There is not enough memory resource.

**/
EFI_STATUS
DriverHealthAipDataCollection (
  IN EFI_GUID                 *ComponentID,
  OUT UINT8                   **AcpiDataBlock,
  OUT UINTN                   *AcpiDataSize
  )
{
  EFI_STATUS                                           Status;
  EFI_ADAPTER_INFORMATION_PROTOCOL                     *Aip;
  UINTN                                                HandleCount;
  EFI_HANDLE                                           *HandleBuffer;
  EFI_GUID                                             *InfoTypesBuffer;
  UINTN                                                InfoTypeBufferCount;
  UINTN                                                Index;
  UINTN                                                TypeIndex;
  BOOLEAN                                              Supported;
  UINT8                                                *DataBlock;
  UINTN                                                BlockSize;
  EFI_AIP_HEALTH_HEADER                                *AipPtr;
  EFI_DEVICE_PATH_PROTOCOL                             *DevicePath;
  UINTN                                                SizeOfDevicePath;
  UINTN                                                DevSpecificDataOffset;
  EFI_ACPI_TELEMETRY_HEALTH_DATA_RECORD_STRUCTURE      *AcpiDataBlockHeader;
  UINTN                                                AcpiDataSizeTemp;
  CHAR16                                               *DevicePathText;

  InfoTypesBuffer       = NULL;
  Status                = EFI_SUCCESS;
  AipPtr                = NULL;
  DataBlock             = NULL;
  BlockSize             = 0;
  DevSpecificDataOffset = 0;
  DevicePathText        = NULL;
  SizeOfDevicePath      = 0;
  *AcpiDataBlock        = NULL;
  *AcpiDataSize         = 0;
  AcpiDataSizeTemp      = 0;

  Status = gBS->LocateHandleBuffer (
                  ByProtocol,
                  &gEfiAdapterInformationProtocolGuid,
                  NULL,
                  &HandleCount,
                  &HandleBuffer
                  );
  if (EFI_ERROR (Status)) {
    //
    // gEfiAdapterInformationProtocolGuid protocol not installed yet!
    //
    DEBUG ((EFI_D_ERROR, "gEfiAdapterInformationProtocolGuid locate failed, status = [%x] \n", Status));
    return Status;
  }

  if (HandleBuffer == NULL) {
    DEBUG((EFI_D_ERROR, " HandleBuffer is null \n"));
    return EFI_INVALID_PARAMETER;
  }

  for (Index = 0; Index < HandleCount ; Index++) {
    Status = gBS->HandleProtocol (HandleBuffer[Index], &gEfiAdapterInformationProtocolGuid, (VOID **) &Aip);
    if (EFI_ERROR (Status)) {
      DEBUG ((EFI_D_ERROR, "HandleProtocol gEfiAdapterInformationProtocolGuid failed. \n"));
      return Status;
    } else {
      InfoTypeBufferCount = 0;
      Status = Aip->GetSupportedTypes (Aip, &InfoTypesBuffer, &InfoTypeBufferCount);
      if (EFI_ERROR (Status) || InfoTypesBuffer == NULL) {
        continue;
      }

      //
      // Check whether the AIP instance has FVI information block.
      //
      Supported = FALSE;
      for (TypeIndex = 0; TypeIndex < InfoTypeBufferCount; TypeIndex++) {
        if (CompareGuid (&InfoTypesBuffer[TypeIndex], ComponentID)) {
          Supported = TRUE;
          break;
        }
      }

      if (!Supported) {
        continue;
      }

      Status = Aip->GetInformation (Aip, ComponentID, (VOID **) &DataBlock, &BlockSize);
      DEBUG ((EFI_D_ERROR, "Aip->GetInformation, Status=[%x], data length=[%x]. \n", Status, BlockSize));
      if (EFI_ERROR (Status) || DataBlock == NULL || BlockSize == 0
        || BlockSize < sizeof (EFI_AIP_HEALTH_HEADER)) {
        DEBUG ((EFI_D_ERROR, "It is failed to built driver Health. \n"));
        continue;
      }

      AipPtr = (EFI_AIP_HEALTH_HEADER *) DataBlock;

      //
      // To handle driver health device path
      //
      Status = gBS->HandleProtocol (
                      HandleBuffer[Index],
                      &gEfiDevicePathProtocolGuid,
                      (VOID **) &DevicePath
                      );
      if (EFI_ERROR (Status)) {
        DEBUG ((EFI_D_ERROR, "Can't get DevicePath, Status = [%x]. \n", Status));
        break;
      } else {
        DevicePathText = ConvertDeviceNodeToText (DevicePath, FALSE, FALSE);
        if (DevicePathText == NULL) {
          DEBUG ((EFI_D_ERROR, "Invalid DevicePath node.\n"));
          break;
        }
      }
      SizeOfDevicePath = StrSize (DevicePathText);
      DevSpecificDataOffset = sizeof (EFI_ACPI_TELEMETRY_HEALTH_DATA_RECORD_STRUCTURE) + SizeOfDevicePath;

      //
      // To save the previous total size
      //
      AcpiDataSizeTemp = *AcpiDataSize;
      //
      // Get the total length (just include one default capsule instance for Mother board health)
      //
      if ((MAX_UINTN - DevSpecificDataOffset) < BlockSize - sizeof (EFI_AIP_HEALTH_HEADER)) {
        DEBUG ((EFI_D_ERROR, "Warning: found integer overflow.\n"));
        continue;
      }
      *AcpiDataSize += DevSpecificDataOffset + (BlockSize - sizeof (EFI_AIP_HEALTH_HEADER));

      if (*AcpiDataBlock == NULL) {
         //
         // Try to find the 1th health record
         //
        *AcpiDataBlock = AllocateZeroPool (*AcpiDataSize);
      } else {
        *AcpiDataBlock = ReallocatePool (AcpiDataSizeTemp, *AcpiDataSize, *AcpiDataBlock);
      }

      if (*AcpiDataBlock == NULL) {
        if (InfoTypesBuffer != NULL) {
          FreePool (InfoTypesBuffer);
        }

        if (HandleBuffer != NULL) {
          FreePool (HandleBuffer);
        }

        if (DataBlock != NULL) {
          FreePool (DataBlock);
        }

        return EFI_OUT_OF_RESOURCES;
       }

      *AcpiDataBlock      += AcpiDataSizeTemp;
      AcpiDataBlockHeader = (EFI_ACPI_TELEMETRY_HEALTH_DATA_RECORD_STRUCTURE *) (*AcpiDataBlock);

      AcpiDataBlockHeader->Header.RecordType        = FirmwareHealthDataRecord;
      AcpiDataBlockHeader->Header.RecordLength      = (UINT16) (*AcpiDataSize - AcpiDataSizeTemp);
      AcpiDataBlockHeader->Header.Revision          = TELEMETRY_ACPI_STRUCTURE_REVISION;
      AcpiDataBlockHeader->Reserved                 = 0;
      AcpiDataBlockHeader->AmHealthy                = AipPtr->Healthy;
      CopyGuid (&AcpiDataBlockHeader->DeviceSignature, &AipPtr->Signature);
      AcpiDataBlockHeader->DeviceSpecificDataOffset = (UINT32) DevSpecificDataOffset;

      if (SizeOfDevicePath > 0) {
        //
        // Add device path data to ACPI table
        //
        CopyMem (
          *AcpiDataBlock + sizeof (EFI_ACPI_TELEMETRY_HEALTH_DATA_RECORD_STRUCTURE),
          DevicePathText,
          SizeOfDevicePath
          );
      }

      //
      // Attach driver health special data
      //
      CopyMem (
        *AcpiDataBlock + DevSpecificDataOffset,
        DataBlock + sizeof (EFI_AIP_HEALTH_HEADER),
        BlockSize - sizeof (EFI_AIP_HEALTH_HEADER)
        );

      if (InfoTypesBuffer != NULL) {
        FreePool (InfoTypesBuffer);
      }

      if (DataBlock != NULL) {
        FreePool (DataBlock);
      }
    }
  }

  FreePool (HandleBuffer);

  if ((*AcpiDataBlock == NULL) || (*AcpiDataSize == 0)) {
    return EFI_NOT_FOUND;
  }

  return Status;
}

/**
  Retrieve all available Image info by Fmp protocol, and attach them
  to the tail of Mother board health record.

  @param[out]      MotherBoardData      Point to the buffer of EFI_LAST_UPDATE_DATA
                                        in mother board health record
  @param[out]      MotherBoardSize      totoal length of all EFI_LAST_UPDATE_DATA data

  @retval          EFI_SUCCESS          Fmp info was collected successfully
  @retval          EFI_OUT_OF_RESOURCES There is not enough memory resource.

**/
EFI_STATUS
AttachAllFmpInfoToEnd (
  OUT UINT8    **MotherBoardData,
  OUT UINTN    *MotherBoardSize
  )
{
  EFI_STATUS                                    Status;
  EFI_FIRMWARE_MANAGEMENT_PROTOCOL              *Fmp;
  EFI_HANDLE                                    *HandleBuffer;
  UINTN                                         NumberOfHandles;
  UINTN                                         Index;
  EFI_FIRMWARE_IMAGE_DESCRIPTOR                 *FmpImageInfoBuf;
  UINTN                                         ImageInfoSize;
  UINT32                                        FmpImageInfoDescriptorVer;
  UINT8                                         FmpImageInfoCount;
  UINTN                                         DescriptorSize;
  UINT32                                        PackageVersion;
  CHAR16                                        *PackageVersionName;
  UINTN                                         RecordCount;
  UINT8                                         *ImageInfoHead;
  UINT64                                        *LastUpdateTimeValue;

  RecordCount         = 0;
  ImageInfoHead       = NULL;
  FmpImageInfoBuf     = NULL;
  LastUpdateTimeValue = NULL;

  Status = gBS->LocateHandleBuffer (
                  ByProtocol,
                  &gEfiFirmwareManagementProtocolGuid,
                  NULL,
                  &NumberOfHandles,
                  &HandleBuffer
                  );
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "FMP protocol is EFI_NOT_FOUND\n"));
    return Status;
  }

  *MotherBoardData = AllocateZeroPool (sizeof (EFI_LAST_UPDATE_DATA) * NumberOfHandles);
  if (*MotherBoardData == NULL) {
    Status = EFI_OUT_OF_RESOURCES;
    goto EXIT;
  }
  ImageInfoHead = *MotherBoardData;

  for (Index = 0; Index < NumberOfHandles; Index++) {
    Status = gBS->HandleProtocol (
                    HandleBuffer[Index],
                    &gEfiFirmwareManagementProtocolGuid,
                    (VOID **) &Fmp
                    );
    if (EFI_ERROR (Status)) {
      continue;
    }

    ImageInfoSize = 0;
    Status = Fmp->GetImageInfo (
                    Fmp,
                    &ImageInfoSize,
                    NULL,
                    NULL,
                    NULL,
                    NULL,
                    NULL,
                    NULL
                    );
    if (Status != EFI_BUFFER_TOO_SMALL) {
      continue;
    }

    FmpImageInfoBuf = AllocateZeroPool (ImageInfoSize);
    if (FmpImageInfoBuf == NULL) {
      Status = EFI_OUT_OF_RESOURCES;
      goto EXIT;
    }

    PackageVersionName = NULL;
    Status = Fmp->GetImageInfo (
                    Fmp,
                    &ImageInfoSize,               // ImageInfoSize
                    FmpImageInfoBuf,              // ImageInfo
                    &FmpImageInfoDescriptorVer,   // DescriptorVersion
                    &FmpImageInfoCount,           // DescriptorCount
                    &DescriptorSize,              // DescriptorSize
                    &PackageVersion,              // PackageVersion
                    &PackageVersionName           // PackageVersionName
                    );

    //
    // If FMP GetInformation interface failed, skip this resource
    //
    if (EFI_ERROR (Status)) {
      DEBUG ((EFI_D_ERROR, "FMP (%d) ImageInfo - %r\n", Index, Status));
      FreePool (FmpImageInfoBuf);
      continue;
    }

    //
    // combine all LastUdpateTime and EsrtID here
    //
    Status = GetVariable2 (VARNAME_LASTUPDATETIME, &FmpImageInfoBuf->ImageTypeId, (VOID **) &LastUpdateTimeValue, NULL);
    if (!EFI_ERROR (Status) && (LastUpdateTimeValue != NULL)) {
      CopyMem (ImageInfoHead, LastUpdateTimeValue, sizeof (EFI_TIME));
    } else {
      ZeroMem (ImageInfoHead, sizeof (EFI_TIME));
      Status = EFI_SUCCESS;
    }
    ImageInfoHead = ImageInfoHead + sizeof (EFI_TIME);

    CopyMem (ImageInfoHead, &FmpImageInfoBuf->ImageTypeId, sizeof (EFI_GUID));
    ImageInfoHead = ImageInfoHead + sizeof (EFI_GUID);

    RecordCount++;
    if (PackageVersionName != NULL) {
      FreePool (PackageVersionName);
    }

    if (LastUpdateTimeValue != NULL) {
      FreePool (LastUpdateTimeValue);
    }

    FreePool (FmpImageInfoBuf);
  }

  *MotherBoardSize = sizeof (EFI_LAST_UPDATE_DATA) * RecordCount;

EXIT:
  if (HandleBuffer != NULL) {
    FreePool (HandleBuffer);
  }

  return Status;
}

/**

  This function scan ACPI table entry point.

  @return ACPI table entry pointer

**/
VOID *
SearchAcpiTablePointer (
  VOID
  )
{
  EFI_ACPI_3_0_ROOT_SYSTEM_DESCRIPTION_POINTER  *Rsdp;
  EFI_ACPI_DESCRIPTION_HEADER                   *Entry;
  EFI_STATUS                                    Status;

  Entry = NULL;

  Status = gBS->LocateProtocol (&gEfiAcpiTableProtocolGuid, NULL, (VOID **) &mAcpiTableProtocol);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_INFO, "locate gEfiAcpiTableProtocolGuid failed, status[%x].\n", Status));
    return NULL;
  }

  //
  // Find ACPI table RSD_PTR from the system table.
  //
  Status = EfiGetSystemConfigurationTable (&gEfiAcpiTableGuid, (VOID **) &Rsdp);
  if (EFI_ERROR (Status)) {
    Status = EfiGetSystemConfigurationTable (&gEfiAcpi10TableGuid, (VOID **) &Rsdp);
  }

  if (EFI_ERROR (Status) || (Rsdp == NULL)) {
    DEBUG ((EFI_D_INFO, "Can't find RSD_PTR from system table! \n"));
    return NULL;
  } else if (Rsdp->Revision >= EFI_ACPI_2_0_ROOT_SYSTEM_DESCRIPTION_POINTER_REVISION && Rsdp->XsdtAddress != 0) {
    Entry = (EFI_ACPI_DESCRIPTION_HEADER *) (UINTN) Rsdp->XsdtAddress;
  } else if (Rsdp->RsdtAddress != 0) {
    Entry = (EFI_ACPI_DESCRIPTION_HEADER *) (UINTN) Rsdp->RsdtAddress;
  }

  if (Entry == NULL) {
    DEBUG ((EFI_D_INFO, "Both XsdtAddress and RsdtAddress are NULL! \n"));
    return NULL;
  }

  return Entry;
}

/**

  This function scan ACPI table entry point by its signature.

  @param Xsdt      XSDT table entry point.
  @param Signature ACPI table signature.

  @return ACPI table entry point.

**/
VOID *
ScanTableInXSDT (
  IN EFI_ACPI_DESCRIPTION_HEADER    *Xsdt,
  IN UINT32                         Signature
  )
{
  UINTN                          Index;
  UINT32                         EntryCount;
  UINT64                         EntryPtr;
  UINTN                          BasePtr;
  EFI_ACPI_DESCRIPTION_HEADER    *Table;

  if (Xsdt == NULL) {
    return NULL;
  }

  EntryCount = (Xsdt->Length - sizeof (EFI_ACPI_DESCRIPTION_HEADER)) / sizeof (UINT64);

  BasePtr = (UINTN)(Xsdt + 1);
  for (Index = 0; Index < EntryCount; Index ++) {
    CopyMem (&EntryPtr, (VOID *) (BasePtr + Index * sizeof (UINT64)), sizeof (UINT64));
    Table = (EFI_ACPI_DESCRIPTION_HEADER *) ((UINTN) (EntryPtr));
    if (Table->Signature == Signature) {
      return Table;
    }
  }

  return NULL;
}

/**

  This function scan PTDT table which was created in READY_TO_BOOT, and update it when EXIT_BOOT_SERVICES
  Even is triggered.

  @param[in] AcpiPtdtTablePointer               A pointer to the EFI_ACPI_DESCRIPTION_HEADER instance.
  @param[in] AcpiBasicBootPerformancePointer    A pointer to the BOOT_PERFORMANCE_TABLE instance.
  @param[in] TelemetryVariable                  A pointer to the PLATFORM_TELEMETRY_VARIABLE instance.
**/
VOID
SearchAndUpdatePtdtTable (
  IN EFI_ACPI_DESCRIPTION_HEADER        *AcpiPtdtTablePointer,
  IN BOOT_PERFORMANCE_TABLE             *AcpiBasicBootPerformancePointer,
  IN MOTHER_BOARD_HEALTH_VARIABLE       *TelemetryVariable
   )
{
  UINT8                                            *PtdtPointer;
  EFI_ACPI_PLATFORM_TELEMETRY_RECORD_HEADER        *TelemetryRecordHeader;
  UINT8                                            *HealthRecord;
  UINTN                                            TotalRecordLength;
  UINTN                                            TelemetryDataLength;
  EFI_ACPI_TELEMETRY_HEALTH_DATA_RECORD_STRUCTURE  *MBRecordHead;
  EFI_ACPI_MOTHERBOARD_HEALTH_DATA                 *MBRecordData;

  TotalRecordLength    = 0;
  HealthRecord         = NULL;
  MBRecordHead         = NULL;
  MBRecordData         = NULL;
  if (AcpiPtdtTablePointer->Length > sizeof (EFI_ACPI_DESCRIPTION_HEADER)) {
    TelemetryDataLength  = AcpiPtdtTablePointer->Length - sizeof (EFI_ACPI_DESCRIPTION_HEADER);
  } else {
    DEBUG ((EFI_D_ERROR, "PTDT table is not existed or corrupted \n"));
    return;
  }
  //
  // PTDT entry.
  //
  PtdtPointer = (UINT8 *) AcpiPtdtTablePointer + sizeof (EFI_ACPI_DESCRIPTION_HEADER);
  for (TotalRecordLength = 0; TotalRecordLength < TelemetryDataLength - sizeof (EFI_ACPI_PLATFORM_TELEMETRY_RECORD_HEADER); ) {
    TelemetryRecordHeader = (EFI_ACPI_PLATFORM_TELEMETRY_RECORD_HEADER *) PtdtPointer;
    if (TelemetryRecordHeader->RecordType == FirmwareHealthDataRecord
      && (TelemetryRecordHeader->RecordLength > sizeof (EFI_ACPI_PLATFORM_TELEMETRY_RECORD_HEADER))) {
      //
      // found driver health records
      //
      HealthRecord = (UINT8 *) TelemetryRecordHeader;
      MBRecordHead = (EFI_ACPI_TELEMETRY_HEALTH_DATA_RECORD_STRUCTURE *) HealthRecord;
      if (CompareGuid (&MBRecordHead->DeviceSignature, &gEfiAdapterInfoMotherBoardHealthGuid)) {
        MBRecordData = (EFI_ACPI_MOTHERBOARD_HEALTH_DATA *)(HealthRecord + MBRecordHead->DeviceSpecificDataOffset);
        MBRecordData->MeanBootTime             = TelemetryVariable->MeanBootTime;
        MBRecordData->CurrentBootTime          = AcpiBasicBootPerformancePointer->BasicBoot.OsLoaderStartImageStart;
        MBRecordData->NumberOfBootsSinceUpdate = TelemetryVariable->NumberOfBootsSinceUpdate;
        //
        // Current Boot time over 50%(default) means NotHealth
        //
        if (PcdGet8 (PcdBootTimeOverPercentage) != 0) {
          if ((DivU64x32 (MAX_UINT64, (UINT32) PcdGet8 (PcdBootTimeOverPercentage)) < TelemetryVariable->MeanBootTime)) {
            DEBUG((EFI_D_ERROR, "MeanBootTime Overflow, Return Unhealthy.\n"));
            ((EFI_ACPI_TELEMETRY_HEALTH_DATA_RECORD_STRUCTURE *) TelemetryRecordHeader)->AmHealthy = TelemetryUnhealthy;
          } else if (AcpiBasicBootPerformancePointer->BasicBoot.OsLoaderStartImageStart >
                    (TelemetryVariable->MeanBootTime + DivU64x32 (MultU64x32 (TelemetryVariable->MeanBootTime, (UINT32) PcdGet8 (PcdBootTimeOverPercentage)), 100))) {
            ((EFI_ACPI_TELEMETRY_HEALTH_DATA_RECORD_STRUCTURE *) TelemetryRecordHeader)->AmHealthy = TelemetryUnhealthy;
          }
        } else {
          if (AcpiBasicBootPerformancePointer->BasicBoot.OsLoaderStartImageStart > TelemetryVariable->MeanBootTime) {
            ((EFI_ACPI_TELEMETRY_HEALTH_DATA_RECORD_STRUCTURE *) TelemetryRecordHeader)->AmHealthy = TelemetryUnhealthy;
          }
        }

        AcpiPlatformChecksum (
          (UINT8 *) AcpiPtdtTablePointer,
          AcpiPtdtTablePointer->Length
          );

        break;
      }
    }

    if (TelemetryRecordHeader->RecordLength > sizeof (EFI_ACPI_PLATFORM_TELEMETRY_RECORD_HEADER)) {
      PtdtPointer += TelemetryRecordHeader->RecordLength;
      //
      // check record border.
      //
      TotalRecordLength += TelemetryRecordHeader->RecordLength;
    } else {
      break;
    }
  }
}

/**
  Update the final record to Mother board variable.

  @attention This function may receive untrusted input.
  Data and AcpiBasicBootPerformancePointer is external input, so this function will validate its data structure within this buffer before use.

  @param[in]  Data                             The contents for the variable.
  @param[in]  AcpiBasicBootPerformancePointer  This structure contains BasicBoot performance record.

  @retval EFI_SUCCESS            The firmware has successfully stored the variable and its data as
                                 defined by the Attributes.
  @retval EFI_INVALID_PARAMETER  The input was NULL or calculating the result overflow of MeanBootTime.
**/
EFI_STATUS
SetMotherBoardVariable (
  IN  VOID                         *Data,
  IN  BOOT_PERFORMANCE_TABLE       *AcpiBasicBootPerformancePointer
  )
{
  EFI_STATUS                       Status;
  MOTHER_BOARD_HEALTH_VARIABLE     *TelemetryVariable;

  if ((Data == NULL) || (AcpiBasicBootPerformancePointer == NULL)) {
    return EFI_INVALID_PARAMETER;
  }

  TelemetryVariable   = (MOTHER_BOARD_HEALTH_VARIABLE *) Data;
  if (TelemetryVariable->NumberOfBootsSinceUpdate != 0) {
    //
    // Multiplication overflow check.
    //
    if (DivU64x32 (MAX_UINT64,(UINT32) TelemetryVariable->NumberOfBootsSinceUpdate) > TelemetryVariable->MeanBootTime ) {
      //
      // Addition overflow check.
      //
      if ((MAX_UINT64 - AcpiBasicBootPerformancePointer->BasicBoot.OsLoaderStartImageStart) <
         (TelemetryVariable->MeanBootTime * TelemetryVariable->NumberOfBootsSinceUpdate)) {
        DEBUG((EFI_D_ERROR, "Addition MeanBootTime Overflow.\n"));
        return EFI_INVALID_PARAMETER;
      }
    } else {
      DEBUG((EFI_D_ERROR, "Multiplication MeanBootTime Overflow.\n"));
      return EFI_INVALID_PARAMETER;
    }
  }
  //
  // Search driver health from Acpi table and update them.
  //
  TelemetryVariable->MeanBootTime = DivU64x32 (TelemetryVariable->MeanBootTime * TelemetryVariable->NumberOfBootsSinceUpdate
                                              + AcpiBasicBootPerformancePointer->BasicBoot.OsLoaderStartImageStart,
                                              (UINT32)(TelemetryVariable->NumberOfBootsSinceUpdate + 1));
  TelemetryVariable->NumberOfBootsSinceUpdate += 1;

  Status = gRT->SetVariable (
                  MOTHERBOARD_HEALTH_DATA_NAME,
                  &gMotherBoardHealthVariableGuid,
                  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                  sizeof (MOTHER_BOARD_HEALTH_VARIABLE),
                  TelemetryVariable
                  );

  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Failed to set the MOTHERBOARD_HEALTH_DATA_NAME record into a variable.  Status = %r\n", Status));
    return Status;
  }
  return EFI_SUCCESS;

}
/**
  Report status code listener of PTDT. This is used to collect performance data
  for OsLoaderStartImageStart in PTDT.

  @param[in]  CodeType            Indicates the type of status code being reported.
  @param[in]  Value               Describes the current status of a hardware or software entity.
                                  This included information about the class and subclass that is used to
                                  classify the entity as well as an operation.
  @param[in]  Instance            The enumeration of a hardware or software entity within
                                  the system. Valid instance numbers start with 1.
  @param[in]  CallerId            This optional parameter may be used to identify the caller.
                                  This parameter allows the status code driver to apply different rules to
                                  different callers.
  @param[in]  Data                This optional parameter may be used to pass additional data.

  @retval EFI_SUCCESS             Status code is what we expected.
  @retval EFI_UNSUPPORTED         Status code not supported.

**/
EFI_STATUS
EFIAPI
PtdtStatusCodeListenerDxe (
  IN EFI_STATUS_CODE_TYPE     CodeType,
  IN EFI_STATUS_CODE_VALUE    Value,
  IN UINT32                   Instance,
  IN EFI_GUID                 *CallerId,
  IN EFI_STATUS_CODE_DATA     *Data
  )
{
  EFI_ACPI_DESCRIPTION_HEADER     *AcpiEntry;
  EFI_ACPI_DESCRIPTION_HEADER     *AcpiPtdtTablePointer;
  FIRMWARE_PERFORMANCE_TABLE      *AcpiFpdtTablePointer;
  BOOT_PERFORMANCE_TABLE          *AcpiBasicBootPerformancePointer;
  EFI_STATUS                      Status;
  MOTHER_BOARD_HEALTH_VARIABLE    TelemetryVariable;
  UINTN                           TelemetryBufferSize;

  AcpiEntry                       = NULL;
  AcpiPtdtTablePointer            = NULL;
  AcpiFpdtTablePointer            = NULL;
  AcpiBasicBootPerformancePointer = NULL;
  TelemetryBufferSize             = 0;

  //
  // Check whether status code is what we are interested in.
  //
  if ((CodeType & EFI_STATUS_CODE_TYPE_MASK) != EFI_PROGRESS_CODE) {
    return EFI_UNSUPPORTED;
  }

  ZeroMem (&TelemetryVariable, sizeof (MOTHER_BOARD_HEALTH_VARIABLE));
  Status = EFI_SUCCESS;
  if (Value == PcdGet32 (PcdProgressCodeOsLoaderLoad)) {
    //
    // Progress code for OS Loader LoadImage.
    //
    if (AcpiPtdtTablePointer == NULL) {
      return Status;
    }

  } else if (Value == (EFI_SOFTWARE_EFI_BOOT_SERVICE | EFI_SW_BS_PC_EXIT_BOOT_SERVICES)) {
    AcpiEntry = SearchAcpiTablePointer ();
    AcpiPtdtTablePointer = ScanTableInXSDT (AcpiEntry, EFI_ACPI_PLATFORM_TELEMETRY_DATA_TABLE_SIGNATURE);
    if (AcpiPtdtTablePointer == NULL) {
      goto Done;
    }
    //
    // Update OS Loader StartImage Start for UEFI boot.
    //
    AcpiFpdtTablePointer = ScanTableInXSDT (AcpiEntry, EFI_ACPI_6_1_FIRMWARE_PERFORMANCE_DATA_TABLE_SIGNATURE);
    if (AcpiFpdtTablePointer == NULL) {
      goto Done;
    }
    AcpiBasicBootPerformancePointer = (BOOT_PERFORMANCE_TABLE *) (UINTN)AcpiFpdtTablePointer->BootPointerRecord.BootPerformanceTablePointer;

    TelemetryBufferSize = sizeof (MOTHER_BOARD_HEALTH_VARIABLE);
    Status = gRT->GetVariable (
                    MOTHERBOARD_HEALTH_DATA_NAME,
                    &gMotherBoardHealthVariableGuid,
                    NULL,
                    &TelemetryBufferSize,
                    &TelemetryVariable
                    );
    if (Status != EFI_SUCCESS) {
      DEBUG ((EFI_D_ERROR, "Failed to get the MotherBoardHealth variable Status = %r\n", Status));
      goto Done;
    }
    //
    // Update the final record to Mother board variable.
    //
    Status = SetMotherBoardVariable (&TelemetryVariable, AcpiBasicBootPerformancePointer);
    if (Status != EFI_SUCCESS) {
      DEBUG ((EFI_D_ERROR, "Failed to set the MotherBoardHealth record into a variable.  Status = %r\n", Status));
      goto Done;
    }
    //
    // Update the final record to PTDT table
    //
    SearchAndUpdatePtdtTable (AcpiPtdtTablePointer, AcpiBasicBootPerformancePointer, &TelemetryVariable);
Done:
    //
    // Set HwErrRec variable.
    //
    Status = SetDriverHealthHwErrRecVariable (AcpiPtdtTablePointer);
    if (EFI_ERROR (Status)) {
      DEBUG ((EFI_D_ERROR, "Failed to set the Health record into a HwErrRec#### variable.  Status = %r\n", Status));
    }

    //
    // Unregister boot time report status code listener.
    //
    mRscHandlerProtocol->Unregister (PtdtStatusCodeListenerDxe);

  } else {
    //
    // Ignore else progress code.
    //
    Status = EFI_UNSUPPORTED;
  }

  return Status;

}

/**
  Convert Telemetry Aip data to Telemetry ACPI data.

  @param[in]  AipRecord       A pointer to the FVI record buffer,does not contain header information.
                              May be NULL in order to determine the size buffer needed.
  @param[out] AcpiAipRecord   A pointer to the FVI record buffer.
  @param[in out] LengthOfFVI  A pointer to the Length of FVI record.
  @param[in]     RecordCount  The number of FVI records.

  @retval EFI_SUCCESS               The function completed successfully.
  @retval EFI_INVALID_PARAMETER     LengthOfFVI is NULL.
  @retval EFI_OUT_OF_RESOURCES      There is not enough pool memory to store the results.

**/
EFI_STATUS
ConvertFVIDataFromAipToAcpi (
  IN        UINT8  *AipRecord,
  OUT       UINT8  **AcpiAipRecord,
  IN OUT    UINTN  *LengthOfFVI,
  IN        UINT16  RecordCount
  )
{
  EFI_ACPI_TELEMETRY_VERSION_DATA_RECORD_STRUCTURE  TelemetryVersionHead;
  UINTN                                             Index;
  UINTN                                             StrLength;
  UINTN                                             AipRecordSize;
  UINT8                                             *AcpiAipBuffHead;
  UINT8                                             AipFVIHeaderSize;

  AipFVIHeaderSize = OFFSET_OF (EFI_ACPI_TELEMETRY_VERSION_DATA_RECORD_STRUCTURE, VersionValue);
  AipRecordSize = 0;
  StrLength     = 0;

  if ((LengthOfFVI == NULL) || (AcpiAipRecord == NULL)) {
    DEBUG ((EFI_D_ERROR, "ConvertFVIDataFromAipToAcpi : Invalid Parameter.\n"));
    return EFI_INVALID_PARAMETER;
  }
  *AcpiAipRecord = NULL;
  *LengthOfFVI  += AipFVIHeaderSize * RecordCount;
  if (AipRecord == NULL) {
    DEBUG ((EFI_D_INFO, "Get length of FVI successfully and then return.\n"));
    return EFI_SUCCESS;
  }
  *AcpiAipRecord  = AllocateZeroPool (*LengthOfFVI);
  AcpiAipBuffHead = *AcpiAipRecord;
  if (*AcpiAipRecord == NULL) {
    DEBUG ((EFI_D_ERROR, "EFI_OUT_OF_RESOURCES : AcpiAipBuffHead allocate failed.\n"));
    return EFI_OUT_OF_RESOURCES;
  }

  ZeroMem (&TelemetryVersionHead, sizeof (EFI_ACPI_TELEMETRY_VERSION_DATA_RECORD_STRUCTURE));

  for (Index = 0; Index < RecordCount; Index++) {
    StrLength = StrSize (((EFI_AIP_TELEMETRY_VERSION_RECORD *) AipRecord)->ComponentStr);
    TelemetryVersionHead.Header.RecordType   = FirmwareVersionDataRecord;
    TelemetryVersionHead.Header.RecordLength = (UINT16) (OFFSET_OF (EFI_ACPI_TELEMETRY_VERSION_DATA_RECORD_STRUCTURE,
                                               ComponentStr) + StrLength);
    TelemetryVersionHead.Header.Revision     = TELEMETRY_ACPI_STRUCTURE_REVISION;

    AipRecordSize = TelemetryVersionHead.Header.RecordLength -
                    (UINT16) (OFFSET_OF (EFI_ACPI_TELEMETRY_VERSION_DATA_RECORD_STRUCTURE, VersionValue));

    CopyMem (AcpiAipBuffHead,
             &TelemetryVersionHead,
             AipFVIHeaderSize);
    CopyMem (AcpiAipBuffHead + OFFSET_OF (EFI_ACPI_TELEMETRY_VERSION_DATA_RECORD_STRUCTURE, VersionValue),
             AipRecord,
             AipRecordSize);

    AcpiAipBuffHead += TelemetryVersionHead.Header.RecordLength;
    //
    // point to next record, the header of (data+str).
    //
    AipRecord += AipRecordSize;
  }
  return EFI_SUCCESS;
}

/**
  Get Aip data from Hobs, these records won't be updated in DXE phase.

  @param[in, out] InformationBlock        A pointer to the InformationBlock structure which contains details.
                                          May be NULL in order to determine the size buffer needed.
  @param[out]     InformationBlockSize    The size of the InformationBlock in bytes.
**/
VOID
GetAipHobRecords (
  IN OUT UINT8   **InformationBlock,
  OUT    UINT32  *InformationBlockSize
  )
{
  EFI_PEI_HOB_POINTERS                 Hob;
  UINT8                                *RecordPtr;
  UINT8                                *AcpiAipRecord;
  UINTN                                RecordSize;
  UINT8                                HobHeadLength;
  UINT8                                *HobBuffTemp;
  TELEMETRY_FIRMWARE_VERSION_INFO_HOB  *FviHob;
  EFI_STATUS                           Status;

  FviHob        = NULL;
  HobBuffTemp   = NULL;
  AcpiAipRecord = NULL;
  HobHeadLength = OFFSET_OF (TELEMETRY_FIRMWARE_VERSION_INFO_HOB, Records);

  if (InformationBlockSize == NULL) {
    DEBUG ((EFI_D_ERROR, "GetAipHobRecords : Invalid Parameter.\n"));
    return;
  }
  *InformationBlockSize = 0;
  if (InformationBlock != NULL){
    HobBuffTemp = *InformationBlock;
  }

  //
  // Get FVI HOB
  //
  for (Hob.Raw = GetHobList (); !END_OF_HOB_LIST (Hob); Hob.Raw = GET_NEXT_HOB (Hob)) {
    if ((GET_HOB_TYPE (Hob) == EFI_HOB_TYPE_GUID_EXTENSION) && (CompareGuid (&Hob.Guid->Name, &gEfiTelemetryVersionHobGuid))) {
      FviHob = (TELEMETRY_FIRMWARE_VERSION_INFO_HOB *) GET_GUID_HOB_DATA (Hob.Raw);

      RecordPtr = (UINT8 *) FviHob->Records;
      if (FviHob->Header.Header.HobLength > HobHeadLength) {
        RecordSize = FviHob->Header.Header.HobLength - HobHeadLength;
        //
        // Convert Telemetry Aip data to Telemetry ACPI data or get Length of FVI.
        //
        if (InformationBlock != NULL) {
          Status = ConvertFVIDataFromAipToAcpi (RecordPtr, &AcpiAipRecord, &RecordSize, 1);
          if (Status == EFI_OUT_OF_RESOURCES) {
            DEBUG ((EFI_D_ERROR, "Failed to process ConvertFVIDataFromAipToAcpi due to lack of resources!\n"));
            *InformationBlockSize = 0;
            return;
          }
        } else {
          Status = ConvertFVIDataFromAipToAcpi (NULL, &AcpiAipRecord, &RecordSize, 1);
        }
      } else {
        continue;
      }
      if (InformationBlock != NULL) {
        CopyMem (HobBuffTemp, AcpiAipRecord, RecordSize);
        HobBuffTemp += RecordSize;
        FreePool (AcpiAipRecord);
      }

      *InformationBlockSize += (UINT32) RecordSize;
    }
  }
}

/**
  Get FVI Aip data from Protocols.

  @param[in, out]     TempAipBuffHeader    A pointer to the buffer which follows up with hob record.
                                           May be NULL in order to determine the size buffer needed.
  @param[in, out]     TotalLength          The size of telemetry Aip data in bytes.

  @retval EFI_SUCCESS               The function completed successfully.
  @retval EFI_INVALID_PARAMETER     HandleBuffer is NULL.
  @retval EFI_INVALID_PARAMETER     Aip is NULL.
  @retval EFI_UNSUPPORTED           The InformationType is not known.
  @retval EFI_DEVICE_ERROR          The device reported an error.
  @retval EFI_OUT_OF_RESOURCES      There is not enough pool memory to store the results.

**/
EFI_STATUS
CollectAipInfoFromProtocol (
  IN OUT UINT8   **TempAipBuffHeader,
  IN OUT UINT32  *TotalLength
  )
{
  EFI_STATUS                        Status;
  EFI_ADAPTER_INFORMATION_PROTOCOL  *Aip;
  UINTN                             HandleCount;
  EFI_HANDLE                        *HandleBuffer;
  EFI_GUID                          *InfoTypesBuffer;
  UINTN                             InfoTypeBufferCount;
  UINTN                             TypeIndex;
  BOOLEAN                           Supported;
  VOID                              *DataBlock;
  UINTN                             BufferSize;
  UINT8                             *StringHeader;
  UINTN                             Index;
  UINT8                             *AcpiAipRecord;

  StringHeader  = NULL;
  DataBlock     = NULL;
  AcpiAipRecord = NULL;
  BufferSize    = 0;

  if (TotalLength == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  *TotalLength = 0;

  Status = gBS->LocateHandleBuffer (
                  ByProtocol,
                  &gEfiAdapterInformationProtocolGuid,
                  NULL,
                  &HandleCount,
                  &HandleBuffer
                  );
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "gEfiAdapterInformationProtocolGuid locate failed, status = [%x] \n", Status));
    //
    // gEfiAdapterInformationProtocolGuid protocol not installed yet.
    //
    return Status;
  }

  for (Index = 0; Index < HandleCount ; Index++) {
    Status = gBS->HandleProtocol (HandleBuffer[Index], &gEfiAdapterInformationProtocolGuid, (VOID **) &Aip);
    if (EFI_ERROR (Status)) {
      DEBUG ((EFI_D_ERROR, "HandleProtocol gEfiAdapterInformationProtocolGuid failed. \n"));
    } else {
      InfoTypesBuffer     = NULL;
      InfoTypeBufferCount = 0;
      //
      // Check AIP
      //
      Status = Aip->GetSupportedTypes (Aip, &InfoTypesBuffer, &InfoTypeBufferCount);
      if (EFI_ERROR (Status) || InfoTypesBuffer == NULL) {
        continue;
      }

      //
      // Check whether the AIP instance has FVI information block.
      //
      Supported = FALSE;
      for (TypeIndex = 0; TypeIndex < InfoTypeBufferCount; TypeIndex++) {
        if (CompareGuid (&InfoTypesBuffer[TypeIndex], &gEfiAdapterInfoTelemetryVersionRecordGuid)) {
          Supported = TRUE;
          break;
        }
      }

      FreePool (InfoTypesBuffer);
      if (!Supported) {
        continue;
      }

      Status = Aip->GetInformation (Aip, &gEfiAdapterInfoTelemetryVersionRecordGuid, &DataBlock, &BufferSize);
      if (EFI_ERROR (Status) || DataBlock == NULL || BufferSize == 0) {
        continue;
      } else {
        //
        // skip Length & RecordCount in EFI_AIP_TELEMETRY_VERSION_DATA, find the valid
        // string header in one record array
        //
        StringHeader = (UINT8 *) (((EFI_AIP_TELEMETRY_VERSION_DATA *) DataBlock)->Records);
      }
      //
      // kick Length & RecordCount out.
      //
      if (BufferSize > OFFSET_OF (EFI_AIP_TELEMETRY_VERSION_DATA, Records)) {
        BufferSize = BufferSize - OFFSET_OF (EFI_AIP_TELEMETRY_VERSION_DATA, Records);
        if (TempAipBuffHeader != NULL) {
          //
          // Convert Telemetry Aip data to Telemetry ACPI data.
          //
          Status = ConvertFVIDataFromAipToAcpi (StringHeader, &AcpiAipRecord, &BufferSize,
                                               ((EFI_AIP_TELEMETRY_VERSION_DATA *) DataBlock)->RecordCount);
          if (Status == EFI_OUT_OF_RESOURCES) {
            DEBUG ((EFI_D_ERROR, "Failed to process ConvertFVIDataFromAipToAcpi due to lack of resources!\n"));
            FreePool (DataBlock);
            return EFI_OUT_OF_RESOURCES;
          }
        } else {
          Status = ConvertFVIDataFromAipToAcpi (NULL, &AcpiAipRecord, &BufferSize,
                                               ((EFI_AIP_TELEMETRY_VERSION_DATA *) DataBlock)->RecordCount);
        }
        if ((MAX_UINT32 - *TotalLength) < BufferSize) {
          DEBUG ((EFI_D_ERROR, "TotalLength is Greater than 4G,abandon this FVI record.\n"));
          FreePool (DataBlock);
          if (AcpiAipRecord != NULL) {
            FreePool (AcpiAipRecord);
          }
          continue;
        }
        if (TempAipBuffHeader != NULL) {
          CopyMem (*TempAipBuffHeader, AcpiAipRecord, BufferSize);
          *TempAipBuffHeader += BufferSize;
          FreePool (AcpiAipRecord);
        }
        *TotalLength += (UINT32) BufferSize;
      }
      FreePool (DataBlock);
    }
  }
  return EFI_SUCCESS;
}

/**
  Get Aip data from Health drivers listed in mDriverHealthSupportList.

  @param[out]     AcpiAipBuffHead        A pointer to the buffer which follows up with FVI record.
                                         May be NULL in order to determine the size buffer needed.
  @param[out]     LengthOfDriverHealth   The size of telemetry Aip driver health
                                         data in bytes.

**/
VOID
CollectAipInfoFromHealthDriver (
  IN OUT UINT8   **AcpiAipBuffHead,
  OUT    UINT32  *LengthOfDriverHealth
  )
{
  EFI_STATUS  Status;
  UINTN       Index;
  UINT8       *DriverHealthData;
  UINTN       DriverHealthSize;
  UINT8       *MotherBoardTemp;
  UINTN       MotherBoardTempSize;
  UINT8       *MotherBoardFinal;
  UINTN       MotherBoardFinalSize;

  DriverHealthData        = NULL;
  DriverHealthSize        = 0;
  MotherBoardTemp         = NULL;
  MotherBoardTempSize     = 0;
  MotherBoardFinal        = NULL;
  MotherBoardFinalSize    = 0;

  if (LengthOfDriverHealth == NULL) {
    DEBUG ((EFI_D_ERROR, "CollectAipInfoFromHealthDriver : Invalid Parameter.\n"));
    return;
  }
  *LengthOfDriverHealth   = 0;

  for (Index = 0; mDriverHealthSupportList[Index] != NULL; Index++ ) {
    Status = DriverHealthAipDataCollection (mDriverHealthSupportList[Index], &DriverHealthData, &DriverHealthSize);
    //
    // Integrate all driver health records
    //
    if (!EFI_ERROR (Status) && (DriverHealthSize > sizeof (EFI_ACPI_TELEMETRY_HEALTH_DATA_RECORD_STRUCTURE))) {

      if (CompareGuid (mDriverHealthSupportList[Index], &gEfiAdapterInfoMotherBoardHealthGuid)) {
        DEBUG ((EFI_D_INFO, "One Mother Board record is matched!  \n"));
        Status = AttachAllFmpInfoToEnd (&MotherBoardTemp, &MotherBoardTempSize);
        if (EFI_ERROR (Status)) {
          DEBUG ((EFI_D_INFO, "Get Mother Board Health special Info failed .....! \n", Status));
        } else {
          //
          // combine MotherBoardTemp(with 1 instance by default) and More (from Fmp protocol).
          //
          MotherBoardFinalSize = DriverHealthSize + MotherBoardTempSize - sizeof (EFI_LAST_UPDATE_DATA);
          ((EFI_ACPI_PLATFORM_TELEMETRY_RECORD_HEADER *) DriverHealthData)->RecordLength = (UINT16) MotherBoardFinalSize;
          if ((DriverHealthSize > sizeof (EFI_LAST_UPDATE_DATA)) && (MotherBoardTempSize > 0)) {

            MotherBoardFinal = AllocateZeroPool (MotherBoardFinalSize);
            if (MotherBoardFinal == NULL) {
              DEBUG ((EFI_D_ERROR, "MotherBoardFinal allocate failed, LastUpdateTime can't be updated! \n"));
              continue;
            }

            //
            // Override the default LastUpdateTime and EsrtID
            //
            CopyMem (MotherBoardFinal, DriverHealthData, DriverHealthSize);

            CopyMem (MotherBoardFinal + DriverHealthSize - sizeof (EFI_LAST_UPDATE_DATA), MotherBoardTemp, MotherBoardTempSize);
            if (AcpiAipBuffHead != NULL) {
              //
              // To attach integrated mother board info to the end of record.
              //
              CopyMem (*AcpiAipBuffHead, MotherBoardFinal, MotherBoardFinalSize);
            }
            DriverHealthSize = MotherBoardFinalSize;
          } else {
            DEBUG ((EFI_D_INFO, "Mother Board Health record is corrupted or its length is 0, drop it!! \n"));
          }

        }

        if (MotherBoardTemp != NULL) {
          FreePool (MotherBoardTemp);
        }

        if (MotherBoardFinal != NULL) {
          FreePool (MotherBoardFinal);
        }

      } else {
        if ((MAX_UINT32 - *LengthOfDriverHealth) < DriverHealthSize) {
          DEBUG ((EFI_D_ERROR, "LengthOfDriverHealth is Greater than 4G,abandon this driverHealth record.\n"));
          if (DriverHealthData != NULL) {
            FreePool (DriverHealthData);
          }
          continue;
        }
        if (AcpiAipBuffHead != NULL) {
          //
          // To handle other driver health record
          //
          CopyMem (*AcpiAipBuffHead, DriverHealthData, DriverHealthSize);
        }
      }
      if (AcpiAipBuffHead != NULL) {
        *AcpiAipBuffHead = *AcpiAipBuffHead + DriverHealthSize;
      }
      *LengthOfDriverHealth = *LengthOfDriverHealth + (UINT32) DriverHealthSize;
      DEBUG ((EFI_D_INFO, "Driver Health -- [%g] has been converted successfully \n", *mDriverHealthSupportList[Index]));
    }
    if (DriverHealthData != NULL) {
      FreePool (DriverHealthData);
    }
  }

}

/**
  Initialize the header of the Platform Telemetry ACPI Table.

  @param[out]  Header     The header of the ACPI Table.
  @param[in]   OemId      The OEM ID.
  @param[in]   OemTableId The OEM table ID for the Ptdt.
**/
VOID
InitPtdtAcpiTableHeader (
  OUT EFI_ACPI_DESCRIPTION_HEADER   *Header,
  IN  UINT8                         *OemId,
  IN  UINT64                        *OemTableId
  )
{
  ZeroMem (Header, sizeof (EFI_ACPI_DESCRIPTION_HEADER));

  Header->Signature = EFI_ACPI_PLATFORM_TELEMETRY_DATA_TABLE_SIGNATURE;
  //
  // tatal length (FVI, Driver Health).
  //
  Header->Length    = 0;

  Header->Revision  = 0;
  Header->Checksum  = 0;
  CopyMem (Header->OemId, OemId, sizeof (Header->OemId));
  CopyMem (&Header->OemTableId, OemTableId, sizeof (UINT64));
  Header->OemRevision     = EFI_ACPI_OEM_REVISION;
  Header->CreatorId       = EFI_ACPI_CREATOR_ID;
  Header->CreatorRevision = EFI_ACPI_CREATOR_REVISION;
}

/**
  Initialize the Platform Telemetry ACPI Table.
  Convert AIP data block to telementry ACPI style, and publish it.

  @param[in]   InfoBlock     Point to AIP data block.
  @param[in]   InfoBlockSize The size of AIP data.

  @retval EFI_SUCCESS           Success
  @retval EFI_OUT_OF_RESOURCES  Status code not supported.
  @retval EFI_INVALID_PARAMETER Either AcpiTableBuffer is NULL,
                                TableKey is NULL, or
                                AcpiTableBufferSize and the size
                                field embedded in the ACPI table
                                pointed to by AcpiTableBuffer
                                are not in sync.
  @retval EFI_ACCESS_DENIED     The table signature matches a table already
                                present in the system and platform policy
                                does not allow duplicate tables of this type.

**/
EFI_STATUS
InstallAcpiTelemetryTable (
  VOID                *InfoBlock,
  UINTN               InfoBlockSize
  )
{
  EFI_ACPI_DESCRIPTION_HEADER  *AcpiEntry;
  UINT8                        *Table;
  EFI_ACPI_DESCRIPTION_HEADER  AcpiHead;
  EFI_STATUS                   Status;

  if (mPtdtInstalled) {
    Status = mAcpiTableProtocol->UninstallAcpiTable (
                                   mAcpiTableProtocol,
                                   mTableKey
                                   );
    if (EFI_ERROR (Status)) {
      return Status;
    }
    mPtdtInstalled = FALSE;
  }

  AcpiEntry = SearchAcpiTablePointer ();
  ZeroMem (&AcpiHead, sizeof (EFI_ACPI_DESCRIPTION_HEADER));
  //
  // Initialize the header of the Platform Telemetry ACPI Table.
  //
  InitPtdtAcpiTableHeader (&AcpiHead, AcpiEntry->OemId, &AcpiEntry->OemTableId);

  //
  // Allocate resource to hold the ACPI table.
  //
  Table = AllocateZeroPool (InfoBlockSize + sizeof (EFI_ACPI_DESCRIPTION_HEADER));
  if (Table == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }

  AcpiHead.Length = sizeof (EFI_ACPI_DESCRIPTION_HEADER) + (UINT32)InfoBlockSize;
  CopyMem (Table, &AcpiHead, sizeof (EFI_ACPI_DESCRIPTION_HEADER));
  //
  // Connect a telemetry data to ACPI table header.
  //
  CopyMem (Table + sizeof (EFI_ACPI_DESCRIPTION_HEADER), InfoBlock, InfoBlockSize);

  AcpiPlatformChecksum (
    (UINT8 *) Table,
    ((EFI_ACPI_DESCRIPTION_HEADER *)Table)->Length
    );
  //
  // Install or update the Ptdt table.
  //
  Status = mAcpiTableProtocol->InstallAcpiTable (
                                 mAcpiTableProtocol,
                                 Table,
                                 AcpiHead.Length,
                                 &mTableKey
                                 );
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_INFO, "Install PTDT AcpiTable failed, Status = [%x]. \n", Status));
  } else {
    DEBUG ((EFI_D_INFO, "Install PTDT AcpiTable successfull. \n"));
    mPtdtInstalled = TRUE;
  }

  if (Table != NULL) {
    FreePool (Table);
  }

  return Status;
}

/**
  Get length of telemetry from hob and aip.

  @param  LengthOfFVI              Pointer to the length of FVI.
  @param  LengthOfDriverHealth     Pointer to total length of telemetry Driver Health data.

  @retval EFI_SUCCESS             Get total length successful.
  @retval EFI_OUT_OF_RESOURCES    There is not enough pool memory to store the results.
  @retval EFI_INVALID_PARAMETER   LengthOfFVI and LengthOfDriverHealth is NULL.

**/
EFI_STATUS
EFIAPI
GetLengthOfTelemetryData (
  IN OUT UINT32  *LengthOfFVI,
  IN OUT UINT32  *LengthOfDriverHealth
  )
{
  EFI_STATUS  Status;
  UINT32      HobLength;

  HobLength = 0;
  Status    = EFI_SUCCESS;

  if ((LengthOfFVI == NULL) && (LengthOfDriverHealth == NULL)) {
    DEBUG ((EFI_D_ERROR, "GetLengthOfTelemetryData : Invalid Parameter.\n"));
    return EFI_INVALID_PARAMETER;
  }

  if (LengthOfFVI != NULL) {
    *LengthOfFVI = 0;
    //
    // Get FVI length from Aip Hob.
    //
    GetAipHobRecords (NULL, &HobLength);
    //
    // Get FVI length from Aip Protocol.
    //
    Status = CollectAipInfoFromProtocol (NULL, LengthOfFVI);
    if (Status == EFI_OUT_OF_RESOURCES) {
      DEBUG ((EFI_D_ERROR, "Failed to process CollectAipInfoFromProtocol due to lack of resources!\n"));
      return Status;
    }

    if ((MAX_UINT32 - *LengthOfFVI) < HobLength) {
      DEBUG ((EFI_D_ERROR, "LengthOfFVI is Greater than 4G,set the value of LengthOfFVI to zero.\n"));
      *LengthOfFVI = 0;
    } else {
      *LengthOfFVI += HobLength;
    }
  }

  if (LengthOfDriverHealth != NULL) {
    *LengthOfDriverHealth = 0;
    //
    // Get Driver health length form aip protocol.
    //
    CollectAipInfoFromHealthDriver (NULL, LengthOfDriverHealth);

    if (LengthOfFVI != NULL) {
      if ((MAX_UINT32 - *LengthOfFVI) < *LengthOfDriverHealth) {
        DEBUG ((EFI_D_ERROR, "TotalLength is Greater than 4G,set the value of LengthOfDriverHealth to zero.\n"));
        LengthOfDriverHealth = 0;
      }
    }
  }

  return EFI_SUCCESS;
}

/**
  Collect AIP data including FVI and driver health, then convert them to Acpi format.

  @param  Event   Pointer to this event
  @param  Context Event handler private data.

**/
VOID
EFIAPI
BuildPtdtAcpiTable (
  IN  EFI_EVENT                 Event,
  IN  VOID                      *Context
  )
{
  EFI_STATUS                   Status;
  UINT32                       LengthOfFVI;
  UINT32                       LengthOfDriverHealth;
  UINT32                       TotalLength;
  UINT8                        *TempAipBuffHeader;
  UINT8                        *AcpiAipBuff;
  UINT8                        *AcpiAipBuffHead;
  UINT32                       HobLength;
  EFI_ACPI_DESCRIPTION_HEADER  *AcpiEntry;
  EFI_ACPI_DESCRIPTION_HEADER  *AcpiPtdtTablePointer;

  LengthOfFVI           = 0;
  LengthOfDriverHealth  = 0;
  TotalLength           = 0;
  HobLength             = 0;
  TempAipBuffHeader     = NULL;
  AcpiAipBuff           = NULL;
  AcpiAipBuffHead       = NULL;
  AcpiEntry             = NULL;
  AcpiPtdtTablePointer  = NULL;

  if (Event != NULL) {
    gBS->CloseEvent (Event);
  }

  //
  // Get LengthOfFVI and LengthOfDriverHealth.
  //
  Status = GetLengthOfTelemetryData (&LengthOfFVI, &LengthOfDriverHealth);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Failed to Get length of telemetry data. Status = %r\n", Status));
    return;
  }
  DEBUG ((EFI_D_INFO, "Searching FVI is done: LengthOfFVI ==[%d], LengthOfDriverHealth == [%d] \n", LengthOfFVI, LengthOfDriverHealth));

  TotalLength = LengthOfFVI + LengthOfDriverHealth;
  AcpiAipBuff = AllocateZeroPool (TotalLength);
  AcpiAipBuffHead = AcpiAipBuff;
  if (AcpiAipBuff == NULL) {
    DEBUG ((EFI_D_ERROR, "EFI_OUT_OF_RESOURCES : AcpiAipBuff allocate failed.\n"));
    return;
  }

  if (LengthOfFVI != 0) {
    //
    // Get Aip data from Hobs.
    //
    GetAipHobRecords (&AcpiAipBuffHead, &HobLength);
    TempAipBuffHeader = AcpiAipBuffHead + HobLength;
    //
    // Get Aip data from Protocol.
    //
    Status = CollectAipInfoFromProtocol (&TempAipBuffHeader, &LengthOfFVI);
    if (Status == EFI_OUT_OF_RESOURCES) {
      DEBUG ((EFI_D_ERROR, "Failed to process CollectAipInfoFromProtocol due to lack of resources!\n"));
      if (AcpiAipBuff != NULL) {
        FreePool (AcpiAipBuff);
      }
      return;
    }
  }

  //
  // Ready to add driver health record if they can be found
  //
  if (LengthOfDriverHealth != 0) {
    CollectAipInfoFromHealthDriver (&TempAipBuffHeader, &LengthOfDriverHealth);
  }
  if (TempAipBuffHeader == NULL || LengthOfDriverHealth == 0) {
    DEBUG ((EFI_D_ERROR, "No Driver health record was found. \n"));
  }

  //
  // Initialize the Platform Telemetry ACPI Table.
  //
  Status = InstallAcpiTelemetryTable (AcpiAipBuff, TotalLength);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Install Telemetry ACPI table failed, Status = [%x] \n", Status));
  }

  //
  // Clear all Telemetry HwErrRec variable.
  //
  Status = ClearAllTelemetryHwErrRec ();
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Failed to ClearAll HwErrRec#### variable.  Status = %r\n", Status));
  }

  AcpiEntry = SearchAcpiTablePointer();
  if (AcpiEntry == NULL) {
    DEBUG((EFI_D_ERROR, "EFI_NOT_FUND : AcpiEntry is NULL.\n"));
    return;
  }

  //
  // Set HwErrRec variable.
  //
  AcpiPtdtTablePointer = ScanTableInXSDT (AcpiEntry, EFI_ACPI_PLATFORM_TELEMETRY_DATA_TABLE_SIGNATURE);
  if (AcpiPtdtTablePointer == NULL) {
    DEBUG ((EFI_D_ERROR, "EFI_NOT_FUND : AcpiPtdtTablePointer is NULL.\n"));
  }
  Status = SetDriverHealthHwErrRecVariable (AcpiPtdtTablePointer);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Failed to set the Health record into a HwErrRec#### variable.  Status = %r\n", Status));
  }

  if (AcpiAipBuff != NULL) {
    FreePool (AcpiAipBuff);
  }
}

/**
  Fixup internal data pointers so that the services can be called in virtual mode.

  @param[in] Event                The event registered.
  @param[in] Context              Event context. Not used in this event handler.

**/
VOID
EFIAPI
TelemetryDriverHealthVirtualAddressChangeEvent (
  IN EFI_EVENT        Event,
  IN VOID             *Context
  )
{
  gRT->ConvertPointer (0, (VOID *) &mMotherBoardHealthRecBuffer);
}

/**
  This is driver entry point to register the notification event.

  @param[in] ImageHandle  A handle for the image that is initializing this driver
  @param[in] SystemTable  A pointer to the EFI system table

  @retval    EFI_SUCCESS  The initialization finished successfully.
**/
EFI_STATUS
EFIAPI
DxeTelemetryAcpiLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  EFI_EVENT   Event;
  EFI_STATUS  Status;

  //
  // Create Address Change event
  //
  Status = gBS->CreateEventEx (
                  EVT_NOTIFY_SIGNAL,
                  TPL_NOTIFY,
                  TelemetryDriverHealthVirtualAddressChangeEvent,
                  NULL,
                  &gEfiEventVirtualAddressChangeGuid,
                  &Event
                  );
  ASSERT_EFI_ERROR (Status);
  //
  // Get Report Status Code Handler Protocol.
  //
  Status = gBS->LocateProtocol (&gEfiRscHandlerProtocolGuid, NULL, (VOID **) &mRscHandlerProtocol);
  ASSERT_EFI_ERROR (Status);

  //
  // Register report status code listener for OS Loader load and start.
  //
  Status = mRscHandlerProtocol->Register (PtdtStatusCodeListenerDxe, TPL_HIGH_LEVEL);
  ASSERT_EFI_ERROR (Status);

  Status = EfiCreateEventReadyToBootEx (
             TPL_CALLBACK,
             BuildPtdtAcpiTable,
             NULL,
             &Event
             );
  if (EFI_ERROR (Status)) {
      return Status;
    }

  return EFI_SUCCESS;
}
