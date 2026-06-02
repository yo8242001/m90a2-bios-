//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//---------------------------------------------------------------------------

/** @file PeCoffExtraActionLib.c
   Defines Pe/Coff Extra Action library functions for Pei and Dxe

*/

//---------------------------------------------------------------------------

#include <Uefi.h>
#include <Base.h>
#include <PiPei.h>
#include <Library/PeCoffExtraActionLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <AmiTraceHubDbgrCommon.h>
#include <Library/HobLib.h>

#pragma optimize( "", off )
/**
  Silicon Debug Feature Control (R/W). If CPUID.01H:ECX.[11] = 1.

  @param  ECX  MSR_IA32_DEBUG_INTERFACE (0x00000C80)
  @param  EAX  Lower 32-bits of MSR value.
               Described by the type MSR_IA32_DEBUG_INTERFACE_REGISTER.
  @param  EDX  Upper 32-bits of MSR value.
               Described by the type MSR_IA32_DEBUG_INTERFACE_REGISTER.

  <b>Example usage</b>
  @code
  MSR_IA32_DEBUG_INTERFACE_REGISTER  Msr;

  Msr.Uint64 = AsmReadMsr64 (MSR_IA32_DEBUG_INTERFACE);
  AsmWriteMsr64 (MSR_IA32_DEBUG_INTERFACE, Msr.Uint64);
  @endcode
**/
#define MSR_IA32_DEBUG_INTERFACE                 0x00000C80

/**
  MSR information returned for MSR index #MSR_IA32_DEBUG_INTERFACE
**/
typedef union {
    ///
    /// Individual bit fields
    ///
    struct {
        ///
        /// [Bit 0] Enable (R/W) BIOS set 1 to enable Silicon debug features.
        /// Default is 0. If CPUID.01H:ECX.[11] = 1.
        ///
        UINT32  Enable:1;
        UINT32  Reserved1:29;
        ///
        /// [Bit 30] Lock (R/W): If 1, locks any further change to the MSR. The
        /// lock bit is set automatically on the first SMI assertion even if not
        /// explicitly set by BIOS. Default is 0. If CPUID.01H:ECX.[11] = 1.
        ///
        UINT32  Lock:1;
        ///
        /// [Bit 31] Debug Occurred (R/O): This "sticky bit" is set by hardware to
        /// indicate the status of bit 0. Default is 0. If CPUID.01H:ECX.[11] = 1.
        ///
        UINT32  DebugOccurred:1;
        UINT32  Reserved2:32;
    } Bits;
    ///
    /// All bit fields as a 32-bit value
    ///
    UINT32  Uint32;
    ///
    /// All bit fields as a 64-bit value
    ///
    UINT64  Uint64;
} MSR_IA32_DEBUG_INTERFACE_REGISTER;

//
// Bit defines for MSR_IA32_DEBUG_INTERFACE
//
#define B_DEBUG_INTERFACE_ENABLE                                      BIT0
#define B_DEBUG_INTERFACE_LOCK                                        BIT30
#define B_DEBUG_INTERFACE_DEBUG_STATUS                                BIT31

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

// For CNP, we moved one of the ECTRL regs (2+2 mode) to MMIO FD6E0908 (bit 11).
#define ECTRL_CNP_MMIO_ADDR 0xFD6E0908

// PCH ECTRL
#define ECTRL_SPT_PCH_MMIO_ADDR 0xFDB80004

// ectrl_rsv2 (31:11)        :  Always 0
// dbchost (10:10)           :  1 = DbC mode active
// bssbhost (09:09)          :  1 = BSSB mode active
// eavails (08:08)           :  1 = DCI active, 0 = DCI not active
// ectrl_rsv1 (07:06)        :  Always 0
// dal_exi_en (05:05)        :  ?
// host_exi_en (04:04)       :  HEEN
// ectrl_rsv0 (03:02)        :  Always 0
// bssb_gpio_port_en (01:01) :  1 = GPIO mode, 0 = USB mode
// host_exi_en_lock (00:00)  :  Lock bit

