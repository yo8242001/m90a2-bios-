
#ifndef __POST_UNLOCK_PASSWORD_LOCAL_H__
#define __POST_UNLOCK_PASSWORD_LOCAL_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <token.h>
//AmiTsePkg\Include\AMIVfr.h
#include <AMIVfr.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <Protocol\LEMPostFlagProtocol.h>


extern LEM_PASSWORD_STORE_PROTOCOL     *pLnvPasswordStoreProtocol;
extern EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL     *pLnvPasswordEncodeProtocol;


#pragma pack(1)

typedef struct {
    union{
        UINT8   PostUnlockPasswordUI;
        struct {
            UINT8   NormalSystemBoot        : 1;    //BIT0
            UINT8   MaintenanceBootMode     : 1;    //BIT1
            UINT8   WindowsFirmwareUpdate   : 1;    //BIT2  //this bit only be set when WFU && SVP Present && Require SVP when Flashing
            UINT8   ReadyToBootEnterMebx    : 1;    //BIT3  //CTRL + P enter MEBx
            UINT8   reserved                : 4;    //others
        };
    };
    UINT8       Installed;          //password present
    
    //Lenovo Desktop Password Specification .docx
    //After checking the password of all HDDs, BIOS will use each HDD's password to try the
    //POP. If all of the HDPs are not correct for POP, then BIOS will ask user to input the POP manually
    
    //User can login with SVP instead of POP wherever POP is required
    UINT8       UseHdpTryPassword;  //0 - directly Show Password UI
                                    //1 - Use FingerPrint/HDP ... to unlock password firstly before Show Password UI
    //only for PAP, means PAP not installed
    UINT8       POPEqualToPAP;      //1 - if enable, enter POP in PAP UI as PAP Privilege
} LNV_POST_UNLOCK_PASSWORD_PER;

typedef struct {
    LNV_POST_UNLOCK_PASSWORD_PER    PAP;
    LNV_POST_UNLOCK_PASSWORD_PER    POP;
    LNV_POST_UNLOCK_PASSWORD_PER    SMP;
} LNV_POST_UNLOCK_PASSWORD;

#pragma pack()

/**
    Finger Print Unlock Password
    
    @param IN UINT8 PasswordType
    @param IN UINT8 PasswordType
    @param IN AMITSESETUP *AMITSESetupVar
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
FingerPrintUnlockPassword(
  IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPsw,
  IN UINT8 PasswordType,
  IN AMITSESETUP *AMITSESetupVar
);

/**
    PostUnlockPasswordUI
        UI to unlock Password
        Both User and Admin password can unlock POP
    
    @param IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPsw
    
    @retval VOID
    
**/
EFI_STATUS 
UnlockPasswordAutomatically(
    IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPsw,
    IN UINT8 PasswordType,
    IN AMITSESETUP *AMITSESetupVar
);

/**
    Lnv PasswordCheckInstalled
    
    @param 
    
    @retval UINT32
    
**/
UINT32
LnvPasswordCheckInstalled(
);

/**
    Is System Maintenance Boot Mode
    
    @param 
    
    @retval BOOLEAN
      TRUE: Is System Maintenance Boot Mode
      FALSE: Not System Maintenance Boot Mode; default
    
**/
BOOLEAN
IsSystemMaintenanceBootMode(
);

/**
    CheckLVFSBootOption
        
    @param 
    
    @retval VOID
    
**/
VOID 
CheckLVFSBootOption();

/**
    Require PAP When Windows Firmware Update

    @param 
    
    @retval BOOLEAN
    
**/
BOOLEAN
RequirePapWhenWindowsFirmwareUpdate();

/**
    HDP unlock Password
        If input HDP, use it to unlock Password
    
    @param IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPsw,
    @param IN UINT8 PasswordType
    @param IN AMITSESETUP *AMITSESetupVar
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
HDPUnlockPassword(
    IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPsw,
    IN UINT8 PasswordType,
    IN AMITSESETUP *AMITSESetupVar
);

/**
    NVMe Password Unlock Password
        If input NVMe password, use it to unlock Password
    
    @param IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPsw,
    @param IN UINT8 PasswordType
    @param IN AMITSESETUP *AMITSESetupVar
    
    @retval EFI_STATUS
    
**/
#if LEMNvmeSecurity_SUPPORT
EFI_STATUS 
NVMePasswordUnlockPassword(
    IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPsw,
    IN UINT8 PasswordType,
    IN AMITSESETUP *AMITSESetupVar
);
#endif

/**
    PostUnlockPasswordUI
        UI to unlock Password
        Both User and Admin password can unlock POP
    
    @param IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPsw
    @param IN UINT8 PasswordType
    @param IN AMITSESETUP *AMITSESetupVar
    
    @retval VOID
    
**/
EFI_STATUS
PostUnlockPasswordUI(
  IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPsw,
  IN UINT8 PasswordType,
  IN AMITSESETUP *AMITSESetupVar
);

/**
    Fill PostUnlockPassword Tbl
    
    @param IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPassword
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
FillPostUnlockPasswordTbl(
  IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPassword
);


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif  //__POST_UNLOCK_PASSWORD_LOCAL_H__
