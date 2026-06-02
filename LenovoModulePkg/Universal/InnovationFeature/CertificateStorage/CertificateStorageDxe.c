//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file
 * CertificateStorageDxe source file that produces LENOVO_CERTIFICATE_STORAGE_PROTOCOL.
 */
#include <PiDxe.h>
#include <Include/AcpiRes.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include "CertificateStorageCommon.h"

// Global variable declaration.
// Allocating this memory considering the Maximum size of Certificate
// which is 3KB + additional 1KB for SMM communication operations.
UINTN   gCertStorageCommunicateBufferSize = SIZE_4KB;
UINT8   *gCertStorageCommunicateBuffer = NULL;

/** @internal
 * Helper function that fills the CERT_STORAGE_OPERATION_HEADER based on the
 * input Opcode type and invokes the Communicate function.
 * 
 * @param TransferBuffer
 * @param TransferSize
 * @param Opcode
 * @param OperationResult
 * @return Status
 * 
 * @endinternal
 */
EFI_STATUS
CsCommunicate(
    IN OUT UINT8                            *TransferBuffer,
    UINT32                                  TransferSize,
    CERTIFICATE_STORAGE_OPERATION           Opcode,
    EFI_STATUS                              *OperationResult
) {
    EFI_STATUS                       Status;
    EFI_SMM_COMMUNICATION_PROTOCOL   *SmmCommunication = NULL;
    EFI_SMM_COMMUNICATE_HEADER       *SmmCommunicateHeader = NULL;
    CERT_STORAGE_OPERATION_HEADER    *CertStorageOperationHeader = NULL;
    UINTN                            CommunicateBufferSize;
    
    // Locate SmmCommunication Protocol.
    Status = gBS->LocateProtocol (
                           &gEfiSmmCommunicationProtocolGuid,
                           NULL,
                           (VOID **)&SmmCommunication
                           );
    if (EFI_ERROR (Status)) {
        return Status;
    }
    ZeroMem(gCertStorageCommunicateBuffer,gCertStorageCommunicateBufferSize);
    SmmCommunicateHeader = (EFI_SMM_COMMUNICATE_HEADER*)gCertStorageCommunicateBuffer;
    CopyGuid(&SmmCommunicateHeader->HeaderGuid, &gLenovoCertificateStorageSmiHandlerGuid);
    SmmCommunicateHeader->MessageLength = OFFSET_OF(CERT_STORAGE_OPERATION_HEADER, Data) +
                                          TransferSize;
    CertStorageOperationHeader = (CERT_STORAGE_OPERATION_HEADER*)(gCertStorageCommunicateBuffer + 
                                    OFFSET_OF(EFI_SMM_COMMUNICATE_HEADER, Data));
    // Fill CERT_STORAGE_OPERATION_HEADER with transfer buffer and required opcode
    CertStorageOperationHeader->Opcode = Opcode;
    CertStorageOperationHeader->Signature = CERT_STORAGE_PROTOCOL_SMI_SIGNATURE;
    CopyMem(CertStorageOperationHeader->Data, TransferBuffer, TransferSize);
    
    // Fill EFI_SMM_COMMUNICATE_HEADER with transfer
    CommunicateBufferSize = OFFSET_OF(EFI_SMM_COMMUNICATE_HEADER, Data) +
                            SmmCommunicateHeader->MessageLength;
    // Invoke Communicate call to perform certificate Storage operation in SMM.
    Status = SmmCommunication->Communicate (SmmCommunication,
                                    gCertStorageCommunicateBuffer,
                                    &CommunicateBufferSize);
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] CsCommunicate() Communicate Status :%r",Status));
    if (EFI_ERROR(Status)) {
        return Status;  
    }
    *OperationResult = CertStorageOperationHeader->Result;
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] Communicate operation Result :%x, CommBuferSize:%x",
            CertStorageOperationHeader->Result,CommunicateBufferSize));
    if( (Opcode == GetCertificateDataOpcode) || (Opcode == EnumerateCertifcateDataOpcode)) {
        CopyMem(TransferBuffer,CertStorageOperationHeader->Data, TransferSize);
    }
    return Status;
}
/**
  The function returns the number of slots in the storage. The static number returned 
  by this service indicates maximum slots capacity prepared in the storage.

  @param NumberOfSlots      The buffer to return the number of slots in the storage.

  @retval EFI_SUCCESS              Number of slots is filled successfully.
  @retval EFI_INVLAID_PARAMETER    NumberOfSlots is NULL.
**/
 
