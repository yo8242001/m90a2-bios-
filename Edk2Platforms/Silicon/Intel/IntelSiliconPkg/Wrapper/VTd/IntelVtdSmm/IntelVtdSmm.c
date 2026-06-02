//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file IntelVtdSmm.c    This file contains code for Intel Vtd**/

//---------------------------------------------------------------------------
// Include(s)
//---------------------------------------------------------------------------
#include <Uefi.h>
#include <Protocol/SmmBase2.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DxeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/IoLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/SmmServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Library/LockBoxLib.h>
#include <Library/AmiBufferValidationLib.h>
#include <IndustryStandard/DmaRemappingReportingTable.h>
#include <IndustryStandard/Vtd.h>
#include <Library/HobLib.h>
#include <Protocol/IoMmu.h>

#define MAP_ARRAY_SIZE      64
#define MAP_INFO_SIGNATURE  SIGNATURE_32 ('D', 'M', 'A', 'P')

typedef struct {
  UINT32                                    Signature;
  EDKII_IOMMU_OPERATION                     Operation;
  UINTN                                     NumberOfBytes;
  EFI_PHYSICAL_ADDRESS                      HostAddress;
  EFI_PHYSICAL_ADDRESS                      DeviceAddress;
} MAP_INFO;

typedef struct {
  UINTN                             DmaBufferBase;
  UINTN                             DmaBufferSize;
  UINTN                             DmaBufferCurrentTop;
  UINTN                             DmaBufferCurrentBottom;
  MAP_INFO                          MapInfo[MAP_ARRAY_SIZE];
} DMA_BUFFER_INFO;

typedef struct {
  EFI_ACPI_DMAR_HEADER                    *AcpiDmarTable;
  UINT64                                  EngineMask;
  UINT8                                   HostAddressWidth;
  UINT32                                   VTdEngineCount;
  UINT64                                  VTdEngineAddress[1];
} VTD_INFO;


EFI_GUID mVTdInfoGuid = {
  0x222f5e30, 0x5cd, 0x49c6, { 0x8a, 0xc, 0x36, 0xd6, 0x58, 0x41, 0xe0, 0x82 }
};

EFI_SMM_SYSTEM_TABLE2           *gSmst2;
UINT64      DmaBufferAddrSize[2];
BOOLEAN     mIntelVTdSmmValid = TRUE;

DMA_BUFFER_INFO VtdSmmDmaBufferInfo = {0};
UINTN   mVtdEngineBaseAddress = 0xFED91000;

/**
  Returns index into the MapInfo

  @param None

  @retval Index or -1

**/
UINTN
GetFreeMapinfo ()
{

    UINTN   Index;
    for (Index = 0; Index < MAP_ARRAY_SIZE; Index++){
        if (VtdSmmDmaBufferInfo.MapInfo[Index].Signature != MAP_INFO_SIGNATURE){
            return Index;
        }    }
    
    return (UINTN)-1;
    
}

/**
  Manages the Memory allocated for SMM DMA buffer

  @param None

  @retval None

**/

VOID
UpdateDmaBufferCurrentBottom()
{
    
    UINTN   Index;
    UINTN   HighestAllocatedAddress = VtdSmmDmaBufferInfo.DmaBufferBase;
    
    for (Index = 0; Index < MAP_ARRAY_SIZE; Index++){
        if (VtdSmmDmaBufferInfo.MapInfo[Index].Signature == MAP_INFO_SIGNATURE){
            if (VtdSmmDmaBufferInfo.MapInfo[Index].DeviceAddress + VtdSmmDmaBufferInfo.MapInfo[Index].NumberOfBytes > HighestAllocatedAddress) {
                HighestAllocatedAddress = VtdSmmDmaBufferInfo.MapInfo[Index].DeviceAddress + VtdSmmDmaBufferInfo.MapInfo[Index].NumberOfBytes;
            }
        }
    }
    
    VtdSmmDmaBufferInfo.DmaBufferCurrentBottom = HighestAllocatedAddress;
    DEBUG ((DEBUG_ERROR, "UpdateDmaBufferCurrentBottom %lx\n", HighestAllocatedAddress));
    
}

