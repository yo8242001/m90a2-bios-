//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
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
#include <token.h>
#include <Efi.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\AmiSmbios.h>
#include <GenericVar.h>
#include <OA2RomHoleData.h>
//#if defined RomHole_Replacement_SUPPORT && RomHole_Replacement_SUPPORT
#include "LenovoModulePkg\Protocol\RomHoleReplacementProtocol\RomHoleReplacement.h"
//#endif


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_STATUS DxeGetVariable(
    IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid,
    OUT UINT32 *Attributes OPTIONAL,
    IN OUT UINTN *DataSize, OUT VOID *Data
);
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Force L"SecureBoot" to Disable
    
    @param
    
    @retval BOOLEAN
    
**/
BOOLEAN
LnvSecureBootNvramForceSecureBootDisable(
){
#define DmiVarType1SerialNumberName L"DmiVar0100010700"
#define DmiVarType1ProductName      L"DmiVar0100010500"
    
    EFI_STATUS      Status = EFI_SUCCESS;
    UINTN           VarSize = 0;
//#if defined RomHole_Replacement_SUPPORT && RomHole_Replacement_SUPPORT
    LE_SLP20_ROMHOLE_DATA   OA2Data;
//#endif
    UINT8           MtpCheckssBit5 = 0;
    //if Mtm and Sn both set then non MFG 
    //else MFG
    UINT8           DmiMtmSet = 0;
    UINT8           DmiSnSet = 0;
    UINT8           MfgFlag = 0;
    CHAR8           Str1[] = "INVALID";
    UINT8           DmiData[] = "INVALID "; //NULL terminated
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] LnvSecureBootNvramForceSecureBootDisable start \n"));
    
    //MFGDone
//#if defined RomHole_Replacement_SUPPORT && RomHole_Replacement_SUPPORT
    VarSize = sizeof(LE_SLP20_ROMHOLE_DATA);
    Status = DxeGetVariable(RomHoleReplaceOA2VarName, &gLenovoGlobalVariableGuid, NULL, &VarSize, &OA2Data);
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable RomHoleReplaceOA2Var %r \n",Status));
    //if not found, the first power on, Mtp Bit5 not set
    if(Status == EFI_NOT_FOUND) MtpCheckssBit5 = 0;
    if(!EFI_ERROR(Status))
    {
        if( OA2Data.SysManuSettingWord.MFGDone ) MtpCheckssBit5 = 1;
    }
//#endif
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  Str1 len %x \n" ,Strlen(Str1) ));
    
    //Serial Number //SS
    VarSize = 0;
    Status = DxeGetVariable(DmiVarType1SerialNumberName, &gAmiSmbiosNvramGuid, NULL, &VarSize, &DmiData);
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable DmiVar0100010700 %r VarSize %x \n",Status, VarSize));
    //if not found, the first power on, Serial Number not set
    if(Status == EFI_NOT_FOUND) DmiMtmSet = 0;
    if(Status == EFI_BUFFER_TOO_SMALL)
    {
        if( VarSize > (Strlen(Str1) + 1) ) DmiMtmSet = 1;
        else
        {
            Status = DxeGetVariable(DmiVarType1SerialNumberName, &gAmiSmbiosNvramGuid, NULL, &VarSize, &DmiData);
            if(!EFI_ERROR(Status))
            {
                //not same
                if( MemCmp((UINT8 *)Str1, (UINT8 *)DmiData, Strlen(Str1)) ) DmiMtmSet = 1;
            }
        }
    }
    
    //Product //SP
    VarSize = 0;
    Status = DxeGetVariable(DmiVarType1ProductName, &gAmiSmbiosNvramGuid, NULL, &VarSize, &DmiData);
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable DmiVar0100010500 %r VarSize %x \n",Status, VarSize));
    //if not found, the first power on, Product not set
    if(Status == EFI_NOT_FOUND) DmiSnSet = 0;
    if(Status == EFI_BUFFER_TOO_SMALL)
    {
        if( VarSize > (Strlen(Str1) + 1) ) DmiSnSet = 1;
        else
        {
            Status = DxeGetVariable(DmiVarType1ProductName, &gAmiSmbiosNvramGuid, NULL, &VarSize, &DmiData);
            if(!EFI_ERROR(Status))
            {
                //not same
                if( MemCmp((UINT8 *)Str1, (UINT8 *)DmiData, Strlen(Str1)) ) DmiSnSet = 1;
            }
        }
    }
    
    if(DmiMtmSet && DmiSnSet) MfgFlag = 0;
    else MfgFlag = 1;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  MtpCheckssBit5 %x DmiMtmSet %x DmiSnSet %x MfgFlag %x \n",MtpCheckssBit5, DmiMtmSet, DmiSnSet, MfgFlag));
    
    if( (!MtpCheckssBit5) && MfgFlag ) return TRUE;
    
    return FALSE;   //default
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
