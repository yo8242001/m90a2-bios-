//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file PcieErrorLog.c
    Provide functions to register and handle PcieErrorLog
    functionality.

**/
#define ELOG_PROTOCOL   0

#include <Token.h>
#include <AmiDxeLib.h>

#include <Sb.h>
#include <AmiSetupVariable.h>
#include <Protocol/SmmBase2.h>
#include <Protocol/SmmSwDispatch2.h>
#include <Protocol/SmbiosElogSupport.h>
#include <Protocol/SbSmiProtocol.h>
#include <Protocol/PchTcoSmiDispatch.h>
#include <Library/PchCycleDecodingLib.h>
#include <Library/AmiChipsetIoLib.h>
#include <Library/AmiSbMiscLib.h>
#include <Library/AmiRtErrorLoggingLib.h>
#include <Library/SbCspLib.h>
#include <Pci.h>
#include <PciE.h>
#include <AmiModulePkg/RtErrorLogging/RtErrorLoggingLib.h>
#include <Library/PchCycleDecodingLib.h>

#ifndef CMOS_ADDR_PORT
#define CMOS_ADDR_PORT 0x70
#endif
#ifndef CMOS_IO_STD_INDEX
#define CMOS_IO_STD_INDEX 0x74
#endif

EFI_SMM_BASE2_PROTOCOL                  *pSmmBase2;
EFI_SMM_SYSTEM_TABLE2                   *pSmst2;
PCH_TCO_SMI_DISPATCH_PROTOCOL           *mPchTcoSmiDispatchProtocol;
EFI_SMM_SW_DISPATCH2_PROTOCOL           *SwDispatch;
static SETUP_DATA                       gSetupData = {0};
EFI_SMM_SW_REGISTER_CONTEXT             SbErrorLogS3PatchContext = {SW_SMI_SB_EL_S3};

EFI_STATUS
EFIAPI
SbPcieErrorLogRegister(
    IN EFI_SB_PCIE_ERROR_LOG_DISPATCH_PROTOCOL   *This,
    IN EFI_SB_PCIE_ERROR_LOG_DISPATCH            Function,
    OUT EFI_HANDLE                  *Handle
);

EFI_STATUS
EFIAPI
SbPcieErrorLogUnregister(
    IN EFI_SB_PCIE_ERROR_LOG_DISPATCH_PROTOCOL   *This,
    IN EFI_HANDLE                   Handle
);

EFI_SB_PCIE_ERROR_LOG_DISPATCH_PROTOCOL gEfiSbPcieErrorLogDispatchProtocol = {
    SbPcieErrorLogRegister,
    SbPcieErrorLogUnregister
};

SB_PCIE_ERROR_LOG_DISPATCH_LINK         *gSbPcieErrorLogDispatchHead = 0, *gSbPcieErrorLogDispatchTail = 0;

UINT32 SBPcieBridge[] = 
{
  {(UINT32)SB_PCIERP00_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP01_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP02_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP03_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP04_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP05_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP06_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP07_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP08_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP09_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP10_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP11_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP12_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP13_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP14_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP15_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP16_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP17_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP18_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP19_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP20_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP21_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP22_MMIO_REG(PCI_VID)},
  {(UINT32)SB_PCIERP23_MMIO_REG(PCI_VID)},
  {0xFFFFFFFF}
};

/**
    Create and add link to specified list.

    @param Size - The size of the Link
    @param Head - Pointer to the head of the Link
    @param Tail - Pointer to the tail of the Link

    @retval VOID Pointer

    @note  Here is the control flow of this function:
              1. Allocate Link in Smm Pool.
              2. Add Link to end.
              3. Return Link address.

**/

VOID * 
AddLink(
    IN UINT32       Size,
    IN VOID         **Head,
    IN VOID         **Tail
)
{
    VOID *Link;

    if (pSmst2->SmmAllocatePool(EfiRuntimeServicesData, Size, (VOID**)&Link) != EFI_SUCCESS) return 0;

    ((GENERIC_LINK*)Link)->Link = 0;
    if (!*Head) {
        *Head = *Tail = Link;
    } else {
        ((GENERIC_LINK*)*Tail)->Link = Link;
        *Tail = Link;
    }

    return Link;
}