/**
  Return if the PMR is enabled.

  @param VtdUnitBaseAddress The base address of the VTd engine.

  @retval TRUE  PMR is enabled.
  @retval FALSE PMR is disabled or unsupported.
**/

BOOLEAN
IsPmrEnabled (
  IN UINTN         VtdUnitBaseAddress
  )
{
  UINT32        Reg32;
  VTD_CAP_REG   CapReg;

  CapReg.Uint64 = MmioRead64 (VtdUnitBaseAddress + R_CAP_REG);
  if (CapReg.Bits.PLMR == 0 || CapReg.Bits.PHMR == 0) {
    return FALSE;
  }

  Reg32 = MmioRead32 (VtdUnitBaseAddress + R_PMEN_ENABLE_REG);
  if ((Reg32 & BIT0) == 0) {
    return FALSE;
  }

  return TRUE;
}

/**
  Not implemented for SMM interface

  @param *This          - Ptr to EDKII_IOMMU_PROTOCOL
  @param DeviceHandle   - Device handle
  @param *Mapping       - Ptr to MAP_INFO
  @param IoMmuAccess    - Attribute

  @retval EFI_SUCESS
  @retval EFI_NOT_READY
**/

EFI_STATUS
EFIAPI
IoMmuSetAttributeSmm (
  IN EDKII_IOMMU_PROTOCOL  *This,
  IN EFI_HANDLE            DeviceHandle,
  IN VOID                  *Mapping,
  IN UINT64                IoMmuAccess
  )
{

    if (!mIntelVTdSmmValid) {
        DEBUG ((DEBUG_ERROR, "IntelVTdSmm is not Valid\n"));
        return EFI_NOT_READY;
    }
    return EFI_SUCCESS;

}

/**
  Maps host address to DMA enabled address

  @param *This          - Ptr to EDKII_IOMMU_PROTOCOL
  @param Operation      - EDKII_IOMMU_OPERATION
  @param *HostAddress   - Host address
  @param *NumberOfBytes - Length in bytes
  @param *DeviceAddress - Mapped address
  @param **Mapping      - Ptr to MAP_INFO

  @retval EFI_SUCESS
  @retval EFI_NOT_AVAILABLE_YET
  @retval EFI_OUT_OF_RESOURCES
**/

EFI_STATUS
EFIAPI
IoMmuMapSmm (
  IN     EDKII_IOMMU_PROTOCOL                       *This,
  IN     EDKII_IOMMU_OPERATION                      Operation,
  IN     VOID                                       *HostAddress,
  IN OUT UINTN                                      *NumberOfBytes,
  OUT    EFI_PHYSICAL_ADDRESS                       *DeviceAddress,
  OUT    VOID                                       **Mapping
  )
{

    MAP_INFO                *MapInfo;
    UINTN                   Index;

    if (!mIntelVTdSmmValid) {
        DEBUG ((DEBUG_ERROR, "IntelVTdSmm is not Valid\n"));
        return EFI_NOT_READY;
    }
    
    DEBUG ((DEBUG_ERROR, "IoMmuMapSmm - HostAddress - 0x%x, NumberOfBytes - %x\n", HostAddress, *NumberOfBytes));
    DEBUG ((DEBUG_ERROR, "  DmaBufferCurrentTop - %x\n", VtdSmmDmaBufferInfo.DmaBufferCurrentTop));
    DEBUG ((DEBUG_ERROR, "  DmaBufferCurrentBottom - %x\n", VtdSmmDmaBufferInfo.DmaBufferCurrentBottom));

    if (VtdSmmDmaBufferInfo.DmaBufferCurrentTop == 0) {
      return EFI_NOT_AVAILABLE_YET;
    }

    if (Operation == EdkiiIoMmuOperationBusMasterCommonBuffer ||
        Operation == EdkiiIoMmuOperationBusMasterCommonBuffer64) {
      *DeviceAddress = (UINTN)HostAddress;
      *Mapping = NULL;
      return EFI_SUCCESS;
    }

    if (*NumberOfBytes > VtdSmmDmaBufferInfo.DmaBufferCurrentTop - VtdSmmDmaBufferInfo.DmaBufferCurrentBottom) {
      DEBUG ((DEBUG_ERROR, "SMMIoMmuMap - OUT_OF_RESOURCE\n"));
      ASSERT (FALSE);
      return EFI_OUT_OF_RESOURCES;
    }

    Index = GetFreeMapinfo();
    if (Index == -1) {
        return EFI_OUT_OF_RESOURCES;
    }
    
    *DeviceAddress = VtdSmmDmaBufferInfo.DmaBufferCurrentBottom;
    VtdSmmDmaBufferInfo.DmaBufferCurrentBottom += *NumberOfBytes;

    MapInfo = (MAP_INFO *)&(VtdSmmDmaBufferInfo.MapInfo[Index]);
    MapInfo->Signature     = MAP_INFO_SIGNATURE;
    MapInfo->Operation     = Operation;
    MapInfo->NumberOfBytes = *NumberOfBytes;
    MapInfo->HostAddress   = (UINTN)HostAddress;
    MapInfo->DeviceAddress = *DeviceAddress;
    *Mapping = MapInfo;
    DEBUG ((DEBUG_ERROR, "  Op(%x):DeviceAddress - %x, Mapping - %x\n", Operation, (UINTN)*DeviceAddress, MapInfo));

    //
    // If this is a read operation from the Bus Master's point of view,
    // then copy the contents of the real buffer into the mapped buffer
    // so the Bus Master can read the contents of the real buffer.
    //
    if (Operation == EdkiiIoMmuOperationBusMasterRead ||
        Operation == EdkiiIoMmuOperationBusMasterRead64) {
      CopyMem (
        (VOID *) (UINTN) MapInfo->DeviceAddress,
        (VOID *) (UINTN) MapInfo->HostAddress,
        MapInfo->NumberOfBytes
        );
    }

    return EFI_SUCCESS;
    
}

