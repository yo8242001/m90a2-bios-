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

//******************************************************************************
// $Header:\LenovoPkg\Universal\PostScreenInfo\BIOSVer.c   2012/8/31 10:00:15  DerekLun $
//
// $Revision: 1 $
//
// $Date:2012/8/31 10:03:37  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\PostScreenInfo\BIOSVer.c $
//
// 1. 2012/8/31 10:04:58    DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: BIOSVer.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "setup.h"
#include <GenericVar.h>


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
    Procedure:  BIOSVerEntry
    Description:  
        
    @param[in] EFI_HANDLE       ImageHandle,
    @param[in] EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS BIOSVerEntry(
	IN EFI_HANDLE		ImageHandle,
	IN EFI_SYSTEM_TABLE	*SystemTable
	)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT16  CoreMajorVersion, CoreMinorVersion, CoreRevision;
    CHAR16  sBIOSVer[32];
//    UINTN   VariableSize;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    CoreMajorVersion =
    #ifdef CORE_MAJOR_VERSION
        CORE_MAJOR_VERSION
    #else
        0
    #endif
        ;
    
    CoreMinorVersion =
    #ifdef CORE_MINOR_VERSION
        CORE_MINOR_VERSION
    #else
        0
    #endif
        ;
    
    CoreRevision =
    #ifdef CORE_REVISION
        CORE_REVISION
    #else
        0
    #endif
        ;
    
    Swprintf(sBIOSVer,L"American Megatrends Aptio %01x.%01x.%01x",CoreMajorVersion,CoreMinorVersion,CoreRevision);
    
//    VariableSize = sizeof(sBIOSVer);
//    Status = pRS->SetVariable( L"BIOSVer",
//                        &gLenovoGlobalVariableGuid,
//                        EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
//                        VariableSize,
//                       sBIOSVer
//                    );
    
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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
