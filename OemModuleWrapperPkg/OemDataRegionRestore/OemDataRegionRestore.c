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
// Revision History
// ----------------
// $Log:\OemModuleWrapperPkg\RestoreOemRegionData\OemDataRegionRestore.c  $
//
// 1. 2018/08/08 11:11:11 $
//   Initial Version.
//      
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: OemDataRegionRestore.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Setup.h>
#include <Protocol\AmiSmbios.h>
#include <Library\OEMEMLib.h>
#include <Library\LEMBSPLib.h>
#include <OemProtocol.h>
#include "LenovoModulePkg\Protocol\RomHoleReplacementProtocol\RomHoleReplacement.h"
#include <OA3RomHoleData.h>
#include <OA2RomHoleData.h>
#include "Smbios\SmbiosDmiEdit\SmbiosDmiEdit.h"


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

#define OemDataRegionByteDefaultVal 0xFF
#define DmiVarNumCount 27   //Recorded DmiVar Count
#define DmiVarNumLength 31  //Recorded DmiVar Length
DMI_VAR   *DmiArray = NULL;

UINTN OemDataOffset[] = {
                              0x30,     //Smbios type 1, offset 0x05, Product Name
                              0x50,     //Smbios type 1, offset 0x06, version
                              0x70,     //Smbios type 1, offset 0x07, serial number
                              0x90,     //Smbios type 1, offset 0x08, UUID
                              0xA0,     //Smbios type 1, offset 0x1A, family
                              0xC0,     //Smbios type 2, offset 0x06, Version
                              0xE0,     //Smbios type 2, offset 0x07, Serial Number
                              0x100,    //Smbios type 2, offset 0x08, Asset Tag
                              0x120,    //Smbios type 3, offset 0x06, Version
                              0x140,    //Smbios type 3, offset 0x07, Serial Number
                              0x160,    //Smbios type 3, offset 0x08, Asset Tag
                              0x180,    //Smbios type 11, offset 0x05, string 3
                              0x1C0,    //Smbios type 11, offset 0x05, string 4
                              0x200,    //Smbios type 11, offset 0x05, string 5
                              0x240,    //Smbios type 11, offset 0x05, string 6
                              0x280,    //Smbios type 11, offset 0x05, string 7
                              0x2C0,    //Smbios type 11, offset 0x05, string 8
                              0x300,    //Smbios type 11, offset 0x05, string 9
                              0x340,    //Smbios type 11, offset 0x05, string 10
                              0x380,    //Smbios type 11, offset 0x05, string 11
                              0x3C0,    //Smbios type 11, offset 0x05, string 12
                              0x400,    //Smbios type 11, offset 0x05, string 13
                              0x440,    //Smbios type 11, offset 0x05, string 14
                              0x480,    //Smbios type 11, offset 0x05, string 15
                              0x1000,   //OA3 Data
                              0x1800,   //OA2 Data
                              OEM_DATA_REGION_BACKUP_SETUP_ITEM_OFFSET,
//                              0x2000,   //System Manufacturing setting
//                              0x3000,   //Security Block(Block 6)
//                              0x3080,   //Mailbox(Block 7)
//                              0x4000,   //OEM Logo
                              };

//Maximum Size
UINTN OemDataSize[] = {
                              32,    //Smbios type 1, offset 0x05, Product Name
                              32,    //Smbios type 1, offset 0x06, version
                              32,    //Smbios type 1, offset 0x07, serial number
                              16,    //Smbios type 1, offset 0x08, UUID
                              32,    //Smbios type 1, offset 0x1A, family
                              32,    //Smbios type 2, offset 0x06, Version
                              32,    //Smbios type 2, offset 0x07, Serial Number
                              32,    //Smbios type 2, offset 0x08, Asset Tag
                              32,    //Smbios type 3, offset 0x06, Version
                              32,    //Smbios type 3, offset 0x07, Serial Number
                              32,    //Smbios type 3, offset 0x08, Asset Tag
                              64,    //Smbios type 11, offset 0x05, string 3
                              64,    //Smbios type 11, offset 0x05, string 4
                              64,    //Smbios type 11, offset 0x05, string 5
                              64,    //Smbios type 11, offset 0x05, string 6
                              64,    //Smbios type 11, offset 0x05, string 7
                              64,    //Smbios type 11, offset 0x05, string 8
                              64,    //Smbios type 11, offset 0x05, string 9
                              64,    //Smbios type 11, offset 0x05, string 10
                              64,    //Smbios type 11, offset 0x05, string 11
                              64,    //Smbios type 11, offset 0x05, string 12
                              64,    //Smbios type 11, offset 0x05, string 13
                              64,    //Smbios type 11, offset 0x05, string 14
                              64,    //Smbios type 11, offset 0x05, string 15
                              sizeof(Digital_Marker),   //OA3 Data
                              sizeof(LE_SLP20_ROMHOLE_DATA),   //OA2 Data
                              OEM_DATA_REGION_BACKUP_SETUP_ITEM_SIZE,
//                            4,     //System Manufacturing setting
//                            0x80,  //Security Block(Block 6)
//                            0x40,  //Mailbox(Block 7)
//                            16384, //OEM Logo
                              };