/**
  Unmaps DMA enabled address and releases resources

  @param *This          - Ptr to EDKII_IOMMU_PROTOCOL
  @param **Mapping      - Ptr to MAP_INFO

  @retval EFI_SUCESS
  @retval EFI_NOT_READY

**/

EFI_STATUS
EFIAPI
IoMmuUnmapSmm (
  IN  EDKII_IOMMU_PROTOCOL                     *This,
  IN  VOID                                     *Mapping
  )
{
   
    MAP_INFO                    *MapInfo;
    
    if (!mIntelVTdSmmValid) {
        DEBUG ((DEBUG_ERROR, "IntelVTdSmm is not Valid\n"));
        return EFI_NOT_READY;
    }

    DEBUG ((DEBUG_ERROR, "SmmIoMmuUnmap - Mapping - %x\n", Mapping));
    DEBUG ((DEBUG_ERROR, "  DmaBufferCurrentTop - %x\n", VtdSmmDmaBufferInfo.DmaBufferCurrentTop));
    DEBUG ((DEBUG_ERROR, "  DmaBufferCurrentBottom - %x\n", VtdSmmDmaBufferInfo.DmaBufferCurrentBottom));

    if (VtdSmmDmaBufferInfo.DmaBufferCurrentTop == 0) {
      return EFI_NOT_AVAILABLE_YET;
    }

    if (Mapping == NULL) {
      return EFI_SUCCESS;
    }

    MapInfo = Mapping;
    ASSERT (MapInfo->Signature == MAP_INFO_SIGNATURE);
    DEBUG ((DEBUG_ERROR, "  Op(%x):DeviceAddress - %x, NumberOfBytes - %x\n", MapInfo->Operation, (UINTN)MapInfo->DeviceAddress, MapInfo->NumberOfBytes));

    //
    // If this is a write operation from the Bus Master's point of view,
    // then copy the contents of the mapped buffer into the real buffer
    // so the processor can read the contents of the real buffer.
    //
    if (MapInfo->Operation == EdkiiIoMmuOperationBusMasterWrite ||
        MapInfo->Operation == EdkiiIoMmuOperationBusMasterWrite64) {
      CopyMem (
        (VOID *) (UINTN) MapInfo->HostAddress,
        (VOID *) (UINTN) MapInfo->DeviceAddress,
        MapInfo->NumberOfBytes
        );
    }
    
    MapInfo->Signature = 0;
    
    UpdateDmaBufferCurrentBottom();
    
    return EFI_SUCCESS;
    
}


