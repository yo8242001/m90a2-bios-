//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//---------------------------------------------------------------------------

/** @file PeiTraceHubDbgMain.c
  Debug Agent library implementation for Pei Core and Pei modules.

*/

//---------------------------------------------------------------------------

#include <Token.h>
#include <Uefi.h>
#include <Base.h>
#include <PiPei.h>
#include <Library/DebugAgentLib.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Include/Base.h>
#include <Library/PeiServicesLib.h>
#include <Library/HobLib.h>
#include <Library/BaseMemoryLib.h>
#include <Ppi/VectorHandoffInfo.h>
#include <AmiTraceHubDbgrCommon.h>
#include <CommonTraceHubDbgAgent.h>

#pragma optimize( "", off )

extern EFI_GUID gTraceHubDebugDataGuid;

EFI_STATUS
EFIAPI
MemoryDiscoveredNotify (IN EFI_PEI_SERVICES **PeiServices);

//Vector Hand off Info for int 1 and 3 set as do not hook
EFI_VECTOR_HANDOFF_INFO         gTraceHubVectorInfo[] = {
    {TH_DEBUG_INT1_VECTOR, EFI_VECTOR_HANDOFF_DO_NOT_HOOK, PEI_DBGSUPPORT_DRIVER_GUID},
    {TH_DEBUG_INT3_VECTOR, EFI_VECTOR_HANDOFF_DO_NOT_HOOK, PEI_DBGSUPPORT_DRIVER_GUID},
    {TH_DEBUG_MAILBOX_VECTOR, EFI_VECTOR_HANDOFF_LAST_ENTRY, PEI_DBGSUPPORT_DRIVER_GUID}
};

static EFI_PEI_VECTOR_HANDOFF_INFO_PPI gTraceHubVectorHandoffInfoPpi = {
    gTraceHubVectorInfo
};

static EFI_PEI_PPI_DESCRIPTOR gTraceHubPpiList[] = {
    EFI_PEI_PPI_DESCRIPTOR_PPI
    | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
    &gEfiVectorHandoffInfoPpiGuid,
    &gTraceHubVectorHandoffInfoPpi
};

/**
  Verify whether the vector hand off info is valid. The Attribute can 
  only be 0 1 2

  @param EFI_VECTOR_HANDOFF_INFO *

  @return BOOLEAN
  @retval TRUE - Valid
  @retval FALSE - InValid
*/
BOOLEAN 
IsTheVectorInfoValid (
    IN  EFI_VECTOR_HANDOFF_INFO       *VectorInfo
)
{
    if(VectorInfo == NULL) {
        return FALSE;
    }
    
    while (VectorInfo->Attribute != EFI_VECTOR_HANDOFF_LAST_ENTRY) {
        if (VectorInfo->Attribute > EFI_VECTOR_HANDOFF_HOOK_AFTER) {
            // If vector attribute is invalid
            return FALSE;
        }
        VectorInfo ++;
    }
    return TRUE;
}

/**
  Patch the vector info for INT 1,3 to EFI_VECTOR_HANDOFF_DO_NOT_HOOK

  @param EFI_PEI_VECTOR_HANDOFF_INFO_PPI *

  @return EFI_STATUS
*/
EFI_STATUS 
EFIAPI 
DbgPatchVectorHandoffInfoPpi (
    IN EFI_PEI_VECTOR_HANDOFF_INFO_PPI *pVectorHandoffInfoPpi
)
{
    EFI_VECTOR_HANDOFF_INFO       *VectorInfo;

    if(pVectorHandoffInfoPpi == NULL) {
        return EFI_ABORTED;
    }
    
    VectorInfo = pVectorHandoffInfoPpi->Info;
    if(VectorInfo == NULL) {
        return EFI_ABORTED;
    }
    
    while (VectorInfo->Attribute != EFI_VECTOR_HANDOFF_LAST_ENTRY) {
        if (VectorInfo->Attribute > EFI_VECTOR_HANDOFF_HOOK_AFTER) {
            // If vector attribute is invalid
            return EFI_ABORTED;
        }
        if(VectorInfo->VectorNumber == TH_DEBUG_INT1_VECTOR || 
                VectorInfo->VectorNumber == TH_DEBUG_INT3_VECTOR) {
            //Set the Attribute as DO NOT HOOK
            VectorInfo->Attribute = EFI_VECTOR_HANDOFF_DO_NOT_HOOK;
        }
        VectorInfo ++;
    }
    
    return EFI_SUCCESS;
}

