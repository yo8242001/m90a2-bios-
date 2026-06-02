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
// $Header:\LenovoPkg\Universal\OemExBootOrder\OemExBootOrderSetup.c   2012/10/24 14:37   Cathyzhou $
//
// $Revision: 1 $
//
// $Date:2012/10/24 14:37  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\OemExBootOrder\OemExBootOrderSetup.c $
// 2. 2016/03/28 16£º44£º00 IvanHu
//    Add hidden unnecessary item function after load default.
// 
// 1. 2012/10/24 14:37	CathyZhou
//
//**********************************************************************
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: OemExBootOrderSetup.c
//
// Description: C file for code to save and loaded default on setup
//		
//<AMI_FHDR_END>
//**********************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include "EFI.h"
#include "token.h"
#include "Library\OEMEMLib.h"
#include "minisetup.h"
#include "OemExBootOrder.h"
#include "Bootordlistbox.h"
#include <LemProductType.h>
#include <Setup.h>


//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------
extern BOOTORDER_LISTBOX_DATA *gPrimaryBrdListbox;
extern BOOTORDER_LISTBOX_DATA *gErrorBrdListbox;
extern BOOTORDER_LISTBOX_DATA *gAutoBrdListbox;
extern BOOTORDER_LISTBOX_DATA *gManufactureBrdListbox;
extern BOOTORDER_LISTBOX_DATA *gPrimaryBrdExcludeListbox;
extern BOOTORDER_LISTBOX_DATA *gErrorBrdExcludeListbox;
extern BOOTORDER_LISTBOX_DATA *gAutoBrdExcludeListbox;
extern BOOTORDER_LISTBOX_DATA *gManufactureBrdExcludeListbox;

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------

#if defined TseEsaSwitch_SUPPORT && (TseEsaSwitch_SUPPORT == 1)
UINT8 CheckTseEsaSwitchValue();
#endif //#if defined TseEsaSwitchSetup_SUPPORT && (TseEsaSwitchSetup_SUPPORT == 1)
 
/**
     Procedure:   OemExBootOrderLoadedConfigDefaults
     Description: This function load the boot sequence to default
     
     @param  
     
     @retval  
**/
VOID OemExBootOrderLoadedConfigDefaults(VOID)
{
    BOOT_ORDER_ITEM         *DefaultBrdItem =NULL, *Value=NULL;
    BOOTORDER_LISTBOX_DATA  *BrdListbox=NULL, *BrdExcludeListbox=NULL;
    PTRTOKENS		        TempPtrTokens;
    UINTN                   DefaultBrdSize=0;
    UINTN                   i, j, Number;
    CHAR16                  VarName[50];
	UINT16	                h = 0;
    UINT8   ProductType;
    
#if defined TseEsaSwitch_SUPPORT && (TseEsaSwitch_SUPPORT == 1)
     if (CheckTseEsaSwitchValue() != 0) return; // return function when current not TSE mode
 #endif 
    
    LEM_GET_PRODUCT_TYPE(&ProductType);

    for ( Number=0 ; Number < OEM_EX_BOOT_ORDER_NUMBER ; Number++)
    {
        if((ProductType == LNV_PRODUCT_CONSUMER) &&(Number==1 || Number==2)) continue;

//#if defined(LNV_IPG_SUPPORT) && (LNV_IPG_SUPPORT ==1)
//		if(Number==1 || Number==2) continue; 
//#endif
        switch (Number)
        {
            case 0:
                EfiStrCpy (VarName, ExDefaultPrimayBootSeqVarName);
                BrdListbox = gPrimaryBrdListbox;
                BrdExcludeListbox = gPrimaryBrdExcludeListbox;
                break;
            case 1:
                EfiStrCpy (VarName, ExDefaultErrorBootSeqVarName);
                BrdListbox = gErrorBrdListbox;
                BrdExcludeListbox = gErrorBrdExcludeListbox;
                break;
            case 2:
                EfiStrCpy (VarName, ExDefaultAutoMaticBootSeqVarName);
                BrdListbox = gAutoBrdListbox;
                BrdExcludeListbox = gAutoBrdExcludeListbox;
                break;
            case 3:
                EfiStrCpy (VarName, ExDefaultManufactureBootSeqVarName);
                BrdListbox = gManufactureBrdListbox;
                BrdExcludeListbox = gManufactureBrdExcludeListbox;
                break;
        }
        DefaultBrdSize = 0;
        DefaultBrdItem = VarGetNvramName( VarName, &gExBootManagerGuid, NULL, &DefaultBrdSize );

        if (DefaultBrdSize == 0) return;
        
        //in case CPU Exception
        if(BrdExcludeListbox == NULL) continue;

        for (i=0 ; i<DefaultBrdSize/sizeof(BOOT_ORDER_ITEM) ; i++ )
        {
            for (j=0 ; j<BrdListbox->ItemCount ; j++ )
            {
                Value = (BOOT_ORDER_ITEM*)&BrdListbox->PtrTokens[j].Value;
                
	            if ((Value->Type == DefaultBrdItem[i].Type) &&
                     (Value->BbsNumber == DefaultBrdItem[i].BbsNumber)&&
                     (Value->Option == DefaultBrdItem[i].Option))
                {
                    *Value = DefaultBrdItem[i];
                    if (i==j) break;
                    TempPtrTokens = BrdListbox->PtrTokens[i];
                    BrdListbox->PtrTokens[i] = BrdListbox->PtrTokens[j];
                    BrdListbox->PtrTokens[j] = TempPtrTokens;
                    break;
                }
            }
        }

        for (i=0 ; i<BrdExcludeListbox->ItemCount ; i++ )
        {
            Value = (BOOT_ORDER_ITEM*)&BrdExcludeListbox->PtrTokens[i].Value;
            for (j=0 ; j<DefaultBrdSize/sizeof(BOOT_ORDER_ITEM) ; j++ )
            {
                if (Value->Type == DefaultBrdItem[j].Type)
                {
                    if(Value->Catalog != DefaultBrdItem[j].Catalog) continue;
                    if(Value->Option != DefaultBrdItem[j].Option) continue;
                    if(Value->BbsNumber != DefaultBrdItem[j].BbsNumber) continue;
                    if(Value->Group != DefaultBrdItem[j].Group) continue;

                    /*if (((DefaultBrdItem[j].Type >= NETWORK_01) && (DefaultBrdItem[j].Type <= NETWORK_16))||
                    		(DefaultBrdItem[j].Type == NETWORK)) 
                    {
                        if(DefaultBrdItem[j].Option != 0xffff)
                        {
                            Value->Hidden = DefaultBrdItem[j].Hidden ^ TRUE;
                            Value->Enable = DefaultBrdItem[j].Enable ^ TRUE;
                        }
                        else
                        {
                            Value->Hidden = TRUE;
                            Value->Enable = DefaultBrdItem[j].Enable ^ TRUE;
                        }
                    }
                    else*/
                    {
                        Value->Hidden = DefaultBrdItem[j].Hidden ^ TRUE;
                        Value->Enable = DefaultBrdItem[j].Enable ^ TRUE;
                    }
                    break;
                }
            }
        }
        MemFreePointer((VOID**) &DefaultBrdItem);
    }
}
 
