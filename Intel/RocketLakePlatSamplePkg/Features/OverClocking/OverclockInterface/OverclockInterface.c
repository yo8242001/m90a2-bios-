/** @file
  Implements Overclocking Interface for OS Application ie Iron city

@copyright
  INTEL CONFIDENTIAL
  Copyright 2011 - 2020 Intel Corporation.

  The source code contained or described herein and all documents related to the
  source code ("Material") are owned by Intel Corporation or its suppliers or
  licensors. Title to the Material remains with Intel Corporation or its suppliers
  and licensors. The Material may contain trade secrets and proprietary and
  confidential information of Intel Corporation and its suppliers and licensors,
  and is protected by worldwide copyright and trade secret laws and treaty
  provisions. No part of the Material may be used, copied, reproduced, modified,
  published, uploaded, posted, transmitted, distributed, or disclosed in any way
  without Intel's prior express written permission.

  No license under any patent, copyright, trade secret or other intellectual
  property right is granted to or conferred upon you by disclosure or delivery
  of the Materials, either expressly, by implication, inducement, estoppel or
  otherwise. Any license under such intellectual property rights must be
  express and approved by Intel in writing.

  Unless otherwise agreed by Intel in writing, you may not remove or alter
  this notice or any other notice embedded in Materials by Intel or
  Intel's suppliers or licensors in any way.

  This file contains a 'Sample Driver' and is licensed as such under the terms
  of your license agreement with Intel or your vendor. This file may be modified
  by the user, subject to the additional terms of the license agreement.

@par Specification Reference:
**/

#include <OverclockInterface.h>
#include "OverClockSmiHandler.h"
#include <IccSetupData.h>
#include <Library/CpuPlatformLib.h>
// AMI_OVERRIDE_START >>> Modify For AMI Setup design
#include <SetupVariable.h>
// AMI_OVERRIDE_END <<< Modify For AMI Setup design

#define OVERCLOCKING_BINS                   (0x7 << 17)
#define MAX_RATIO_LIMIT_8C_OFFSET           56
#define MAX_RATIO_LIMIT_7C_OFFSET           48
#define MAX_RATIO_LIMIT_6C_OFFSET           40
#define MAX_RATIO_LIMIT_5C_OFFSET           32
#define MAX_RATIO_LIMIT_4C_OFFSET           24
#define MAX_RATIO_LIMIT_3C_OFFSET           16
#define MAX_RATIO_LIMIT_2C_OFFSET           8
#define MAX_RATIO_LIMIT_1C_OFFSET           0
#define MAX_RATIO_LIMIT_1C_MASK             0x00000000000000ff
#define MAX_RATIO_LIMIT_2C_MASK             0x000000000000ff00
#define MAX_RATIO_LIMIT_3C_MASK             0x0000000000ff0000
#define MAX_RATIO_LIMIT_4C_MASK             0x00000000ff000000
#define MAX_RATIO_LIMIT_5C_MASK             0x000000ff00000000
#define MAX_RATIO_LIMIT_6C_MASK             0x0000ff0000000000
#define MAX_RATIO_LIMIT_7C_MASK             0x00ff000000000000
#define MAX_RATIO_LIMIT_8C_MASK             0xff00000000000000
#define HZ_TO_10KHZ                         10000
#define XTU_SMI_MEMORY_SIZE                 (3 * 1024) //3 3kb buffer

#include <Protocol/AcpiTable.h>
#include <Protocol/Wdt.h>
#include <Protocol/IccOverClocking.h>
#include <Library/IoLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Protocol/MemInfo.h>
#include <Protocol/PlatformNvsArea.h>
#include <CpuAccess.h>
#include <CoreBiosMsg.h>
#include <Library/DxeMeLib.h>
#include <Register/CommonMsr.h>
#include <Register/RklMsr.h>

GLOBAL_REMOVE_IF_UNREFERENCED EFI_ACPI_TABLE_PROTOCOL   *AcpiTable;
GLOBAL_REMOVE_IF_UNREFERENCED WDT_PROTOCOL              *gWdtDxe;
//
// For XTU 3.0
//
GLOBAL_REMOVE_IF_UNREFERENCED PLATFORM_NVS_AREA_PROTOCOL  *mPlatformNvsAreaProtocol;
GLOBAL_REMOVE_IF_UNREFERENCED PLATFORM_NVS_AREA           *mPlatformNvsAreaPtr;
GLOBAL_REMOVE_IF_UNREFERENCED SA_SETUP                  mSaSetup;
GLOBAL_REMOVE_IF_UNREFERENCED CPU_SETUP                 mCpuSetup;
GLOBAL_REMOVE_IF_UNREFERENCED SETUP_DATA                mSetupData;
GLOBAL_REMOVE_IF_UNREFERENCED UINTN                     VariableSize;
GLOBAL_REMOVE_IF_UNREFERENCED SETUP_CPU_FEATURES        mSetupCpuFeatures;
GLOBAL_REMOVE_IF_UNREFERENCED UINTN                     gDataSize;

GLOBAL_REMOVE_IF_UNREFERENCED UINT16                    gMaxTurboPowerLimit       = 0;
GLOBAL_REMOVE_IF_UNREFERENCED UINT16                    gMinTurboPowerLimit       = 0;
GLOBAL_REMOVE_IF_UNREFERENCED UINT16                    gPackageTdpLimit          = 0;
GLOBAL_REMOVE_IF_UNREFERENCED UINT8                     gPowerUnit                = 0;
GLOBAL_REMOVE_IF_UNREFERENCED UINT16                    gCoreCount                = 0;

GLOBAL_REMOVE_IF_UNREFERENCED UINT16                    gBclkMaxValue             = 0;
GLOBAL_REMOVE_IF_UNREFERENCED UINT16                    gBclkMinValue             = 0;

GLOBAL_REMOVE_IF_UNREFERENCED UINT8                     gIsRatioLimitProgrammable = 0;
GLOBAL_REMOVE_IF_UNREFERENCED BOOLEAN                   mCmls10CoresSku           = FALSE;
GLOBAL_REMOVE_IF_UNREFERENCED UINT8                     mActiveCoreRatioLimit[CPU_MAX_10CORES] = { 0 };

//
// Make sure these 2 tables are in sync with the table defined in OverclockPei.c
//
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8               MemoryVoltageTableMobile[8][3] = {
  //
  // Index      Value       Volts
  //
     {0x00,     0x3,        150},
     {0x01,     0x2,        155},
     {0x02,     0x1,        160},
     {0x03,     0x0,        165},
     {0x00,     0x3,        150},
     {0x01,     0x2,        155},
     {0x02,     0x1,        160},
     {0x03,     0x0,        165}
};
//
// Desktop EV / CRB
//
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16              MemoryVoltageTableDesktop[11][3] = {
  //
  // Index      Value    Volts
  //
    {0x00,      0x00,    0000},
    {0x01,      0x01,    1200},
    {0x02,      0x02,    1250},
    {0x03,      0x03,    1300},
    {0x04,      0x04,    1350},
    {0x05,      0x05,    1400},
    {0x06,      0x06,    1450},
    {0x07,      0x07,    1500},
    {0x08,      0x08,    1550},
    {0x09,      0x09,    1600},
    {0x0A,      0x0A,    1650}
};

/**
  This function fills CONTROLID_DATA

  @param[in] ControlIDData       Pointer to CONTROLID_DATA
  @param[in] ControlId           Control ID
  @param[in] NumberOfValues      Number of Values
  @param[in] Precision           Precision identifier
  @param[in] Flags               Flags
  @param[in] DefaultDataValue    Default data value
  @param[in] MinDataValue        Minimum data value
  @param[in] MaxDataValue        Maximum data value
  @param[in] MinDisplayValue     Minimum display value
  @param[in] MaxDisplayValue     Maximum display value
  @param[in] Count               Value of count

  @retval EFI_SUCCESS            This function completed successfully.
**/
EFI_STATUS
AddControlBuffData (
  IN  CONTROLID_DATA  *ControlIDData,
  IN  UINT32          ControlId,
  IN  UINT16          NumberOfValues,
  IN  UINT8           Precision,
  IN  UINT8           Flags,
  IN  UINT32          DefaultDataValue,
  IN  UINT32          MinDataValue,
  IN  UINT32          MaxDataValue,
  IN  UINT32          MinDisplayValue,
  IN  UINT32          MaxDisplayValue,
  IN  UINT8           *Count
  )
{
  ControlIDData->ControlId          = ControlId;
  ControlIDData->NumberOfValues     = NumberOfValues;
  ControlIDData->Precision          = Precision;
  ControlIDData->Flags              = Flags;
  ControlIDData->DefaultDataValue   = DefaultDataValue;
  ControlIDData->MinDataValue       = MinDataValue;
  ControlIDData->MaxDataValue       = MaxDataValue;
  ControlIDData->MinDisplayValue    = MinDisplayValue;
  ControlIDData->MaxDisplayValue    = MaxDisplayValue;
  (*Count)++;

  return EFI_SUCCESS;
}

