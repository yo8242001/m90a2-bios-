//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
/** @file AmiSioCommonlibElinks.h
    This contains the functions to config the Super IO.
**/
#ifndef  _AMISIOCOMMONLIBELINKS_H_
#define  _AMISIOCOMMONLIBELINKS_H_

#ifdef __cplusplus
extern "C" {
#endif

/**
    Function Definitions
**/
VOID It8638EnterConfig(VOID);

VOID It8638ExitConfig(VOID);

VOID It8638SelectLdn(UINT8 Ldn);


#define ENTER_CONFIG_MODE_FUNCTIONS It8638EnterConfig,
#define EXIT_CONFIG_MODE_FUNCTIONS It8638ExitConfig,
#define SELECT_LDN_FUNCTIONS It8638SelectLdn,

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************