EFI_STATUS
EFIAPI
GetNumberOfSlots (
    IN OUT   UINT32   *NumberOfSlots 
) {
    if(NumberOfSlots == NULL) {
        return EFI_INVALID_PARAMETER;
    }
    *NumberOfSlots = PcdGet8(PcdMaxCertSlotForNormalOperation);
    return EFI_SUCCESS;
}

/**
  The function returns maximum length of the certificate data that can be set. 

  @param[in, out] MaxCertificateLength     The buffer to return the maximum length of 
                                           certificate data that can be set. 
 
  @retval EFI_SUCCESS              Maximum certificate length is filled successfully.
  @retval EFI_INVLAID_PARAMETER    MaxCertificateLength is NULL.
**/
 
EFI_STATUS
EFIAPI 
GetMaxCertificateLength (
    IN OUT  UINT32  *MaxCertificateLength
) {
    if( MaxCertificateLength == NULL ) {
        return EFI_INVALID_PARAMETER;
    }
    *MaxCertificateLength = MAX_CERTIFICATE_SIZE;
    return EFI_SUCCESS;
}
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
  @retval EFI_NOT_FOUND            The certificate with input GUID was not found.
  @retval EFI_INVALID_PARAMETER    1. Input Data buffer is not NULL but DataSize is a 
                                      non zero value.
                                   2. DataSize is NULL.
                                   3. Input Auth is too long.
                                   4. Svp or Smp is not installed.
  @retval EFI_ACCESS_DENIED        Input password retry count was exceeded.
  @retval EFI_SECURITY_VIOLATION   Input password is incorrect.
  @retval EFI_BUFFER_TOO_SMALL     The DataSize for buffer was too small. The current certificate
                                   size needed to hold the Data is returned in DataSize. 
  @retval EFI_ABORTED              The target certificate data for overwrite is broken.
