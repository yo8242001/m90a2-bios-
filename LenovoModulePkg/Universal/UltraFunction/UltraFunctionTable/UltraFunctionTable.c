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
#include <Efi.h>
#include <ACPI.h>
#include <Token.h>
#include <AmiLib.h>
#include <Setup.h>
#include <Protocol\AcpiSupport.h>
#include <UltraFunctionTable.h>
#include <Protocol\UsbPolicy.h>
#include <Library\OEMEMLib.h>
#include <GenericVar.h>
#include <LEMAcpi.h>
#include <Protocol\LEMRomLayoutProtocol.h> //LEM_SK_D20160218_APLGetFFSDataFail
#include <Library\LEMComputraceLib.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
#define ABT_VENDOR_GUID \
    {0xa0b1889e, 0x00eb, 0x445b, {0x8c, 0xa9, 0xe9, 0x1c, 0xe4, 0x3c, 0x90, 0x7d}}
typedef struct {
UINT32  CryptoMechanism;
}ABT_CRYPTO_MECHANISM;

typedef struct {
UINT16 ApiVersion;
UINT8 Reserved[2];
UINT32 ProdVersion;
UINT32 LastAuthBlobTime;
ABT_CRYPTO_MECHANISM CryptoMechanism;
UINT32 PlatformId;
UINT32 ServerId;
UINT32 Flags;
UINT16 Status;
UINT16 EfiStatus;
UINT8 ESN[20];
EFI_GUID UUID;
UINT8 UpdateIndex[4];
} ABT_STATUS_VARIABLE;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
typedef struct {
    UINT32  offset;
    UINT32  len;
    DLINK   link;
}STR_ITEM;

DLIST   StrDb;
UINT8   *StrDbBase;
UINT32  StrDbDlen;
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure: CreateAndAddNewStr
    Description: 
                
    @param  
            
    @retval 
     
**/
STR_ITEM*
CreateAndAddNewStr(
    CHAR16  *str
)
{
    STR_ITEM              *str_item;
    UINTN                 strlen;
    const EFI_ACPI_LUFT	  *pLuft = NULL;
    
    pBS->AllocatePool(EfiBootServicesData, sizeof(STR_ITEM), &str_item);
    strlen = Wcslen(str) + 1;
    MemCpy(&StrDbBase[StrDbDlen], str, strlen*2);
    str_item->len = (UINT32)(strlen * 2);
    str_item->offset = (UINT32)&pLuft->SpecificFields.StrDb[StrDbDlen];
    StrDbDlen += str_item->len;
    DListAdd(&StrDb, &str_item->link);
    return str_item;
}
 
/**
    Procedure: SearchStr
    Description: 
                
    @param  
            
    @retval 
     
**/
STR_ITEM*
SearchStr(
    CHAR16 *str
)
{
    DLINK                  *node = StrDb.pHead;
    STR_ITEM               *str_item = NULL;
    const EFI_ACPI_LUFT    *pLuft = NULL;
    BOOLEAN                found = FALSE;
    UINT32                 offset;
    
    while(node != NULL)
    {
        str_item = OUTTER(node, link, STR_ITEM);
        offset = str_item->offset - (UINT32)&pLuft->SpecificFields.StrDb[0];
        if (Wcscmp((CHAR16 *) &StrDbBase[offset], str) == 0x00) 
        {
            found = TRUE;
            break;
        }
        node = node->pNext;
    }
    
    if (found == FALSE)
        str_item = CreateAndAddNewStr(str);
    return  str_item;
}
 
/**
    Procedure: StrDbInit
    Description: 
                
    @param  
            
    @retval 
     
**/
VOID 
StrDbInit(
    IN  UINT8    *base
)
{
    DListInit(&StrDb);
    StrDbBase = base;
    StrDbDlen = 0;
}

//LEM_SK_D20160218_APLGetFFSDataFail >>>

