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
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Efi.h>
#include <Token.h>
#include <AmiDxeLib.h>
#include <OemSwSmiValues.h>
#include <Protocol/SmmCpu.h>
#include <Protocol/SmmBase2.h>
#include <Protocol/SmmSwDispatch2.h>
#include <Protocol/OemSwSmiDispatchProtocol.h>
#include <Library\LEMNvramLib.h>
#include <Protocol/AmiSmmCommunication.h>

//LEM_D20140624_FL_SetupSecurity -Start    
#if defined LEMSetVariableCtl_SUPPORT && LEMSetVariableCtl_SUPPORT == 1
#include <Protocol\SmmServiceProtocol.h> 
GET_SET_IN_LENOVO_SMI_PROTOCOL *mGetSetInLenovoSmiProtocol = NULL;
#endif    
//LEM_D20140624_FL_SetupSecurity -End   

AMI_NVRAM_CONTROL_PROTOCOL *NvramControl = NULL;

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

typedef struct _OEM_SWSMI_DISPATCH_LINK OEM_SWSMI_DISPATCH_LINK;
struct _OEM_SWSMI_DISPATCH_LINK {
    IN OEM_SWSMI_DISPATCH_LINK            *Link;
    IN EFI_OEM_SWSMI_DISPATCH_CONTEXT   DispatchContext;
};

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_SMM_CPU_PROTOCOL            *gSmmCpu = NULL;
AMI_SMM_COMMUNICATION_PROTOCOL  *gAmiSmmCommunication = NULL;
OEM_SWSMI_DISPATCH_LINK         *gOemSwSmiDispatchHead = NULL;
OEM_SWSMI_DISPATCH_LINK         *gOemSwSmiDispatchTail = NULL;
EFI_OEM_SWSMI_CPU_STATE         *gLnvToolsCpuState = NULL;
BOOLEAN                         gIsLnvToolSwSmi = FALSE;
EFI_HANDLE                      gOemSwSmiDispatchHandle;
BOOLEAN                         gUseAmiNewComm = FALSE;

EFI_OEM_SWSMI_DISPATCH_PROTOCOL gOemSwSmiDispatchProtocol;

/**
    AddLink
        Create and add link to specified list.
        
        Here is the control flow of this function:
              1. Allocate Link in Smm Pool.
              2. Add Link to end.
              3. Return Link address.
    
    @param UINT32       Size,
    @param VOID         **Head,
    @param VOID         **Tail
    
    @retval VOID*
    
**/
VOID* AddLink(
    IN UINT32       Size,
    IN VOID         **Head,
    IN VOID         **Tail
)
{
    VOID *Link;

    if (pSmst->SmmAllocatePool(EfiRuntimeServicesData, Size, &Link) != EFI_SUCCESS) return 0;

    ((OEM_SWSMI_DISPATCH_LINK*)Link)->Link = 0;
    
    if (*Head == NULL)
    {
        *Head = *Tail = Link;
    }
    else
    {
        ((OEM_SWSMI_DISPATCH_LINK*)*Tail)->Link = Link;
        *Tail = Link;
    }

    return Link;
}

/**
    RemoveLink
        Remove link from specified list.
        
        Here is the control flow of this function:
              1. Search link list for Link.
              2. Remove link from list.
              3. Free link.
    
    @param EFI_HANDLE   Handle,
    @param VOID         **Head,
    @param VOID         **Tail
    
    @retval BOOLEAN
        TRUE if link was removed. FALSE if link not in the list.
    
**/
BOOLEAN RemoveLink(
    IN EFI_HANDLE   Handle,
    IN VOID         **Head,
    IN VOID         **Tail
)
{
    //GENERIC_LINK *PrevLink, *Link;
    OEM_SWSMI_DISPATCH_LINK  *PrevLink, *Link;

    PrevLink = *Head;

    // Is link first. Link address is the same as the Handle.
    if (((OEM_SWSMI_DISPATCH_LINK*)*Head) == Handle)
    {
        if (PrevLink == *Tail) *Tail = 0; // If Tail = Head, then 0.
        *Head = PrevLink->Link;
        pSmst->SmmFreePool(PrevLink);
        return TRUE;
    }

    // Find Link.
    for (Link = PrevLink->Link; Link; PrevLink = Link, Link = Link->Link)
    {
        if (Link == Handle)     // Link address is the same as the Handle.
        {
            if (Link == *Tail) *Tail = PrevLink;
            PrevLink->Link = Link->Link;
            pSmst->SmmFreePool(Link);
            return TRUE;
        }
    }

    return FALSE;
}

