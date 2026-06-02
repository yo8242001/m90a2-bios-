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
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <LEMCommonDef.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <CollectBootInfo.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
static  LEM_SATA_PORT_OVERRIDE2_PROTOCOL *gLemSataPortOverride2Protocol = NULL;
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

EFI_STATUS
GetDiskInfoByPortNumber(
    IN  UINT8  PortNum,
    IN  OUT  EFI_DISK_INFO_PROTOCOL ** DiskInfo
)
{
    return EFI_UNSUPPORTED;
}

EFI_STATUS
GetLemSecurityProtocolInterface(
    IN       UINT8  PrintedPortNum,
    IN  OUT  LEM_HDD_SECURITY_PROTOCOL  ** SecurityProtocol
)
{
    return EFI_UNSUPPORTED;
}

EFI_STATUS
GetLemHddSecurityConfig(
   IN       UINT8  PrintedPortNum,
   IN  OUT  LEM_HDD_SECURITY_CONFIG  * SecurityConfig,
   IN  BOOLEAN  Refresh 
)
{
    return EFI_UNSUPPORTED;
}

EFI_STATUS
GetLemDiskIdentifyData(
   IN       UINT8  PrintedPortNum,
   IN  OUT  IDENTIFY_DATA  * IdentifyData
)
{
    return EFI_UNSUPPORTED;
}

EFI_STATUS
GetSataDevHandleByPort(
    IN  UINT8  PortNum,
    IN  OUT  EFI_HANDLE * Handle
)
{
    return EFI_UNSUPPORTED;
}

EFI_STATUS
LemGetControllerConfigurationMode(
  IN       UINT8  PrintedPortNum,
  IN  OUT  LEM_SATA_MODE  * Mode
)
{
    return EFI_UNSUPPORTED;
}

EFI_STATUS
LemCheckSataDevicePresent(
  IN  UINT8  PrintedPortNum,
  IN  OUT    BOOLEAN *Present
)
{
    return EFI_UNSUPPORTED;
}

EFI_STATUS
LemGetSataControllerNumbers(
  IN  OUT    UINT8 * Numbers
)
{
    return EFI_UNSUPPORTED;
}

