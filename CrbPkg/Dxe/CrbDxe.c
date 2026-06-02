//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file CrbDxe.c
    This file contains code for Chipset Reference Board Template
    initialization in the DXE stage

**/

//----------------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------------
#include <Efi.h>
#include <Token.h>
#include <AmiDxeLib.h>
#include <Register/SaRegsHostBridge.h>
#include <Protocol/CrbInfo.h>
#include <Library/PciLib.h>
#include <Library/PcdLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiLib.h>
#include <Library/HobLib.h>
#include <Library/CrbLib.h>
#if SMBIOS_SUPPORT
#include <Protocol/AmiSmbios.h>
#endif
#include <Protocol/AmiHddSecurity.h>
#include <Protocol/AmiAhciBus.h>
#include <AhciBus.h>
#include <SetupVariable.h>
//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)
UINT8
EFIAPI
CrbDxeGetChipsetVendorNo (
  IN  CONST AMI_EFI_CRBINFO_PROTOCOL  *This
);

UINT32
EFIAPI
CrbDxeGetCpuId (
  IN  CONST AMI_EFI_CRBINFO_PROTOCOL  *This
);

UINT32
EFIAPI
CrbDxeGetNorthBridgePciId (
  IN  CONST AMI_EFI_CRBINFO_PROTOCOL  *This
);

UINT32
EFIAPI
CrbDxeGetSouthBridgePciId (
  IN  CONST AMI_EFI_CRBINFO_PROTOCOL  *This
);

CHAR8*
EFIAPI
CrbDxeGetProjectId (
  IN  CONST AMI_EFI_CRBINFO_PROTOCOL  *This
);

UINT16
EFIAPI
CrbDxeGetBiosRevision (
  IN  CONST AMI_EFI_CRBINFO_PROTOCOL  *This
);

#if defined CRB_AMI_GET_PEI_MEMORY_INFO_SUPPORT && CRB_AMI_GET_PEI_MEMORY_INFO_SUPPORT
EFI_STATUS
EFIAPI
CrbOutPeiMemInfoDriverBindingSupported ( 
    IN EFI_DRIVER_BINDING_PROTOCOL    *This,
    IN EFI_HANDLE                     ControllerHandle,
    IN EFI_DEVICE_PATH_PROTOCOL       *RemainingDevicePath
);

EFI_STATUS
EFIAPI
CrbOutPeiMemInfoDriverBindingStart ( 
    IN EFI_DRIVER_BINDING_PROTOCOL    *This,
    IN EFI_HANDLE                     ControllerHandle,
    IN EFI_DEVICE_PATH_PROTOCOL       *RemainingDevicePath
);

EFI_STATUS
EFIAPI
CrbOutPeiMemInfoDriverBindingStop ( 
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   ControllerHandle,
    IN  UINTN                       NumberOfChildren,
    IN  EFI_HANDLE                  *ChildHandleBuffer
);

EFI_STATUS
EFIAPI
GetCrbOutPeiMemInfoDriverName (
    IN EFI_COMPONENT_NAME2_PROTOCOL *This,
    IN CHAR8                        *Language,
    OUT CHAR16                      **DriverName
);
EFI_STATUS
EFIAPI
GetCrbOutPeiMemInfoControllerName (
    IN EFI_COMPONENT_NAME2_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_HANDLE                   ChildHandle OPTIONAL,
    IN CHAR8                        *Language,
    OUT CHAR16                      **ControllerName
);
#endif
//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
// Variable Declaration(s)
VOID            *gNotifyReg = NULL;
CHAR8           ProjectTag[6] = CONVERT_TO_STRING(CRB_PROJECT_TAG);
VOID            *EnterIdleRegistration = NULL;

// GUID Definition(s)

// Protocol Definition(s)
AMI_EFI_CRBINFO_PROTOCOL  gAmiCrbInforProtocol = {
    CrbDxeGetChipsetVendorNo,
    CrbDxeGetCpuId,
    CrbDxeGetNorthBridgePciId,
    CrbDxeGetSouthBridgePciId,
    CrbDxeGetProjectId,
    CrbDxeGetBiosRevision,
};