/**
    OemSwSmiRegister
        Register a Link on ACPI enable SMI.
        
        Here is the control flow of this function:
              1. Verify if Context if valid. If invalid,
                 return EFI_INVALID_PARAMETER.
              2. Allocate structure and add to link list.
              3. Fill link.
              4. Enable Smi Source.
    
    @param EFI_OEM_SWSMI_DISPATCH_PROTOCOL  *This,
    @param EFI_OEM_SWSMI_DISPATCH_CONTEXT     *DispatchContext,
    @param EFI_HANDLE                       *Handle
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
OemSwSmiRegister(
    IN EFI_OEM_SWSMI_DISPATCH_PROTOCOL  *This,
    IN EFI_OEM_SWSMI_DISPATCH_CONTEXT     *DispatchContext,
    IN EFI_HANDLE                       *Handle
)
{
    OEM_SWSMI_DISPATCH_LINK *NewLink;

    NewLink = AddLink(sizeof(OEM_SWSMI_DISPATCH_LINK), \
                             &gOemSwSmiDispatchHead, \
                             &gOemSwSmiDispatchTail);
    if (!NewLink) return EFI_OUT_OF_RESOURCES;

    NewLink->DispatchContext = *DispatchContext;
    *Handle = NewLink;

    return EFI_SUCCESS;
}

/**
    OemSwSmiUnRegister
        Unregister a Link on ACPI enable SMI.
        
        Here is the control flow of this function:
              1. Remove link. If no link, return EFI_INVALID_PARAMETER.
              2. Disable SMI Source if no other handlers using source.
              3. Return EFI_SUCCESS.
    
    @param EFI_OEM_SWSMI_DISPATCH_PROTOCOL   *This,
    @param EFI_HANDLE                        Handle
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
OemSwSmiUnRegister(
    IN EFI_OEM_SWSMI_DISPATCH_PROTOCOL   *This,
    IN EFI_HANDLE                        Handle
)
{
    if (!RemoveLink(Handle, &gOemSwSmiDispatchHead, &gOemSwSmiDispatchTail))
        return EFI_INVALID_PARAMETER;
    return EFI_SUCCESS;
}

/**
    OemSwSmiGetCpuSaveState
    
    @param VOID                 *CommBuffer,
    @param EFI_OEM_SWSMI_CPU_STATE *pCpuSaveState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
OemSwSmiGetCpuSaveState(
    IN VOID                 *CommBuffer,
    EFI_OEM_SWSMI_CPU_STATE *pCpuSaveState
)
{
    EFI_STATUS  Status = EFI_SUCCESS;

    if(pCpuSaveState == NULL)
        return EFI_INVALID_PARAMETER;


    if(gUseAmiNewComm){
        if(gAmiSmmCommunication == NULL) return EFI_NOT_READY;
    }else{
        if(gSmmCpu == NULL) return EFI_NOT_READY;
    }

    gLnvToolsCpuState = NULL;
    gIsLnvToolSwSmi   = FALSE;

    if( gUseAmiNewComm == TRUE )
    {
        AMI_SMM_COMM_BUFFER_X86_REGISTERS   Registers;

        Status = gAmiSmmCommunication->GetRegisterBlock(
                                    gAmiSmmCommunication,
                                    (UINT32)((EFI_SMM_SW_CONTEXT*)CommBuffer)->CommandPort,
                                    &Registers );
        if( EFI_ERROR(Status) )
            return Status;
        
        pCpuSaveState->RegEAX = (UINT32)Registers.Rax;
        //sync
        //for LnvOemSwSmiLib
        pCpuSaveState->RegEAX2 = pCpuSaveState->RegEAX;
        
        pCpuSaveState->RegEBX = (UINT32)Registers.Rbx;
        
        if( ((pCpuSaveState->RegEAX & 0xFF) == 0x40) && (pCpuSaveState->RegEBX == 0xA555AABB))
        {
            gLnvToolsCpuState = \
                    (EFI_OEM_SWSMI_CPU_STATE *)( (UINTN)(pCpuSaveState->RegEBX) + sizeof(UINT32) );
            MemCpy(pCpuSaveState, gLnvToolsCpuState, sizeof(EFI_OEM_SWSMI_CPU_STATE));
            gIsLnvToolSwSmi = TRUE;
        }
        else
        {
            pCpuSaveState->RegECX = (UINT32)Registers.Rcx;
            pCpuSaveState->RegEDX = (UINT32)Registers.Rdx;
            pCpuSaveState->RegESI = (UINT32)Registers.Rsi;
            pCpuSaveState->RegEDI = (UINT32)Registers.Rdi;
        }
    }else{
        UINTN                   Cpu = (UINTN)-1;
        
        Cpu = ((EFI_SMM_SW_CONTEXT*)CommBuffer)->SwSmiCpuIndex;
    
    
        Status = gSmmCpu->ReadSaveState ( gSmmCpu, \
                                          4, \
                                          EFI_SMM_SAVE_STATE_REGISTER_RAX, \
                                          Cpu, \
                                          &(pCpuSaveState->RegEAX) );
        if(EFI_ERROR(Status)) return EFI_NOT_FOUND; //Avoid the assert
        //sync
        //for LnvOemSwSmiLib
        pCpuSaveState->RegEAX2 = pCpuSaveState->RegEAX;
    
        Status = gSmmCpu->ReadSaveState ( gSmmCpu, \
                                          4, \
                                          EFI_SMM_SAVE_STATE_REGISTER_RBX, \
                                          Cpu, \
                                          &(pCpuSaveState->RegEBX) );
        if(EFI_ERROR(Status)) return EFI_NOT_FOUND; //Avoid the assert


        if( ((pCpuSaveState->RegEAX & 0xFF) == 0x40) && (pCpuSaveState->RegEBX == 0xA555AABB))
        {
            gLnvToolsCpuState = \
                    (EFI_OEM_SWSMI_CPU_STATE *)( (UINTN)(pCpuSaveState->RegEBX) + sizeof(UINT32) );
            MemCpy(pCpuSaveState, gLnvToolsCpuState, sizeof(EFI_OEM_SWSMI_CPU_STATE));
            gIsLnvToolSwSmi = TRUE;
        }
        else
        {
            Status = gSmmCpu->ReadSaveState ( gSmmCpu, \
                                              4, \
                                              EFI_SMM_SAVE_STATE_REGISTER_RCX, \
                                              Cpu, \
                                              &(pCpuSaveState->RegECX) );
            if(EFI_ERROR(Status)) return EFI_NOT_FOUND; //Avoid the assert
        
            Status = gSmmCpu->ReadSaveState ( gSmmCpu, \
                                              4, \
                                              EFI_SMM_SAVE_STATE_REGISTER_RDX, \
                                              Cpu, \
                                              &(pCpuSaveState->RegEDX) );
            if(EFI_ERROR(Status)) return EFI_NOT_FOUND; //Avoid the assert
        
            Status = gSmmCpu->ReadSaveState ( gSmmCpu, \
                                              4, \
                                              EFI_SMM_SAVE_STATE_REGISTER_RSI, \
                                              Cpu, \
                                              &(pCpuSaveState->RegESI) );
            if(EFI_ERROR(Status)) return EFI_NOT_FOUND; //Avoid the assert
        
            Status = gSmmCpu->ReadSaveState ( gSmmCpu, \
                                              4, \
                                              EFI_SMM_SAVE_STATE_REGISTER_RDI, \
                                              Cpu, \
                                              &(pCpuSaveState->RegEDI) );
            if(EFI_ERROR(Status)) return EFI_NOT_FOUND; //Avoid the assert
        
            Status = gSmmCpu->ReadSaveState ( gSmmCpu, \
                                              4, \
                                              EFI_SMM_SAVE_STATE_REGISTER_ES, \
                                              Cpu, \
                                              &(pCpuSaveState->RegES) );
            if(EFI_ERROR(Status)) return EFI_NOT_FOUND; //Avoid the assert
        
            Status = gSmmCpu->ReadSaveState ( gSmmCpu, \
                                              4, \
                                              EFI_SMM_SAVE_STATE_REGISTER_DS, \
                                              Cpu, \
                                              &(pCpuSaveState->RegDS) );
            if(EFI_ERROR(Status)) return EFI_NOT_FOUND; //Avoid the assert
        }
    }
    
    return Status;
}

/**
    OemSwSmiSetCpuSaveState
    
    @param VOID                 *CommBuffer,
    @param EFI_OEM_SWSMI_CPU_STATE *pCpuSaveState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
OemSwSmiSetCpuSaveState(
    IN VOID                 *CommBuffer,
    IN EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    if(pCpuSaveState == NULL)
        return EFI_INVALID_PARAMETER;


    if(gUseAmiNewComm){
        if(gAmiSmmCommunication == NULL) return EFI_NOT_READY;
    }else{
        if(gSmmCpu == NULL) return EFI_NOT_READY;
    }

    if(gIsLnvToolSwSmi)
        MemCpy(gLnvToolsCpuState, pCpuSaveState, sizeof(EFI_OEM_SWSMI_CPU_STATE));
    else if(gUseAmiNewComm){
        AMI_SMM_COMM_BUFFER_X86_REGISTERS   Registers;
        
        Registers.Rax = (UINT64)pCpuSaveState->RegEAX;
        Registers.Rbx = (UINT64)pCpuSaveState->RegEBX;
        Registers.Rcx = (UINT64)pCpuSaveState->RegECX;
        Registers.Rdx = (UINT64)pCpuSaveState->RegEDX;
        Registers.Rsi = (UINT64)pCpuSaveState->RegESI;
        Registers.Rdi = (UINT64)pCpuSaveState->RegEDI;
        
        Status = gAmiSmmCommunication->SetRegisterBlock(
                                    gAmiSmmCommunication,
                                    (UINT32)((EFI_SMM_SW_CONTEXT*)CommBuffer)->CommandPort,
                                    &Registers );
    }
    else
    {
        UINT32      TempRegV32 = 0;
        UINTN        Cpu = (UINTN)-1;
                
        Cpu = ((EFI_SMM_SW_CONTEXT*)CommBuffer)->SwSmiCpuIndex;
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] Cpu = %x \n", Cpu));
        
        TempRegV32 = pCpuSaveState->RegEAX;
        Status = gSmmCpu->WriteSaveState (  gSmmCpu, \
                                            4, \
                                            EFI_SMM_SAVE_STATE_REGISTER_RAX, \
                                            Cpu, \
                                            &TempRegV32 );
        
        TempRegV32 = pCpuSaveState->RegEBX;
        Status = gSmmCpu->WriteSaveState (  gSmmCpu, \
                                            4, \
                                            EFI_SMM_SAVE_STATE_REGISTER_RBX, \
                                            Cpu, \
                                            &TempRegV32 );

        TempRegV32 = pCpuSaveState->RegECX;
        Status = gSmmCpu->WriteSaveState (  gSmmCpu, \
                                            4, \
                                            EFI_SMM_SAVE_STATE_REGISTER_RCX, \
                                            Cpu, \
                                            &TempRegV32 );

        TempRegV32 = pCpuSaveState->RegEDX;
        Status = gSmmCpu->WriteSaveState (  gSmmCpu, \
                                            4, \
                                            EFI_SMM_SAVE_STATE_REGISTER_RDX, \
                                            Cpu, \
                                            &TempRegV32 );
        TempRegV32 = pCpuSaveState->RegESI;
        Status = gSmmCpu->WriteSaveState (  gSmmCpu, \
                                            4, \
                                            EFI_SMM_SAVE_STATE_REGISTER_RSI, \
                                            Cpu, \
                                            &TempRegV32 );   
        TempRegV32 = pCpuSaveState->RegEDI;
        Status = gSmmCpu->WriteSaveState (  gSmmCpu, \
                                            4, \
                                            EFI_SMM_SAVE_STATE_REGISTER_RDI, \
                                            Cpu, \
                                            &TempRegV32 );
        TempRegV32 = pCpuSaveState->RegES;
        Status = gSmmCpu->WriteSaveState (  gSmmCpu, \
                                            4, \
                                            EFI_SMM_SAVE_STATE_REGISTER_ES, \
                                            Cpu, \
                                            &TempRegV32 );
        TempRegV32 = pCpuSaveState->RegDS;
        Status = gSmmCpu->WriteSaveState (  gSmmCpu, \
                                            4, \
                                            EFI_SMM_SAVE_STATE_REGISTER_DS, \
                                            Cpu, \
                                            &TempRegV32 );
    }

    return Status;
}

/**
    OemSwSmiDispatchHandler
    
    @param EFI_HANDLE                  DispatchHandle,
    @param VOID                        *Context OPTIONAL,
    @param OUT VOID                     *CommBuffer OPTIONAL,
    @param OUT UINTN                    *CommBufferSize OPTIONAL
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
OemSwSmiDispatchHandler(
    IN  EFI_HANDLE                  DispatchHandle,
    IN  VOID                        *Context OPTIONAL,
    IN OUT VOID                     *CommBuffer OPTIONAL,
    IN OUT UINTN                    *CommBufferSize OPTIONAL
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    OEM_SWSMI_DISPATCH_LINK *Link = NULL;
    EFI_OEM_SWSMI_CPU_STATE CpuSaveState;
    UINTN                   SwSmiValue = 0;
    UINTN                   Cpu = (UINTN)-1;
//LEM_D20140624_FL_SetupSecurity -Start    
#if defined LEMSetVariableCtl_SUPPORT && LEMSetVariableCtl_SUPPORT == 1
    EFI_GUID    gEfiIsInLenovoSmiProtocolGuid = EFI_IS_IN_LENOVO_SMI_PROTOCOL_GUID;
#endif 
//LEM_D20140624_FL_SetupSecurity -End  

    Cpu = ((EFI_SMM_SW_CONTEXT*)CommBuffer)->SwSmiCpuIndex;
    if(Cpu == (UINTN)-1)
        return Status;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SMI Cpu = %x \n",Cpu));
    
    MemSet(&CpuSaveState, sizeof(EFI_OEM_SWSMI_CPU_STATE), 0);
    Status = OemSwSmiGetCpuSaveState(CommBuffer, &CpuSaveState);
    if(EFI_ERROR(Status)) return EFI_SUCCESS;
    
    // for some variable which no runtime attribute.
    NvramControl = GetSmstConfigurationTable(&AmiNvramControlProtocolGuid);
    if(NvramControl) NvramControl->ShowBootTimeVariables(TRUE);
    
//LEM_D20140624_FL_SetupSecurity -Start
#if defined LEMSetVariableCtl_SUPPORT && LEMSetVariableCtl_SUPPORT == 1
    Status = pSmst->SmmLocateProtocol(&gEfiIsInLenovoSmiProtocolGuid, NULL, &mGetSetInLenovoSmiProtocol);
    if(EFI_ERROR(Status)) mGetSetInLenovoSmiProtocol = NULL;
    if(mGetSetInLenovoSmiProtocol) mGetSetInLenovoSmiProtocol->SetInLenovoSmi(TRUE);
#endif    
//LEM_D20140624_FL_SetupSecurity -End
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] OEM BIOS Services Input EAX = %xh, EBX = %xh \n",CpuSaveState.RegEAX,CpuSaveState.RegEBX));
    for (Link = gOemSwSmiDispatchHead; Link; Link = Link->Link)
    {
        SwSmiValue = CpuSaveState.RegEAX;
        switch(Link->DispatchContext.SwSmiValueWidth)
        {
            case OemSwSmiValueWidthByte:
                SwSmiValue &= 0x000000FF;
                break;

            case OemSwSmiValueWidthWord:
                SwSmiValue &= 0x0000FFFF;
                break;

            case OemSwSmiValueWidthDword:
                SwSmiValue &= 0xFFFFFFFF;
                break;

            default:
                SwSmiValue &= 0xFFFFFFFF;
                break;
        }
        
        if(SwSmiValue == Link->DispatchContext.OemSwSmiValue)
        {
            Status = Link->DispatchContext.OemSwSmiHandler(&CpuSaveState);
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] OEM BIOS Services OutPut EAX = %xh, EBX = %xh, ECX = %xh, EDX = %xh \n",CpuSaveState.RegEAX,CpuSaveState.RegEBX,CpuSaveState.RegECX,CpuSaveState.RegEDX));
            OemSwSmiSetCpuSaveState(CommBuffer, &CpuSaveState);
            break;
        }
    }
    
//LEM_D20140624_FL_SetupSecurity -Start
#if defined LEMSetVariableCtl_SUPPORT && LEMSetVariableCtl_SUPPORT == 1
    if(mGetSetInLenovoSmiProtocol) mGetSetInLenovoSmiProtocol->SetInLenovoSmi(FALSE);
#endif
    //LEM_D20140624_FL_SetupSecurity -End
    
    if(NvramControl) NvramControl->ShowBootTimeVariables(FALSE);
    
    return Status;
}

/**
    InSmmFunction
        Install Lenovo Setup SMI Handlers.
        
    @param EFI_HANDLE ImageHandle,
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
InSmmFunction(
    EFI_HANDLE ImageHandle,
    EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_HANDLE  Handle;
    UINT32      Index;
    EFI_HANDLE  DummyHandle = NULL;
    EFI_STATUS  Status;

    EFI_SMM_SW_DISPATCH2_PROTOCOL    *pSwDispatch = NULL;
    EFI_SMM_SW_REGISTER_CONTEXT      SwContext;
    EFI_SMM_BASE2_PROTOCOL           *pSmmBase2 = NULL;
    UINTN                            *pSwSmiValue = gOemSwSmiValueListTbl;
    
    InitAmiSmmLib( ImageHandle, SystemTable );

    Status = pSmst->SmmLocateProtocol( \
                        &gEfiSmmSwDispatch2ProtocolGuid, NULL, &pSwDispatch);
    if (EFI_ERROR(Status)) return EFI_SUCCESS;

    Index = PcdGet32(AmiPcdSmmCommInterfaceProperties);
    Index &= AMI_SMM_COMMUNICATION_PROPERTY_NEW_STYLE_INTERFACE_SUPPORT;
    if( Index == AMI_SMM_COMMUNICATION_PROPERTY_NEW_STYLE_INTERFACE_SUPPORT )
    {
        gUseAmiNewComm = TRUE;
        Status = pSmst->SmmLocateProtocol(
                        &gAmiSmmCommunicationProtocolGuid,
                        NULL,
                        (VOID**)&gAmiSmmCommunication );
    }
    else
    {
        gUseAmiNewComm = FALSE;
        Status = pSmst->SmmLocateProtocol(
                        &gEfiSmmCpuProtocolGuid,
                        NULL,
                        (VOID**)&gSmmCpu );
    }
    if(EFI_ERROR(Status))   return EFI_SUCCESS;
    
    for (; *pSwSmiValue != 0xFFFFFFFF;  pSwSmiValue++)
    {
        SwContext.SwSmiInputValue = *pSwSmiValue;
        Status  = pSwDispatch->Register(pSwDispatch, OemSwSmiDispatchHandler,
                                                     &SwContext, &Handle);
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] Register SMI(0x%x) = %r \n",SwContext.SwSmiInputValue, Status));
    }

    gOemSwSmiDispatchProtocol.Register = OemSwSmiRegister;
    gOemSwSmiDispatchProtocol.UnRegister = OemSwSmiUnRegister;

    Status = pSmst->SmmInstallProtocolInterface (
                    &gOemSwSmiDispatchHandle,
                    &gEfiOemSwSmiDispatchProtocolGuid,
                    EFI_NATIVE_INTERFACE,
                    &gOemSwSmiDispatchProtocol
                    );

    return EFI_SUCCESS;
}

/**
    OemSwSmiDispatchEntryPoint
        
    @param EFI_HANDLE ImageHandle,
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
OemSwSmiDispatchEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    InitAmiLib(ImageHandle,SystemTable);
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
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
