/** @file
  Abstraction library for operations on Absolute Variables.

  This library may only be used by DXE drivers and UEFI Applications.  It may
  NOT be used after ExitBootServices has been called because the
  StorageProviderProtocol is NOT a RunTime service.

  When using this library in a driver, care must be taken to ensure that
  variable services are installed before the driver is dispatched.  This can
  be done by including
  "gEfiVariableArchProtocolGuid AND gEfiVariableWriteArchProtocolGuid" in the
  [Depex] section of the driver's .inf file.

  Two versions of variable access functions are provided: A set where the
  Vendor GUID can be specified, and a set where the Vendor GUID is hard coded
  to Absolute's Vendor GUID.

  The functions allowing the Vendor GUID to be specified are:
    - GetSecureVariable(Name, GUID, Attributes, Size, Data);
    - SetSecureVariable(Name, GUID, Attributes, Size, Data);
    - DeleteSecureVariable(Name, GUID, Data);

  The Absolute Variable specific versions of the functions are:
    - GetAbtVariable(Name, Size, Data);
    - SetAbtVariable(Name, Attributes, Size, Data);
    - DeleteAbtVariable(Name, Data);

  A utility function is provided to allow pool allocations to be freed
  without worrying about whether the buffer pointer is NULL or not.
    - FreePoolEx(Buffer);

  Copyright (c) 2015-2019 Absolute Software Corporation. All rights reserved.
  Reproduction or transmission in whole or in part, in any form or by any means,
  electronic, mechanical or otherwise, is prohibited without the prior written
  consent of the copyright owner.
**/
#pragma once
#ifndef ABT_VARIABLE_LIB_H_
#define ABT_VARIABLE_LIB_H_

