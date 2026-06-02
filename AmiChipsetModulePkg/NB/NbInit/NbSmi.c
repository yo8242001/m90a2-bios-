//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file NbSmi.c
    This file contains code for all North Bridge SMI events

**/

//----------------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------------
#include <Token.h>
#include <AmiDxeLib.h>
#include <IndustryStandard/Pci.h>
#include <Protocol/SmmSwDispatch2.h>
#include <Protocol/SmmSxDispatch2.h>
#include <Protocol/SmmCpu.h>
#include <Protocol/NBPlatformData.h>
#include <Nb.h>
#include <NbCspLib.h>
#include "NbSmi.h"
#include <Register/SaRegsHostBridge.h>
#include <AmiIgdRegs.h>
#include <SetupVariable.h>
#include <Library/CpuPlatformLib.h>

#ifdef AMI_CRB_EC_SUPPORT_FLAG
#include <PlatformBoardId.h>
#endif

#if NB_ERROR_LOG_SUPPORT
#include <Protocol/PchTcoSmiDispatch.h>
#include <Protocol/NbSmiProtocol.h>
#include <Pci.h>
#include <PciE.h>
#include <McAddress.h>
#include <AmiPchRegsPmc.h>
#include <Library/AmiNbMiscLib.h>
#include <Library/SbCspLib.h>
#include <AmiModulePkg/RtErrorLogging/RtErrorLoggingLib.h>
#include <Library/AmiRtErrorLoggingLib.h>
#include <Register/CpuPcieRegs.h>
#endif
//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)

//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
// Variable Declaration(s)
static BOOLEAN          gEccErrHandleEnable   = FALSE;
static BOOLEAN          gPegErrHandleEnable   = FALSE;
//
// IGFX DDI Selection.
//
static UINT8            gDDISelection = 0;

NB_ASL_BUFFER           *gNbAslBufPtr         = NULL;
SA_SETUP                *gSaSetup             = NULL;
EFI_SMM_CPU_PROTOCOL    *gSmmCpu              = NULL;

// GUID Definition(s)

// Protocol Definition(s)

// External Declaration(s)

// Function Definition(s)
//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
// Variable Declaration(s)
#if NB_ERROR_LOG_SUPPORT
static SETUP_DATA           gSetupData;

NB_ERROR_LOG_DISPATCH_LINK  *gNbErrorLogDispatchHead = 0;
NB_ERROR_LOG_DISPATCH_LINK  *gNbErrorLogDispatchTail = 0;

EFI_STATUS
EFIAPI
NbErrorLogRegister(
    IN EFI_NB_ERROR_LOG_DISPATCH_PROTOCOL   *This,
    IN EFI_NB_ERROR_LOG_DISPATCH            Function,
    OUT EFI_HANDLE                          *Handle
);

EFI_STATUS
EFIAPI
NbErrorLogUnregister(
    IN EFI_NB_ERROR_LOG_DISPATCH_PROTOCOL   *This,
    IN EFI_HANDLE                           Handle
);

EFI_NB_ERROR_LOG_DISPATCH_PROTOCOL gEfiNbErrorLogDispatchProtocol = \
                                   {NbErrorLogRegister, NbErrorLogUnregister};

UINT32        gDevBaseAddr = 0;

#if NB_ECC_ERROR_LOG_SUPPORT
EFI_STATUS NBEccErrLogHandle(VOID);
#define MCSCHEDS_CR_ECCERRLOG0_REG      (0x00004C48)
#define MCSCHEDS_CR_ECCERRLOG1_REG      (0x00004C4C)
#define MCHBAR_CH0_CR_ECCERRLOG0_REG    (0x00004048)
#define MCHBAR_CH0_CR_ECCERRLOG1_REG    (0x0000404C)
#define MCHBAR_CH1_CR_ECCERRLOG0_REG    (0x00004448)
#define MCHBAR_CH1_CR_ECCERRLOG1_REG    (0x0000444C)
#define MCHBAR_CH0_CR_ECC_DFT_REG       (0x00004034)
#define MCHBAR_CH1_CR_ECC_DFT_REG       (0x00004434)
#endif // End of NB_ECC_ERROR_LOG_SUPPORT

#endif // End of NB_ERROR_LOG_SUPPORT

#if NB_ERROR_LOG_SUPPORT
/**
    Create and add link to specified list.

    @param Size
    @param Head
    @param Tail

    @retval VOID Pointer

    @note  Here is the control flow of this function:
              1. Allocate Link in Smm Pool.
              2. Add Link to end.
              3. Return Link address.

**/