**/
EFI_STATUS
EFIAPI
GetCertificate (
    IN       EFI_GUID        Guid,     
    IN OUT   UINT32          *DataSize,
    IN OUT   UINT8           *Data,
    IN       UINT32          AuthSize,
    IN       UINT8           *Auth
) {
    EFI_STATUS                     Status = EFI_SUCCESS;
    GET_SET_CERTIFICATE_DATA      *GetCertificateData;
    UINT32                         TransferSize;
    UINT8                         *TransferBuffer = NULL;
    EFI_STATUS                    OperationResult;
    
    
    // Verify input parameters.
    if( (DataSize == NULL)) {
        return EFI_INVALID_PARAMETER;
    }
    if( ((*DataSize != 0) && (Data == NULL)) || IsZeroGuid(&Guid)) {
        return EFI_INVALID_PARAMETER;
    }
    // Check if Auth parameters are proper & Input Auth is not too long.
    if(((AuthSize > 0) && (Auth == NULL)) || 
            (AuthSize > SETUP_PASSWORD_LENGTH)) {
        return EFI_INVALID_PARAMETER;
    }
    // Get certificate Data allocate buffer for Max certificate size.
    
    TransferSize = OFFSET_OF(GET_SET_CERTIFICATE_DATA, Data) + *DataSize;
    TransferBuffer = AllocateZeroPool(TransferSize);
    if(TransferBuffer == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }
    GetCertificateData = (GET_SET_CERTIFICATE_DATA*) TransferBuffer;
    CopyGuid(&GetCertificateData->Guid, &Guid);
    // On input to communicate call specify the user's input certificate size.
    // SMI handler will return the actual certificate size on return.
    GetCertificateData->CertificateSize = *DataSize;
    // copy input password Authentication data.
    if((AuthSize > 0) && (Auth != NULL)) {
        GetCertificateData->AuthSize = AuthSize;
        CopyMem(GetCertificateData->Auth, Auth, AuthSize);
    }
    Status = CsCommunicate(TransferBuffer,TransferSize,GetCertificateDataOpcode, &OperationResult);
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] GetCertificate(),CsCommunicate Status:%r, Operation Result:%r,Size:%x",
                Status, OperationResult, GetCertificateData->CertificateSize));
    if(!EFI_ERROR(Status)) {
        if(!EFI_ERROR(OperationResult)) {
            *DataSize = GetCertificateData->CertificateSize;
            // Copy data to the input buffer.
            CopyMem(Data,GetCertificateData->Data,GetCertificateData->CertificateSize);
        } else if(OperationResult == EFI_BUFFER_TOO_SMALL) {
            // Input buffer is not sufficient to hold the enumerated certificate data set.
            *DataSize = GetCertificateData->CertificateSize;
        }
        Status = OperationResult;
    }
    if(TransferBuffer) {
        FreePool(TransferBuffer);
    }
    
    return Status;
}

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
 
EFI_STATUS
EFIAPI
SetCertificate (
    IN    EFI_GUID           Guid,
    IN    UINT32             Type,
    IN    UINT32             DataSize,
    IN    UINT8              *Data,
    IN    UINT32             AuthSize,
    IN    UINT8              *Auth
) {
    EFI_STATUS                    Status;
    EFI_STATUS                    OperationResult;
    GET_SET_CERTIFICATE_DATA      *SetCertificateData;
    UINT32                         TransferSize;
    UINT8                         *TransferBuffer = NULL;
    
    // Verify input parameters.
    if( ((DataSize == 0) && (Data != NULL)) || IsZeroGuid(&Guid)) {
        return EFI_INVALID_PARAMETER;
    }
    // Check if DataSize exceeds maximum allowed certificate size.
    if(DataSize > MAX_CERTIFICATE_SIZE) {
        return EFI_INVALID_PARAMETER;
    }
    // Verify Type is valid or not.
    if(Type & ~(WRITE_PROTECTED_CERT | READ_PROTECTED_CERT)) {
        return EFI_INVALID_PARAMETER;
    }
    // Check if Auth parameters are proper & Input Auth is not too long.
    if(((AuthSize > 0) && (Auth == NULL)) || 
            (AuthSize > SETUP_PASSWORD_LENGTH)) {
        return EFI_INVALID_PARAMETER;
    }
    
    // Get Type of  previously stored certificate if any and perform
    // password authentication.
    
    TransferSize = OFFSET_OF(GET_SET_CERTIFICATE_DATA, Data) + DataSize;
    TransferBuffer = AllocateZeroPool(TransferSize);
    if(TransferBuffer == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }
    SetCertificateData = (GET_SET_CERTIFICATE_DATA*) TransferBuffer;
    CopyGuid(&SetCertificateData->Guid, &Guid);
    SetCertificateData->Type = Type;
    SetCertificateData->CertificateSize = DataSize;
    CopyMem(SetCertificateData->Data, Data, DataSize);
    
    // copy input password authentication data.
    if((AuthSize > 0) && (Auth != NULL)) {
        SetCertificateData->AuthSize = AuthSize;
        CopyMem(SetCertificateData->Auth, Auth, AuthSize);
    }
    Status = CsCommunicate(TransferBuffer,TransferSize,SetCertificateDataOpcode, &OperationResult);
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] SetCertificate(),CsCommunicate Status:%r, Operation Result:%r",
                Status, OperationResult));
    if(!EFI_ERROR(Status)) {
        Status = OperationResult;
    }
    if(TransferBuffer) {
        gBS->FreePool(TransferBuffer);
    }
    
    return Status;
}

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
 