#if defined CRB_AMI_GET_PEI_MEMORY_INFO_SUPPORT && CRB_AMI_GET_PEI_MEMORY_INFO_SUPPORT
static BOOLEAN         gEntryToShell = FALSE;
EFI_HOB_HANDOFF_INFO_TABLE *gEfiHandOffHob = NULL;

CHAR16 *gCrbOutPeiMemInfoDriverName = L"AMI CRB Get Pei Memory information driver";
CHAR16 *gCrbOutPeiMemInfoControllerName = L"Get Pei Memory information";

EFI_COMPONENT_NAME2_PROTOCOL gCrbOutPeiMemInfoDriverNameProtocol = {
	GetCrbOutPeiMemInfoDriverName,
	GetCrbOutPeiMemInfoControllerName,
    "eng"
};


EFI_DRIVER_BINDING_PROTOCOL gCrbOutPeiMemInfoBindingProtocol = {
	CrbOutPeiMemInfoDriverBindingSupported,
	CrbOutPeiMemInfoDriverBindingStart,
	CrbOutPeiMemInfoDriverBindingStop,
    1,
    NULL,
    NULL
    };
#endif
// External Declaration(s)

// Function Definition(s)

//----------------------------------------------------------------------------
#if defined CRB_AMI_GET_PEI_MEMORY_INFO_SUPPORT && CRB_AMI_GET_PEI_MEMORY_INFO_SUPPORT

/**
    Retrieves a Unicode string that is the user readable name of
    the EFI Driver.

    @param This       - A pointer to the EFI_COMPONENT_NAME_PROTOCOL
        instance.
    @param Language   - A pointer to a three character ISO 639-2 language
        identifier. This is the language of the driver
        name that that the caller is requesting, and it
        must match one of the languages specified in
        SupportedLanguages. The number of languages
        supported by a driver is up to the driver writer.
    @param DriverName - A pointer to the Unicode string to return.
        This Unicode string is the name of the driver
        specified by This in the language specified by
        Language.

    @retval EFI_SUCCES The Unicode string for the Driver specified by
        This and the language specified by Language was
        returned in DriverName.
    @retval EFI_INVALID_PARAMETER Language is NULL.
    @retval EFI_INVALID_PARAMETER DriverName is NULL.
    @retval EFI_UNSUPPORTED The driver specified by This does not
        support the language specified by 
        Language.

    @note  GENERALLY NO PORTING REQUIRED
**/
EFI_STATUS
EFIAPI
GetCrbOutPeiMemInfoDriverName (
    IN EFI_COMPONENT_NAME2_PROTOCOL *This,
    IN CHAR8                        *Language,
    OUT CHAR16                      **DriverName )
{
    if (!Language || !DriverName) return EFI_INVALID_PARAMETER;
    if (MemCmp(Language, "eng", 3)) return EFI_UNSUPPORTED;
    *DriverName = gCrbOutPeiMemInfoDriverName;
    return EFI_SUCCESS;
}

/**
    Retrieves a Unicode string that is the user readable name of
    the controller that is being managed by an EFI Driver.

    @param This           - A pointer to the EFI_COMPONENT_NAME_PROTOCOL
        instance. 
    @param Controller     - The handle of a controller that the driver
        specified by This is managing. This handle
        specifies the controller whose name is to
        be returned.
    @param ChildHandle    - The handle of the child controller to
        retrieve the name of. This is an optional
        parameter that  may be NULL. It will be NULL
        for device drivers. It will also be NULL for
        a bus drivers that wish to retrieve the name
        of the bus controller.
        It will not be NULL for a bus driver that
        wishes to retrieve the name of a child
        controller. 
    @param Language       - A pointer to a three character ISO 639-2
        language identifier. This is the language of
        the controller name that that the caller is
        requesting, and it must match one of the
        languages specified in SupportedLanguages.
        The number of languages supported by a
        driver is up to the driver writer. 
    @param ControllerName - A pointer to the Unicode string to return.
        This Unicode string is the name of the
        controller specified by ControllerHandle and
        ChildHandle in the language specified by
        Language from the point of view of the
        driver specified by This.

    @retval EFI_SUCCESS The Unicode string for the user readable name
        in the language specified by Language for the
        driver specified by This was returned in
        DriverName.
    @retval EFI_INVALID_PARAMETER ControllerHandle is not a valid
        EFI_HANDLE.
    @retval EFI_INVALID_PARAMETER ChildHandle is not NULL and it is
        not a valid EFI_HANDLE.
    @retval EFI_INVALID_PARAMETER Language is NULL.
    @retval EFI_INVALID_PARAMETER ControllerName is NULL.
    @retval EFI_UNSUPPORTED The driver specified by This is not
        currently managing the controller
        specified by ControllerHandle and
        ChildHandle.
    @retval EFI_UNSUPPORTED The driver specified by This does not
        support the language specified by 
        Language.

    @note  GENERALLY NO PORTING REQUIRED
**/
EFI_STATUS
EFIAPI
GetCrbOutPeiMemInfoControllerName (
    IN EFI_COMPONENT_NAME2_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_HANDLE                   ChildHandle OPTIONAL,
    IN CHAR8                        *Language,
    OUT CHAR16                      **ControllerName )
{
    if(!Language || !ControllerName) return EFI_INVALID_PARAMETER;
    if (MemCmp(Language, "eng", 3)) return EFI_UNSUPPORTED;
    *ControllerName = gCrbOutPeiMemInfoControllerName;
    return EFI_SUCCESS;
}

