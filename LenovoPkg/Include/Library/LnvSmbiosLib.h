//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **

//**********************************************************************
// $Header: /Alaska/Tools/template.h 6     1/13/10 2:13p Felixp $
//
// $Revision: 6 $
//
// $Date: 1/13/10 2:13p $
//**********************************************************************
// Revision History
// ----------------
// $Log: /Alaska/Tools/template.h $
// 
// 6     1/13/10 2:13p Felixp
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:  LnvSmbiosLib.h
//
// Description: 
//
//<AMI_FHDR_END>
//**********************************************************************
#ifndef __LNVSMBIOSLIB__H__
#define __LNVSMBIOSLIB__H__
#ifdef __cplusplus
extern "C" {
#endif


typedef struct {
  UINT8   Type;
  UINT8   Length;
  UINT16  Handle;
} LNV_SMBIOS_STRUCTURE;

//function can be invoked external

UINT16 
LnvGetStructureLength(
    IN UINT8    *BufferStart
);

UINT16
LnvGetStringOffset(
    IN UINT8    *BufferStart,
    IN UINT8    StringNumber   
);

BOOLEAN
LnvFindString(
    IN OUT UINT8    **BufferPtr,
    IN     UINT8    StringNumber        
);

BOOLEAN
LnvFindStructureType(
  IN OUT    UINT8     **Buffer,
  IN OUT    UINT8     **StructureFoundPtr,
  IN        UINT8     SearchType,
  IN        UINT8     Instance    
);
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
