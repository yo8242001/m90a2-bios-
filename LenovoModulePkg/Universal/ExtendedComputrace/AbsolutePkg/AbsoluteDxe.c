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
#include <AmiCspLib.h>
#include <GenericVar.h>
#include <Protocol\AmiSmbios.h>
#include <Library/MemoryAllocationLib.h>
#include <Protocol\AbtConfigurationProtocol.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
EFI_HANDLE  ThisImageHandle = NULL;

#pragma pack(push, 1)

typedef struct _ABT_CONFIG_VARIABLE {
    UINT16 SmiPort;
    UINT16 SmiCode;
} ABT_CONFIG_VARIABLE;

typedef struct {
  SMBIOS_STRUCTURE_HEADER Header;
  UINT8                     Count;
} SMBIOS_TYPE12_STRUCTURE;

#pragma pack(pop)

// ABT Variable GUID.
#define ABT_VENDOR_GUID \
    {0xa0b1889e, 0x00eb, 0x445b, {0x8c, 0xa9, 0xe9, 0x1c, 0xe4, 0x3c, 0x90, 0x7d}}

#define ABT_CONFIGURATION_FLAGS_LAUNCHER  0x00000001
#define ABT_CONFIG_VAR_NAME  L"AbtConfig"
#define ABT_SIGNATURE  SIGNATURE_64('A', 'B', 'S', 'O', 'L', 'U', 'T', 'E')

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
/**
    Procedure: OnAbtReadyToBoot
    Description: This function is invoked when READY_TO_BOOT event is signaled.
                 It will:
                 1) initial Computrace variable
                 2) initial DMI type11
                    if Computrace vraiable = empty
                       use default DMI type11 value
                   else
                       fill DMI type11 by using Computrace variable
                3) initial DMI type12
                    if Computrace vraiable = empty
                        use alternate seed string
                    else
                        use device serial number for DMI type12 
    
    @param  
            
    @retval  
     
**/
VOID
OnAbtReadyToBoot (
    IN EFI_EVENT	Event,
    IN VOID		    *Context
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    AMI_SMBIOS_PROTOCOL             *AmiSmbiosProtocol = NULL;
    UINT16                          Type12Handle = 0; 
    UINTN                           NewType12StructSize = 0;
    UINT8                           *OldType12Buffer = NULL;
    UINT16                          OldType12Size = 0;
    SMBIOS_TYPE12_STRUCTURE         *NewType12Buffer = NULL;
    CHAR8                           *Type12AbtString = "SMI:00B2C000";
    UINT8                           Count = 0;
    CHAR8                           *StringPtr = NULL;
    
    
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if(EFI_ERROR(Status)) return;
    
    Status = AmiSmbiosProtocol->SmbiosUpdateHeader();
    if(EFI_ERROR(Status)) return;
    
    Status = AmiSmbiosProtocol->SmbiosReadStrucByType(12, 1, &OldType12Buffer, &OldType12Size);
    if(EFI_ERROR(Status)) return;
    
    Type12Handle = ((SMBIOS_STRUCTURE_HEADER *)(OldType12Buffer))->Handle; //get handle
    
    Count = ((SMBIOS_TYPE12_STRUCTURE*)(OldType12Buffer))->Count;
    
    NewType12StructSize = OldType12Size + Strlen(Type12AbtString) + 1;
    Status = pBS->AllocatePool(EfiBootServicesData, NewType12StructSize, (VOID**)&NewType12Buffer);
    if(EFI_ERROR(Status))
    {
        NewType12Buffer = NULL;
        NewType12StructSize = 0;
        
        LEM_DEBUG (( DEBUG_VERBOSE , "[Absolute] Memory allocation failed. Exit \n" )) ;
        return;
    }
    MemSet(NewType12Buffer, NewType12StructSize, 0x00); //clear new type 12 memory
    
    MemCpy(NewType12Buffer , OldType12Buffer , OldType12Size);
    
    NewType12Buffer->Count = Count + 1;  //string count + 1
    StringPtr = (CHAR8*)((UINT32)NewType12Buffer + OldType12Size - 1);
    MemCpy(StringPtr , Type12AbtString , Strlen(Type12AbtString));
    
    // Add new type12 structure
    Status = AmiSmbiosProtocol->SmbiosWriteStructure(Type12Handle, (UINT8*)NewType12Buffer, (UINT16)NewType12StructSize);
    
    return;
}