/**
  OverClocking Interface callback gets executed on ReadyToBoot Event

  @param[in] Event              Pointer to the event that triggered this Callback Function
  @param[in] Context            VOID Pointer required for Callback function

  @retval EFI_OUT_OF_RESOURCES  The function fails due to Out of Resources.
  @retval EFI_SUCCESS           The function completed successfully.
**/
VOID
EFIAPI
RegisterProtocolOverClockingInterface (
  IN  EFI_EVENT   Event,
  IN  VOID        *Context
  )
{
#if FixedPcdGetBool(PcdAcpiEnable) == 1
  EFI_STATUS                            Status;
  static BOOLEAN                        Configure = TRUE;
  MSR_PACKAGE_POWER_SKU_REGISTER        MsrPackagePowerSku;
  MSR_PACKAGE_POWER_SKU_UNIT_REGISTER   MsrPackagePowerSkuUnit;
  MSR_CORE_THREAD_COUNT_REGISTER        MsrCoreThreadCount;
  ICC_CLOCK_SETTINGS                    BclkSettings;

  Status = gBS->LocateProtocol (&gPlatformNvsAreaProtocolGuid, NULL, (VOID **) &mPlatformNvsAreaProtocol);
  ASSERT_EFI_ERROR (Status);

  DEBUG ((DEBUG_INFO, "RegisterProtocolOverClockingInterface entry\n"));

  mPlatformNvsAreaPtr = mPlatformNvsAreaProtocol->Area;
  VariableSize  = sizeof (SETUP_DATA);
  Status = gRT->GetVariable (
                  L"Setup",
                  &gSetupVariableGuid,
                  NULL,
                  &VariableSize,
                  &mSetupData
                  );
  ASSERT_EFI_ERROR (Status);
  DEBUG ((DEBUG_INFO, "Register mCpuSetup.OverclockingSupport = %X.\n", mCpuSetup.OverclockingSupport));

  //
  // Move the code from driver's entrypoint to the callback function to remove
  //  the inter-dependency of SetupVariable initialization in PlatformSetup driver
  //
  if ((mCpuSetup.OverclockingSupport == 0) || (mCpuSetup.XtuInterfaceEnable == 0)) {
    return;
  }
  if (Configure) {
    //
    // No need to stop WDT, WDT driver should disable it.
    //
    gDataSize = sizeof (SETUP_CPU_FEATURES);

    Status = gRT->GetVariable (
                    L"SetupCpuFeatures",
                    &gSetupVariableGuid,
                    NULL,
                    &gDataSize,
                    &mSetupCpuFeatures
                    );
    ASSERT_EFI_ERROR (Status);

    //
    // Read the Cpu sku supports 10 cores by checking 0x1AE
    //
    mCmls10CoresSku = Is10CoreSku ();

    //
    // Read MSR for Active Core and Thread Count.
    //
    MsrCoreThreadCount.Uint64 = AsmReadMsr64 (MSR_CORE_THREAD_COUNT);
    gCoreCount  = (UINT16) MsrCoreThreadCount.Bits.Corecount;

    //
    // Read Max and Min Turbo Power Limit values
    //
    MsrPackagePowerSku.Uint64       = AsmReadMsr64 (MSR_PACKAGE_POWER_SKU);
    gMaxTurboPowerLimit             = (UINT16) MsrPackagePowerSku.Bits.PkgMaxPwr;
    gMinTurboPowerLimit             = (UINT16) MsrPackagePowerSku.Bits.PkgMinPwr;
    gPackageTdpLimit                = (UINT16) MsrPackagePowerSku.Bits.PkgTdp;

    MsrPackagePowerSkuUnit.Uint64   = AsmReadMsr64 (MSR_PACKAGE_POWER_SKU_UNIT);
    gPowerUnit                      = (UINT8) MsrPackagePowerSkuUnit.Bits.PwrUnit;
    if (gPowerUnit == 0) {
      gPowerUnit = 1;
    } else {
      gPowerUnit = (UINT8) LShiftU64 (2, (gPowerUnit - 1));
    }

    gMaxTurboPowerLimit = gMaxTurboPowerLimit / gPowerUnit;
    gMinTurboPowerLimit = gMinTurboPowerLimit / gPowerUnit;
    gPackageTdpLimit    = gPackageTdpLimit / gPowerUnit;

    if ((mSetupCpuFeatures.CoreRatioLimitAvailable == 1) && (gMaxTurboPowerLimit == 0)) {
      gMaxTurboPowerLimit = (UINT16) (0x7FFF / gPowerUnit);
    }

    gIsRatioLimitProgrammable = mSetupCpuFeatures.CoreRatioLimitAvailable;

    //
    // Read BCLK Max and Min Frequencies
    //
    //
    // Convert ClockRanges (unit of [1Hz]) to Bclk Value (unit of [10kHz] but rounded to 100kHz)
    //
    BclkSettings.ReqClock = 1;
    Status = HeciGetIccClockSettings (&BclkSettings);
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_INFO, "OverClockInterface: Get BClk Settings messge failed. Status = %X\n", Status));
    }
    gBclkMinValue = (UINT16) ( (BclkSettings.MinFreq + (HZ_TO_10KHZ/2)) / HZ_TO_10KHZ);
    gBclkMaxValue = (UINT16) ( (BclkSettings.MaxFreq + (HZ_TO_10KHZ/2)) / HZ_TO_10KHZ);

//    gBclkMinValue = 100;//10 * (UINT16) (Clock2Settings.MinFreq / 100000);
//    gBclkMaxValue = 10000;//10 * (UINT16) (Clock2Settings.MaxFreq / 100000);
    DEBUG ((DEBUG_INFO, "OverClockInterface: BclkSettings.MinFreq = %d\n", BclkSettings.MinFreq));
    DEBUG ((DEBUG_INFO, "OverClockInterface: BclkSettings.MaxFreq = %d\n", BclkSettings.MaxFreq));

    DEBUG ((DEBUG_INFO, "OverClockInterface: gBclkMinValue = %d kHz\n", gBclkMinValue));
    DEBUG ((DEBUG_INFO, "OverClockInterface: gBclkMaxValue = %d kHz\n", gBclkMaxValue));

    Status    = CreateControlIDs ();

    Configure = FALSE;
  }
#endif
}

/**
  Allocate MemoryType below 4G memory address.

  @param[in] Size           Size of memory to allocate.
  @param[in] Buffer         Allocated address for output.

  @retval EFI_SUCCESS       Memory successfully allocated.
  @retval Other             Other errors occur.
**/
EFI_STATUS
AllocateMemoryBelow4G (
  IN   EFI_MEMORY_TYPE MemoryType,
  IN   UINTN           Size,
  OUT  VOID           **Buffer
  )
{
  UINTN                 Pages;
  EFI_PHYSICAL_ADDRESS  Address;
  EFI_STATUS            Status;

  Pages = EFI_SIZE_TO_PAGES (Size);
  Address = 0xffffffff;

  Status  = (gBS->AllocatePages) (
                   AllocateMaxAddress,
                   MemoryType,
                   Pages,
                   &Address
                   );

  *Buffer = (VOID *) (UINTN) Address;

  return Status;
};

