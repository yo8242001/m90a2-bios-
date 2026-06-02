//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
// Revision History
// ----------------
// 
// Create Flash Utility Intreface module.
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: FlashInterface.c
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************

#include <Efi.h>
#include <Setup.h>
#include "Build/token.h"
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\SmmSwDispatch2.h>
#include <Protocol\SmiFlash.h>
#include <IoLib.h>
#include <OemProtocol.h>
#include "GenericVar.h"
#include <AmiModulePkg\Ofbd\Ofbd.h>
#include "LenovoModulePkg\Protocol\RomHoleReplacementProtocol\RomHoleReplacement.h"

#define DmiVarNumCount 26   //Recorded DmiVar Count
#define DmiVarNumLength 30  //Recorded DmiVar Length

EFI_GUID gOemDxeFlashProtocolGuid   = OEM_DXE_FLASH_PROTOCOL_GUID;
EFI_GUID gOemSmmFlashProtocolGuid   = OEM_SMM_FLASH_PROTOCOL_GUID;
UINTN OemDataOffset[] = {
                              0x30,     //Type 1, product name
                              0x50,     //Type 1, version
                              0x70,     //Type 1, serial number
                              0x90,     //Type 1, UUID
                              0xA0,     //Type 1, family
                              0xC0,     //Type 2, version
                              0xE0,     //Type 2, serial number
                              0x100,    //Type 2, asset tag
                              0x120,    //Type 3, version
                              0x140,    //Type 3, serial number
                              0x160,    //Type 3, asset tag
                              0x180,    //Type 11, OEM String3
                              0x1C0,    //Type 11, OEM String4
                              0x200,    //Type 11, OEM String5
                              0x240,    //Type 11, OEM String6
                              0x280,    //Type 11, OEM String7
                              0x2C0,    //Type 11, OEM String8
                              0x300,    //Type 11, OEM String9
                              0x340,    //Type 11, OEM String10
                              0x380,    //Type 11, OEM String11
                              0x3C0,    //Type 11, OEM String12
                              0x400,    //Type 11, OEM String13
                              0x440,    //Type 11, OEM String14
                              0x480,    //Type 11, OEM String15
                              0x1000,   //OA3
                              0x1800,   //OA2
                              };  

UINTN OemDataSize[] = {
                              0x20,     //Type 1, product name
                              0x20,     //Type 1, version
                              0x20,     //Type 1, serial number
                              0x10,     //Type 1, UUID
                              0x20,     //Type 1, family
                              0x20,     //Type 2, version
                              0x20,     //Type 2, serial number
                              0x20,     //Type 2, asset tag
                              0x20,     //Type 3, version
                              0x20,     //Type 3, serial number
                              0x20,     //Type 3, asset tag
                              0x40,     //Type 11, OEM String3
                              0x40,     //Type 11, OEM String4
                              0x40,     //Type 11, OEM String5
                              0x40,     //Type 11, OEM String6
                              0x40,     //Type 11, OEM String7
                              0x40,     //Type 11, OEM String8
                              0x40,     //Type 11, OEM String9
                              0x40,     //Type 11, OEM String10
                              0x40,     //Type 11, OEM String11
                              0x40,     //Type 11, OEM String12
                              0x40,     //Type 11, OEM String13
                              0x40,     //Type 11, OEM String14
                              0x40,     //Type 11, OEM String15                                
                              0x800,    //OA3
                              0x800,    //OA2                            
                              };   

CHAR16 OemDataSetupVarName[DmiVarNumCount][DmiVarNumLength] = {
                              L"DmiVar0100010500",      //Type 1, product name
                              L"DmiVar0100010600",      //Type 1, version
                              L"DmiVar0100010700",      //Type 1, serial number
                              L"DmiVar0100010800",      //Type 1, UUID
                              L"DmiVar0100011a00",      //Type 1, family
                              L"DmiVar0200020600",      //Type 2, version
                              L"DmiVar0200020700",      //Type 2, serial number
                              L"DmiVar0200020800",      //Type 2, asset tag
                              L"DmiVar0300030600",      //Type 3, version  
                              L"DmiVar0300030700",      //Type 3, serial number  
                              L"DmiVar0300030800",      //Type 3, asset tag
                              L"DmiVar0bXXXXX200",      //Type 11, OEM String3
                              L"DmiVar0bXXXXX300",      //Type 11, OEM String4
                              L"DmiVar0bXXXXX400",      //Type 11, OEM String5
                              L"DmiVar0bXXXXX500",      //Type 11, OEM String6
                              L"DmiVar0bXXXXX600",      //Type 11, OEM String7
                              L"DmiVar0bXXXXX700",      //Type 11, OEM String8
                              L"DmiVar0bXXXXX800",      //Type 11, OEM String9
                              L"DmiVar0bXXXXX900",      //Type 11, OEM String10
                              L"DmiVar0bXXXXXa00",      //Type 11, OEM String11
                              L"DmiVar0bXXXXXb00",      //Type 11, OEM String12
                              L"DmiVar0bXXXXXc00",      //Type 11, OEM String13
                              L"DmiVar0bXXXXXd00",      //Type 11, OEM String14
                              L"DmiVar0bXXXXXe00",      //Type 11, OEM String15 
                              RomHoleReplaceOA3VarName, //OA3
                              RomHoleReplaceOA2VarName, //OA2
                              };


