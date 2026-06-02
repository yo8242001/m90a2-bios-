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

//******************************************************************************
// $Header:LenovoPkg\Universal\FingerPrint\FPSmbiosType140\FPSmbiosType140.c   2015/1/27 11:19:26 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/5/6 11:19:29  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\FingerPrint\FPSmbiosType140\FPSmbiosType140.c $
//
// 1. 2015/1/27 11:19:26 Cliff $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: FPSmbiosType140.c
//
// Description: 
//       
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\LEMFingerPrintProtocol.h>
#include <Protocol\AmiUsbController.h>
#include <Setup.h>
#include <AmiModulePkg\Usb\Rt\UsbDef.h>

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------
#define UPEK_LANG_US    0x5553
//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------
AMI_SMBIOS_PROTOCOL          *AmiSmbiosProtocol = NULL;
FINGER_PRINT_PBA_PROTOCOL    *gFingerPrintPBAProtocol = NULL;

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------
VOID
FPCreateDmiType140_PBAInfo(IN EFI_EVENT Event, IN VOID *Context)
{
    EFI_STATUS                          Status;
    EFI_FP_OEM_TYPE_0x8C_PBAInfo        *Data8C;
    UINTN                               VariableSize;
    UINT8                               InternalReader=0,ReaderPriority=0,PrebootA=0,SecurityMode=0;
    EFI_GUID                            gSetupGuid = SETUP_GUID;
    SETUP_DATA                          SetupData;
    
    PERF_START (NULL,"FPCreateDmiType140_PBAInfo", NULL, 0);
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof (EFI_FP_OEM_TYPE_0x8C_PBAInfo), &Data8C);
    if(EFI_ERROR(Status)) goto Exit;

    //Clear all data
    pBS->SetMem (Data8C, sizeof(EFI_FP_OEM_TYPE_0x8C_PBAInfo), 0);
    //fill
    Data8C->Header.Type = 0x8C;
    Data8C->Header.Length = sizeof(EFI_FP_OEM_TYPE_0x8C_PBAInfo)-2;
    Data8C->Header.Handle = 0;    
    pBS->CopyMem (Data8C->Signature, MF_Signature, sizeof (MF_Signature)-1);
    Data8C->Offset = 0x0B;
    Data8C->Number = 0x05;
    Data8C->Revision = 0x01;

    VariableSize=sizeof(SETUP_DATA);
    Status = pRS->GetVariable ( L"Setup",
                        &gSetupGuid,
                        NULL, 
                        &VariableSize,
                        &SetupData
                    );
    if(!EFI_ERROR(Status)){
        if(SetupData.FingerPrintEn)
            PrebootA = BIT2;  //PBA is enabled
    }
    
    ReaderPriority = BIT1;
    Data8C->PBASetting = InternalReader + ReaderPriority + PrebootA + SecurityMode;
    Data8C->Language = UPEK_LANG_US;//0x5553
    Data8C->Zero = 0;
    
    Status = AmiSmbiosProtocol->SmbiosAddStructure((UINT8 *)Data8C, sizeof(EFI_FP_OEM_TYPE_0x8C_PBAInfo));
    
Exit:
    PERF_END (NULL,"FPCreateDmiType140_PBAInfo", NULL, 0);
    return; 

}
VOID GetFpVendorID(UINT16  *FpVendorID)
{
    EFI_STATUS          Status;
    EFI_USB_PROTOCOL    *USBCfg;
    USB_GLOBAL_DATA     *fpUSBData;
    DEV_INFO            *USBDevInfo;
    UINT8               i, NumOfFingerPrint = 0;

    Status = pBS->LocateProtocol(&gEfiUsbProtocolGuid, NULL, &USBCfg);
    if (EFI_ERROR(Status)) return ;

    fpUSBData = USBCfg->USBDataPtr;
    for (i=1; i<fpUSBData->MaxDevCount; i++) {
        USBDevInfo   = &fpUSBData->UsbDataList->DevInfoTable[i];
        if(((USBDevInfo->DeviceType==6)&&(USBDevInfo->VendorId==EFI_UPEK_DEV_VENDOR_ID)&&(USBDevInfo->DeviceId==EFI_UPEK_DEV_DEVICE_ID)) || \
            ((USBDevInfo->DeviceType==6)&&(USBDevInfo->VendorId==EFI_UPEK_DEV_VENDOR_ID2)&&(USBDevInfo->DeviceId==EFI_UPEK_DEV_DEVICE_ID2)))
            *FpVendorID = USBDevInfo->VendorId;
    }
    return;
}

