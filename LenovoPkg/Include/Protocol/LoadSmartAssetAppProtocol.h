//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
#ifndef _LOAD_SMARTASSET_APP_PROTOCOL_H_
#define _LOAD_SMARTASSET_APP_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif

#include <Token.h>

// {6f4490db-5f77-490e-afea-7ed405839a5d} 
#define LOAD_SMARTASSET_APP_PROTOCOL_GUID \
    {0x6f4490db, 0x5f77, 0x490e, 0xaf, 0xea, 0x7e, 0xd4, 0x5, 0x83, 0x9a, 0x5d}

#pragma pack(push,1)

typedef struct _LOAD_SMARTASSET_APP_PROTOCOL LOAD_SMARTASSET_APP_PROTOCOL;

typedef VOID  (EFIAPI *LOAD_SMARTASSET_APP ) ();

typedef struct _LOAD_SMARTASSET_APP_PROTOCOL {
    LOAD_SMARTASSET_APP LoadSmartAssetApp; 
};

#pragma pack(pop)

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
