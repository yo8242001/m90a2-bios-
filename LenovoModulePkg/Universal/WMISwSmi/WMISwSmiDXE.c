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
// $Header:\LenovoPkg\Universal\WMISwSmi\WMISwSmiDXE.c   2013/11/6 13:22:15    IvanGu $
//
// $Revision: 1.0 $
//
// $Date:2013/11/6 13:22:15  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\WMISwSmi\WMISwSmiDXE.c $
// 
// 1. 2013/11/6 13:22:15    IvanGu
// 

/** 
  Name: WMISwSmiDXE.c
  
  Description: 
        Modify WMI OpRegion

**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <ACPI.h>
#include <AcpiRes.h>
#include <AssetIDLib.h>
#include "NVRAM\NVRAM.h"
#include "LEMWakeUp.h"
#include "GenericVar.h"
#include <PasswordOperPrivilege.h>
#include <WMISwSmi.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_GUID    gSetupGuid = SETUP_GUID;
EFI_GUID    gWmiDefaultNvDataGuid = WMI_DEFAULT_NV_DATA_GUID;

UINTN       *mWMIAddr = NULL;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
  Procedure:   ModifyWMIOpRegion
  Description: modify WMIO OpRegion

  @param
  
  @retval EFI_STATUS
  
**/
EFI_STATUS ModifyWMIOpRegion()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    ACPI_HDR                    *PDsdt;
    EFI_PHYSICAL_ADDRESS        DsdtAddr;
    
    
    Status = pBS->AllocatePool(EfiACPIMemoryNVS, WMI_APCI_MEMORY_SIZE, &mWMIAddr);
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] AllocatePool WMIAcpiMemAddr %r \n",Status));
    if(EFI_ERROR(Status)) return Status;
    
    MemSet(mWMIAddr, WMI_APCI_MEMORY_SIZE, 0);
    
    Status = LibGetDsdt(&DsdtAddr, EFI_ACPI_TABLE_VERSION_NONE);
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] LibGetDsdt %r \n",Status));
    if(!EFI_ERROR(Status))
    {
        PDsdt = (ACPI_HDR*)DsdtAddr;
        //Then Change Name Value to  
        Status = UpdateAslNameObject(PDsdt, "WMIO", (UINT64)mWMIAddr); //zdf
        //Don't forget to Checksum the DSDT table
        PDsdt->Checksum=0;
        PDsdt->Checksum=ChsumTbl((UINT8*)PDsdt,PDsdt->Length);
        pRS->SetVariable(L"WMIAcpiMemAddr",
                         &gLenovoGlobalVariableGuid,
                         EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                         sizeof(UINTN),
                         &mWMIAddr);
        LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] SetVariable WMIAcpiMemAddr %r \n",Status));
    }
    
    return Status;
}
 
/**
  Procedure:   GetSetupDefault
  Description: Get default SetupData and copy it as "WmiDefaultSetupData".
                This routine should be called in entry point of this
                module, so that wmi can capture default setupdata under os.

  @param
  
  @retval EFI_STATUS
  
**/
EFI_STATUS GetSetupDefault()
{
    EFI_STATUS          Status = EFI_SUCCESS;
    EFI_GUID            AmiDefaultsVariableGuid = AMI_DEFAULTS_VAR_GUID;
    UINTN               StdDefaultSize;
    UINT8               *pStdDefaultsData = NULL;
    UINT8               *SavedStdDefaultsData = NULL;
    NVRAM_STORE_INFO    StdDefaultsStoreInfo;
    UINTN               TempVariableDataSize;
    
    
    //Get Std Default variable data and size
    StdDefaultSize = 0;
    Status = pRS->GetVariable(L"StdDefaults",
                &AmiDefaultsVariableGuid,
                NULL,
                &StdDefaultSize,
                NULL
            );
    if(Status != EFI_BUFFER_TOO_SMALL)
        return Status;
    
    Status = pBS->AllocatePool(0, StdDefaultSize, (VOID**)&pStdDefaultsData);
    if(EFI_ERROR(Status)) {
        return Status;
    }
    
    Status = pRS->GetVariable(L"StdDefaults",
                &AmiDefaultsVariableGuid,
                NULL,
                &StdDefaultSize,
                pStdDefaultsData
            );
    if(EFI_ERROR(Status)) {
        pBS->FreePool(pStdDefaultsData);
        pStdDefaultsData = NULL;
        return Status;
    }
    Status = pBS->AllocatePool(EfiRuntimeServicesData, StdDefaultSize, (VOID**)&SavedStdDefaultsData);
    if(EFI_ERROR(Status)) return Status;
    MemCpy(SavedStdDefaultsData, pStdDefaultsData, StdDefaultSize);  
    
    //init StdDefaultsStoreInfo
    StdDefaultsStoreInfo.NvramAddress = SavedStdDefaultsData;
    StdDefaultsStoreInfo.NvramSize = StdDefaultSize;
    StdDefaultsStoreInfo.pEndOfVars = StdDefaultsStoreInfo.NvramAddress + StdDefaultsStoreInfo.NvramSize;
    StdDefaultsStoreInfo.pFirstVar = StdDefaultsStoreInfo.NvramAddress;
    StdDefaultsStoreInfo.NvramGuidsAddress = (EFI_GUID*)(StdDefaultsStoreInfo.pEndOfVars - sizeof(EFI_GUID));
    
    TempVariableDataSize = sizeof(NVRAM_STORE_INFO);
    Status = pRS->SetVariable(L"StdDefaultsStoreInfo",
                             &gWmiDefaultNvDataGuid,
                             EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                             TempVariableDataSize,
                             &StdDefaultsStoreInfo
                             );
       
    if(pStdDefaultsData != NULL) {
        pBS->FreePool(pStdDefaultsData);
        pStdDefaultsData = NULL;
    }
    
    return Status;
}
 
/**
  Procedure:   WMISwSmiDXEEntryPoint
  Description: 

  @param EFI_HANDLE       ImageHandle,
  @param EFI_SYSTEM_TABLE *SystemTable
  
  @retval EFI_STATUS
  
**/
EFI_STATUS WMISwSmiDXEEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{
    EFI_STATUS          Status = EFI_SUCCESS;
    RTC_WAKE_DATA       gRtcWakeData;
    UINTN               VariableSize = sizeof(RTC_WAKE_DATA);
    UINT32              RtcWakeDataAttr = 0;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = GetSetupDefault();
        
    Status = pRS->GetVariable(L"RtcWakeData",
                        &gSetupGuid,
                        &RtcWakeDataAttr, 
                        &VariableSize,
                        &gRtcWakeData
                    );
    if(!EFI_ERROR(Status)){
        if ( gRtcWakeData.RTCWAKEDATE.Year < DEFAULT_YEAR ) gRtcWakeData.RTCWAKEDATE.Year = DEFAULT_YEAR;
        if ( gRtcWakeData.RTCWAKEDATE.Month < 1 ) gRtcWakeData.RTCWAKEDATE.Month  = 1;
        if ( gRtcWakeData.RTCWAKEDATE.Day < 1 ) gRtcWakeData.RTCWAKEDATE.Day  = 1;
        
        Status = pRS->SetVariable( L"RtcWakeData",
                            &gSetupGuid,
                            RtcWakeDataAttr,
                            VariableSize,
                            &gRtcWakeData
                        );
    }
    
    Status = ModifyWMIOpRegion();
    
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
