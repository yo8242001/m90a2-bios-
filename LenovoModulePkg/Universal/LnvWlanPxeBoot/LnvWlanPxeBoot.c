//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Token.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <NetworkSetup.h>
#include <LnvWlanPxeBoot.h>

static EFI_GUID gWifiFmacBinaryProtocolGuid = WIFI_FMAC_BINARY_PROTOCOL_GUID;

EFI_STATUS
EFIAPI
LnvWlanPxeBootEntryPoint (
  IN EFI_HANDLE             ImageHandle,
  IN EFI_SYSTEM_TABLE       *SystemTable
  )
{
//EIP575215 >>>
    EFI_STATUS           Status = EFI_SUCCESS;
    EFI_HANDLE           Handle = NULL; 
    EFI_GUID             SetupGuid = SETUP_GUID;
    SETUP_DATA           SetupData;
    UINTN                SetupDataSize = sizeof(SETUP_DATA);
    UINT32               SetupAttr;
    
    InitAmiLib(ImageHandle, SystemTable);
    
    Status = pRS->GetVariable(L"Setup",
                              &SetupGuid,
                              &SetupAttr,
                              &SetupDataSize,
                              &SetupData); 
    
    LEM_DEBUG((DEBUG_INFO,"\n[LEM] GetVariable Status is %r\n",Status));
//EIP575215 <<<
    LEM_DEBUG((DEBUG_INFO,"\n[LEM] WirelessLanPxeBoot is %x\n",SetupData.WirelessLanPxeBoot));
      
    if(EFI_ERROR(Status))
    {
        return Status;
    }  
    
    if(SetupData.WirelessLanPxeBoot == 1)
    {
        //Enable WirelessLanPxeBoot,Install WiFi FMAC Binary
        Status = pBS->InstallProtocolInterface(
                                     &Handle,
                                     &gWifiFmacBinaryProtocolGuid,
                                     EFI_NATIVE_INTERFACE,
                                     NULL);
        LEM_DEBUG((DEBUG_INFO,"\n[LEM] WirelessLanPxeBoot InstallProtocol is %r\n",Status));
    }
        
    return Status;
}



