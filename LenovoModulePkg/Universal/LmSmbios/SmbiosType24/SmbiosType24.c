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

//******************************************************************************
// $Header:LenovoPkg\Universal\LmSmbios\SmbiosType24\SmbiosType24.c   2013/11/07 10:22:11 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/11/07 10:22:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\LmSmbios\SmbiosType24\SmbiosType24.c $
//
// 1. 2013/11/07 10:22:11 Cliff $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SmbiosType24.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

#include <AmiDxeLib.h>
#include <Token.h>
#include <Efi.h>
#include <Setup.h>
#include "Protocol\SmbiosGetFlashDataProtocol.h"
#include "SmbiosType24.h"
#include <Protocol\AmiSmbios.h>
#include <Library\OEMEMLib.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static UINT8 PowerOnPasswordStatus = 0x00;  //  BIT7.6 default Disabled
                                            // Disabled 
                                            // Enabled
                                            // Not Implemented
                                            // Unkown
static UINT8 KeyboardPasswordStatus = 0x10;//  BIT5.4 default Enabled
static UINT8 AdministratorPasswordStatus = 0x00;//  BIT3.2 default Disabled
static UINT8 FrontPanelReset = 0x02;//  BIT1.0 default Not Implemented
EFI_GUID gAMITSESetupGuid = AMITSESETUP_GUID;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:   UpdatePasswordStatus
    Description: Update password status
        
    @param void                          
    
    @retval void
    
**/
VOID
UpdatePasswordStatus()
{
    EFI_STATUS          Status;
    UINTN               VariableSize;
    AMITSESETUP         AMITSESetupVar;
    UINT16              TestPassword[SETUP_PASSWORD_LENGTH] = {0};

    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable(L"AMITSESetup",
        &gAMITSESetupGuid,
        NULL,
        &VariableSize,
        &AMITSESetupVar
    );
    if(EFI_ERROR(Status)) return;
    else {
        //check PAP
        if(MemCmp((VOID*)&TestPassword[0], (VOID*)&AMITSESetupVar.AdminPassword[0], sizeof(UINT16) * SETUP_PASSWORD_LENGTH)) {
            AdministratorPasswordStatus = 0x04; //update administrator password status to enable
        }

        //check POP
        if(MemCmp((VOID*)&TestPassword[0], (VOID*)&AMITSESetupVar.UserPassword[0], sizeof(UINT16) * SETUP_PASSWORD_LENGTH)){
            PowerOnPasswordStatus = 0x40; //update power-on password status to enable
        }
    }
    return;
}

/**
    Procedure:   UpdateKeyboardPasswordStatus
    Description: Update keyboard password status
        
    @param void                          
    
    @retval void
    
**/
VOID
UpdateKeyboardPasswordStatus()
{

    KeyboardPasswordStatus = 0x10;
    return;
}

/**
    Procedure:   UpdateFrontPanelReset
    Description: Update FrontPanel reset 
        
    @param void                          
    
    @retval void
    
**/
VOID
UpdateFrontPanelReset()
{

    FrontPanelReset = 0x02;
    return;
}

/**
    Procedure:   UpdateHardwareSecuritySettingsParameter
    Description: Update hardware security setting parameter  
        
    @param void                          
    
    @retval void
    
**/
VOID
UpdateHardwareSecuritySettingsParameter()
{

    //Update PasswordStatus;
    UpdatePasswordStatus();

    //Update KeyboardPasswordStatus;
    UpdateKeyboardPasswordStatus();

    //Update FrontPanelReset;
    UpdateFrontPanelReset();

    return;
}

/**
    Procedure:   SmbiosType24Main
    Description:   
        
    @param void                          
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmbiosType24Main()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    AMI_SMBIOS_PROTOCOL         *AmiSmbiosProtocol = NULL;
    UINT8                       *StructureFoundPtr = NULL, *DataPtr = NULL;
    UINT16                      StructureSize = 0;
    UINT16                      Handle;
    
    
    //Update HardwareSecuritySettings;
    UpdateHardwareSecuritySettingsParameter();
    
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if (EFI_ERROR(Status)) return Status;
    
    Status = AmiSmbiosProtocol->SmbiosUpdateHeader();
    if(EFI_ERROR(Status)) return Status;
    
    // Update SMBIOS BIOS version value (type 24)
    if (!EFI_ERROR(AmiSmbiosProtocol->SmbiosReadStrucByType(24, 1, &StructureFoundPtr, &StructureSize))) {
        Handle = ((SMBIOS_STRUCTURE_HEADER *)StructureFoundPtr)->Handle;
        
        DataPtr = StructureFoundPtr + sizeof(SMBIOS_STRUCTURE_HEADER);
        *DataPtr |= (PowerOnPasswordStatus | KeyboardPasswordStatus | \
                        AdministratorPasswordStatus | FrontPanelReset);
        
        AmiSmbiosProtocol->SmbiosWriteStructure(Handle, (void *)StructureFoundPtr, StructureSize);
    }
    
    if(StructureFoundPtr) pBS->FreePool(StructureFoundPtr);
    
    return Status;
}

/**
    Procedure:   SmbiosType24_EntryPoint
    Description:  Entry Point
    
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmbiosType24_EntryPoint(
    IN EFI_HANDLE         ImageHandle,
    IN EFI_SYSTEM_TABLE   *SystemTable 
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    Status = SmbiosType24Main();
    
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