CHAR16 OemDataSetupVarName[DmiVarNumCount][DmiVarNumLength] = {
                              L"DmiVar0100010500",      //Smbios type 1, offset 0x05, Product Name
                              L"DmiVar0100010600",      //Smbios type 1, offset 0x06, version
                              L"DmiVar0100010700",      //Smbios type 1, offset 0x07, serial number
                              L"DmiVar0100010800",      //Smbios type 1, offset 0x08, UUID
                              L"DmiVar0100011a00",      //Smbios type 1, offset 0x1A, family
                              L"DmiVar0200020600",      //Smbios type 2, offset 0x06, Version
                              L"DmiVar0200020700",      //Smbios type 2, offset 0x07, Serial Number
                              L"DmiVar0200020800",      //Smbios type 2, offset 0x08, Asset Tag
                              L"DmiVar0300030600",      //Smbios type 3, offset 0x06, Version
                              L"DmiVar0300030700",      //Smbios type 3, offset 0x07, Serial Number
                              L"DmiVar0300030800",      //Smbios type 3, offset 0x08, Asset Tag
                              L"DmiVar0bXXXXX200",      //Smbios type 11, offset 0x05, string 3
                              L"DmiVar0bXXXXX300",      //Smbios type 11, offset 0x05, string 4
                              L"DmiVar0bXXXXX400",      //Smbios type 11, offset 0x05, string 5
                              L"DmiVar0bXXXXX500",      //Smbios type 11, offset 0x05, string 6
                              L"DmiVar0bXXXXX600",      //Smbios type 11, offset 0x05, string 7
                              L"DmiVar0bXXXXX700",      //Smbios type 11, offset 0x05, string 8
                              L"DmiVar0bXXXXX800",      //Smbios type 11, offset 0x05, string 9
                              L"DmiVar0bXXXXX900",      //Smbios type 11, offset 0x05, string 10
                              L"DmiVar0bXXXXXa00",      //Smbios type 11, offset 0x05, string 11
                              L"DmiVar0bXXXXXb00",      //Smbios type 11, offset 0x05, string 12
                              L"DmiVar0bXXXXXc00",      //Smbios type 11, offset 0x05, string 13
                              L"DmiVar0bXXXXXd00",      //Smbios type 11, offset 0x05, string 14
                              L"DmiVar0bXXXXXe00",      //Smbios type 11, offset 0x05, string 15 
                              RomHoleReplaceOA3VarName, //OA3
                              RomHoleReplaceOA2VarName, //OA2
                              L"Setup",
                              };

