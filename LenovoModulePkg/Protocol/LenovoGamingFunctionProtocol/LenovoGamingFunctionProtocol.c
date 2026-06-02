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
#include <Library/LEMBoardIdsLib.h>
#include <Protocol/LenovoGamingFunctionProtocol.h>
#include "LenovoGamingBootSequence.h"
#include "LenovoGamingCpu.h"
#include "LenovoGamingGpu.h"
#include "LenovoGamingLed.h"
#include "LenovoGamingMisc.h"
#include "LenovoGamingPerformanceMode.h"
#include "LenovoGamingRam.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

// Function Definitions
//------------------------------------------------------------------------------

/**
    LenovoGamingFunctionProtocolEntry

    @param 
    
    @retval VOID
    
**/
VOID
LenovoGamingFunctionProtocolEntry(
    VOID
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    EFI_HANDLE                          Handle = NULL;
    LENOVO_GAMING_FUNCTION_PROTOCOL     *pLenovoGamingFunctionProtocol = NULL;
    
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LENOVO_GAMING_FUNCTION_PROTOCOL), (VOID**)&pLenovoGamingFunctionProtocol);
    if(EFI_ERROR(Status)) return;
    
    pLenovoGamingFunctionProtocol->Signature                    = LENOVO_GAMING_PROTOCOL_SIGNATURE;
    pLenovoGamingFunctionProtocol->GamingProduct                = (UINT8)IsLenovoGamingProduct();
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] Install GamingProduct = %x \n",pLenovoGamingFunctionProtocol->GamingProduct));
    
    pLenovoGamingFunctionProtocol->GetBiosInfoCPUInfo           = GetBiosInfoCPUInfo;
    
//Need Project Porting Start
    pLenovoGamingFunctionProtocol->GetCPUDataSrcStruct          = GetCPUDataSrcStruct;
    pLenovoGamingFunctionProtocol->GetCPUValue                  = GetCPUValue;
    pLenovoGamingFunctionProtocol->SetCPUValue                  = SetCPUValue;
//Need Project Porting End
    
    pLenovoGamingFunctionProtocol->GetBiosInfoGPUInfo           = GetBiosInfoGPUInfo;
    
    pLenovoGamingFunctionProtocol->GetBiosInfoBiosVersionInfo   = GetBiosInfoBiosVersionInfo;
    pLenovoGamingFunctionProtocol->GetBiosInfoSNInfo            = GetBiosInfoSNInfo;
    
//Need Project Porting Start
    pLenovoGamingFunctionProtocol->GetRAMDataSrcStruct          = GetRAMDataSrcStruct;
    pLenovoGamingFunctionProtocol->GetRAMValue                  = GetRAMValue;
    pLenovoGamingFunctionProtocol->SetRAMValue                  = SetRAMValue;
//Need Project Porting End
    
//Need Project Porting Start
    pLenovoGamingFunctionProtocol->GetLEDDataSrcStruct          = GetLEDDataSrcStruct;
    pLenovoGamingFunctionProtocol->GetLEDValue                  = GetLEDValue;
    pLenovoGamingFunctionProtocol->SetLEDValue                  = SetLEDValue;
//Need Project Porting End
    
//Need Project Porting Start
    pLenovoGamingFunctionProtocol->GetPerformanceMode           = GetPerformanceMode;
    pLenovoGamingFunctionProtocol->SetPerformanceMode           = SetPerformanceMode;
//Need Project Porting End
    
    pLenovoGamingFunctionProtocol->GetBootDeviceType            = GamingGetBootDeviceType;
    
    // install protocol
    Status = pBS->InstallProtocolInterface (
                      &Handle,
                      &gLenovoGamingFunctionProtocolGuid, 
                      EFI_NATIVE_INTERFACE,
                      pLenovoGamingFunctionProtocol );
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] Install gLenovoGamingFunctionProtocolGuid %r \n",Status));
    
    return;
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
