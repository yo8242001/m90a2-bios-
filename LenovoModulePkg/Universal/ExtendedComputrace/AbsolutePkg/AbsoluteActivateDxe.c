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
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AmiCspLib.h>
#include <GenericVar.h>
#include <Protocol\AmiSmbios.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

#pragma pack (1)

typedef struct {
    UINT32  RedirectBlockSize;   
    UINT8  Reserved;  
    UINT8  RedirectIp4AddrCnt; 
    UINT8  RedirectIp6AddrCnt; 
    UINT8  RedirectUrlCnt; 
    UINT8  VarLengthData[];
} ABT_REDIRECT_BLOCK;

typedef EFI_STATUS (EFIAPI *ABT_PERSISTENCE_CONTROL_PROTOCOL_ACTIVATE) ( VOID *This, UINT32 ServerId, ABT_REDIRECT_BLOCK *Redirect OPTIONAL); 
typedef EFI_STATUS (EFIAPI *ABT_PERSISTENCE_CONTROL_PROTOCOL_DEACTIVATE) ( VOID *This);
typedef EFI_STATUS (EFIAPI *ABT_PERSISTENCE_CONTROL_PROTOCOL_RESET) ( VOID *This);

typedef struct _ABT_PERSISTENCE_CONTROL_PROTOCOL {  
    ABT_PERSISTENCE_CONTROL_PROTOCOL_ACTIVATE Activate;   
    ABT_PERSISTENCE_CONTROL_PROTOCOL_DEACTIVATE Deactivate;   
    ABT_PERSISTENCE_CONTROL_PROTOCOL_RESET Reset; 
} ABT_PERSISTENCE_CONTROL_PROTOCOL;

typedef struct {   
    UINT32  ServerId;
    UINT32  TimeStamp;
    EFI_GUID        UUID;
    UINT8           UpdateIndex[4];
    UINT8           Type;
    union {
        struct {
            UINT8           RedirectIp4AddrCnt;
            UINT8           RedirectIp6AddrCnt;
            UINT8           RedirectUrlCnt;
        }   TypeA;
        struct {
            UINT8           Reserved[3];
        }   TypeB;
    }   
    TypeSpecific;
    UINT32  MessageSize;
    UINT8  Message[];
} ABT_MESSAGE_MAILBOX_VARIABLE; 

typedef struct {
  UINT8   MfgMode;
} LENOVO_ABT_MFG_ACTIVATE_ON;

#pragma pack()

typedef struct _ABT_STATE_VARIABLE{
UINT32 Flags;
UINT32 LastSecMsgTime;
UINT32 LastAuthBlobTime;
UINT8 ESN[20];
EFI_GUID UUID;
UINT32 ServerId;
UINT8 BootCount;
UINT8 MaxBootCount;
UINT8 Reserved[2];
UINT8 UpdateIndex[4];
UINT32 Checksum;
UINT8 RevokedKeysCnt;
UINT8 RedirectIp4AddrCnt;
UINT8 RedirectIp6AddrCnt;
UINT8 RedirectUrlCnt;
CHAR8 VarLengthData[];
} ABT_STATE_VARIABLE;

typedef struct _LENOVO_DATA {
  UINT8  ClientSalt[32];
  UINT8  SVPHash[32];
  UINT8  LastUpdateTime[7];
  UINT8  Respond;
  UINT8  SystemSVPStatus;
  UINT8  Flags;
} LENOVO_DATA;

// ABT Variable GUID.
#define ABT_VENDOR_GUID \
    {0xa0b1889e, 0x00eb, 0x445b, {0x8c, 0xa9, 0xe9, 0x1c, 0xe4, 0x3c, 0x90, 0x7d}}

#define ABT_MSG_MBOX_VAR_NAME L"MessageMailbox"

#define LENOVO_ABT_MFG_ACTIVATE_ON_VARIABLE_GUID {0xebb00766, 0xd649, 0x8936, { 0xde, 0x66, 0x0a, 0xa0, 0x9e, 0xb1, 0x98, 0xd7 }}

#define LENOVO_ABT_MFG_ACTIVATE_ON_VARIABLE_NAME  L"AbtMfgAct"