/**
  Fill the vector info for INT 1,3,32 if it does not exist  

  @param EFI_PEI_VECTOR_HANDOFF_INFO_PPI *

  @return EFI_STATUS
*/
EFI_STATUS 
EFIAPI 
DbgFillVectorHandoffInfoPpi (
    IN EFI_PEI_VECTOR_HANDOFF_INFO_PPI *pVectorHandoffInfoPpi
)
{
    EFI_PHYSICAL_ADDRESS            MemoryBuffer = 0;
    EFI_VECTOR_HANDOFF_INFO         *VectorInfo;
    EFI_PEI_SERVICES                **PeiServices;
    IA32_DESCRIPTOR                 IdtDescriptor;
    EFI_VECTOR_HANDOFF_INFO         *pVectorInfo;
    UINT8                           Idt_1_3[2] = {1, 1};
    UINT8                           Size = 0;
    UINT8                           Index = 0;
    EFI_STATUS                      Status;
    
    if(IsTheVectorInfoValid(pVectorHandoffInfoPpi->Info)) {
        AsmReadIdtr (&IdtDescriptor);
        PeiServices = (EFI_PEI_SERVICES **) (*(UINTN*)(IdtDescriptor.Base - sizeof (UINTN)));
        VectorInfo = pVectorHandoffInfoPpi->Info;
        while (VectorInfo->Attribute != EFI_VECTOR_HANDOFF_LAST_ENTRY) {
            if(VectorInfo->VectorNumber == TH_DEBUG_INT1_VECTOR) {
                Idt_1_3[0] = 0;
            }
            if(VectorInfo->VectorNumber == TH_DEBUG_INT3_VECTOR) {
                Idt_1_3[1] = 0;
            }
            VectorInfo ++;
            Size++;
        }
        if(Idt_1_3[0] == 1 || Idt_1_3[1] == 1 ) {
            // need to Allocate memory
            Status = (*PeiServices)->AllocatePages (
                                          PeiServices,
                                          EfiBootServicesData,
                                          1,
                                          &MemoryBuffer);
            if(Status == EFI_SUCCESS) {
                pVectorInfo = (EFI_VECTOR_HANDOFF_INFO*)(UINTN)MemoryBuffer;

                CopyMem(pVectorInfo, pVectorHandoffInfoPpi->Info, Size * sizeof(EFI_VECTOR_HANDOFF_INFO));
                if(Idt_1_3[0]) {
                    CopyMem(pVectorInfo + Size + Index, &gTraceHubVectorInfo[0], sizeof(EFI_VECTOR_HANDOFF_INFO));
                    Index++;
                }
                if(Idt_1_3[1]) {
                    CopyMem(pVectorInfo + Size + Index, &gTraceHubVectorInfo[1], sizeof(EFI_VECTOR_HANDOFF_INFO));
                    Index++;
                }
                CopyMem(pVectorInfo + Size + Index, &gTraceHubVectorInfo[2], sizeof(EFI_VECTOR_HANDOFF_INFO));
                pVectorHandoffInfoPpi->Info = pVectorInfo;
            }
        }
        return DbgPatchVectorHandoffInfoPpi(pVectorHandoffInfoPpi);
    } 
    
    return EFI_ABORTED;
}

/**
  Patch Vector Hand off Info PPI, this function will install the 
  VectorHandoffInfoPpi or will patch it if exist.
   
  VectorHandoffInfoPpi is used to tell others do not modify the certain 
  IDT entry, for debugger it is 1 and 3. All the info is build as global 
  variable, and in Pei it is in the ROM, so it is read only.

  @param None

  @return EFI_STATUS
*/
EFI_STATUS 
EFIAPI 
DbgInstallVectorHandoffInfoPpi (
    VOID
)
{
    IA32_DESCRIPTOR                 IdtDescriptor;
    EFI_PEI_SERVICES                **PeiServices;
    EFI_PEI_VECTOR_HANDOFF_INFO_PPI *pVectorHandoffInfoPpi;
    EFI_STATUS                      Status;
    
    AsmReadIdtr (&IdtDescriptor);
    PeiServices = (EFI_PEI_SERVICES **) (*(UINTN*)(IdtDescriptor.Base - sizeof (UINTN)));
    
    Status = (*PeiServices)->LocatePpi (PeiServices, 
                                        &gEfiVectorHandoffInfoPpiGuid, 
                                        0, 
                                        NULL, 
                                        (VOID **)&pVectorHandoffInfoPpi);
    if(Status == EFI_SUCCESS) {
        if(pVectorHandoffInfoPpi->Info != gTraceHubVectorInfo) {
            //is the VectorInfo valid?
            if(IsTheVectorInfoValid(pVectorHandoffInfoPpi->Info)) {
                return DbgFillVectorHandoffInfoPpi(pVectorHandoffInfoPpi);
            } else {
                pVectorHandoffInfoPpi->Info = gTraceHubVectorInfo;
            }
        }
    } else {
        Status = (*PeiServices)->InstallPpi(PeiServices, gTraceHubPpiList);
    }
    
    return Status;
}

