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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <Efi.h>
#include <Token.h>
#include <Protocol\SMBios.h>
#include <Protocol\AmiSmbios.h>
#include <TimeStamp.h>
#include <Protocol\BootManagerPolicy.h>
#include <IndustryStandard\SmBios.h>
#include "SmbiosElogSupport.h"
#include "SmbiosElogType15.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern  EFI_GUID    gLEMFastbootBeforeTseHandshakeGuid;
static BOOLEAN Type15CallbackRegistered = FALSE;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
UINT8    *AccessMethodAddress = NULL;
//#define EFI_EVENT_LOG_TYPE_POST_ERROR                       0x08
UINT32  EvtLogPostErrorTotalNum = 0;
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
VOID
AccessMethodAddressInit(
  IN UINT8      *AccessMethodAddress,
  IN UINT16     TotalLength,
  IN UINT32     *EvtLogPostErrorTotalNum
);

/**
    Procedure:   AddSmBiosType15Structure
    Description:    
        
    @param[in] EFI_EVENT    Event,                       
    @param[in] VOID         *Context                   
    
    @retval VOID
    
**/
VOID
AddSmBiosType15Structure(
  IN EFI_EVENT    Event,
  IN VOID         *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    AMI_SMBIOS_PROTOCOL         *AmiSmbiosProtocol = NULL;
    UINT16                      Handle = -1;    // No available Handle
    SMBIOS_STRUCTURE            *SmbiosStrHdr = NULL;
    UINT16                      Size;
    UINT8                       Type15Buffer[sizeof(EFI_SYSTEM_EVENT_LOG_TYPE_15) + sizeof(SupportedEventLogTypesList) + 0x10];
    UINT16                      Type15Size = 0;
    
	if(!Type15CallbackRegistered){
	    
	Type15CallbackRegistered = TRUE;
    //EvtLogPostErrorTotalNum -> LogChangeToken
    AccessMethodAddressInit(AccessMethodAddress, FV_ERROR_LOGGING_SIZE, &EvtLogPostErrorTotalNum);
    
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if(EFI_ERROR(Status)) return;
    
    Status = AmiSmbiosProtocol->SmbiosReadStrucByType( 15, 1, (UINT8**)&SmbiosStrHdr, &Size);
    if(!EFI_ERROR(Status)){
        Handle = SmbiosStrHdr->Handle;
    }
    
    if(SmbiosStrHdr) pBS->FreePool(SmbiosStrHdr);
    
    SystemEventLogType15Table.LogChangeToken = EvtLogPostErrorTotalNum; //1
    SystemEventLogType15Table.AccessMethodAddress = (UINT32)AccessMethodAddress;
    
    pBS->CopyMem( &(Type15Buffer[0]),
            (UINT8*)(&SystemEventLogType15Table),
            sizeof(EFI_SYSTEM_EVENT_LOG_TYPE_15) 
         );
    
    // Followed immediately by the supported event types to complete the Type 15 Table.
    pBS->CopyMem( &(Type15Buffer[0]) + sizeof(EFI_SYSTEM_EVENT_LOG_TYPE_15),
                   (UINT8*)(&SupportedEventLogTypesList[0]),
                   sizeof(SupportedEventLogTypesList) 
                );
    
    pBS->SetMem(&(Type15Buffer[0]) + sizeof(EFI_SYSTEM_EVENT_LOG_TYPE_15) + sizeof(SupportedEventLogTypesList), 0x10, 0);
    
    Type15Size = sizeof(EFI_SYSTEM_EVENT_LOG_TYPE_15) + sizeof(SupportedEventLogTypesList) + 0x02;
    if(Handle != -1){
        //override
        Status = AmiSmbiosProtocol->SmbiosWriteStructure(Handle, &(Type15Buffer[0]), Type15Size);
    }else{
        //add
        Status = AmiSmbiosProtocol->SmbiosAddStructure( &(Type15Buffer[0]), Type15Size);
    }
	} //end of Type15CallbackRegistered check
    return;
}

/**
    Procedure:   SmbiosElogType15Main
    Description: SmbiosElogType15  Main
        
    @param void                          
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmbiosElogType15Main()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       Size = FV_ERROR_LOGGING_SIZE;
    EFI_EVENT                   Event;
    VOID                        *pRegistration;
    
    
    Status = pBS->AllocatePool(
                    EfiACPIMemoryNVS/*EfiRuntimeServicesData*/,
                    Size,
                    &AccessMethodAddress );
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SmbiosElogType15Main AllocatePool = %r \n",Status));
    if(EFI_ERROR(Status)) return Status;
    
    MemSet( AccessMethodAddress, Size, 0xFF );
    
    pRS->SetVariable( L"ElogType15AccessMethodAdd",
            &gLenovoGlobalVariableGuid,
            EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
            sizeof(UINT32),
            &((UINT32)AccessMethodAddress));
    
    //VOID HandoffToTse()
    Status = RegisterProtocolCallback(
            &gEfiBootManagerPolicyProtocolGuid, AddSmBiosType15Structure,
            NULL, &Event, &pRegistration
        );
    
    //FastBoot Patch for SMBIOS Type15---> 
    //Fast Boot
    Status = RegisterProtocolCallback(
            &gLEMFastbootBeforeTseHandshakeGuid, AddSmBiosType15Structure,
            NULL, &Event, &pRegistration
        );
    //FastBoot Patch for SMBIOS Type15<---
    
    return Status;
}

/**
    Procedure:   SmbiosElogType15_EntryPoint
    Description:  SmbiosElogType15_EntryPoint
        
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmbiosElogType15_EntryPoint(
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    Status = SmbiosElogType15Main();
    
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