/**
    Procedure: GetRomHoleAddressByLEMRomLayoutProtocol
    Description: Get RomHole Address By LEMRomLayout Protocol
                
    @param  IN EFI_GUID    Guid,
            IN UINTN       FvAddress,
            OUT UINTN      *DateAddress,
            OUT UINTN      *DateSize
            
    @retval EFI_STATUS
     
**/
EFI_STATUS
GetRomHoleAddressByLEMRomLayoutProtocol(
    IN  EFI_GUID    Guid,
    IN  UINTN       FvAddress,
    OUT UINTN       *DateAddress,
    OUT UINTN       *DateSize
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_ROM_LAYOUT_PROTOCOL     *gLemRomLayoutProtocol = NULL;
    UINTN                       MaxRomAreaNum,i;
    EFI_PHYSICAL_ADDRESS        Address;
    
    Status = pBS->LocateProtocol (&gLemRomLayoutProtocolGuid, NULL, &gLemRomLayoutProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = gLemRomLayoutProtocol->LemGetMaximumRomAreaNumber(&MaxRomAreaNum);
    if(EFI_ERROR(Status)) return Status;
    
    for(i=0; i<MaxRomAreaNum; i++)
    {
        Status = gLemRomLayoutProtocol->LemGetRomAreaAddressByIndex(i, &Address);
        if(EFI_ERROR(Status)) continue;
        
        Status = GetFFSDataAddress(Guid, (UINTN)Address, DateAddress, DateSize);
        if(!EFI_ERROR(Status)) return Status;
    }
    
    return EFI_NOT_FOUND;
}
//LEM_SK_D20160218_APLGetFFSDataFail <<<

void
OverrideComputraceFunctionValue
(IN OUT UINT8   *ComputraceFunctionValue)
{
    if(GetPerDisCptInRom())
    {
        *ComputraceFunctionValue = 0;
        LEM_DEBUG (( DEBUG_VERBOSE , "[luft] override Computrace function value to 0x00 if perdiscpt \n" )) ;
    }
    
    return;
}
 
/**
    Procedure: InstallLuftAcpiTableMain
    Description: 
                
    @param  
            
    @retval EFI_STATUS
     
**/
EFI_STATUS
InstallLuftAcpiTableMain()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_GUID                        gEfiSetupGuid = SETUP_GUID;
    UINTN                           FileSize1 = 0, FileSize2 = 0;
    VOID                            *FileBuffer1 = NULL, *FileBuffer2 = NULL;
    EFI_ACPI_LUFT                   *gLuftAcpiTable = NULL;
    EFI_ACPI_SUPPORT_PROTOCOL       *gEfiAcpiSupport = 0;
    UINTN                           VariableSize = 0;
    UINT8                           gComputraceStatus = 0;
    UINT32                          Offset = 0;
    UINT8                           LuftSwitchFlag = 1, LastRunFlag = 1;
    UINT8                           UsbFilterSwitch = 0, Sub1LastRunStatus = 0;
    SETUP_DATA                      SetupData;
    UINTN                           TableHandle = 0;
    UINT8                           LenovoACPILUFTOemId[] = CONVERT_TO_STRING(LENOVO_ACPI_SLIC_OEM_ID);
    UINT8                           LenovoACPILUFTOemTableId[] = CONVERT_TO_STRING(LENOVO_ACPI_SLIC_OEM_TBL_ID);
    UINT32                          DStatus = 0, LastRunStatus = 1;  
    const EFI_ACPI_LUFT	            *pLuft = NULL;
	STR_ITEM                        *str_item = NULL;
	ULTRA_LAST_STATUS               *LastStatus = NULL;
	BOOLEAN                         UpdateFlag = FALSE;
	EFI_BOOT_MODE                   BootMode = 0;
	
	
	LEM_DEBUG (( DEBUG_VERBOSE , "[luft] InstallLuftAcpiTableMain entry \n" )) ;
	
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(EFI_ACPI_LUFT), &gLuftAcpiTable);
    if (EFI_ERROR(Status)) return Status;
    MemSet((void *)gLuftAcpiTable, sizeof(EFI_ACPI_LUFT), 0);
    
    Status = pBS->LocateProtocol(&gEfiAcpiSupportGuid, NULL, &gEfiAcpiSupport);    
    if (EFI_ERROR(Status)) return Status;
        
    //---- 1.Get the LastRunFlag ----   
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup", &gEfiSetupGuid, NULL, &VariableSize, &SetupData);
    if (EFI_ERROR(Status)) return Status;
    
    if (SetupData.UsbMassAccessProtection == 0) UsbFilterSwitch = 0;
    else if (SetupData.UsbMassAccessProtection == 1) UsbFilterSwitch = 1;
    else if (SetupData.UsbMassAccessProtection == 2) UsbFilterSwitch = 3;
    
