//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
#ifndef __ECROT_OEM_PROTING_LIB__H__
#define __ECROT_OEM_PROTING_LIB__H__
#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Token.h>

#define RESPONSE_ZONE_WINDOWS1 0x10
#define RESPONSE_ZONE_WINDOWS2 0x08

#define MAX_WINDOWS1_RW_SIZE 0x80
#define MAX_WINDOWS2_RW_SIZE 0x200

#define MAX_WINDOWS1_DATA_SIZE 0xEC
#define MAX_WINDOWS2_DATA_SIZE 0x300

//Related to SELECT_EC_VENDOR
#define EC_VID_NUVOTON          0x0001
#define EC_VID_ITE              0x1283

typedef struct  _EC_WIN1_REQUEST_CONTROL        EC_WIN1_REQUEST_CONTROL;
typedef struct  _EC_WIN1_MESSAGE_REQUEST_ZONE   EC_WIN1_MESSAGE_REQUEST_ZONE;
typedef struct  _EC_WIN1_MESSAGE_RESPONSE_ZONE  EC_WIN1_MESSAGE_RESPONSE_ZONE;

typedef struct  _EC_WIN2_REQUEST_CONTROL        EC_WIN2_REQUEST_CONTROL;
typedef struct  _EC_WIN2_MESSAGE_REQUEST_ZONE   EC_WIN2_MESSAGE_REQUEST_ZONE;
typedef struct  _EC_WIN2_MESSAGE_RESPONSE_ZONE  EC_WIN2_MESSAGE_RESPONSE_ZONE;

#pragma pack(1)
// Windows 1
typedef struct _EC_WIN1_REQUEST_CONTROL {
    UINT8    ModuleNum;
    UINT8    CType;
    UINT8    Reserved;
    UINT8    LoadOrSave;
};

typedef struct _EC_WIN1_MESSAGE_REQUEST_ZONE {
    UINT8                    Data[MAX_WINDOWS1_DATA_SIZE];
    EC_WIN1_REQUEST_CONTROL  Control;
};

typedef struct _EC_WIN1_MESSAGE_RESPONSE_ZONE {
    UINT8      Data[RESPONSE_ZONE_WINDOWS1];
};

// Windows 2
typedef struct _EC_WIN2_REQUEST_CONTROL {
    UINT8    HSEM;
    UINT8    ModuleNum;
    UINT8    CType;
    UINT8    Select;
    UINT8    LoadOrSave;
    UINT8    Reserved[11];
};

typedef struct _EC_WIN2_MESSAGE_REQUEST_ZONE {
    EC_WIN2_REQUEST_CONTROL  Control;
    UINT8                    Data[MAX_WINDOWS2_DATA_SIZE];
};

typedef struct _EC_WIN2_MESSAGE_RESPONSE_ZONE {
    UINT8      Data[RESPONSE_ZONE_WINDOWS2];
};

#pragma pack()

BOOLEAN CheckSupportEcModel (VOID);

UINT16 CheckEcVendorId(VOID);

//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update >>++
UINT8
IteGetEcValue8 (
    UINT8 Offset
);

VOID
IteSetEcValue8 (
    UINT8 Offset,
    UINT8 Value
);
//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update <<++

UINT8
IteSendCommandToEc(
    UINT8       CmdType,
    UINT8       CmdOpration,
    BOOLEAN     LoadSave
);

UINT8
IteEcCommunicationChl (
    IN OUT EC_WIN1_MESSAGE_REQUEST_ZONE  *RequestData
);

//EIP593907 [Lenovo][USI][M90a-2] EC Rot - BIOS Backup update 512 bytes data interface >>++
UINT8
IteEcCommunicationChl2 (
    IN OUT EC_WIN2_MESSAGE_REQUEST_ZONE  *RequestData,
    IN BOOLEAN                           ReadBackDataFlag
);
//EIP593907 [Lenovo][USI][M90a-2] EC Rot - BIOS Backup update 512 bytes data interface <<++

UINT8
NuvEcWindows1MesChl (
    IN OUT EC_WIN1_MESSAGE_REQUEST_ZONE  *RequestData
);

UINT8
NuvEcWindows2MesChl (
    IN OUT EC_WIN2_MESSAGE_REQUEST_ZONE  *RequestZone,
    IN BOOLEAN                           ReadBackDataFlag
);
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