/**
    CrbOutPeiMemInfo Driver binding protocol Supported function

    @param This pointer to EFI_DRIVER_BINDING_PROTOCOL structure
    @param ControllerHandle handle of controller to serve
    @param RemainingDevicePath pointer to EFI_DEVICE_PATH_PROTOCOL structure

    @retval EFI_SUCCESS driver supports given controller
    @retval EFI_UNSUPPORTED given controller not supported  

**/
EFI_STATUS
EFIAPI
CrbOutPeiMemInfoDriverBindingSupported ( 
    IN EFI_DRIVER_BINDING_PROTOCOL    *This,
    IN EFI_HANDLE                     ControllerHandle,
    IN EFI_DEVICE_PATH_PROTOCOL       *RemainingDevicePath
)
{
	
    EFI_STATUS          Status;
    
    if (!gEntryToShell) return EFI_UNSUPPORTED;
   
    Status = pBS->OpenProtocol (
                            ControllerHandle,
                            &gEfiGraphicsOutputProtocolGuid,
                            NULL,
                            This->DriverBindingHandle,
                            ControllerHandle,
                            EFI_OPEN_PROTOCOL_TEST_PROTOCOL );
    
    if (!EFI_ERROR (Status)) {
       Status = pBS->OpenProtocol (
                               ControllerHandle,
                               &gEfiSimpleTextOutProtocolGuid,
                               NULL,
                               This->DriverBindingHandle,
                               ControllerHandle,
                               EFI_OPEN_PROTOCOL_TEST_PROTOCOL );
       if (!EFI_ERROR (Status)) {
	      return EFI_SUCCESS;
       }   
    }
    
    return EFI_UNSUPPORTED;
}