//LEM_D20150623_SK_Sub1LastRunFix >>> 
    VariableSize = sizeof(UINT32);
    Status = pRS->GetVariable(L"Sub1LastRun", &gLenovoGlobalVariableGuid, NULL, &VariableSize, &DStatus);
    if (EFI_ERROR(Status))
    {
        DStatus = 0;
        Status = pRS->SetVariable(
                                  L"Sub1LastRun", 
                                  &gLenovoGlobalVariableGuid,
                                  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                  VariableSize, 
                                  &DStatus);
    }
    Sub1LastRunStatus = DStatus;
    DStatus = 0;
    Status = pRS->SetVariable(
		                      L"Sub1LastRun", 
    		                  &gLenovoGlobalVariableGuid,
                              EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                              VariableSize,
                              &DStatus);
//LEM_D20150623_SK_Sub1LastRunFix <<<    
    if ((UsbFilterSwitch & 1) ^ Sub1LastRunStatus)
    {
        LuftSwitchFlag = 1;
        LastRunFlag = 0;
    }
    else if(!UsbFilterSwitch && !Sub1LastRunStatus) //LEM_D20150623_SK_Sub1LastRunFix
    {
        LuftSwitchFlag = 0;
        LastRunFlag = 0;
    }
    
    //---- 2. Get the CptEnableFlag ----
    /*
    VariableSize = sizeof(UINT8);
    gComputraceStatus = 0;
    //ComputraceBds.c will set/update L"CptEnableFlag"
    //which means this module must be dispatch after ComputraceBds
    Status = pRS->GetVariable(L"CptEnableFlag", &gLenovoGlobalVariableGuid, NULL, &VariableSize, &gComputraceStatus);
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable CptEnableFlag %r gComputraceStatus %x \n",Status, gComputraceStatus )) ;
    
    if(EFI_ERROR (Status)) gComputraceStatus = 0;
    */
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM][LUFT] AbtLUFT entry \n" )) ;
 
    {
 #if defined Computrace_Version && Computrace_Version == 2  
        EFI_GUID gLEMAbtVendorGuid = ABT_VENDOR_GUID;
        ABT_STATUS_VARIABLE          AbtStatusVariable;
        UINTN                        AbtStatusVariableSize = sizeof(ABT_STATUS_VARIABLE);
        UINT32                       AbtStatusVariableAttr=0;
 
        EFI_STATUS                   Status1 = EFI_SUCCESS;
        COMPUTRACE_DATA              ComputraceData;
        UINTN                        ComputraceDataSize = sizeof(COMPUTRACE_DATA);
        EFI_GUID                     ComputraceDataGuid=COMPUTRACE_DATA_GUID;

        ABT_SETUP_DATA               AbtSetupData;
        UINTN                        AbtVariableSize =sizeof(ABT_SETUP_DATA);
        EFI_GUID                     gAbtSetupGuid  = ABT_SETUP_DATA_GUID;
        UINT32                       AbtSetupAtt = 0;

        Status1 = pRS->GetVariable(L"AbtStatus", &gLEMAbtVendorGuid, &AbtStatusVariableAttr, &AbtStatusVariableSize, &AbtStatusVariable);
        if(!EFI_ERROR (Status1)){
         if(AbtStatusVariable.Flags&BIT0){ //ABT_STATUS_VARIABLE_FLAGS_ACTIVATED Set
        gComputraceStatus = 1;   
      }
    }
 
//Synchronous Computrace2.0 Variable>>
    Status = pRS->GetVariable( L"AbtSetup",
                               &gAbtSetupGuid,
                               &AbtSetupAtt,
                               &AbtVariableSize,
                               &AbtSetupData);
    LEM_ABT_DEBUG(( DEBUG_VERBOSE , "End GetVariable  AbtSetup %r \n" ,Status)) ;
        

    
    
    ComputraceData.Flag=0;//flag default 0
    ComputraceData.OptionState=1;//OptionState default 1
    if(!EFI_ERROR(Status1)) {
        ComputraceData.Flag=((UINT8)(AbtStatusVariable.Flags))&BIT0;//Send Computace 2.0 activated flag to ComputraceData.flag
    }
    
    Status = pRS->GetVariable( L"AbtSetup",
                               &gAbtSetupGuid,
                               &AbtSetupAtt,
                               &AbtVariableSize,
                               &AbtSetupData);
        LEM_DEBUG (( DEBUG_VERBOSE , "GetVariable  AbtSetup again %r \n" ,Status)) ;
    if(!EFI_ERROR(Status)) {
            ComputraceData.OptionState=AbtSetupData.Option;//Send Computrace2.0 option value to ComputraceData.OptionState
        }
        Status = pRS->SetVariable(L"ComputraceDataFlag",
                                    &ComputraceDataGuid,
                                    EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                                    ComputraceDataSize,
                                    &ComputraceData);
      
//Synchronous Computrace2.0 Variable<<
#endif   
        
        
  }
    
    
    //---- 3. Get the Files we need filled LUFT from FFS. ----
    // file 1 --------------------------------------------------------------
    Status = GetFFSDataAddress(OEMLuftSys32Guid, LUFT_ROMHOLE_FV_ADDR, &(UINTN)FileBuffer1, &FileSize1);
    if(EFI_ERROR (Status))
    {   
    	//LEM_SK_D20160218_APLGetFFSDataFail
        Status = GetRomHoleAddressByLEMRomLayoutProtocol(OEMLuftSys32Guid, LUFT_ROMHOLE_FV_ADDR, &(UINTN)FileBuffer1, &FileSize1);
        LEM_DEBUG (( DEBUG_VERBOSE , "[SK] Status11 = %r ,FileBuffer1 = %x, FileSize1 = %x \n",Status, (UINTN)FileBuffer1, FileSize1));
    }
    if(!EFI_ERROR (Status))
    {
        FileSize1 = FileSize1 - sizeof(UINT8)*4;
        MemCpy((UINT8*)(&gLuftAcpiTable->SpecificFields.Luft), (UINT8*)((UINTN)FileBuffer1+4), FileSize1);
    }
    
    // file 2 --------------------------------------------------------------  
    Status = GetFFSDataAddress(OEMLuftSys64Guid, LUFT_ROMHOLE_FV_ADDR, &(UINTN)FileBuffer2, &FileSize2);
    if(EFI_ERROR (Status)) 
    { 
    	//LEM_SK_D20160218_APLGetFFSDataFail
        Status = GetRomHoleAddressByLEMRomLayoutProtocol(OEMLuftSys64Guid, LUFT_ROMHOLE_FV_ADDR, &(UINTN)FileBuffer2, &FileSize2);
        LEM_DEBUG (( DEBUG_VERBOSE , "[SK] Status21 = %r ,FileBuffer2 = %x, FileSize2 = %x \n",Status, (UINTN)FileBuffer2, FileSize2));
    }
    if(!EFI_ERROR (Status))
    {
        FileSize2 = FileSize2 - sizeof(UINT8)*4;
        MemCpy((UINT8*)(&gLuftAcpiTable->SpecificFields.Luft) + FileSize1, (UINT8*)((UINTN)FileBuffer2+4), FileSize2 );
    }
    
    VariableSize = sizeof(ULTRA_LAST_STATUS);
    Status = pBS->AllocatePool(EfiBootServicesData, VariableSize, &LastStatus);
    if (EFI_ERROR(Status)) return Status;
    
    Status = pRS->GetVariable(L"UltraFuncLastStatus", &gLenovoGlobalVariableGuid, NULL, &VariableSize, LastStatus);
    if (Status == EFI_NOT_FOUND){
        LastStatus->LuftSwitchFlag = LuftSwitchFlag;
        LastStatus->LastRunFlag = LastRunFlag;
        LastStatus->Sub1LastRunStatus = Sub1LastRunStatus;
        UpdateFlag = TRUE;
    }
    if(!EFI_ERROR(Status)){
        BootMode = GetBootMode();
        if(BootMode == BOOT_ON_S4_RESUME){
            LuftSwitchFlag = LastStatus->LuftSwitchFlag;
            LastRunFlag = LastStatus->LastRunFlag;
            Sub1LastRunStatus = LastStatus->Sub1LastRunStatus;
        }else if((LastStatus->LuftSwitchFlag != LuftSwitchFlag) || (LastStatus->LastRunFlag != LastRunFlag) || (LastStatus->Sub1LastRunStatus != Sub1LastRunStatus)){
            LastStatus->LuftSwitchFlag = LuftSwitchFlag;
            LastStatus->LastRunFlag = LastRunFlag;
            LastStatus->Sub1LastRunStatus = Sub1LastRunStatus;
            UpdateFlag = TRUE;
        }
    }
    
    if(UpdateFlag){
        pRS->SetVariable(
                            L"UltraFuncLastStatus", 
                            &gLenovoGlobalVariableGuid,
                            EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                            VariableSize, 
                            LastStatus);
    }
    
    if(LastStatus) pBS->FreePool(LastStatus);
    
    StrDbInit((UINT8*)gLuftAcpiTable->SpecificFields.StrDb);

    //---- 4. Fill in the LUFT table. ----
    //LUFT-Specific Fields
    gLuftAcpiTable->SpecificFields.CmpSts               = gComputraceStatus;                //-0x24-:
    LEM_DEBUG (( DEBUG_VERBOSE , "[luft] org current CmpSts %x \n",gLuftAcpiTable->SpecificFields.CmpSts )) ;
    OverrideComputraceFunctionValue(&(gLuftAcpiTable->SpecificFields.CmpSts));
    LEM_DEBUG (( DEBUG_VERBOSE , "[luft] current CmpSts %x \n",gLuftAcpiTable->SpecificFields.CmpSts )) ;
    
    gLuftAcpiTable->SpecificFields.LuftSwitch           = LuftSwitchFlag;                   //-0x25-:
    gLuftAcpiTable->SpecificFields.LastStatus           = LastRunFlag;                      //-0x26-:
    
    //0x00: no message in screen 
    //0xEE: show debug message.
    //for final ship level this field should be set as 0x00.
    gLuftAcpiTable->SpecificFields.DebugFlag            = 0x00;                             //-0x27-:   //0 close debug mode
