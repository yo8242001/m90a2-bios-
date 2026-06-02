//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\Include\Protocol\FingerPrintPBAProtocol.h   2013/4/17 14:41:09  lucifer $
//
// $Revision:1 $
//
// $Date: 2013/4/17 14:41:21 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Include\Protocol\FingerPrintPBAProtocol.h $
//
// 1. 2013/4/17 14:41:37    lucifer
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  FingerPrintPBAProtocol.h
//
// Description:    
//        
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _LEM_FINGER_PRINT_PBA_PROTOCOL_H_
#define _LEM_FINGER_PRINT_PBA_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "EFI.h"
#include "Token.h"
#include <Protocol\AmiSmbios.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------ 
#pragma pack(1)

#define LENOVO_FINGER_PRINT_PBA_PROTOCOL_GUID \
  { 0x5eaad161, 0x4e42, 0x463f, 0xbf, 0xa4, 0x8e, 0x1f, 0xf1, 0xf1, 0x2c, 0xee }

//
// Driver unique identifier, return to BIOS to identify driver
//

#define EFI_LENOVO_FP_PBA_DRIVER_IDENTIFIER_GUID \
  { 0x12e7691f, 0x1eee, 0x4ed4, 0x87, 0x93, 0x69, 0xe2, 0x80, 0x1d, 0x60, 0x2a }

#define MF_Signature             "LENOVO"

//
// Forward declaration for the protocol
//
typedef struct _FINGER_PRINT_PBA_PROTOCOL  FINGER_PRINT_PBA_PROTOCOL;

//
// Language supported
//

#define REQ_LANG_BR             (0x4252)    //  Portuguese 
#define REQ_LANG_FR             (0x4652)    //  French
#define REQ_LANG_GR             (0x4752)    //  German
#define REQ_LANG_IT             (0x4954)    //  Italian
#define REQ_LANG_NL             (0x4E4C)    //  Netherlands (Dutch)
#define REQ_LANG_SP             (0x5350)    //  Spanish
#define REQ_LANG_US             (0x5553)    //  English

//
//Password Data Structure
//
typedef struct _LENOVO_FP_PBA_PASSWORD {
  struct _LENOVO_FP_PBA_PASSWORD  *NextPassword;  // Point to the next password structure, NULL indicates no more data structure.
  UINT32                          Identifier;     // Password ID, see below for different types passwords.
  UINT32                          Length;         // Password data length
  UINT8                           *Password;      // Pointer to the Password data
} LENOVO_FP_PBA_PASSWORD;

//Password data is transferred by a linked list of the Password data structure defined as above.
//In case passwords are provided from the option module, structures are allocated by the option module and callers are responsible to free the structure.
//In case passwords are provided to the option module, structures are allocated and freed by callers.

//
// Password ID to identify which BIOS pasword:
//
#define POWER_ON_PASSWORD_ID    0
#define SUPERVISOR_PASSWORD_ID  1
#define HDD_PASSWORD1_ID        2
#define HDD_PASSWORD2_ID        3
#define HDD_PASSWORD3_ID        4
#define TEMPLATE_HASH           0x00000101
//
// Driver and FPR capability
//
#define LENOVO_FP_PBA_CAPABILITY_DEVICE_SUPPORTED          0x1
#define LENOVO_FP_PBA_CAPABILITY_POA_SUPPORTED             0x2
#define LENOVO_FP_PBA_CAPABILITY_LED_SUPPORTED             0x4
#define LENOVO_FP_PBA_CAPABILITY_32BYTE_PASSWORD_SUPPORTED 0x8

