//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2019  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
/** @file
  Header file that defines the LenovoCertificateStorage protocol interfaces.
**/
#ifndef __LENOVO_CERTIFICATE_STORAGE_PROTOCOL__H__
#define __LENOVO_CERTIFICATE_STORAGE_PROTOCOL__H__
#ifdef __cplusplus
extern "C" {
#endif


#define EFI_LENOVO_CERTIFICATE_STORAGE_PROTOCOL \
    { 0x54FC7D2C, 0xE38A, 0x4651, { 0xAC, 0x2E, 0xE1, 0xBF, 0xF4, 0x2A, 0xFC, 0xCA } }

#pragma pack(push,1)
typedef struct {
    
    /// The unique GUID of the certificate.
    EFI_GUID      Guid;
    
    /// A bit mapped attribute that represent configuration of access control type.  
    /// Will be following combinations. 
    /// - Bit0: Set if certificate slot is write protected.
    /// - Bit1: Set if certificate slot is read protected
    UINT32        Type;
    
    /// The size of certificate data
    UINT32        DataSize;
} CERTIFICATE_DATA_SET;
#pragma pack(pop)
/**
  The function returns the number of slots in the storage. The static number returned 
  by this service indicates maximum slots capacity prepared in the storage.

  @param NumberOfSlots      The buffer to return the number of slots in the storage.

  @retval EFI_SUCCESS              Number of slots is filled successfully.
  @retval EFI_INVLAID_PARAMETER    NumberOfSlots is NULL.
**/
typedef 
EFI_STATUS
(EFIAPI *GET_NUMBER_OF_SLOTS) (
    IN OUT   UINT32   *NumberOfSlots 
);

/**
  The function returns maximum length of the certificate data that can be set. 

  @param[in, out] MaxCertificateLength     The buffer to return the maximum length of 
                                           certificate data that can be set. 
 
  @retval EFI_SUCCESS              Maximum certificate length is filled successfully.
  @retval EFI_INVLAID_PARAMETER    MaxCertificateLength is NULL.
**/
typedef 
EFI_STATUS
(EFIAPI *GET_CERTIFICATE_LENGTH) (
    IN OUT  UINT32  *MaxCertificateLength
);
/**
  The GetCertificate() function allows the user to get certificate data that is previously 
  set via. SetCertificate() from the storage. 
  If the target certificate data was set as read protected, user have to install and 
  input supervisor password or system management password to get a read protected data. 

  @param[in]      Guid          A unique GUID of the certificate to get. Only one certificate will 
                                be present in the system with one GUID. 
  @param[in, out] DataSize      Pointer to store the size in bytes of the Data buffer.
  @param[in, out] Data          The buffer to return the contents of the certificate.May be NULL
                                when DataSize is zero.
  @param[in]      AuthSize      The size in bytes of the BIOS supervisor password (Svp) or 
                                system management password(Smp).Required to get a read protected
                                certificate.
  @param[in]      Auth          A pointer to the buffer that contains a BIOS Svp or Smp. May be NULL 
                                with a zero AuthSize. 

  @retval EFI_SUCCESS              The certificate is successfully retrieved.
  @retval EFI_NOT_FOUND            The certificate with input Guid was not found.
  @retval EFI_INVALID_PARAMETER    1. Input Data buffer is not NULL but DataSize is a 
                                      non zero value.
                                   2. Input Auth is too long.
                                   3. Svp or Smp is not installed.
  @retval EFI_ACCESS_DENIED        Input password retry count was exceeded.
  @retval EFI_SECURITY_VIOLATION   Input password is incorrect.
  @retval EFI_BUFFER_TOO_SMALL     The DataSize for buffer was too small. The current certificate
                                   size needed to hold the Data is returned in DataSize. 
  @retval EFI_ABORTED              The target certificate data for overwrite is broken.
**/
typedef 
EFI_STATUS
(EFIAPI *GET_CERTIFICATE) (
    IN       EFI_GUID        Guid,     
    IN OUT   UINT32          *DataSize,
    IN OUT   UINT8           *Data,
    IN       UINT32          AuthSize,
    IN       UINT8           *Auth
);

/**
  The function allows user to set, overwrite or delete a certificate data in the system
  with a unique GUID and a Type. A successful set or overwrite operation(except for delete) 
  have to be required a system restart to set another certificate. If user input a non-null 
  Data with non-zero DataSize, function will set or overwrite the input certificate 
  data into the storage.
  If user input a null Data with DataSize=0, function will delete the certificate which has 
  input GUID. User can set a write-protected and read-protected attribute for each certificate 
  data by Type. Once a write-protected certificate is set, install and input BIOS supervisor 
  password (Svp) or system management password (Smp) is needed to overwrite or delete this 
  certificate data.

  @param[in} Guid          A unique GUID of the certificate to set. Only one certificate can be set 
                           to a system with one GUID. 
  @param[in] Type          A bit mapped attribute that represent configuration of access control type. 
                           Will be  following combinations. 
                           - Bit0: Set if certificate slot is write protected. 
                           - Bit1: Set if certificate slot is read protected. 
  @param[in] DataSize      Input the size in bytes of the Data buffer.
  @param[in] Data          The buffer to input the contents of the certificate. Could be NULL with 
                           zero in DataSize in order to erase the certificate that has been set.
  @param[in] AuthSize      The size in bytes of the BIOS supervisor password (Svp) or 
                           system management password(Smp). 
  @param[in] Auth          A pointer to the buffer that contains a BIOS Svp or Smp. May be NULL 
                           with a zero AuthSize. 

  @retval EFI_SUCCESS              Input certificate is successfully stored.
  @retval EFI_INVALID_PARAMETER    1. Input Type value is invalid. or
                                   2. Input Auth is too long. or
                                   3. Input certificate DataSize is larger than 3KB. or
                                   4. Svp or Smp is not installed.
  @retval EFI_ACCESS_DENIED        Input password retry count was exceeded.
  @retval EFI_SECURITY_VIOLATION   Input password is incorrect.
  @retval EFI_OUT_OF_RESOURCES     1. No more available slot to set.
                                   2. No more storage to set. Need system restart to free the 
                                   storage.
  @retval EFI_ABORTED              Cannot write two times at once. Number of successful 
                                   write operation is limited to one and requires system restart. or
                                   The target certificate data for overwrite is broken.
  @retval EFI_NOT_FOUND            The target certificate to erase was not found.
**/
typedef 
EFI_STATUS 
(EFIAPI *SET_CERTIFICATE) (
    IN    EFI_GUID           Guid,
    IN    UINT32             Type,
    IN    UINT32             DataSize,
    IN    UINT8              *Data,
    IN    UINT32             AuthSize,
    IN    UINT8              *Auth
);

/**
  The function allows user to get a minimum information of all certificates 
  that have been set without any input parameters.  This function is to provide 
  a easier way to check the overview of the whole storage, so the user can know 
  which certificate is protected and which certificate has been set in the system.
  
  @param[in, out] CertificateDataSets      The buffer to return an array of CERTIFICATE_DATA_SETS of 
                                           each certificate slot.
  @param[in, out] CertificateDataSetSize   Buffer size to hold an array of CERTIFICATE_DATA_SETS of
                                           all slots that have been set.
  @param[in, out] NumberOfAvailableSlots   The buffer to return number of available slots.
  
  @retval EFI_SUCCESS             CertificateDataSets is filled successfully.
  @retval EFI_BUFFER_TOO_SMALL    The CertificateDataSets buffer was too small. The current 
                                  buffer size needed to hold the array of CERTIFICATE_DATA_SETS is 
                                  returned in CertificateDataSetSiz.
  @retval EFI_INVALID_PARAMETER   1. Input CertificateDataSets is not NULL but CertificateDataSetSize
                                     is a non zero value.
                                  2. The input NumberOfAvailableSLots is NULL.
 **/
typedef 
EFI_STATUS
(EFIAPI *ENUMERATE_CERTIFICATE) (
    IN OUT  CERTIFICATE_DATA_SET  *CertificateDataSets,
    IN OUT  UINT32                *CertificateDataSetSize,
    IN OUT  UINT32                *NumberOfAvailableSlots
); 

typedef struct { 
    GET_NUMBER_OF_SLOTS            GetNumberOfSlots; 
    GET_CERTIFICATE_LENGTH         GetMaxCertificateLength;
    GET_CERTIFICATE                GetCertificate; 
    SET_CERTIFICATE                SetCertificate; 
    ENUMERATE_CERTIFICATE          EnumerateCertificates; 
} LENOVO_CERTIFICATE_STORAGE_PROTOCOL; 

extern  EFI_GUID gLenovoCertificateStorageProtocolGuid;

#ifdef __cplusplus
}
#endif
#endif