VOID * AddLink (
    IN UINT32       Size,
    IN VOID         **Head,
    IN VOID         **Tail )
{
    VOID *Link;

    if (pSmst->SmmAllocatePool(EfiRuntimeServicesData, Size, (VOID**)&Link) != EFI_SUCCESS) return 0;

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

    @param Handle EFI Handle
    @param Head
    @param Tail

    @retval BOOLEAN
        TRUE if link was removed. FALSE if link not in the list.

    @note  Here is the control flow of this function:
              1. Search link list for Link.
              2. Remove link from list.
              3. Free link.

**/

BOOLEAN RemoveLink (
    IN EFI_HANDLE   Handle,
    IN VOID         **Head,
    IN VOID         **Tail )
{
    GENERIC_LINK *PrevLink,*Link;

    PrevLink = *Head;

    // Is link first. Link address is the same as the Handle.
    if (((GENERIC_LINK*)*Head) == Handle) {
        if (PrevLink == *Tail) *Tail = 0; // If Tail = Head, then 0.
        *Head = PrevLink->Link;
        pSmst->SmmFreePool(PrevLink);
        return TRUE;
    }

    // Find Link.
    for (Link=PrevLink->Link; Link; PrevLink=Link, Link=Link->Link) {
        if (Link == Handle) {   // Link address is the same as the Handle.
            if (Link == *Tail) *Tail = PrevLink;
            PrevLink->Link = Link->Link;
            pSmst->SmmFreePool(Link);
            return TRUE;
        }
    }

    return FALSE;
}

/**
    Register a Link on NbErrorLog enable SMI.

    @param This
    @param Function
    @param Context


    @retval Handle -
        EFI_STATUS

    @note  Here is the control flow of this function:
              1. Verify if Context if valid. If invalid,
                 return EFI_INVALID_PARAMETER.
              2. Allocate structure and add to link list.
              3. Fill link.
              4. Enable Smi Source.

**/

EFI_STATUS
EFIAPI
NbErrorLogRegister(
    IN EFI_NB_ERROR_LOG_DISPATCH_PROTOCOL   *This,
    IN EFI_NB_ERROR_LOG_DISPATCH            Function,
    OUT EFI_HANDLE                          *Handle
)
{
    NB_ERROR_LOG_DISPATCH_LINK *NewLink;

    NewLink = AddLink( sizeof(NB_ERROR_LOG_DISPATCH_LINK), \
                       &gNbErrorLogDispatchHead, \
                       &gNbErrorLogDispatchTail );
    if (!NewLink) return EFI_OUT_OF_RESOURCES;

    NewLink->Function = Function;
    *Handle = NewLink;

#if NB_ECC_ERROR_LOG_SUPPORT
    if (gSetupData.RtSystemEnable)
    {
      if(gSetupData.RtEccEnable)
      {
        if(((READ_PCI16_NB(ERRSTS_0_0_0_PCI_REG) & (BIT00 | BIT01)) != 0) && gEccErrHandleEnable)
        {
             NBEccErrLogHandle();
        }
      }
    }
#endif

    return EFI_SUCCESS;
}

/**
    Unregister a Link on NbErrorLog enable SMI.

    @param This
    @param Handle

    @retval EFI_STATUS

    @note  Here is the control flow of this function:
              1. Remove link. If no link, return EFI_INVALID_PARAMETER.
              2. Disable SMI Source if no other handlers using source.
              3. Return EFI_SUCCESS.

**/

EFI_STATUS
EFIAPI
NbErrorLogUnregister(
    IN EFI_NB_ERROR_LOG_DISPATCH_PROTOCOL   *This,
    IN EFI_HANDLE                           Handle
)
{
    if (!RemoveLink(Handle, &gNbErrorLogDispatchHead, &gNbErrorLogDispatchTail))
        return EFI_INVALID_PARAMETER;
    return EFI_SUCCESS;
}
#endif
/**
    This is a template NB SMI GetContext for Porting.

    @param VOID

    @retval BOOLEAN

    @note  Here is the control flow of this function:
              1. Check if NB Smi source.
              2. If yes, return TRUE.
              3. If not, return FALSE.
**/

BOOLEAN
GetNbSmiContext (
    VOID
    )
{
    return FALSE;
}

#if NB_ERROR_LOG_SUPPORT
/**
    Init NB PCIE Error devices log.

    @param VOID

    @retval VOID

**/
VOID
NBPcieErrLogHandle(
    VOID
)
{
    NB_ERROR_LOG_DISPATCH_LINK  *Link;
    NB_ERROR_INFO               NbErrorInfo;
    UINT8                       CapPtr;
    UINT16                      PciStatus;
    UINT16                      PcieStatus;
    UINT16                      DeviceStatus;
    UINT32                      RootErrorStatus;

    MemSet((VOID*)&NbErrorInfo, sizeof(NB_ERROR_INFO), 0);

    PciStatus = READ_MEM16(gDevBaseAddr + PCI_STS);
    PcieStatus = READ_MEM16(gDevBaseAddr + PCI_SECSTATUS);
    if (IsCmlCpu ()){
        RootErrorStatus = READ_MEM32(gDevBaseAddr + 0x1F0);
    } else{
        RootErrorStatus = READ_MEM32(gDevBaseAddr + R_PCIE_RES);
    }

    CapPtr = NbFindCapPtr(gDevBaseAddr, PCI_CAP_ID_PCIEXP);
    if (CapPtr != 0) {
        DeviceStatus = READ_MEM16(gDevBaseAddr + CapPtr + PCIE_DEV_STA_OFFSET);
    }
 
    if ((PciStatus & (BIT8 | BIT15)) || (PcieStatus & (BIT8 | BIT15))) {
        NbErrorInfo.PcieErrorInfo.ParityError = TRUE;
    } else {
        NbErrorInfo.PcieErrorInfo.ParityError = FALSE;
    }

    if ((PciStatus & BIT14) || (PcieStatus & BIT14) || ((CapPtr != 0) && (DeviceStatus & 0x7))) {
        NbErrorInfo.PcieErrorInfo.SystemError = TRUE;
    } else {
        NbErrorInfo.PcieErrorInfo.SystemError = FALSE;
    }

    if ((NbErrorInfo.PcieErrorInfo.ParityError) ||
          (NbErrorInfo.PcieErrorInfo.SystemError)||
          (RootErrorStatus & 0x7F)) {
        DEBUG((EFI_D_ERROR, "ParityError = %x\n", NbErrorInfo.PcieErrorInfo.ParityError));
        DEBUG((EFI_D_ERROR, "SystemError = %x\n", NbErrorInfo.PcieErrorInfo.SystemError));
        NbErrorInfo.PcieErrorInfo.Bus = (gDevBaseAddr >> 20) & ((UINT8)((PCIEX_LENGTH >> 20) - 1));
        NbErrorInfo.PcieErrorInfo.Dev = (gDevBaseAddr >> 15) & 0x1F;
        NbErrorInfo.PcieErrorInfo.Fun = (gDevBaseAddr >> 12) & 0x07;
        NbErrorInfo.PcieErrorInfo.VendorId  = READ_MEM16(gDevBaseAddr + PCI_VID);
        NbErrorInfo.PcieErrorInfo.DeviceId  = READ_MEM16(gDevBaseAddr + PCI_DID);
        NbErrorInfo.PcieErrorInfo.PciCommand = READ_MEM16(gDevBaseAddr + PCI_CMD);
        NbErrorInfo.PcieErrorInfo.PciCCode  = READ_MEM16(gDevBaseAddr + PCI_SCC);
        NbErrorInfo.PcieErrorInfo.BridgeControl = READ_MEM16(gDevBaseAddr + PCI_BRIDGE_CNTL);
        NbErrorInfo.PcieErrorInfo.Version  = READ_MEM8(gDevBaseAddr + CapPtr + PCIE_CAP_OFFSET) & 0x0F;
        NbErrorInfo.PcieErrorInfo.PortType  = (UINT32)((READ_MEM8(gDevBaseAddr + CapPtr + PCIE_CAP_OFFSET) & 0xF0) >> 4);

        if (CapPtr != 0) {
            NbErrorInfo.PcieErrorInfo.Correctable = (DeviceStatus & BIT0)? TRUE : FALSE;
            NbErrorInfo.PcieErrorInfo.NonFatal = (DeviceStatus & BIT1)? TRUE : FALSE;
            NbErrorInfo.PcieErrorInfo.Fatal = (DeviceStatus & BIT2)? TRUE : FALSE;
        }
      
        if (RootErrorStatus & 0x3) {
            NbErrorInfo.PcieErrorInfo.Correctable = TRUE;
        }
      
        if (RootErrorStatus & 0x30) {
            NbErrorInfo.PcieErrorInfo.NonFatal = TRUE;
        }
      
        if (RootErrorStatus & 0x40) {
            NbErrorInfo.PcieErrorInfo.Fatal = TRUE;
        }
      
        DEBUG((EFI_D_ERROR, "Correctable = %x\n", NbErrorInfo.PcieErrorInfo.Correctable));
        DEBUG((EFI_D_ERROR, "   NonFatal = %x\n", NbErrorInfo.PcieErrorInfo.NonFatal));
        DEBUG((EFI_D_ERROR, "      Fatal = %x\n", NbErrorInfo.PcieErrorInfo.Fatal));

        NbErrorInfo.ErrorType = NbPcieError; // PCIE Error

        for (Link = gNbErrorLogDispatchHead; Link; Link = Link->Link) {
            Link->Function(Link, NbErrorInfo);
        }

        // Clear Error status
        ClearPciErrorsInDevice(NbErrorInfo.PcieErrorInfo.Bus, NbErrorInfo.PcieErrorInfo.Dev, NbErrorInfo.PcieErrorInfo.Fun, NULL);
        if (IsCmlCpu ()){
            WRITE_MEM32(gDevBaseAddr + 0x1F0, RootErrorStatus);
        } else{
            WRITE_MEM32(gDevBaseAddr + R_PCIE_RES, RootErrorStatus);
        }

        // Clear DMISERR
        WRITE_IO16((TCO_BASE_ADDRESS + 0x04), BIT12);

        // Clear SERR#_NMI_STS & NMI2SMI_STS by set Port 61h[2] = 1 then set it to 0.
        if (NbErrorInfo.PcieErrorInfo.SystemError) {
            SET_IO8(NMI_SC_PORT, BIT02);
            RESET_IO8(NMI_SC_PORT, BIT02);
        }
#if defined PCIE_GENERATE_NMI_NOW && PCIE_GENERATE_NMI_NOW == 1
        if (!NbErrorInfo.PcieErrorInfo.Correctable) {
            ElogGenerateNmiNow();
        }
#endif 
    }
}
#endif

#if NB_ECC_ERROR_LOG_SUPPORT
/**
    The function will check what ECC feature is enable or disable.

    @param N/A

    @retval EFI_SUCCESS ECC feature is support.
    @retval EFI_UNSUPPORTED ECC feature is not support

**/
EFI_STATUS EccEnableFunction(VOID)
{
    if (((READ_MEM32_MCH(R_SA_MCHBAR_MAD_INTRA_CH0_OFFSET) & (BIT12 | BIT13)) != 0) || \
        ((READ_MEM32_MCH(R_SA_MCHBAR_MAD_INTRA_CH1_OFFSET) & (BIT12 | BIT13)) != 0))
    {
        RW_MEM32_MCH(MCHBAR_CH0_CR_ECC_DFT_REG, 0, (BIT14 | BIT16 | BIT17));
        RW_MEM32_MCH(MCHBAR_CH1_CR_ECC_DFT_REG, 0, (BIT14 | BIT16 | BIT17));

        // Disable Error and SCI Commands
        RW_PCI16_NB(ERRCMD_0_0_0_PCI_REG, 0, (BIT00 | BIT01));
        RW_PCI16_NB(SCICMD_0_0_0_PCI_REG, 0, (BIT00 | BIT01));

        // Enable SMI Command
//        RW_PCI16_NB(UNCORE_CR_ERRSTS_0_0_0_PCI_REG, (BIT00 | BIT01), 0);
        RW_PCI16_NB(SMICMD_0_0_0_PCI_REG, (BIT00 | BIT01), 0);

        return EFI_SUCCESS;
    }

    return EFI_UNSUPPORTED;
}
/**
    The function will check ECC error event.

    @param N/A

    @retval EFI_SUCCESS ECC error event generated.
    @retval Other No ECC error event

**/

BOOLEAN GetNbEccContext(VOID)
{
    if (gEccErrHandleEnable)
    {
        if (((READ_PCI16_NB(SMICMD_0_0_0_PCI_REG) & (BIT00 | BIT01)) != 0) && 
            ((READ_PCI16_NB(ERRSTS_0_0_0_PCI_REG) & (BIT00 | BIT01)) != 0))
        {
            return TRUE;
        }
    }

    return FALSE;
}

/**
    This function handles ECC error.

    @param This NB SMI Context pointer

    @retval EFI_SUCCESS ECC error is handled.

**/
EFI_STATUS NBEccErrLogHandle(VOID)
{
    NB_ERROR_INFO                    NbErrorInfo;
    NB_ERROR_LOG_DISPATCH_LINK       *Link;

    MemSet((VOID*)&NbErrorInfo, sizeof(NB_ERROR_INFO), 0);

    if ((READ_MEM32_MCH(MCSCHEDS_CR_ECCERRLOG0_REG) & (BIT00 | BIT01)) != 0)
    {
        NbErrorInfo.EccErrorInfo.EccErrLog0 = READ_MEM32_MCH(MCSCHEDS_CR_ECCERRLOG0_REG);
        NbErrorInfo.EccErrorInfo.EccErrLog1 = READ_MEM32_MCH(MCSCHEDS_CR_ECCERRLOG1_REG);
    }

    // Channel 0
    if ((READ_MEM32_MCH(MCHBAR_CH0_CR_ECCERRLOG0_REG) & (BIT00 | BIT01)) != 0)
    {
        NbErrorInfo.EccErrorInfo.Ch0EccErrLog0 = READ_MEM32_MCH(MCHBAR_CH0_CR_ECCERRLOG0_REG);
        NbErrorInfo.EccErrorInfo.Ch0EccErrLog1 = READ_MEM32_MCH(MCHBAR_CH0_CR_ECCERRLOG1_REG);
        // [28:27] 00 or 01 = DimmNum 0, 10 or 11 = DimmNum 1
        NbErrorInfo.EccErrorInfo.EccErrDimmNum = (READ_MEM32_MCH(MCHBAR_CH0_CR_ECCERRLOG0_REG) & BIT28) ? 1 : 0;
    }

    // Channel 1
    if ((READ_MEM32_MCH(MCHBAR_CH1_CR_ECCERRLOG0_REG) & (BIT00 | BIT01)) != 0)
    {
        NbErrorInfo.EccErrorInfo.Ch1EccErrLog0 = READ_MEM32_MCH(MCHBAR_CH1_CR_ECCERRLOG0_REG);
        NbErrorInfo.EccErrorInfo.Ch1EccErrLog1 = READ_MEM32_MCH(MCHBAR_CH1_CR_ECCERRLOG1_REG);
        // [28:27] 00 or 01 = DimmNum 0, 10 or 11 = DimmNum 1
        NbErrorInfo.EccErrorInfo.EccErrDimmNum = (READ_MEM32_MCH(MCHBAR_CH1_CR_ECCERRLOG0_REG) & BIT28) ? 3 : 2;
    }

    if ((READ_PCI16_NB(ERRSTS_0_0_0_PCI_REG) & BIT00) != 0)
        NbErrorInfo.EccErrorInfo.Correctable = 1;

    if ((READ_PCI16_NB(ERRSTS_0_0_0_PCI_REG) & BIT01) != 0)
        NbErrorInfo.EccErrorInfo.UnCorrectable = 1;

    NbErrorInfo.ErrorType = NbEccError; // Ecc Error

    for(Link = gNbErrorLogDispatchHead; Link; Link = Link->Link) {
       Link->Function(Link, NbErrorInfo);
    }
    //
    //Clear Memory Error Status
    //
    RW_PCI16_NB(ERRSTS_0_0_0_PCI_REG, (BIT00 | BIT01), 0);
    //
    // Clear CPUSMI_STS in TCO1_STS
    //
    WRITE_IO16_TCO (R_TCO_IO_TCO1_STS, B_TCO_IO_TCO1_STS_DMISMI);
    //
    // Clear TCO_STS in SMI_STS
    //
    WRITE_IO32_PM (R_ACPI_IO_SMI_STS, B_ACPI_IO_SMI_STS_TCO);


    if (NbErrorInfo.EccErrorInfo.UnCorrectable == 1){
#if ECC_MULTI_BIT_TYPE_HANG == 1
         EFI_DEADLOOP()
#endif
#if ECC_MULTI_BIT_TYPE_NMI_NOW == 1
         ElogGenerateNmiNow();
#endif    
    }

    return EFI_SUCCESS;
}
#endif

#if NB_ERROR_LOG_SUPPORT
/**
    North Bridge error logging handler.

    @param DispatchHandle Handle of dispatch function, for when interfacing
        with the parent SMM driver, will be the address of linked
        list link in the call back record.
    @param DispatchContext Pointer to the dispatch function's context.

    @retval VOID

**/
VOID
EFIAPI
NBErrLogHandler (
    IN EFI_HANDLE                       DispatchHandle
)
{
//#if NB_PCIE_ERROR_LOG_SUPPORT
//    if (GetNbPcieContext()) NBPcieErrLogHandle();
//#endif
}

#endif

/**
    This is a template NB SMI Handler for Porting.

    @param VOID

    @retval VOID
**/

VOID NbSmiHandler (VOID)
{

}

/**
    This is a NB software SMI Handler for IGFX int15 get setup data.

    @param DispatchHandle EFI Handle
    @param DispatchContext Pointer to the EFI_SMM_SW_DISPATCH_CONTEXT

    @retval VOID
**/
EFI_STATUS
EFIAPI
NbSwSmiIgfxGetSetupHandler (
    IN EFI_HANDLE       DispatchHandle,
    IN CONST VOID       *DispatchContext OPTIONAL,
    IN OUT VOID         *CommBuffer OPTIONAL,
    IN OUT UINTN        *CommBufferSize OPTIONAL
    )
{
    EFI_STATUS  Status = EFI_UNSUPPORTED;
    UINTN       Cpu = (UINTN)-1;
    UINT16      RegBx;

    if (CommBuffer != NULL && CommBufferSize != NULL) {
      Cpu = ((EFI_SMM_SW_CONTEXT*)CommBuffer)->SwSmiCpuIndex;
    }

    if(Cpu == (UINTN)-1) return Status;

    Status = gSmmCpu->ReadSaveState (gSmmCpu,
                                     2,
                                     EFI_SMM_SAVE_STATE_REGISTER_RBX,
                                     Cpu,
                                     &RegBx);
    if(EFI_ERROR(Status)) return Status;

    switch (RegBx & 0xff) {
        case IGFX_LCD_PANEL_TYPE:  // 0x80
             RegBx = (UINT16)gSaSetup->LcdPanelType;
             break;
        case IGFX_LCD_PANEL_SCALING: // 0x81
             RegBx = (UINT16)gSaSetup->LcdPanelScaling;
             break;
        case IGFX_BOOT_TYPE: // 0x82
             RegBx = (UINT16)gSaSetup->IgdBootType;
             break;
        case IGFX_BACKLIGHT_TYPE: // 0x83
             RegBx = (UINT16)gSaSetup->IgdLcdBlc;
             break;
        case IGFX_LFP_PANEL_COLOR_DEPTH_TYPE: // 0x84
             RegBx = (UINT16)gSaSetup->LfpColorDepth;
             break;
        case IGFX_EDP_ACTIVE_LFP_CONFIG_TYPE: // 0x85
             RegBx = (UINT16)gSaSetup->ActiveLFP;
             break;
        case IGFX_PRIMARY_DISPLAY_TYPE: // 0x86
             RegBx = (UINT16)gSaSetup->PrimaryDisplay;
             break;
        case IGFX_DISPLAY_PIPE_B_TYPE: // 0x87
             RegBx = (UINT16)gSaSetup->DisplayPipeB;
             break;
//        case IGFX_SDVO_PANEL_TYPE: // 0x88
//             RegBx = (UINT16)gSaSetup->SdvoPanelType;
//             break;
        case IGFX_DISP_DDI_TYPE: // 0x89
             RegBx = (UINT16) gDDISelection;
             break;
        default:
             RegBx = 0;
             break;
    } // switch

    Status = gSmmCpu->WriteSaveState(gSmmCpu,
                                     2,
                                     EFI_SMM_SAVE_STATE_REGISTER_RBX,
                                     Cpu,
                                     &RegBx);

    return Status;
}

/**
    This is a template NB Sx SMI Handler for Porting.

    @param DispatchHandle EFI Handle
    @param DispatchContext Pointer to the EFI_SMM_SX_DISPATCH_CONTEXT

    @retval VOID
**/
EFI_STATUS
EFIAPI
NbSxSmiHandler (
    IN EFI_HANDLE       DispatchHandle,
    IN CONST VOID       *DispatchContext OPTIONAL,
    IN OUT VOID         *CommBuffer OPTIONAL,
    IN OUT UINTN        *CommBufferSize OPTIONAL )
{
/*
    // SMBAVUMA Workaround
    WRITE_IO8(0x3c4, 0x01);
    SET_IO8(0x3c5, 0x20);
*/
    return EFI_SUCCESS;
}

/**
    North Bridge SMM Child Dispatcher Handler.

    @param SmmImageHandle
    @param CommunicationBuffer OPTIONAL
    @param SourceSize OPTIONAL

    @retval EFI_STATUS

    @note  Here is the control flow of this function:
              1. Read SMI source status registers.
              2. If source, call handler.
              3. Repeat #2 for all sources registered.
**/

EFI_STATUS
EFIAPI
NbChildDispatcher (
    IN EFI_HANDLE           DispatchHandle,
    IN CONST VOID           *DispatchContext OPTIONAL,
    IN OUT VOID             *CommBuffer OPTIONAL,
    IN OUT UINTN            *CommBufferSize OPTIONAL
    )
{
    if (GetNbSmiContext()) NbSmiHandler();
#if NB_ECC_ERROR_LOG_SUPPORT
    if(gSetupData.RtEccEnable){
      if (GetNbEccContext()) NBEccErrLogHandle();
    }
#endif
#if NB_PCIE_ERROR_LOG_SUPPORT
    if(gSetupData.RtPciErrorEnable){
      gDevBaseAddr = GetNbPcieContext(NULL);
      if (gDevBaseAddr) NBPcieErrLogHandle();
    }
#endif
    return EFI_SUCCESS;
}

//----------------------------------------------------------------------------

/**
    Installs North Bridge SMM Child Dispatcher Handler.

    @param ImageHandle Image handle
    @param SystemTable Pointer to the system table

    @retval EFI_STATUS
**/

EFI_STATUS
InSmmFunction (
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
    )
{
    EFI_STATUS                        Status;
    EFI_SMM_SW_DISPATCH2_PROTOCOL     *pSwDispatch;
    EFI_SMM_SX_DISPATCH2_PROTOCOL     *pSxDispatch;
    EFI_SMM_SW_REGISTER_CONTEXT       SwContext = {NB_SWSMI_IGFX_GET_SETUP};
    EFI_SMM_SX_REGISTER_CONTEXT       SxContext = {SxS3, SxEntry};
    EFI_HANDLE                        Handle;
    EFI_GUID                          NbAslBufPtrGuid = NB_ASL_BUFFER_PTR_GUID;
    CHAR16                            NbAslBufPtrVar[] = NB_ASL_BUFFER_PTR_VARIABLE;
    UINTN                             VarSize = sizeof(UINT32);
    UINT32                            NbAslBufPtr;
    UINTN                             VariableSize = sizeof(SA_SETUP);
#if NB_ERROR_LOG_SUPPORT
    PCH_TCO_SMI_DISPATCH_PROTOCOL   *PchTcoSmiDispatch;
    EFI_GUID                        SetupGuid = SETUP_GUID;
    UINTN                           Size = sizeof(SETUP_DATA);
    EFI_HANDLE                      RootHandle = NULL;
    EFI_HANDLE                      DummyHandle = NULL;
#endif

    Status = InitAmiSmmLib( ImageHandle, SystemTable );
    if (EFI_ERROR(Status)) return Status;

    Status = pRS->GetVariable (
                      NbAslBufPtrVar,
                      &NbAslBufPtrGuid,
                      NULL,
                      &VarSize,
                      &NbAslBufPtr
                      );
    if (!EFI_ERROR(Status)) gNbAslBufPtr = (NB_ASL_BUFFER *)(UINTN)NbAslBufPtr;

    Status = pSmst->SmmAllocatePool (
                        EfiRuntimeServicesData,
                        VariableSize,
                        (VOID **)&gSaSetup
                        );
    ASSERT_EFI_ERROR (Status);

    //
    // Set default data for Setup Data.
    //
    gSaSetup->LcdPanelType    = 0;
    gSaSetup->LcdPanelScaling = 0;
    gSaSetup->IgdBootType     = 0;
    gSaSetup->DisplayPipeB    = 0;
    gSaSetup->IgdLcdBlc       = 0;
    gSaSetup->ActiveLFP       = 0;
    gSaSetup->LfpColorDepth   = 0;
    gSaSetup->PrimaryDisplay  = 0;
    gSaSetup->VbiosBrightness = 0;

#ifdef AMI_CRB_EC_SUPPORT_FLAG
    //
    // Update IGFX DDI Selection.
    //
    gDDISelection = PcdGet8 (PcdDDISelection);
    DEBUG ((DEBUG_INFO, "DDISelection: 0x%X\n", gDDISelection));
#endif

    Status = pRS->GetVariable (
                      L"SaSetup",
                      &gSaSetupVariableGuid,
                      NULL,
                      &VariableSize,
                      gSaSetup
                      );
    ASSERT_EFI_ERROR (Status);
    if (EFI_ERROR(Status)) return Status;

    Status = pSmst->SmmLocateProtocol (
                        &gEfiSmmCpuProtocolGuid,
                        NULL,
                        (VOID **)&gSmmCpu
                        );
    if (EFI_ERROR(Status)) return Status;

    Status = pSmst->SmmLocateProtocol(
                        &gEfiSmmSwDispatch2ProtocolGuid,
                        NULL,
                        (VOID **)&pSwDispatch
                        );
    if (!EFI_ERROR(Status)) {
        if (READ_PCI32_IGD (PCI_VENDOR_ID_OFFSET) != 0xFFFFFFFF) {
            Status = pSwDispatch->Register (
                                      pSwDispatch,
                                      NbSwSmiIgfxGetSetupHandler,
                                      &SwContext,
                                      &Handle
                                      );
            ASSERT_EFI_ERROR (Status);
        }
    }

    Status = pSmst->SmmLocateProtocol (
                        &gEfiSmmSxDispatch2ProtocolGuid,
                        NULL,
                        (VOID **)&pSxDispatch
                        );
    if (!EFI_ERROR(Status)) {
        Status = pSxDispatch->Register (
                                  pSxDispatch,
                                  NbSxSmiHandler,
                                  &SxContext,
                                  &Handle
                                  );
        ASSERT_EFI_ERROR (Status);
    }

#if NB_ERROR_LOG_SUPPORT
    MemSet((VOID*)&gSetupData, Size, 0);
    Status = pRS->GetVariable ( L"Setup", \
                                &SetupGuid, \
                                NULL,\
                                &Size, \
                                &gSetupData );

    if (!EFI_ERROR(Status) && gSetupData.RtSystemEnable) {

        Status = pSmst->SmmLocateProtocol (&gPchTcoSmiDispatchProtocolGuid, NULL, (VOID **) &PchTcoSmiDispatch);
        if (EFI_ERROR(Status)) {
            DEBUG((DEBUG_ERROR, "SmmLocateProtocol gPchTcoSmiDispatchProtocolGuid fails, Status : %r\n", Status));
            return Status;
        }
        
#if NB_PCIE_ERROR_LOG_SUPPORT
        if(gSetupData.RtPciErrorEnable) {
// NmiRegister() could be invoked once only.
// AMI done that at InSmmFunction() in PcieErrorLog.c.
// If disabled, NmiRegister() will be invoked here.
#if defined SB_PCIE_ERROR_LOG_SUPPORT && SB_PCIE_ERROR_LOG_SUPPORT == 0
            if (!EFI_ERROR(Status)) {
                EFI_STATUS  NmiRegisterStatus;
                NmiRegisterStatus = PchTcoSmiDispatch->NmiRegister( PchTcoSmiDispatch, \
                                                                        NBErrLogHandler, \
                                                                        &Handle);
                ASSERT_EFI_ERROR(NmiRegisterStatus);
            
                if (!EFI_ERROR(NmiRegisterStatus)) {
                    gPegErrHandleEnable = TRUE;
                }
            }
#endif
        }
#endif 
#if NB_ECC_ERROR_LOG_SUPPORT
	    if(gSetupData.RtEccEnable) {
            if(gSaSetup->EccSupport) {
                if (!EFI_ERROR(Status)) {
                    EFI_STATUS  MchRegisterStatus;
                    MchRegisterStatus = PchTcoSmiDispatch->MchRegister( PchTcoSmiDispatch, \
                                                                              NBErrLogHandler, \
                                                                              &Handle );
                    ASSERT_EFI_ERROR(MchRegisterStatus);

                    if (!EFI_ERROR(MchRegisterStatus)) gEccErrHandleEnable = TRUE;
                    // Enable ECC error log function
                    //EccEnableFunction();
                }
            }
        }
#endif
        Status = pSmst->SmmInstallProtocolInterface (
                            &DummyHandle,
                            &gNbErrorLogDispatchProtocolGuid,
                            EFI_NATIVE_INTERFACE,
                            &gEfiNbErrorLogDispatchProtocol
                            );
        ASSERT_EFI_ERROR(Status);
    }

    //
    // Register Callbacks
    //
    if ((gSetupData.RtSystemEnable)) {
        Status  = pSmst->SmiHandlerRegister (
                             NbChildDispatcher,
                             NULL,
                             &RootHandle);
        ASSERT_EFI_ERROR(Status);
    }

#endif

    return EFI_SUCCESS;
}

/**
    Installs North Bridge SMM Child Dispatcher Handler.

    @param ImageHandle Image handle
    @param SystemTable Pointer to the system table

    @retval EFI_STATUS
**/

EFI_STATUS EFIAPI InitializeNbSmm (
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable )
{
    InitAmiLib(ImageHandle, SystemTable);
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
}