DMI_VAR OemDataDmiVar[] = {
                            {0x01, 0x0001, 0x05, 0x00},     //L"DmiVar0100010500",      //Smbios type 1, offset 0x05, Product Name
                            {0x01, 0x0001, 0x06, 0x00},     //L"DmiVar0100010600",      //Smbios type 1, offset 0x06, version
                            {0x01, 0x0001, 0x07, 0x00},     //L"DmiVar0100010700",      //Smbios type 1, offset 0x07, serial number
                            {0x01, 0x0001, 0x08, 0x00},     //L"DmiVar0100010800",      //Smbios type 1, offset 0x08, UUID
                            {0x01, 0x0001, 0x1a, 0x00},     //L"DmiVar0100011a00",      //Smbios type 1, offset 0x1A, family
                            {0x02, 0x0002, 0x06, 0x00},     //L"DmiVar0200020600",      //Smbios type 2, offset 0x06, Version
                            {0x02, 0x0002, 0x07, 0x00},     //L"DmiVar0200020700",      //Smbios type 2, offset 0x07, Serial Number
                            {0x02, 0x0002, 0x08, 0x00},     //L"DmiVar0200020800",      //Smbios type 2, offset 0x08, Asset Tag
                            {0x03, 0x0003, 0x06, 0x00},     //L"DmiVar0300030600",      //Smbios type 3, offset 0x06, Version
                            {0x03, 0x0003, 0x07, 0x00},     //L"DmiVar0300030700",      //Smbios type 3, offset 0x07, Serial Number
                            {0x03, 0x0003, 0x08, 0x00},     //L"DmiVar0300030800",      //Smbios type 3, offset 0x08, Asset Tag
                            {0x0b, 0xFFFF, 0x02, 0x00},     //L"DmiVar0bXXXXX200",      //Smbios type 11, offset 0x05, string 3
                            {0x0b, 0xFFFF, 0x03, 0x00},     //L"DmiVar0bXXXXX300",      //Smbios type 11, offset 0x05, string 4
                            {0x0b, 0xFFFF, 0x04, 0x00},     //L"DmiVar0bXXXXX400",      //Smbios type 11, offset 0x05, string 5
                            {0x0b, 0xFFFF, 0x05, 0x00},     //L"DmiVar0bXXXXX500",      //Smbios type 11, offset 0x05, string 6
                            {0x0b, 0xFFFF, 0x06, 0x00},     //L"DmiVar0bXXXXX600",      //Smbios type 11, offset 0x05, string 7
                            {0x0b, 0xFFFF, 0x07, 0x00},     //L"DmiVar0bXXXXX700",      //Smbios type 11, offset 0x05, string 8
                            {0x0b, 0xFFFF, 0x08, 0x00},     //L"DmiVar0bXXXXX800",      //Smbios type 11, offset 0x05, string 9
                            {0x0b, 0xFFFF, 0x09, 0x00},     //L"DmiVar0bXXXXX900",      //Smbios type 11, offset 0x05, string 10
                            {0x0b, 0xFFFF, 0x0a, 0x00},     //L"DmiVar0bXXXXXa00",      //Smbios type 11, offset 0x05, string 11
                            {0x0b, 0xFFFF, 0x0b, 0x00},     //L"DmiVar0bXXXXXb00",      //Smbios type 11, offset 0x05, string 12
                            {0x0b, 0xFFFF, 0x0c, 0x00},     //L"DmiVar0bXXXXXc00",      //Smbios type 11, offset 0x05, string 13
                            {0x0b, 0xFFFF, 0x0d, 0x00},     //L"DmiVar0bXXXXXd00",      //Smbios type 11, offset 0x05, string 14
                            {0x0b, 0xFFFF, 0x0e, 0x00},     //L"DmiVar0bXXXXXe00",      //Smbios type 11, offset 0x05, string 15 
};

EFI_STATUS
OemDataRegionSetChecksum (
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    OEM_DXE_FLASH_PROTOCOL   *OemDxeFlashProtocol = NULL;
    UINT32          CheckSum = 0;
    UINT8           *TempBuffer;
    UINT8           i;
    

    Status = pBS->LocateProtocol(&gOemDxeFlashProtocolGuid, NULL, &OemDxeFlashProtocol);
    
    if (EFI_ERROR(Status))
        return Status;
    

    Status = pBS->AllocatePool(EfiBootServicesData, OEM_DATA_REGION_SIZE, (void**)&TempBuffer);

    if (EFI_ERROR(Status))
        return Status;
    
    //Read whole OEM data region to buffer for calculating checksum 
    for (i=0;i<OEM_DATA_REGION_SIZE/FLASH_BLOCK_SIZE;i++){
            
            //Read block one by one 
            Status = OemDxeFlashProtocol->OemDxeFlashRead (TempBuffer+FLASH_BLOCK_SIZE*i, OEM_DATA_REGION_OFFSET+FLASH_BLOCK_SIZE*i, FLASH_BLOCK_SIZE);
    }

    //Calculate checksum from first data offset
    CheckSum = CalculateCheckSum32((UINT32*)(TempBuffer+OemDataOffset[0]), OEM_DATA_REGION_SIZE-OemDataOffset[0]); 

    //Write checksum to header
    ((OEM_DATA_HEADER*)TempBuffer)->CheckSum = CheckSum;
    
    Status = OemDxeFlashProtocol->OemDxeFlashProgram (OEM_DATA_REGION_OFFSET, (UINT8*)(TempBuffer), OemDataOffset[0]); 


    
    pBS->FreePool (TempBuffer); 

    return Status;
}

