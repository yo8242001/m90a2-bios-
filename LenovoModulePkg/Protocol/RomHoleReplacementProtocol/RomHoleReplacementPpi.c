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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <AmiLib.h>
#include <AmiPeiLib.h>
#include <Setup.h>
#include <Ppi\ReadOnlyVariable2.h>
#include <GenericVar.h>
#include <OA2RomHoleData.h>
#include <Ppi\RomHoleReplacementPpi.h>
#include "RomHoleReplacement.h"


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
    InitRomHoleReplacementPpi
    
    @param EFI_PEI_SERVICES  **PeiServices
    @param ROMHOLE_REPLACEMENT_PPI  *RomHoleReplacementPpi

    @return EFI_STATUS
    @retval EFI_SUCCESS Function executed successfully
*/
EFI_STATUS
InitRomHoleReplacementPpi (
  IN EFI_PEI_SERVICES  **PeiServices,
  IN ROMHOLE_REPLACEMENT_PPI  *RomHoleReplacementPpi
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LE_SLP20_ROMHOLE_DATA       *RomHoleReplaceBuff = NULL;
    UINTN                       RomHoleReplaceSize = 0;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI  *ReadOnlyVar2 = NULL;
    UINTN                       VarSize = 0;
    
    
    Status = (*PeiServices)->AllocatePool(
            PeiServices,
            sizeof (LE_SLP20_ROMHOLE_DATA),
            &RomHoleReplaceBuff
            );
    if(EFI_ERROR(Status)) return Status;
    
    // Locate Read Only Variable PPI.
    Status = (*PeiServices)->LocatePpi(
              PeiServices,
              &gEfiPeiReadOnlyVariable2PpiGuid,
              0,
              NULL,
              &ReadOnlyVar2
             );
    if(EFI_ERROR(Status)) return Status;
    
    VarSize = sizeof(LE_SLP20_ROMHOLE_DATA);
    Status = ReadOnlyVar2->GetVariable(ReadOnlyVar2,RomHoleReplaceOA2VarName,
              &gLenovoGlobalVariableGuid,
              NULL,
              &VarSize,
              RomHoleReplaceBuff
             );
    if(!EFI_ERROR(Status)){
        MemCpy(&RomHoleReplacementPpi->SysManuSettingWord,
                &RomHoleReplaceBuff->SysManuSettingWord,
                sizeof(SYSTEM_MANUFACTURER_SETTING)
            );
    }else{
        //default value
        *(UINT32 *)&RomHoleReplacementPpi->SysManuSettingWord = 
                SysManuSetting_TPM_type << 0 |
                SysManuSetting_Dual_Mode_Selection << 1 |
                SysManuSetting_TPM_Permanently_Disable << 2 |
                SysManuSetting_MFGDone << 5 |
                SysManuSetting_LockMTSN  << 11 |
                SysManuSetting_Brand_Type  << 13 |
                SysManuSetting_Disketteless_support << 14 |
                SysManuSetting_EDUcation_Mode << 15;
    }
    
    
    return EFI_SUCCESS;
}

/**
    RomHoleReplacementPeiEntryPoint

    @param EFI_FFS_FILE_HEADER       *FfsHeader
    @param EFI_PEI_SERVICES          **PeiServices
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
RomHoleReplacementPeiEntryPoint(
  IN EFI_FFS_FILE_HEADER       *FfsHeader,
  IN EFI_PEI_SERVICES          **PeiServices
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    ROMHOLE_REPLACEMENT_PPI         *RomHoleReplacementPpi;
    EFI_PEI_PPI_DESCRIPTOR          *RomHoleReplacementPpiDescriptor;
    
    Status = (*PeiServices)->AllocatePool(
            PeiServices,
            sizeof (ROMHOLE_REPLACEMENT_PPI),
            &RomHoleReplacementPpi
            );
    if(EFI_ERROR(Status)) return Status;
    
    Status = (*PeiServices)->AllocatePool(
            PeiServices,
            sizeof (EFI_PEI_PPI_DESCRIPTOR),
            &RomHoleReplacementPpiDescriptor
            );
    if(EFI_ERROR(Status)) return Status;
    
    Status = InitRomHoleReplacementPpi(PeiServices, RomHoleReplacementPpi);
    if(EFI_ERROR(Status)) return Status;
    //
    // Initialize the PPI
    //
    RomHoleReplacementPpiDescriptor->Flags  = EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST;
    RomHoleReplacementPpiDescriptor->Guid   = &gRomHoleReplacementPpiGuid;
    RomHoleReplacementPpiDescriptor->Ppi    = RomHoleReplacementPpi;
    
    Status = (*PeiServices)->InstallPpi( PeiServices, RomHoleReplacementPpiDescriptor );
    return  Status;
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