EFI_STATUS
EFIAPI
EnumerateCertificates (
    IN OUT  CERTIFICATE_DATA_SET  *CertificateDataSets,
    IN OUT  UINT32                *CertificateDataSetSize,
    IN OUT  UINT32                *NumberOfAvailableSlots
) {
    EFI_STATUS                    Status = EFI_SUCCESS;
    EFI_STATUS                    OperationResult = EFI_SUCCESS;
    GET_CERTIFICATE_DATA_SET      *GetCertificateDataSet = NULL;
    UINT32                        TransferSize;
    UINT8                         *TransferBuffer = NULL;


    // Verify input parameters.
    if( (CertificateDataSetSize == NULL) || (NumberOfAvailableSlots == NULL)) {
        return EFI_INVALID_PARAMETER;
    }
    if( (*CertificateDataSetSize != 0) && (CertificateDataSets == NULL)) {
        return EFI_INVALID_PARAMETER;
    }
    
    // Get certificate Data allocate buffer to store maximum certificate
    // Data set information.
    TransferSize = OFFSET_OF(GET_CERTIFICATE_DATA_SET, CertificateDataSets) + 
                                *CertificateDataSetSize;
    TransferBuffer = AllocateZeroPool(TransferSize);
    if(TransferBuffer == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }
    GetCertificateDataSet = (GET_CERTIFICATE_DATA_SET*) TransferBuffer;
    // On input to communicate call specify maximum allocated size.
    // SMI handler will return the actual certificate size on return.
    GetCertificateDataSet->CertificateDataSetSize = *CertificateDataSetSize;
    Status = CsCommunicate(TransferBuffer,TransferSize,EnumerateCertifcateDataOpcode, &OperationResult);
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] EnumerateCertificates(),CsCommunicate Status:%r,Operation result:%r, Size:%x",Status,
            OperationResult, GetCertificateDataSet->CertificateDataSetSize));
    if(!EFI_ERROR(Status)) {
        if(!EFI_ERROR(OperationResult)) {
            *CertificateDataSetSize = GetCertificateDataSet->CertificateDataSetSize;
            // Copy data to the input buffer.
            CopyMem(CertificateDataSets,
                    GetCertificateDataSet->CertificateDataSets,
                    GetCertificateDataSet->CertificateDataSetSize);
            *NumberOfAvailableSlots = GetCertificateDataSet->AvailableCertSlotCount;
        } else if(OperationResult == EFI_BUFFER_TOO_SMALL) {
            // Input buffer is not sufficient to hold the enumerated certificate data set.
            *CertificateDataSetSize = GetCertificateDataSet->CertificateDataSetSize;
        }
        Status = OperationResult;
    }
    if(TransferBuffer) {
        FreePool(TransferBuffer);
    }
    
    return Status;
}
/**
 * Certificate storage DXE entry point.
 * 
 * @param ImageHandle
 * @param SystemTable
 * @return
 */