/**
  Function sets the DebugData pointer in IDT 33.

  @param VOID * - pointer to Dbg Data

  @return None
*/
VOID
SetThPeiDbgDataPointerInIdtEntry (
    IN VOID *Mailbox
)
{
    IA32_IDT_GATE_DESCRIPTOR   *IdtEntry;
    IA32_DESCRIPTOR            IdtDescriptor;
    
    AsmReadIdtr (&IdtDescriptor);
    IdtEntry = (IA32_IDT_GATE_DESCRIPTOR *) IdtDescriptor.Base;
    
    //Store the TraceHub Debug data address in IDT index 33
    IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.OffsetLow  = (UINT16)(UINTN)Mailbox;
    IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.OffsetHigh = (UINT16)((UINTN)Mailbox >> 16);
}

/**
   Function to get the DebugData pointer from IDT entry 33.

  @param None

  @return UINTN
*/
UINTN
GetThPeiDbgDataPointerFromIdtEntry (
    VOID
)
{
    IA32_IDT_GATE_DESCRIPTOR   *IdtEntry;
    IA32_DESCRIPTOR            IdtDescriptor;
    UINTN                      Mailbox;
    
    AsmReadIdtr (&IdtDescriptor);
    IdtEntry = (IA32_IDT_GATE_DESCRIPTOR *) IdtDescriptor.Base;
    
    //Get the TraceHub Debug data address from IDT index 33.
    Mailbox = IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.OffsetLow + (IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.OffsetHigh << 16);
    return Mailbox;
}

/**
  Creates Hob in the HobList

  @param PeiServices - Pointer to Pei services
  @param BaseAddress - BaseAddress of the allocated memory
  @param Length - Size of the memory allocated
  @param Name - Guid for the Hob
  @param MemoryType - Type of Memory Hob

  @return EFI_STATUS
*/
EFI_STATUS
PeiBuildHobMemoryAllocation (
    IN EFI_PEI_SERVICES            **PeiServices,
    IN EFI_PHYSICAL_ADDRESS        BaseAddress,
    IN UINT64                      Length,
    IN EFI_GUID                    *Name,
    IN EFI_MEMORY_TYPE             MemoryType
)
{
    EFI_STATUS                 Status;
    EFI_HOB_MEMORY_ALLOCATION  *Hob;
    
    Status = (*PeiServices)->CreateHob (
                 PeiServices,
                 EFI_HOB_TYPE_MEMORY_ALLOCATION,
                 sizeof(EFI_HOB_MEMORY_ALLOCATION),
                 &Hob
                 );
    if (EFI_ERROR(Status)) {
        return Status;
    }
    
    if (Name != NULL) {
        Hob->AllocDescriptor.Name = *Name;
    } else {
        (*PeiServices)->SetMem(&(Hob->AllocDescriptor.Name), sizeof(EFI_GUID), 0);
    }
    
    Hob->AllocDescriptor.MemoryBaseAddress = BaseAddress;
    Hob->AllocDescriptor.MemoryLength      = Length;
    Hob->AllocDescriptor.MemoryType  = MemoryType;
    
    return EFI_SUCCESS;
}