/**
    CrbOutPeiMemInfo Driver binding protocol Start function

    @param This pointer to EFI_DRIVER_BINDING_PROTOCOL structure
    @param ControllerHandle handle of controller to serve
    @param RemainingDevicePath pointer to EFI_DEVICE_PATH_PROTOCOL structure

    @retval EFI_SUCCESS driver supports given controller
    @retval EFI_UNSUPPORTED given controller not supported  

**/
EFI_STATUS
EFIAPI
CrbOutPeiMemInfoDriverBindingStart ( 
    IN EFI_DRIVER_BINDING_PROTOCOL    *This,
    IN EFI_HANDLE                     ControllerHandle,
    IN EFI_DEVICE_PATH_PROTOCOL       *RemainingDevicePath
)
{
    EFI_PHYSICAL_ADDRESS    PeiMemLen;
	EFI_PHYSICAL_ADDRESS    HobMemoryFreeBottom;
	EFI_PHYSICAL_ADDRESS    HobMemoryFreeTop;
	EFI_PHYSICAL_ADDRESS    UsedPeiMemSize;
	EFI_PHYSICAL_ADDRESS    FreePeiMemSize;  

    if (gEfiHandOffHob == NULL) {
        return EFI_UNSUPPORTED;
    }

    PeiMemLen = gEfiHandOffHob->EfiMemoryTop - gEfiHandOffHob->EfiMemoryBottom;
    HobMemoryFreeTop = gEfiHandOffHob->EfiFreeMemoryTop;
    HobMemoryFreeBottom = gEfiHandOffHob->EfiFreeMemoryBottom;
    UsedPeiMemSize = (HobMemoryFreeBottom - gEfiHandOffHob->EfiMemoryBottom) + (gEfiHandOffHob->EfiMemoryTop - HobMemoryFreeTop);
    FreePeiMemSize = HobMemoryFreeTop - HobMemoryFreeBottom;
    
    Print(L"\n=============== Pei Memory Information ==============\n\n");
    Print(L"Pei Memory Base = %x\n", gEfiHandOffHob->EfiMemoryBottom);
    Print(L"Pei Memory Size = %x (%d) MB.\n", PeiMemLen, PeiMemLen / 1024 / 1024);
    Print(L"Used Pei Memory Size = %d MB (%d) Bytes.\n", UsedPeiMemSize / 1024 / 1024, UsedPeiMemSize);
    Print(L"Free Pei Memory Size = %d MB (%d) Bytes.\n", FreePeiMemSize / 1024 / 1024, FreePeiMemSize);
    Print(L"\n=====================================================\n");
    
	return EFI_SUCCESS;
}

/**
    CrbOutPeiMemInfo Driver binding protocol Stop function

    @param This pointer to EFI_DRIVER_BINDING_PROTOCOL structure
    @param ControllerHandle handle of controller to serve
    @param NumberOfChildren number of child devices of controller
    @param ChildHandleBuffer pointer to child devices handles array

    @retval EFI_SUCCESS driver was successfully uninstalled from controller

**/
EFI_STATUS
EFIAPI
CrbOutPeiMemInfoDriverBindingStop ( 
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   ControllerHandle,
    IN  UINTN                       NumberOfChildren,
    IN  EFI_HANDLE                  *ChildHandleBuffer
)
{

	return EFI_SUCCESS;
}

/**
    This function will set this gEntryToShell flag.
    
    @param Event Event of callback
    @param Context Context of callback.

    @retval VOID
**/
VOID
EFIAPI
CrbReadyToShell (
  IN EFI_EVENT    Event,
  IN VOID         *Context
  )
{
	gEntryToShell = TRUE;

    pBS->CloseEvent (Event);
    return;
}
#endif

/**
    Provide the chipset vendor number.

    @param VOID

    @retval 0 Unknown.
    @retval 1 Intel.
    @retval 2 AMD.

    @note  .
**/
UINT8
EFIAPI
CrbDxeGetChipsetVendorNo (
  IN  CONST AMI_EFI_CRBINFO_PROTOCOL  *This
  )
{
/*
    UINT32      Index;
    UINT32      RegisterEax;
    UINT32      RegisterEbx;
    UINT32      RegisterEcx;
    UINT32      RegisterEdx;
    // Intel
    // EBX 756E6547 "uneG"
    // ECX 6C65746E "letn"
    // EDX 49656e69 "Ieni"
    // AMD
    //EBX 68747541 "htuA"
    //ECX 444D4163 "DMAc"
    //EDX 69746E65 "itne"
    CHAR8 CONST Intel[6] = "letnI";
    CHAR8 CONST Amd[4] = "DMA";
    CHAR8 MyString[5];
    UINT8 CpuString;
    UINT8 ChipsetVendorNo = 0;

    Index = 0;
    Index = AsmCpuid(Index, &RegisterEax, &RegisterEbx, &RegisterEcx, &RegisterEdx);
    CpuString = (UINT8)(RegisterEdx >> 24);
    MyString[4] = (CHAR8)CpuString;
    CpuString = (UINT8)(RegisterEcx & 0xFF);
    MyString[3] = (CHAR8)CpuString;
    CpuString = (UINT8)((RegisterEcx >> 8) & 0xFF);
    MyString[2] = (CHAR8)CpuString;
    CpuString = (UINT8)((RegisterEcx >> 16) & 0xFF);
    MyString[1] = (CHAR8)CpuString;
    CpuString = (UINT8)((RegisterEcx >> 24) & 0xFF);
    MyString[0] = (CHAR8)CpuString;

    if (CompareMem(MyString, Intel, 5) == 0) {
        ChipsetVendorNo = 1;
    } else if (CompareMem(MyString, Amd, 3) == 0) {
        ChipsetVendorNo = 2;
    }
*/
    // It's Intel platform.
    return 1;
}

