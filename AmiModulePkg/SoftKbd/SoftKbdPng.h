//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file png.h
    Header file for png image format related code 

**/

//---------------------------------------------------------------------------
#ifndef _PNG_H_
#define _PNG_H_

typedef struct _PngHeader //information about the PNG image
{
	UINT32 width;				//width of the image in pixels 
	UINT32 height;			//height of the image in pixels
	UINT32 bitDepth;
	UINT32 colorType;
	UINT32 compressionMethod;	//compression method of the original file
	UINT32 filterMethod;		//filter method of the original file
	UINT32 interlaceMethod;	//interlace method of the original file
} PngHeader;

typedef struct _PngPalette
{
	UINT32 nEntry;
	UINT8 *entry;
} PngPalette;

typedef struct _PngTransparency
{
	UINT32 col[3];
} PngTransparency;

enum{
	gamma_default=100000
    };

typedef struct _PngImageDecoder
{
	PngHeader hdr;
	PngPalette plt;
	PngTransparency trns;
	INT32 wid,hei;
	UINT8 *rgba;  // Raw data of R,G,B,A
	INT32 autoDeleteRgbaBuffer;
	INT32 filter,x,y,firstByte;
	INT32 inLineCount;
	INT32 inPixelCount;
	UINT32 r,g,b,msb;  // msb for reading 16 bit depth
	UINT32 index;
	UINT32 interlacePass;
	UINT8 *twoLineBuf8,*curLine8,*prvLine8;		// For filtering
	UINT32 gamma;
}PngImageDecoder;

PngImageDecoder gPng_Info;

typedef struct _PngHuffmanTree
{
	UINT32 dat;	
	struct _PngHuffmanTree *zero, *one;
}PngHuffmanTree;

void Initialize(void);
INT32 CheckSignature(CHAR8 *PNGImage);

EFI_STATUS
ReadChunk ( 
    UINT32       *length,
	UINT8  **buf,
	UINT32       *chunkType,
	UINT32 *crc
);

void Header_Decode(UINT8 dat[]);

EFI_STATUS 
Palette_Decode (
    UINT32         length,
	UINT8    dat[]
);

EFI_STATUS 
Transparency_Decode ( 
    UINT32       length,
	UINT8  dat[],
	UINT32 colorType
);

EFI_STATUS 
Decode (
    UINT8         *PNGImage,
	UINT32        PNGImageSize
);

void ShiftTwoLineBuf(void);
EFI_STATUS PrepareOutput(void);
EFI_STATUS Output(UINT8 dat);
EFI_STATUS EndOutput(void);

EFI_STATUS 
Uncompress( 
    UINT32      length, 
	UINT8 dat[]
);


#endif //#ifndef _PNG_H_
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
