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
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <OA2RomHoleData.h>
#include <Protocol\RomHoleReplacementProtocol.h>
#include "LEMComputraceApi.h"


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
    Check Mtp CmpDisable

    @param LEM_COMPUTRACE_PROTOCOL   *This
    
    @retval UINT8
    
**/
UINT8
CptChkMtpCmpDisable(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    LE_SLP20_ROMHOLE_DATA           *RomHoleData_K0 = NULL;
    SYSTEM_MANUFACTURER_SETTING     *SysManuSettingAddr = NULL;
    UINTN                           DateSize = 0;
    UINT8                           CmpDisable = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] CptChkMtpCmpDisable entry \n"));
    
    Status = pSmst->SmmLocateProtocol (&gRomHoleReplacementSmmProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(EFI_ERROR(Status)) return CmpDisable;
    
    Status = gRomHoleReplacementProtocol->GetRomHoleReplacement(RomHoleReplaceMentOA2, &DateSize, &RomHoleData_K0);
    if(!EFI_ERROR(Status)){
        SysManuSettingAddr = (SYSTEM_MANUFACTURER_SETTING *)(&RomHoleData_K0->SysManuSettingWord);
        CmpDisable = SysManuSettingAddr->CmpDisable ? 1 : 0;
    }
    
    if(RomHoleData_K0) pSmst->SmmFreePool(RomHoleData_K0);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] CmpDisable = %x \n",CmpDisable));
    
    return CmpDisable;
}

/**
    Set Mtp CmpDisable

    @param LEM_COMPUTRACE_PROTOCOL   *This
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CptSetMtpCmpDisable(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
)
{
    EFI_STATUS                       Status = EFI_SUCCESS;
    ROMHOLE_REPLACEMENT_PROTOCOL     *gRomHoleReplacementProtocol = NULL;
    LE_SLP20_ROMHOLE_DATA            *RomHoleData_K0 = NULL;
    UINTN                            DateSize = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] CptSetMtpCmpDisable entry \n"));
    
    Status = pSmst->SmmLocateProtocol (&gRomHoleReplacementSmmProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = gRomHoleReplacementProtocol->GetRomHoleReplacement(RomHoleReplaceMentOA2, &DateSize, &RomHoleData_K0);
    if(!EFI_ERROR(Status)){
        ((SYSTEM_MANUFACTURER_SETTING *)(&RomHoleData_K0->SysManuSettingWord))->CmpDisable = 1;
        Status = gRomHoleReplacementProtocol->SetRomHoleReplacement(RomHoleReplaceMentOA2, DateSize, RomHoleData_K0);
        LEM_DEBUG (( DEBUG_INFO, "[LEM] Set SysManuSettingWord CmpDisable %r \n",Status));
    }
    
    if(RomHoleData_K0) pSmst->SmmFreePool(RomHoleData_K0);
    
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