/**
    Provide the CPU ID.

    @param
        AMI_EFI_CRBINFO_PROTOCOL      *This

    @retval EAX : Version Information (Type, Family, Model, and Stepping ID)

    @note  .
**/
UINT32
EFIAPI
CrbDxeGetCpuId (
  IN  CONST AMI_EFI_CRBINFO_PROTOCOL    *This
  )
{
    UINT32  Index = 1;
    UINT32  RegisterEax = (UINT32)-1;
    // EAX : Version Information (Type, Family, Model, and Stepping ID)
    Index = AsmCpuid(Index, &RegisterEax, NULL, NULL, NULL);
    return RegisterEax;
}

/**
    Provide the PCI DID/VID of the north bridge.

    @param VOID

    @retval -1 - Undefined.
    @retval others PCI DID/VID.

    @note  .
**/
UINT32
EFIAPI
CrbDxeGetNorthBridgePciId (
  IN  CONST AMI_EFI_CRBINFO_PROTOCOL  *This
  )
{
    UINT32 PciId = (UINT32)-1;

    if (This->GetChipsetVendorNo(This) == 1) {
        PciId = PciRead32(PCI_LIB_ADDRESS(0, 0, 0, 0));
    } else if (This->GetChipsetVendorNo(This) == 2){
        PciId = PciRead32(PCI_LIB_ADDRESS(0, 0, 0, 0));
    }

    return PciId;
}

/**
    Provide the PCI DID/VID of the south bridge.

    @param VOID

    @retval -1 - Undefined.
    @retval others PCI DID/VID.

    @note  .
**/
UINT32
EFIAPI
CrbDxeGetSouthBridgePciId (
  IN  CONST AMI_EFI_CRBINFO_PROTOCOL  *This
  )
{
    UINT32 PciId = (UINT32)-1;

    if (This->GetChipsetVendorNo(This) == 1) {
        PciId = PciRead32(PCI_LIB_ADDRESS(0, 31, 0, 0));
    } else if (This->GetChipsetVendorNo(This) == 2){
        PciId = PciRead32(PCI_LIB_ADDRESS(0, 20, 0, 0));
    }

    return PciId;
}

/**
    Provide the project ID.

    @param VOID

    @retval NULL Undefined / error.
    @retval others Project ID.

    @note  .
**/
CHAR8*
EFIAPI
CrbDxeGetProjectId (
  IN  CONST AMI_EFI_CRBINFO_PROTOCOL  *This
  )
{
    return ProjectTag;
}

/**
    Provide the BIOS revision.

    @param VOID

    @retval -1 - Undefined / error.
    @retval others BIOS revision.

    @note  .
**/
UINT16
EFIAPI
CrbDxeGetBiosRevision (
  IN  CONST AMI_EFI_CRBINFO_PROTOCOL  *This
  )
{
    return (CRB_PROJECT_MAJOR_VERSION << 8) | CRB_PROJECT_MINOR_VERSION;
}

