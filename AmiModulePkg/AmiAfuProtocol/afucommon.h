//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
/** @file 
afucommon.h

This is the header file for ROM hole and NCB.

*/
/*----------------------------------------------------------------------------
	OFBD_CFG.H
	On Flash Block Description Common Config Header file.
----------------------------------------------------------------------------*/
#ifndef _AFUCOMMON_H_
#define _AFUCOMMON_H_

#include "basictypes.h"

#pragma pack(1)
typedef struct _NCBREC
{
    UINT8   BlockType;  ///< NCB Block Type.
    UINT32  Offset;     ///< NCB Block Offset Address.
    UINT32  Size;       ///< NCB Block Size.
}
NCBREC, *LPNCBREC;

//-----------------------------------------------
//  Rom Hole Block
//-----------------------------------------------
/** Rom Hole Block Struct ROMHOLEREC */
typedef struct _ROMHOLEREC
{
    EFI_GUID Guid;      ///< Rom Hole GUID.
    UINT32 FileOffset;  ///< File Rom Hole Offset Address.
    UINT32 RomOffset;   ///< System Rom Hole Offset Address.
    UINT32 Size;        ///< Rom Hole Size.
    UINT32 Type;        ///< Rom Hole Type.
    struct  _ROMHOLEREC *Next;
}
ROMHOLEREC, *LPROMHOLEREC;
#pragma pack()

#endif
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