/**
  Allocate memory capable of DMA transaction

  @param *This          - Ptr to EDKII_IOMMU_PROTOCOL
  @param Type           - EFI_ALLOCATE_TYPE
  @param MemoryType     - Not used
  @param Pages          - Page length
  @param **HostAddress  - Host address
  @param Attributes     - Not used

  @retval EFI_SUCESS
  @retval EFI_NOT_READY
  @retval EFI_NOT_AVAILABLE_YET
  @retval EFI_OUT_OF_RESOURCES
  
**/

EFI_STATUS
EFIAPI
IoMmuAllocateBufferSmm (
  IN     EDKII_IOMMU_PROTOCOL                     *This,
  IN     EFI_ALLOCATE_TYPE                        Type,
  IN     EFI_MEMORY_TYPE                          MemoryType,
  IN     UINTN                                    Pages,
  IN OUT VOID                                     **HostAddress,
  IN     UINT64                                   Attributes
  )
{
    
    UINTN                       Length;

    if (!mIntelVTdSmmValid) {
        DEBUG ((DEBUG_ERROR, "IntelVTdSmm is not Valid\n"));
        return EFI_NOT_READY;
    }
    
    DEBUG ((DEBUG_ERROR, "SmmIoMmuAllocateBuffer - page - %x\n", Pages));
    DEBUG ((DEBUG_ERROR, "  DmaBufferCurrentTop - %x\n", VtdSmmDmaBufferInfo.DmaBufferCurrentTop));
    DEBUG ((DEBUG_ERROR, "  DmaBufferCurrentBottom - %x\n", VtdSmmDmaBufferInfo.DmaBufferCurrentBottom));

    if (VtdSmmDmaBufferInfo.DmaBufferCurrentTop == 0) {
      return EFI_NOT_AVAILABLE_YET;
    }

    Length = EFI_PAGES_TO_SIZE(Pages);
    if (Length > VtdSmmDmaBufferInfo.DmaBufferCurrentTop - VtdSmmDmaBufferInfo.DmaBufferCurrentBottom) {
      DEBUG ((DEBUG_ERROR, "SmmIoMmuAllocateBuffer - OUT_OF_RESOURCE\n"));
      ASSERT (FALSE);
      return EFI_OUT_OF_RESOURCES;
    }
    *HostAddress = (VOID *)(UINTN)(VtdSmmDmaBufferInfo.DmaBufferCurrentTop - Length);
    VtdSmmDmaBufferInfo.DmaBufferCurrentTop -= Length;

    DEBUG ((DEBUG_ERROR, "SmmIoMmuAllocateBuffer - allocate - %x\n", *HostAddress));
    return EFI_SUCCESS;
    
}

/**
  Frees memory allocated in IoMmuAllocateBufferSmm90

  @param *This          - Ptr to EDKII_IOMMU_PROTOCOL
  @param Pages          - Page length
  @param **HostAddress  - Host address

  @retval EFI_SUCESS
  @retval EFI_NOT_READY
  @retval EFI_NOT_AVAILABLE_YET
  
**/

EFI_STATUS
EFIAPI
IoMmuFreeBufferSmm (
  IN  EDKII_IOMMU_PROTOCOL                     *This,
  IN  UINTN                                    Pages,
  IN  VOID                                     *HostAddress
  )
{
    
    UINTN                       Length;
    
    if (!mIntelVTdSmmValid) {
        DEBUG ((DEBUG_ERROR, "IntelVTdSmm is not Valid\n"));
        return EFI_NOT_READY;
    }
    
    DEBUG ((DEBUG_ERROR, "SmmIoMmuFreeBuffer - page - %x, HostAddr - %x\n", Pages, HostAddress));
    DEBUG ((DEBUG_ERROR, "  DmaBufferCurrentTop - %x\n", VtdSmmDmaBufferInfo.DmaBufferCurrentTop));
    DEBUG ((DEBUG_ERROR, "  DmaBufferCurrentBottom - %x\n", VtdSmmDmaBufferInfo.DmaBufferCurrentBottom));

    if (VtdSmmDmaBufferInfo.DmaBufferCurrentTop == 0) {
      return EFI_NOT_AVAILABLE_YET;
    }

    Length = EFI_PAGES_TO_SIZE(Pages);
    
    if ((UINTN)HostAddress == VtdSmmDmaBufferInfo.DmaBufferCurrentTop) {
        VtdSmmDmaBufferInfo.DmaBufferCurrentTop += Length;
    }
    else {
        DEBUG ((DEBUG_ERROR, "DmaBufferCurrentTop doesn't align\n"));
    }
    
    return EFI_SUCCESS;
    
}

    
EDKII_IOMMU_PROTOCOL  mIntelVTdSmm = {
  EDKII_IOMMU_PROTOCOL_REVISION,
  IoMmuSetAttributeSmm,
  IoMmuMapSmm,
  IoMmuUnmapSmm,
  IoMmuAllocateBufferSmm,
  IoMmuFreeBufferSmm,
};



