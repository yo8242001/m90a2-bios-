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
//
// $Header: LenovoPKG\Universal\DaylightSav\DaylightSavBoot.c
//
//******************************************************************************
// Revision History
// ----------------
//
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <token.h>
#include <AmiLib.h>
//#include <Guid/Rtc.h>
#include <AmiDxeLib.h>
#include <Library/LEMCSPLib.h>

#ifdef RTC_REG_B_INDEX
#undef RTC_REG_B_INDEX
#endif
#define RTC_REG_B_INDEX         0x0b    // R/W

/**
    DaylightSavReadyToBoot
        
    @param EFI_EVENT    Event,
    @param VOID         *Context
    
    @retval VOID
    
**/
VOID
DaylightSavReadyToBoot (
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    UINT8           NMI = IoRead8(0x70) & 0x80;   //Read bit 7 (NMI setting).
    UINT8           Value = 0;
    
    
    IoWrite8(0x70, RTC_REG_B_INDEX | NMI);
    Value = IoRead8(0x71);
    IoWrite8(0x71, Value & 0xFE);
    
    return;
}

/**
    DaylightSavBoot_EntryPoint
        
    @param EFI_HANDLE        ImageHandle
    @param EFI_SYSTEM_TABLE  *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DaylightSavBoot_EntryPoint(
    IN EFI_HANDLE        ImageHandle,
    IN EFI_SYSTEM_TABLE  *SystemTable
)
{
    //Highlight!! windows(win8) will write back this bit so that our function could be invalid as a result.
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_EVENT                       ReadyToBootEvent;
    
    
    InitAmiLib(ImageHandle, SystemTable);

    Status = CreateReadyToBootEvent(
                    TPL_CALLBACK,
                    DaylightSavReadyToBoot,
                    NULL,
                    &ReadyToBootEvent);
    
    return Status;
}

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
