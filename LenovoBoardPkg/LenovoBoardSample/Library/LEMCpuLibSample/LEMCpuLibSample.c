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
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <LEMCpuLibSample.h>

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
    This function will return value of CPU speed.
  
    @param[in] CpuSpeedValue   Pointer to the CpuSpeedValue.

    @retval  CpuSpeedValue, EFI_STATUS
**/
EFI_STATUS
LEMGetCpuSpeedValue(
    IN  UINT32 * CpuSpeedValue 
)
{
    EFI_STATUS              Status = EFI_UNSUPPORTED;
//NEED OEM+ODM Porting!!!
//"OEM need to update them according to different platform."

//-----------------------------------------------------------------------------------------
//-    Status = EFI_SUCCESS;
//-    *CpuSpeedValue = 50;
//-----------------------------------------------------------------------------------------

    return Status;
}

/**
    This function return the value of CPU FSB.
  
    @param[in] CpuFSBValue   Pointer to the CpuFSBValue.

    @retval  CpuFSBValue, EFI_STATUS
**/
EFI_STATUS
LEMGetCpuFSBValue(
    IN  UINT32 * CpuFSBValue 
)
{
    EFI_STATUS              Status = EFI_UNSUPPORTED;
//NEED OEM+ODM Porting!!!
//"OEM need to update them according to different platform."

//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------

    return Status;
}

/**
    This function return the value of cpu core count.
  
    @param[in] CpuCoreCount   Pointer to the CpuCoreCount.

    @retval  CpuCoreCount, EFI_STATUS
**/
EFI_STATUS
LEMGetCpuCoreCountValue(
    IN  UINT32 * CpuCoreCount
)
{
    EFI_STATUS              Status = EFI_UNSUPPORTED;
//NEED OEM+ODM Porting!!!
//"OEM need to update them according to different platform."

//-----------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------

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
