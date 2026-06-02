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
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Setup.h>
#include <IndustryStandard/AmiAtaAtapi.h>
#include <Protocol/AtaPassThru.h>
#include <Protocol/NvmExpressPassthru.h>
#include <Protocol/AmiBdsAllDriversConnected.h>
#include <Protocol/LEMSataPortOverrideProtocol.h>
#include "IntelRSTWrapper.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gBdsAllDriversConnectedProtocolGuid;

LEM_SATA_PORT_OVERRIDE_PROTOCOL *LemHddPortOverrideProtocol = NULL;
LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *sLEMSataPortOverride2Protocol = NULL;
//COLLECT_BOOT_INFO_PROTOCOL      *gCollectBootInfoProtocol = NULL;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
EFI_STATUS
BootOptionDispatch(
  IN LEM_BOOT_OPTION_DISPATCH_PROTOCOL *This,
  IN VOID *BootOption,//BOOT_OPTION
  IN OUT UINT16 *Type,
  IN OUT UINT16 *Index,
  IN OUT LEM_BOOT_OPTION_ATTRIBUTE *BootOptionAttr
);

EFI_STATUS
MapRstNvmeToPcieSlot(
);

LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE*
GetRstNvmeMapToPcieSlotTable();

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
LEM_BOOT_OPTION_DISPATCH_PROTOCOL *gLEMBootOptionDispatchProtocol = NULL;
DLIST RstBootDeviceListStructure;
DLIST *RstBootDeviceList = &RstBootDeviceListStructure;
LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE     *gBoardRstNvmeMapToPcieSlotTable = NULL;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    PrepareRstBootDeviceList

    @param EFI_EVENT Event
    @param VOID *Context
    
    @retval 
    
**/
VOID PrepareRstBootDeviceList(
    IN EFI_EVENT Event, 
    IN VOID *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  Handle = NULL;
    
    
    gBoardRstNvmeMapToPcieSlotTable = GetRstNvmeMapToPcieSlotTable();
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverrideProtocolGuid, NULL, &LemHddPortOverrideProtocol);
    if(EFI_ERROR(Status)) LemHddPortOverrideProtocol = NULL;
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &sLEMSataPortOverride2Protocol);
    if(EFI_ERROR(Status)) sLEMSataPortOverride2Protocol = NULL;
    
//    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
//    if(EFI_ERROR(Status)) gCollectBootInfoProtocol = NULL;
    
    PciToPciBridgeSecondaryBus();
    AddIntelRstBootDevice();
    
    return;
}

/**
    OverrideRemapTable

    @param LEM_BOOT_OPTION_DISPATCH_PROTOCOL              *This
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
OverrideRemapTable(
    IN LEM_BOOT_OPTION_DISPATCH_PROTOCOL              *This
)
{
    return EFI_UNSUPPORTED;
}

/**
    IntelRSTWrapperEntryPoint

    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
IntelRSTWrapperEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_EVENT                       gEvent = NULL;
    VOID                            *gRegistration;
    EFI_HANDLE                      Handle = NULL;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    MapRstNvmeToPcieSlot();
    DListInit(RstBootDeviceList);
    
    Status = pBS->AllocatePool(EfiBootServicesCode, sizeof(LEM_BOOT_OPTION_DISPATCH_PROTOCOL), &gLEMBootOptionDispatchProtocol);
    if(EFI_ERROR(Status)) return Status;
    pBS->SetMem(gLEMBootOptionDispatchProtocol, sizeof(LEM_BOOT_OPTION_DISPATCH_PROTOCOL), 0);
    
    gLEMBootOptionDispatchProtocol->Signature = IRST_SIGNATURE;
    gLEMBootOptionDispatchProtocol->BootOptionDispatch = BootOptionDispatch;
    gLEMBootOptionDispatchProtocol->OverrideRemapTable = OverrideRemapTable;
    
    Status = pBS->InstallProtocolInterface(
                    &Handle,
                    &gLEMBootOptionDispatchProtocolGuid,
                    EFI_NATIVE_INTERFACE,
                    gLEMBootOptionDispatchProtocol
                );
    
    Status = RegisterProtocolCallback(
                &gEfiAtaPassThruProtocolGuid,
                PrepareRstBootDeviceList,
                NULL,
                &gEvent,
                &gRegistration
             );
    
    Status = RegisterProtocolCallback(
            &gEfiNvmExpressPassThruProtocolGuid,
            PrepareRstBootDeviceList,
            NULL,
            &gEvent,
            &gRegistration
         );
    
    return Status;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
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