EFI_STATUS
EFIAPI
CertificateStorageDxeEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                             Status;
    EFI_HANDLE                             Handle = NULL;
    LENOVO_CERTIFICATE_STORAGE_PROTOCOL    *LenovoCertStorageProtocol = NULL;
    CERT_STORAGE_WMI_OPERATION_REGION      *CertStorageWmiAcpiAddr = NULL;
    EFI_PHYSICAL_ADDRESS                   DsdtAddrs = 0;
    
    InitAmiLib(ImageHandle,SystemTable);
    
    // Allocate Memory for Communication buffer.   
    Status = gBS->AllocatePool( EfiRuntimeServicesData,
                    gCertStorageCommunicateBufferSize,
                    (VOID**)&gCertStorageCommunicateBuffer
                    );
    if ( EFI_ERROR( Status )) {
        return Status;
    }
    
    LenovoCertStorageProtocol = AllocateZeroPool(sizeof(LENOVO_CERTIFICATE_STORAGE_PROTOCOL));
    if( LenovoCertStorageProtocol == NULL ) {
        return EFI_OUT_OF_RESOURCES;
    }
    LenovoCertStorageProtocol->GetNumberOfSlots = GetNumberOfSlots;
    LenovoCertStorageProtocol->GetMaxCertificateLength = GetMaxCertificateLength;
    LenovoCertStorageProtocol->GetCertificate = GetCertificate;
    LenovoCertStorageProtocol->SetCertificate = SetCertificate;
    LenovoCertStorageProtocol->EnumerateCertificates = EnumerateCertificates;
    
    Status = gBS->InstallProtocolInterface(
                    &Handle, 
                    &gLenovoCertificateStorageProtocolGuid, 
                    EFI_NATIVE_INTERFACE,
                    LenovoCertStorageProtocol
                    );
    if(EFI_ERROR(Status)) {
        return Status;
    }
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] Certificate storage DXE Protocol installation Status:%r",Status));
    
    // WMI operation related
    Status = gBS->AllocatePool( EfiACPIMemoryNVS , 
                       sizeof(CERT_STORAGE_WMI_OPERATION_REGION),
                       &CertStorageWmiAcpiAddr);
    if(EFI_ERROR(Status)) {
       DEBUG ((DEBUG_ERROR, "\n[LVIF-CertificateStorage] Failed to Allocate memory ACPI NVS memory.\n"));
       return Status;
    }
    ZeroMem(CertStorageWmiAcpiAddr,sizeof(CERT_STORAGE_WMI_OPERATION_REGION) );
    // Update the WMI signature.
    CertStorageWmiAcpiAddr->Signature = CERT_STORAGE_WMI_SMI_SIGNATURE;
    // Update WMI data in ASL
    Status = LibGetDsdt(&DsdtAddrs, EFI_ACPI_TABLE_VERSION_NONE);
    if(EFI_ERROR(Status)) {
       DEBUG ((DEBUG_ERROR, "\n[LVIF-CertificateStorage] Failed to get DSDT (%r)\n", Status));
       gBS->FreePool(CertStorageWmiAcpiAddr);
       return EFI_SUCCESS;
    }
    Status = UpdateAslNameObject((ACPI_HDR *)DsdtAddrs, 
                    "CSWM", 
                    (UINT64)CertStorageWmiAcpiAddr);
    if(EFI_ERROR(Status)) {
        gBS->FreePool(CertStorageWmiAcpiAddr);
        return EFI_SUCCESS;
    }
    Status = UpdateAslNameObject((ACPI_HDR *)DsdtAddrs, 
                        "CSOS", 
                        (UINT64)sizeof(CERT_STORAGE_WMI_OPERATION_REGION));
    if(EFI_ERROR(Status)) {
        gBS->FreePool(CertStorageWmiAcpiAddr);
        return EFI_SUCCESS;
    }
    Status = UpdateAslNameObject((ACPI_HDR *)DsdtAddrs, 
                                 "MSLT", 
                                 (UINT64)PcdGet8(PcdMaxCertSlotForNormalOperation));
    if(EFI_ERROR(Status)) {
        gBS->FreePool(CertStorageWmiAcpiAddr);
        return EFI_SUCCESS;
    }
    // Update communication buffer details into NVRAM, which will be read from WMI driver
    Status = gRT->SetVariable(
                  L"CertStorageWmiAcpiMemAddr", 
                  &gLenovoCertStorageWmiAcpiMemAddrNvramGuid, 
                  EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS, 
                  sizeof(VOID *),
                  &CertStorageWmiAcpiAddr
                  );
    return EFI_SUCCESS;
}