/**
    This function indicates that mIntelVTdSmm API is valid

    @param DispatchHandle  The unique handle assigned to this handler by SmiHandlerRegister().
  @paContexPoints to an optional handler context which was specified when the
                           handler was registered.
    @param CommBuffer      A pointer to a collection of data in memory that will
                           be conveyed from a non-SMM environment into an SMM environment.
    @param CommBufferSize  The size of the CommBuffer.

    @retval EFI_SUCCESS Command is handled successfully.
  
**/
EFI_STATUS
EFIAPI
S3ResumeStarts (
    IN  EFI_HANDLE      DispatchHandle,
    IN  CONST   VOID    *DispatchContext OPTIONAL,
    IN  OUT VOID        *CommBuffer      OPTIONAL,
    IN  OUT UINTN       *CommBufferSize  OPTIONAL
)
{

    EFI_STATUS                        Status = EFI_SUCCESS;
    
    // If input is invalid, stop processing this SMI
    if (CommBuffer == NULL || CommBufferSize == NULL) {
        return EFI_INVALID_PARAMETER;
    }
    Status = AmiValidateMemoryBuffer((VOID*)CommBuffer, *CommBufferSize);
    if (EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return Status;
    }
    // Check whether this Communicate call is initiated to UnRegister this SMI handler
    if (*(UINT32  *)CommBuffer == 0xA55AA55A) {
        mIntelVTdSmmValid = TRUE;
    }
    
    return EFI_SUCCESS;
    
}


/**
    This function indicates that mIntelVTdSmm API is invalid
    
    @param DispatchHandle  The unique handle assigned to this handler by SmiHandlerRegister().
    @param Context         Points to an optional handler context which was specified when the
                           handler was registered.
    @param CommBuffer      A pointer to a collection of data in memory that will
                           be conveyed from a non-SMM environment into an SMM environment.
    @param CommBufferSize  The size of the CommBuffer.

    @retval EFI_SUCCESS Command is handled successfully.
  
**/
EFI_STATUS
EFIAPI
S3ResumeEnds (
    IN  EFI_HANDLE      DispatchHandle,
    IN  CONST   VOID    *DispatchContext OPTIONAL,
    IN  OUT VOID        *CommBuffer      OPTIONAL,
    IN  OUT UINTN       *CommBufferSize  OPTIONAL
)
{

    EFI_STATUS                        Status = EFI_SUCCESS;
    
    DEBUG ((DEBUG_INFO, " S3ResumeEnds begin\n"));
    
    // If input is invalid, stop processing this SMI
    if (CommBuffer == NULL || CommBufferSize == NULL) {
        return EFI_INVALID_PARAMETER;
    }
    Status = AmiValidateMemoryBuffer((VOID*)CommBuffer, *CommBufferSize);
    if (EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return Status;
    }
    // Check whether this Communicate call is initiated to UnRegister this SMI handler
    if (*(UINT32  *)CommBuffer == 0xA55AA55A) {
        mIntelVTdSmmValid = FALSE;
    }
    
    DEBUG ((DEBUG_INFO, " S3ResumeEnds Ends\n"));
    
    return EFI_SUCCESS;
    
}