EFI_SMI_FLASH_PROTOCOL		*pSmiFlash=NULL;

EFI_GUID	gEfiSmiFlashProtocolGuid ;
EFI_GUID    gSetupGuid       = SETUP_GUID;

FUNC_BLOCK	MainBlock;//BbBlock, MainBlock, NvramBlock;
//01.	OemFlashErase
//02.	OemFlashRead
//03.	OemFlashProgram
//04.	OemFlashGetEraseSize          ;0X1000 BLOCK SIZE
//05.	OemFlashGetSize    ;FLASH_SIZE
//06.	OemFlashGetName


EFI_STATUS
OemDataRegionSetChecksum (
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    OEM_DXE_FLASH_PROTOCOL  *OemDxeFlashProtocol;
    OEM_SMM_FLASH_PROTOCOL  *SmmOemFlashProtocol;
    UINT32          CheckSum = 0;
    UINT8           *TempBuffer;
    UINT8           i;
    

    if(!pSmst){ 
        Status = pBS->LocateProtocol(&gOemDxeFlashProtocolGuid, NULL, &OemDxeFlashProtocol);
        if (EFI_ERROR(Status))
            return Status;

        Status = pBS->AllocatePool( EfiRuntimeServicesData, OEM_DATA_REGION_SIZE, (void**)&TempBuffer);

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
        
        pBS->FreePool(TempBuffer);
    }
    else{
        Status = pSmst->SmmLocateProtocol ( 
                           &gOemSmmFlashProtocolGuid, 
                           NULL,
                           &SmmOemFlashProtocol);
    
        if (EFI_ERROR(Status))
            return Status;
    
    
        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, OEM_DATA_REGION_SIZE, (void**)&TempBuffer);

        if (EFI_ERROR(Status))
            return Status;
    
        //Read whole OEM data region to buffer for calculating checksum 
        for (i=0;i<OEM_DATA_REGION_SIZE/FLASH_BLOCK_SIZE;i++){
            //Read block one by one 
            Status = SmmOemFlashProtocol->OemSmmFlashRead (TempBuffer+FLASH_BLOCK_SIZE*i, OEM_DATA_REGION_OFFSET+FLASH_BLOCK_SIZE*i, FLASH_BLOCK_SIZE);
        }
    
        //Calculate checksum except header
        CheckSum = CalculateCheckSum32((UINT32*)(TempBuffer+OemDataOffset[0]), OEM_DATA_REGION_SIZE-OemDataOffset[0]); 

        //Write checksum to header
        ((OEM_DATA_HEADER*)TempBuffer)->CheckSum = CheckSum;
    
        Status = SmmOemFlashProtocol->OemSmmFlashProgram (OEM_DATA_REGION_OFFSET, (UINT8*)(TempBuffer), OemDataOffset[0]); 
		
        pSmst->SmmFreePool (TempBuffer);        
    }

    return Status;
}

EFI_STATUS
OemDataRegionCreateHeader (
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    OEM_SMM_FLASH_PROTOCOL  *SmmOemFlashProtocol;
    UINTN           OemDataHeaderSize = sizeof(OEM_DATA_HEADER);
    UINT8           TempBuffer[FLASH_BLOCK_SIZE];
    OEM_DATA_HEADER DefaultOemDataHeader = {
        {0x0},
        {0x0},
        OEM_DATA_HEADER_GUID,
        OEM_DATA_HEADER_SIGNATURE,
        OEM_DATA_REGION_SIZE,           
        OEM_DATA_REGION_REVISION,  
        0xff027fef,                     //Default Checksum       
        {0x0}, 
        {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF, 
         0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF} 
    };


    

    Status = pSmst->SmmLocateProtocol ( 
                           &gOemSmmFlashProtocolGuid, 
                           NULL,
                           &SmmOemFlashProtocol);

    if (EFI_ERROR(Status))
        return Status;
    
    Status = SmmOemFlashProtocol->OemSmmFlashRead (TempBuffer, 0, OemDataHeaderSize);
    
    if (((OEM_DATA_HEADER*)TempBuffer)->Signature != OEM_DATA_HEADER_SIGNATURE){  
        Status = SmmOemFlashProtocol->OemSmmFlashProgram (OEM_DATA_REGION_OFFSET, (UINT8*)(&DefaultOemDataHeader), OemDataHeaderSize);    
    }

    return Status;
}