//
// Authenticate Status
//
#define FP_SWIPE_ESC_PRESSED         0x01
#define FP_SWIPE_TIMEOUT             0x02
#define FP_SWIPE_ACCESS_DENIED       0x03
#define FP_SWIPE_UNKNOW_ERROR        0x04
#define FP_SWIPE_AUTHENTICATE_PASS   0xAE
//
// member functions
//
/**

    @param EFIAPI *LENOVO_FP_PBA_GET_CAPABILITY,
    
    @param[in] FINGER_PRINT_PBA_PROTOCOL *This,
    
    @param[out] UINT64 *Capability
    
    @retval EFI_SUCCESS             - Request is processed successfully
            EFI_DEVICE_ERROR        - Device malfunction is detected
    
**/
typedef
EFI_STATUS
(EFIAPI *LENOVO_FP_PBA_GET_CAPABILITY) (
  IN FINGER_PRINT_PBA_PROTOCOL *This,
  OUT UINT64 *Capability
  );

/**

    @param EFIAPI *LENOVO_FP_PBA_RESET_DEVICE,
    
    @param[in] FINGER_PRINT_PBA_PROTOCOL *This,
        
    @retval EFI_SUCCESS             - Request is processed successfully
            EFI_DEVICE_ERROR        - Device malfunction is detected
    
**/
typedef
EFI_STATUS
(EFIAPI *LENOVO_FP_PBA_RESET_DEVICE) (
  IN FINGER_PRINT_PBA_PROTOCOL  *This
  );

/**

    @param EFIAPI *LENOVO_FP_PBA_QUERY
    
    @param[in] FINGER_PRINT_PBA_PROTOCOL  *This,
    
    @param[out] UINT32                    *Count,
        
    @param[out] LENOVO_FP_PBA_PASSWORD      **Password
        
    @retval EFI_SUCCESS             - There is at least one finger enrolled for PBA.
            EFI_NOT_READY           - No finger is enabled for PBA
            EFI_DEVICE_ERROR        - Device malfunction is detected

**/
typedef
EFI_STATUS
(EFIAPI *LENOVO_FP_PBA_QUERY) (
  IN  FINGER_PRINT_PBA_PROTOCOL  *This,
  OUT UINT32                      *Count,
  OUT LENOVO_FP_PBA_PASSWORD      **Password
  );

/**

    @param EFIAPI *LENOVO_FP_PBA_AUTHENTICATE
    
    @param[in] FINGER_PRINT_PBA_PROTOCOL   *This,
    @param[in] UINT32                      Timeout,
    @param[in] UINT32                      MaxRetryCount,   
    @param[in] UINT16                      Language,
    @param[in] UINT64                      AuthParam,
    @param[in] BOOLEAN                     AllowAbort,
    
    @param[out] UINT32                     *Index,
    @param[out] LENOVO_FP_PBA_PASSWORD     **Password
        
    @retval  EFI_SUCCESS            - Fingerprint matches.
             EFI_INVALID_PARAMETER  - Input parameters are invalid
             EFI_NOT_READY          - No finger enrolled.
             EFI_DEVICE_ERROR       - The device reported an error while performing the authentication.
             EFI_ABORTED            - User cancelled biometric verification.
             EFI_ACCESS_DENIED      - Fingerprint not match after retries.

**/
typedef
EFI_STATUS
(EFIAPI *LENOVO_FP_PBA_AUTHENTICATE) (
  IN  FINGER_PRINT_PBA_PROTOCOL  *This,
  IN  UINT32                      Timeout,
  IN  UINT32                      MaxRetryCount,
  IN  UINT16                      Language,
  IN  UINT64                      AuthParam,
  IN  BOOLEAN                     AllowAbort,
  OUT UINT32                      *Index,
  OUT LENOVO_FP_PBA_PASSWORD      **Password
  );

/**

    @param EFIAPI *LENOVO_FP_PBA_DEACTIVATE
    
    @param[in] FINGER_PRINT_PBA_PROTOCOL  *This,
                    
    @retval EFI_SUCCESS            - Request is processed successfully.
            EFI_DEVICE_ERROR       - The device reported an error while performing the authentication.

**/
typedef
EFI_STATUS
(EFIAPI *LENOVO_FP_PBA_DEACTIVATE) (
  IN FINGER_PRINT_PBA_PROTOCOL *This
  );

