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


#ifndef _LEM_POST_FLAG_LIB_H_
#define _LEM_POST_FLAG_LIB_H_
/**
  
  @param UINT32 LEMBootMode
  
  @return 
  
**/

VOID
SetLEMBootMode (
    UINT32 LEMBootMode
);

/**
  
  @param 
  
  @return 
  
**/

UINT32
GetLEMBootMode (
    VOID
);

/**
  
  @param UINT8 LEMBootOnSccmPhyRestart
  
  @return 
  
**/

VOID
SetLEMBootOnSccmPhyRestart (
    UINT8 LEMBootOnSccmPhyRestart
);

/**
  #if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT
  
  @param 
  
  @return 
  
**/
UINT8
GetLEMBootOnSccmPhyRestart (
    VOID
);

/**
  #if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT
  
  @param UINT8 LEMNECWlanPresent
  
  @return  
  
**/
VOID
SetLEMNECWlanPresent (
    UINT8 LEMNECWlanPresent
);

#endif		// _LEM_POST_FLAG_LIB_H_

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