EFI_STATUS
OemDataRegionDmiOaProgram(
    IN CHAR16 *VariableName,
    IN UINTN DataIndex, 
    IN UINTN DataSize, 
    IN VOID *Data
){
    EFI_STATUS              Status = EFI_UNSUPPORTED;
    OEM_SMM_FLASH_PROTOCOL  *SmmOemFlashProtocol;
    SETUP_DATA              SetupData;
//  UINTN                   OemDataHeaderSize = sizeof(OEM_DATA_HEADER);
//  UINT8                   TempBuffer[FLASH_BLOCK_SIZE];
    UINT32                  Command ;
    UINTN                   VariableSize = sizeof(UINT32);  
    BOOLEAN                 IsCommandVe = FALSE;
    
    Status = pSmst->SmmLocateProtocol ( 
                           &gOemSmmFlashProtocolGuid, 
                           NULL,
                           &SmmOemFlashProtocol);
    
    if (EFI_ERROR(Status))
        return Status;

    Status = pRS->GetVariable ( LemAfudosCommandVarName,
                                &gLenovoGlobalVariableGuid,
                                NULL,
                                &VariableSize,
                                &Command);
  
    if (!EFI_ERROR(Status)){
        if(Command & BIT12){ //If AFU /VE Command, create header
            OemDataRegionCreateHeader();
            IsCommandVe = TRUE;
        }   
    
        if (!Wcscmp(VariableName, RomHoleReplaceOA2VarName) || !Wcscmp(VariableName, RomHoleReplaceOA3VarName)){
            if(IsCommandVe || !(Command & OFBD_TC_CFG_A)) //If command contains VE or not A, code return directly
                return Status;
        }
    }
    
    //If writing DMI to region, check if it is from DMI tool or recovery from NVRAM
    if (!MemCmp(VariableName, L"DmiVar", Wcslen(L"DmiVar"))){
        VariableSize = sizeof(SETUP_DATA); 
        
        Status = pRS->GetVariable( L"Setup",
                            &gSetupGuid,
                            NULL,
                            &VariableSize,
                            &SetupData
        );
        
        if (SetupData.OemDataRegionSmiData != 0x52 && //DMI tool Write command V2(SmbiosDmiEdit.c)
            SetupData.OemDataRegionSmiData != 0x5A)   //DMI tool Write command V3(SmbiosDmiEdit.c)
                return Status;
    }
    //Erase original data
    Status = SmmOemFlashProtocol->OemSmmFlashErase(OemDataOffset[DataIndex], OemDataSize[DataIndex]);
    //Write data to flash block
    Status = SmmOemFlashProtocol->OemSmmFlashProgram(OemDataOffset[DataIndex], Data, DataSize);
    //}

    //Recalculate Checksum
    OemDataRegionSetChecksum();

    return Status;
}

