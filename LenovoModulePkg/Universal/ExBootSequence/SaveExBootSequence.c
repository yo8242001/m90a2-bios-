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
// $Header:\LenovoPkg\Universal\ExBootSequence\SaveExBootSequence.c $
//
// $Revision: 1 $
//
// $Date: 2018/04/23 11:20:49 IvanHu $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ExBootSequence\SaveExBootSequence.c $
//
// 1. 2018/04/23 11:20:49 IvanHu
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SaveExBootSequence.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <EFI.h>
#include <token.h>
#include <minisetupext.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include "ExBootSequenceCommon.h"
#include "ExBootSequenceGuid.h"
#include "ExOrderedList.h"

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------
extern EXORDEREDLIST_DATA *gExPrimaryOrderedList;
extern EXORDEREDLIST_DATA *gExAutoMaticOrderedList;
extern EXORDEREDLIST_DATA *gExErrorBootOrderedList;
extern EXORDEREDLIST_DATA *gExManufactureOrderedList;
extern VOID* AllocateDefaultPool(IN UINTN Size);
extern VOID DumpVariavle(EX_BOOT_SEQUENCE_ITEM *Buffer, UINTN Count);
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
    ExBootSequenceSaveChangesHook

    @param NULL
    
    @retval 
    
**/
VOID ExBootSequenceSaveChangesHook(VOID)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    EXORDEREDLIST_DATA *ExOrderedList = NULL;
    EX_BOOT_SEQUENCE_ITEM *ExBootSequence = NULL;
    UINTN BootSequenceCount = 0;
    UINTN BootSequenceSize = 0;
    UINT16 Number;
    CHAR16 VarName[50];
    UINT16 i = 0;
    
    //LEM_GET_PRODUCT_TYPE(&ProductType);
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] ExBootSequenceSaveChangesHook \n"));
    for(Number = 0; Number < 4 ; Number++) {
        switch(Number) {
            case 0:
                EfiStrCpy(VarName, ExPrimaryBootSequenceVarName);
                ExOrderedList = gExPrimaryOrderedList;
                break;
            case 1:
                EfiStrCpy(VarName, ExAutoMaticBootSequenceVarName);
                ExOrderedList = gExAutoMaticOrderedList;
                break;
            case 2:
                EfiStrCpy(VarName, ExErrorBootSequenceVarName);
                ExOrderedList = gExErrorBootOrderedList;
                break;
            case 3:
                EfiStrCpy(VarName, ExManufactureBootSequenceVarName);
                ExOrderedList = gExManufactureOrderedList;
                break;
            default:
                break;
        }
        
        //in case CPU Exception
        if(ExOrderedList == NULL) continue;
        
        BootSequenceSize = ExOrderedList->ItemCount * sizeof(EX_BOOT_SEQUENCE_ITEM);
        
        
        ExBootSequence = AllocateDefaultPool(BootSequenceSize);
        
       for(i = 0; i < ExOrderedList->ItemCount ; i++) {
           ExBootSequence[i] = *((EX_BOOT_SEQUENCE_ITEM*)&ExOrderedList->ExPtrTokens[i].Value);
       }
       DumpVariavle(ExBootSequence, BootSequenceSize/sizeof(EX_BOOT_SEQUENCE_ITEM));
       Status = VarSetNvramName(VarName, 
                                &gExBootManagerGuid,
                                EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                                ExBootSequence,
                                BootSequenceSize);
       LEM_DEBUG (( DEBUG_VERBOSE , "  VarSetNvramName Number %x %r \n", Number, Status));
       MemFreePointer((VOID**) &ExBootSequence);
    }
    return;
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
