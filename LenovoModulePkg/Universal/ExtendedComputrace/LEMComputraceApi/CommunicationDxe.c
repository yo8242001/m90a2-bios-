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
#include "LEMComputraceApi.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
EFI_SMM_COMMUNICATION_PROTOCOL  *gSmmCommunication = NULL;
VOID                            *CommunicateBuffer = NULL;
EFI_SMM_COMMUNICATE_HEADER      *SmmCommunicateHeader = NULL;
CPT_SMM_COMMUNICATE_DATA        *CptSmmCommunicateData = NULL;
BOOLEAN                         bAfterDxePhase = FALSE;

EFI_GUID gEfiSmmCommunicationProtocolGuid = EFI_SMM_COMMUNICATION_PROTOCOL_GUID;

#define SMM_CPT_COMMUNICATE_SIZE (OFFSET_OF(EFI_SMM_COMMUNICATE_HEADER, Data) + sizeof(CPT_SMM_COMMUNICATE_DATA))


/**
    Cpt Smm Communicate Interface
    
    @param UINT8  FunctionNumber
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CptSmmCommunicateInterface(
  IN     UINT8  FunctionNumber
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       CommunicateBufferSize = SMM_CPT_COMMUNICATE_SIZE;
    UINTN                       BufferSize;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] CptSmmCommunicateInterface entry \n"));
    
    if(bAfterDxePhase == FALSE) return EFI_NOT_READY;
    
    if(gSmmCommunication == NULL)
    {
        Status = pBS->LocateProtocol(&gEfiSmmCommunicationProtocolGuid, NULL, (VOID **)&gSmmCommunication);
        LEM_DEBUG (( DEBUG_VERBOSE, "  Locate gEfiSmmCommunicationProtocolGuid %r \n",Status));
        if(EFI_ERROR(Status)){
            gSmmCommunication = NULL;
            return Status;
        }
        
        BufferSize = SMM_CPT_COMMUNICATE_SIZE;
        CommunicateBuffer = NULL;
        Status = pBS->AllocatePool(
                        EfiRuntimeServicesData,
                        BufferSize,
                        &CommunicateBuffer );
        MemSet( CommunicateBuffer, BufferSize, 0 );
        SmmCommunicateHeader = (EFI_SMM_COMMUNICATE_HEADER *)CommunicateBuffer;
        CptSmmCommunicateData = (CPT_SMM_COMMUNICATE_DATA *)SmmCommunicateHeader->Data;
    }
    
    if((gSmmCommunication == NULL) || (SmmCommunicateHeader == NULL) || (CptSmmCommunicateData == NULL) )
        return EFI_INVALID_PARAMETER;
    
    SmmCommunicateHeader->MessageLength  = sizeof(CPT_SMM_COMMUNICATE_DATA);
    pBS->CopyMem(&SmmCommunicateHeader->HeaderGuid, &gLEMComputraceSmmCommunicationGuid, sizeof(EFI_GUID));
    
    CptSmmCommunicateData->Signature = '$CPT';
    CptSmmCommunicateData->FunctionNumber = FunctionNumber;
    
    Status = gSmmCommunication->Communicate(gSmmCommunication, CommunicateBuffer, &CommunicateBufferSize);
    Status = CptSmmCommunicateData->Function_Status;
    
    LEM_DEBUG (( DEBUG_INFO, "[LEM] CptSmmCommunicateInterface FunctionNumber %x %r \n",FunctionNumber,Status));
    return Status;
}

/**
    Cpt Smm Communication
    
    @param EFI_EVENT    Event
    @param VOID         *Context
    
    @retval VOID
    
**/
VOID CptSmmCommunication(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    bAfterDxePhase = TRUE;
    
    return;
}

/**
    Cpt Register Protocol Notify
    
    @param EFI_GUID pProtocol
    
    @retval VOID
    
**/
void
CptRegisterProtocolNotify(
    EFI_GUID pProtocol
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_EVENT                   Event;
    VOID                        *Registration;
    
    
    Status = RegisterProtocolCallback(
            &pProtocol,
            CptSmmCommunication,
            NULL, &Event, &Registration
    );
    
    return;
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
