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
#include "token.h"
#include <Efi.h>
#include <AmiLib.h>
#include <AmiPeiLib.h>
#include <Ppi\MiscFunctionPortingPpi.h>
#include <Library/MemoryAllocationLib.h>
#include <MiscFunctionPortingPpiBuild.h>
#include <LEMWakeupLibSample.h>
#include <LEMCMOSLibSample.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
typedef EFI_STATUS (OEM_PPI_FUNCTION_2) (BOOLEAN *CheckFlag);

OEM_PPI_FUNCTION_2 ENHANCE_CHECK_CMOS_LIST EndOfEnhanceCheckCmosList;
OEM_PPI_FUNCTION_2 * EnhanceCheckCmosList[] = {ENHANCE_CHECK_CMOS_LIST NULL};

typedef EFI_STATUS (OEM_PPI_FUNCTION_6) (EFI_PEI_SERVICES **PeiServices, WAKEUP_DEVICE_TYPE Type, BOOLEAN *Flag);

OEM_PPI_FUNCTION_6 ENHANCE_CHECK_WAKEUP_LIST EndOfCheckWakeupStateList;
OEM_PPI_FUNCTION_6 * CheckWakeupStateList[] = {ENHANCE_CHECK_WAKEUP_LIST NULL};

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_STATUS DefaultEnhanceCheckCmos(BOOLEAN *CheckFlag);

EFI_STATUS DefaultCheckWakeupState(EFI_PEI_SERVICES **PeiServices, WAKEUP_DEVICE_TYPE Type, BOOLEAN *Flag);

//MISC_FUNCTION_PORTING_PPI MiscFunctionPortingPpi = {
//    DefaultEnhanceCheckCmos
//};

//EFI_PEI_PPI_DESCRIPTOR MiscFunctionPortingPpiDescriptor[] = {
//    { EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST, &gMiscFunctionPortingPpiGuid, &MiscFunctionPortingPpi},
//};

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    DefaultEnhanceCheckCmos
    
    @param BOOLEAN *CheckFlag
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
DefaultEnhanceCheckCmos(
    BOOLEAN *CheckFlag
)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINT8 i = 0;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[IH] DefaultEnhanceCheckCmosBad start \n"));
    
    //Enhance check cmos
#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMIsCMOSBad(CheckFlag);
#else
    for(i = 0; EnhanceCheckCmosList[i] && EFI_ERROR(Status); i++) {
        Status = EnhanceCheckCmosList[i](CheckFlag);
        if(EFI_ERROR(Status)) *CheckFlag = FALSE;
    }
#endif
    
    //Normal check cmos  
    IoWrite8(0x70,0xE);
    if(IoRead8(0x71) & BIT7) {
        *CheckFlag = TRUE;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[IH] DefaultEnhanceCheckCmosBad end \n"));
    return Status;
}

/**
    DefaultCheckWakeupState
    
    @param EFI_PEI_SERVICES **PeiServices,
    @param WAKEUP_DEVICE_TYPE Type, 
    @param  BOOLEAN *Flag
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
DefaultCheckWakeupState(
    EFI_PEI_SERVICES **PeiServices, 
    WAKEUP_DEVICE_TYPE Type, 
    BOOLEAN *Flag
)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINT8 i = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[IH] DefaultEnhanceCheckWakeup start \n"));
    
#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMCheckWakeEventRoutine(PeiServices, Type, Flag);
#else
    for(i = 0; CheckWakeupStateList[i] && EFI_ERROR(Status); i++) {
        Status = CheckWakeupStateList[i](PeiServices, Type, Flag);
    }
#endif
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[IH] DefaultEnhanceCheckWakeup end \n"));
    return Status;
}

/**
    MiscFunctionPortingPpiEntry
    
    @param EFI_FFS_FILE_HEADER *FfsHeader,
    @param  EFI_PEI_SERVICES **PeiServices
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
MiscFunctionPortingPpiEntry(
    EFI_FFS_FILE_HEADER *FfsHeader,
    EFI_PEI_SERVICES **PeiServices
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    EFI_PEI_PPI_DESCRIPTOR *MiscFunctionPortingPpiDescriptor;
    MISC_FUNCTION_PORTING_PPI *MiscFunctionPortingPpi;
    EFI_GUID *PpiGuid;
    BOOLEAN *CheckFlag = FALSE;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[IH] MiscFunctionPortingPpiEntry \n"));
    
    MiscFunctionPortingPpi = AllocateZeroPool(sizeof(MISC_FUNCTION_PORTING_PPI));
    
    MiscFunctionPortingPpi->EnhanceCheckCmos = DefaultEnhanceCheckCmos;
    MiscFunctionPortingPpi->CheckWakeupState = DefaultCheckWakeupState;
    PpiGuid = &gMiscFunctionPortingPpiGuid;
    
    MiscFunctionPortingPpiDescriptor = AllocateZeroPool(sizeof(EFI_PEI_PPI_DESCRIPTOR));
    MiscFunctionPortingPpiDescriptor->Guid = PpiGuid;
    MiscFunctionPortingPpiDescriptor->Flags = EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST;
    MiscFunctionPortingPpiDescriptor->Ppi = (VOID *)MiscFunctionPortingPpi;
    
    Status = (*PeiServices)->InstallPpi(PeiServices, MiscFunctionPortingPpiDescriptor);
    LEM_DEBUG (( DEBUG_VERBOSE , "[IH] InstallPpi MiscFunctionPortingPpi Status = %r \n",Status));
    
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