/**
    SetAbtConfigVariableHook
**/
VOID SetAbtConfigVariableHook(
        IN EFI_EVENT  Event,
        IN VOID       *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_GUID                    gLEMAbtVendorGuid = ABT_VENDOR_GUID;
    ABT_CONFIG_VARIABLE         *LemAbtConfigVariableStr = NULL;
    
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(ABT_CONFIG_VARIABLE), &LemAbtConfigVariableStr);
    if(EFI_ERROR(Status)) return;
    
    LemAbtConfigVariableStr->SmiCode = 0xC0;
    LemAbtConfigVariableStr->SmiPort = SW_SMI_IO_ADDRESS;
    
    Status = pRS->SetVariable( ABT_CONFIG_VAR_NAME,
                      &gLEMAbtVendorGuid,
                      EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                      sizeof(ABT_CONFIG_VARIABLE),
                      LemAbtConfigVariableStr);
    
    if(LemAbtConfigVariableStr) pBS->FreePool(LemAbtConfigVariableStr);
    
    return;
}

/**
    OEM Debug Info

    @param void
    
    @retval void
    
**/
void
OEMDebugInfo()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    ABT_CONFIGURATION_PROTOCOL  *gAbtConfigurationProtocol = NULL;
    
    
    Status = pBS->LocateProtocol (&gAbtConfigurationProtocolGuid, NULL, &gAbtConfigurationProtocol);
    if(!EFI_ERROR(Status))
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "    AbtConfigurationProtocol Signature %x \n",gAbtConfigurationProtocol->Signature)) ;
        
        if(gAbtConfigurationProtocol->Signature == ABT_SIGNATURE)
            LEM_DEBUG (( DEBUG_VERBOSE , "    AbtConfigurationProtocol Signature CORRECT \n")) ;
        else
            LEM_DEBUG (( DEBUG_VERBOSE , "    AbtConfigurationProtocol Signature INVALID \n")) ;
    }
    
    return;
}

