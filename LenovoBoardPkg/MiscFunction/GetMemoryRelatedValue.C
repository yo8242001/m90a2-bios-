//******************************************************************************
//******************************************************************************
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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>

//EIP563093 [USI][Lenovo-AIO][M90a-2]Memory Speed is not meet to SPEC. >>
#include <AMICSPLIB.H>
#include <Protocol\MemInfo.h>
//EIP563093 [USI][Lenovo-AIO][M90a-2]Memory Speed is not meet to SPEC.  <<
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
    This function descripte the template formate.
  
    @param[in] MemorySize       Pointer to the MemorySize.

    @retval    EFI_STATUS
**/
EFI_STATUS
LemGetMemoryTotalSize(
    IN UINTN *  MemorySize
)
{
    EFI_STATUS              Status = EFI_UNSUPPORTED;
//NEED OEM+ODM Porting!!!
//"OEM need to update them according to different platform."

//-------------------------------------------------------------------------------

//EIP563093 [USI][Lenovo-AIO][M90a-2]Memory Speed is not meet to SPEC. >>
    MEM_INFO_PROTOCOL       *MemInfoProtocol;
    MEMORY_INFO_DATA        *MemInfoData;

    Status = pBS->LocateProtocol (&gMemInfoProtocolGuid, NULL, &MemInfoProtocol);
    if (!EFI_ERROR (Status)) {
        MemInfoData = &MemInfoProtocol->MemInfoData;
        *MemorySize    = MemInfoData->memSize;
    }
//EIP563093 [USI][Lenovo-AIO][M90a-2]Memory Speed is not meet to SPEC. <<

    return Status;
}

/**
    This function return the memory bus speed.
  
    @param[in] MemoryBusSpeed     Pointer to the MemoryBusSpeed.

    @retval    EFI_STATUS
**/
EFI_STATUS
LemGetMemoryBusSpeed(
    IN UINT32 *  MemoryBusSpeed
)
{
    EFI_STATUS    Status = EFI_UNSUPPORTED;

//EIP563093 [USI][Lenovo-AIO][M90a-2]Memory Speed is not meet to SPEC. >>
    MEM_INFO_PROTOCOL       *MemInfoProtocol;
    MEMORY_INFO_DATA        *MemInfoData;

    Status = pBS->LocateProtocol (&gMemInfoProtocolGuid, NULL, &MemInfoProtocol);
    if (!EFI_ERROR (Status)) {
        MemInfoData = &MemInfoProtocol->MemInfoData;
        *MemoryBusSpeed = MemInfoData->ddrFreq;
    }
//EIP563093 [USI][Lenovo-AIO][M90a-2]Memory Speed is not meet to SPEC. <<

    return  Status;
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