/**
    Install DiskRelatedProtocolNull
    
    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
InstallDiskRelatedProtocolNull(
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  gHandle = NULL;
    LEM_DISK_RELATED_PROTOCOL   *gLemDiskRelatedPortocol = NULL;
    
    
    pBS->AllocatePool( EfiBootServicesData, sizeof(LEM_DISK_RELATED_PROTOCOL), &gLemDiskRelatedPortocol);
    if(!EFI_ERROR(Status))
    {
        gLemDiskRelatedPortocol->GetLemDiskInfoByPortNumber = GetDiskInfoByPortNumber;
        gLemDiskRelatedPortocol->GetLemSecurityProtocolInterface = GetLemSecurityProtocolInterface;
        gLemDiskRelatedPortocol->GetLemHddSecurityConfig = GetLemHddSecurityConfig;
        gLemDiskRelatedPortocol->GetLemDiskIdentifyData = GetLemDiskIdentifyData;
        gLemDiskRelatedPortocol->GetSataDevHandleByPort = GetSataDevHandleByPort;
        gLemDiskRelatedPortocol->GetControllerConfigurationMode = LemGetControllerConfigurationMode;
        gLemDiskRelatedPortocol->LemCheckSataDevicePresent = LemCheckSataDevicePresent;
        gLemDiskRelatedPortocol->LemGetSataControllerNumbers = LemGetSataControllerNumbers;
        
        Status = pBS->InstallProtocolInterface (
                &gHandle,
                &gEfiLEMDiskRelatedProtocolGuid, 
                EFI_NATIVE_INTERFACE,
                gLemDiskRelatedPortocol
                );
        LEM_DEBUG (( DEBUG_VERBOSE, "[LDR] Install LEMDiskRelatedProtocol = %r \n",Status));
    }
    
    return  Status;
}

//--------------------------------------------------------------------------

/**
    Get Nvme PassThru By HddSecEnd Handle
    
    @param EFI_HANDLE  HddSecurityEndHandle
    @param EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL **NvmePassThru
    @param UINT8  *NvmeNum
    @param UINT32  **NamespaceIds
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetNvmePassThruByHddSecEndHandle(
    IN     EFI_HANDLE  HddSecurityEndHandle,
    IN OUT EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL **NvmePassThru,
    IN OUT UINT8  *NvmeNum,
    IN OUT UINT32  **NamespaceIds
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    DLINK                   *PcieDlink, *NvmeDlink;
    LSPO_IAD_HEADER         *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT          *LEMPcieSlot = NULL;
    LSPO_PCIE_SLOT_NVME     *mPcieSlotNvme = NULL;
    LDR_PCIE_SLOT_NVME      *LdrPcieSlotNvme = NULL;
    UINT8                   Index = 0;
    BOOLEAN                 Present = FALSE;
    
    
    if(HddSecurityEndHandle == NULL) return EFI_INVALID_PARAMETER;
    if(gLemSataPortOverride2Protocol == NULL) return EFI_NOT_READY;
    
    *NvmeNum = 0;
    //count NvmeNum
    for(PcieDlink = gLemSataPortOverride2Protocol->LspoList.pHead; PcieDlink != NULL; PcieDlink = PcieDlink->pNext)
    {
        LspoIadHeader = OUTTER(PcieDlink, Link, LSPO_IAD_HEADER);
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            LEMPcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            for(NvmeDlink = LEMPcieSlot->DeviceList.pHead; NvmeDlink != NULL; NvmeDlink = NvmeDlink->pNext)
            {
                LspoIadHeader = OUTTER(NvmeDlink, Link, LSPO_IAD_HEADER);
                if(LspoIadHeader->LiadType == LEM_PcieNvme)
                {
                    mPcieSlotNvme = (LSPO_PCIE_SLOT_NVME *)LspoIadHeader;
                    if(mPcieSlotNvme->LdrPcieSlotNvme != NULL)
                    {
                        LdrPcieSlotNvme = (LDR_PCIE_SLOT_NVME *)mPcieSlotNvme->LdrPcieSlotNvme;
                        if( LdrPcieSlotNvme->AmiHddSecurityEndHandle == HddSecurityEndHandle )
                        {
                            if(LdrPcieSlotNvme->EfiNvmExpressPassThru != NULL)
                            {
                                *NvmePassThru = LdrPcieSlotNvme->EfiNvmExpressPassThru;
                                Present = TRUE;
                                *NvmeNum = *NvmeNum + 1;
                            }
                        }
                    }
                }
            }
        }
    }
    if(Present == FALSE) return EFI_NOT_FOUND;
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(UINT32) * (*NvmeNum), NamespaceIds);
    if(EFI_ERROR(Status)) return Status;
    
    //fill NamespaceIds buffer
    for(PcieDlink = gLemSataPortOverride2Protocol->LspoList.pHead; PcieDlink != NULL; PcieDlink = PcieDlink->pNext)
    {
        LspoIadHeader = OUTTER(PcieDlink, Link, LSPO_IAD_HEADER);
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            LEMPcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            for(NvmeDlink = LEMPcieSlot->DeviceList.pHead; NvmeDlink != NULL; NvmeDlink = NvmeDlink->pNext)
            {
                LspoIadHeader = OUTTER(NvmeDlink, Link, LSPO_IAD_HEADER);
                if(LspoIadHeader->LiadType == LEM_PcieNvme)
                {
                    mPcieSlotNvme = (LSPO_PCIE_SLOT_NVME *)LspoIadHeader;
                    if(mPcieSlotNvme->LdrPcieSlotNvme != NULL)
                    {
                        LdrPcieSlotNvme = (LDR_PCIE_SLOT_NVME *)mPcieSlotNvme->LdrPcieSlotNvme;
                        if( LdrPcieSlotNvme->AmiHddSecurityEndHandle == HddSecurityEndHandle )
                        {
                            if(LdrPcieSlotNvme->EfiNvmExpressPassThru != NULL)
                            {
                                (*NamespaceIds)[Index++] = mPcieSlotNvme->NamespaceId;
                            }
                        }
                    }
                }
            }
        }
    }
    
    return EFI_SUCCESS;
}

/**
    Get Pcie Nvme SecurityProtocol
    
    @param UINT8  Slot
    @param UINT8  PcieNvmeIndex
    @param LEM_HDD_SECURITY_PROTOCOL  **SecurityProtocol
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetPcieNvmeSecurityProtocol(
    IN   UINT8  Slot,
    IN   UINT8  PcieNvmeIndex,
    IN  OUT  LEM_HDD_SECURITY_PROTOCOL  **SecurityProtocol
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    LSPO_PCIE_SLOT_NVME     *PcieNvme = NULL;
    LDR_PCIE_SLOT_NVME      *LdrPcieSlotNvme = NULL;
    
    
    if(gLemSataPortOverride2Protocol == NULL) return EFI_NOT_READY;
    
    Status = gLemSataPortOverride2Protocol->ReadPcieNvme(gLemSataPortOverride2Protocol, Slot, PcieNvmeIndex, &PcieNvme);
    if(!EFI_ERROR(Status))
    {
        LdrPcieSlotNvme = (LDR_PCIE_SLOT_NVME *)PcieNvme->LdrPcieSlotNvme;
        if(LdrPcieSlotNvme != NULL)
        {
            if(LdrPcieSlotNvme->SecurityProtocol != NULL)
            {
                *SecurityProtocol = LdrPcieSlotNvme->SecurityProtocol;
                
                return EFI_SUCCESS;
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    Get Pcie Nvme IdentifyData
    
    @param UINT8  Slot
    @param UINT8  PcieNvmeIndex
    @param IDENTIFY_CONTROLLER_DATA  **IdentifyData
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetPcieNvmeIdentifyData(
   IN   UINT8  Slot,
   IN   UINT8  PcieNvmeIndex,
   IN  OUT  IDENTIFY_CONTROLLER_DATA  **IdentifyData
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    LSPO_PCIE_SLOT_NVME     *PcieNvme = NULL;
    LDR_PCIE_SLOT_NVME      *LdrPcieSlotNvme = NULL;
    
    
    if(gLemSataPortOverride2Protocol == NULL) return EFI_NOT_READY;
    
    Status = gLemSataPortOverride2Protocol->ReadPcieNvme(gLemSataPortOverride2Protocol, Slot, PcieNvmeIndex, &PcieNvme);
    if(!EFI_ERROR(Status))
    {
        LdrPcieSlotNvme = (LDR_PCIE_SLOT_NVME *)PcieNvme->LdrPcieSlotNvme;
        if(LdrPcieSlotNvme != NULL)
        {
            if(LdrPcieSlotNvme->IdentifyData != NULL)
            {
                *IdentifyData = LdrPcieSlotNvme->IdentifyData;
                return EFI_SUCCESS;
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    Get Pcie Nvme DevHandle
    
    @param UINT8  Slot
    @param UINT8  PcieNvmeIndex
    @param EFI_HANDLE *Handle
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetPcieNvmeDevHandle(
    IN   UINT8  Slot,
    IN   UINT8  PcieNvmeIndex,
    IN  OUT  EFI_HANDLE *Handle
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    LSPO_PCIE_SLOT_NVME     *PcieNvme = NULL;
    
    
    if(gLemSataPortOverride2Protocol == NULL) return EFI_NOT_READY;
    
    Status = gLemSataPortOverride2Protocol->ReadPcieNvme(gLemSataPortOverride2Protocol, Slot, PcieNvmeIndex, &PcieNvme);
    if(!EFI_ERROR(Status))
    {
        if(PcieNvme->NvmePassthruHandle == NULL) return EFI_NOT_FOUND;
        
        *Handle = PcieNvme->NvmePassthruHandle;
        return EFI_SUCCESS;
    }
    
    return EFI_NOT_FOUND;
}

/**
    Get Pcie Nvme Status
    
    @param EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL *NvmePassThru
    @param UINT32  NamespaceId
    @param LDR_NVME_STATUS  **LdrNvmeStatus
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetPcieNvmeStatus(
    IN   EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL *NvmePassThru,
    IN   UINT32  NamespaceId,
    IN  OUT  LDR_NVME_STATUS  **LdrNvmeStatus
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    LSPO_PCIE_SLOT_NVME     *PcieSlotNvme = NULL;
    LDR_PCIE_SLOT_NVME      *LdrPcieSlotNvme = NULL;
    
    
    if(gLemSataPortOverride2Protocol == NULL) return EFI_NOT_READY;
    
    Status = gLemSataPortOverride2Protocol->ReadPcieNvmeDeviceByPassthru(gLemSataPortOverride2Protocol, NvmePassThru, NamespaceId, &PcieSlotNvme);
    if(!EFI_ERROR(Status))
    {
        LdrPcieSlotNvme = PcieSlotNvme->LdrPcieSlotNvme;
        if(LdrPcieSlotNvme == NULL) return EFI_NOT_FOUND;
        
        *LdrNvmeStatus = &(LdrPcieSlotNvme->LdrNvmeStatus);
        return EFI_SUCCESS;
    }
    
    return EFI_NOT_FOUND;
}

/**
    Get Pcie Nvme SecReceiveBuffer
    
    @param UINT8  Slot
    @param UINT8  PcieNvmeIndex
    @param UINT32  *Signature
    @param VOID  **SecReceiveBuffer
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetPcieNvmeSecReceiveBuffer(
    IN   UINT8  Slot,
    IN   UINT8  PcieNvmeIndex,
    IN  OUT  UINT32  *Signature,
    IN  OUT  VOID  **SecReceiveBuffer
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    LSPO_PCIE_SLOT_NVME     *PcieNvme = NULL;
    LDR_PCIE_SLOT_NVME      *LdrPcieSlotNvme = NULL;
    
    
    if(gLemSataPortOverride2Protocol == NULL) return EFI_NOT_READY;
    
    Status = gLemSataPortOverride2Protocol->ReadPcieNvme(gLemSataPortOverride2Protocol, Slot, PcieNvmeIndex, &PcieNvme);
    if(!EFI_ERROR(Status))
    {
        LdrPcieSlotNvme = (LDR_PCIE_SLOT_NVME *)PcieNvme->LdrPcieSlotNvme;
        if(LdrPcieSlotNvme != NULL)
        {
            if(LdrPcieSlotNvme->SecReceiveBuffer != NULL)
            {
                *Signature = LdrPcieSlotNvme->Signature;
                *SecReceiveBuffer = LdrPcieSlotNvme->SecReceiveBuffer;
                return EFI_SUCCESS;
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    Get Nvme SecurityProtocol
    
    @param UINT8  NvmeIndex
    @param LEM_HDD_SECURITY_PROTOCOL  **SecurityProtocol
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetNvmeSecurityProtocol(
    IN   UINT8  NvmeIndex,
    IN  OUT  LEM_HDD_SECURITY_PROTOCOL  **SecurityProtocol
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    LSPO_PCIE_SLOT_NVME     *PcieNvme = NULL;
    LDR_PCIE_SLOT_NVME      *LdrPcieSlotNvme = NULL;
    
    
    if(gLemSataPortOverride2Protocol == NULL) return EFI_NOT_READY;
    
    Status = gLemSataPortOverride2Protocol->ReadNvme(gLemSataPortOverride2Protocol, NvmeIndex, &PcieNvme);
    if(!EFI_ERROR(Status))
    {
        LdrPcieSlotNvme = (LDR_PCIE_SLOT_NVME *)PcieNvme->LdrPcieSlotNvme;
        if(LdrPcieSlotNvme != NULL)
        {
            if(LdrPcieSlotNvme->SecurityProtocol != NULL)
            {
                *SecurityProtocol = LdrPcieSlotNvme->SecurityProtocol;
                
                return EFI_SUCCESS;
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    Get Nvme IdentifyData
    
    @param UINT8  NvmeIndex
    @param IDENTIFY_CONTROLLER_DATA  **IdentifyData
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetNvmeIdentifyData(
   IN   UINT8  NvmeIndex,
   IN  OUT  IDENTIFY_CONTROLLER_DATA  **IdentifyData
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    LSPO_PCIE_SLOT_NVME     *PcieNvme = NULL;
    LDR_PCIE_SLOT_NVME      *LdrPcieSlotNvme = NULL;
    
    
    if(gLemSataPortOverride2Protocol == NULL) return EFI_NOT_READY;
    
    Status = gLemSataPortOverride2Protocol->ReadNvme(gLemSataPortOverride2Protocol, NvmeIndex, &PcieNvme);
    if(!EFI_ERROR(Status))
    {
        LdrPcieSlotNvme = (LDR_PCIE_SLOT_NVME *)PcieNvme->LdrPcieSlotNvme;
        if(LdrPcieSlotNvme != NULL)
        {
            if(LdrPcieSlotNvme->IdentifyData != NULL)
            {
                *IdentifyData = LdrPcieSlotNvme->IdentifyData;
//                pBS->CopyMem(IdentifyData, LdrPcieSlotNvme->IdentifyData, sizeof(IDENTIFY_CONTROLLER_DATA));
                return EFI_SUCCESS;
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    Get Nvme DevHandle
    
    @param UINT8  NvmeIndex
    @param EFI_HANDLE *Handle
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetNvmeDevHandle(
    IN   UINT8  NvmeIndex,
    IN  OUT  EFI_HANDLE *Handle
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    LSPO_PCIE_SLOT_NVME     *PcieNvme = NULL;
    
    
    if(gLemSataPortOverride2Protocol == NULL) return EFI_NOT_READY;
    
    Status = gLemSataPortOverride2Protocol->ReadNvme(gLemSataPortOverride2Protocol, NvmeIndex, &PcieNvme);
    if(!EFI_ERROR(Status))
    {
        if(PcieNvme->NvmePassthruHandle == NULL) return EFI_NOT_FOUND;
        
        *Handle = PcieNvme->NvmePassthruHandle;
        return EFI_SUCCESS;
    }
    
    return EFI_NOT_FOUND;
}

/**
    Get Nvme SecReceiveBuffer
    
    @param UINT8  NvmeIndex
    @param UINT32  *Signature,
    @param VOID **SecReceiveBuffer
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetNvmeSecReceiveBuffer(
    IN   UINT8  NvmeIndex,
    IN  OUT  UINT32  *Signature,
    IN  OUT  VOID **SecReceiveBuffer
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    LSPO_PCIE_SLOT_NVME     *PcieNvme = NULL;
    LDR_PCIE_SLOT_NVME      *LdrPcieSlotNvme = NULL;
    
    
    if(gLemSataPortOverride2Protocol == NULL) return EFI_NOT_READY;
    
    Status = gLemSataPortOverride2Protocol->ReadNvme(gLemSataPortOverride2Protocol, NvmeIndex, &PcieNvme);
    if(!EFI_ERROR(Status))
    {
        LdrPcieSlotNvme = (LDR_PCIE_SLOT_NVME *)PcieNvme->LdrPcieSlotNvme;
        if(LdrPcieSlotNvme != NULL)
        {
            if(LdrPcieSlotNvme->SecReceiveBuffer != NULL)
            {
                *Signature = LdrPcieSlotNvme->Signature;
                *SecReceiveBuffer = LdrPcieSlotNvme->SecReceiveBuffer;
                return EFI_SUCCESS;
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    Locate LEMSataPortOverride2Protocol
    
    @param EFI_EVENT    Event
    @param VOID         *Context
    
    @retval EFI_STATUS
    
**/
VOID
LocateLEMSataPortOverride2Protocol(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    if(Event) pBS->CloseEvent(Event);
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, (VOID **)&gLemSataPortOverride2Protocol);
    LEM_DEBUG (( DEBUG_INFO, "[LDR] LocateLEMSataPortOverride2Protocol, Locate LEMSataPortOverride2 = %r \n",Status));
    
    return;
}

