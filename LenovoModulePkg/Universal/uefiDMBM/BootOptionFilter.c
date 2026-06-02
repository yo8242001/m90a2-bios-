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
// $Header:\LenovoPkg\Universal\uefiDMBM\BootOptionFilter.c  2012/11/1 10:16:56 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/11/1 10:17:01  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\uefiDMBM\BootOptionFilter.c $
// 
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: BootOptionFilter.c
//
// Description: 
//		
//
//<AMI_FHDR_END>
//**********************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <token.h>
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Dxe.h>
#include <BootOptions.h>
#include "UefiDMBM.h"

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------

/**
    Procedure:  UEFIDMBMBootOptionFilter
    Description: This function filters available boot options  
        
    @param[in]BOOT_DEVICE *Device - pointer to boot device
    
    @retval  TRUE - boot option will be removed from boot list
             FALSE - boot option won't be removed from boot list
    
**/
BOOLEAN UEFIDMBMBootOptionFilter( 
    IN BOOT_DEVICE *Device 
)
{
    EFI_STATUS Status;
    EFI_BLOCK_IO_PROTOCOL  *BlkIo;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL  *SimpleFileSystem = NULL;
    VOID        *LRSPartitionTypeHandle = NULL;   
    EFI_GUID    gLrsEspPartitionTypeGUID = LRS_ESP_GUID;     

    Status = pBS->HandleProtocol (
                Device->DeviceHandle,
                &gEfiSimpleFileSystemProtocolGuid,
                &SimpleFileSystem );
    if (EFI_ERROR(Status)) return FALSE;      

    Status = pBS->HandleProtocol( 
                Device->DeviceHandle, 
                &gEfiBlockIoProtocolGuid, 
                &BlkIo );
    if (EFI_ERROR(Status)) return FALSE;  

    // If LRS ESP GUID handle success
    Status = pBS->HandleProtocol( 
                Device->DeviceHandle, 
                &gLrsEspPartitionTypeGUID, 
                &LRSPartitionTypeHandle );
    if (!EFI_ERROR(Status)) return TRUE;

    return FALSE;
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