#if SMBIOS_SUPPORT
/**
    Override SMBIOS Type 26.27.28.29 Location And Status value.

    @param[in] EFI_EVENT
    @param[in] VOID

**/
VOID
EFIAPI
CrbSmbiosUpdateType (
  IN EFI_EVENT    Event,
  IN VOID         *Context
  )
{
    EFI_STATUS                      Status;
    AMI_SMBIOS_PROTOCOL             *AmiSmbiosProtocol;
    UINT8                           *Buffer;
    UINT16                          BufferSize;
    UINT16                          Handle;

    AmiSmbiosProtocol = NULL;
    Status = pBS->LocateProtocol(
                    &gAmiSmbiosProtocolGuid, \
                    NULL, \
                    (VOID **)&AmiSmbiosProtocol
                    );
    if (EFI_ERROR(Status)){
        return ;
    }

#if TEMPERATURE_PROBE_INFO
    Status = AmiSmbiosProtocol->SmbiosReadStrucByType(28, 1, &Buffer, &BufferSize);
    if (!EFI_ERROR(Status)) {
        Handle = ((SMBIOS_STRUCTURE_HEADER*)Buffer)->Handle;
        ((SMBIOS_TEMPERATURE_PROBE_INFO*)Buffer)->LocationAndStatus = 0x67;
        AmiSmbiosProtocol->SmbiosWriteStructure(Handle, Buffer, BufferSize);
        // Free memory allocated by the earlier AmiSmbiosProtocol->SmbiosReadStrucByType call
        pBS->FreePool(Buffer);
    }
#endif

#if COOLING_DEVICE_INFO
    Status = AmiSmbiosProtocol->SmbiosReadStrucByType(27, 1, &Buffer, &BufferSize);
    if (!EFI_ERROR(Status)) {
        Handle = ((SMBIOS_STRUCTURE_HEADER*)Buffer)->Handle;
        ((SMBIOS_COOLING_DEV_INFO*)Buffer)->DevTypeAndStatus = 0x67;
        AmiSmbiosProtocol->SmbiosWriteStructure(Handle, Buffer, BufferSize);
        // Free memory allocated by the earlier AmiSmbiosProtocol->SmbiosReadStrucByType call
        pBS->FreePool(Buffer);
    }
    
    Status = AmiSmbiosProtocol->SmbiosReadStrucByType(27, 2, &Buffer, &BufferSize);
    if (!EFI_ERROR(Status)) {
        Handle = ((SMBIOS_STRUCTURE_HEADER*)Buffer)->Handle;
        ((SMBIOS_COOLING_DEV_INFO*)Buffer)->DevTypeAndStatus = 0x67;
        AmiSmbiosProtocol->SmbiosWriteStructure(Handle, Buffer, BufferSize);
        // Free memory allocated by the earlier AmiSmbiosProtocol->SmbiosReadStrucByType call
        pBS->FreePool(Buffer);
    }
#endif

#if VOLTAGE_PROBE_INFO
    Status = AmiSmbiosProtocol->SmbiosReadStrucByType(26, 1, &Buffer, &BufferSize);
    if (!EFI_ERROR(Status)) {
        Handle = ((SMBIOS_STRUCTURE_HEADER*)Buffer)->Handle;
        ((SMBIOS_VOLTAGE_PROBE_INFO*)Buffer)->LocationAndStatus = 0x67;
        AmiSmbiosProtocol->SmbiosWriteStructure(Handle, Buffer, BufferSize);
        // Free memory allocated by the earlier AmiSmbiosProtocol->SmbiosReadStrucByType call
        pBS->FreePool(Buffer);
    }
#endif

#if ELECTRICAL_PROBE_INFO
    Status = AmiSmbiosProtocol->SmbiosReadStrucByType(29, 1, &Buffer, &BufferSize);
    if (!EFI_ERROR(Status)) {
        Handle = ((SMBIOS_STRUCTURE_HEADER*)Buffer)->Handle;
        ((SMBIOS_ELECT_CURRENT_PROBE_INFO*)Buffer)->LocationAndStatus = 0x67;
        AmiSmbiosProtocol->SmbiosWriteStructure(Handle, Buffer, BufferSize);
        // Free memory allocated by the earlier AmiSmbiosProtocol->SmbiosReadStrucByType call
        pBS->FreePool(Buffer);
    }
#endif

#if CRB_EC_SUPPORT
    Status = AmiSmbiosProtocol->SmbiosReadStrucByType(0, 1, &Buffer, &BufferSize);
    if (!EFI_ERROR(Status)) {
        Handle = ((SMBIOS_STRUCTURE_HEADER*)Buffer)->Handle;
        ((SMBIOS_BIOS_INFO*)Buffer)->ECFirmwareMajorRelease = PcdGet8(PcdEcMajorRevision);
        ((SMBIOS_BIOS_INFO*)Buffer)->ECFirmwareMinorRelease = PcdGet8(PcdEcMinorRevision);
        AmiSmbiosProtocol->SmbiosWriteStructure(Handle, Buffer, BufferSize);
        // Free memory allocated by the earlier AmiSmbiosProtocol->SmbiosReadStrucByType call
        pBS->FreePool(Buffer);
    } 
#endif

    pBS->CloseEvent (Event);
    return;
}
#endif