//
// DCI PCR Registers
//
#define R_PCH_PCR_DCI_ECTRL                       0x04            ///< DCI Control Register
#define B_PCH_PCR_DCI_ECTRL_HDCIEN                BIT4            ///< Host DCI enable
#define R_PCH_PCR_DCI_ECKPWRCTL                   0x08            ///< DCI Power Control
#define R_PCH_PCR_DCI_PCE                         0x30            ///< DCI Power Control Enable Register
#define B_PCH_PCR_DCI_PCE_HAE                     BIT5            ///< Hardware Autonomous Enable
#define B_PCH_PCR_DCI_PCE_D3HE                    BIT2            ///< D3-Hot Enable
#define B_PCH_PCR_DCI_PCE_I3E                     BIT1            ///< I3 Enable
#define B_PCH_PCR_DCI_PCE_PMCRE                   BIT0            ///< PMC Request Enable

/**
  Dumps the HEEN,MEEN Setting Details

  @param  None

**/
VOID
EFIAPI
DmpTraceHubStatus (
    VOID
);

UINTN IsMemoryInitialized(UINTN Mailbox);
extern EFI_GUID gTraceHubDebugBkpDataGuid;

/**
  Calculates the PE Image Base and Size from the TE Image.

  @param[in] ImageBase
  @param[in] ImageSize
  @param[out] EfiImageBase
  @param[out] EfiSize

  @return RETURN_STATUS
*/

RETURN_STATUS
GetPEBaseAndSizeFromTEImage(
    IN VOID *ImageBase,
    IN UINT64 ImageSize,
    OUT UINT64 *EfiImageBase,
    OUT UINT64 *EfiSize)
{
    if(*(UINT16*)ImageBase==EFI_TE_IMAGE_HEADER_SIGNATURE) {
        EFI_TE_IMAGE_HEADER *TEHeader = ImageBase;
        *EfiImageBase = ((UINT64)TEHeader + sizeof(EFI_TE_IMAGE_HEADER) - TEHeader->StrippedSize);
        *EfiSize = ImageSize - sizeof(EFI_TE_IMAGE_HEADER) + TEHeader->StrippedSize - sizeof(UINT32);
    } else {
        *EfiImageBase=(UINT64)ImageBase;
        *EfiSize=(UINT64)ImageSize;
    }
    return RETURN_SUCCESS;
}

VOID PatchIdt(UINTN Mailbox)
{
    IA32_DESCRIPTOR            IdtDescriptor;
    IA32_IDT_GATE_DESCRIPTOR   *IdtEntry;

    AsmReadIdtr (&IdtDescriptor);
    IdtEntry = (IA32_IDT_GATE_DESCRIPTOR *) IdtDescriptor.Base;

    IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.OffsetLow  = (UINT16)(UINTN)Mailbox;
    IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.OffsetHigh = (UINT16)((UINTN)Mailbox >> 16);

}

BOOLEAN
EFIAPI
CompareGuid (
  IN CONST GUID  *Guid1,
  IN CONST GUID  *Guid2
  );

UINTN
GetTraceHubDbgDataBkpAddress()
{
    EFI_PEI_HOB_POINTERS  Hob;
    UINTN DebugDataBkpAddress = 0;

    Hob.Raw = GetHobList ();

    if (Hob.Raw == NULL) {
        return 0;
    } else {
        while ((Hob.Raw = GetNextHob (EFI_HOB_TYPE_MEMORY_ALLOCATION, Hob.Raw)) != NULL) {
            if (CompareGuid (&Hob.MemoryAllocationModule->MemoryAllocationHeader.Name, &gTraceHubDebugBkpDataGuid)) {
                //TraceHub DebugData Hob Found
                DebugDataBkpAddress = (UINTN)(Hob.MemoryAllocationModule->MemoryAllocationHeader.MemoryBaseAddress);
                break;
            }
            Hob.Raw = GET_NEXT_HOB (Hob);
        }
    }
    DEBUG((DEBUG_ERROR, "\n Debugger: DebugDataBkpAddress - %x\n", DebugDataBkpAddress));
    return DebugDataBkpAddress;
}

