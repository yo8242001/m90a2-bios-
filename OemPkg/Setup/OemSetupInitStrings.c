//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

//**********************************************************************
//<AMI_FHDR_START>
//
// Name:  OemInitSetupStrings.c
//
// Description: This function init the setup strings which used in OEM setup.
//
//<AMI_FHDR_END>
//**********************************************************************
#include <Token.h>
#include <Setup.h>
#include <AmiDxeLib.h>
#include <Protocol/AmiCpuInfo.h>
#include <Library/CpuCspLib.h>
#include <MeBiosPayloadHob.h>
#include <Library/HobLib.h>
#include <AmiCspLib.h>
#include <AmiChipsetIoLib.h>
#include <CpuDataStruct.h>
#include <FspInfoHob.h>
#include <Register\ArchitecturalMsr.h>
//EIP567526 [USI][Lenovo-AIO][M90a-2]In BIOS Setup Menu,the EC Version is wrong. >>++
#include <Pci.h>
#include <OemPkg\Include\Library\OemBoardIdLib.h>   //EIP567526 [USI][Lenovo-AIO][M90a-2]In BIOS Setup Menu,the EC Version is wrong. +

#define BRAM_INDX_PORT               IT8638_BRAM_BASE_ADDRESS
#define BRAM_DATA_PORT               IT8638_BRAM_BASE_ADDRESS + 1
//EIP567526 [USI][Lenovo-AIO][M90a-2]In BIOS Setup Menu,the EC Version is wrong. <<++

//EIP572185 [USI][Lenovo-AIO][M90a-2] In BIOS Setup, ME FW no data >>+
#pragma pack (1)
typedef struct{
    UINT8         MeFirmwareInfo;
    UINT32        MeMajor;
    UINT32        MeMinor;
    UINT32        MeHotFix;
    UINT32        MeBuildNo;
    UINT8         MeFwType ;
} ME_INFO_SETUP_DATA;
#pragma pack ()

#define ME_INFO_SETUP_GUID_LOCAL \
  {0x78259433, 0x7B6D, 0x4DB3, 0x9A, 0xE8, 0x36, 0xC4, 0xC2, 0xC3, 0xA1, 0x7D}
#define MBP_WRAP_PROTOCOL_GUID \
        { 0x2f5dd2d, 0xad22, 0x4ad0, { 0x83, 0x88, 0xd1, 0x26, 0x5e, 0xab, 0xdc, 0xb7 }}
//EIP572185 [USI][Lenovo-AIO][M90a-2] In BIOS Setup, ME FW no data <<+ 		

AMI_CPU_INFO    *gCpuInfo = NULL;

//EIP602831 [USI][Lenovo-AIO][M90a-2] M930z2 / M838z2 CPU MCU Version no data >>--
//-static EFI_GUID gMicrocodeFfsGuid = 
//-    {0x17088572, 0x377F, 0x44ef, 0x8F, 0x4E, 0xB0, 0x9F, 0xFF, 0x46, 0xA0, 0x70};
//-
//-/**
//- * GetCpuSignature
//- * @param VOID
//- * @return
//- */
//-
//-UINT32 GetCpuSignature (
//-  VOID
//-  )
//-{
//-  EFI_CPUID_REGISTER  CpuidRegs;
//-  AsmCpuid (
//-          1,
//-          &CpuidRegs.RegEax,
//-          &CpuidRegs.RegEbx,
//-          &CpuidRegs.RegEcx,
//-          &CpuidRegs.RegEdx
//-          );
//-
//-  return CpuidRegs.RegEax;
//-}
//EIP602831 [USI][Lenovo-AIO][M90a-2] M930z2 / M838z2 CPU MCU Version no data <<--

