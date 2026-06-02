//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
/** @file 

**/
#include <Token.h>
#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <SetupVariable.h>
#include <Protocol/PlatformVtdPolicy.h>
#include <AmiVtdExceptionDeviceHooks.h>

#pragma pack(1)

typedef struct {
  EDKII_PLATFORM_VTD_EXCEPTION_DEVICE_INFO     ExceptionDeviceInfo;
  EDKII_PLATFORM_VTD_DEVICE_SCOPE              DeviceScope;
  EFI_ACPI_DMAR_PCI_PATH                       PciBridge;
} PLATFORM_EXCEPTION_DEVICE_SCOPE_STRUCT;

typedef struct {
  EDKII_PLATFORM_VTD_EXCEPTION_DEVICE_INFO     ExceptionDeviceInfo;
  EDKII_PLATFORM_VTD_PCI_DEVICE_ID             PciDeviceId;
} PLATFORM_EXCEPTION_PCI_DEVICE_ID_STRUCT;

#pragma pack()

typedef EFI_STATUS (DXE_VTD_EXCRPTION_CHECK_LIST)(
        OUT VOID      **ExceptionDevice
);

GLOBAL_REMOVE_IF_UNREFERENCED PCH_SETUP    mPchSetup;

DXE_VTD_EXCRPTION_CHECK_LIST* VtdExceptionDeviceCheckList[]=
    { VtdExceptionCheckList NULL };

/**
  Get a list of the exception devices.

  The VTd driver should always set ALLOW for the device in this list.

  @param[out] DeviceInfoCount       The count of the list of DeviceInfo.
  @param[out] DeviceInfo            A callee allocated buffer to hold a list of DeviceInfo.
                                    Each DeviceInfo pointer points to EDKII_PLATFORM_VTD_EXCEPTION_DEVICE_INFO.

  @retval EFI_SUCCESS           The DeviceInfoCount and DeviceInfo are returned.
  @retval EFI_INVALID_PARAMETER DeviceInfoCount is NULL, or DeviceInfo is NULL.
  @retval EFI_UNSUPPORTED       This function is not supported.

**/
EFI_STATUS
AmiGetPlatformVTdGetExceptionDeviceList (
  OUT UINTN     *DeviceInfoCount,
  OUT VOID      **DeviceInfo
  )
{
    EFI_STATUS    Status;
    UINTN         Size, Index, DeviceInfoLength;
    UINTN         ExceptionDeviceCount = 0;
    VOID          *DeviceInfoPtr;
    VOID          *TempDeviceInfo = NULL;
    
    Size = sizeof(PCH_SETUP);
    Status = gRT->GetVariable (L"PchSetup", &gPchSetupVariableGuid, NULL, &Size, &mPchSetup);
    if(EFI_ERROR(Status)) {
        return EFI_UNSUPPORTED;
    }
    
    Size = ARRAY_SIZE(VtdExceptionDeviceCheckList);
    DEBUG((DEBUG_INFO, "VtdExceptionDeviceCheckList size = %d\n", Size));
    
    *DeviceInfo = AllocateZeroPool (Size * sizeof(PLATFORM_EXCEPTION_DEVICE_SCOPE_STRUCT));
    if (*DeviceInfo == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }
    DeviceInfoPtr = (VOID *)(*DeviceInfo);
    
    for(Index = 0; VtdExceptionDeviceCheckList[Index] != NULL; Index++) {
        Status = VtdExceptionDeviceCheckList[Index](&TempDeviceInfo);
        if (!EFI_ERROR(Status) && (TempDeviceInfo != NULL)) {
            DeviceInfoLength = ((EDKII_PLATFORM_VTD_EXCEPTION_DEVICE_INFO *)TempDeviceInfo)->Length;
            CopyMem(DeviceInfoPtr, TempDeviceInfo, DeviceInfoLength);
            DeviceInfoPtr = (VOID *)((UINTN)DeviceInfoPtr + DeviceInfoLength);
            ExceptionDeviceCount++;
            TempDeviceInfo = NULL;
        }
    }
    
    *DeviceInfoCount = ExceptionDeviceCount;
    DEBUG((DEBUG_INFO, "ExceptionDeviceCount = %d\n", ExceptionDeviceCount));
    if(ExceptionDeviceCount == 0) return EFI_UNSUPPORTED;
    
    return EFI_SUCCESS;
}

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