/**
  Performs additional actions after a PE/COFF image has been loaded and relocated.

  If ImageContext is NULL, then ASSERT().

  @param  ImageContext  The pointer to the image context structure that describes the
                        PE/COFF image that has already been loaded and relocated.

**/
VOID
EFIAPI
PeCoffLoaderRelocateImageExtraAction (
    IN OUT PE_COFF_LOADER_IMAGE_CONTEXT  *ImageContext
)
{
    UINT64      EfiImageBase = 0;
    UINT64      EfiSize = 0;
    UINTN        Mailbox;
    TH_PEI_DEBUGDATA        *ThPeiDebugDataBaseAddress;
    TH_DBG_CONTEXT_BUF      *pDbgContextBuf;
    DbgContextData_T    *pDbgContext = NULL;
#ifndef EFIx64
    IA32_DESCRIPTOR         IdtDescriptor;
    EFI_PEI_SERVICES        **PeiServices;
    IA32_IDT_GATE_DESCRIPTOR   *IdtEntry;    
    EFI_STATUS              Status;
#endif
    
    
#ifndef EFIx64
    Mailbox = GetTraceHubDbgDataBaseAddress();
    //Checking $PRE signature to identify the first module immediately after InitDebugAgent done for PreMem to initialize debug buffer.
    //If the signature $PRE is not found, then debug buffer initialization is already done and proceed with existing flow
    if (Mailbox && *(UINT32 *)Mailbox == 0x45525024)
    {
        AsmReadIdtr (&IdtDescriptor);
        PeiServices = (EFI_PEI_SERVICES **) (*(UINTN*)(IdtDescriptor.Base - sizeof (UINTN)));
        //Once PeiServices available allocate memory from heap and proceed initilizing debug data.
        if (PeiServices)
        {
            (*PeiServices)->AllocatePool(PeiServices, sizeof(TH_PEI_DEBUGDATA), (VOID **)&ThPeiDebugDataBaseAddress);
            
            (*PeiServices)->SetMem((VOID *)ThPeiDebugDataBaseAddress, sizeof(TH_PEI_DEBUGDATA), 0);
            
            //Build Hob to store Allocated Memory address
            Status = PeiBuildHobMemoryAllocation (
                                     PeiServices,
                                     (EFI_PHYSICAL_ADDRESS)ThPeiDebugDataBaseAddress,
                                     (UINT32)sizeof(TH_PEI_DEBUGDATA),
                                     &gTraceHubDebugBkpDataGuid,
                                     EfiReservedMemoryType);
            
            ThPeiDebugDataBaseAddress->Signature1 = 0x494D4124;   //"$AMI"
            ThPeiDebugDataBaseAddress->Signature2 = 0x44485424;   //"$THD"
            ZeroMem ((VOID *) ThPeiDebugDataBaseAddress->InBuffer, PREMEM_BUFFER_SIZE);
            ZeroMem ((VOID *) ThPeiDebugDataBaseAddress->OutBuffer, PREMEM_BUFFER_SIZE);
            ZeroMem ((VOID *) ThPeiDebugDataBaseAddress->DbgContext, DBGCONTEXT_SIZE);

            //Store the base address in IDT entry 34
            PatchIdt((UINTN)ThPeiDebugDataBaseAddress);

            AsmReadIdtr (&IdtDescriptor);
            IdtEntry = (IA32_IDT_GATE_DESCRIPTOR *) IdtDescriptor.Base;
            IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.Reserved_0  = 0;

            pDbgContextBuf = (TH_DBG_CONTEXT_BUF *)ThPeiDebugDataBaseAddress->DbgContext;
            InitDbgContext((VOID *)pDbgContextBuf);
            
            pDbgContextBuf->ThDbgContext.m_ServicesPointer = PeiServices;

            pDbgContextBuf->ThDbgContext.pThDbgrIfc->SendPhaseNotify(ID_PREMEMSEC);
        }
        else
            return;
    }
#endif
    //Patch Interrupt Handlers
    PatchDbgIntrHandler();
    
    Mailbox = GetTraceHubDbgDataBaseAddress();
    if (!Mailbox)
    {
        Mailbox = GetTraceHubDbgDataBkpAddress();
        PatchIdt(Mailbox);
    }
    
    ThPeiDebugDataBaseAddress = (TH_PEI_DEBUGDATA *)Mailbox;
    pDbgContextBuf = (TH_DBG_CONTEXT_BUF *)ThPeiDebugDataBaseAddress->DbgContext;
    pDbgContext = (DbgContextData_T *)&(pDbgContextBuf->ThDbgContext);
    

    if (ThPeiDebugDataBaseAddress->Signature1 != 0x494D4124 || ThPeiDebugDataBaseAddress->Signature2 != 0x44485424 || pDbgContextBuf->IdentityString != 0x5F5854434448545F || !(pDbgContext->pThDbgrIfc))
    {
        Mailbox = GetTraceHubDbgDataBkpAddress();
        PatchIdt(Mailbox);
        ThPeiDebugDataBaseAddress = (TH_PEI_DEBUGDATA *)Mailbox;
        pDbgContextBuf = (TH_DBG_CONTEXT_BUF *)ThPeiDebugDataBaseAddress->DbgContext;
        pDbgContext = (DbgContextData_T *)&(pDbgContextBuf->ThDbgContext);
    }
    
    if (GetBootPhase() == 2)
        PatchIdt(Mailbox);
    
    if(ImageContext == NULL) {
        return;
    }
    
    if(ImageContext->IsTeImage) {
        if (pDbgContext->IsMemoryInitialized)
        {
            GetPEBaseAndSizeFromTEImage( (VOID*)(UINTN)ImageContext->ImageAddress,
                    ImageContext->ImageSize,
                    &EfiImageBase,
                    &EfiSize);
        }
        else
        {
            EfiImageBase = (UINTN)ImageContext->ImageAddress;
            EfiSize = (UINTN)ImageContext->ImageSize;
        }
        
        DEBUG((DEBUG_ERROR, "\nDebugger:  EntryPoint:%X, ImageBase:%X, Size:%X,  PATH:%a #\n",
                (UINTN)ImageContext->EntryPoint,
                (UINTN)EfiImageBase,
                (UINTN)EfiSize,
                ImageContext->PdbPointer));
        
        pDbgContext->pThDbgrIfc->SendLoadImageNotify((UINTN)ImageContext->EntryPoint,
                (UINTN)EfiImageBase,
                (UINTN)EfiSize,
                ImageContext->PdbPointer);
        
    } else {
        
        DEBUG((DEBUG_ERROR, "\nDebugger:  EntryPoint:%X, ImageBase:%X, Size:%X,  PATH:%a #\n",
                (UINTN)ImageContext->EntryPoint,
                (UINTN)ImageContext->ImageAddress,
                (UINTN)ImageContext->ImageSize,
                ImageContext->PdbPointer));
        
        pDbgContext->pThDbgrIfc->SendLoadImageNotify((UINTN)ImageContext->EntryPoint,
                (UINTN)ImageContext->ImageAddress,
                (UINTN)ImageContext->ImageSize,
                ImageContext->PdbPointer);
    }
    
    //Dump TraceHub debug interface Status
    DmpTraceHubStatus();
}  