//EIP572185 [USI][Lenovo-AIO][M90a-2] In BIOS Setup, ME FW no data >>+
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   InitAmtRegardingStrings
//
// Description: Init Amt Regarding Strings 
//
// Input:       HiiHandle
//
// Output:      None
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID
InitAmtRegardingStrings(
    IN EFI_HII_HANDLE   HiiHandle
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    EFI_GUID                gMeInfoSetpuDataGuid = ME_INFO_SETUP_GUID_LOCAL;
    ME_INFO_SETUP_DATA      MeInfoData;
    ME_BIOS_PAYLOAD         *MeBiosPayload = NULL;
    UINT8                    AmtPlatformBrand;
    EFI_GUID                gEfiGlobaleGuid = EFI_GLOBAL_VARIABLE;
    EFI_GUID                gMbpWrapperProtocolGuid = MBP_WRAP_PROTOCOL_GUID;
    UINTN                   StringLength = 0;
    UINTN                   VarSize = 0;
    CHAR16                  *String[] = {
            L"None",
            L"Intel(R) AMT",
            L"Intel(R) Standard Manageability",
            L"Intel Reserved",
            L"Intel Reserved"
     };

    VarSize = sizeof(ME_INFO_SETUP_DATA);
    Status = pRS->GetVariable(
            L"MeInfoSetup",
            &gMeInfoSetpuDataGuid,
            NULL,
            &VarSize,
            &MeInfoData
    );

    if(!EFI_ERROR(Status))
    {
        InitString(
            HiiHandle,STRING_TOKEN(ME_FIRMWARE_VER_INFO_VALUE), 
            L"%d.%d.%d.%d", 
            MeInfoData.MeMajor,
            MeInfoData.MeMinor,
            MeInfoData.MeHotFix,
            MeInfoData.MeBuildNo
        );
    }

    Status = pBS->LocateProtocol(&gMbpWrapperProtocolGuid, NULL, &MeBiosPayload);
    if(EFI_ERROR(Status)){
      DEBUG ((DEBUG_ERROR, "HeciGetMeFwInfo: No MBP Data Protocol available\n"));
      return ;
    }
    AmtPlatformBrand= MeBiosPayload->FwPlatType.RuleData.Fields.PlatformBrand;
    switch(AmtPlatformBrand)
    {
        StringLength = 0x100;
        case NoBrand:  //0 - No brand
            InitString(HiiHandle, STRING_TOKEN(MANAGEABILITY_TYPE_INFO_VALUE), L"%s", String[0]);
            break;
        case IntelAmtBrand: //1 - Intelr AMT brand
        if(!EFI_ERROR(Status))
            InitString(HiiHandle, STRING_TOKEN(MANAGEABILITY_TYPE_INFO_VALUE), L"%s", String[1]);
            break;
        case IntelStandardManageabilityBrand: //2 - Intelr Standard Manageability brand
            InitString(HiiHandle, STRING_TOKEN(MANAGEABILITY_TYPE_INFO_VALUE), L"%s", String[2]);
            break;
        case IntelReservedBrand1: //3 - Reserver brand
            InitString(HiiHandle, STRING_TOKEN(MANAGEABILITY_TYPE_INFO_VALUE), L"%s", String[3]);
            break;
        case IntelReservedBrand2: //4 - Reserver brand
            InitString(HiiHandle, STRING_TOKEN(MANAGEABILITY_TYPE_INFO_VALUE), L"%s", String[4]);
            break;
        default:
            break;
    }
}
//EIP572185 [USI][Lenovo-AIO][M90a-2] In BIOS Setup, ME FW no data <<+ 