/**
    Remove link from specified list.

    @param Handle - EFI Handle
    @param Head - Pointer to the head of the Link
    @param Tail - Pointer to the tail of the Link

    @retval BOOLEAN
            TRUE if link was removed. FALSE if link not in the list.

    @note  Here is the control flow of this function:
              1. Search link list for Link.
              2. Remove link from list.
              3. Free link.

**/

BOOLEAN
RemoveLink(
    IN EFI_HANDLE   Handle,
    IN VOID         **Head,
    IN VOID         **Tail
)
{
    GENERIC_LINK *PrevLink,*Link;

    PrevLink = *Head;

    // Is link first. Link address is the same as the Handle. 
    if (((GENERIC_LINK*)*Head) == Handle) {
        if (PrevLink == *Tail) *Tail = 0; // If Tail = Head, then 0.
        *Head = PrevLink->Link;
        pSmst2->SmmFreePool(PrevLink);
        return TRUE;
    }

    // Find Link.
    for (Link=PrevLink->Link; Link; PrevLink=Link, Link=Link->Link) {
        if (Link == Handle) {   // Link address is the same as the Handle.
            if (Link == *Tail) *Tail = PrevLink;
            PrevLink->Link = Link->Link;
            pSmst2->SmmFreePool(Link);
            return TRUE;
        }
    }

    return FALSE;
}

/**
    Register a Link on SbPcieErrorLog enable SMI.

    @param This - Pointer to Sb Pcie Error Log protocol
    @param Function - A function to be dispatched.
    @param Handle - Pointer to EFI Handle

    @retval EFI Handle & EFI_STATUS

    @note  Here is the control flow of this function:
              1. Verify if Context if valid. If invalid,
                 return EFI_INVALID_PARAMETER.
              2. Allocate structure and add to link list.
              3. Fill link.
              4. Enable SMI Source.

**/

EFI_STATUS
EFIAPI
SbPcieErrorLogRegister(
    IN EFI_SB_PCIE_ERROR_LOG_DISPATCH_PROTOCOL   *This,
    IN EFI_SB_PCIE_ERROR_LOG_DISPATCH            Function,
    OUT EFI_HANDLE                  *Handle
)
{
    SB_PCIE_ERROR_LOG_DISPATCH_LINK *NewLink;

    NewLink = AddLink( sizeof(SB_PCIE_ERROR_LOG_DISPATCH_LINK), \
                       &gSbPcieErrorLogDispatchHead, \
                       &gSbPcieErrorLogDispatchTail );
    if (!NewLink) return EFI_OUT_OF_RESOURCES;

    NewLink->Function = Function;
    *Handle = NewLink;

    return EFI_SUCCESS;
}

/**
    Unregister a Link on SbPcieErrorLog enable SMI.

    @param This - Pointer to Sb Pcie Error Log protocol
    @param Handle - EFI Handle

    @retval EFI_STATUS

    @note  Here is the control flow of this function:
              1. Remove link. If no link, return EFI_INVALID_PARAMETER.
              2. Disable SMI Source if no other handlers using source.
              3. Return EFI_SUCCESS.

**/

EFI_STATUS
EFIAPI
SbPcieErrorLogUnregister(
    IN EFI_SB_PCIE_ERROR_LOG_DISPATCH_PROTOCOL   *This,
    IN EFI_HANDLE                   Handle
)
{
    if (!RemoveLink(Handle, &gSbPcieErrorLogDispatchHead, &gSbPcieErrorLogDispatchTail))
        return EFI_INVALID_PARAMETER;
    return EFI_SUCCESS;
}

/**
    South bridge error logging handler.
  
    @param DispatchHandle   The unique handle assigned to this handler by SmiHandlerRegister().

    @retval VOID

**/