#ifdef __cplusplus
extern "C" {
#endif

/** Frees a buffer that was previously allocated with one of the pool
    allocation functions.

  Frees the buffer specified by Buffer.  Buffer must have been allocated by a
  prior call to AllocatePool.  If it is not possible to free pool
  resources, then this function will perform no actions.

  If Buffer is NULL, do nothing.

  @param[in]  Buffer            Pointer to the buffer to free.
**/
VOID
EFIAPI
FreePoolEx (VOID *Buffer);

/** Get the contents of a Secure Variable.
  Read the contents of a Secure Variable into the buffer referenced by Data.
  If the existing buffer is too small, expand it to fit.
  If *Data is NULL, create a new buffer.
  If *DataSize is 0, create a new buffer.

  If an instance of the Absolute Storage Provider Protocol is found then it is
  used to read the variable, otherwise the standard UEFI Runtime service
  is used.

  @param  VariableName          A Null-terminated string that is the name of the vendor's
                                variable.
  @param  VendorGuid            A unique identifier for the vendor.
  @param  Attributes            If not NULL, a pointer to the memory location to return the
                                attributes bitmask for the variable.
  @param  DataSize              On input, the size in bytes of the return Data buffer.
                                On output the size of data returned in Data.
  @param  Data                  The buffer to return the contents of the variable.

  @retval EFI_SUCCESS            The function completed successfully.
  @retval EFI_NOT_FOUND          The variable was not found.
  @retval EFI_BUFFER_TOO_SMALL   The DataSize is too small for the result.
  @retval EFI_INVALID_PARAMETER  VariableName is NULL.
  @retval EFI_INVALID_PARAMETER  VendorGuid is NULL.
  @retval EFI_INVALID_PARAMETER  DataSize is NULL.
  @retval EFI_INVALID_PARAMETER  The DataSize is not too small and Data is NULL.
  @retval EFI_DEVICE_ERROR       The variable could not be retrieved due to a hardware error.
  @retval EFI_SECURITY_VIOLATION The variable could not be retrieved due to an authentication failure.
**/
EFI_STATUS
EFIAPI
GetSecureVariable (
  IN     CHAR16                    *VariableName,
  IN     EFI_GUID                  *VendorGuid,
  OUT    UINT32                    *Attributes,    OPTIONAL
  IN OUT UINTN                     *DataSize,
  OUT    VOID                     **Data
);

/** Sets the value of a Secure Variable.
  If an instance of the Absolute Storage Provider Protocol is found then it is
  used to write the variable, otherwise the standard UEFI Runtime service
  is used.

  @param  VariableName           A Null-terminated string that is the name of the vendor's variable.
                                 Each VariableName is unique for each VendorGuid. VariableName must
                                 contain 1 or more characters. If VariableName is an empty string,
                                 then EFI_INVALID_PARAMETER is returned.
  @param  VendorGuid             A unique identifier for the vendor.
  @param  Attributes             Attributes bitmask to set for the variable.
  @param  DataSize               The size in bytes of the Data buffer. Unless the EFI_VARIABLE_APPEND_WRITE,
                                 EFI_VARIABLE_AUTHENTICATED_WRITE_ACCESS, or
                                 EFI_VARIABLE_TIME_BASED_AUTHENTICATED_WRITE_ACCESS attribute is set, a size of zero
                                 causes the variable to be deleted. When the EFI_VARIABLE_APPEND_WRITE attribute is
                                 set, then a SetVariable() call with a DataSize of zero will not cause any change to
                                 the variable value (the timestamp associated with the variable may be updated however
                                 even if no new data value is provided,see the description of the
                                 EFI_VARIABLE_AUTHENTICATION_2 descriptor below. In this case the DataSize will not
                                 be zero since the EFI_VARIABLE_AUTHENTICATION_2 descriptor will be populated).
  @param  Data                   The contents for the variable.

  @retval EFI_SUCCESS            The firmware has successfully stored the variable and its data as
                                 defined by the Attributes.
  @retval EFI_INVALID_PARAMETER  An invalid combination of attribute bits, name, and GUID was supplied, or the
                                 DataSize exceeds the maximum allowed.
  @retval EFI_INVALID_PARAMETER  VariableName is an empty string.
  @retval EFI_OUT_OF_RESOURCES   Not enough storage is available to hold the variable and its data.
  @retval EFI_DEVICE_ERROR       The variable could not be retrieved due to a hardware error.
  @retval EFI_WRITE_PROTECTED    The variable in question is read-only.
  @retval EFI_WRITE_PROTECTED    The variable in question cannot be deleted.
  @retval EFI_SECURITY_VIOLATION The variable could not be written due to EFI_VARIABLE_AUTHENTICATED_WRITE_ACCESS
                                 or EFI_VARIABLE_TIME_BASED_AUTHENTICATED_WRITE_ACESS being set, but the AuthInfo
                                 does NOT pass the validation check carried out by the firmware.

  @retval EFI_NOT_FOUND          The variable trying to be updated or deleted was not found.
**/
EFI_STATUS
EFIAPI
SetSecureVariable (
  IN  CHAR16                       *VariableName,
  IN  EFI_GUID                     *VendorGuid,
  IN  UINT32                        Attributes,
  IN  UINTN                         DataSize,
  IN  VOID                         *Data
);

/** Delete a Secure Variable, and optionally its pointer.
  The Secure Storage Protocol is used, if present, otherwise the standard
  Runtime SetVariable service is used.

  @param[in]      VariableName    The name of the variable to be deleted.
  @param[in]      VendorGuid      A unique identifier for the vendor.
  @param[in,out]  VarPtr          An optional pointer to a pointer to the
                                  in-memory copy of the variable to be deleted.
                                  If VarPtr is not NULL, the memory for the variable
                                  data is freed and the pointer is set to NULL.

  @retval   EFI_SUCCESS               Variable deleted without error.
  @retval   EFI_INVALID_PARAMETER     VariableName is an empty string.
  @retval   EFI_DEVICE_ERROR          A hardware error prevented the variable from being deleted.
  @retval   EFI_WRITE_PROTECTED       The variable is read-only or can't be deleted.
  @retval   EFI_SECURITY_VIOLATION    The named variable is an authenticated variable.
  @retval   EFI_NOT_FOUND             The variable was not found in the AbtVendorGuid space.
**/
EFI_STATUS
DeleteSecureVariable (
  IN      CHAR16         *VariableName,
  IN      EFI_GUID       *VendorGuid,
  IN OUT  VOID          **VarPtr              OPTIONAL
  );

/** Get the contents of an Absolute Persistence Variable.
  Read the contents of a UEFI Variable into the buffer referenced by Data.
  If the existing buffer is too small, expand it to fit.
  If *Data is NULL, create a new buffer.
  If *DataSize is 0, create a new buffer.

  This function is identical to GetSecureVariable() except that the
  VendorGuid is hardcoded to Absolute's Vendor GUID.

  If an instance of the Absolute Storage Provider Protocol is found then it is
  used to read the variable, otherwise the standard UEFI Runtime service
  is used.

  @param[in]      VariableName  Unicode name of the variable.
  @param[in]      MinSize       Minimum size, in bytes, that the variable should be.
  @param[in,out]  DataSize      Size, in bytes, of the variable's data buffer.
  @param[out]     Data          Pointer to a Pointer to the variable's data buffer.

  @retval   EFI_SUCCESS     The variable has been read successfully.  *DataSize
                            reflects the actual size of the variable and may
                            have been changed as a result of this call.
  @retval   EFI_NOT_FOUND   The variable does not exist.  *Data is NULL.
**/
extern
EFI_STATUS
EFIAPI
GetAbtVariable (CHAR16 *VariableName, UINTN *DataSize, VOID **Data);

/** Sets the value of a variable.
  If an instance of the Absolute Storage Provider Protocol is found then it is
  used to write the variable, otherwise the standard UEFI Runtime service
  is used.

  This function is identical to SetSecureVariable() except that the
  VendorGuid is hardcoded to Absolute's Vendor GUID.


  @param[in]  VariableName       A Null-terminated string that is the name of the vendor's variable.
                                 Each VariableName is unique for each VendorGuid. VariableName must
                                 contain 1 or more characters. If VariableName is an empty string,
                                 then EFI_INVALID_PARAMETER is returned.
  @param[in]  Attributes         Attributes bitmask to set for the variable.
  @param[in]  DataSize           The size in bytes of the Data buffer. Unless the EFI_VARIABLE_APPEND_WRITE,
                                 EFI_VARIABLE_AUTHENTICATED_WRITE_ACCESS, or
                                 EFI_VARIABLE_TIME_BASED_AUTHENTICATED_WRITE_ACCESS attribute is set, a size of zero
                                 causes the variable to be deleted. When the EFI_VARIABLE_APPEND_WRITE attribute is
                                 set, then a SetVariable() call with a DataSize of zero will not cause any change to
                                 the variable value (the timestamp associated with the variable may be updated however
                                 even if no new data value is provided,see the description of the
                                 EFI_VARIABLE_AUTHENTICATION_2 descriptor below. In this case the DataSize will not
                                 be zero since the EFI_VARIABLE_AUTHENTICATION_2 descriptor will be populated).
  @param[in]  Data               The contents for the variable.

  @retval EFI_SUCCESS            The firmware has successfully stored the variable and its data as
                                 defined by the Attributes.
  @retval EFI_INVALID_PARAMETER  An invalid combination of attribute bits, name, and GUID was supplied, or the
                                 DataSize exceeds the maximum allowed.
  @retval EFI_INVALID_PARAMETER  VariableName is an empty string.
  @retval EFI_OUT_OF_RESOURCES   Not enough storage is available to hold the variable and its data.
  @retval EFI_DEVICE_ERROR       The variable could not be retrieved due to a hardware error.
  @retval EFI_WRITE_PROTECTED    The variable in question is read-only.
  @retval EFI_WRITE_PROTECTED    The variable in question cannot be deleted.
  @retval EFI_SECURITY_VIOLATION The variable could not be written due to EFI_VARIABLE_AUTHENTICATED_WRITE_ACCESS
                                 or EFI_VARIABLE_TIME_BASED_AUTHENTICATED_WRITE_ACESS being set, but the AuthInfo
                                 does NOT pass the validation check carried out by the firmware.
  @retval EFI_NOT_FOUND          The variable trying to be updated or deleted was not found.
**/
extern
EFI_STATUS
EFIAPI
SetAbtVariable (CHAR16 *VariableName, UINT32 Attributes, UINTN DataSize, VOID *Data);

/** Delete a variable, and optionally its pointer.
  The Secure Storage Protocol is used, if present, otherwise the standard
  Runtime SetVariable service is used.

  @param[in]      VariableName    The name of the variable to be deleted.
  @param[in,out]  VarPtr          An optional pointer to a pointer to the
                                  in-memory copy of the variable to be deleted.
                                  If VarPtr is not NULL, the memory for the variable
                                  data is freed and the pointer is set to NULL.

  @retval   EFI_SUCCESS               Variable deleted without error.
  @retval   EFI_INVALID_PARAMETER     VariableName is an empty string.
  @retval   EFI_DEVICE_ERROR          A hardware error prevented the variable from being saved.
  @retval   EFI_WRITE_PROTECTED       The variable is read-only or can't be deleted.
  @retval   EFI_SECURITY_VIOLATION    The named variable is an authenticated variable.
  @retval   EFI_NOT_FOUND             The variable was not found in the AbtVendorGuid space.
**/
extern
EFI_STATUS
EFIAPI
DeleteAbtVariable (CHAR16 *VariableName, VOID **VarPtr);

#ifdef __cplusplus
}
#endif
#endif  // ABT_VARIABLE_LIB_H_