//EIP602831 [USI][Lenovo-AIO][M90a-2] M930z2 / M838z2 CPU MCU Version no data >>--
//-//<AMI_PHDR_START>
//-//----------------------------------------------------------------------------
//-//
//-// Procedure:   FindMicrocodeInFv
//-//
//-// Description: This function trying to find the Microcode FFS in FVs.
//-//
//-// Input:       NONE
//-//
//-// Output:      Return the found Micorcode address.
//-//
//-//----------------------------------------------------------------------------
//-//<AMI_PHDR_END>
//-MICROCODE_HEADER *FindMicrocodeInFv(VOID)
//-{
//-    UINTN  uCodeFvAddr = FV_MICROCODE_BASE;
//-    UINT8  *pEndOfFv = (UINT8*)uCodeFvAddr + ((EFI_FIRMWARE_VOLUME_HEADER*)uCodeFvAddr)->FvLength - 1;
//-    UINT8  *pFfs = (UINT8*)uCodeFvAddr + ((EFI_FIRMWARE_VOLUME_HEADER*)uCodeFvAddr)->HeaderLength;
//-    UINT8  *pEndOfFfs;
//-    UINT32 FfsSize;
//-
//-    MICROCODE_HEADER *pUc;
//-    UINT32 UcSize;
//-    UINT32 CpuSignature = GetCpuSignature();
//-    UINT8  CpuFlags = (UINT8)(Shr64(ReadMsr(0x17), 50)) & 7;
//-    UINT8  UcFlag = 1 << CpuFlags;
//-
//-    //Check for corrupt firmware volume.
//-    if (((EFI_FIRMWARE_VOLUME_HEADER*)uCodeFvAddr)->Signature != 'HVF_') return 0;
//-
//-    if (pEndOfFv <= pFfs) return 0;
//-
//-    while(TRUE) {
//-        // ...AMI_OVERRIDE...  >>>
//-        //if (*(UINT32*)pFfs == 0xffffffff) return 0;
//-        // ...AMI_OVERRIDE...  >>>
//-
//-        if (pFfs >= pEndOfFv) return 0;
//-
//-
//-        FfsSize = *(UINT32*)&((EFI_FFS_FILE_HEADER*)pFfs)->Size & 0xffffff;
//-
//-        //Find Microcode file
//-        if (guidcmp(&((EFI_FFS_FILE_HEADER*)pFfs)->Name, &gMicrocodeFfsGuid) == 0)
//-            break;
//-
//-        if ((pFfs + FfsSize) <= pFfs) return 0; //Corruption? 
//-        pFfs +=  FfsSize;  //Next file.
//-        pFfs = (UINT8*)(((UINT32)pFfs + 7) & ~7);  //Align on 8 byte boundary.
//-    }
//-
//-    pEndOfFfs = pFfs + FfsSize;
//-    //Find Microcode
//-    pUc = (MICROCODE_HEADER*)(pFfs + sizeof(EFI_FFS_FILE_HEADER));    
//-    
//-    while(TRUE) {
//-        if (pUc->HeaderVersion != 1) return 0;  //End of microcode or corrupt.
//-        UcSize = pUc->DataSize ? pUc->TotalSize : 2048;
//-        if (pUc->CpuSignature == CpuSignature && (pUc->Flags & UcFlag))
//-            break;
//-
//-#if PACK_MICROCODE
//-        UcSize = (UcSize + (16 - 1)) & ~(16 - 1);
//-#else
//-        UcSize = (UcSize + (MICROCODE_BLOCK_SIZE - 1)) & ~(MICROCODE_BLOCK_SIZE - 1);
//-#endif
//-        if (((UINT64)(UINTN)pUc + UcSize) >= (UINT64)(UINTN)pEndOfFfs) return 0;   //End of uc or corrupt
//-
//-        pUc = (MICROCODE_HEADER*)((UINT8*)pUc + UcSize);           
//-    }
//-
//-    return pUc; 
//-}
//EIP602831 [USI][Lenovo-AIO][M90a-2] M930z2 / M838z2 CPU MCU Version no data <<--

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   InitMicrocodeStrings
//
// Description: This function Initializes the setup strings for Advanced formset.
//
// Input:       EFI_HII_HANDLE   HiiHandle
//
// Output:      None
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID InitMicrocodeStrings(IN EFI_HII_HANDLE   HiiHandle)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    EFI_GUID                gAmiCpuInfoProtocolGuid    = AMI_CPU_INFO_PROTOCOL_GUID;
    AMI_CPU_INFO_PROTOCOL   *CpuInfoProtocol = NULL;

    MICROCODE_HEADER        *uCodeLoaded = NULL;
    UINT32                  LoadeduCodeDate = 0;

    Status = pBS->LocateProtocol(&gAmiCpuInfoProtocolGuid, NULL, &CpuInfoProtocol);
    if(!EFI_ERROR(Status))
        Status = CpuInfoProtocol->GetCpuInfo(CpuInfoProtocol, 0, &gCpuInfo);

    if(!EFI_ERROR(Status) && gCpuInfo != NULL)
        InitString(HiiHandle, STRING_TOKEN(CPUID_INFO_VALUE), L"%X", gCpuInfo->Version);

    uCodeLoaded = (MICROCODE_HEADER *) CPULib_FindMicrocode(); //EIP602831 [USI][Lenovo-AIO][M90a-2] M930z2 / M838z2 CPU MCU Version no data*

    if(uCodeLoaded)
    {
        LoadeduCodeDate = uCodeLoaded->Date;

        if(gCpuInfo->MicroCodeVers != 0)
        {
            InitString(HiiHandle,
                STRING_TOKEN(MICROCODE_REVISION_INFO_VALUE),
                L"%08X (%02x/%02x/%04X)",
                (UINT32)(uCodeLoaded->UpdateRevision),
                (UINT8)(Shr64(LoadeduCodeDate, 24)),
                (UINT8)(Shr64(LoadeduCodeDate, 16)),
                (UINT16)(LoadeduCodeDate & 0xFFFF)
            );
        }
    }
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   InitSetupStringForAdvancedForm
//
// Description: This function Initializes the setup strings for Advanced formset.
//
// Input:       EFI_HII_HANDLE   HiiHandle
//
// Output:      None
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID InitSetupStringForAdvancedForm(IN EFI_HII_HANDLE   HiiHandle)
{
    InitMicrocodeStrings(HiiHandle);
    InitAmtRegardingStrings (HiiHandle); //EIP572185 [USI][Lenovo-AIO][M90a-2] In BIOS Setup, ME FW no data >>+
    return;
}

