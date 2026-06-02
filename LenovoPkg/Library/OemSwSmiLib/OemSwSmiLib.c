//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2016, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

#include <Token.h>
#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/SmmServicesTableLib.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <LnvOemSwSmiSubFunctions.h>


typedef EFI_STATUS (LNV_OEM_SWSMI_LIB_SUB_FUNCTION) (
    IN OUT EFI_OEM_SWSMI_CPU_STATE    *OemSwSmiCpuState
);
typedef struct _LNV_OEM_SWSMI_LIB_SUB_FUNCTION_CONTEXT{
    UINT32                   SubFuncInEAX;
    UINT8                    SubFuncInBL;
    LNV_OEM_SWSMI_LIB_SUB_FUNCTION  *SubFunction;
} LNV_OEM_SWSMI_LIB_SUB_FUNCTION_CONTEXT;

#define OEM_SWSMI_SUB_FUNCTION_CALLBACK(SubFuncInEAX, SubFuncInBL, SubFunction) SubFunction
extern LNV_OEM_SWSMI_LIB_SUB_FUNCTION LNV_OEM_SWSMI_SUB_FUNCTION_LIST EndOfList;
#undef OEM_SWSMI_SUB_FUNCTION_CALLBACK

#define OEM_SWSMI_SUB_FUNCTION_CALLBACK(SubFuncInEAX, SubFuncInBL, SubFunction) {SubFuncInEAX, SubFuncInBL, &SubFunction}
LNV_OEM_SWSMI_LIB_SUB_FUNCTION_CONTEXT OemSwsmiSubFunctionContext[] =
    { LNV_OEM_SWSMI_SUB_FUNCTION_LIST { (UINT32)(-1), (UINT8)(-1), NULL } };


/**
    LnvOemSwsmiLibSubFunction
        add instance to ELINK "LNV_OEM_SWSMI_SUB_FUNCTION_LIST"
        
    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LnvOemSwsmiLibSubFunction(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_NOT_FOUND; //DO NOT MODIFY the default value
    LNV_OEM_SWSMI_LIB_SUB_FUNCTION_CONTEXT      *List = OemSwsmiSubFunctionContext;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  LnvOemSwsmiLibSubFunction entry \n")) ;
    
    while(List->SubFunction)
    {
        if((List->SubFuncInEAX == pOemSwSmiCpuState->RegEAX2) && (List->SubFuncInBL == (UINT8)pOemSwSmiCpuState->RegEBX))
        {
            Status = List->SubFunction(pOemSwSmiCpuState);
            return Status;
        }
        List++;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting] Oem Swsmi EAX %x, BL %x no instance \n",pOemSwSmiCpuState->RegEAX2, (UINT8)pOemSwSmiCpuState->RegEBX)) ;
    
    return Status;
}