/**
  Checks whether TraceHub data Hob is available in HobList

  @param None

  @return UINTN
*/
UINTN
CheckThDebugHob (
    VOID
)
{
    EFI_PEI_HOB_POINTERS    Hob;
    
    PeiServicesGetHobList (&Hob.Raw);
    while ((Hob.Raw = GetNextHob (EFI_HOB_TYPE_MEMORY_ALLOCATION, Hob.Raw)) != NULL) {
        if (CompareGuid (&Hob.MemoryAllocationModule->MemoryAllocationHeader.Name, &gTraceHubDebugDataGuid)) {
            //TraceHub PeiDebugData Hob Found
            return 1;
        }
        Hob.Raw = GET_NEXT_HOB (Hob);
    }
    
    return 0;
}

#ifndef EFIx64
/**
  Creates memory for TraceHub Debugger data in Hob
   
   Allocates memory for Debugger data. Initializes the Memory. Creates Hob 
   in HobList to store the BaseAddress of the memory in Hob.

  @param PeiServices - Pointer to Pei services

  @return EFI_STATUS
*/
EFI_STATUS
DebugSupportCreateHob (
   IN EFI_PEI_SERVICES **PeiServices
)
{
    EFI_STATUS              Status;
    EFI_PHYSICAL_ADDRESS    TraceDebugDataBaseaddr = 0;
    TH_DEBUGDATA            *ThPeiDebugDataBaseAddress;
    TH_PEI_DEBUGDATA        *ThPeiDebugDataBaseAddressOld;
    VOID                    *Mailbox;
    EFI_PHYSICAL_ADDRESS    PeiDebugDataBaseAddressOld = 0;
    UINTN                   GlobalBufSize = 0;
    IA32_DESCRIPTOR            IdtDescriptor;
    IA32_IDT_GATE_DESCRIPTOR   *IdtEntry;
    
    if(CheckThDebugHob()) {
        //If Hob is already created, then return.
        return EFI_ABORTED;
    }
    
    //Get the TracHub Debug data stored in Pei before Mem Init
    PeiDebugDataBaseAddressOld = (EFI_PHYSICAL_ADDRESS)GetThPeiDbgDataPointerFromIdtEntry();
    Mailbox = (VOID *)(UINTN)PeiDebugDataBaseAddressOld;
    
    ThPeiDebugDataBaseAddressOld = (TH_PEI_DEBUGDATA *)Mailbox;
    
    GlobalBufSize = sizeof(TH_DEBUGDATA);
    
    //Allocate memory for size GlobalBufSize
    Status = (*PeiServices)->AllocatePages (
                              PeiServices,
                              EfiReservedMemoryType,
                              EFI_SIZE_TO_PAGES ((UINT32)GlobalBufSize + sizeof(VOID*)),
                              &TraceDebugDataBaseaddr);

    if(EFI_ERROR(Status)) {
        return EFI_ABORTED;
    }

    (*PeiServices)->SetMem((VOID *)(UINTN)TraceDebugDataBaseaddr, GlobalBufSize, 0);
    
    //Build Hob to store Allocated Memory address
    Status = PeiBuildHobMemoryAllocation (
                 PeiServices,
                 TraceDebugDataBaseaddr,
                 EFI_SIZE_TO_PAGES ((UINT32)GlobalBufSize) * EFI_PAGE_SIZE,
                 &gTraceHubDebugDataGuid,
                 EfiRuntimeServicesData);

    if(EFI_ERROR(Status)) {
        return EFI_ABORTED;
    }

    ThPeiDebugDataBaseAddress = (TH_DEBUGDATA *)(UINTN)TraceDebugDataBaseaddr;
    SetThPeiDbgDataPointerInIdtEntry((VOID *)ThPeiDebugDataBaseAddress);

    AsmReadIdtr (&IdtDescriptor);
    IdtEntry = (IA32_IDT_GATE_DESCRIPTOR *) IdtDescriptor.Base;
    IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.Reserved_0  = 0;
    
    ThPeiDebugDataBaseAddress->Signature1 = 0x494D4124;   //"$AMI"
    ThPeiDebugDataBaseAddress->Signature2 = 0x44485424;   //"$THD"
    
    Status = MemoryDiscoveredNotify(PeiServices);
    
    PatchPeiDxeDbgData((UINTN)ThPeiDebugDataBaseAddressOld, (UINTN)ThPeiDebugDataBaseAddress);

    return EFI_SUCCESS;
}
#endif