VOID
EFIAPI
SBErrLogHandler(
    IN EFI_HANDLE   DispatchHandle
)
{
    SB_PCIE_ERROR_LOG_DISPATCH_LINK     *Link;
    SB_PCIE_ERR                         ErrorInfo;
    UINT8                               Index;
    UINT8                               CapPtr;
    UINT16                              PciStatus;
    UINT16                              PcieStatus;
    UINT16                              DeviceStatus;
    UINT32                              DevBaseAddr;
    UINT32                              Data32;
    BOOLEAN                             SbPcieErrorFlag = FALSE;
    UINT32                              RootErrorStatus;
    static  UINT32                      ErrorSourceId = 0;
    UINT16                              TcoBase;
  
    for (Index = 0; SBPcieBridge[Index] != 0xFFFFFFFF; Index++) {
        DevBaseAddr = SBPcieBridge[Index];
        MemSet( &ErrorInfo, sizeof(SB_PCIE_ERR), 0);
        if (READ_MEM32(DevBaseAddr) == 0xFFFFFFFF) {
            continue;
        }

        PciStatus  = READ_MEM16(DevBaseAddr + PCI_STS);
        PcieStatus = READ_MEM16(DevBaseAddr + PCI_SECSTATUS);

        CapPtr = SbFindCapPtr(DevBaseAddr, PCI_CAP_ID_PCIEXP);
        if (CapPtr != 0) {
            DeviceStatus = READ_MEM16(DevBaseAddr + CapPtr + PCIE_DEV_STA_OFFSET);
        }

        if ((PciStatus & (BIT8 | BIT15)) || (PcieStatus & (BIT8 | BIT15))) {
            ErrorInfo.ParityError = TRUE;
        } else {
            ErrorInfo.ParityError = FALSE;
        }

        if ((PciStatus & BIT14) || (PcieStatus & BIT14)) {
            ErrorInfo.SystemError = TRUE;
        } else {
            ErrorInfo.SystemError = FALSE;
        }
    
        RootErrorStatus = READ_MEM32(DevBaseAddr + 0x130);

        if ((ErrorInfo.ParityError) || (ErrorInfo.SystemError) || (RootErrorStatus & 0x7F)) {
            DEBUG((EFI_D_ERROR, "ParityError = %x\n", ErrorInfo.ParityError));
            DEBUG((EFI_D_ERROR, "SystemError = %x\n", ErrorInfo.SystemError));
            SbPcieErrorFlag = TRUE;
            ErrorInfo.PcieAddress = DevBaseAddr;
            ErrorInfo.Bus = (DevBaseAddr >> 20) & ((UINT8)((PCIEX_LENGTH >> 20) - 1));
            ErrorInfo.Dev = (DevBaseAddr >> 15) & 0x1F;
            ErrorInfo.Fun = (DevBaseAddr >> 12) & 0x07;
            ErrorInfo.VendorId   = READ_MEM16(DevBaseAddr + PCI_VID);
            ErrorInfo.DeviceId   = READ_MEM16(DevBaseAddr + PCI_DID);
            ErrorInfo.PciCommand = READ_MEM16(DevBaseAddr + PCI_CMD);
            ErrorInfo.PciCCode   = READ_MEM16(DevBaseAddr + PCI_SCC);
            ErrorInfo.BridgeControl = READ_MEM16(DevBaseAddr + PCI_BRIDGE_CNTL);
            ErrorInfo.Version  = READ_MEM8(DevBaseAddr + CapPtr + PCIE_CAP_OFFSET) & 0x0F;
            ErrorInfo.PortType   = (UINT32)((READ_MEM8(DevBaseAddr + CapPtr + PCIE_CAP_OFFSET) & 0xF0) >> 4);

            if (CapPtr != 0) {
                ErrorInfo.Correctable = (DeviceStatus & BIT0)? TRUE : FALSE;
                ErrorInfo.NonFatal = (DeviceStatus & BIT1)? TRUE : FALSE;
                ErrorInfo.Fatal = (DeviceStatus & BIT2)? TRUE : FALSE;
            }
    
            // Check Root Error Status
    
            // BIT6
            // Fatal Error Message Received (FEMR): Set when one or more Fatal Uncorrectable 
            // Error Messages have been received.
            // BIT5
            // Non-Fatal Error Messages Received (NFEMR): Set when one or more Non-Fatal 
            // Uncorrectable error messages have been received
            // BIT4
            // First Uncorrectable Fatal (FUF): Set when the first Uncorrectable Error message 
            // received is for a fatal error.
            // BIT3
            // Multiple ERR_FATAL/NONFATAL Received (MENR): Set when either a fatal or a 
            // non-fatal error is received and the ENR bit is already set.
            // BIT2
            // ERR_FATAL/NONFATAL Received (ENR): Set when either a fatal or a non-fatal 
            // error message is received.
            // BIT1
            // Multiple ERR_COR Received (MCR): Set when a correctable error message is 
            // received and the CR bit is already set.
            // BIT0
            // ERR_COR Received (CR): Set when a correctable error message is received.
    
            if (RootErrorStatus & 0x3) {
                ErrorInfo.Correctable = TRUE;
            }
    
            if (RootErrorStatus & 0x30) {
                ErrorInfo.NonFatal = TRUE;
            }
    
            if (RootErrorStatus & 0x40) {
                ErrorInfo.Fatal = TRUE;
            }
    
            DEBUG((EFI_D_ERROR, "Correctable = %x\n", ErrorInfo.Correctable));
            DEBUG((EFI_D_ERROR, "   NonFatal = %x\n", ErrorInfo.NonFatal));
            DEBUG((EFI_D_ERROR, "      Fatal = %x\n", ErrorInfo.Fatal));

            for ( Link = gSbPcieErrorLogDispatchHead; Link; Link = Link->Link ) {
                Link->Function(Link, ErrorInfo);
            }
    
            // Clear Error status
            ClearPciErrorsInDevice(ErrorInfo.Bus, ErrorInfo.Dev, ErrorInfo.Fun, NULL);
            WRITE_MEM32(DevBaseAddr + 0x130, RootErrorStatus);

#if defined SB_ELOG_GENERATE_NMI_NOW_SUPPORT && SB_ELOG_GENERATE_NMI_NOW_SUPPORT == 1
            if (!ErrorInfo.Correctable) {
                ElogGenerateNmiNow();
            }
#endif 

        } // if ((ErrorInfo.ParityError) || (ErrorInfo.SystemError))
    }

    // Clear SERR#_NMI_STS & NMI2SMI_STS by set Port 61h[2] = 1 then set it to 0.
    SET_IO8(R_PCH_IO_NMI_SC, B_PCH_IO_NMI_SC_PCI_SERR_EN);
    RESET_IO8(R_PCH_IO_NMI_SC, B_PCH_IO_NMI_SC_PCI_SERR_EN);
  
    if (!SbPcieErrorFlag) { // no PCIE error happen from SB
        if (GetNbPcieContext(&ErrorSourceId) == 0) { //no PCIE error happen from NB
            PchTcoBaseGet (&TcoBase);
			Data32 = READ_IO32(TcoBase + R_TCO_IO_TCO1_STS);
            // This is normal NMI. Trigger NMI!
            if (Data32 & B_TCO_IO_TCO1_STS_NMI2SMI) {
                ElogGenerateNmiNow();
            }
        }
    }
}

