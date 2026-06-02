//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
#ifndef __ECROT_ME_RESILIENCY_LIB__H__
#define __ECROT_ME_RESILIENCY_LIB__H__
#ifdef __cplusplus
extern "C" {
#endif

BOOLEAN
IsMeRecoveryCapsuleExistOnSpiBack(VOID);

//EIP599413 >>>
EFI_STATUS 
GetMeFwFromSpiBack(
    OUT     UINT8    **Data,
    IN OUT  UINTN   *DataSize
    );
//EIP599413 <<<

//EIP588870 [Lenovo][USI][M90a-2] EC Rot - ME Backup after ME capsule update >>++
EFI_STATUS
BackupMeFwToEC(VOID);

typedef struct  _ECROT_CAPUSULE_BUFFER_INFO    ECROT_CAPUSULE_BUFFER_INFO;

#pragma pack(1)

typedef struct _ECROT_CAPUSULE_BUFFER_INFO {
    BOOLEAN     BackupMeFwFlag;
    UINTN       MeFwBuffAddr;
    UINTN       MeFwBuffSize;
};

#pragma pack()
//EIP588870 [Lenovo][USI][M90a-2] EC Rot - ME Backup after ME capsule update <<++
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