EFI_STATUS
OemDataRegionSetupDataProgram(
    IN CHAR16 *VariableName,
    IN UINTN DataIndex, 
    IN UINTN DataSize, 
    IN SETUP_DATA *SetupData
){
    EFI_STATUS              Status = EFI_UNSUPPORTED;
    OEM_DXE_FLASH_PROTOCOL  *OemDxeFlashProtocol = NULL;
    OEM_SMM_FLASH_PROTOCOL  *SmmOemFlashProtocol;
    UINT32                  Command ;    
    UINTN                   VariableSize = sizeof(UINT32); 
    UINT8                   BackupSetupData[OEM_DATA_REGION_BACKUP_SETUP_ITEM_SIZE]={0};
    

    if(!pSmst){ 
        Status = pBS->LocateProtocol(&gOemDxeFlashProtocolGuid, NULL, &OemDxeFlashProtocol);
        
    }
    else{
        Status = pSmst->SmmLocateProtocol ( 
                           &gOemSmmFlashProtocolGuid, 
                           NULL,
                           &SmmOemFlashProtocol);
        
    }
    
    if (EFI_ERROR(Status))
        return Status;

    if (!pSmst){
        Status = OemDxeFlashProtocol->OemDxeFlashRead (BackupSetupData, OEM_DATA_REGION_BACKUP_SETUP_ITEM_OFFSET, OEM_DATA_REGION_BACKUP_SETUP_ITEM_SIZE);
    }
    else {
        //Get setup variable LemAfudosCommandVarName, check if the AFU /VE command
        Status = pRS->GetVariable ( LemAfudosCommandVarName,
                                    &gLenovoGlobalVariableGuid,
                                    NULL,
                                    &VariableSize,
                                    &Command);

        if (!EFI_ERROR(Status)){
            if(Command & BIT12){ //If AFU /VE Command, create header
                OemDataRegionCreateHeader();
            }   
        }
        
        Status = SmmOemFlashProtocol->OemSmmFlashRead (BackupSetupData, OEM_DATA_REGION_BACKUP_SETUP_ITEM_OFFSET, OEM_DATA_REGION_BACKUP_SETUP_ITEM_SIZE);
    }
    
    if (
#if OEM_DATA_REGION_For_INTEL
            BackupSetupData[0] != SetupData->LowPowerS0Idle ||
#endif
            BackupSetupData[1] != SetupData->LEMDeviceGuard ||
//          BackupSetupData[2] != SetupData->OemSataInterfaceMode ||        //OEM porting
//          BackupSetupData[3] != SetupData->TpmDeviceSelection ||
#if EzFmpFwUpdOpt_SUPPORT
            BackupSetupData[4] != SetupData->TpmFwSwitch ||
#endif
            BackupSetupData[5] != SetupData->OsOptimize){
                
#if OEM_DATA_REGION_For_INTEL
            BackupSetupData[0] = SetupData->LowPowerS0Idle;
#endif
            BackupSetupData[1] = SetupData->LEMDeviceGuard;
//          BackupSetupData[2] = SetupData->OemSataInterfaceMode;           //OEM porting 
//          BackupSetupData[3] = SetupData->TpmDeviceSelection;
#if EzFmpFwUpdOpt_SUPPORT
            BackupSetupData[4] = SetupData->TpmFwSwitch;
#endif
            BackupSetupData[5] = SetupData->OsOptimize;
                        
            if (!pSmst){  
                Status = OemDxeFlashProtocol->OemDxeFlashProgram(OEM_DATA_REGION_BACKUP_SETUP_ITEM_OFFSET, BackupSetupData, OEM_DATA_REGION_BACKUP_SETUP_ITEM_SIZE);
                OemDataRegionSetChecksum();
            }
            else{
                Status = SmmOemFlashProtocol->OemSmmFlashProgram(OEM_DATA_REGION_BACKUP_SETUP_ITEM_OFFSET, BackupSetupData, OEM_DATA_REGION_BACKUP_SETUP_ITEM_SIZE);
                OemDataRegionSetChecksum();
            }         
    }


    return Status;
}



EFI_STATUS
OemDataRegionSetVariable(
    IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid,
    IN UINT32 Attributes, IN UINTN DataSize, IN VOID *Data
){
    EFI_STATUS              Status = EFI_UNSUPPORTED;
    CHAR16                  *TempStr = NULL;
    UINTN                   i, j;

    //Only verify setup items both in DXE and SMM
    if (!Wcscmp(VariableName, L"Setup")){
        Status = OemDataRegionSetupDataProgram(VariableName, 0, DataSize, Data);
        
        return EFI_UNSUPPORTED;
    }
	
    //DXE phase
    if(!pSmst){ 
        
        return EFI_UNSUPPORTED;
    }
    
    //SMM phase
    for (i=0;i<sizeof(OemDataOffset)/sizeof(UINTN);i++){
        if (!Wcscmp(VariableName, OemDataSetupVarName[i])){
			if(DataSize > OemDataSize[i]){ //Up to OemDataSize[i] bytes follow Lenovo spec definition
				DataSize = OemDataSize[i];
			}
            Status = OemDataRegionDmiOaProgram(VariableName, i, DataSize, Data);
            break;
        }
        else if (Wcslen(VariableName) == Wcslen(OemDataSetupVarName[i])){ //Check if DMI type 11
            Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, Wcslen(VariableName)*2, &TempStr);
            Wcscpy(TempStr, VariableName);
            
            for (j=8;j<=12;j++) //Ignore string offset 8 to 12(L"XXXXX")
                TempStr[j] = OemDataSetupVarName[i][j]; 
            
            if (!Wcscmp(TempStr, OemDataSetupVarName[i])){
                pSmst->SmmFreePool(TempStr);
				if(DataSize > OemDataSize[i]){ //Up to OemDataSize[i] bytes follow Lenovo spec definition
					DataSize = OemDataSize[i];
				}
                Status = OemDataRegionDmiOaProgram(VariableName, i, DataSize, Data);
                break;
            }
            pSmst->SmmFreePool(TempStr);
        }
    }

    return  EFI_UNSUPPORTED;
}
//Lenovo Innovation <<<

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