/**
    Initialize SB SMI Logic Handler.
    This handler should be performed in ready to boot and S3 resume.
    
    @param DispatchHandle   The unique handle assigned to this handler by SmiHandlerRegister().
    @param Context          Points to an optional handler context which was specified when the
                            handler was registered.
    @param CommBuffer       A pointer to a collection of data in memory that will
                            be conveyed from a non-SMM environment into an SMM environment.
    @param CommBufferSize   The size of the CommBuffer.

    @retval EFI_SUCCESS Command is handled successfully.

**/

EFI_STATUS
EFIAPI
InitSbSmiLogicHandler(
    IN EFI_HANDLE       DispatchHandle,
    IN CONST VOID       *DispatchContext OPTIONAL,
    IN OUT VOID         *CommBuffer OPTIONAL,
    IN OUT UINTN        *CommBufferSize OPTIONAL
)
{
  UINT32        Buffer32;
  UINT16        TcoBase;

  PchTcoBaseGet (&TcoBase);
  
  //
  //Every SERR (System Errors) will generate NMI. So route NMI as a SMI to handle Errors
  //Steps to route NMI as a SMI
  //Enable NMI2SMI_EN bit in TCO1 Control Register
  //UnMask NMI Enable bit in NMI Enable (and Real Time Clock Index) Register
  //

  // Set NMI2SMI_EN = '1b', TCO_BASE + 08h[9]
  //SET_IO16_PM(TCO1_CNT_OFFSET, BIT09);
  SET_IO16(TcoBase + R_TCO_IO_TCO1_CNT, BIT09);

  // Enable NMI by setting I/O Port 70h[7] = '0b'
  WRITE_IO8(CMOS_ADDR_PORT, READ_IO8(CMOS_IO_STD_INDEX));

  //
  // Clear all Spurious Sources of the SMI.
  //  
  Buffer32 = READ_IO32_PM(R_ACPI_IO_SMI_STS);
  WRITE_IO32_PM(R_ACPI_IO_SMI_STS, Buffer32);

  //Buffer32 = READ_IO32_PM(TCO1_STS_OFFSET);
  Buffer32 = READ_IO32(TcoBase + R_TCO_IO_TCO1_STS);
  //WRITE_IO32_PM(TCO1_STS_OFFSET, Buffer32);
  WRITE_IO32(TcoBase + R_TCO_IO_TCO1_STS, Buffer32);

  // Disable and clear SERR# NMIs
  SET_IO8(R_PCH_IO_NMI_SC, BIT02);

  // Enable SERR# NMIs
  RESET_IO8(R_PCH_IO_NMI_SC, BIT02);

  return EFI_SUCCESS;
}