/**
  Performs additional actions just before a PE/COFF image is unloaded.  Any resources
  that were allocated by PeCoffLoaderRelocateImageExtraAction() must be freed.
  
  If ImageContext is NULL, then ASSERT().
  
  @param  ImageContext  The pointer to the image context structure that describes the
                        PE/COFF image that is being unloaded.

**/
VOID
EFIAPI
PeCoffLoaderUnloadImageExtraAction (
    IN OUT PE_COFF_LOADER_IMAGE_CONTEXT  *ImageContext
)
{
    ASSERT (ImageContext != NULL);
}

/**
  Dumps the HEEN,MEEN Setting Details

  @param  None

**/
VOID
EFIAPI
DmpTraceHubStatus (
    VOID
)
{
    static UINTN DciStatusPrinted = 0;
    MSR_IA32_DEBUG_INTERFACE_REGISTER  Msr;
    UINT32 *Ectrl;
    UINT8 HeEn = 0;
    
    if(DciStatusPrinted) {
        return;
    }
    
    Msr.Uint64 = AsmReadMsr64 (MSR_IA32_DEBUG_INTERFACE);

    DEBUG((DEBUG_INFO, "\nTRACEHub Debug Status"));
    DEBUG((DEBUG_INFO, "\n=====================\n"));

    DEBUG((DEBUG_VERBOSE, "\nMSR_IA32_DEBUG_INTERFACE (0x%08X) = 0x%08X", MSR_IA32_DEBUG_INTERFACE, Msr.Uint32));
    DEBUG((DEBUG_VERBOSE, "\n\t Enable = %x", Msr.Bits.Enable));
    DEBUG((DEBUG_VERBOSE, "\n\t Lock = %x", Msr.Bits.Lock));
    DEBUG((DEBUG_VERBOSE, "\n\t DebugOccurred = %x", Msr.Bits.DebugOccurred));
    
    Ectrl = (UINT32*)(UINTN)ECTRL_SPT_PCH_MMIO_ADDR;
    DEBUG((DEBUG_VERBOSE, "\nECTRL Address = 0x%08X", ECTRL_SPT_PCH_MMIO_ADDR));
    DEBUG((DEBUG_VERBOSE, "\nECTRL Data = 0x%08X", *Ectrl));
    DEBUG((DEBUG_VERBOSE, "\n\t host_exi_en_lock = %x", (*Ectrl&0x1)));
    DEBUG((DEBUG_VERBOSE, "\n\t bssb_gpio_port_en = %x", ((*Ectrl>>1)&0x1)));
    DEBUG((DEBUG_VERBOSE, "\n\t host_exi_en (HEEN) = %x", HeEn = (UINT8)((*Ectrl>>4)&0x1)));
    DEBUG((DEBUG_VERBOSE, "\n\t dal_exi_en = %x", ((*Ectrl>>5)&0x1)));
    DEBUG((DEBUG_VERBOSE, "\n\t eavails (DCI active) = %x", ((*Ectrl>>8)&0x1)));
    DEBUG((DEBUG_VERBOSE, "\n\t bssbhost (BSSB mode active) = %x", ((*Ectrl>>9)&0x1)));
    DEBUG((DEBUG_VERBOSE, "\n\t dbchost (DbC mode active) = %x", ((*Ectrl>>10)&0x1)));

    Ectrl = (UINT32*)(UINTN)ECTRL_CNP_MMIO_ADDR;
    
    DEBUG((DEBUG_VERBOSE, "\nECTRL CNP Address = 0x%08X", ECTRL_CNP_MMIO_ADDR));
    DEBUG((DEBUG_VERBOSE, "\nECTRL CNP Data = 0x%08X", *Ectrl));
    DEBUG((DEBUG_VERBOSE, "\n\t (2+2 Mode) = %x", ((*Ectrl>>11)&0x1)));

    if(HeEn && Msr.Bits.Enable) {
        DEBUG((DEBUG_INFO, "\n <INFO> Platform Debug Consent - Tracehub Debugger Ready!!!" ));
    } else {
        DEBUG((DEBUG_INFO, "\n <INFO> Platform Debug Consent - Tracehub Debugger NOT Ready!!!" ));
        DEBUG((DEBUG_INFO, "\n From BIOS Setup->Advanced->Debug Settings-> configure Platform Debug Consent Properly to use Tracehub Debugger!!!!" ));
    }
    
    DEBUG((DEBUG_INFO, "\n\n"));
    DciStatusPrinted = 1;
}
#pragma optimize( "", on )
