//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2019  Lenovo Group                  **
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
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************

/*  
    the request from Lenovo QiWei Wang & Talen Lv
    
    This file contains the SetVariable ELINK hook which bypasses the DMI Edit NVRAM
    variable update if MfgDone flag set.
 */
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

#include <Uefi/UefiBaseType.h>
#include <Library/BaseLib.h>
#include <Protocol/LEMPostFlagProtocol.h>
#include <Protocol/RomHoleReplacementProtocol.h>

//------------------------------------------------------------------------------
// Macro declarations
//------------------------------------------------------------------------------

#define   SMBIOS_VARIABLE_HANDLE_OFFSET            0x8
//("XXXX" represents UINT16 handle number of length 4 bytes in string format.)
#define   SMBIOS_VARIABLE_HANDLE_LENGTH            0x4

//------------------------------------------------------------------------------
// Global variable declarations
//------------------------------------------------------------------------------
// Declared as a global array for future additions.

CHAR16 *gOemDmiEditBypassVarName[] = {
      L"DmiVar0bXXXX0800", //SMBIOS Type 11,OEM String 9("XXXX" represents UINT16 handle NO.)
      NULL
      };

/**
    Procedure:   SmmCheckDmiEditVar
    Description: Check if DmiVarStr has been set 
        
    @param CHAR16 *DmiVarStr                          
    
    @retval BOOLEAN
    
**/
BOOLEAN
SmmCheckDmiEditVar(
IN  CHAR16                 *DmiVarStr 
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    CHAR8                   *Invalid = "INVALID";
    UINT8                   Temp;
    UINT8                   *DmiData = NULL;
    UINTN                   DmiDataSize = 0;
    
    Status = pRS->GetVariable(
            DmiVarStr,
            &gAmiSmbiosNvramGuid,
            NULL,
            &DmiDataSize,
            &Temp);
    
    if (Status == EFI_NOT_FOUND) return FALSE;//nonexistent

    if (Status == EFI_BUFFER_TOO_SMALL) {
        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, DmiDataSize, &DmiData);
        if(EFI_ERROR(Status)) return FALSE;
                
        Status = pRS->GetVariable(
                DmiVarStr,
                &gAmiSmbiosNvramGuid,
                NULL,
                &DmiDataSize,
                DmiData);
        
        if(EFI_ERROR(Status)) return FALSE;
        
        //If value is invalid, we will also think the variable does not exist
        if( Strcmp(DmiData,Invalid) == 0 ) { 
            return FALSE;
        }else {
            LEM_DEBUG (( DEBUG_VERBOSE,"[LEM] SmmCheckDmiEditVar: Get Var is success\n ")); 
            return TRUE;
        }   
    }
    
    return FALSE; 
}
/**
    DmiEditBypassSetVariableHook, routine that doesn't allow SMBIOS DmiEdit variable 
    data to NVRAM if MFGDone set.
    
    DmiEdit tool report "Error: DMI Data write failed." when SetVariable not allowed
    temp tool in EIP516477 DmiEditBypass_Changes#3.rar
    
    @param  *VariableName
    @param  *VendorGuid
    @param  Attributes
    @param  DataSize
    @param  Data
    
    @retval EFI_WRITE_PROTECTED    If DmiVar is tried to set after MfgDone.
    @retval EFI_UNSUPPORTED        If DmiVar setting is allowed.
    
**/
EFI_STATUS
DmiEditBypassSetVariableHook(
    IN CHAR16               *VariableName, 
    IN EFI_GUID             *VendorGuid,
    IN UINT32               Attributes, 
    IN UINTN                DataSize, 
    IN VOID                 *Data
){
    EFI_STATUS                              Status = EFI_UNSUPPORTED;
    UINTN                                   Index;
    CHAR16                                  *ByPassDmiVarStr = NULL;
    static ROMHOLE_REPLACEMENT_PROTOCOL     *RomHoleReplacementProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING             SysManuSetting;
    BOOLEAN                                 MfgDoneSet = FALSE;
    LEM_POST_FLAG_PROTOCOL                  *LEMPostFlagProtocol = NULL;
    static UINT32                           BootMode = 0xFF;
    UINT8                                   StrNumOffset = \
                                            SMBIOS_VARIABLE_HANDLE_OFFSET + \
                                                SMBIOS_VARIABLE_HANDLE_LENGTH;
    CHAR16                                  *OemDmiEditVar = L"DmiVar0bXXXX0900"; //Type 11, OEM String 10 
    CHAR16                                  *OemDmiEditVar2 = L"DmiVar0BXXXX0900"; 
    BOOLEAN                                 DmiVarPresence;
    
    if(!pSmst) {
        return EFI_UNSUPPORTED;
    }
     
    // Check if its DMI Edit variable name.
    if((StrLen(VariableName) <= StrLen(L"DmiVar")) || \
            StrnCmp(VariableName, L"DmiVar", StrLen(L"DmiVar")) ) {
        return EFI_UNSUPPORTED;
    }
    
    // Skip the DmiVar check during recovery/capsule update as SMBIOS driver
    // will save and restore the L"DmiVarXXXXXXXXXX" data.
    if(BootMode == 0xFF) {
        Status = pSmst->SmmLocateProtocol(&gEfiLEMPostFlagSmmProtocolGuid,\
                                            NULL, \
                                           (VOID**)&LEMPostFlagProtocol);
        ASSERT_EFI_ERROR(Status); 
        if (EFI_ERROR(Status)) {
            return EFI_UNSUPPORTED;;
        }
        POST_FLAG_READ_MARCO(LEMPostFlagProtocol, LEMBootMode, sizeof(UINT32), &BootMode);
    }
    if(BootMode == BOOT_ON_FLASH_UPDATE || BootMode == BOOT_IN_RECOVERY_MODE) {
        return EFI_UNSUPPORTED;
    }
    
    if (RomHoleReplacementProtocol == NULL) {
        Status = pSmst->SmmLocateProtocol (&gRomHoleReplacementSmmProtocolGuid, \
                            NULL, \
                            &RomHoleReplacementProtocol);
        if(EFI_ERROR(Status)) {
            return EFI_UNSUPPORTED;
        }
    }
    Status = RomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
    ASSERT_EFI_ERROR(Status);
    if(EFI_ERROR(Status)) {
        return EFI_UNSUPPORTED;
    }
    if(!SysManuSetting.MFGDone) {
        return EFI_UNSUPPORTED;
    }
    
    // If L"DmiVar0bXXXX0900" presence and has valid string(not 'INVALID'),we think it exists
    // then it won't be changed after MFGDone
    // If OEM string 10 is 'INVALID', updates can be made at any time.
    if((!StrnCmp(VariableName, OemDmiEditVar, SMBIOS_VARIABLE_HANDLE_OFFSET) || \
        !StrnCmp(VariableName, OemDmiEditVar2, SMBIOS_VARIABLE_HANDLE_OFFSET) ) && \
       !StrCmp((VariableName + StrNumOffset), (OemDmiEditVar + StrNumOffset)) ) { 
        DmiVarPresence = SmmCheckDmiEditVar(VariableName);
        if((DmiVarPresence == 1) && (SysManuSetting.MFGDone == 1)){ 
            LEM_DEBUG (( DEBUG_VERBOSE,"\n SMBIOS DMI edit bypass variable found,skip NVRAM variable setting. "));
            return EFI_WRITE_PROTECTED;
        }
     }
    
    for (Index = 0; gOemDmiEditBypassVarName[Index] != NULL; Index++) {
        ByPassDmiVarStr = gOemDmiEditBypassVarName[Index];
       
        // Check if DMI type 11 string length matches
        // and if its DmiVar update.
        if ( (StrLen(VariableName) == StrLen(ByPassDmiVarStr)) ) {
            
            // Check if the variable name matches with ByPassed DMI Edit variable array.
            if(!StrCmp(VariableName, ByPassDmiVarStr) ) {
                LEM_DEBUG (( DEBUG_VERBOSE,"\n SMBIOS DMI edit bypass variable found,skip NVRAM variable setting. "));
                return EFI_WRITE_PROTECTED;
            }
            
            // Ignore string offset that stores SMBIOS handle number from 8 to 11(L"XXXX")
            // and compare remaining string data.
            if(!StrnCmp(VariableName, ByPassDmiVarStr, SMBIOS_VARIABLE_HANDLE_OFFSET) && \
                !StrCmp((VariableName + StrNumOffset), (ByPassDmiVarStr + StrNumOffset)) ) {
                LEM_DEBUG (( DEBUG_VERBOSE,"\n SMBIOS DMI edit bypass variable found,skip NVRAM variable setting. "));
                return EFI_WRITE_PROTECTED;
            }
        }
    }
    
    return  EFI_UNSUPPORTED;
}
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2019  Lenovo Group                  **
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
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
