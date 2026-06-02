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
// $Header:\Universal\LEMProductType\LEMProductType.c   2013/7/1 14:57:03    DerekLun $
//
// $Revision: 1 $
//
// $Date: 2013/7/1 14:57:09  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\LEMProductType\LEMProductType.c $
//
// 1. 2013/7/1 14:57:13	 DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LEMProductType.c
//
// Description: 
//		This file will update the product type for all the lenovo products.....
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include <DXE.h>
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <LemProductType.h>
#include <Library\LEMBSPLib.h>
#include <Protocol\LEMPostFlagProtocol.h>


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
    Procedure:   UpdateLemProductTypeEntry
    Description: This function will update the product type var for setup use.
    
    @param[in] EFI_HANDLE       ImageHandle,
    @param[in] EFI_SYSTEM_TABLE *SystemTable 
    
    @retval   EFI_STATUS

**/
EFI_STATUS
UpdateLemProductTypeEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8   ProductType = LNV_PRODUCT_COMMERCILA; //Default is commercial
    UINT8   BoardId = 0;  ///Maybe for YT use as consumer will share a board with YT.
    EFI_GUID  * ProductTypeGuid =NULL;
    EFI_HANDLE  Handle =NULL;
    LEM_POST_FLAG_PROTOCOL * PostFlagProtocol = NULL;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    //1st , Get the product type.
    LEM_GET_PRODUCT_TYPE(&ProductType);
    
    ProductTypeGuid = &gLemCommercialProductGuid;  //default value;
    
    if(ProductType == LNV_PRODUCT_CONSUMER)
        ProductTypeGuid = &gLemConsumerProductGuid; 
    
    if(ProductType == LNV_PRODUCT_YT)
        ProductTypeGuid = &gLemYangQiTianProductGuid; 
    
    if(ProductType == LNV_PRODUCT_WS)
        ProductTypeGuid = &gLemWorkStationProductGuid; 
    
    if(ProductType == LNV_PRODUCT_CONSUMER_RUI)
        ProductTypeGuid = &gLemConsumerRuiProductGuid;
    
    //check product type and install driver dxs ...(temp solution as no detailed design.)
    Status = pBS->InstallProtocolInterface (
                    &Handle,
                    ProductTypeGuid,
                    EFI_NATIVE_INTERFACE,
                    NULL
                    );      
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) PostFlagProtocol = NULL ;
    
    if(PostFlagProtocol)
        POST_FLAG_WRITE_MARCO(PostFlagProtocol, LemProductType, sizeof(UINT8),&ProductType);
    
    Status = pRS->SetVariable( LenovoProductTypeVarName,
                        &gLenovoGlobalVariableGuid,
                        EFI_VARIABLE_BOOTSERVICE_ACCESS,
                        sizeof(UINT8),
                        &ProductType
                    );
    
    return  Status;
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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