/**

    @param EFIAPI *LENOVO_FP_PBA_STORE_PASSWORD
    
    @param[in] LENOVO_FP_PBA_STORE_PASSWORD  *This,
    
    @param[in] UINT32                        Index,
        
    @param[in] LENOVO_FP_PBA_PASSWORD        *Password
        
    @retval EFI_SUCCESS            - Request is processed successfully.
            EFI_INVALID_PARAMETER  - Input parameters are invalid
            EFI_DEVICE_ERROR       - The device reported an error while performing the authentication.

**/
typedef
EFI_STATUS
(EFIAPI *LENOVO_FP_PBA_STORE_PASSWORD) (
  IN FINGER_PRINT_PBA_PROTOCOL  *This,
  IN UINT32                      Index,
  IN LENOVO_FP_PBA_PASSWORD      *Password
  );

/**

    @param EFIAPI *LENOVO_FP_PBA_CLEAR_PASSWORD
    
    @param[in] FINGER_PRINT_PBA_PROTOCOL  *This,
            
    @param[in] LENOVO_FP_PBA_PASSWORD     *Password
        
    @retval EFI_SUCCESS            - Request is processed successfully.
            EFI_DEVICE_ERROR       - The device reported an error while performing the authentication.

**/
typedef
EFI_STATUS
(EFIAPI *LENOVO_FP_PBA_CLEAR_PASSWORD) (
  IN FINGER_PRINT_PBA_PROTOCOL  *This,
  IN LENOVO_FP_PBA_PASSWORD      *Password
  );


typedef struct _FINGER_PRINT_PBA_PROTOCOL {
  EFI_GUID                                Identifier;    // Driver Unique ID
  UINT64                                  Revision;      // Revision
  LENOVO_FP_PBA_GET_CAPABILITY            GetCapability; // Get capability
  LENOVO_FP_PBA_RESET_DEVICE              Initialize;    // Initialize FPR
  LENOVO_FP_PBA_QUERY                     Query;         // Query enrollment state
  LENOVO_FP_PBA_AUTHENTICATE              Authenticate;  // Request authentication
  LENOVO_FP_PBA_DEACTIVATE                Deactivate;    // Deactivate authentication status
  LENOVO_FP_PBA_STORE_PASSWORD            StorePassword; // Store passwords in the FPR
  LENOVO_FP_PBA_CLEAR_PASSWORD            ClearPassword; // Clear passwords in the FPR
} FINGER_PRINT_PBA_PROTOCOL;


typedef struct {
  SMBIOS_STRUCTURE_HEADER       Header;
  UINT8                         Signature[6];
  UINT8                         Offset;
  UINT8                         Number;
  UINT8                         Revision;
  UINT8                         HDDID[16];
  UINT16                        Status;
  UINT16                        Zero;        //terminator
} EFI_FP_OEM_TYPE_0x8C_HDDInfo; 

typedef struct {
  SMBIOS_STRUCTURE_HEADER       Header;
  UINT8                         Signature[6];
  UINT8                         Offset;
  UINT8                         Number;
  UINT8                         Revision;
  UINT32                        PBASetting;
  UINT16                        Language;
  UINT16                        Zero;        //terminator
} EFI_FP_OEM_TYPE_0x8C_PBAInfo; 

typedef struct {
  SMBIOS_STRUCTURE_HEADER       Header;
  UINT8                         Signature[6];
  UINT8                         Offset;
  UINT8                         Number;
  UINT8                         Revision;
  UINT16                        VendorId;
  UINT32                        Version;
  UINT32                        Info;
  UINT16                        Zero;        //terminator
} EFI_FP_OEM_TYPE_0x8C_PBAEInfo; 

typedef struct {
  UINT8     Authenticated;
  UINT8     Passwordlength;
  UINT8     *Password;
} TEMP_LATE_HASH;

#pragma pack()



//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gLenovoFingerPrintPBAProtocolGuid;

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