/**
    Update PcdBoardId and some data for recovery mode.

    @param[in] VOID

**/
EFI_STATUS
AmiUpdateBoardIdHob (
 VOID
 )
{
  AMI_BOARDID_HOB   *AmiBoardIdHob;

  AmiBoardIdHob       = NULL;
  AmiBoardIdHob       = GetFirstGuidHob (&gAmiBoardIdHobGuid);
  
  PcdSet16S(PcdBoardId, AmiBoardIdHob->AmiBoardId);
  PcdSet32S(PcdEcSmiGpio, AmiBoardIdHob->EcSmiGpio);
  PcdSet32S(PcdEcLowPowerExitGpio, AmiBoardIdHob->EcLowPowerExitGpio);
  PcdSet32S(PcdPciReservedMemBase, AmiBoardIdHob->PcdPciReservedMemBase);
  PcdSet32S(PcdPciReservedMemLimit, AmiBoardIdHob->PcdPciReservedMemLimit);
  PcdSet32S(PcdPciReservedPMemBase, AmiBoardIdHob->PcdPciReservedPMemBase);
  PcdSet32S(PcdPciReservedPMemLimit, AmiBoardIdHob->PcdPciReservedPMemLimit);
  PcdSet64S(PcdPciReservedMemAbove4GBBase, AmiBoardIdHob->PciReservedMemAbove4GBBase);
  PcdSet64S(PcdPciReservedMemAbove4GBLimit, AmiBoardIdHob->PciReservedMemAbove4GBLimit);
  PcdSet64S(PcdPciReservedPMemAbove4GBBase, AmiBoardIdHob->PciReservedPMemAbove4GBBase);
  PcdSet64S(PcdPciReservedPMemAbove4GBLimit, AmiBoardIdHob->PciReservedPMemAbove4GBLimit);
  PcdSet8S(PcdVTdPolicyPropertyMask, AmiBoardIdHob->PcdVTdPolicyPropertyMask);
  
  return EFI_SUCCESS;		
}

/**
    For some old SATA drives, we need to let SATA drive be IDLE state when SATA drive is in STANDBY state after windows restarts.

    @param[in] EFI_EVENT
    @param[in] VOID

**/
VOID
EFIAPI
EnterIdleState (
  IN EFI_EVENT    Event,
  IN VOID         *Context
  )
{
    EFI_STATUS              Status;
    EFI_HANDLE              *HandleBuffer;
    UINTN                   NumHandles;
    AMI_AHCI_BUS_PROTOCOL   *AhciBusInterface;
    UINTN                   Index;
    COMMAND_STRUCTURE       CommandStructure;
    SATA_DEVICE_INTERFACE   *SataDevInterface;
    DLINK                   *dlink;

    do{
		HandleBuffer = NULL;
        Status = pBS->LocateHandleBuffer(
                        ByRegisterNotify,
                        NULL,
                        EnterIdleRegistration,
                        &NumHandles,
                        &HandleBuffer);
        if(EFI_ERROR(Status)){
            break;
        }
        for (Index = 0; Index < NumHandles; Index++) {
            Status = pBS->HandleProtocol(
                            HandleBuffer[Index],
                            &gAmiAhciBusProtocolGuid,
                            &AhciBusInterface
                            );
            if (EFI_ERROR(Status)) {
                continue;
            }

            for (dlink = AhciBusInterface->SataDeviceList.pHead; dlink; dlink = dlink->pNext) {
                SataDevInterface = OUTTER( dlink, SataDeviceLink, SATA_DEVICE_INTERFACE);

                if(SataDevInterface->DeviceState != DEVICE_CONFIGURED_SUCCESSFULLY) {
                    continue;
                }

                ZeroMemory(&CommandStructure, sizeof(COMMAND_STRUCTURE)); 
                CommandStructure.Command = 0xE1;    //IDLE_IMMEDIATE;
                Status = AhciBusInterface->ExecuteNonDataCommand( SataDevInterface, CommandStructure);
            }
        }
		pBS->FreePool(HandleBuffer);
    }while(TRUE);
}