// AMI_OVERRIDE_START >>> Publish OverClocking AcpiTable
VOID
InitializeOcASLAcpiTables(
  void
  )
{
  EFI_STATUS                    Status;
  EFI_HANDLE                    *HandleBuffer;
  UINTN                         NumberOfHandles;
  EFI_FV_FILETYPE               FileType;
  UINT32                        FvStatus;
  EFI_FV_FILE_ATTRIBUTES        Attributes;
  UINTN                         Size;
  UINTN                         i;
  EFI_FIRMWARE_VOLUME2_PROTOCOL *FwVol;
  INTN                          Instance;
  EFI_ACPI_COMMON_HEADER        *CurrentTable;
  UINTN                         AcpiTableKey;
  //UINT8                         *CurrPtr;
  //UINT8                         *EndPtr;
  //UINT32                        *Signature;
  EFI_ACPI_DESCRIPTION_HEADER   *OcAcpiTable;
  EFI_ACPI_TABLE_PROTOCOL       *AcpiTable;
  EFI_GUID			            Guid = OCASL_FFS_TABLE_STORAGE_GUID;

  FwVol       = NULL;
  OcAcpiTable = NULL;

  ///
  /// Locate ACPI Table protocol
  ///
  DEBUG ((DEBUG_INFO, "Init OverClock SSDT table\n"));
  Status = gBS->LocateProtocol (&gEfiAcpiTableProtocolGuid, NULL, (VOID **) &AcpiTable);
  if (Status != EFI_SUCCESS) {
    DEBUG ((DEBUG_ERROR, "Fail to locate EfiAcpiTableProtocol.\n"));
    return;
  }

  ///
  /// Locate protocol.
  /// There is little chance we can't find an FV protocol
  ///
  Status = gBS->LocateHandleBuffer (
                  ByProtocol,
                  &gEfiFirmwareVolume2ProtocolGuid,
                  NULL,
                  &NumberOfHandles,
                  &HandleBuffer
                  );
  ASSERT_EFI_ERROR (Status);
  ///
  /// Looking for FV with ACPI storage file
  ///
  for (i = 0; i < NumberOfHandles; i++) {
    ///
    /// Get the protocol on this handle
    /// This should not fail because of LocateHandleBuffer
    ///
    Status = gBS->HandleProtocol (
                    HandleBuffer[i],
                    &gEfiFirmwareVolume2ProtocolGuid,
                    (VOID **) &FwVol
                    );
    ASSERT_EFI_ERROR (Status);

    ///
    /// See if it has the ACPI storage file
    ///
    Size      = 0;
    FvStatus  = 0;
    Status = FwVol->ReadFile (
                    FwVol,
                    &Guid,
                    NULL,
                    &Size,
                    &FileType,
                    &Attributes,
                    &FvStatus
                    );

    ///
    /// If we found it, then we are done
    ///
    if (Status == EFI_SUCCESS) {
        break;
    }
  }
  ///
  /// Free any allocated buffers
  ///
  FreePool (HandleBuffer);

  ///
  /// Sanity check that we found our data file
  ///
  ASSERT (FwVol != NULL);
  if (FwVol == NULL) {
    DEBUG ((DEBUG_INFO, "SA Global NVS table not found\n"));
    return;
  }
  ///
  /// Our exit status is determined by the success of the previous operations
  /// If the protocol was found, Instance already points to it.
  /// Read tables from the storage file.
  ///
  Instance      = 0;
  CurrentTable  = NULL;
  while (Status == EFI_SUCCESS) {
    Status = FwVol->ReadSection (
                    FwVol,
                    &Guid,
                    EFI_SECTION_RAW,
                    Instance,
                    (VOID **) &CurrentTable,
                    &Size,
                    &FvStatus
                    );

    if (!EFI_ERROR (Status)) {
      ///
      /// Check the table ID to modify the table
      ///
      //if (((EFI_ACPI_DESCRIPTION_HEADER *) CurrentTable)->OemTableId == SIGNATURE_64 ('P', 'e', 'r', 'f', 'T', 'u', 'n', 'e')) {
        OcAcpiTable = (EFI_ACPI_DESCRIPTION_HEADER *) CurrentTable;
        ///
        /// Locate the SSDT package
        ///
        //CurrPtr = (UINT8 *) SaAcpiTable;
        //EndPtr  = CurrPtr + SaAcpiTable->Length;
        
        AcpiTableKey = 0;
        Status = AcpiTable->InstallAcpiTable (
                            AcpiTable,
                            OcAcpiTable,
                            OcAcpiTable->Length,
                            &AcpiTableKey
                            );
        ASSERT_EFI_ERROR (Status); 
      //}
      ///
      /// Increment the instance
      ///
      Instance++;
      CurrentTable = NULL;
    }
  }
}
// AMI_OVERRIDE_END <<< Publish OverClocking AcpiTable