/**
     Procedure:   OemExBootOrderSavedConfigChanges
     Description: This function save the boot sequence.
     
     @param  
     
     @retval  
**/
VOID OemExBootOrderSavedConfigChanges(VOID)
{
	EFI_STATUS	Status=EFI_UNSUPPORTED;
    UINTN       BrdItemSize=0;
    BOOT_ORDER_ITEM *BrdItem = NULL;
    BOOTORDER_LISTBOX_DATA *BrdListbox=NULL;
    UINT16 i, Number;
    CHAR16 VarName[50];
    UINT8   ProductType;

    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] OemExBootOrderSavedConfigChanges \n"));
    
    #if defined TseEsaSwitch_SUPPORT && (TseEsaSwitch_SUPPORT == 1)
        if (CheckTseEsaSwitchValue() != 0) return; // return function when current not TSE mode
    #endif 
    LEM_GET_PRODUCT_TYPE(&ProductType);

    for (Number = 0 ; Number<OEM_EX_BOOT_ORDER_NUMBER ; Number++)
    {
        if((ProductType == LNV_PRODUCT_CONSUMER) &&(Number==1 || Number==2)) continue;

//#if defined(LNV_IPG_SUPPORT) && (LNV_IPG_SUPPORT ==1)
//		if(Number==1 || Number==2) continue; //IPG only have 2 OemExBootOrderVar
//#endif

        switch (Number)
        {
            case 0:
                EfiStrCpy (VarName, ExPrimaryBootOrderVarName);
                BrdListbox = gPrimaryBrdListbox;
                break;
            case 1:
                EfiStrCpy (VarName, ExErrorBootOrderVarName);
                BrdListbox = gErrorBrdListbox;
                break;
            case 2:
                EfiStrCpy (VarName, ExAutoMaticBootOrderVarName);
                BrdListbox = gAutoBrdListbox;
                break;
            case 3:
                EfiStrCpy (VarName, ExManufactureBootOrderVarName);
                BrdListbox = gManufactureBrdListbox;
                break;
        }
        
        //in case CPU Exception
        if(BrdListbox == NULL) continue;
        
        BrdItemSize = BrdListbox->ItemCount * sizeof(BOOT_ORDER_ITEM);

        BrdItem = EfiLibAllocatePool(BrdItemSize);
        
       for (i=0 ; i<BrdListbox->ItemCount ; i++ )
       {
            BrdItem[i] = *((BOOT_ORDER_ITEM*)&BrdListbox->PtrTokens[i].Value);
       }
       Status = VarSetNvramName(VarName,
            &gExBootManagerGuid,
            EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
            BrdItem,
            BrdItemSize);
       LEM_DEBUG (( DEBUG_VERBOSE , "  VarSetNvramName Number %x %r \n" , Number, Status));
       MemFreePointer((VOID**) &BrdItem);
   }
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