EFI_STATUS
RestoreOemDataRegionBySetupVar (
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_GUID                    gSetupGuid = SETUP_GUID;
    SETUP_DATA                  SetupData;
    OEM_DXE_FLASH_PROTOCOL      *OemDxeFlashProtocol = NULL;
    UINT32                      SetupVarAttributes = 0;
    UINTN                       SetupVarSize = sizeof(SETUP_DATA);
    UINT8                       *VarBuff = NULL;
    Status = pRS->GetVariable( L"Setup",
                        &gSetupGuid,
                        &SetupVarAttributes,
                        &SetupVarSize,
                        &SetupData
                );

    if(EFI_ERROR(Status))
        return Status;
    Status = pBS->AllocatePool(EfiBootServicesData, OEM_DATA_REGION_BACKUP_SETUP_ITEM_SIZE, &VarBuff);
                
    if(!EFI_ERROR(Status)){ 
        Status = pBS->LocateProtocol(&gOemDxeFlashProtocolGuid, NULL, &OemDxeFlashProtocol);

        if(!EFI_ERROR(Status)){
#if OEM_DATA_REGION_For_INTEL
            VarBuff[0] = SetupData.LowPowerS0Idle;
#endif
            VarBuff[1] = SetupData.LEMDeviceGuard;
//          VarBuff[2] = SetupData.OemSataInterfaceMode; //OEM porting
//          VarBuff[3] = SetupData.TpmDeviceSelection;
#if EzFmpFwUpdOpt_SUPPORT
            VarBuff[4] = SetupData.TpmFwSwitch;
#endif
            VarBuff[5] = SetupData.OsOptimize;
            
            Status = OemDxeFlashProtocol->OemDxeFlashProgram(OEM_DATA_REGION_BACKUP_SETUP_ITEM_OFFSET, VarBuff, OEM_DATA_REGION_BACKUP_SETUP_ITEM_SIZE);
        }
    }
    
    pBS->FreePool (VarBuff); 

    return Status;
}

EFI_STATUS
RestoreOemDataRegionByDmiVar (
)
{
    EFI_STATUS               Status = EFI_SUCCESS;
    OEM_DXE_FLASH_PROTOCOL   *OemDxeFlashProtocol = NULL;
    EFI_GUID                 *VarGuid;
    CHAR16                   *S1 = L"                ";  //L"DmiVar%02x%04x%02x%02x"
    CHAR16                   *VariableName = NULL;
    UINTN                    DmiArraySize = DMI_ARRAY_COUNT * sizeof(DMI_VAR);
    UINTN                    VarSize = 0;
    UINT32                   Attributes = 0;
    UINT16                   Handle = 0;
    UINT8                    *VarBuff = NULL;
    UINT8                    Type = 0;
    UINT8                    Offset = 0;
    UINT8                    Flags = 0;
    UINT8                    i;

    
    Status = pBS->LocateProtocol(&gOemDxeFlashProtocolGuid, NULL, &OemDxeFlashProtocol);

    for (i=0;i<sizeof(OemDataOffset)/sizeof(UINTN);i++){ 
        VariableName = OemDataSetupVarName[i];
        VarSize = 0;
        Attributes = 0;
        
        if(!Wcscmp(RomHoleReplaceOA3VarName, OemDataSetupVarName[i]) || !Wcscmp(RomHoleReplaceOA2VarName, OemDataSetupVarName[i])){
            VarGuid = &gLenovoGlobalVariableGuid;
        }
        else{
            VarGuid = &gAmiSmbiosNvramGuid;
            Type = OemDataDmiVar[i].Type;
            Handle = OemDataDmiVar[i].Handle;
            Offset = OemDataDmiVar[i].Offset;
            Flags = OemDataDmiVar[i].Flags;
                    
            Swprintf(S1, L"DmiVar%02x%04x%02x%02x",
                            Type,
                            Handle,
                            Offset,
                            Flags);
            VariableName = S1;
        }

        Status = pRS->GetVariable ( VariableName,
                        VarGuid,
                        &Attributes,
                        &VarSize,
                        NULL);
                
        if(Status != EFI_BUFFER_TOO_SMALL) 
                continue;
                
        Status = pBS->AllocatePool(EfiBootServicesData, VarSize, &VarBuff);
            
        if(EFI_ERROR(Status)) 
            continue;
                
        Status = pRS->GetVariable ( VariableName,
                        VarGuid,
                        &Attributes,
                        &VarSize,
                        VarBuff);
            
        if(EFI_ERROR(Status)) 
            continue;

        Status = OemDxeFlashProtocol->OemDxeFlashErase(OemDataOffset[i], OemDataSize[i]);
            
        Status = OemDxeFlashProtocol->OemDxeFlashProgram(OemDataOffset[i], VarBuff, VarSize);

        pBS->FreePool (VarBuff); 
    }
    

    return Status;
}

