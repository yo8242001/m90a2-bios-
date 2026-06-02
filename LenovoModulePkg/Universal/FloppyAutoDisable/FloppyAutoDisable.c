//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//
// $Header:$
//
//******************************************************************************
// Revision History
// ----------------
//******************************************************************************
#include <Efi.h>
#include <Token.h>
#include <ACPI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <Protocol\LegacyBios.h>
#include "Protocol\ConsoleControl.h"
#pragma pack(1)
typedef struct {
    UINT8		FdcEnable;		
    UINT8		FdcPrsId;
    UINT8		FdcMode;
} FDC_NV_DATA;

typedef struct {
    UINT8       FdcCtrl;
}SETUP_FDC_CTRL;
#pragma pack()

#define SIO_VAR_GUID \
        {0x560bf58a, 0x1e0d, 0x4d7e, 0x95, 0x3f, 0x29, 0x80, 0xa2, 0x61, 0xe0, 0x31}

/**
    FloppyAutoDisableMain
        
    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS FloppyAutoDisableMain()
{
    EFI_STATUS          Status = EFI_SUCCESS;
    FDC_NV_DATA         FdcData;
    UINTN               VariableSize;
    EFI_GUID            gFdcGuid = SIO_VAR_GUID;
    UINT16                          HddCount, BbsCount=0;
    HDD_INFO                        *pHddInfo = NULL;
    BBS_TABLE                       *pBbsTable = NULL;
    EFI_LEGACY_BIOS_PROTOCOL        *pLegacyBios=NULL;
    UINT32              Attributes = 0;
    
    
    Status = pBS->LocateProtocol(&gEfiLegacyBiosProtocolGuid, NULL, &pLegacyBios);
    if (!EFI_ERROR(Status)) {
        pLegacyBios->GetBbsInfo(pLegacyBios, &HddCount, &pHddInfo, &BbsCount, &pBbsTable);
        if(pBbsTable->BootPriority == BBS_IGNORE_ENTRY) {
            //Auto-Disable Floppy Driver A.   
            VariableSize = sizeof(FDC_NV_DATA);
            Status = pRS->GetVariable(L"PNP0604_0_NV",
                &gFdcGuid,
                &Attributes,
                &VariableSize,
                &FdcData
                );  
            if(!EFI_ERROR(Status) && (FdcData.FdcEnable == 1)) {    
                FdcData.FdcEnable = 0;
                Status = pRS->SetVariable(L"PNP0604_0_NV",
                            &gFdcGuid,
                            Attributes,
                            VariableSize, //Size is ture value!!!!
                            &FdcData
                            );              
            }
        }
    }
    
    return  Status;
}

/**
    FloppyAutoDisableEntryPoint
        
    @param EFI_HANDLE     ImageHandle,
    @param EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
FloppyAutoDisableEntryPoint(
  IN EFI_HANDLE     ImageHandle,
  IN EFI_SYSTEM_TABLE   *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = FloppyAutoDisableMain();
    
    return Status;
}
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
                                                                     
