//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file EzFmpFwUpdate.h
    The file of some information is from the ST TPM Vender release GUID and special command ... etc.
**/

#ifndef __EZ_TPM_FW_UPD_OPT_H__
#define __EZ_TPM_FW_UPD_OPT_H__
#ifdef __cplusplus
extern "C" {
#endif



#if defined(SMDBG_SUPPORT_LIB) && SMDBG_SUPPORT_LIB
#undef TRACE
#undef DEBUG
    #define DEBUG(Args) SMDbgTrace Args
    #define TRACE(Arguments) SMDbgTrace Arguments
    #undef  ASSERT_EFI_ERROR
    #undef  ASSERT
    #define ASSERT(Condition) if(!(Condition)) { \
        SMDbgTrace((UINTN)-1,(CHAR8*)"ASSERT in %s on %i: %s\n",__FILE__, __LINE__, #Condition);\
        SMDbgStepBreak("");\
        }
    #define ASSERT_EFI_ERROR(Status) if(EFI_ERROR(Status)) { \
        SMDbgTrace((UINTN)-1,(CHAR8*)"ASSERT in %s on %i: -%r\n",__FILE__, __LINE__, Status);\
        SMDbgStepBreak("");\
        }
#endif


/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