/**
  This function is used to set up debug environment for Sec and Pei phase.
  If InitFlag is DEBUG_AGENT_INIT_PREMEM_SEC, it will override IDT table 
  entries with interrupt handlers.
  It will set up debug agent Mailbox in cache-as-ramfrom. It will be called before
  physical memory is ready.
  If InitFlag is DEBUG_AGENT_INIT_POSTMEM_SEC, debug agent will build one GUIDed
  HOB to copy debug agent Mailbox. It will be called after physical memory is ready.

  This function is used to set up debug environment to support source level debugging.
  If certain Debug Agent Library instance has to save some private data in the stack,
  this function must work on the mode that doesn't return to the caller, then
  the caller needs to wrap up all rest of logic after InitializeDebugAgent() into one
  function and pass it into InitializeDebugAgent(). InitializeDebugAgent() is
  responsible to invoke the passing-in function at the end of InitializeDebugAgent().

  If the parameter Function is not NULL, Debug Agent Libary instance will invoke it by
  passing in the Context to be its parameter.

  If Function() is NULL, Debug Agent Library instance will return after setup debug
  environment.

  @param InitFlag     Init flag is used to decide initialize process.
  @param Context      Context needed according to InitFlag.
  @param Function     Continue function called by debug agent library; it was
                           optional.

  @return None
*/
VOID
EFIAPI
InitializeDebugAgent (
    IN UINT32                InitFlag,
    IN VOID                  *Context, OPTIONAL
    IN DEBUG_AGENT_CONTINUE  Function  OPTIONAL
)
{
    //EFI_PHYSICAL_ADDRESS    PeiDebugDataBaseAddress = 0;
    //UINTN                   ThIdtPeiDebugDataBaseAddress = 0;
#ifndef EFIx64
    EFI_STATUS              Status;
    IA32_DESCRIPTOR         IdtDescriptor;
    TH_DBG_CONTEXT_BUF      *pDbgContext;
    EFI_PEI_SERVICES        **PeiServices;
    TH_DEBUGDATA            *ThDbgDataBaseAddr;
    IA32_IDT_GATE_DESCRIPTOR   *IdtEntry;    
    UINT32 PreMemSig;
#endif

    switch (InitFlag) {

    case DEBUG_AGENT_INIT_PREMEM_SEC:
#ifndef EFIx64
        if(Context == NULL) {
            return;
        }
        
        PatchDbgIntrHandler();
        PreMemSig = 0x45525024;                     //Signature to identify InitializeDebugAgent done for PreMem - $PRE 
        //Store the base address in IDT entry 34
        SetThPeiDbgDataPointerInIdtEntry((VOID *)&PreMemSig);   //Setting the signature in IDT34
        AsmReadIdtr (&IdtDescriptor);
        IdtEntry = (IA32_IDT_GATE_DESCRIPTOR *) IdtDescriptor.Base;
        IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.Reserved_0  = 0;
#endif
        break;

    case DEBUG_AGENT_INIT_POSTMEM_SEC:
#ifndef EFIx64
        PatchDbgIntrHandler();
        //install the VectorHandoffInfoPpi to tell other driver do not modify the IDT 1 and 3 entry.
        Status = DbgInstallVectorHandoffInfoPpi();
        
        AsmReadIdtr (&IdtDescriptor);
        PeiServices = (EFI_PEI_SERVICES **) (*(UINTN*)(IdtDescriptor.Base - sizeof (UINTN)));
        Status = DebugSupportCreateHob(PeiServices);
        if(!EFI_ERROR(Status)) {
            ThDbgDataBaseAddr = (TH_DEBUGDATA *)GetTraceHubDbgDataBaseAddress();
            pDbgContext = (TH_DBG_CONTEXT_BUF *)ThDbgDataBaseAddr->DbgContext;
            
            pDbgContext->ThDbgContext.pThDbgrIfc->SendPhaseNotify(ID_POSTMEMSEC);
        }
#endif
        break;
        
    case DEBUG_AGENT_INIT_THUNK_PEI_IA32TOX64:
        PatchDbgIntrHandler();
        //TBD - Need to add support. Not tested.
        break;
        
    default:

        DEBUG ((EFI_D_ERROR, "Debug Agent: The InitFlag value is not allowed!\n"));
        CpuDeadLoop ();
        break;
    }
    //
    // If Function is not NULL, invoke it always whatever debug agent was initialized successfully or not.
    //
    if (Function != NULL) {
        Function (Context);
    }
}

#pragma optimize( "", on )

//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
