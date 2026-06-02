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
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Library\PcdLib.h>
#include <Setup.h>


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


/**
    FirmwareRollbackProtection Dynamic Update Entry

    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
FirmwareRollbackProtectionDynamicUpdateEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    SETUP_DATA      gSetupData;
    UINTN           VariableSize = 0;
    EFI_GUID        gEfiSetupGuid = SETUP_GUID;
    BOOLEAN         FirmwareRollbackProtection = FALSE;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup",
                      &gEfiSetupGuid,
                      NULL,
                      &VariableSize,
                      &gSetupData);
    if(!EFI_ERROR(Status))
    {
        //"Allow Flashing BIOS to a Previous Version"
        if(gSetupData.SecureRollBackPrevention == 1)
        {
            FirmwareRollbackProtection = TRUE;
        }
        else
        {
            FirmwareRollbackProtection = FALSE;
        }
        
        if(PcdGetBool(AmiPcdFirmwareRollbackProtection) != FirmwareRollbackProtection)
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] override AmiPcdFirmwareRollbackProtection to %x \n" ,FirmwareRollbackProtection)) ;
            PcdSetBoolS(AmiPcdFirmwareRollbackProtection, FirmwareRollbackProtection);
        }
    }
    
    if(PcdGetBool(AmiPcdFirmwareRollbackProtection))
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] current AmiPcdFirmwareRollbackProtection TRUE \n" )) ;
    }
    else
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] current AmiPcdFirmwareRollbackProtection FALSE \n" )) ;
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