/**
    Install DiskRelated2Protocol
    
    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
InstallDiskRelated2Protocol(
){
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_HANDLE                      gHandle = NULL;
    UINT8                           i = 0;
    LEM_DISK_RELATED2_PROTOCOL      *gLemDiskRelated2Portocol = NULL;
    EFI_EVENT                       Event;
    VOID                            *Registration;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LDR] InstallDiskRelated2Protocol entry \n"));
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &gLemSataPortOverride2Protocol);
    LEM_DEBUG (( DEBUG_INFO, "[LDR] Locate LEMSataPortOverride2 = %r \n",Status));
    if(EFI_ERROR(Status))
    {
        Status = RegisterProtocolCallback(
                     &gEfiLEMSataPortOverride2ProtocolGuid,
                     LocateLEMSataPortOverride2Protocol,
                     NULL, &Event, &Registration
                 );
    }
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_DISK_RELATED2_PROTOCOL), &gLemDiskRelated2Portocol);
    if(!EFI_ERROR(Status))
    {
        gLemDiskRelated2Portocol->GetNvmePassThruByHddSecEndHandle  = GetNvmePassThruByHddSecEndHandle;
        gLemDiskRelated2Portocol->GetPcieNvmeSecurityProtocol       = GetPcieNvmeSecurityProtocol;
        gLemDiskRelated2Portocol->GetPcieNvmeIdentifyData           = GetPcieNvmeIdentifyData;
        gLemDiskRelated2Portocol->GetPcieNvmeDevHandle              = GetPcieNvmeDevHandle;
        gLemDiskRelated2Portocol->GetPcieNvmeStatus                 = GetPcieNvmeStatus;
        gLemDiskRelated2Portocol->GetPcieNvmeSecReceiveBuffer       = GetPcieNvmeSecReceiveBuffer;
        gLemDiskRelated2Portocol->GetNvmeSecurityProtocol           = GetNvmeSecurityProtocol;
        gLemDiskRelated2Portocol->GetNvmeIdentifyData               = GetNvmeIdentifyData;
        gLemDiskRelated2Portocol->GetNvmeDevHandle                  = GetNvmeDevHandle;
        gLemDiskRelated2Portocol->GetNvmeSecReceiveBuffer           = GetNvmeSecReceiveBuffer;
        
        Status = pBS->InstallProtocolInterface (
                        &gHandle,
                        &gEfiLEMDiskRelated2ProtocolGuid, 
                        EFI_NATIVE_INTERFACE,
                        gLemDiskRelated2Portocol
                        );
        
        LEM_DEBUG (( DEBUG_INFO, "[LDR] Install LEMDiskRelated2Protocol = %r \n",Status));
    }
    
    return Status;
}

/**
    LEMDiskRelatedProtocolNullEntry
    
    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMDiskRelatedProtocolNullEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    InstallDiskRelatedProtocolNull();
    InstallDiskRelated2Protocol();
    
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
