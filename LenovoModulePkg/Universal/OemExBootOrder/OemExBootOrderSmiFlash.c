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
//**********************************************************************************
// $Header:\LenovoPkg\Universal\OemExBootOrder\PrepareBootLaunch.c   2012/10/24 14:37   Cathyzhou $
//
// $Revision: 1 $
//
// $Date:2012/10/24 14:37  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\OemExBootOrder\PrepareBootLaunch.c $
// 
// 1. 2012/10/24 14:37	CathyZhou
//
//**********************************************************************
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: PrepareBootLaunch.c
//
// Description: C file for code to boot sequence display and boot
//		
//<AMI_FHDR_END>
//**********************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Flash.h>
#include "OemExBootOrderCommon.h"
#include <LemProductType.h>

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------
UINT8       OemExBootOrderDefault[OEM_EX_BOOT_ORDER_NUMBER][0x100];
UINT8       OemExBootOrder[OEM_EX_BOOT_ORDER_NUMBER][0x100];
//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------
 
/**
     Procedure:   PreserveDefaultOemExBootOrders
     Description:  
     
     @param  
     
     @retval  
**/
VOID PreserveOemExBootOrders(VOID)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINTN       VarSize = 0x100;
    UINT8       Index = 0,ProductType;
    UINT16      Idx16 = 0;
    CHAR16      *OemExBootOrderDefaultItemVar[] = {\
    				ExDefaultPrimayBootSeqVarName, \
    				ExDefaultErrorBootSeqVarName, \
    				ExDefaultAutoMaticBootSeqVarName, \
    				ExDefaultManufactureBootSeqVarName};
    CHAR16      *OemExBootOrderItemVar[] = {\
    				ExPrimaryBootOrderVarName, \
    				ExErrorBootOrderVarName, \
    				ExAutoMaticBootOrderVarName, \
    				ExManufactureBootOrderVarName};

    LEM_GET_PRODUCT_TYPE(&ProductType);

    for(Index=0; Index<OEM_EX_BOOT_ORDER_NUMBER; Index++)
    {
        if((ProductType == LNV_PRODUCT_CONSUMER) &&(Index==1 || Index==2)) continue;

//#if defined(LNV_IPG_SUPPORT) && (LNV_IPG_SUPPORT ==1)
//        if(Index==1 || Index==2) continue; //IPG only have 2 OemExBootOrderVar
//#endif

        for(Idx16=0; Idx16<0x100; Idx16++)
            OemExBootOrderDefault[Index][Idx16] = 0xA5;

        for(Idx16=0; Idx16< 0x100; Idx16++)
            OemExBootOrder[Index][Idx16] = 0xA5;

        Status = pRS->GetVariable(
                    OemExBootOrderDefaultItemVar[Index],
                    &gExBootManagerGuid,
                    NULL,
                    &VarSize,
                    OemExBootOrderDefault[Index]
                );
        Status = pRS->GetVariable(
                    OemExBootOrderItemVar[Index],
                    &gExBootManagerGuid,
                    NULL,
                    &VarSize,
                    OemExBootOrder[Index]
                );
    }

    return;

}

/**
     Procedure:   RestoreDefaultOemExBootOrders
     Description:  
     
     @param  
     
     @retval  
**/
VOID RestoreOemExBootOrders(VOID)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINTN       VarSize = 0, Size = 0, TempCnt = 0;
    UINT8       Index = 0, ProductType;
    UINT16      Idx16 = 0;
    UINT8       Temp8[0x100] = {0};     
    CHAR16      *OemExBootOrderDefaultItemVar[] = {\
    		        ExDefaultPrimayBootSeqVarName, \
    		        ExDefaultErrorBootSeqVarName, \
    		        ExDefaultAutoMaticBootSeqVarName, \
    		        ExDefaultManufactureBootSeqVarName};
    CHAR16      *OemExBootOrderItemVar[] = {\
    		        ExPrimaryBootOrderVarName, \
    		        ExErrorBootOrderVarName, \
    		        ExAutoMaticBootOrderVarName, \
    		        ExManufactureBootOrderVarName};

    
    LEM_GET_PRODUCT_TYPE(&ProductType);

    for(Index=0; Index<OEM_EX_BOOT_ORDER_NUMBER; Index++)
    {
        if((ProductType == LNV_PRODUCT_CONSUMER) &&(Index==1 || Index==2)) continue;
//#if defined(LNV_IPG_SUPPORT) && (LNV_IPG_SUPPORT ==1)
//        if(Index==1 || Index==2) continue; //IPG only have 2 OemExBootOrderVar
//#endif

        VarSize = 0;
        for(Idx16=0; Idx16<0x100; Idx16++)
        {
            if(OemExBootOrderDefault[Index][Idx16] == 0xA5)
                break;
            VarSize ++;
        }
        Size = 0;
        for(Idx16=0; Idx16<0x100; Idx16++)
        {
            if(OemExBootOrder[Index][Idx16] == 0xA5)
                break;
            Size ++;
        }

        Status = pRS->SetVariable(
                    OemExBootOrderDefaultItemVar[Index], \
                    &gExBootManagerGuid, \
                    EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE, \
                    VarSize, \
                    OemExBootOrderDefault[Index]
                );
        Status = pRS->SetVariable(
                    OemExBootOrderItemVar[Index], \
                    &gExBootManagerGuid, \
                    EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE, \
                    Size, \
                    OemExBootOrder[Index]
                );
    }

    return;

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