#if defined LEM_DEBUG_ENABLE && LEM_DEBUG_ENABLE == 1
    gLuftAcpiTable->SpecificFields.DebugFlag            = 0xEE;                             //-0x27-:   //0 close debug mode
#endif
    
    gLuftAcpiTable->SpecificFields.FuncNum              = 0x02;                             //-0x28-:
    gLuftAcpiTable->SpecificFields.FuncOff1             = (UINT32)&pLuft->SpecificFields.Function1;                         //-0x2A-:
    gLuftAcpiTable->SpecificFields.FuncOff2             = (UINT32)&pLuft->SpecificFields.Function2;                         //-0x2E-:
    gLuftAcpiTable->SpecificFields.FuncOff3             = (UINT32)&pLuft->SpecificFields.Function3;                         //-0x32-:
    gLuftAcpiTable->SpecificFields.ResvOff              = (UINT32)&pLuft->SpecificFields.FuncRevd;                          //-0x36-:
    //Function 1 Fields:
    gLuftAcpiTable->SpecificFields.Function1.FuncName   = USBF_SIG;                         //-0x3A-:USBF
    gLuftAcpiTable->SpecificFields.Function1.Switch     = UsbFilterSwitch;                  //-0x3E-:Enable
    gLuftAcpiTable->SpecificFields.Function1.LastRun    = Sub1LastRunStatus;                //-0x42-:Yes  //luft_v3
    gLuftAcpiTable->SpecificFields.Function1.BinSize32  = (UINT32)FileSize1;                //-0x46-:
    gLuftAcpiTable->SpecificFields.Function1.BinOff32   = (UINT32)&pLuft->SpecificFields.Luft;                          //-0x4A-:
    gLuftAcpiTable->SpecificFields.Function1.BinSize64  = (UINT32)FileSize2;                //-0x4E-:
    gLuftAcpiTable->SpecificFields.Function1.BinOff64   = (UINT32)&pLuft->SpecificFields.Luft + (UINT32)FileSize1;      //-0x52-:
    gLuftAcpiTable->SpecificFields.Function1.RegOffset  = (UINT32)&pLuft->SpecificFields.Function1.RegKey;              //-0x56-:
    gLuftAcpiTable->SpecificFields.Function1.Reserved1  = 0x54;                             //-0x5A-:
    gLuftAcpiTable->SpecificFields.Function1.Reserved2  = 0x5C;                             //-0x62-:
    gLuftAcpiTable->SpecificFields.Function1.Reserved3  = 0x64;                             //-0x6A-:
    gLuftAcpiTable->SpecificFields.Function1.Reserved4  = 0x6C;                             //-0x72-:
    gLuftAcpiTable->SpecificFields.Function1.RegKey.KeyNum      = 0x04;                     //-0x7A-:  //lisa_dd //Rongzq_update
    gLuftAcpiTable->SpecificFields.Function1.RegKey.KeyOff1     = (UINT32)&pLuft->SpecificFields.Function1.RegKey.Key1;      //-0x7E-:   //Rongzq key1 to 0x8E
    gLuftAcpiTable->SpecificFields.Function1.RegKey.KeyOff2     = (UINT32)&pLuft->SpecificFields.Function1.RegKey.Key2;      //-0x82-:
    gLuftAcpiTable->SpecificFields.Function1.RegKey.KeyOff3     = (UINT32)&pLuft->SpecificFields.Function1.RegKey.Key3;      //-0x86-:
    gLuftAcpiTable->SpecificFields.Function1.RegKey.KeyOff4     = (UINT32)&pLuft->SpecificFields.Function1.RegKey.Key4;      //-0x8A-:

    //str 1
    str_item = SearchStr(L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\services\\USBF");
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.KeyNameOff		= str_item->offset;	//-0x8E-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.KeyNameSize	= str_item->len;	//-0x92-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.ItemNum		= 0x05;				//-0x96-:  //lisa_dd
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.ItemOff1		= (UINT32)&pLuft->SpecificFields.Function1.RegKey.Key1.Item1;		//-0x9A-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.ItemOff2		= (UINT32)&pLuft->SpecificFields.Function1.RegKey.Key1.Item2;		//-0x9E-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.ItemOff3		= (UINT32)&pLuft->SpecificFields.Function1.RegKey.Key1.Item3;		//-0xA2-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.ItemOff4		= (UINT32)&pLuft->SpecificFields.Function1.RegKey.Key1.Item4;		//-0xA6-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.ItemOff5		= (UINT32)&pLuft->SpecificFields.Function1.RegKey.Key1.Item5;		//-0xAA-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.ItemOff6		= (UINT32)&pLuft->SpecificFields.Function1.RegKey.Key1.Item6;		//-0xAE-:

    //str 2
	str_item = SearchStr(L"DisplayName");
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item1.VluNameOff		= str_item->offset;		//-0xB2-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item1.VluNameSize		= str_item->len;		//-0xB6-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item1.Type				= 0x01;		//-0xBA-:

    //str 3
    str_item = SearchStr(L"USBF");
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item1.Value			= str_item->offset;		//-0xBE-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item1.ValueSize		= str_item->len;		//-0xC2-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item1.Action			= 0x01;		//-0xC6-:

    //str 4
    str_item = SearchStr(L"Group");
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item2.VluNameOff		= str_item->offset;	    //-0xCA-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item2.VluNameSize		= str_item->len;		//-0xCE-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item2.Type				= 0x01;		//-0xD2-:

    //str 5
    str_item = SearchStr(L"Filter");
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item2.Value			= str_item->offset;		//-0xD6-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item2.ValueSize		= str_item->len;		//-0xDA-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item2.Action			= 0x01;		//-0xDA-:

    //str 6
    str_item = SearchStr(L"Start");
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item3.VluNameOff		= str_item->offset;	    //-0xDE-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item3.VluNameSize		= str_item->len;	    //-0xE2-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item3.Type				= 0x04;		//-0xE6-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item3.Value			= 0x00;		//-0xEA-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item3.ValueSize		= 0x00;		//-0xEE-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item3.Action			= 0x01;		//-0xF2-:

    //str 7
    str_item = SearchStr(L"Type");
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item4.VluNameOff		= str_item->offset;	    //-0xF6-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item4.VluNameSize		= str_item->len;		//-0xFA-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item4.Type				= 0x04;		//-0xFE-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item4.Value			= 0x00000001;		    //-0x102-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item4.ValueSize		= 0x00;		//-0x106-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item4.Action			= 0x01;		//-0x10A-:

    //str 8
    str_item = SearchStr(L"Tag");
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item5.VluNameOff		= str_item->offset;	    //-0x10E-:	
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item5.VluNameSize		= str_item->len;		//-0x112-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item5.Type				= 0x04;		//-0x116-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item5.Value			= 0x00000001;	        //-0x11A-:	
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item5.ValueSize		= 0x00;		//-0x11E-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item5.Action			= 0x01;		//-0x122-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item6.VluNameOff		= 0x00;		//-0x126-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item6.VluNameSize		= 0x00;		//-0x12A-:	
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item6.Type				= 0x00;		//-0x12E-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item6.Value			= 0x00;		//-0x132-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item6.ValueSize		= 0x00;		//-0x136-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key1.Item6.Action			= 0xFF;		//-0x13A-:

    //str 9
    str_item = SearchStr(L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\Class\\{4D36E967-E325-11CE-BFC1-08002BE10318}");
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key2.KeyNameOff			= str_item->offset;	//-0x142-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key2.KeyNameSize		= str_item->len;	//-0x146-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key2.ItemNum			= 0x01;				//-0x14E-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key2.ItemOff1			= 0x166;			//-0x14E-:

	//str 10
	str_item = SearchStr(L"UpperFilters");
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key2.Item1.VluNameOff	= str_item->offset;	//-0x166-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key2.Item1.VluNameSize	= str_item->len;	//-0x166-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key2.Item1.Type			= 0x07;		//-0x16A-:

    //str 11
    str_item = SearchStr(L"USBF");
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key2.Item1.Value		= str_item->offset;	//-0x16E-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key2.Item1.ValueSize	= str_item->len;	//-0x172-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key2.Item1.Action		= 0x03;		//-0x176-:

    //str 12
    str_item = SearchStr(L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\Class\\{36FC9E60-C465-11CF-8056-444553540000}");
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key3.KeyNameOff			= str_item->offset;	//-0x1F6-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key3.KeyNameSize		= str_item->len;	//-0x1FA-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key3.ItemNum			= 0x01;				//-0x1FE-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key3.ItemOff1			= (UINT32)&pLuft->SpecificFields.Function1.RegKey.Key3.Item1;	//-0x202-:

    //str 13
    str_item = SearchStr(L"LowerFilters");
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key3.Item1.VluNameOff	= str_item->offset;	//-0x216-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key3.Item1.VluNameSize	= str_item->len;	//-0x21A-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key3.Item1.Type			= 0x07;		//-0x21E-:

    //str 14
    str_item = SearchStr(L"USBF");
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key3.Item1.Value		= str_item->offset;	//-0x222-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key3.Item1.ValueSize	= str_item->len;	//-0x226-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key3.Item1.Action		= 0x03;		//-0x22A-:

    //str 15
    str_item = SearchStr(L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\Class\\{4D36E965-E325-11CE-BFC1-08002BE10318}");
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key4.KeyNameOff			= str_item->offset;	//-0x2AA-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key4.KeyNameSize		= str_item->len;	//-0x2AE-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key4.ItemNum			= 0x01;				//-0x2B2-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key4.ItemOff1			= (UINT32)&pLuft->SpecificFields.Function1.RegKey.Key4.Item1;	//-0x2B6-:

    //str 16
    str_item = SearchStr(L"LowerFilters");
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key4.Item1.VluNameOff	= str_item->offset; //-0x2CE-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key4.Item1.VluNameSize	= str_item->len;	//-0x2BE-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key4.Item1.Type			= 0x07;		//-0x2C2-:

	//str 17
    str_item = SearchStr(L"USBF");
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key4.Item1.Value		= str_item->offset;	//-0x2C6-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key4.Item1.ValueSize	= str_item->len;	//-0x2CA-:
	gLuftAcpiTable->SpecificFields.Function1.RegKey.Key4.Item1.Action		= 0x03;		//-0x2CE-:


    //Function 2 Fields:
    gLuftAcpiTable->SpecificFields.Function2.FuncName   = LUFT_SIG;     //-0x2A6-:The Beginning of Function 2 Field;
    gLuftAcpiTable->SpecificFields.Function2.Switch     = 0x00;         //-0x2AA-:Disable;
    gLuftAcpiTable->SpecificFields.Function2.LastRun    = 0x00;         //-0x2AE-:NO;
    gLuftAcpiTable->SpecificFields.Function2.RegKey.Key2.Item6.Action   = 0x55AA55AA;

	//Function 3 Fields:
	gLuftAcpiTable->SpecificFields.Function3.FuncName	= LUFT_SIG;		//-0x512-:The Beginning of Function 3 Field;
	gLuftAcpiTable->SpecificFields.Function3.Switch		= 0x00;			//-0x516-:Disable;
	gLuftAcpiTable->SpecificFields.Function3.LastRun	= 0x00;			//-0x51A-:NO;
	gLuftAcpiTable->SpecificFields.Function3.RegKey.Key2.Item6.Action	= 0x55AA55AA;	//-0x6C6-:The End of Function 3 Field;
	
	//Function Reseverd Fields:
	gLuftAcpiTable->SpecificFields.FuncRevd.FuncName	= LUFT_SIG;		//-0x77E-:The Beginning of Function Reserved Field;
	gLuftAcpiTable->SpecificFields.FuncRevd.Switch		= 0x00;			//-0x782-:Disable;	
	gLuftAcpiTable->SpecificFields.FuncRevd.LastRun		= 0x00;			//-0x786-:NO;	
	gLuftAcpiTable->SpecificFields.FuncRevd.RegKey.Key2.Item6.Action	= 0x55AA55AA;	//-0x932-:The End of Function Reserved Field;

    //ACPI Standard Header
    MemSet(T_ACPI_LUFT_OEM_ID, 6, ' ');
    MemCpy(T_ACPI_LUFT_OEM_ID, LenovoACPILUFTOemId, (sizeof(LenovoACPILUFTOemId)>6 ? 6:(sizeof(LenovoACPILUFTOemId)-1)));    

    MemSet(T_ACPI_LUFT_OEM_TBL_ID, 8, ' ');
    MemCpy(T_ACPI_LUFT_OEM_TBL_ID, LenovoACPILUFTOemTableId, (sizeof(LenovoACPILUFTOemTableId)>8 ? 8:(sizeof(LenovoACPILUFTOemTableId)-1))); 
  
	gLuftAcpiTable->Header.Signature   		= LUFT_SIG;
    gLuftAcpiTable->Header.Length			= sizeof(EFI_ACPI_LUFT);
   	gLuftAcpiTable->Header.Revision			= 0x01;
    gLuftAcpiTable->Header.Checksum			= 0x00;
   	MemCpy ((UINT8*)&gLuftAcpiTable->Header.OemId, T_ACPI_LUFT_OEM_ID, 6);
    MemCpy ((UINT8*)&gLuftAcpiTable->Header.OemTblId, T_ACPI_LUFT_OEM_TBL_ID, 8);
    gLuftAcpiTable->Header.OemRev           = 0x01;
    gLuftAcpiTable->Header.CreatorId        = CREATOR_ID_AMI;
    gLuftAcpiTable->Header.CreatorRev       = CREATOR_REV_MS;

    
    //---- 5. Set the ACPI table. The End. ----
    Status = gEfiAcpiSupport->SetAcpiTable(
                                           gEfiAcpiSupport,
                                           gLuftAcpiTable,
                                           TRUE,
                                           EFI_ACPI_TABLE_VERSION_ALL,
                                           &TableHandle);
    LEM_DEBUG (( DEBUG_VERBOSE , "[Luft] SetAcpiTable gLuftAcpiTable Status = %r \n",Status));
    
    Status = gEfiAcpiSupport->PublishTables(
                                           gEfiAcpiSupport,
                                           EFI_ACPI_TABLE_VERSION_ALL);
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Luft] PublishTables gLuftAcpiTable Status = %r \n",Status));
    if(!EFI_ERROR(Status))
    {
//        LEMEfiLibNamedEventSignal(&gLenovoUltraFunctionTableInstalledGuid);
//        LEM_DEBUG (( DEBUG_VERBOSE , "[Luft] Install gLenovoUltraFunctionTableInstalledGuid \n"));
    }
    else
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[Luft] PublishTables failed.\n"));
        return EFI_UNSUPPORTED;
    }
    
    return EFI_SUCCESS;
}
 
/**
    Procedure: UltraFunctionTableEntry
    Description: 
                
    @param  
            
    @retval EFI_STATUS
     
**/
//EFI_STATUS
//UltraFunctionTableEntry(
//    IN EFI_HANDLE                   ImageHandle,
//    IN EFI_SYSTEM_TABLE             *SystemTable
//)

void
UltraFunctionTableEntry()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
//    InitAmiLib(ImageHandle, SystemTable);
    //InitAmiLib done in LEMAllDriversConnectedEventHook.c
    
    Status = InstallLuftAcpiTableMain();
    
//    return Status;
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