VOID FPCreateDmiType140_PBAEInfo(IN EFI_EVENT Event, IN VOID *Context)
{
    EFI_STATUS                          Status;
    EFI_FP_OEM_TYPE_0x8C_PBAEInfo       *Data8C;
    UINT16                              FpVendorID;
    
    PERF_START (NULL,"FPCreateDmiType140_PBAEInfo", NULL, 0);
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof (EFI_FP_OEM_TYPE_0x8C_PBAEInfo), &Data8C);
    if(EFI_ERROR(Status)) goto Exit;
    
    //Clear all data
    pBS->SetMem (Data8C, sizeof(EFI_FP_OEM_TYPE_0x8C_PBAEInfo), 0);
    
    //fill
    Data8C->Header.Type = 0x8C;
    Data8C->Header.Length = sizeof(EFI_FP_OEM_TYPE_0x8C_PBAEInfo)-2;
    Data8C->Header.Handle = 0;    
    pBS->CopyMem (Data8C->Signature, MF_Signature, sizeof (MF_Signature)-1);
    Data8C->Offset = 0x0B;
    Data8C->Number = 0x06;
    Data8C->Revision = 0x01;
    GetFpVendorID(&FpVendorID);
    Data8C->VendorId = FpVendorID;
    if(FpVendorID == 0){
        Data8C->Version = 0;
    }else{
        Data8C->Version = (UINT32)gFingerPrintPBAProtocol->Revision;
    }
    Data8C->Info = 0;
    Data8C->Zero = 0;
    Status = AmiSmbiosProtocol->SmbiosAddStructure((UINT8 *)Data8C, sizeof(EFI_FP_OEM_TYPE_0x8C_PBAEInfo));
    
Exit:
    PERF_END (NULL,"FPCreateDmiType140_PBAEInfo", NULL, 0);
    return; 

}
 
/**
    Procedure:  FPSmbiosType140_EntryPoint
    Description:   
    
    @param 
    
    @retval 
**/
EFI_STATUS FPSmbiosType140_EntryPoint(
    IN EFI_HANDLE         ImageHandle,
    IN EFI_SYSTEM_TABLE   *SystemTable )
{
    EFI_STATUS      Status=EFI_SUCCESS;
    EFI_EVENT       EVENT1,EVENT2;
    UINTN           HandleCount;
    EFI_HANDLE      *HandleBuffer = NULL;
    
    InitAmiLib(ImageHandle, SystemTable);
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if (EFI_ERROR(Status)||AmiSmbiosProtocol==NULL) return Status;
    
    Status = pBS->LocateHandleBuffer (
                           ByProtocol,
                           &gLenovoFingerPrintPBAProtocolGuid,
                           NULL,
                           &HandleCount,
                           &HandleBuffer
                           );
    if(EFI_ERROR(Status)) return Status;

    Status = pBS->HandleProtocol (
                           HandleBuffer[0], 
                           &gLenovoFingerPrintPBAProtocolGuid, 
                           &gFingerPrintPBAProtocol);
    if(EFI_ERROR(Status)) return Status; 
    
    Status = CreateReadyToBootEvent(
                    TPL_CALLBACK,
                    FPCreateDmiType140_PBAEInfo,
                    NULL,
                    &EVENT1
                    );

    Status = CreateReadyToBootEvent(
                    TPL_CALLBACK,
                    FPCreateDmiType140_PBAInfo,
                    NULL,
                    &EVENT2
                    );  
                  
    return Status;
}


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
