//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
#ifndef _LOAD_DIAGNOSTIC_APP_PROTOCOL_H_
#define _LOAD_DIAGNOSTIC_APP_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif

#include <Token.h>

#define LOAD_DIAGNOSTIC_APP_PROTOCOL_GUID \
        {0x6e8b9e82, 0xf2c5, 0x431f, {0x87, 0x4e, 0xaa, 0x6b, 0x1, 0x2d, 0x74, 0x35}}

#pragma pack(push,1)

typedef struct _LOAD_DIAGNOSTIC_APP_PROTOCOL LOAD_DIAGNOSTIC_APP_PROTOCOL;

typedef VOID (EFIAPI *LOAD_DIAGNOSTIC_APP ) ();

typedef struct _LOAD_DIAGNOSTIC_APP_PROTOCOL {
    LOAD_DIAGNOSTIC_APP LoadDiagnosticApp; 
};

#pragma pack(pop)

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