//EIP567526 [USI][Lenovo-AIO][M90a-2]In BIOS Setup Menu,the EC Version is wrong. >>++
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   InitEthernetMACAddressStrings
//
// Description: This function Initializes the setup strings for Advanced formset.
//
// Input:       EFI_HII_HANDLE   HiiHandle
//
// Output:      None
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID InitEthernetMACAddressStrings(IN EFI_HII_HANDLE   HiiHandle)       
{
    UINT32  GbeBar = 0;
    UINT32  PciBar0 = 0;
    UINT32  GbeMac = 0;
    UINT32  MacDW1 = 0;
    UINT32  MacDW2 = 0;
    UINT32  GbeCsr = 0x5400;   
    UINT16  ClassCode = 0;
    UINT8   Mac1,Mac2,Mac3,Mac4,Mac5,Mac6;      //GBE MAC addr=Mac1+Mac2+..+Mac6

    UINT8   Counter=0; 
    UINT8   DeviceBus=0;
    UINT32  MacAddressPoint =0;
    UINT8   MacAddress[6];
    UINT32  LanVidDid =0;
    UINT8   DetectLanLoop = 0;  
    UINT8   FunctionPort[] ={0x00, 0x01, 0x04};  
    EFI_STATUS Status = EFI_SUCCESS;
    UINT8   BoardId;	
    
    BoardId = OemGetBoardId();	    
    
	if(BoardId == 0 || BoardId == 1 || BoardId == 3){
	    ClassCode = READ_PCI16 (0, 0x1F, 0x06, PCI_SCC);
	    if( ((UINT8)ClassCode) == PCI_CL_NETWORK_SCL_ETHERNET && \
	        (UINT8)(ClassCode >> 8) == PCI_CL_NETWORK )
	    { 
	        GbeBar = READ_PCI32 (0, 0x1F, 0x06, PCI_BAR0);
	        if(GbeBar != 0)
	        {
	            if( (GbeBar & BIT00) == 0)          //Mem Range
	            {              
	                GbeMac = GbeBar+GbeCsr;
	                MacDW1 = *(UINT32*)GbeMac;      //Use dword to get GBE MAC
	                MacDW2 = *(UINT32*)(GbeMac+4);
	                Mac1 = (UINT8)MacDW1;
	                Mac2 = (UINT8)(MacDW1>>8);
	                Mac3 = (UINT8)(MacDW1>>16);
	                Mac4 = (UINT8)(MacDW1>>24);
	                Mac5 = (UINT8)MacDW2;
	                Mac6 = (UINT8)(MacDW2>>8);     
	                InitString(HiiHandle, STRING_TOKEN(STR_BIOS_MAC_ADDR_VALUE), \
	                                             L"%02X-%02X-%02X-%02X-%02X-%02X", \
	                                             Mac1, \
	                                             Mac2, \
	                                             Mac3, \
	                                             Mac4, \
	                                             Mac5, \
	                                             Mac6);
	            }             
	         }
	     }
	}else if(BoardId == 2 || BoardId == 4){
    
	    for(DetectLanLoop = 0 ;DetectLanLoop < sizeof(FunctionPort); DetectLanLoop++)
	    {
	        DeviceBus = READ_PCI8 (0, 0x1C, FunctionPort[DetectLanLoop], 0x19);
	        if(DeviceBus != 0xff)
	        {     
	            LanVidDid = READ_PCI32 (DeviceBus, 0x0, 0x0, PCI_VID);        
	            if (LanVidDid == 0x816810EC)
	            {
	                MacAddressPoint = READ_PCI32 (DeviceBus, 0x0, 0x0, 0x18);     
	                // Get actual Address from 0 by set last bit to 0
	                MacAddressPoint &= 0xFFFFFFF0;
                    
	                // Read the Mac Address from this IO Address
	                for(Counter=0; Counter<6; Counter++)
	                    MacAddress[Counter] = MmioRead8(MacAddressPoint+Counter);
                        
	                InitString(HiiHandle, STRING_TOKEN(STR_BIOS_MAC_ADDR_VALUE), \
	                        L"%02X-%02X-%02X-%02X-%02X-%02X", \
	                        MacAddress[0], \
	                        MacAddress[1], \
	                        MacAddress[2], \
	                        MacAddress[3], \
	                        MacAddress[4], \
	                        MacAddress[5]);
                                                
	            }
	        }
	    }
	}
    return;
     
 }
//EIP567526 [USI][Lenovo-AIO][M90a-2]In BIOS Setup Menu,the EC Version is wrong. <<++

/**
 * Initialize Oem Setup String
 */

VOID InitOemSetupStrings (
        IN EFI_HII_HANDLE   HiiHandle,
        IN UINT16           Class )
{
//EIP567526 [USI][Lenovo-AIO][M90a-2]In BIOS Setup Menu,the EC Version is wrong. >>++
    if (Class == MAIN_FORM_SET_CLASS)
	    InitEthernetMACAddressStrings(HiiHandle);
//EIP567526 [USI][Lenovo-AIO][M90a-2]In BIOS Setup Menu,the EC Version is wrong. <<++

    if (Class == ADVANCED_FORM_SET_CLASS)
        InitSetupStringForAdvancedForm(HiiHandle);
    return;
}