EFI_STATUS
OemDataRegionVerifyRegion (
)
{
    EFI_STATUS               Status = EFI_SUCCESS;
    OEM_DXE_FLASH_PROTOCOL   *OemDxeFlashProtocol = NULL;
    UINT32                   CurrectCheckSum, NewCheckSum = 0;
    UINT8                    *TempBuffer;
    UINT8                    i;
    

    Status = pBS->LocateProtocol(&gOemDxeFlashProtocolGuid, NULL, &OemDxeFlashProtocol);
    
    if(EFI_ERROR(Status)) 
        return Status;
    
    Status = pBS->AllocatePool(EfiBootServicesData, OEM_DATA_REGION_SIZE, (void**)&TempBuffer);
    
    //Read whole OEM data region to buffer for calculating checksum 
    for (i=0;i<OEM_DATA_REGION_SIZE/FLASH_BLOCK_SIZE;i++){
        //Read block one by one 
        Status = OemDxeFlashProtocol->OemDxeFlashRead(TempBuffer+FLASH_BLOCK_SIZE*i, OEM_DATA_REGION_OFFSET+FLASH_BLOCK_SIZE*i, FLASH_BLOCK_SIZE);
    }
    
    CurrectCheckSum = ((OEM_DATA_HEADER*)TempBuffer)->CheckSum;
    
    //Calculate checksum from first data offset
    NewCheckSum = CalculateCheckSum32((UINT32*)(TempBuffer+OemDataOffset[0]), OEM_DATA_REGION_SIZE-OemDataOffset[0]); 
    
    if (CurrectCheckSum != NewCheckSum){
        RestoreOemDataRegionByDmiVar();
        RestoreOemDataRegionBySetupVar();
        OemDataRegionSetChecksum();
    }
    
    pBS->FreePool (TempBuffer); 

    return Status;
}