/**
    Absolute Dxe Entry

    @param EFI_HANDLE        ImageHandle
    @param EFI_SYSTEM_TABLE  *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
AbsoluteDxeEntry(
	IN EFI_HANDLE        ImageHandle,
	IN EFI_SYSTEM_TABLE  *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_EVENT                   ReadyToBootEvent = NULL;
    EFI_HANDLE                  Handle = NULL;
    ABT_CONFIGURATION_PROTOCOL  *gAbtConfigurationProtocol = NULL;
    EFI_EVENT                   Event;
    ABT_SETUP_DATA              AbtSetupData;
    UINTN                       AbtVariableSize;
    EFI_GUID gAbtSetupGuid  =   ABT_SETUP_DATA_GUID;
    UINT32                      AbtSetupAtt = 0;
    UINTN                       CptVariableSize;
    UINT8                       ComputraceMessageFlag = 0;
    COMPUTRACE_STATE            CptVar;
    UINTN                       VariableSize;
    COMPUTRACE_GET_STATE        CptGetState;
    UINTN                       CptGetStateSize = sizeof(COMPUTRACE_GET_STATE);
    EFI_GUID                    CptGetStateGuid = COMPUTRACE_GET_STATE_GUID;
    
    InitAmiLib(ImageHandle, SystemTable);
    ThisImageHandle = ImageHandle;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM][ABT] AbsoluteDxeEntry \n" )) ;



//Initialize Cpt.Hidden Variable if Variable does not exist>>
        VariableSize = sizeof(COMPUTRACE_STATE);
        Status = pRS->GetVariable(L"CptState",
                                  &gLenovoGlobalVariableGuid,
                                  NULL,
                                  &VariableSize,
                                  &CptVar);
        LEM_ABT_DEBUG (( DEBUG_VERBOSE , "Get gLenovoGlobalVariableGuid %r\n",Status )) ;
        if(Status==EFI_NOT_FOUND){
            CptVar.PageHidden=0;
        Status = pRS->SetVariable(L"CptState",
                                  &gLenovoGlobalVariableGuid,
                                  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                  VariableSize,
                                  &CptVar);
        LEM_ABT_DEBUG (( DEBUG_VERBOSE , "Set gLenovoGlobalVariableGuid %r\n",Status )) ;
        
      }
//Initialize Cpt.Hidden Variable if Variable does not exist<<  

//Initialize Cpt.MessageFlag Variable if Variable does not exist>>
        CptVariableSize = sizeof(UINT8);
        Status = pRS->GetVariable(
                L"CptMessageFlag",
                &gLenovoGlobalVariableGuid,
                NULL,
                &CptVariableSize,
                &ComputraceMessageFlag
                );
        if(Status==EFI_NOT_FOUND){
            ComputraceMessageFlag=1;
            Status = pRS->SetVariable(L"CptMessageFlag",
                              &gLenovoGlobalVariableGuid,
                              EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                              sizeof(UINT8),
                              &ComputraceMessageFlag);
        LEM_ABT_DEBUG (( DEBUG_VERBOSE , "Set gLenovoGlobalVariableGuid %r\n",Status )) ;
        
      }   
//Initialize Cpt.MessageFlag Variable if Variable does not exist<< 
        
    AbtVariableSize = sizeof(ABT_SETUP_DATA);
    Status = pRS->GetVariable( L"AbtSetup",
                              &gAbtSetupGuid,
                              &AbtSetupAtt,
                              &AbtVariableSize,
                              &AbtSetupData);
    if(!EFI_ERROR(Status))
    {
        CptGetState.GetOptionState=0xfe;
        Status = pRS->GetVariable(L"CptGetState", 
                                  &CptGetStateGuid, 
                                  NULL,
                                  &CptGetStateSize, 
                                  &CptGetState);
        LEM_ABT_DEBUG(( DEBUG_VERBOSE , "GetVariable  CptGetState %r \n" ,Status)) ;
        LEM_ABT_DEBUG(( DEBUG_VERBOSE , "End GetVariable  AbtSetup Vaule %X \n" ,CptGetState.GetOptionState)) ;
            

        if((!EFI_ERROR(Status))&&(CptGetState.GetOptionState!=0xfe)){//Send the values obtained from SMI to AbtSetupData.option
            AbtSetupData.Option = CptGetState.GetOptionState;
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]AbsoluteDxeEntry SetVariable  AbtSetup = %x \n" ,AbtSetupData.Option)) ;
            Status = pRS->SetVariable( L"AbtSetup",
                                      &gAbtSetupGuid,
                                      AbtSetupAtt,
                                      AbtVariableSize,
                                      &AbtSetupData);
            LEM_ABT_DEBUG (( DEBUG_VERBOSE , "SetVariable  AbtSetup %r \n" ,Status)) ;
        }
        
        CptGetState.GetOptionState=0xfe;//Reset the variable
        Status = pRS->SetVariable(L"CptGetState", 
                                  &CptGetStateGuid, 
                                  EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                                  CptGetStateSize, 
                                  &CptGetState);
        LEM_ABT_DEBUG (( DEBUG_VERBOSE , "SetVariable  CptGetState %r \n" ,Status)) ;
    }
    
    //get ABT_SETUP_DATA again
    AbtVariableSize = sizeof(ABT_SETUP_DATA);
    Status = pRS->GetVariable( L"AbtSetup",
                              &gAbtSetupGuid,
                              NULL,
                              &AbtVariableSize,
                              &AbtSetupData);
    LEM_ABT_DEBUG (( DEBUG_VERBOSE , "GET ABT_SETUP_DATA :%r \n" ,Status)) ;
    LEM_ABT_DEBUG (( DEBUG_VERBOSE , "AbtSetupData.Option: %X \n" ,AbtSetupData.Option)) ;
    
  if((!EFI_ERROR(Status))&&(AbtSetupData.Option == 1))//Absolute Persistence is Enabled,Install AbtConfigurationProtocol
   {
    gAbtConfigurationProtocol = (ABT_CONFIGURATION_PROTOCOL *)AllocatePool(sizeof(ABT_CONFIGURATION_PROTOCOL));
    if(gAbtConfigurationProtocol == NULL) return Status;
    
    gAbtConfigurationProtocol->Flags = ABT_CONFIGURATION_FLAGS_LAUNCHER;
    gAbtConfigurationProtocol->Signature = ABT_SIGNATURE;
    
    Status = pBS->InstallProtocolInterface (
                      &Handle,
                      &gAbtConfigurationProtocolGuid, 
                      EFI_NATIVE_INTERFACE,
                      gAbtConfigurationProtocol);
    LEM_ABT_DEBUG (( DEBUG_VERBOSE , "    Install AbtConfigurationProtocol %r, gAbtConfigurationProtocol %x \n" ,Status,(UINTN)gAbtConfigurationProtocol )) ;
    if(EFI_ERROR(Status)) return Status;
 }
    //
    // Register End of DXE event 
    //
    Status = pBS->CreateEventEx (
                      EVT_NOTIFY_SIGNAL,
                      TPL_CALLBACK,
                      SetAbtConfigVariableHook,
                      NULL,
                      &gEfiEndOfDxeEventGroupGuid,
                      &Event);
    
    Status = CreateReadyToBootEvent(TPL_CALLBACK,
                                    OnAbtReadyToBoot,
                                    NULL,
                                    &ReadyToBootEvent );
    
    OEMDebugInfo();
    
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
