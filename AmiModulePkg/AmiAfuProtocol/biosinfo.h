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
biosinfo.h

This is the header file of bios info for X64.

*/
#ifndef __BIOSINFO_H__
#define __BIOSINFO_H__

#include "basictypes.h"

#pragma pack(1)

//ROM info struct
typedef struct sBlockInfo {
	UINT32		StartAddress;		// starting address of block in image
	UINT32		BlockSize;			// size of block
	UINT8		Type;				// type of current block
} BlockInfo_T;

typedef struct sROMInfoOld {
    UINT32      Length;             // length of current structure to be assigned by caller
    UINT8       Implemented;        // bios return status on flash interface support
    UINT8       Version;            // core version
    UINT16      TotalBlocks;        // Total no. of blocks in image
    BlockInfo_T BlockInfo;          // pointer to block info
} ROMInfo_Old;

typedef struct sROMInfo {
	UINT32		Length;				// length of current structure to be assigned by caller
	UINT8		Implemented;		// bios return status on flash interface support
	UINT8		Version;			// core version
	UINT16		TotalBlocks;		// Total no. of blocks in image
	UINT32		ECVersionOffset;	// EC version offset
	UINT32		ECVersionMask;		// EC version mask
	BlockInfo_T	BlockInfo;			// pointer to block info
} ROMInfo;

typedef struct sROMInfoEX {
    UINT32      Length;             // length of current structure to be assigned by caller
    UINT8       Implemented;        // bios return status on flash interface support
    UINT8       Version;            // core version = 14
    UINT16      TotalBlocks;        // Total no. of blocks in image
    UINT32      ECVersionOffset;    // EC version offset
    UINT32      ECVersionMask;      // EC version mask  
    UINT32      BiosRomSize;        // All BIOS Size
    UINT32      BaseBlockSize;      // Base Block Size  
    UINT8       Reserved[2];        //
    BlockInfo_T BlockInfo;          // pointer to block info    
} ROMInfoEX;


typedef struct _DMIDATA{
    PBYTE   lpData;     ///< DMI Buffer
    UINT8   DMIPlace;   ///< DMI Place
    DWORD   DMIIndex;   ///< DMI Index
    DWORD   Size;       ///< DMI Size
    DWORD   BlockAdd;   ///< DMI from FV block address.
    DWORD   BlockSize;  ///< DMI from FV block size.
}DMIDATA, *LPDMIDATA; 

typedef struct sDMIStruct {
    UINT8       Signature[4];       // _ASB sign
    UINT32      DataLength;
} DMIBlock;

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