/**
  Get protected low memory alignment.

  @param HostAddressWidth   The host address width.
  @param VtdUnitBaseAddress The base address of the VTd engine.

  @return protected low memory alignment.
**/
UINT32
GetPlmrAlignment (
  IN UINT8         HostAddressWidth,
  IN UINTN         VtdUnitBaseAddress
  )
{
  UINT32        Data32;

  MmioWrite32 (VtdUnitBaseAddress + R_PMEN_LOW_BASE_REG, 0xFFFFFFFF);
  Data32 = MmioRead32 (VtdUnitBaseAddress + R_PMEN_LOW_BASE_REG);
  Data32 = ~Data32 + 1;

  return Data32;
}

/**
  Get protected high memory alignment.

  @param HostAddressWidth   The host address width.
  @param VtdUnitBaseAddress The base address of the VTd engine.

  @return protected high memory alignment.
**/
UINT64
GetPhmrAlignment (
  IN UINT8         HostAddressWidth,
  IN UINTN         VtdUnitBaseAddress
  )
{
  UINT64        Data64;

  MmioWrite64 (VtdUnitBaseAddress + R_PMEN_HIGH_BASE_REG, 0xFFFFFFFFFFFFFFFF);
  Data64 = MmioRead64 (VtdUnitBaseAddress + R_PMEN_HIGH_BASE_REG);
  Data64 = ~Data64 + 1;
  Data64 = Data64 & (LShiftU64 (1, HostAddressWidth) - 1);

  return Data64;
}

/**
  Get protected low memory alignment.

  @param VTdInfo            The VTd engine context information.
  @param EngineMask         The mask of the VTd engine to be accessed.

  @return protected low memory alignment.
**/
UINT32
GetLowMemoryAlignment (
  IN VTD_INFO      *VTdInfo,
  IN UINT64        EngineMask
  )
{
  UINTN         Index;
  UINT32        Alignment;
  UINT32        FinalAlignment;

  FinalAlignment = 0;
  for (Index = 0; Index < VTdInfo->VTdEngineCount; Index++) {
    if ((EngineMask & LShiftU64(1, Index)) == 0) {
      continue;
    }
    Alignment = GetPlmrAlignment (VTdInfo->HostAddressWidth, (UINTN)VTdInfo->VTdEngineAddress[Index]);
    if (FinalAlignment < Alignment) {
      FinalAlignment = Alignment;
    }
  }
  return FinalAlignment;
}

/**
  Get protected high memory alignment.

  @param VTdInfo            The VTd engine context information.
  @param EngineMask         The mask of the VTd engine to be accessed.

  @return protected high memory alignment.
**/
UINT64
GetHighMemoryAlignment (
  IN VTD_INFO      *VTdInfo,
  IN UINT64        EngineMask
  )
{
  UINTN         Index;
  UINT64        Alignment;
  UINT64        FinalAlignment;

  FinalAlignment = 0;
  for (Index = 0; Index < VTdInfo->VTdEngineCount; Index++) {
    if ((EngineMask & LShiftU64(1, Index)) == 0) {
      continue;
    }
    Alignment = GetPhmrAlignment (VTdInfo->HostAddressWidth, (UINTN)VTdInfo->VTdEngineAddress[Index]);
    if (FinalAlignment < Alignment) {
      FinalAlignment = Alignment;
    }
  }
  return FinalAlignment;
}

/**
    Initialize the VTd SMM driver.

    @param ImageHandle - Image handle
    @param *SystemTable - Pointer to the system table

    @retval EFI_SUCCESS The Protocol is installed.
**/

