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
//EIP567015 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART2. >>
#include <AmiCspLib.h>
#include <Protocol\AmiCpuInfo.h>
//EIP567015 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART2. <<


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_GUID    gAmiCpuInfoProtocolGuid = AMI_CPU_INFO_PROTOCOL_GUID; //EIP567015 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART2. 

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    This function will return value of CPU speed.
  
    @param[in] CpuSpeedValue   Pointer to the CpuSpeedValue.

    @retval  CpuSpeedValue, EFI_STATUS
**/
EFI_STATUS
LemGetCpuSpeedValue(
    IN  UINT32 * CpuSpeedValue 
)
{
//EIP567015 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART2. >>
//    EFI_STATUS              Status = EFI_UNSUPPORTED;
//NEED OEM+ODM Porting!!!
//"OEM need to update them according to different platform."
    EFI_STATUS Status = EFI_SUCCESS;
    UINT32 Bclk = 100;
    
    *CpuSpeedValue = (UINT32)(Shr64(ReadMsr(0xce), 8) & 0xff) * Bclk;
//EIP567015 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART2. <<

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
LemGetCpuFSBValue(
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
LemGetCpuCoreCountValue(
    IN  UINT32 * CpuCoreCount
)
{
//EIP567015 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART2. >>
//    EFI_STATUS              Status = EFI_UNSUPPORTED;
//NEED OEM+ODM Porting!!!
//"OEM need to update them according to different platform."
    EFI_STATUS Status = EFI_SUCCESS;
    EFI_GUID gAmiCpuInfoProtocolGuid = AMI_CPU_INFO_PROTOCOL_GUID;
    AMI_CPU_INFO_PROTOCOL *Cpu;
    AMI_CPU_INFO *GetCpuInfo = NULL;
    
    Status = pBS->LocateProtocol(&gAmiCpuInfoProtocolGuid, NULL, &Cpu);
    if (EFI_ERROR(Status)) return Status;

    Cpu->GetCpuInfo(Cpu, 0, &GetCpuInfo);
    *CpuCoreCount = GetCpuInfo->NumCores;
//EIP567015 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART2. <<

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