//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
#if defined Computrace_Version && Computrace_Version == 2
/**
    Procedure:   ComputraceAutoDisable
    Description: if MFGDone is clear, Reset the computrace
    
    @param SYSTEM_MANUFACTURER_SETTING   CurrentSystemManufacturerSetting
**/
VOID
ComputraceAutoDisable(
  ABT_PERSISTENCE_CONTROL_PROTOCOL *AbtPersistenceControl,
  UINT8                             CptActiveFlag
)
{
  //  ABT_PERSISTENCE_CONTROL_PROTOCOL *AbtPersistenceControl;
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT8                       CptAutoDisableFlag=0;
    UINTN                       CptAutoDisableSize = sizeof(UINT8);
    EFI_GUID                    CptAutoDisableGuid = {0xc94e6e1f, 0xa523, 0x43a1, 0x9a, 0x91, 0xa6, 0x59, 0x3e, 0xe, 0x8, 0x42};
    
    
   // Status = pBS->LocateProtocol(&gAbtPersistenceControlProtocolGuid, NULL, (VOID **)&AbtPersistenceControl);
   // LEM_ABT_DEBUG (( DEBUG_VERBOSE , "Bds  Locate AbtPersistenceControlProtocol %r \n" ,Status)) ;
    
    if(CptActiveFlag==1){
    Status = pRS->GetVariable(L"CptAutoDisableFlag", 
                               &CptAutoDisableGuid, 
                               NULL,
                               &CptAutoDisableSize, 
                               &CptAutoDisableFlag);
    LEM_ABT_DEBUG(( DEBUG_VERBOSE , "GetVariable  CptAutoDisableFlag %r \n" ,Status)) ;
    
    
    if((!EFI_ERROR(Status))&&(CptAutoDisableFlag==0x01)){//check AutoDisableFlag
        Status = AbtPersistenceControl->Reset(AbtPersistenceControl); //reset the computrace2.0
        LEM_ABT_DEBUG (( DEBUG_VERBOSE , "  RESET AbtPersistenceControlProtocol %r \n" ,Status)) ;
        
       if(!EFI_ERROR(Status)) { 
           CptAutoDisableFlag=0;
           Status = pRS->SetVariable(L"CptAutoDisableFlag", 
                                     &CptAutoDisableGuid, 
                                     EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                                     CptAutoDisableSize, 
                                     &CptAutoDisableFlag);
           LEM_ABT_DEBUG(( DEBUG_VERBOSE , "SetVariable  CptAutoDisableFlag %r \n" ,Status)) ;
           IoWrite8 (0XCF9, 0X06);
       
   }
  } 
 }   
    CptAutoDisableFlag=0; //reset the CptAutoDisableFlag
    Status = pRS->SetVariable(L"CptAutoDisableFlag", 
                              &CptAutoDisableGuid, 
                              EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                              CptAutoDisableSize, 
                              &CptAutoDisableFlag);
    LEM_ABT_DEBUG(( DEBUG_VERBOSE , "SetVariable  CptAutoDisableFlag %r \n" ,Status)) ;
}
#endif