EFI_STATUS EFIAPI InitializeIntelVtdSmm (
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable )
{

    EFI_STATUS                Status;
    EFI_PHYSICAL_ADDRESS      PhysicalAddress = SIZE_4GB -1;
    UINTN                     Pages;
    EFI_HANDLE                Handle;
    EFI_SMM_BASE2_PROTOCOL    *SmmBase2;
    UINT32                    LowMemoryAlignment;
    UINT64                    HighMemoryAlignment;
    UINT32                    MemoryAlignment;
    VOID                      *Hob;
    VTD_INFO                  *VTdInfo;
    
    if ((PcdGet8(PcdVTdPolicyPropertyMask) & BIT0) == 0) {
        return EFI_UNSUPPORTED;
    }
    
    Status = gBS->LocateProtocol (&gEfiSmmBase2ProtocolGuid, NULL, (VOID**)&SmmBase2);

    if (EFI_ERROR(Status)) {
        return Status;
    }

    Status = SmmBase2->GetSmstLocation (SmmBase2, &gSmst2);
    
    Hob = GetFirstGuidHob (&mVTdInfoGuid);
    
    if (Hob) {
        VTdInfo = GET_GUID_HOB_DATA(Hob);
        
        LowMemoryAlignment = GetLowMemoryAlignment (VTdInfo, VTdInfo->EngineMask);
        HighMemoryAlignment = GetHighMemoryAlignment (VTdInfo, VTdInfo->EngineMask);
        mVtdEngineBaseAddress = (UINTN)VTdInfo->VTdEngineAddress[VTdInfo->VTdEngineCount - 1];
        DEBUG ((DEBUG_INFO, " LowMemoryAlignment %x HighMemoryAlignment: %x (UINTN)VTdInfo->VTdEngineAddress[VTdInfo->VTdEngineCount - 1] : %lx\n", LowMemoryAlignment, HighMemoryAlignment, (UINTN)VTdInfo->VTdEngineAddress[VTdInfo->VTdEngineCount - 1]));        
    }
    else {
        DEBUG ((DEBUG_INFO, "mVTdInfoGuid hob not found : %g\n", mVTdInfoGuid));
        LowMemoryAlignment = 0x100000;
        HighMemoryAlignment = 0x100000;
    }
    
    MemoryAlignment = (UINT32)(LowMemoryAlignment > HighMemoryAlignment ? LowMemoryAlignment : HighMemoryAlignment);
    Pages = EFI_SIZE_TO_PAGES(PcdGet32(PcdVTdPeiDmaBufferSizeS3) + (MemoryAlignment));
    
    // Allocate memory below 4GB
    Status = gBS->AllocatePages (
                    AllocateMaxAddress,
                    EfiReservedMemoryType,
                    Pages,
                    &PhysicalAddress
                    );
    if (EFI_ERROR(Status)){
        DEBUG ((DEBUG_INFO, "RegisterS3IoMmmuLockBox: Error allocating Memory "));
        return Status;
    }
        
    DmaBufferAddrSize[0] = ((UINT32)PhysicalAddress & ~(MemoryAlignment - 1)) + MemoryAlignment;
    DmaBufferAddrSize[1] = PcdGet32(PcdVTdPeiDmaBufferSizeS3);
    Status = SaveLockBox(&gS3PmrBaseAndLengthGuid, DmaBufferAddrSize, sizeof(DmaBufferAddrSize));
    DEBUG ((DEBUG_INFO, "gS3PmrBaseAndLengthGuid, Base %x Length %x\n", DmaBufferAddrSize[0], DmaBufferAddrSize[1]));
    
    VtdSmmDmaBufferInfo.DmaBufferBase = DmaBufferAddrSize[0];
    VtdSmmDmaBufferInfo.DmaBufferSize = DmaBufferAddrSize[1];
    VtdSmmDmaBufferInfo.DmaBufferCurrentTop = DmaBufferAddrSize[0] + DmaBufferAddrSize[1];
    VtdSmmDmaBufferInfo.DmaBufferCurrentBottom = DmaBufferAddrSize[0];

    Handle = NULL;
    Status = gSmst2->SmiHandlerRegister(
                       S3ResumeStarts,
                       &gS3ResumeStartIntelVtdCommunicationGuid,
                       &Handle
                       );

    if (EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return Status;
    }
    
    Handle = NULL;
    Status = gSmst2->SmiHandlerRegister(
                       S3ResumeEnds,
                       &gS3EndIntelVtdCommunicationGuid,
                       &Handle
                       );

    if (EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return Status;
    }
    
    Handle = NULL;
    Status = gSmst->SmmInstallProtocolInterface (
                      &Handle,
                      &gEdkiiIoMmuProtocolGuid, 
                      EFI_NATIVE_INTERFACE, 
                      &mIntelVTdSmm
                      );
    ASSERT_EFI_ERROR (Status);
    
    return EFI_SUCCESS;
}
