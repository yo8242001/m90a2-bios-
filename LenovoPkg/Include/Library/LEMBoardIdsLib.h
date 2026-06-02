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


#ifndef _LEM_BOARDIDS_LIB_H_
#define _LEM_BOARDIDS_LIB_H_

/**
    LEMGetBoardIDLib
    
    This function return current MB's BoardID
    Lenovo usually use several gpio to generate BoardID
    
    @param 

    @return UINT8
    @retval
*/ 
UINT8
LEMGetBoardIDLib(
);

/**
  Is Lenovo Prc BoardId ?

  @retval TRUE : is Lenovo Prc BoardId
  @retval FALSE : default setting
 
**/
BOOLEAN
IsLenovoPrcBoardId (
  VOID
  );

/**
  Is Nec BoardId ?

  @retval TRUE : is Nec BoardId
  @retval FALSE : default setting
 
**/
BOOLEAN
IsNecBoardId(
);

/**
  Is Lenovo Gaming Product

  @retval TRUE : is Lenovo Gaming Product
  @retval FALSE : default setting
 
**/
BOOLEAN
IsLenovoGamingProduct (
  VOID
);

#endif      // _LEM_BOARDIDS_LIB_H_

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
