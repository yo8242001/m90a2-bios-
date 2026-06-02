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
//**********************************************************************
// $Header:  $
//
// $Revision:  $
//
// $Date:  $
//**********************************************************************
// Revision History
// ----------------
// $Log: $
//**********************************************************************


#ifndef _LNV_HDD_SECURITY_LIB_H_
#define _LNV_HDD_SECURITY_LIB_H_

/**
  Hard Disk Password Encryptioin
  It is instance used during POST phase.

  @param[in] Hard Disk Password CHAR16 Buffer
  @param[in] Hard Disk Password CHAR16 Buffer size in byte
  @param[in] Hard Disk Password CHAR8 Buffer
  @param[in] Hard Disk Password CHAR8 Buffer size in byte
  @param[in][out][OPTIONAL] Hard Disk Password Encode Buffer
  @param[in][out][OPTIONAL] Hard Disk Password Encode Buffer size in byte
  @param[in] Hard Disk Serial Number [20]

  @return EFI_STATUS
**/
EFI_STATUS
LnvHardDiskPasswordEncryptioin (
    IN     CHAR16              *HdpUnicodeCHAR16Buffer OPTIONAL,    //HdpUnicodeCHAR16Buffer, HdpCHAR16SizeInByte in pair
    IN     UINTN                HdpCHAR16SizeInByte OPTIONAL,
    IN     CHAR8               *HdpUnicodeCHAR8Buffer OPTIONAL, //HdpUnicodeCHAR8Buffer, HdpCHAR8SizeInByte in pair
    IN     UINTN                HdpCHAR8SizeInByte OPTIONAL,
    IN OUT CHAR8              **HdpEncodeBuffer,    //PLEASE input NULL pointer HdpEncodeBuffer, caller PLEASE free the pool
    IN OUT UINTN               *HdpEncodeBufferSizeInByte,
    IN     UINT8               *Serial_Number_10    //[20]  //Serial Number, size in byte == 20
);

#endif		// _LNV_HDD_SECURITY_LIB_H_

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