/**
    This function is the entry point for this DXE. This function
    initializes the CRB

    @param ImageHandle Image handle
    @param SystemTable Pointer to the system table

    @retval Return Status based on errors that occurred while waiting for
        time to expire.

**/
EFI_STATUS EFIAPI CrbDxeInit (
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable )
{
    EFI_STATUS          Status;
#if SMBIOS_SUPPORT
    VOID                *RegistrationSmBios;
#endif
#if defined CRB_AMI_GET_PEI_MEMORY_INFO_SUPPORT && CRB_AMI_GET_PEI_MEMORY_INFO_SUPPORT
    VOID                *RegistrationShell20File;
    VOID                *RegistrationShellProtocol;
    static EFI_GUID Shell20FileGuid = { 0x6302d008, 0x7f9b, 0x4f30, 0x87, 0xac, 0x60, 0xc9, 0xfe, 0xf5, 0xda, 0x4e };
    static EFI_GUID ShellProtocolGuid = { 0x47C7B223, 0xC42A, 0x11D2, 0x8E, 0x57, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B };
    EFI_EVENT           Shell20FileEvent;
    EFI_EVENT           ShellProtocolEvent;
#endif
    EFI_BOOT_MODE       BootMode;
    EFI_EVENT           EnterIdleEvent;
    UINTN               PchSetupSize;
    PCH_SETUP           gPchSetup;

    InitAmiLib(ImageHandle, SystemTable);

    BootMode = GetBootModeHob ();
    if (BootMode == BOOT_IN_RECOVERY_MODE || BootMode == BOOT_ON_FLASH_UPDATE) {
        AmiUpdateBoardIdHob();
    }
    
    Status = pBS->InstallMultipleProtocolInterfaces(
                    &ImageHandle,
                    &gAmiEfiCrbInfoProtocolGuid, &gAmiCrbInforProtocol,
                    NULL
                    );
    ASSERT_EFI_ERROR (Status);

#if SMBIOS_SUPPORT
    EfiCreateProtocolNotifyEvent (
           &gAmiSmbiosProtocolGuid,
           TPL_CALLBACK,
           CrbSmbiosUpdateType,
           NULL,
           &RegistrationSmBios
           );
#endif

#if defined CRB_AMI_GET_PEI_MEMORY_INFO_SUPPORT && CRB_AMI_GET_PEI_MEMORY_INFO_SUPPORT  

    gEfiHandOffHob = GetEfiConfigurationTable(pST, &gEfiHobListGuid);

    gCrbOutPeiMemInfoBindingProtocol.ImageHandle = ImageHandle;
    gCrbOutPeiMemInfoBindingProtocol.DriverBindingHandle = ImageHandle;

    Status = pBS->InstallMultipleProtocolInterfaces( \
                                             &ImageHandle, \
                                             &gEfiDriverBindingProtocolGuid, \
                                             &gCrbOutPeiMemInfoBindingProtocol, \
                                             &gEfiComponentName2ProtocolGuid,
                                             &gCrbOutPeiMemInfoDriverNameProtocol,
                                             NULL );
    ASSERT_EFI_ERROR(Status);

    RegisterProtocolCallback(
        &Shell20FileGuid,
        CrbReadyToShell,
        NULL, &Shell20FileEvent, &RegistrationShell20File
    );

    RegisterProtocolCallback(
        &ShellProtocolGuid,
        CrbReadyToShell,
        NULL, &ShellProtocolEvent, &RegistrationShellProtocol
    );
#endif

    PchSetupSize = sizeof(PCH_SETUP);
    Status = pRS->GetVariable (L"PchSetup", &gPchSetupVariableGuid, NULL, &PchSetupSize, &gPchSetup);
    if (!(EFI_ERROR (Status)) && (gPchSetup.SataInterfaceMode == 1)) {
        // SATA drive Power mode transition: Standby state tranfer to IDLE state
        RegisterProtocolCallback(
            &gAmiHddSecurityEndProtocolGuid,
            EnterIdleState,
            NULL,
            &EnterIdleEvent,
            &EnterIdleRegistration
            );
    }
    return EFI_SUCCESS;
}

