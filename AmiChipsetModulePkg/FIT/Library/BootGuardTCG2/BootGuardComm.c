//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
//**********************************************************************
/** @file BootGuardComm.c
    TCG2 Initialization Flow for Boot Guard

**/
//**********************************************************************

#include <Token.h>

#if defined(BOOT_GUARD_SPECIFICATION_VERSION)

#if BOOT_GUARD_SPECIFICATION_VERSION == 11
#define BTG_TCG2_CANON 1
    #include "CnlBootGuardTCG2.c"
#undef BTG_TCG2_CANON
#elif BOOT_GUARD_SPECIFICATION_VERSION == 10
#define BTG_TCG2_COFFEE 1
    #include "BootGuardTCG2.c"
#undef BOOT_GUARD_SPECIFICATION_VERSION
#else
    #pragma message("The Warning BootGuardTCG2 TOKEN Failed 0")
    #error the header is depricated
    #error
#endif

#else
    #pragma message("The Warning BootGuardTCG2 TOKEN Failed 1")
    #error the header is depricated
    #error
#endif

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