/**
    Procedure: LoadComputraceImageEntry
    Description: 
    
    @param IN EFI_HANDLE        ImageHandle,
           IN EFI_SYSTEM_TABLE  *SystemTable
            
    @retval  EFI_STATUS
     
**/
EFI_STATUS
AbsoluteActivateDxeEntry(
	IN EFI_HANDLE        ImageHandle,
	IN EFI_SYSTEM_TABLE  *SystemTable
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    EFI_GUID gLEMAbtVendorGuid = ABT_VENDOR_GUID;
    ABT_MESSAGE_MAILBOX_VARIABLE *AbtMessageMailbox = NULL;
    UINTN VariableSize = 0;
    ABT_PERSISTENCE_CONTROL_PROTOCOL *AbtPersistenceControl;
    EFI_GUID gLenovoAbtMfgGuid = LENOVO_ABT_MFG_ACTIVATE_ON_VARIABLE_GUID;
    UINT8 LenovoAbtMfg = 0;
    UINTN Size = sizeof(UINT8);
    ABT_STATE_VARIABLE      AbtStateVariable; 
    UINTN                   AbtStateVariableSize = sizeof(ABT_STATE_VARIABLE)*2;
    LENOVO_DATA             Data;
    UINTN                   RSVPdataSize=sizeof(LENOVO_DATA);
    EFI_GUID mLenovoExtendedMessageGuid = { 0x1764daf5, 0x6a8e, 0x4b2f, { 0x97, 0x81, 0x1e, 0x1d, 0x16, 0x81, 0xc8, 0x34 } };
    UINT8                   TempCptActiveFlag=0;
    InitAmiLib(ImageHandle, SystemTable);
    
//Check  Computrace2.0 status and RSVP Resettable flag>>
    Status = pRS->GetVariable(L"RSVPdata",
                              &mLenovoExtendedMessageGuid,
                              NULL,
                              &RSVPdataSize,
                              &Data);
    LEM_ABT_DEBUG((DEBUG_ERROR, "Get RSVPdata return %r\n", Status));
    if(!EFI_ERROR(Status)) {
    Status = pRS->GetVariable(L"AbtState", 
                              &gLEMAbtVendorGuid, 
                              NULL,
                              &AbtStateVariableSize, 
                              &AbtStateVariable);
    LEM_ABT_DEBUG((DEBUG_ERROR, "GetVariable AbtStatus return %r\n", Status)); 
    LEM_ABT_DEBUG((DEBUG_ERROR, "GetVariable AbtStatus fLAG %r \n",AbtStateVariable.Flags)) ;
    if(!EFI_ERROR(Status)) {
        TempCptActiveFlag= (UINT8)(AbtStateVariable.Flags&BIT0);
                
      if(Data.SystemSVPStatus&BIT2){
        if(!(AbtStateVariable.Flags&BIT0)){// if Computrace2.0 deactivate and set Resettable flag,then should reboot to Update AbtStatus Variable
        IoWrite8 (0XCF9, 0X06);
     }
   }
 }
}    
//Check  Computrace2.0 status and RSVP Resettable flag<<

    LEM_ABT_DEBUG (( DEBUG_VERBOSE , "[LEM][ABT] AbsoluteActivateDxeEntry \n" )) ;
    
    Status = pBS->LocateProtocol(&gAbtPersistenceControlProtocolGuid, NULL, (VOID **)&AbtPersistenceControl);
    LEM_DEBUG (( DEBUG_VERBOSE , "  Locate AbtPersistenceControlProtocol %r \n" ,Status)) ;
    if(EFI_ERROR(Status)) return Status;

    ComputraceAutoDisable(AbtPersistenceControl,TempCptActiveFlag);
    
    Status = pRS->GetVariable(LENOVO_ABT_MFG_ACTIVATE_ON_VARIABLE_NAME,
                              &gLenovoAbtMfgGuid,
                              NULL,
                              &Size,
                              &LenovoAbtMfg);
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable AbtMfgAct %r LenovoAbtMfg %x \n" ,Status,LenovoAbtMfg)) ;
    if(Status == EFI_NOT_FOUND) {
        LenovoAbtMfg = 0;
        Status = pRS->SetVariable( LENOVO_ABT_MFG_ACTIVATE_ON_VARIABLE_NAME,
                                   &gLenovoAbtMfgGuid,
                                   EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                                   Size,
                                   &LenovoAbtMfg);
    }
//#if defined (ABT_TEST_PRODUCTION_MODULE) && (ABT_TEST_PRODUCTION_MODULE == 1)
    if(!LenovoAbtMfg) return Status;
//#endif

    VariableSize = 0;
    Status = pRS->GetVariable( ABT_MSG_MBOX_VAR_NAME,
                              &gLEMAbtVendorGuid,
                              NULL,
                              &VariableSize,
                              NULL);
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable MessageMailbox %r \n" ,Status)) ;
    if(Status == EFI_BUFFER_TOO_SMALL) {
        Status = pBS->AllocatePool(EfiBootServicesData, VariableSize, &AbtMessageMailbox);
    }else {
        return Status;
    }
    
    Status = pRS->GetVariable( ABT_MSG_MBOX_VAR_NAME,
                              &gLEMAbtVendorGuid,
                              NULL,
                              &VariableSize,
                              AbtMessageMailbox);
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable MessageMailbox %r \n" ,Status)) ;
    if(!EFI_ERROR(Status))
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  Mailbox Type %x, ServerId %x, UpdateIndex %x \n"
               ,AbtMessageMailbox->Type, AbtMessageMailbox->ServerId, AbtMessageMailbox->UpdateIndex)) ;
        
        if(AbtMessageMailbox->Type == 0x69)
        {
            Status = AbtPersistenceControl->Activate(AbtPersistenceControl, 0, NULL);
            LEM_DEBUG (( DEBUG_VERBOSE , "  Activate %r \n" ,Status)) ;
        }
    }
    
    if(AbtMessageMailbox) pBS->FreePool(AbtMessageMailbox);
    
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