//=========================================================================================================
//Offset | Setup Item                   | Setup Variable                  | Condition 
//=========================================================================================================
//   0   | Low Power S0 Idle Capability | SETUP_DATA.LowPowerS0Idle       | OEM_DATA_REGION_For_INTEL = 1
//   1   | Device Guard                 | SETUP_DATA.LEMDeviceGuard       |
//   2   | Configure SATA as            | OEM porting                     |
//   3   | TCG Security Device          | SETUP_DATA.TpmDeviceSelection   | 
//   4   | Discrete TPM FW Switch       | SETUP_DATA.TpmFwSwitch          | EzFmpFwUpdOpt_SUPPORT = 1
//   5   | OS Optimized Defaults        | SETUP_DATA.OsOptimize           |
//=========================================================================================================
BOOLEAN
RestoreSetupVarByOemDataRegion(
    IN UINT8 *OemDataBuff
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_GUID                    gSetupGuid = SETUP_GUID;
    SETUP_DATA                  SetupData;
    UINT32                      SetupVarAttributes = 0;
    UINTN                       SetupVarSize = sizeof(SETUP_DATA);
    
    Status = pRS->GetVariable( L"Setup",
                        &gSetupGuid,
                        &SetupVarAttributes,
                        &SetupVarSize,
                        &SetupData
                );
    if(!EFI_ERROR(Status)){
        if (
#if OEM_DATA_REGION_For_INTEL
            OemDataBuff[0] != SetupData.LowPowerS0Idle ||       //OEM porting 
#endif
            OemDataBuff[1] != SetupData.LEMDeviceGuard ||
//          OemDataBuff[2] != SetupData.OemSataInterfaceMode || //OEM porting 
//          OemDataBuff[3] != SetupData.TpmDeviceSelection ||   //OEM porting 
#if EzFmpFwUpdOpt_SUPPORT
            OemDataBuff[4] != SetupData.TpmFwSwitch ||
#endif
            OemDataBuff[5] != SetupData.OsOptimize){

#if OEM_DATA_REGION_For_INTEL
            SetupData.LowPowerS0Idle = OemDataBuff[0];          //OEM porting 
#endif
            SetupData.LEMDeviceGuard = OemDataBuff[1];
//          SetupData.OemSataInterfaceMode = OemDataBuff[2];    //OEM porting 
//          SetupData.TpmDeviceSelection = OemDataBuff[3];      //OEM porting 
#if EzFmpFwUpdOpt_SUPPORT
            SetupData.TpmFwSwitch = OemDataBuff[4];
#endif
            SetupData.OsOptimize = OemDataBuff[5];

            Status = pRS->SetVariable( L"Setup",
                                &gSetupGuid,
                                SetupVarAttributes,
                                SetupVarSize,
                                &SetupData
                        );
            return TRUE;
        }
    }
    
    return FALSE;
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
// Procedure:   RestoreOemDataRegionVar
//
// Description: 
//
// Input:       IN UINT8 *OemDataBuff,
//              IN UINTN DataSize,
//              IN UINTN DataIndex,
//              IN EFI_GUID *VarGuid
//
// Output:      BOOLEAN     TRUE: not the same, need restore
//                          FALSE: the same, not need restore
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN
RestoreDmiVarByOemDataRegion(
    IN UINT8 *OemDataBuff,
    IN UINTN DataSize,
    IN UINTN DataIndex,
    IN EFI_GUID *VarGuid
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT8                       *VarBuff = NULL;
    UINT32                      Attributes = 0;
    UINTN                       VarSize = 0;
    UINTN                       Index = 0;
    UINT8                       Count = 0;
    UINT8                       Type = 0;
    UINT16                      Handle = 0;
    UINT8                       Offset = 0;
    UINT8                       Flags = 0;
    CHAR16                      *S1 = L"                ";  //L"DmiVar%02x%04x%02x%02x"
    CHAR16                      *VariableName = NULL;
    
    
    VariableName = OemDataSetupVarName[DataIndex];
    TRACE((-1,"[OemDataRegion] org VariableName = %S \n",VariableName));
    
    if(!guidcmp(VarGuid, &gAmiSmbiosNvramGuid)){
        
        Type = OemDataDmiVar[DataIndex].Type;
        Handle = OemDataDmiVar[DataIndex].Handle;
        Offset = OemDataDmiVar[DataIndex].Offset;
        Flags = OemDataDmiVar[DataIndex].Flags;
        
        TRACE((-1,"[OemDataRegion] Type = %x, Handle = %x, Offset = %x, Flags = %x \n",Type,Handle,Offset,Flags));
        Swprintf(S1, L"DmiVar%02x%04x%02x%02x",
                Type,
                Handle,
                Offset,
                Flags);
        VariableName = S1;
    }
    
    Status = pRS->GetVariable ( VariableName,
            VarGuid,
            &Attributes,
            &VarSize,
            NULL);
    TRACE((-1,"[OemDataRegion] GetVariable %S %r \n",VariableName,Status));
    if(Status == EFI_NOT_FOUND){
        TRACE((-1,"[OemDataRegion] ReInitVar \n"));
        Attributes = EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE;
        goto ReInitVar;
    }
    
    if(Status != EFI_BUFFER_TOO_SMALL) return FALSE;
    
    Status = pBS->AllocatePool(EfiBootServicesData, VarSize, &VarBuff);
    if(EFI_ERROR(Status)) return FALSE;
    
    Status = pRS->GetVariable ( VariableName,
            VarGuid,
            &Attributes,
            &VarSize,
            VarBuff);
    if(EFI_ERROR(Status)) return FALSE;
    
    if(VarSize > OemDataSize[DataIndex]) VarSize = OemDataSize[DataIndex];
    if(DataSize == VarSize){
        if(!MemCmp(VarBuff, OemDataBuff, VarSize)) return FALSE;
    }
    TRACE((-1,"[OemDataRegion] not the same, restore back. \n"));
    
ReInitVar:
    
    if(!guidcmp(VarGuid, &gAmiSmbiosNvramGuid)){
        
        Count = DmiArray[0].Type;
        if(Count){
            for (Index = 0; Index < Count; Index++){
                //the same present
                if(Type == DmiArray[Index + 1].Type &&
                   Handle == DmiArray[Index + 1].Handle &&
                   Offset == DmiArray[Index + 1].Offset &&
                   Flags == DmiArray[Index + 1].Flags){
                    break;
                }
            }
            if(Index == Count){
                DmiArray[0].Type += 1;
                DmiArray[Index + 1].Type = Type;
                DmiArray[Index + 1].Handle = Handle;
                DmiArray[Index + 1].Offset = Offset;
                DmiArray[Index + 1].Flags = Flags;
            }
        }else{
            DmiArray[0].Type = 1;   //Count
            DmiArray[1].Type = Type;
            DmiArray[1].Handle = Handle;
            DmiArray[1].Offset = Offset;
            DmiArray[1].Flags = Flags;
        }
    }
    
    Status = pRS->SetVariable ( VariableName,
            VarGuid,
            Attributes,
            DataSize,
            OemDataBuff);
    TRACE((-1,"[OemDataRegion] restore %S %r \n",VariableName,Status));
    
    if(VarBuff) pBS->FreePool(VarBuff);
    
    return TRUE;
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
// Procedure:   OemDataRegionRestoreAction
//
// Description: 
//
// Input:       IN OEM_DXE_FLASH_PROTOCOL *OemDxeFlashProtocol
//              IN OUT BOOLEAN *RestoreFound
//
// Output:      void
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
void
OemDataRegionRestoreAction(
    IN OEM_DXE_FLASH_PROTOCOL *OemDxeFlashProtocol,
    IN OUT BOOLEAN *RestoreActionFound
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT8                       *OemDataRegionRestoreBuff = NULL;
    UINTN                       OemDataRegionRestoreBuffSize = 0;
    UINTN                       i = 0,j = 0,k = 0;
    UINTN                       OemDataOffsetIndex = 0;
    UINTN                       OemDataOffsetTotalSize = 0;
    CHAR16                      *VariableName = NULL;
    UINTN                       DataSize = 0;
    UINT8                       *VarData = NULL;
    UINT32                      Attributes = 0;
    UINTN                       VarSize = 0;
    CHAR16                      *DmiVarName = L"DmiVar";
    
    
    OemDataOffsetTotalSize = sizeof(OemDataOffset)/sizeof(UINTN);
    
    for(i=0; i<sizeof(OemDataOffset)/sizeof(UINTN); i++){
        OemDataRegionRestoreBuffSize = OemDataOffset[i];
        
        if(OemDataRegionRestoreBuff != NULL){
            pBS->FreePool(OemDataRegionRestoreBuff);
            OemDataRegionRestoreBuff = NULL;
        }
        Status = pBS->AllocatePool(EfiBootServicesData, OemDataRegionRestoreBuffSize, (VOID**)&OemDataRegionRestoreBuff);
        if(EFI_ERROR(Status)) continue;
        
        //memory init
        MemSet(OemDataRegionRestoreBuff, OemDataRegionRestoreBuffSize, 0xFF);
        
        TRACE((-1,"[OemDataRegion] offset = %x, Length = %x \n",OemDataOffset[i], OemDataSize[i]));
        Status = OemDxeFlashProtocol->OemDxeFlashRead(OemDataRegionRestoreBuff, OemDataOffset[i], OemDataSize[i]);
        if(EFI_ERROR(Status)) continue;
        
        //DmiVar
        if(!MemCmp(DmiVarName, OemDataSetupVarName[i], Wcslen(DmiVarName) * sizeof(CHAR16))){
            
            for(k=0; k<OemDataSize[i]; k++){
                if(OemDataRegionRestoreBuff[k] != OemDataRegionByteDefaultVal) break;
            }
            //All 0xFF
            if(k == OemDataSize[i]) continue;
            
            //get the Smbios Nvram size
            if (!Wcscmp(L"DmiVar0100010800", OemDataSetupVarName[i])) //Skip UUID since it may contain 0xFF
                k = OemDataSize[i];
            else{
                for(k=0; k<OemDataSize[i]; k++){
                    if(OemDataRegionRestoreBuff[k] == OemDataRegionByteDefaultVal) break;
                }
            }
            
            if(RestoreDmiVarByOemDataRegion(OemDataRegionRestoreBuff, k, i, &gAmiSmbiosNvramGuid)){
                *RestoreActionFound = TRUE;
            }
            
            continue;
        }
        
        if(!Wcscmp(RomHoleReplaceOA3VarName, OemDataSetupVarName[i]) || !Wcscmp(RomHoleReplaceOA2VarName, OemDataSetupVarName[i])){
            
            for(k=0; k<OemDataSize[i]; k++){
                if(OemDataRegionRestoreBuff[k] != OemDataRegionByteDefaultVal) break;
            }
            //All 0xFF
            if(k == OemDataSize[i]) continue;
            
            if(RestoreDmiVarByOemDataRegion(OemDataRegionRestoreBuff, OemDataSize[i], i, &gLenovoGlobalVariableGuid)){
                *RestoreActionFound = TRUE;
            }
            continue;
        }
        
        if(!Wcscmp(L"Setup", OemDataSetupVarName[i])){
            for(k=0; k<OemDataSize[i]; k++){
                if(OemDataRegionRestoreBuff[k] != OemDataRegionByteDefaultVal) break;
            }
            //All 0xFF
            if(k == OemDataSize[i]) continue;
            
            if(RestoreSetupVarByOemDataRegion(OemDataRegionRestoreBuff)){
                *RestoreActionFound = TRUE;
            }
            continue;
        }
    }
    
    if(OemDataRegionRestoreBuff != NULL){
        pBS->FreePool(OemDataRegionRestoreBuff);
        OemDataRegionRestoreBuff = NULL;
    }
    
    return;
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
// Procedure:   OemDataRegionRestoreEntryPoint
//
// Description: 
//
// Input:       IN EFI_HANDLE       ImageHandle,
//              IN EFI_SYSTEM_TABLE *SystemTable
//
// Output:      EFI_STATUS
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
OemDataRegionRestoreEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    OEM_DXE_FLASH_PROTOCOL          *OemDxeFlashProtocol = NULL;
    BOOLEAN                         RestoreActionFound = FALSE;
    EFI_BOOT_MODE                   BootMode = 0;
    UINTN                           DmiArraySize = DMI_ARRAY_COUNT * sizeof(DMI_VAR);
    UINT8                           OrgDmiArrayCount = 0;
    AMI_SMBIOS_PROTOCOL             *AmiSmbiosProtocol = NULL;
    UINT8                           *StructureFoundPtr = NULL;
    UINT16                          StructureSize = 0;
    UINT16                          Type11Handle = 0;
    UINTN                           i = 0;
    
    
    InitAmiLib(ImageHandle, SystemTable);

    
    BootMode = GetBootMode();
    if(BootMode == BOOT_IN_RECOVERY_MODE || BootMode == BOOT_ON_FLASH_UPDATE) return EFI_UNSUPPORTED;
    
#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT
    if(AmiCapsuleUpdateOnEsp(NULL))  return EFI_UNSUPPORTED;
#endif
    
    Status = pBS->LocateProtocol(&gOemDxeFlashProtocolGuid, NULL, &OemDxeFlashProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    pBS->AllocatePool(EfiBootServicesData, DmiArraySize, (void**)&DmiArray);
    MemSet(DmiArray, DmiArraySize, 0);
    Status = pRS->GetVariable ( L"DmiArray",
            &gAmiSmbiosNvramGuid,
            NULL,
            &DmiArraySize,
            DmiArray);
    OrgDmiArrayCount = DmiArray[0].Type;
    TRACE((-1,"[OemDataRegion] GetVariable DmiArray %r,OrgDmiArrayCount = %x \n",Status,OrgDmiArrayCount));
    
    //get Dmi type 11 Handle
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if(!EFI_ERROR(Status)){
        Status = AmiSmbiosProtocol->SmbiosUpdateHeader();
        if(!EFI_ERROR(Status)){
            Status = AmiSmbiosProtocol->SmbiosReadStrucByType(11, 1, &StructureFoundPtr, &StructureSize);
            if(!EFI_ERROR(Status)){
                Type11Handle = ((SMBIOS_STRUCTURE_HEADER *)StructureFoundPtr)->Handle;
            }
        }
    }
    if(StructureFoundPtr) pBS->FreePool(StructureFoundPtr);
    
    //update OemDataDmiVar
    if(Type11Handle){
        for(i=0;i<sizeof(OemDataDmiVar)/sizeof(DMI_VAR);i++){
            if(OemDataDmiVar[i].Type != 11) continue;
            OemDataDmiVar[i].Handle = Type11Handle;
        }
    }
    
    //Verify region by checksum
    OemDataRegionVerifyRegion();
    
    //Any difference for every data area between NVRAM and OEM Region
    //Restore the data from OEM Region to NVRAM
    OemDataRegionRestoreAction(OemDxeFlashProtocol, &RestoreActionFound);
    
    if(OrgDmiArrayCount != DmiArray[0].Type){
        Status = pRS->SetVariable ( L"DmiArray",
            &gAmiSmbiosNvramGuid,
            EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE,
            DmiArraySize,
            DmiArray);
        TRACE((-1,"[OemDataRegion] SetVariable DmiArray %r \n",Status));
        
        RestoreActionFound = TRUE;
    }
    
    //OEM Data Region Layout Spec 1.0.docx
    //How to restore OEM Region Data for BIOS
    //Any difference for every data area between NVRAM and OEM Region
    //Restore the data from OEM Region to NVRAM
    //BIOS trigger a reboot
    if(RestoreActionFound){
        TRACE((-1,"[OemDataRegion] EfiResetCold \n"));
        pRS->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);
        EFI_DEADLOOP();
    }
    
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
