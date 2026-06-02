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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <LEMUsbLibSample.h>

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
  This function will check the status of USB connection.
  This Hook will be used by ... module.
  
  @param[in][out] ConnectStatus    Pointer to the ConnectStatus.

  @retval EFI_STATUS         
**/
EFI_STATUS
LEMCheckUSBConnectStatus(
    IN OUT UINT32   *ConnectStatus 
)
{
    EFI_STATUS Status = EFI_SUCCESS;
/*
    //Just for test
    IoWrite8(0x70, 0x7d);
    IoWrite8(0x71, 0x0a);
    
    IoWrite8(0x70, 0x7e);
    IoWrite8(0x71, 0x0b);
    
    IoWrite8(0x70, 0x7f);
    IoWrite8(0x71, 0x0c);
*/ 
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."

    // bit 0 = 1 if USB 2.0 header 1 (F_USB1) is connected with cable
    //       = 0 if cable is not present or USB header is not present
    //Note: For Tiny model, the USB header F_USB is defined as USB header 1 (refer to bit 0) regardless of the header is USB 2.0 or USB 3.0.
    // bit 1 = 1 if USB 2.0 header 2 (F_USB2) is connected with cable
    //       = 0 if cable is not present or USB header is not present
    // bit 2 = 1 if USB 2.0 header 3 (F_USB3) is connected with cable
    //       = 0 if cable is not present or USB header is not present
    // bit 3 = 1 if USB 2.0 header 4 (F_USB4) is connected with cable
    //       = 0 if cable is not present or USB header is not present
    // bit 4 = 1 if USB 3.0 header 1 (F_USB3.0_1) is connected with cable
    //       = 0 if cable is not present or USB header is not present
    // bit 5 = 1 if USB 3.0 header 2 (F_USB3.0_2) is connected with cable
    //       = 0 if cable is not present or USB header is not present
    // bit 6 = 1 if USB 3.0 header 3 (F_USB3.0_3) is connected with cable
    //       = 0 if cable is not present or USB header is not present
    // bit 7 = 1 if USB 3.0 header 4 (F_USB3.0_4) is connected with cable
    //       = 0 if cable is not present or USB header is not present
    // bit 8 = 1 if Chassis Intrusion cable is not connected, or the cable is connected and chassis case is closed
    //       = 0 if Chassis Intrusion cable is connected, but chassis case is opened

    //Other bits in ECX register are reserved for future use and should return 0.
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