/**
  This function is the entry point for this DXE driver. It implements
  necessary interace (ASPT) for the OS Application (Iron City) to work.
  It creates ASPT table and publishes it.

  @param[in] ImageHandle       Image handle of this driver.
  @param[in] SystemTable       Global system service table.

  @retval EFI_DEVICE_ERROR     Initialization fails
  @retval EFI_SUCCESS          Initialization completes successfully.

**/
EFI_STATUS
EFIAPI
OverclockingInterfaceEntryPoint (
  IN EFI_HANDLE       ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable
  )
{
  EFI_STATUS                Status;
  EFI_STATUS                Status2;
  EFI_STATUS                Status3;
  EFI_EVENT                 BootEvent;
  UINT32                    *XtuSmiMemoryAddress;

  DEBUG ((DEBUG_INFO, "Overclockinterface entrypoint.\n"));

  gST = SystemTable;
  ASSERT (gST != NULL);
  if (gST == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  gBS = SystemTable->BootServices;
  gRT = SystemTable->RuntimeServices;
  DEBUG ((DEBUG_INFO, "Overclock gRT = %X.\n", gRT));

  VariableSize = sizeof (SETUP_DATA);
  Status = gRT->GetVariable (
                  L"Setup",
                  &gSetupVariableGuid,
                  NULL,
                  &VariableSize,
                  &mSetupData
                  );

  VariableSize = sizeof (SA_SETUP);
  Status2 = gRT->GetVariable (
                  L"SaSetup",
                  &gSaSetupVariableGuid,
                  NULL,
                  &VariableSize,
                  &mSaSetup
                  );

  VariableSize = sizeof (CPU_SETUP);
  Status3 = gRT->GetVariable (
                  L"CpuSetup",
                  &gCpuSetupVariableGuid,
                  NULL,
                  &VariableSize,
                  &mCpuSetup
                  );

  if (EFI_ERROR (Status) || EFI_ERROR (Status2) || EFI_ERROR (Status3)) {
    //
    // If GetVariable fails, return EFI_SUCCESS assuming OC is Disabled.
    //
    DEBUG ((DEBUG_ERROR, "GetVariable failed, status = %r.\n", Status));
    return EFI_SUCCESS;
  }
  DEBUG ((DEBUG_INFO, "mCpuSetup.OverclockingSupport = %X.\n", mCpuSetup.OverclockingSupport));

  if ((mCpuSetup.OverclockingSupport == 0) || (mCpuSetup.XtuInterfaceEnable == 0)) {
    return EFI_SUCCESS;
  }

  Status = gBS->LocateProtocol (
                  &gWdtProtocolGuid,
                  NULL,
                  (VOID **) &gWdtDxe
                  );
  ASSERT_EFI_ERROR (Status);

  Status = EfiCreateEventReadyToBootEx (
             TPL_CALLBACK,
             RegisterProtocolOverClockingInterface,
             NULL,
             &BootEvent
             );
  ASSERT_EFI_ERROR (Status);

  //
  // Allocate XTU SMI memory in ACPI NVS
  //
  Status = AllocateMemoryBelow4G (EfiACPIMemoryNVS, XTU_SMI_MEMORY_SIZE, (VOID **) &XtuSmiMemoryAddress);
  ASSERT_EFI_ERROR (Status);
  if (EFI_ERROR (Status)) {
    return 0;
  }

  Status = gBS->LocateProtocol (&gPlatformNvsAreaProtocolGuid, NULL, (VOID **) &mPlatformNvsAreaProtocol);
  ASSERT_EFI_ERROR (Status);
  mPlatformNvsAreaPtr = mPlatformNvsAreaProtocol->Area;

  mPlatformNvsAreaPtr->XtuSmiMemoryAddress = (UINT32) (UINTN) XtuSmiMemoryAddress;
  DEBUG ((DEBUG_INFO, "OverClockInterface: mPlatformNvsAreaPtr->XtuSmiMemoryAddress = 0x%X\n", mPlatformNvsAreaPtr->XtuSmiMemoryAddress));

  //
  //  Call Xtu Common Buffer SMI to save buffer address to SMRAM
  //
  DEBUG ((DEBUG_INFO, "Calling XTU SMI for common buffer.\n"));
  IoWrite8 (SW_SMI_IO_ADDRESS, SW_SMI_XTU_COMMON_BUFFER);

// AMI_OVERRIDE_START >>> Publish OverClocking AcpiTable
  InitializeOcASLAcpiTables();
// AMI_OVERRIDE_END <<< Publish OverClocking AcpiTable

  return EFI_SUCCESS;
}

/**
  Convert BIOS Setup data from MSR 0x1AD and 0x1AE then put into Control ID

  @param[in] None

  @retval    None

**/
VOID
ConvertBiosToControlIDs (
  VOID
  )
{
  UINT8                   HandleCore;
  UINT8                   Index;
  UINT8                   Count;
  UINT8                   RatioIndex;

  Count = 0;
 //
  // Active Core Ratio Limit 0 to CPU_MAX_10CORES - 1
  // from TURBO_RATIO_LIMIT_ARRAY_SIZE kind of Ratio Limit Ratio
  //
  for (RatioIndex = 0; RatioIndex < TURBO_RATIO_LIMIT_ARRAY_SIZE; RatioIndex++) {
    if (mCpuSetup.RatioLimitNumCore[RatioIndex] != 0) {
      //
      // Extract the number core to dispatch corresponding Ratio
      //
      if (RatioIndex == 0) {  // Core0
        HandleCore = mCpuSetup.RatioLimitNumCore[RatioIndex];
      } else {
        HandleCore = mCpuSetup.RatioLimitNumCore[RatioIndex] - mCpuSetup.RatioLimitNumCore[RatioIndex-1];
      }
      //
      // According to HandleCore to fill up the Ratio
      //
      for (Index = 0 ; Index < HandleCore ; Count++, Index++) {
        mActiveCoreRatioLimit[Count] = mCpuSetup.RatioLimitRatio[RatioIndex];
      }
    }
  }

}

/**
  Create control ids table in ACPI NVS memory.

  @param[in] None

  @retval EFI_SUCCESS          Creates ControlID successfully.

**/
EFI_STATUS
CreateControlIDs (
  VOID
  )
{
  EFI_STATUS              Status;
  MEM_INFO_PROTOCOL       *MemInfoHobProtocol;
  UINT8                   NoOfVoltages;
  MSR_REGISTER            FlexRatioMsr;
  UINT8                   OverclockingBins;
  UINT8                   OneCoreRatioLimitMax;
  UINT8                   TwoCoreRatioLimitMax;
  UINT8                   ThreeCoreRatioLimitMax;
  UINT8                   FourCoreRatioLimitMax;
  UINT8                   FiveCoreRatioLimitMax;
  UINT8                   SixCoreRatioLimitMax;
  UINT8                   SevenCoreRatioLimitMax;
  UINT8                   EightCoreRatioLimitMax;
  UINT8                   NineCoreRatioLimitMax;
  UINT8                   TenCoreRatioLimitMax;
  SETUP_VOLATILE_DATA     SetupVolatileData;
  UINTN                   DataSize;
  CONTROLID_BUFF          *ControlBuff;
  XMP_BUFF                *XmpBuff;
  UINT8                   Count;
  MEMORY_TIMING           *MemoryTiming = NULL;
  UINT8                   Profile;
  UINT8                   ControlID;
  UINT8                   ActiveCoreRatioLimitBuffer[CPU_MAX_10CORES] = {0};
  UINTN                   Index;

  OneCoreRatioLimitMax      = CORE1_RATIO_MAXIMUM;
  TwoCoreRatioLimitMax      = CORE2_RATIO_MAXIMUM;
  ThreeCoreRatioLimitMax    = CORE3_RATIO_MAXIMUM;
  FourCoreRatioLimitMax     = CORE4_RATIO_MAXIMUM;
  FiveCoreRatioLimitMax     = CORE5_RATIO_MAXIMUM;
  SixCoreRatioLimitMax      = CORE6_RATIO_MAXIMUM;
  SevenCoreRatioLimitMax    = CORE7_RATIO_MAXIMUM;
  EightCoreRatioLimitMax    = CORE8_RATIO_MAXIMUM;
  NineCoreRatioLimitMax     = CORE9_RATIO_MAXIMUM;
  TenCoreRatioLimitMax      = CORE10_RATIO_MAXIMUM;
  Count                     = 0;

  DataSize                  = sizeof (SETUP_VOLATILE_DATA);
  Status = gRT->GetVariable (
                  L"SetupVolatileData",
                  &gSetupVariableGuid,
                  NULL,
                  &DataSize,
                  &SetupVolatileData
                  );
  ASSERT_EFI_ERROR (Status);
  DEBUG ((DEBUG_INFO, "OverClockInterface: CreateControlID\n"));

  //
  // Get the Memory Info HOB Protocol if it exists.
  //
  Status = gBS->LocateProtocol (&gMemInfoProtocolGuid, NULL, (VOID **) &MemInfoHobProtocol);
  ASSERT_EFI_ERROR (Status);

  //
  // Manufacturing Mode supported only on mobile boards
  //
  if ((PcdGet8 (PcdPlatformFlavor) == FlavorMobile) ||
      (PcdGet8 (PcdPlatformFlavor) == FlavorEmbedded)) {
    NoOfVoltages  = sizeof (MemoryVoltageTableMobile) / sizeof (MemoryVoltageTableMobile[0]);
  } else {
    NoOfVoltages  = sizeof (MemoryVoltageTableDesktop) / sizeof (MemoryVoltageTableDesktop[0]);
  }
  //
  // Allocate memory in ACPI NVS
  //
  Status = AllocateMemoryBelow4G (EfiACPIMemoryNVS, sizeof(CONTROLID_BUFF), (VOID **) &ControlBuff);
  ASSERT_EFI_ERROR (Status);
  if (EFI_ERROR (Status)) {
    return 0;
  }
  SetMem (ControlBuff, sizeof (CONTROLID_BUFF), 0xFE);
  mPlatformNvsAreaPtr->XTUBaseAddress = (UINT32) (UINTN) ControlBuff;
  mPlatformNvsAreaPtr->DDRReferenceFreq = mSaSetup.DdrRefClk;
  DEBUG ((DEBUG_INFO, "OverClockInterface: mPlatformNvsAreaPtr->XTUBaseAddress = 0x%X\n", mPlatformNvsAreaPtr->XTUBaseAddress));

  Status = AllocateMemoryBelow4G (EfiACPIMemoryNVS, sizeof(XMP_BUFF), (VOID **) &XmpBuff);
  ASSERT_EFI_ERROR (Status);
  if (EFI_ERROR (Status)) {
    return 0;
  }
  SetMem (XmpBuff, sizeof (XMP_BUFF), 0);
  mPlatformNvsAreaPtr->XMPBaseAddress = (UINT32) (UINTN) XmpBuff;
  DEBUG ((DEBUG_INFO, "OverClockInterface: mPlatformNvsAreaPtr->XMPBaseAddress = 0x%X\n", mPlatformNvsAreaPtr->XMPBaseAddress));

  //
  // Processor Multiplier (Flex Ratio)
  //
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_FLEX_RATIO,
                      (( mCpuSetup.FlexRatioOverrideDefault - mCpuSetup.MaxEfficiencyRatio ) + 1),
                      0x00,
                      0x00,
                      mCpuSetup.FlexRatioOverrideDefault,
                      mCpuSetup.MaxEfficiencyRatio,
                      mCpuSetup.FlexRatioOverrideDefault,
                      mCpuSetup.MaxEfficiencyRatio,
                      mCpuSetup.FlexRatioOverrideDefault,
                      &Count );

  //
  // Host Clock Frequency
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_HOST_CLK_FREQ,
                      (((gBclkMaxValue - gBclkMinValue) / 10) + 1),
                      0x02,
                      0x00,
                      10000,
                      gBclkMinValue,
                      gBclkMaxValue,
                      gBclkMinValue,
                      gBclkMaxValue,
                      &Count );

  //
  // Core Voltage Mode
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_IA_CORE_VOLTAGE_MODE,
                      0x2,
                      PRECISION_NONE,
                      ZERO,
                      mCpuSetup.CoreVoltageModeDefault,
                      0,
                      1,
                      0,
                      1,
                      &Count );

  if(mCpuSetup.CoreVoltageModeDefault == VOLTAGE_MODE_ADAPTIVE) {
    //
    // Core Voltage Override
    //
    AddControlBuffData (&ControlBuff->ControlIDData[Count],
                        BIOS_DEVICE_CPU_VOLTAGE,
                        IVR_VOLTAGE_MAXIMUM + 1,
                        PRECISION_THREE,
                        ZERO,
                        mCpuSetup.CoreExtraTurboVoltageDefault,
                        IVR_VOLTAGE_MINIMUM,
                        IVR_VOLTAGE_MAXIMUM,
                        IVR_VOLTAGE_MINIMUM,
                        IVR_VOLTAGE_MAXIMUM,
                        &Count );

  } else {
    //
    // Core Voltage Override
    //
    AddControlBuffData (&ControlBuff->ControlIDData[Count],
                        BIOS_DEVICE_CPU_VOLTAGE,
                        IVR_VOLTAGE_MAXIMUM + 1,
                        PRECISION_THREE,
                        ZERO,
                        mCpuSetup.CoreVoltageOverrideDefault,
                        IVR_VOLTAGE_MINIMUM,
                        IVR_VOLTAGE_MAXIMUM,
                        IVR_VOLTAGE_MINIMUM,
                        IVR_VOLTAGE_MAXIMUM,
                        &Count );

  }

  //
  // Core Voltage Offset
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_IA_CORE_VOLTAGE_OFFSET,
                      IVR_VOLTAGE_OFFSET_MAX_DATA_VAL + 1,
                      PRECISION_NONE,
                      ZERO,
                      IVR_VOLTAGE_OFFSET_DEFAULT_VAL,
                      IVR_VOLTAGE_OFFSET_MIN_DATA_VAL,
                      IVR_VOLTAGE_OFFSET_MAX_DATA_VAL,
                      IVR_VOLTAGE_OFFSET_MIN_DISP_VAL,
                      IVR_VOLTAGE_OFFSET_MAX_DISP_VAL,
                      &Count );

  if ((PcdGet8 (PcdPlatformFlavor) == FlavorMobile) ||
      (PcdGet8 (PcdPlatformFlavor) == FlavorEmbedded)) {
    //
    // Update "Volts" field for ChiefRiver board for DDR3L
    //

    //
    //  Memory Voltage Continous
    //
    //
    AddControlBuffData (&ControlBuff->ControlIDData[Count],
                        BIOS_DEVICE_MEMORY_VOLTAGE,
                        ((MemoryVoltageTableMobile[NoOfVoltages - 1][2] - MemoryVoltageTableMobile[0][2]) / MEMORY_VOLTAGE_VALUE_STEP_SIZE ) + 1,
                        PRECISION_TWO,
                        ZERO,
                        mSaSetup.MemoryVoltageDefault,
                        MemoryVoltageTableMobile[0][0],
                        MemoryVoltageTableMobile[NoOfVoltages - 1][0],
                        MemoryVoltageTableMobile[0][2],
                        MemoryVoltageTableMobile[NoOfVoltages - 1][2],
                        &Count );


  } else {
    //
    // Memory Voltage Discrete
    //
    AddControlBuffData (&ControlBuff->ControlIDData[Count],
                        BIOS_DEVICE_MEMORY_VOLTAGE,
                        0xFFFF,
                        PRECISION_THREE,
                        ZERO,
                        mSaSetup.MemoryVoltageDefault,
                        0xFFFF,
                        0xFFFF,
                        0xFFFF,
                        0xFFFF,
                        &Count );
  }
  //
  // tCL
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_tCL,
                      (((tCL_MAXIMUM - tCL_MINIMUM) / tCL_STEP_SIZE) + 1),
                      PRECISION_NONE,
                      MIN_SETTING_LOW_PERFORMANCE,
                      mSaSetup.tCLDefault,
                      tCL_MINIMUM,
                      tCL_MAXIMUM,
                      tCL_MINIMUM,
                      tCL_MAXIMUM,
                      &Count );
  //
  // tRCD/tRP
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_tRCD_tRP,
                      (((tRCD_tRP_MAXIMUM - tRCD_tRP_MINIMUM) / tRCD_tRP_STEP_SIZE) + 1),
                      PRECISION_NONE,
                      MIN_SETTING_LOW_PERFORMANCE,
                      mSaSetup.tRCDtRPDefault,
                      tRCD_tRP_MINIMUM,
                      tRCD_tRP_MAXIMUM,
                      tRCD_tRP_MINIMUM,
                      tRCD_tRP_MAXIMUM,
                      &Count );
  //
  // tRAS
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_tRAS,
                      (((tRAS_MAXIMUM - tRAS_MINIMUM) / tRAS_STEP_SIZE) + 1),
                      PRECISION_NONE,
                      MIN_SETTING_LOW_PERFORMANCE,
                      mSaSetup.tRASDefault,
                      tRAS_MINIMUM,
                      tRAS_MAXIMUM,
                      tRAS_MINIMUM,
                      tRAS_MAXIMUM,
                      &Count );
  //
  // tWR
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_tWR,
                      0xFFFF,
                      PRECISION_NONE,
                      2,
                      mSaSetup.tWRDefault,
                      0xFFFF,
                      0xFFFF,
                      0xFFFF,
                      0xFFFF,
                      &Count );
  //
  // tRFC
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_tRFC,
                      (((tRFC_MAXIMUM - tRFC_MINIMUM) / tRFC_STEP_SIZE) + 1),
                      PRECISION_NONE,
                      MIN_SETTING_LOW_PERFORMANCE,
                      mSaSetup.tRFCDefault,
                      tRFC_MINIMUM,
                      tRFC_MAXIMUM,
                      tRFC_MINIMUM,
                      tRFC_MAXIMUM,
                      &Count );
  //
  // tRRD
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_tRRD,
                      (((tRRD_MAXIMUM - tRRD_MINIMUM) / tRRD_STEP_SIZE) + 1),
                      PRECISION_NONE,
                      MIN_SETTING_LOW_PERFORMANCE,
                      mSaSetup.tRRDDefault,
                      tRRD_MINIMUM,
                      tRRD_MAXIMUM,
                      tRRD_MINIMUM,
                      tRRD_MAXIMUM,
                      &Count );
  //
  // tWTR
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_tWTR,
                      (((tWTR_MAXIMUM - tWTR_MINIMUM) / tWTR_STEP_SIZE) + 1),
                      PRECISION_NONE,
                      MIN_SETTING_LOW_PERFORMANCE,
                      mSaSetup.tWTRDefault,
                      tWTR_MINIMUM,
                      tWTR_MAXIMUM,
                      tWTR_MINIMUM,
                      tWTR_MAXIMUM,
                      &Count );
  //
  // CMD Rate
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_SYSTEM_CMD_RATE,
                      ((SYSTEM_CMD_RATE_MAXIMUM - SYSTEM_CMD_RATE_MINIMUM) / SYSTEM_CMD_RATE_STEP_SIZE) + 1,
                      PRECISION_NONE,
                      2,
                      mSaSetup.NModeDefault,
                      SYSTEM_CMD_RATE_MINIMUM,
                      SYSTEM_CMD_RATE_MAXIMUM,
                      SYSTEM_CMD_RATE_MINIMUM,
                      SYSTEM_CMD_RATE_MAXIMUM,
                      &Count );
  //
  // tRTP
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_tRTP,
                      (((tRTP_MAXIMUM - tRTP_MINIMUM) / tRTP_STEP_SIZE) + 1),
                      PRECISION_NONE,
                      MIN_SETTING_LOW_PERFORMANCE,
                      mSaSetup.tRTPDefault,
                      tRTP_MINIMUM,
                      tRTP_MAXIMUM,
                      tRTP_MINIMUM,
                      tRTP_MAXIMUM,
                      &Count );
  //
  // tFAW (Min Four Activate Window Delay Time (tFAWmin)
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_tFAW,
                      (((tFAW_MAXIMUM - tFAW_MINIMUM) / tFAW_STEP_SIZE) + 1),
                      PRECISION_NONE,
                      MIN_SETTING_LOW_PERFORMANCE,
                      mSaSetup.tFAWDefault,
                      tFAW_MINIMUM,
                      tFAW_MAXIMUM,
                      tFAW_MINIMUM,
                      tFAW_MAXIMUM,
                      &Count );

  //
  // Memory Clock Multiplier
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_MEMORY_CLOCK_FREQUENCY,
                      0xFFFF,
                      0x02,
                      MIN_SETTING_LOW_PERFORMANCE,
                      0x01,
                      0xFFFF,
                      0xFFFF,
                      0xFFFF,
                      0xFFFF,
                      &Count );

  //
  // Turbo Power Limit MSR Lock Enable/Disable
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_TURBO_POWER_LIMIT_LOCK,
                      2,
                      PRECISION_NONE,
                      ZERO,
                      0,
                      0,
                      1,
                      0,
                      1,
                      &Count );

  //
  // GT_CPU_Turbo_UnLock
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_OC_ENABLE,
                      0x02,
                      PRECISION_NONE,
                      ZERO,
                      0x0,
                      0,
                      1,
                      0,
                      1,
                      &Count );


  //
  // EIST
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_EIST,
                      0x2,
                      PRECISION_NONE,
                      ZERO,
                      mCpuSetup.EnableGvDefault,
                      0,
                      1,
                      0,
                      1,
                      &Count );

