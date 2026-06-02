//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#ifndef __NB_SETUP_DATA_H__ // To Avoid this header get compiled twice
#define __NB_SETUP_DATA_H__

#include <Efi.h>
#include <Setup.h>

#define NB_SETUP_DATA_SIG   0x4453424E  // "NBSD" 

#ifdef __cplusplus
extern "C" {
#endif
   
typedef struct  _NB_SETUP_DATA  NB_SETUP_DATA;

#pragma pack(push, 1)

typedef struct _NB_SETUP_DATA {
    //
    // Reserve 0x40 bytes for NB Setup Data.
    //
    UINT32  NbSetupString;      // 0x00
    UINT8   SmbiosLogging;      // 0x04
    UINT8   Reserve1[0x3B];     // 0x5~0x40

    //
    // Primary Display for PEG and PCIE.
    //
    UINT8    PrimaryPeg;
    UINT8    PrimaryPcie;

    // 
    // Detect Pcie Non-Compliance Device.
    // 
    UINT8    DetectNonComplaint;

    //
    // For Dynamic Pcie Length Adjustment.
    // 
    UINT8    PciExpressLengthAdjustment;


    //
    // Include Setup Data of SA RC
    //
    #include <Intel/ClientOneSiliconPkg/Wrapper/Include/SaSetupData.h>
} NB_SETUP_DATA;

#pragma pack(pop)

VOID GetNbSetupData (
    IN VOID                 *Service,
    IN OUT NB_SETUP_DATA    *NbSetupData,
    IN BOOLEAN              Pei
);

typedef VOID (NB_OEM_SETUP_CALLBACK) (
    IN VOID                 *Services,
    IN OUT NB_SETUP_DATA    *NbSetupData,
    IN SETUP_DATA           *SetupData,
    IN BOOLEAN              Pei
);
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif 