/**
    This function is called from SMM during SMM registration.
     
    @param ImageHandle Handle for this FFS image
    @param SystemTable Pointer to the system table

    @retval EFI_STATUS

**/
EFI_STATUS InSmmFunction(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    EFI_STATUS     Status;
    EFI_HANDLE     Handle = NULL;
    EFI_HANDLE     DummyHandle = NULL;
    UINTN          Size = sizeof(SETUP_DATA);
    EFI_GUID       SetupGuid = SETUP_GUID;

    Status = InitAmiSmmLib( ImageHandle, SystemTable );
    if (EFI_ERROR(Status)) return Status;
    
    Status = pSmmBase2->GetSmstLocation( pSmmBase2, &pSmst2);
    if (EFI_ERROR(Status)) return Status;
    
    Status = pSmst2->SmmLocateProtocol( &gEfiSmmSwDispatch2ProtocolGuid, \
                                         NULL, \
                                         (VOID **)&SwDispatch );
    if (EFI_ERROR(Status)) return Status;
    
    Status = pSmst2->SmmLocateProtocol ( &gPchTcoSmiDispatchProtocolGuid, \
                                         NULL, \
                                         (VOID **) &mPchTcoSmiDispatchProtocol);
    if (EFI_ERROR(Status)) return Status;    

    Status = pRS->GetVariable ( L"Setup", \
                                &SetupGuid, \
                                NULL,\
                                &Size, \
                                &gSetupData );

    if (!EFI_ERROR (Status)) {
      if (gSetupData.RtSystemEnable) {
        if(gSetupData.RtPciErrorEnable) {
          Status = SwDispatch->Register( SwDispatch, \
                                         InitSbSmiLogicHandler, \
                                         &SbErrorLogS3PatchContext, \
                                         &Handle );
          if (EFI_ERROR(Status)) return Status;
#if SB_PCIE_ERROR_LOG_SUPPORT
          Status = mPchTcoSmiDispatchProtocol->NmiRegister( mPchTcoSmiDispatchProtocol, \
                                                            SBErrLogHandler, \
                                                            &Handle );
          ASSERT_EFI_ERROR (Status);
#endif
        }
        Status = pSmst2->SmmInstallProtocolInterface( &DummyHandle, \
                                                      &gSbPcieErrorLogDispatchProtocolGuid, \
                                                      EFI_NATIVE_INTERFACE, \
                                                      &gEfiSbPcieErrorLogDispatchProtocol );
      }
    }

    return Status;
}

/**
    This function is the entry point for the PcieErrorLog driver.
        
    @param ImageHandle Handle for this FFS image
    @param SystemTable Pointer to the system table

    @retval EFI_STATUS

**/

EFI_STATUS
EFIAPI
PcieErrorLogEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS    Status;

    InitAmiLib(ImageHandle, SystemTable);

    Status = pBS->LocateProtocol(&gEfiSmmBase2ProtocolGuid, NULL, (VOID **)&pSmmBase2);
    
    if (EFI_ERROR(Status)) {
        return Status;
    }

    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
}