//@todo: Add PrimaryPlaneCurrentLimit support
//@todo: Add SecondaryPlaneCurrentLimit support
  //
  // Internal Graphics Freq Limit
  //
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_IGFX_FREQUENCY,
                      (((IGD_FREQ_RATIO_LIMIT_MAXIMUM - IGD_FREQ_RATIO_LIMIT_MINIMUM) / IGD_FREQ_RATIO_LIMIT_STEP_SIZE) + 1),
                      PRECISION_ONE,
                      ZERO,
                      mSaSetup.GtMaxOcRatioDefault,
                      IGD_FREQ_RATIO_LIMIT_MINIMUM,
                      IGD_FREQ_RATIO_LIMIT_MAXIMUM,
                      IGD_FREQ_RATIO_LIMIT_MINIMUM,
                      IGD_FREQ_RATIO_DISPLAY_MAX,
                      &Count );

  //
  // Turbo Mode
  //
  if (mSetupCpuFeatures.TurboModeAvailable) {
    AddControlBuffData (&ControlBuff->ControlIDData[Count],
                        BIOS_DEVICE_TURBO_MODE,
                        0x02,
                        PRECISION_NONE,
                        ZERO,
                        0x01,
                        0,
                        1,
                        0,
                        1,
                        &Count );

    if (mSetupCpuFeatures.XETdcTdpLimitAvailable) {
      //
      // Extended Window Package TDP Limit
      //
      if (gIsRatioLimitProgrammable) {
        AddControlBuffData (&ControlBuff->ControlIDData[Count],
                            BIOS_DEVICE_EXTENDED_TDP_LIMIT,
                            ((gMaxTurboPowerLimit - gMinTurboPowerLimit) / STEP_SIZE_1) + 1,
                            PRECISION_THREE,
                            MIN_SETTING_LOW_PERFORMANCE,
                            mCpuSetup.PowerLimit1Default * 1000,
                            gMinTurboPowerLimit * 1000,
                            gMaxTurboPowerLimit * 1000,
                            gMinTurboPowerLimit * 1000,
                            gMaxTurboPowerLimit * 1000,
                            &Count );
      } else {
        AddControlBuffData (&ControlBuff->ControlIDData[Count],
                            BIOS_DEVICE_EXTENDED_TDP_LIMIT,
                            ((gPackageTdpLimit - gMinTurboPowerLimit) / STEP_SIZE_1) + 1,
                            PRECISION_THREE,
                            MIN_SETTING_LOW_PERFORMANCE,
                            mCpuSetup.PowerLimit1Default * 1000,
                            gMinTurboPowerLimit * 1000,
                            gPackageTdpLimit * 1000,
                            gMinTurboPowerLimit * 1000,
                            gPackageTdpLimit * 1000,
                            &Count );
      }

      //
      // Short Window Package Power Limit Enable/Disable
      //
      AddControlBuffData (&ControlBuff->ControlIDData[Count],
                          BIOS_DEVICE_SHORT_WINDOW_POWER_ENABLE,
                          2,
                          PRECISION_NONE,
                          ZERO,
                          mCpuSetup.PowerLimit2,
                          0,
                          1,
                          0,
                          1,
                          &Count );

      //
      // Short Window Package TDP Limit
      // gMaxTurboPowerLimit;
      //
      AddControlBuffData (&ControlBuff->ControlIDData[Count],
                          BIOS_DEVICE_SHORT_WINDOW_TDP_LIMIT,
                          ((((0x7FFF/gPowerUnit) - gMinTurboPowerLimit) / STEP_SIZE_1) + 1),
                          PRECISION_THREE,
                          MIN_SETTING_LOW_PERFORMANCE,
                          mCpuSetup.PowerLimit2Default * 1000,
                          gMinTurboPowerLimit * 1000,
                          (0x7fff/gPowerUnit) * 1000,
                          gMinTurboPowerLimit * 1000,
                          (0x7fff/gPowerUnit) * 1000,
                          &Count );


    }

    //
    // According to MSR 0x1AD and 0x1AE to fill 10 cores
    //
    if (mCmls10CoresSku) {
      ConvertBiosToControlIDs ();
    }

    if (mSetupCpuFeatures.CoreRatioLimitAvailable) {
      //
      // If Lock-Limited CPU, set the maximum
      //
      if (((AsmReadMsr64 (RKL_MSR_PLATFORM_INFO)) & BIT28) == BIT28) {

        FlexRatioMsr.Qword    = AsmReadMsr64 (MSR_FLEX_RATIO);
        OverclockingBins      = (UINT8) RShiftU64 ((FlexRatioMsr.Dwords.Low & OVERCLOCKING_BINS), 17);
        if ( (OverclockingBins > 0) && (OverclockingBins < MAX_OVERCLOCKING_BINS)) {
          if (!mCmls10CoresSku) {
            OneCoreRatioLimitMax  = OverclockingBins + mCpuSetup.RatioLimitRatioDefault[0];
            TwoCoreRatioLimitMax  = OverclockingBins + mCpuSetup.RatioLimitRatioDefault[1];
          } else {
            OneCoreRatioLimitMax  = OverclockingBins + mActiveCoreRatioLimit[0];
            TwoCoreRatioLimitMax  = OverclockingBins + mActiveCoreRatioLimit[1];
          }
          if (gCoreCount > 2) {
            if (!mCmls10CoresSku) {
              ThreeCoreRatioLimitMax  = OverclockingBins + mCpuSetup.RatioLimitRatioDefault[2];
              FourCoreRatioLimitMax   = OverclockingBins + mCpuSetup.RatioLimitRatioDefault[3];
              FiveCoreRatioLimitMax   = OverclockingBins + mCpuSetup.RatioLimitRatioDefault[4];
              SixCoreRatioLimitMax    = OverclockingBins + mCpuSetup.RatioLimitRatioDefault[5];
              SevenCoreRatioLimitMax  = OverclockingBins + mCpuSetup.RatioLimitRatioDefault[6];
              EightCoreRatioLimitMax  = OverclockingBins + mCpuSetup.RatioLimitRatioDefault[7];
            } else {
              ThreeCoreRatioLimitMax  = OverclockingBins + mActiveCoreRatioLimit[2];
              FourCoreRatioLimitMax   = OverclockingBins + mActiveCoreRatioLimit[3];
              FiveCoreRatioLimitMax   = OverclockingBins + mActiveCoreRatioLimit[4];
              SixCoreRatioLimitMax    = OverclockingBins + mActiveCoreRatioLimit[5];
              SevenCoreRatioLimitMax  = OverclockingBins + mActiveCoreRatioLimit[6];
              EightCoreRatioLimitMax  = OverclockingBins + mActiveCoreRatioLimit[7];
              NineCoreRatioLimitMax   = OverclockingBins + mActiveCoreRatioLimit[8];
              TenCoreRatioLimitMax    = OverclockingBins + mActiveCoreRatioLimit[9];
            }
          }
        }

        for (Index = 0; Index < CPU_MAX_10CORES; Index++) {
          if (!mCmls10CoresSku) {
            ActiveCoreRatioLimitBuffer[Index] = mCpuSetup.RatioLimitRatioDefault[Index];
          } else {
            ActiveCoreRatioLimitBuffer[Index] = mActiveCoreRatioLimit[Index];
          }
        }

        //
        // 1 Core Ratio Limit
        //
        AddControlBuffData (&ControlBuff->ControlIDData[Count],
                             BIOS_DEVICE_1_CORE_RATIO_LIMIT,
                             ((OneCoreRatioLimitMax - mCpuSetup.CpuRatio) / CORE1_RATIO_STEP_SIZE) + 1,
                             PRECISION_NONE,
                             MIN_SETTING_LOW_PERFORMANCE,
                             ActiveCoreRatioLimitBuffer[0],
                             mCpuSetup.CpuRatio,
                             OneCoreRatioLimitMax,
                             mCpuSetup.CpuRatio,
                             OneCoreRatioLimitMax,
                             &Count );

        //
        // 2 Core Ratio Limit
        //
        AddControlBuffData (&ControlBuff->ControlIDData[Count],
                             BIOS_DEVICE_2_CORE_RATIO_LIMIT,
                             ((TwoCoreRatioLimitMax - mCpuSetup.CpuRatio) / CORE2_RATIO_STEP_SIZE) + 1,
                             PRECISION_NONE,
                             MIN_SETTING_LOW_PERFORMANCE,
                             ActiveCoreRatioLimitBuffer[1],
                             mCpuSetup.CpuRatio,
                             TwoCoreRatioLimitMax,
                             mCpuSetup.CpuRatio,
                             TwoCoreRatioLimitMax,
                             &Count );

        if (gCoreCount > 2) {
          //
          // 3 Core Ratio Limit
          //
          AddControlBuffData (&ControlBuff->ControlIDData[Count],
                               BIOS_DEVICE_3_CORE_RATIO_LIMIT,
                               ((ThreeCoreRatioLimitMax - mCpuSetup.CpuRatio) / CORE3_RATIO_STEP_SIZE) + 1,
                               PRECISION_NONE,
                               MIN_SETTING_LOW_PERFORMANCE,
                               ActiveCoreRatioLimitBuffer[2],
                               mCpuSetup.CpuRatio,
                               ThreeCoreRatioLimitMax,
                               mCpuSetup.CpuRatio,
                               ThreeCoreRatioLimitMax,
                               &Count );

          //
          //  4 Core Ratio Limit
          //
          AddControlBuffData (&ControlBuff->ControlIDData[Count],
                               BIOS_DEVICE_4_CORE_RATIO_LIMIT,
                               ((FourCoreRatioLimitMax - mCpuSetup.CpuRatio) / CORE4_RATIO_STEP_SIZE) + 1,
                               PRECISION_NONE,
                               MIN_SETTING_LOW_PERFORMANCE,
                               ActiveCoreRatioLimitBuffer[3],
                               mCpuSetup.CpuRatio,
                               FourCoreRatioLimitMax,
                               mCpuSetup.CpuRatio,
                               FourCoreRatioLimitMax,
                               &Count );
          if (gCoreCount > 4) {
            //
            // 5 Core Ratio Limit
            //
            AddControlBuffData (&ControlBuff->ControlIDData[Count],
                                 BIOS_DEVICE_5_CORE_RATIO_LIMIT,
                                 ((FiveCoreRatioLimitMax - mCpuSetup.CpuRatio) / CORE5_RATIO_STEP_SIZE) + 1,
                                 PRECISION_NONE,
                                 MIN_SETTING_LOW_PERFORMANCE,
                                 ActiveCoreRatioLimitBuffer[4],
                                 mCpuSetup.CpuRatio,
                                 FiveCoreRatioLimitMax,
                                 mCpuSetup.CpuRatio,
                                 FiveCoreRatioLimitMax,
                                 &Count );

            //
            //  6 Core Ratio Limit
            //
            AddControlBuffData (&ControlBuff->ControlIDData[Count],
                                 BIOS_DEVICE_6_CORE_RATIO_LIMIT,
                                 ((SixCoreRatioLimitMax - mCpuSetup.CpuRatio) / CORE6_RATIO_STEP_SIZE) + 1,
                                 PRECISION_NONE,
                                 MIN_SETTING_LOW_PERFORMANCE,
                                 ActiveCoreRatioLimitBuffer[5],
                                 mCpuSetup.CpuRatio,
                                 SixCoreRatioLimitMax,
                                 mCpuSetup.CpuRatio,
                                 SixCoreRatioLimitMax,
                                 &Count );
            if (gCoreCount > 6) {
              //
              // 7 Core Ratio Limit
              //
              AddControlBuffData (&ControlBuff->ControlIDData[Count],
                                   BIOS_DEVICE_7_CORE_RATIO_LIMIT,
                                   ((SevenCoreRatioLimitMax - mCpuSetup.CpuRatio) / CORE7_RATIO_STEP_SIZE) + 1,
                                   PRECISION_NONE,
                                   MIN_SETTING_LOW_PERFORMANCE,
                                   ActiveCoreRatioLimitBuffer[6],
                                   mCpuSetup.CpuRatio,
                                   SevenCoreRatioLimitMax,
                                   mCpuSetup.CpuRatio,
                                   SevenCoreRatioLimitMax,
                                   &Count );

              //
              //  8 Core Ratio Limit
              //
              AddControlBuffData (&ControlBuff->ControlIDData[Count],
                                   BIOS_DEVICE_8_CORE_RATIO_LIMIT,
                                   ((EightCoreRatioLimitMax - mCpuSetup.CpuRatio) / CORE8_RATIO_STEP_SIZE) + 1,
                                   PRECISION_NONE,
                                   MIN_SETTING_LOW_PERFORMANCE,
                                   ActiveCoreRatioLimitBuffer[7],
                                   mCpuSetup.CpuRatio,
                                   EightCoreRatioLimitMax,
                                   mCpuSetup.CpuRatio,
                                   EightCoreRatioLimitMax,
                                   &Count );
              if (gCoreCount > 8) {
                if (mCmls10CoresSku) {
                  //
                  // 9 Core Ratio Limit
                  //
                  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                                       BIOS_DEVICE_9_CORE_RATIO_LIMIT,
                                       ((NineCoreRatioLimitMax - mCpuSetup.CpuRatio) / CORE9_RATIO_STEP_SIZE) + 1,
                                       PRECISION_NONE,
                                       MIN_SETTING_LOW_PERFORMANCE,
                                       ActiveCoreRatioLimitBuffer[8],
                                       mCpuSetup.CpuRatio,
                                       NineCoreRatioLimitMax,
                                       mCpuSetup.CpuRatio,
                                       NineCoreRatioLimitMax,
                                       &Count );

                  //
                  //  10 Core Ratio Limit
                  //
                  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                                       BIOS_DEVICE_10_CORE_RATIO_LIMIT,
                                       ((TenCoreRatioLimitMax - mCpuSetup.CpuRatio) / CORE10_RATIO_STEP_SIZE) + 1,
                                       PRECISION_NONE,
                                       MIN_SETTING_LOW_PERFORMANCE,
                                       ActiveCoreRatioLimitBuffer[9],
                                       mCpuSetup.CpuRatio,
                                       TenCoreRatioLimitMax,
                                       mCpuSetup.CpuRatio,
                                       TenCoreRatioLimitMax,
                                       &Count );
                }
              }
            }
          }
        }
        //
        // end if (gCoreCount > 2)
        //
      }
    }
  }

  //
  // Intel Speed Optimizer setting
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      INTEL_SPEED_OPTIMIZER,
                      2,
                      PRECISION_NONE,
                      ZERO,
                      mCpuSetup.IntelSpeedOptimizer,
                      0,
                      1,
                      0,
                      1,
                      &Count );

  //
  // XMP profile selection setting
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_XMP_PROFILE,
                      4,
                      PRECISION_NONE,
                      ZERO,
                      0,
                      0,
                      3,
                      0,
                      3,
                      &Count );
  //
  // XMP Profile data Display
  //
  for (Profile = 0; Profile < 2; Profile++) {

    switch (Profile) {
      case 0:
// AMI_OVERRIDE_START >>> Correct XMP profile
#if 0
        MemoryTiming  = &MemInfoHobProtocol->MemInfoData.Timing[1];
#else
        MemoryTiming  = &MemInfoHobProtocol->MemInfoData.Timing[2];
#endif 
// AMI_OVERRIDE_END <<< Correct XMP profile
        break;

      case 1:
// AMI_OVERRIDE_START >>> Correct XMP profile
#if 0
        MemoryTiming  = &MemInfoHobProtocol->MemInfoData.Timing[2];
#else
        MemoryTiming  = &MemInfoHobProtocol->MemInfoData.Timing[3];
#endif 
// AMI_OVERRIDE_END <<< Correct XMP profile
        break;

      default:
        break;
    }

    for (ControlID = 0; ControlID < MEMORY_TIMING_COUNT; ControlID++) {

      XmpBuff->XmpProfile[Profile].Control[ControlID].Reserved     = ZERO;
      XmpBuff->XmpProfile[Profile].Control[ControlID].Precision    = PRECISION_NONE;

      switch (ControlID) {
        case 0:
          XmpBuff->XmpProfile[Profile].Control[ControlID].ControlID    = BIOS_DEVICE_tCL;
          XmpBuff->XmpProfile[Profile].Control[ControlID].DisplayValue = MemoryTiming->tCL;
          break;

        case 1:
          XmpBuff->XmpProfile[Profile].Control[ControlID].ControlID    = BIOS_DEVICE_tRCD_tRP;
          XmpBuff->XmpProfile[Profile].Control[ControlID].DisplayValue = MemoryTiming->tRCDtRP;
          break;

        case 2:
          XmpBuff->XmpProfile[Profile].Control[ControlID].ControlID    = BIOS_DEVICE_tRAS;
          XmpBuff->XmpProfile[Profile].Control[ControlID].DisplayValue = MemoryTiming->tRAS;
          break;

        case 3:
          XmpBuff->XmpProfile[Profile].Control[ControlID].ControlID    = BIOS_DEVICE_tFAW;
          XmpBuff->XmpProfile[Profile].Control[ControlID].DisplayValue = MemoryTiming->tFAW;
          break;

        case 4:
          XmpBuff->XmpProfile[Profile].Control[ControlID].ControlID    = BIOS_DEVICE_tRFC;
          XmpBuff->XmpProfile[Profile].Control[ControlID].DisplayValue = MemoryTiming->tRFC;
          break;

        case 5:
          XmpBuff->XmpProfile[Profile].Control[ControlID].ControlID    = BIOS_DEVICE_tRRD;
          XmpBuff->XmpProfile[Profile].Control[ControlID].DisplayValue = MemoryTiming->tRRD;
          break;

        case 6:
          XmpBuff->XmpProfile[Profile].Control[ControlID].ControlID    = BIOS_DEVICE_tRTP;
          XmpBuff->XmpProfile[Profile].Control[ControlID].DisplayValue = MemoryTiming->tRTP;
          break;

        case 7:
          XmpBuff->XmpProfile[Profile].Control[ControlID].ControlID    = BIOS_DEVICE_tWR;
          XmpBuff->XmpProfile[Profile].Control[ControlID].DisplayValue = MemoryTiming->tWR;
          break;

        case 8:
          XmpBuff->XmpProfile[Profile].Control[ControlID].ControlID    = BIOS_DEVICE_tWTR;
          XmpBuff->XmpProfile[Profile].Control[ControlID].DisplayValue = MemoryTiming->tWTR;
          break;

        default:
          break;
      }
    }
  }

  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_DDR_MULTIPLIER,
                      0xFFFF,
                      PRECISION_TWO,
                      ZERO,
                      mSaSetup.DdrFreqLimit,
                      0xFFFF,
                      0xFFFF,
                      0xFFFF,
                      0xFFFF,
                      &Count );

  //
  // Ring Ratio
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_RING_RATIO,
                      RING_RATIO_MAXIMUM + 1,
                      PRECISION_NONE,
                      ZERO,
                      mCpuSetup.RingMaxOcRatioDefault,
                      RING_RATIO_MINIMUM,
                      RING_RATIO_MAXIMUM,
                      RING_RATIO_MINIMUM,
                      RING_RATIO_MAXIMUM,
                      &Count );

  //
  // iGfx Voltage Override
  //
  if(mSaSetup.GtVoltageModeDefault == VOLTAGE_MODE_ADAPTIVE) {
    AddControlBuffData (&ControlBuff->ControlIDData[Count],
                        BIOS_DEVICE_IGFX_VOLTAGE_OVERRIDE,
                        IVR_VOLTAGE_MAXIMUM + 1,
                        PRECISION_THREE,
                        ZERO,
                        mSaSetup.GtExtraTurboVoltageDefault,
                        IVR_VOLTAGE_MINIMUM,
                        IVR_VOLTAGE_MAXIMUM,
                        IVR_VOLTAGE_MINIMUM,
                        IVR_VOLTAGE_MAXIMUM,
                        &Count );
  } else {
    AddControlBuffData (&ControlBuff->ControlIDData[Count],
                        BIOS_DEVICE_IGFX_VOLTAGE_OVERRIDE,
                        IVR_VOLTAGE_MAXIMUM + 1,
                        PRECISION_THREE,
                        ZERO,
                        mSaSetup.GtVoltageOverrideDefault,
                        IVR_VOLTAGE_MINIMUM,
                        IVR_VOLTAGE_MAXIMUM,
                        IVR_VOLTAGE_MINIMUM,
                        IVR_VOLTAGE_MAXIMUM,
                        &Count );
  }

  //
  // iGfx Voltage Mode
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_IGFX_VOLTAGE_MODE,
                      0x2,
                      PRECISION_NONE,
                      ZERO,
                      mSaSetup.GtVoltageModeDefault,
                      0,
                      1,
                      0,
                      1,
                      &Count );

  //
  // iGfx Voltage Offset
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_IGFX_VOLTAGE_OFFSET,
                      IVR_VOLTAGE_OFFSET_MAX_DATA_VAL + 1,
                      PRECISION_NONE,
                      ZERO,
                      IVR_VOLTAGE_OFFSET_DEFAULT_VAL,
                      IVR_VOLTAGE_OFFSET_MIN_DATA_VAL,
                      IVR_VOLTAGE_OFFSET_MAX_DATA_VAL,
                      IVR_VOLTAGE_OFFSET_MIN_DISP_VAL,
                      IVR_VOLTAGE_OFFSET_MAX_DISP_VAL,
                      &Count );


  //
  // iGfx UNSLICE Voltage Override
  //
  if(mSaSetup.GtusVoltageModeDefault == VOLTAGE_MODE_ADAPTIVE) {
    AddControlBuffData (&ControlBuff->ControlIDData[Count],
                        BIOS_DEVICE_IGFX_UNSLICE_VOLTAGE_OVERRIDE,
                        IVR_VOLTAGE_MAXIMUM + 1,
                        PRECISION_THREE,
                        ZERO,
                        mSaSetup.GtusExtraTurboVoltageDefault,
                        IVR_VOLTAGE_MINIMUM,
                        IVR_VOLTAGE_MAXIMUM,
                        IVR_VOLTAGE_MINIMUM,
                        IVR_VOLTAGE_MAXIMUM,
                        &Count );
  } else {
    AddControlBuffData (&ControlBuff->ControlIDData[Count],
                        BIOS_DEVICE_IGFX_UNSLICE_VOLTAGE_OVERRIDE,
                        IVR_VOLTAGE_MAXIMUM + 1,
                        PRECISION_THREE,
                        ZERO,
                        mSaSetup.GtusVoltageOverrideDefault,
                        IVR_VOLTAGE_MINIMUM,
                        IVR_VOLTAGE_MAXIMUM,
                        IVR_VOLTAGE_MINIMUM,
                        IVR_VOLTAGE_MAXIMUM,
                        &Count );
  }

  //
  // iGfx UNSLICE Voltage Mode
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_IGFX_UNSLICE_VOLTAGE_MODE,
                      0x2,
                      PRECISION_NONE,
                      ZERO,
                      mSaSetup.GtusVoltageModeDefault,
                      0,
                      1,
                      0,
                      1,
                      &Count );

  //
  // iGfx UNSLICE Voltage Offset
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_IGFX_UNSLICE_VOLTAGE_OFFSET,
                      IVR_VOLTAGE_OFFSET_MAX_DATA_VAL + 1,
                      PRECISION_NONE,
                      ZERO,
                      IVR_VOLTAGE_OFFSET_DEFAULT_VAL,
                      IVR_VOLTAGE_OFFSET_MIN_DATA_VAL,
                      IVR_VOLTAGE_OFFSET_MAX_DATA_VAL,
                      IVR_VOLTAGE_OFFSET_MIN_DISP_VAL,
                      IVR_VOLTAGE_OFFSET_MAX_DISP_VAL,
                      &Count );

  //
  // iGfx UNSLICE Freq Limit
  //
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_IGFX_UNSLICE_FREQUENCY,
                      (((IGD_FREQ_RATIO_LIMIT_MAXIMUM - IGD_FREQ_RATIO_LIMIT_MINIMUM) / IGD_FREQ_RATIO_LIMIT_STEP_SIZE) + 1),
                      PRECISION_ONE,
                      ZERO,
                      mSaSetup.GtusMaxOcRatioDefault,
                      IGD_FREQ_RATIO_LIMIT_MINIMUM,
                      IGD_FREQ_RATIO_LIMIT_MAXIMUM,
                      IGD_FREQ_RATIO_LIMIT_MINIMUM,
                      IGD_FREQ_RATIO_DISPLAY_MAX,
                      &Count );

  //
  // SA Voltage Offset
  //
  AddControlBuffData (&ControlBuff->ControlIDData[Count],
                      BIOS_DEVICE_SA_VOLTAGE_OFFSET,
                      IVR_VOLTAGE_OFFSET_MAX_DATA_VAL + 1,
                      PRECISION_NONE,
                      ZERO,
                      IVR_VOLTAGE_OFFSET_DEFAULT_VAL,
                      IVR_VOLTAGE_OFFSET_MIN_DATA_VAL,
                      IVR_VOLTAGE_OFFSET_MAX_DATA_VAL,
                      IVR_VOLTAGE_OFFSET_MIN_DISP_VAL,
                      IVR_VOLTAGE_OFFSET_MAX_DISP_VAL,
                      &Count );

  //
  // VR Settings ( SA = 0, IA = 1, GTUS = 2, GTS = 3, Ring = 4)
  //
  AddControlBuffData(&ControlBuff->ControlIDData[Count],
                    BIOS_DEVICE_SA_CURRENT_LIMIT_MAX,
                    0x2000,
                    PRECISION_TWO,
                    ZERO,
                    mCpuSetup.IccMaxDefault1[0],
                    0,
                    8191,
                    0,
                    8191,
                    &Count );

  AddControlBuffData(&ControlBuff->ControlIDData[Count],
                    BIOS_DEVICE_IA_CURRENT_LIMIT_MAX,
                    0x2000,
                    PRECISION_TWO,
                    ZERO,
                    mCpuSetup.IccMaxDefault1[1],
                    0,
                    8191,
                    0,
                    8191,
                    &Count );

   AddControlBuffData(&ControlBuff->ControlIDData[Count],
                     BIOS_DEVICE_GTUS_CURRENT_LIMIT_MAX,
                     0x2000,
                     PRECISION_TWO,
                     ZERO,
                     mCpuSetup.IccMaxDefault1[2],
                     0,
                     8191,
                     0,
                     8191,
                     &Count );

   AddControlBuffData(&ControlBuff->ControlIDData[Count],
                     BIOS_DEVICE_GTS_CURRENT_LIMIT_MAX,
                     0x2000,
                     PRECISION_TWO,
                     ZERO,
                     mCpuSetup.IccMaxDefault1[3],
                     0,
                     8191,
                     0,
                     8191,
                     &Count );

   AddControlBuffData(&ControlBuff->ControlIDData[Count],
                     BIOS_DEVICE_RING_CURRENT_LIMIT_MAX,
                     0x2000,
                     PRECISION_TWO,
                     ZERO,
                     mCpuSetup.IccMaxDefault1[4],
                     0,
                     8191,
                     0,
                     8191,
                     &Count );

   AddControlBuffData (&ControlBuff->ControlIDData[Count],
                     BIOS_DEVICE_IA_AVX2_CORE_RATIO_OFFSET,
                     32,
                     PRECISION_NONE,
                     ZERO,
                     mCpuSetup.Avx2RatioOffsetDefault,
                     0,
                     31,
                     0,
                     31,
                     &Count );

   AddControlBuffData (&ControlBuff->ControlIDData[Count],
                     BIOS_DEVICE_IA_AVX3_CORE_RATIO_OFFSET,
                     32,
                     PRECISION_NONE,
                     ZERO,
                     mCpuSetup.Avx3RatioOffsetDefault,
                     0,
                     31,
                     0,
                     31,
                     &Count );

  //Update the XTU entries size to asl code for dynamic buffer allocation
  mPlatformNvsAreaPtr->XTUSize = sizeof(CONTROLID_DATA)*(Count);
  DEBUG ((DEBUG_INFO, "mPlatformNvsAreaPtr->XTUSize = %X Count=%d\n", mPlatformNvsAreaPtr->XTUSize, Count));

  return EFI_SUCCESS;
}
