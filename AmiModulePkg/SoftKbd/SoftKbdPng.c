//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file png.c
    This file contains code for png image handling 

**/

//---------------------------------------------------------------------------


#include <AmiDxeLib.h>
#include "SoftKbdPng.h"
#include <Protocol/GraphicsOutput.h>
#include <Token.h>

#define MakeDword(a,b,c,d) ((a)*0x1000000+(b)*0x10000+(c)*0x100+(d))
#define IHDR MakeDword('I','H','D','R')
#define IDAT MakeDword('I','D','A','T')
#define PLTE MakeDword('P','L','T','E')
#define IEND MakeDword('I','E','N','D')
#define pHYs MakeDword('p','H','y','s')
#define tRNS MakeDword('t','R','N','S')
#define gAMA MakeDword('g','A','M','A')
#define PNG_SIGNATURE_LENGTH 8
#define CHUNK_LENGTH 4
#define CHUNK_TYPE 4
#define CRC_LENGTH 4
#define codeLengthLen  19

typedef EFI_GRAPHICS_OUTPUT_BLT_PIXEL EFI_UGA_PIXEL;

static UINT8 *ImageBuffer = (UINT8 *)NULL;


/**@internal
    To get decimal values

    @param dat[] 

    @retval UINT32
   @endinternal
**/
UINT32 PngGetUnsignedInt(const UINT8 dat[4])
{
    return (UINT32)dat[3] + (UINT32)dat[2] * 0x100 + (UINT32)dat[1] * 0x10000 + (UINT32)dat[0] * 0x1000000;
}

/**@internal
    To find the PNG image size

    @param VOID

    @retval Image size
   @endinternal
**/
UINT32 FindImageSize()
{
    EFI_STATUS    Status;
    UINT8 *dwBuf = (UINT8 *)NULL;
    UINT32 i = 0;
    UINT32 ImageSize = 0;
    UINT32 length = 0;
    UINT32 chunkType = 0;

    ImageBuffer = ImageBuffer + PNG_SIGNATURE_LENGTH;
    
    Status = pBS->AllocatePool(EfiBootServicesData, \
                               CHUNK_LENGTH, \
                               (VOID**)&dwBuf);

    if(EFI_ERROR(Status)) {
        goto ERREND;
    }
    pBS->SetMem(dwBuf, CHUNK_LENGTH, 0); 
    ImageSize = PNG_SIGNATURE_LENGTH;
    while (chunkType != IEND)                       //IEND is end of PNG image file 
    {
        for (i = 0; i < CHUNK_LENGTH; i++) {
            dwBuf[i] = ImageBuffer[i];
        }
        ImageSize = ImageSize + CHUNK_LENGTH;       //Adding 4 byte for Chunk Length to move the pointer to Chunk type field
        ImageBuffer = ImageBuffer + CHUNK_LENGTH;

        length = PngGetUnsignedInt(dwBuf);

        for (i = 0; i < CHUNK_TYPE; i++) {
            dwBuf[i] = ImageBuffer[i];
        }
        ImageSize = ImageSize + CHUNK_TYPE;         //Adding 4 byte for Chunk type to move the pointer to Chunk data field
        ImageBuffer = ImageBuffer + CHUNK_TYPE;

        chunkType = PngGetUnsignedInt(dwBuf);
        ImageSize = ImageSize + length + CRC_LENGTH;    //Adding Chunk data length and CRC length to move the pointer to next Chunk
        ImageBuffer = ImageBuffer + length + CRC_LENGTH;
    }
    if (dwBuf != NULL) {
        pBS->FreePool(dwBuf);
    }

	return ImageSize;
ERREND:
	return 0;
}

/**@internal
    To Store the header values in the PngHeader variables

    @param UINT8 dat[]

    @retval VOID
    @endinternal
**/
void Header_Decode(UINT8 dat[])
{
    gPng_Info.hdr.width = PngGetUnsignedInt(dat);
    gPng_Info.hdr.height = PngGetUnsignedInt(dat+4);
    gPng_Info.hdr.bitDepth = dat[8];                // Storing IHDR values in PngHeader structure
    gPng_Info.hdr.colorType = dat[9];
    gPng_Info.hdr.compressionMethod = dat[10];
    gPng_Info.hdr.filterMethod = dat[11];
    gPng_Info.hdr.interlaceMethod = dat[12];
}

/**@internal
    To store the PLTE data values in PngPalette variables

    @param length
    @param dat[]

    @retval EFI_UNSUPPORTED length is not aligned 
    @retval EFI_SUCCESS     Stored PLTE data values in PngPalette variables
   @endinternal
**/
EFI_STATUS Palette_Decode(UINT32 length, UINT8 dat[])
{
	EFI_STATUS           Status;
    if (length%3 != 0)          //PLTE Length should be divisable by three
    {
        return EFI_UNSUPPORTED;
    }
    
    if (gPng_Info.plt.entry != NULL)
    {
        pBS->FreePool(gPng_Info.plt.entry);
        gPng_Info.plt.nEntry = 0;
    }

    if (length > 0)
    {
        Status = pBS->AllocatePool(EfiBootServicesData, 
                                    length, 
                                    (VOID**)&gPng_Info.plt.entry);
        
        if (EFI_ERROR(Status)) {
            return Status;
        }
        pBS->SetMem(gPng_Info.plt.entry, length, 0); 

        if (gPng_Info.plt.entry != NULL)
        {
            UINT32 i;
            gPng_Info.plt.nEntry = length/3;
            for (i = 0; i < length; i++)
            {
                gPng_Info.plt.entry[i] = dat[i];
            }
        }
    }

    return EFI_SUCCESS;
}

/**@intenal
    To store the tRNS data values in PngPalette variables

    @param length
    @param dat[]
    @param colorType

    @retval EFI_SUCCESS  Stored the tRNS data values in PngPalette variables
    @retval EFI_ABORTED  Fail to store the tRNS data values in PngPalette variables
   @endinternal
**/
EFI_STATUS Transparency_Decode(UINT32 length, UINT8 dat[], UINT32 colorType)
{
    UINT32 i;
    switch (colorType)                      //See PNG specification for the color Types
    {
    case 0:
        if (length >= 2)
        {
            gPng_Info.trns.col[0] = (UINT32)dat[0] * 256 + (UINT32)dat[1];
            return EFI_SUCCESS;
        }
        break;
    case 2:
        if (length >= 6)
        {
            gPng_Info.trns.col[0] = (UINT32)dat[0] * 256 + (UINT32)dat[1];
            gPng_Info.trns.col[1] = (UINT32)dat[2] * 256 + (UINT32)dat[3];
            gPng_Info.trns.col[2] = (UINT32)dat[4] * 256 + (UINT32)dat[5];
            return EFI_SUCCESS;
        }
        break;
    case 3:
        for (i=0; i < 3 && i < length; i++)
        {
            gPng_Info.trns.col[i] = dat[i];
        }
        return EFI_SUCCESS;
    }
    return EFI_ABORTED;
}

/**@internal
    to initialize the PngImageDecoder member variables

    @param VOID

    @retval VOID
   @endinternal
**/
void Initialize(void)
{
    gPng_Info.gamma = gamma_default;
    gPng_Info.trns.col[0] = 0x7fffffff;
    gPng_Info.trns.col[1] = 0x7fffffff;
    gPng_Info.trns.col[2] = 0x7fffffff;
}

/**@internal
    To Read all the chunk data

    @param length
    @param *&buf
    @param &chunkType
    @param &crc

    @retval EFI_OUT_OF_RESOURCES Failed to allocate buffers
    @retval EFI_SUCCESS         
   @endinternal
**/
EFI_STATUS ReadChunk(UINT32 *length, UINT8 **buf, UINT32 *chunkType, UINT32 *crc)
{
    UINT8 *dwBuf = (UINT8 *)NULL;
    UINT32 i = 0;
    EFI_STATUS Status;
    
    Status = pBS->AllocatePool(EfiBootServicesData, \
                               CHUNK_LENGTH, \
                               (VOID**)&dwBuf);

    if(EFI_ERROR(Status)) {
        goto EndRead;
    }
    pBS->SetMem(dwBuf, CHUNK_LENGTH, 0); 

    for (i = 0; i < 4; i++) {
        dwBuf[i] = ImageBuffer[i];
    }
    ImageBuffer = ImageBuffer + CHUNK_LENGTH;             //Adding 4 byte for Chunk Length to move the pointer to Chunk type field

    *length = PngGetUnsignedInt(dwBuf);

    for (i = 0; i < 4; i++) {
        dwBuf[i] = ImageBuffer[i];
    }
    ImageBuffer = ImageBuffer + CHUNK_TYPE;               //Adding 4 byte for Chunk type to move the pointer to Chunk data field

    *chunkType = PngGetUnsignedInt(dwBuf);

    if(*length > 0)
    {
        
        Status = pBS->AllocatePool(EfiBootServicesData, \
                                    (*length), \
                                    (VOID**)buf);
        
        if(EFI_ERROR(Status)) {
            goto EndRead;
        }
        pBS->SetMem(*buf, *length, 0); 

        for (i = 0; i < *length; i++) {
            (*buf)[i] = ImageBuffer[i];
        }
    }
    else
    {
        *buf = (UINT8 *)NULL;
    }
    ImageBuffer = ImageBuffer + *length;                    //Adding Chunk data length to move the pointer to CRC field

    for (i = 0; i < 4; i++) {
        dwBuf[i] = ImageBuffer[i];
    }
    ImageBuffer = ImageBuffer + CRC_LENGTH;                 //Adding 4 byte for CRC length to move the pointer to next Chunk

    *crc = PngGetUnsignedInt(dwBuf);

EndRead:
    
    if (dwBuf != NULL) {                                    //Fix for Fortify issue - Memory Leak
        pBS->FreePool(dwBuf);
    }

    return Status;
}

/**@internal
    Read all the PNG chunks and do convert the png format to RGB format.

    @param *PNGImage    - pointer to image buffer
    @param PNGImageSize - size of the image

    @retval EFI_ABORTED  RGB conversion failed
    @retval EFI_SUCCESS  RGB conversion is success
   @endinternal
**/
EFI_STATUS Decode(UINT8 *PNGImage, UINT32 PNGImageSize)
{
    EFI_STATUS     Status;
    UINT8 *datBuf = (UINT8 *)NULL;
    UINT32 datBufUsed;
    UINT8 *buf = (UINT8 *)NULL;
    UINT32 length,chunkType,crc;
    

    if (PNGImage != NULL)
    {		
        ImageBuffer = PNGImage;
        PNGImageSize = FindImageSize(); //Find the png image size if the PNGImageSize is zero

        datBufUsed = 0;
        Status = pBS->AllocatePool(EfiBootServicesData, \
                                    (PNGImageSize), \
                                    (VOID**)&datBuf);
        if(EFI_ERROR(Status)) {
            goto ERREND;
        }
        pBS->SetMem(datBuf, PNGImageSize, 0); 

        ImageBuffer = PNGImage + PNG_SIGNATURE_LENGTH; //Adding 8 bytes to move the pointer to Chunk length 
        while (ReadChunk(&length,&buf,&chunkType,&crc) == EFI_SUCCESS && chunkType != IEND) //Read the Chunk data upto IEND(End of the PNG image) 
        {
            if(buf == NULL){
                break; //If the buffer is invalid, break from the loop
            }
            switch (chunkType)
            {
            case IHDR:
                if (length >= 13)
                {
                    Header_Decode(buf);	//Stores the IHDR values in the PngHeader structure
                }
                pBS->FreePool(buf);
                break;
            case PLTE:
                if (Palette_Decode(length,buf)) //Stores the PLTE values in the PngPalette structure
                {
                    pBS->FreePool(buf);

                    goto ERREND;
                }
                pBS->FreePool(buf);
                break;
            case tRNS:
                if (Transparency_Decode(length,buf,gPng_Info.hdr.colorType)) //Stores the tRNS values in the PngTransparency structure
                {
                    pBS->FreePool(buf);

                    goto ERREND;
                }
                pBS->FreePool(buf);
                break;
            case gAMA:
                if(length >= 4)
                {
                    gPng_Info.gamma = PngGetUnsignedInt(buf); //Stores the gAMA chunk values
                    pBS->FreePool(buf);

                }
                break;
            case IDAT:
                if (buf != NULL)
                {
                    UINT32 i;
                    for (i = 0; i < length; i++)
                    {
                        datBuf[datBufUsed+i] = buf[i]; //Stores the IDAT chunk value in datbuf[]
                    }
                    datBufUsed += length; //datBufUsed used to store consecutive IDAT chunk sequentialy
                    pBS->FreePool(buf);
                }
                break;
            default:
                pBS->FreePool(buf);
                break;
            }
        }

        if (PrepareOutput() == EFI_SUCCESS) // Check the combination of Color type and bit debth
        {
            if (Uncompress(datBufUsed,datBuf)) { //Convert the PNG image data into the RGB format in PngImageDecoder.rgba variable

                goto ERREND;
            }
        } else {

            goto ERREND;
        }
        pBS->FreePool(datBuf);
        return EFI_SUCCESS;
    }

ERREND:
    if (datBuf != NULL) {
        pBS->FreePool(datBuf);
    }
    return EFI_ABORTED;
}

/**@internal

    @param UINT32 ua,UINT32 ub,UINT32 uc

    @retval UINT8
   @endinternal
**/
UINT8 Paeth(UINT32 ua,UINT32 ub,UINT32 uc)
{
    INT32 a,b,c,p,pa,pb,pc;

    a = (INT32)ua;
    b = (INT32)ub;
    c = (INT32)uc;

    p = a + b - c;
    pa = (p>a ? p-a : a-p);						//Paeth filtering as per the PNG Specification
    pb = (p>b ? p-b : b-p);
    pc = (p>c ? p-c : c-p);
    
    if (pa <= pb && pa <= pc)
    {
        return (UINT8)a;				//Fix for Fortify issue - Type Mismatch : Signed to Unsigned
    }
    else if(pb <= pc)
    {
        return (UINT8)b;				//Fix for Fortify issue - Type Mismatch : Signed to Unsigned
    }
    else
    {
        return (UINT8)c;				//Fix for Fortify issue - Type Mismatch : Signed to Unsigned
    }
}

/**@internal
   Function to filter  
    @param curLine[]
    @param prvLine[]
    @param x
    @param y
    @param unitLng
    @param filter

    @retval VOID
   @endinternal
**/
void Filter8(UINT8 curLine[],UINT8 prvLine[],INT32 x,INT32 y,INT32 unitLng,INT32 filter)
{
    INT32    i;
    switch (filter)								//filtering algorithm
    {
    case 1:
        if (x > 0)
        {
            for (i = 0; i < unitLng; i++)
            {
                curLine[ x * unitLng + i] = curLine[ x * unitLng + i] + curLine[ x * unitLng + i - unitLng];
            }
        }
        break;
    case 2:
        if (y > 0)
        {
            for (i = 0; i < unitLng; i++)
            {
                curLine[x * unitLng + i] = curLine[x * unitLng + i] + prvLine[ x * unitLng + i];
            }
        }
        break;
    case 3:
        for (i = 0; i < unitLng; i++)
        {
            UINT32    a;
            a = (x > 0 ? curLine[x * unitLng + i - unitLng] : 0);
            a += (y > 0 ? prvLine[x * unitLng + i] : 0);
            curLine[x * unitLng + i] += (UINT8)a / 2;
        }
        break;
    case 4:
        for (i = 0; i < unitLng; i++)
        {
            UINT32    a,b,c;
            a = (x > 0 ? curLine[x * unitLng + i - unitLng] : 0);
            b = (y > 0 ? prvLine[x * unitLng + i] : 0);
            c = ((x > 0 && y > 0) ? prvLine[x * unitLng - unitLng + i] : 0);
            curLine[x * unitLng + i] = curLine[x * unitLng + i] + Paeth(a,b,c);
        }
        break;
    }
}

/**@internal
   ShiftTwoLineBuf
    @param VOID

    @retval VOID
   @endinternal
**/
void ShiftTwoLineBuf(void)
{
    if (gPng_Info.twoLineBuf8 != NULL)
    {
        UINT8    *swap;
        swap = gPng_Info.curLine8;
        gPng_Info.curLine8 = gPng_Info.prvLine8;
        gPng_Info.prvLine8 = swap;
    }
}

/**@internal
    To validate the colorType and bitDepth combination and prepare the output data

    @param VOID

    @retval EFI_UN_SUPPORTED 
    @retval EFI_SUCCESS  
   @endinternal
**/
EFI_STATUS PrepareOutput(void)
{
    EFI_STATUS     Status;
    INT32 supported;
    UINT32 twoLineBufLngPerLine = 0;

    supported = 0;
    switch ( gPng_Info.hdr.colorType)
    {
    case 0:									// Greyscale
        switch (gPng_Info.hdr.bitDepth)
        {
        case 8:
        case 1:
            supported = 1;
            break;
        case 2:
        case 4:
        case 16:
            break;
        }
        break;
        case 2:									// Truecolor
            switch (gPng_Info.hdr.bitDepth)
            {
            case 8:
            case 16:
                supported = 1;
                break;
            }
            break;
            case 3:									// Indexed-color
                switch (gPng_Info.hdr.bitDepth)
                {
                case 4:
                case 8:
                    supported = 1;
                    break;
                case 1:
                case 2:
                    break;
                }
                break;
                case 4:									// Greyscale with alpha
                    switch (gPng_Info.hdr.bitDepth)
                    {
                    case 8:
                        supported = 1;
                        break;
                    case 16:
                        break;
                    }
                    break;
                    case 6:									// Truecolor with alpha
                        switch (gPng_Info.hdr.bitDepth)
                        {
                        case 8:
                            supported = 1;
                            break;
                        case 16:
                            break;
                        }
                        break;
    }
    
    if (supported == 0)
    {
        return EFI_UNSUPPORTED;
    }

    gPng_Info.wid = gPng_Info.hdr.width;
    gPng_Info.hei =gPng_Info.hdr.height;
    if(gPng_Info.autoDeleteRgbaBuffer == 1 && gPng_Info.rgba != NULL)
    {
        pBS->FreePool(gPng_Info.rgba);
        
        
        gPng_Info.rgba = (UINT8 *)NULL;
    }
	
    Status = pBS->AllocatePool(EfiBootServicesData, \
                                (gPng_Info.wid * gPng_Info.hei * 4), \
                               (VOID**)&gPng_Info.rgba);
    if (EFI_ERROR(Status)) {
    	return Status;
    }
    pBS->SetMem(gPng_Info.rgba, (gPng_Info.wid * gPng_Info.hei * 4), 0); 
    
    gPng_Info.x = -1;
    gPng_Info.y = 0;
    gPng_Info.filter = 0;
    gPng_Info.inLineCount = 0;
    gPng_Info.inPixelCount = 0;
    gPng_Info.firstByte = 1;
    gPng_Info.index = 0;
    gPng_Info.interlacePass = 1;

    if (gPng_Info.twoLineBuf8 != NULL)
    {
        pBS->FreePool(gPng_Info.twoLineBuf8);
    }
    
    
    switch (gPng_Info.hdr.colorType)
    {
    case 0:											// Greyscale
        switch(gPng_Info.hdr.bitDepth)
        {
        case 1:
            twoLineBufLngPerLine = (gPng_Info.hdr.width + 7) /8;
            break;
        case 2:
            twoLineBufLngPerLine = (gPng_Info.hdr.width + 3) / 4;
            break;
        case 4:
            twoLineBufLngPerLine = (gPng_Info.hdr.width + 1) / 2;
            break;
        case 8:
            twoLineBufLngPerLine = gPng_Info.hdr.width;
            break;
        case 16:
            twoLineBufLngPerLine = gPng_Info.hdr.width * 2;
            break;
        }
        break;
        case 2:											// Truecolor
            switch (gPng_Info.hdr.bitDepth)
            {
            case 8:
                twoLineBufLngPerLine = gPng_Info.hdr.width * 3;
                break;
            case 16:
                twoLineBufLngPerLine = gPng_Info.hdr.width * 6;
                break;
            }
            break;
            case 3:											// Indexed-color
                switch (gPng_Info.hdr.bitDepth)
                {
                case 1:
                    twoLineBufLngPerLine = (gPng_Info.hdr.width + 7) / 8;
                    break;
                case 2:
                    twoLineBufLngPerLine = (gPng_Info.hdr.width + 3) / 4;
                    break;
                case 4:
                    twoLineBufLngPerLine = (gPng_Info.hdr.width + 1) / 2;
                    break;
                case 8:
                    twoLineBufLngPerLine = gPng_Info.hdr.width;
                    break;
                }
                break;
                case 4:											// Greyscale with alpha
                    switch (gPng_Info.hdr.bitDepth)
                    {
                    case 8:
                        twoLineBufLngPerLine = gPng_Info.hdr.width * 2;
                        break;
                    case 16:
                        twoLineBufLngPerLine = gPng_Info.hdr.width * 4;
                        break;
                    }
                    break;
                    case 6:											// Truecolor with alpha
                        switch (gPng_Info.hdr.bitDepth)
                        {
                        case 8:
                            twoLineBufLngPerLine = gPng_Info.hdr.width * 4;
                            break;
                        case 16:
                            twoLineBufLngPerLine = gPng_Info.hdr.width * 8;
                            break;
                        }
                        break;
    }
    
    Status = pBS->AllocatePool(EfiBootServicesData, \
                                (twoLineBufLngPerLine*2), \
                               (VOID**)&gPng_Info.twoLineBuf8);
    if(EFI_ERROR(Status)) {
    	return Status;
    }
    pBS->SetMem(gPng_Info.twoLineBuf8, (twoLineBufLngPerLine*2), 0); 

    gPng_Info.curLine8 = gPng_Info.twoLineBuf8;
    gPng_Info.prvLine8 = gPng_Info.twoLineBuf8 + twoLineBufLngPerLine;

    return EFI_SUCCESS;
}

/**@internal
    To create the output values in the RGB format.

    @param dat

    @retval EFI_UNSUPPORTED Output values are not updated in RGB format
    @retval EFI_SUCCESS     Output values are updated in RGB format
   @endinternal
**/
EFI_STATUS Output(UINT8 dat)
{
    UINT32 i;
    UINT32 colIdx;
    UINT32 interlaceWid,interlaceHei,interlaceX,interlaceY;

    if (gPng_Info.y >= gPng_Info.hei || (gPng_Info.rgba == NULL))
    {
        return EFI_UNSUPPORTED;
    }

    if (gPng_Info.x == -1)					// First byte is filter type for the line.  
    {
        gPng_Info.filter = dat;				// See PNG Specification for filtering
        gPng_Info.inLineCount = 0;
        gPng_Info.inPixelCount = 0;
        gPng_Info.x++;
        return EFI_SUCCESS;
    }
    else 
    {
        switch (gPng_Info.hdr.interlaceMethod)
        {
        case 0:										// Non-Interlace
            switch (gPng_Info.hdr.colorType)					// See PNG Specification for colortype and values
            {
            case 0:									// Grayscale
                switch (gPng_Info.hdr.bitDepth)
                {
                case 1:
                    gPng_Info.curLine8[gPng_Info.x/8] = dat;
                    Filter8(gPng_Info.curLine8, gPng_Info.prvLine8, gPng_Info.x/8, gPng_Info.y, 1, gPng_Info.filter);

                    for (i = 0; i < 8 && gPng_Info.x < gPng_Info.wid; i++)
                    {
                        colIdx = (gPng_Info.curLine8[gPng_Info.x/8] >> (7 - i))&1;
                        colIdx = (colIdx << 1) + colIdx;
                        colIdx = (colIdx << 2) + colIdx;
                        colIdx = (colIdx << 4) + colIdx;

                        gPng_Info.rgba[gPng_Info.index] = (CHAR8)colIdx;
                        gPng_Info.rgba[gPng_Info.index+1] = (CHAR8)colIdx;
                        gPng_Info.rgba[gPng_Info.index+2] = (CHAR8)colIdx;
                        gPng_Info.rgba[gPng_Info.index+3] = 0;
                        gPng_Info.x++;
                        gPng_Info.index += 4;
                    }
                    break;

                case 8:
                    gPng_Info.curLine8[gPng_Info.x] = dat;
                    Filter8(gPng_Info.curLine8, gPng_Info.prvLine8, gPng_Info.x, gPng_Info.y, 1, gPng_Info.filter);

                    gPng_Info.rgba[gPng_Info.index] = gPng_Info.curLine8[gPng_Info.x];
                    gPng_Info.rgba[gPng_Info.index+1] = gPng_Info.curLine8[gPng_Info.x];
                    gPng_Info.rgba[gPng_Info.index+2] = gPng_Info.curLine8[gPng_Info.x];
                    if (gPng_Info.curLine8[gPng_Info.x] == gPng_Info.trns.col[0] || \
                        gPng_Info.curLine8[gPng_Info.x] == gPng_Info.trns.col[1] || \
                        gPng_Info.curLine8[gPng_Info.x] == gPng_Info.trns.col[2])
                    {
                        gPng_Info.rgba[gPng_Info.index+3] = 0;
                    }
                    else
                    {
                        gPng_Info.rgba[gPng_Info.index+3] = 255;
                    }

                    gPng_Info.x++;
                    gPng_Info.index += 4;
                    break;
                }
                break;
                
                case 2:													//True color
                    switch (gPng_Info.hdr.bitDepth)
                    {
                    case 8:
                        gPng_Info.curLine8[gPng_Info.inLineCount+gPng_Info.inPixelCount] = dat;
                        gPng_Info.inPixelCount++;
                        if (gPng_Info.inPixelCount == 3)
                        {
                            Filter8(gPng_Info.curLine8, gPng_Info.prvLine8, gPng_Info.x,gPng_Info.y, 3, gPng_Info.filter);
                            gPng_Info.rgba[gPng_Info.index] = gPng_Info.curLine8[gPng_Info.inLineCount];
                            gPng_Info.rgba[gPng_Info.index+1] = gPng_Info.curLine8[gPng_Info.inLineCount+1];
                            gPng_Info.rgba[gPng_Info.index+2] = gPng_Info.curLine8[gPng_Info.inLineCount+2];
                            
                            if (gPng_Info.curLine8[gPng_Info.inLineCount] == gPng_Info.trns.col[0] && 
                                    gPng_Info.curLine8[gPng_Info.inLineCount+1] == gPng_Info.trns.col[1] && 
                                    gPng_Info.curLine8[gPng_Info.inLineCount+2] == gPng_Info.trns.col[2])
                            {
                                gPng_Info.rgba[gPng_Info.index+3] = 0;
                            }
                            else
                            {
                                gPng_Info.rgba[gPng_Info.index+3] = 255;
                            }
                            
                            gPng_Info.x++;
                            gPng_Info.index += 4;
                            gPng_Info.inLineCount += 3;
                            gPng_Info.inPixelCount = 0;
                        }
                        break;
                    case 16:
                        gPng_Info.curLine8[gPng_Info.inLineCount+gPng_Info.inPixelCount] = dat;
                        gPng_Info.inPixelCount++;
                        if (gPng_Info.inPixelCount == 6)
                        {
                            Filter8(gPng_Info.curLine8, gPng_Info.prvLine8, gPng_Info.x, gPng_Info.y, 6, gPng_Info.filter);
                            gPng_Info.rgba[gPng_Info.index] =gPng_Info. curLine8[gPng_Info.inLineCount];
                            gPng_Info.rgba[gPng_Info.index+1] = gPng_Info.curLine8[gPng_Info.inLineCount+2];
                            gPng_Info.rgba[gPng_Info.index+2] = gPng_Info.curLine8[gPng_Info.inLineCount+4];

                            gPng_Info.r = gPng_Info.curLine8[gPng_Info.inLineCount] * 256 + gPng_Info.curLine8[gPng_Info.inLineCount+1];
                            gPng_Info.g = gPng_Info.curLine8[gPng_Info.inLineCount+2] * 256 + gPng_Info.curLine8[gPng_Info.inLineCount+3];
                            gPng_Info.b = gPng_Info.curLine8[gPng_Info.inLineCount+4] * 256 + gPng_Info.curLine8[gPng_Info.inLineCount+5];
                            if (gPng_Info.r == gPng_Info.trns.col[0] && gPng_Info.g == gPng_Info.trns.col[1] && gPng_Info.b == gPng_Info.trns.col[2])
                            {
                                gPng_Info.rgba[gPng_Info.index+3] = 0;
                            }
                            else
                            {
                                gPng_Info.rgba[gPng_Info.index+3] = 255;
                            }
                            gPng_Info.x++;
                            gPng_Info.index += 4;
                            gPng_Info.inLineCount += 6;
                            gPng_Info.inPixelCount = 0;
                        }
                        break;
                    }
                    break;

                    case 3:													// Indexed color
                        switch (gPng_Info.hdr.bitDepth)
                        {
                        case 4:
                            gPng_Info.curLine8[gPng_Info.x/2] = dat;
                            Filter8(gPng_Info.curLine8, gPng_Info.prvLine8, gPng_Info.x/2, gPng_Info.y, 1, gPng_Info.filter);

                            for (i = 0; i<2 && gPng_Info.x < gPng_Info.wid; i++)
                            {
                                colIdx = (gPng_Info.curLine8[gPng_Info.x/2] >> ((1 - i) * 4))&0x0f;

                                if (colIdx < gPng_Info.plt.nEntry)
                                {
                                    gPng_Info.rgba[gPng_Info.index] = gPng_Info.plt.entry[colIdx*3];
                                    gPng_Info.rgba[gPng_Info.index+1] = gPng_Info.plt.entry[colIdx*3+1];
                                    gPng_Info.rgba[gPng_Info.index+2] = gPng_Info.plt.entry[colIdx*3+2];
                                    if (colIdx == gPng_Info.trns.col[0] || colIdx == gPng_Info.trns.col[1] || colIdx == gPng_Info.trns.col[2])
                                    {
                                        gPng_Info.rgba[gPng_Info.index+3] = 0;
                                    }
                                    else
                                    {
                                        gPng_Info.rgba[gPng_Info.index+3] = 255;
                                    }
                                }
                                gPng_Info.x++;
                                gPng_Info.index += 4;
                            }
                            break;
                            
                        case 8:
                            gPng_Info.curLine8[gPng_Info.x] = dat;
                            Filter8(gPng_Info.curLine8, gPng_Info.prvLine8, gPng_Info.x, gPng_Info.y, 1, gPng_Info.filter);
                            colIdx = gPng_Info.curLine8[gPng_Info.x];

                            if (colIdx < gPng_Info.plt.nEntry)
                            {
                                gPng_Info.rgba[gPng_Info.index] = gPng_Info.plt.entry[colIdx*3];
                                gPng_Info.rgba[gPng_Info.index+1] = gPng_Info.plt.entry[colIdx*3+1];
                                gPng_Info.rgba[gPng_Info.index+2] = gPng_Info.plt.entry[colIdx*3+2];
                                if (colIdx == gPng_Info.trns.col[0] || colIdx == gPng_Info.trns.col[1] || colIdx == gPng_Info.trns.col[2])
                                {
                                    gPng_Info.rgba[gPng_Info.index+3] = 0;
                                }
                                else
                                {
                                    gPng_Info.rgba[gPng_Info.index+3] = 255;
                                }
                            }
                            gPng_Info.x++;
                            gPng_Info.index += 4;
                            break;
                        }
                        break;

                        case 4:                                                   // Greyscale with alpha
                            switch(gPng_Info.hdr.bitDepth)
                            {
                            case 8:
                                gPng_Info.curLine8[gPng_Info.inLineCount + gPng_Info.inPixelCount] = dat;
                                gPng_Info.inPixelCount++;
                                if (gPng_Info.inPixelCount == 2)
                                {
                                    Filter8(gPng_Info.curLine8, gPng_Info.prvLine8, gPng_Info.x, gPng_Info.y, 2, gPng_Info.filter);
                                    gPng_Info.rgba[gPng_Info.index] = gPng_Info.curLine8[gPng_Info.inLineCount];
                                    gPng_Info.rgba[gPng_Info.index+1] = gPng_Info.curLine8[gPng_Info.inLineCount];
                                    gPng_Info.rgba[gPng_Info.index+2] = gPng_Info.curLine8[gPng_Info.inLineCount];
                                    gPng_Info.rgba[gPng_Info.index+3] = gPng_Info.curLine8[gPng_Info.inLineCount+1];
                                    gPng_Info.index += 4;
                                    gPng_Info.x++;
                                    gPng_Info.inLineCount += 2;
                                    gPng_Info.inPixelCount = 0;
                                }
                                break;
                            }
                            break;

                            case 6:                                         // Truecolor with alpha
                                switch(gPng_Info.hdr.bitDepth)
                                {
                                case 8:
                                    gPng_Info.curLine8[gPng_Info.inLineCount+gPng_Info.inPixelCount] = dat;
                                    gPng_Info.inPixelCount++;
                                    if (gPng_Info.inPixelCount == 4)
                                    {
                                        Filter8(gPng_Info.curLine8, gPng_Info.prvLine8,gPng_Info.x, gPng_Info.y, 4, gPng_Info.filter);
                                        gPng_Info.rgba[gPng_Info.index] = gPng_Info.curLine8[gPng_Info.inLineCount];
                                        gPng_Info.rgba[gPng_Info.index+1] = gPng_Info.curLine8[gPng_Info.inLineCount+1];
                                        gPng_Info.rgba[gPng_Info.index+2] = gPng_Info.curLine8[gPng_Info.inLineCount+2];
                                        gPng_Info.rgba[gPng_Info.index+3] = gPng_Info.curLine8[gPng_Info.inLineCount+3];
                                        gPng_Info.index += 4;
                                        gPng_Info.x++;
                                        gPng_Info.inLineCount += 4;
                                        gPng_Info.inPixelCount = 0;
                                    }
                                    break;
                                }
                                break;
            }  // switch(hdr.colorType)
            
            if (gPng_Info.x >= gPng_Info.wid)
            {
                gPng_Info.y++;
                gPng_Info.x = -1;
                ShiftTwoLineBuf();
            }

            return EFI_SUCCESS;

            case 1:	                                        // Interlace
                //   1 6 4 6 2 6 4 6
                //   7 7 7 7 7 7 7 7
                //   5 6 5 6 5 6 5 6
                //   7 7 7 7 7 7 7 7
                //   3 6 4 6 3 6 4 6
                //   7 7 7 7 7 7 7 7
                //   5 6 5 6 5 6 5 6
                //   7 7 7 7 7 7 7 7
                switch (gPng_Info.interlacePass)
                {
                case 1:
                    interlaceWid = (gPng_Info.wid + 7) / 8;
                    interlaceHei = (gPng_Info.hei + 7) / 8;
                    interlaceX = gPng_Info.x * 8;
                    interlaceY = gPng_Info.y * 8;
                    break;
                case 2:
                    interlaceWid = (gPng_Info.wid + 3) / 8;
                    interlaceHei = (gPng_Info.hei + 7) / 8;
                    interlaceX = 4 + gPng_Info.x * 8;
                    interlaceY = gPng_Info.y * 8;
                    break;
                case 3:
                    interlaceWid = (gPng_Info.wid + 3) / 4;
                    interlaceHei = (gPng_Info.hei + 3) / 8;
                    interlaceX = gPng_Info.x * 4;
                    interlaceY = 4 + gPng_Info.y * 8;
                    break;
                case 4:
                    interlaceWid = (gPng_Info.wid + 1) / 4;
                    interlaceHei = (gPng_Info.hei + 3) / 4;
                    interlaceX = 2 + gPng_Info.x * 4;
                    interlaceY = gPng_Info.y * 4;
                    break;
                case 5:
                    interlaceWid = (gPng_Info.wid + 1) / 2;
                    interlaceHei = (gPng_Info.hei + 1) / 4;
                    interlaceX = gPng_Info.x * 2;
                    interlaceY = 2 + gPng_Info.y * 4;
                    break;
                case 6:
                    interlaceWid = (gPng_Info.wid) / 2;
                    interlaceHei = (gPng_Info.hei + 1) / 2;
                    interlaceX = 1 + gPng_Info.x * 2;
                    interlaceY = gPng_Info.y * 2;
                    break;
                case 7:
                    interlaceWid = gPng_Info.wid;
                    interlaceHei = gPng_Info.hei / 2;
                    interlaceX = gPng_Info.x;
                    interlaceY = 1 + gPng_Info.y * 2;
                    break;
                default:
                    return EFI_UNSUPPORTED;
                } // switch(interlacePass)
    
                switch (gPng_Info.hdr.colorType)                // See PNG Specification for Colour types and values
                {
                case 0:                                 // Grayscale
                    switch (gPng_Info.hdr.bitDepth)
                    {
                    case 8:
                        gPng_Info.curLine8[gPng_Info.inLineCount] = dat;
                        Filter8(gPng_Info.curLine8, gPng_Info.prvLine8, gPng_Info.x, gPng_Info.y, 1, gPng_Info.filter);
    
                        gPng_Info.index = interlaceX * 4 + interlaceY * gPng_Info.wid * 4;
                        gPng_Info.rgba[gPng_Info.index] = gPng_Info.curLine8[gPng_Info.inLineCount];
                        gPng_Info.rgba[gPng_Info.index+1] = gPng_Info.curLine8[gPng_Info.inLineCount];
                        gPng_Info.rgba[gPng_Info.index+2] = gPng_Info.curLine8[gPng_Info.inLineCount];
    
                        if (gPng_Info.curLine8[gPng_Info.inLineCount] == gPng_Info.trns.col[0] || 
                           gPng_Info.curLine8[gPng_Info.inLineCount] == gPng_Info.trns.col[1] || 
                           gPng_Info.curLine8[gPng_Info.inLineCount] == gPng_Info.trns.col[2])
                        {
                            gPng_Info.rgba[gPng_Info.index+3] = 0;
                        }
                        else
                        {
                            gPng_Info.rgba[gPng_Info.index+3] = 255;
                        }
    
                        gPng_Info.x++;
                        gPng_Info.inLineCount++;
                        break;
                    }
                    break;
    
                case 2:													// True color
                    switch (gPng_Info.hdr.bitDepth)
                    {
                    case 8:
                        gPng_Info.curLine8[gPng_Info.inLineCount+gPng_Info.inPixelCount] = dat;
                        gPng_Info.inPixelCount++;
                        if (gPng_Info.inPixelCount == 3)
                        {
                            Filter8(gPng_Info.curLine8, gPng_Info.prvLine8, gPng_Info.x, gPng_Info.y, 3, gPng_Info.filter);
    
                            gPng_Info.index = interlaceX * 4 + interlaceY * gPng_Info.wid * 4;
                            gPng_Info.rgba[gPng_Info.index] = gPng_Info.curLine8[gPng_Info.inLineCount];
                            gPng_Info.rgba[gPng_Info.index+1] = gPng_Info.curLine8[gPng_Info.inLineCount+1];
                            gPng_Info.rgba[gPng_Info.index+2] = gPng_Info.curLine8[gPng_Info.inLineCount+2];
    
                            if ( gPng_Info.curLine8[ gPng_Info.inLineCount] ==  gPng_Info.trns.col[0] && 
                                gPng_Info.curLine8[ gPng_Info.inLineCount+1] ==  gPng_Info.trns.col[1] && 
                                gPng_Info.curLine8[ gPng_Info.inLineCount+2] ==  gPng_Info.trns.col[2])
                            {
                                 gPng_Info.rgba[ gPng_Info.index+3] = 0;
                            }
                            else
                            {
                                 gPng_Info.rgba[ gPng_Info.index+3] = 255;
                            }
                            
                             gPng_Info.x++;
                             gPng_Info.inLineCount += 3;
                             gPng_Info.inPixelCount = 0;
                        }
                        break;
    
                    case 16:
                        gPng_Info.curLine8[gPng_Info.inLineCount+gPng_Info.inPixelCount] = dat;
                        gPng_Info.inPixelCount++;
                        if (gPng_Info.inPixelCount == 6)
                        {
                            Filter8(gPng_Info.curLine8, gPng_Info.prvLine8, gPng_Info.x, gPng_Info.y, 6, gPng_Info.filter);
                            gPng_Info.index = interlaceX * 4 + interlaceY * gPng_Info.wid * 4;
                            gPng_Info.rgba[gPng_Info.index] = gPng_Info.curLine8[gPng_Info.inLineCount];
                            gPng_Info.rgba[gPng_Info.index+1] = gPng_Info.curLine8[gPng_Info.inLineCount+2];
                            gPng_Info.rgba[gPng_Info.index+2] = gPng_Info.curLine8[gPng_Info.inLineCount+4];
    
                            gPng_Info.r = gPng_Info.curLine8[gPng_Info.inLineCount] * 256 + gPng_Info.curLine8[gPng_Info.inLineCount+1];
                            gPng_Info.g = gPng_Info.curLine8[gPng_Info.inLineCount+2] * 256 + gPng_Info.curLine8[gPng_Info.inLineCount+3];
                            gPng_Info.b = gPng_Info.curLine8[gPng_Info.inLineCount+4] * 256 + gPng_Info.curLine8[gPng_Info.inLineCount+5];
    
                            if(gPng_Info.r==gPng_Info.trns.col[0] && gPng_Info.g==gPng_Info.trns.col[1] && gPng_Info.b==gPng_Info.trns.col[2])
                        {
                            gPng_Info.rgba[gPng_Info.index+3] = 0;
                        }
                        else
                        {
                            gPng_Info.rgba[gPng_Info.index+3] = 255;
                        }

                            gPng_Info.x++;
                            gPng_Info.inLineCount += 6;
                            gPng_Info.inPixelCount = 0;
                        }
                        break;
                    }
                    break;

                    case 3:															// Indexed color
                        switch (gPng_Info.hdr.bitDepth)
                        {
                        case 8:
                            gPng_Info.curLine8[gPng_Info.inLineCount] = dat;
                            Filter8(gPng_Info.curLine8, gPng_Info.prvLine8, gPng_Info.x, gPng_Info.y, 1, gPng_Info.filter);

                            gPng_Info.index = interlaceX * 4 + interlaceY *gPng_Info.wid * 4;
                            colIdx = gPng_Info.curLine8[gPng_Info.inLineCount];
                            if (colIdx < gPng_Info.plt.nEntry)
                            {
                                gPng_Info.rgba[gPng_Info.index] = gPng_Info.plt.entry[colIdx*3];
                                gPng_Info.rgba[gPng_Info.index+1] = gPng_Info.plt.entry[colIdx*3+1];
                                gPng_Info.rgba[gPng_Info.index+2] = gPng_Info.plt.entry[colIdx*3+2];
                                if (colIdx == gPng_Info.trns.col[0] || colIdx == gPng_Info.trns.col[1] || colIdx == gPng_Info.trns.col[2])
                                {
                                    gPng_Info.rgba[gPng_Info.index+3] = 0;
                                }
                                else
                                {
                                    gPng_Info.rgba[gPng_Info.index+3] = 255;
                                }
                            }

                            gPng_Info.x++;
                            gPng_Info.inLineCount++;
                            break;
                        }
                        break;

                        case 4:													// Greyscale with alpha
                            switch (gPng_Info.hdr.bitDepth)
                            {
                case 8:
                    gPng_Info.curLine8[gPng_Info.inLineCount+gPng_Info.inPixelCount] = dat;
                    gPng_Info.inPixelCount++;
                    if (gPng_Info.inPixelCount == 2)
                    {
                        Filter8(gPng_Info.curLine8, gPng_Info.prvLine8, gPng_Info.x, gPng_Info.y, 2, gPng_Info.filter);

                        gPng_Info.index = interlaceX * 4 + interlaceY * gPng_Info.wid * 4;
                        gPng_Info.rgba[gPng_Info.index] = gPng_Info.curLine8[gPng_Info.inLineCount];
                        gPng_Info.rgba[gPng_Info.index+1] = gPng_Info.curLine8[gPng_Info.inLineCount];
                        gPng_Info.rgba[gPng_Info.index+2] = gPng_Info.curLine8[gPng_Info.inLineCount];
                        gPng_Info.rgba[gPng_Info.index+3] = gPng_Info.curLine8[gPng_Info.inLineCount+1];

                        gPng_Info.x++;
                        gPng_Info.inLineCount += 2;
                        gPng_Info.inPixelCount = 0;
                    }
                    break;
                            }
                            break;

                            case 6:														// Truecolor with alpha
                                switch (gPng_Info.hdr.bitDepth)
                                {
                                case 8:
                                    gPng_Info.curLine8[gPng_Info.inLineCount+gPng_Info.inPixelCount] = dat;
                                    gPng_Info.inPixelCount++;
                                    if (gPng_Info.inPixelCount == 4)
                                    {
                                        Filter8(gPng_Info.curLine8, gPng_Info.prvLine8, gPng_Info.x, gPng_Info.y, 4, gPng_Info.filter);

                                        gPng_Info.index = interlaceX * 4 + interlaceY * gPng_Info.wid * 4;
                                        gPng_Info.rgba[gPng_Info.index] = gPng_Info.curLine8[gPng_Info.inLineCount];
                                        gPng_Info.rgba[gPng_Info.index+1] = gPng_Info.curLine8[gPng_Info.inLineCount+1];
                                        gPng_Info.rgba[gPng_Info.index+2] = gPng_Info.curLine8[gPng_Info.inLineCount+2];
                                        gPng_Info.rgba[gPng_Info.index+3] = gPng_Info.curLine8[gPng_Info.inLineCount+3];

                                        gPng_Info.x++;
                                        gPng_Info.inLineCount += 4;
                                        gPng_Info.inPixelCount = 0;
                       }
                                    break;
                                }
                                break;
                } // switch(hdr.colorType)

                if (gPng_Info.x >= (INT32)interlaceWid)
                {
                    gPng_Info.y++;
                    gPng_Info.x = -1;
                    ShiftTwoLineBuf();
                    if (gPng_Info.y >= (INT32)interlaceHei)
                    {
                        gPng_Info.y = 0;
                        gPng_Info.interlacePass++;
                    }
                }

                return EFI_SUCCESS;
                default:
                    return EFI_UNSUPPORTED;
        }
    }
}
    
/**
    @internal
    Decode the PNG and store the output in RGB format
    
    @param PNGImage     Input png image
    @param PNGImageSize Size of input Png image
    @param **Blt        Blt buffer to store converted image     
    @param BltSize      Size of converted Blt buffer
    @param *PixelHeight Height of pixel converted image
    @param *PixelWidth  Width of pixel converted image
    
    @retval EFI_OUT_OF_RESOURCES  Failed to allocate buffer
    @retval EFI_ABORTED           Failed to decode the image to RGB format
    @retval EFI_SUCCESS           PNG image is decoded successfully
    @endinternal
 **/
EFI_STATUS ConvertPNGToUgaBlt ( 
    IN VOID *PNGImage, 
    IN UINT32 PNGImageSize, 
    IN OUT VOID **Blt, 
    IN OUT UINTN *BltSize, 
    OUT UINT32 *PixelHeight, 
    OUT UINT32 *PixelWidth 
)
{
    //PngImageDecoder pngDecoder;
    //pngDecoder.Initialize();
    EFI_STATUS Status = EFI_SUCCESS;
    UINT32 x,y;
    EFI_UGA_PIXEL *buf = (EFI_UGA_PIXEL *)NULL;
    UINT8 *tempRGBA = (UINT8 *)NULL;
    PNGImageSize = 0;
    Initialize();
    if (Decode((UINT8*)PNGImage, PNGImageSize) == EFI_SUCCESS)        //Decodes the PNG image to convert PNG image data to RGB format
    {
        *PixelHeight = gPng_Info.hei;
        *PixelWidth  = gPng_Info.wid;
        *BltSize = (*PixelHeight) * (*PixelWidth) * 4;

        Status = pBS->AllocatePool(EfiBootServicesData, \
                                    (*BltSize), \
                                    (VOID**)Blt);

        if (EFI_ERROR(Status)) {
            return Status;
        }
        pBS->SetMem((*Blt), (*BltSize), 0);
        
        buf = (EFI_UGA_PIXEL *)*Blt;
        
        for(y = 0; y < *PixelHeight; y++) {
            for(x = 0; x < *PixelWidth; x++) {
                
                if(x < (UINT32)gPng_Info.wid)
                {
                    tempRGBA = gPng_Info.rgba + (y * gPng_Info.wid + x) * 4;
                }
                else
                {
                    tempRGBA = gPng_Info.rgba + (y * gPng_Info.wid + gPng_Info.wid - 1) * 4;
                }
                
                buf->Blue = tempRGBA[2];
                buf->Green = tempRGBA[1];						//Stores the converted image data(RGB format)
                buf->Red = tempRGBA[0];
#if SOFTKBD_ALPHA_LAYERS_SUPPORT == 1
				buf->Reserved = 0xFF;
#endif
                buf++;
            }
        }
    } else {
        Status = EFI_ABORTED;
    }
    return Status;
}
/**@internal
    To get the Next Bit

    @param dat[]
    @param *bytePtr
    @param *bitPtr

    @retval Returned next bit of input data
   @endinternal
**/
UINT32 GetNextBit(const UINT8 dat[], UINT32 *bytePtr, UINT32 *bitPtr)
{
    UINT32 a;
    UINT32 b;
    a = dat[*bytePtr] & *bitPtr;
    *bitPtr <<= 1;
    if(*bitPtr >= 256)
    {
        *bitPtr = 1;
        (*bytePtr)++;
    }
    b = (a != 0 ? 1 : 0);
    return b;
}   

/**@internal
    To get the Next multiple Bits.

    @param dat[]
    @param *bytePtr
    @param *bitPtr
    @param n      - Number of bits to return

    @retval UINT32
   @endinternal
**/
UINT32 GetNextMultiBit(const UINT8 dat[], UINT32 *bytePtr, UINT32 *bitPtr, UINT32 n)
{
    UINT32 value,mask,i;
    value = 0;
    mask = 1;
    for(i = 0; i < n; i++)
    {
        if(GetNextBit(dat,bytePtr,bitPtr))
        {
            value |= mask;
        }
        mask <<= 1;
    }
    return value;
}
/**@internal
    To Get the correct Copy Length

    @param value
    @param dat[]
    @param &bytePtr
    @param &bitPtr

    @retval Return copy length of buffer
   @endinternal
**/
UINT32 GetCopyLength(UINT32 value, UINT8 dat[], UINT32 *bytePtr, UINT32 *bitPtr)
{
    UINT32 copyLength;
    UINT32 base,offset,extBits;

    if (value <= 264)
    {
        copyLength = 3 + (value - 257);
    }
    else if (value >= 285)
    {
        copyLength = 258;
    }
    else
    {
        extBits = 1 + (value-265) / 4;
        base = (8 << ((value-265) / 4)) + 3;
        offset = ((value-265) & 3) * (2 << ((value - 265) / 4));

        copyLength = GetNextMultiBit(dat, bytePtr, bitPtr, extBits);
        copyLength += base+offset;
    }

    return copyLength;
}

/**@internal
    To get the Backward Distance

    @param distCode
    @param dat[]
    @param &bytePtr
    @param &bitPtr

    @retval Return the backward distance 
  @endinternal
**/
UINT32 GetBackwardDistance
   (UINT32 distCode, UINT8 dat[], UINT32 *bytePtr, UINT32 *bitPtr)
{
    UINT32 backDist;
    UINT32 base, offset, extBits;

    if (distCode <= 3)
    {
        backDist = distCode + 1;
    }
    else
    {
        

        base = (4 << ((distCode - 4) / 2)) + 1;
        offset = (distCode&1) * (2 << ((distCode - 4) / 2));
        extBits = (distCode - 2) / 2;

        backDist = GetNextMultiBit(dat,bytePtr,bitPtr,extBits);
        backDist += base + offset;
    }

    return backDist;
}
/**@internal
    To make the fixed huffman code

    @param hLength[288]
    @param hCode[288]

    @retval VOID
   @endinternal
**/
void MakeFixedHuffmanCode(UINT32 *hLength, UINT32 *hCode)
{
    UINT32 i;
    for(i = 0; i <= 143; i++)
    {
        hLength[i] = 8;
        hCode[i] = 0x30+i;
    }
    for(i = 144; i <= 255; i++)
    {
        hLength[i] = 9;
        hCode[i] = 0x190 + (i-144);
    }
    for(i = 256; i <= 279; i++)
    {
        hLength[i] = 7;
        hCode[i] = i - 256;
    }
    for(i=280; i<=287; i++)
    {
        hLength[i] = 8;
        hCode[i] = 0xc0 + (i-280);
    }
}
/**@internal
    To make the Dynamic Huffman Code

    @param  hLength[]
    @param  hCode[]
    @param  nLng
    @param  lng[]

    @retval VOID
  @endinternal
**/
void MakeDynamicHuffmanCode(UINT32 hLength[], UINT32 hCode[], UINT32 nLng, UINT32 lng[])
{
    EFI_STATUS    Status;
    UINT32 i, maxLng, code, bits, n;
	UINT32 *bl_count = (UINT32 *)NULL;
	UINT32 *next_code = (UINT32 *)NULL;

    for(i = 0; i < nLng; i++)
    {
        hLength[i] = lng[i];
        hCode[i] = 0;
    }

    maxLng = 0;
    for(i = 0; i < nLng; i++)
    {
        if(maxLng < lng[i])
        {
            maxLng = lng[i];
        }
    }
    Status = pBS->AllocatePool(EfiBootServicesData, \
                                (maxLng+1)*sizeof(UINT32), \
                                (VOID**)&bl_count);
    
    if (EFI_ERROR(Status)) {
        return;
    }
    pBS->SetMem(bl_count, (maxLng+1)*sizeof(UINT32), 0); 

    Status = pBS->AllocatePool(EfiBootServicesData, \
                                (maxLng+1)*sizeof(UINT32), \
                               (VOID**)&next_code);

    if (EFI_ERROR(Status)) {
        pBS->FreePool(bl_count);
        return;
    }
    pBS->SetMem(next_code, (maxLng+1)*sizeof(UINT32), 0); 

    for(i = 0; i < maxLng+1; i++)
    {
        bl_count[i] = 0;
        next_code[i] = 0;
    }
    for(i = 0; i < nLng; i++)
    {
        bl_count[lng[i]]++;
    }
    code = 0;
    bl_count[0] = 0;
    for (bits = 1; bits <= maxLng; bits++)
    {
        code = (code + bl_count[bits-1]) << 1;
        next_code[bits] = code;
    }
    for (n = 0; n < nLng; n++)
    {
        UINT32 len;
        len = lng[n];
        if (len > 0)
        {
            hCode[n] = next_code[len]++;
        }
    }
    if (bl_count != NULL)
    {
        pBS->FreePool(bl_count);
    }
    if (next_code != NULL)
    {
        pBS->FreePool(next_code);
    }
}
    
/**@internal
    To create the huffman tree

    @param  n
    @param  hLength[]
    @param hCode[]

    @retval PngHuffmanTree	
   @endinternal
**/
PngHuffmanTree *MakeHuffmanTree(UINT32 n, UINT32 *hLength, UINT32 *hCode)
{
    EFI_STATUS   Status;
    UINT32 i, j, mask;
    PngHuffmanTree *root = (PngHuffmanTree *)NULL; 
    PngHuffmanTree *ptr = (PngHuffmanTree *)NULL;

    Status = pBS->AllocatePool(EfiBootServicesData, \
                                sizeof(PngHuffmanTree), \
                               (VOID**)&root);

    if (EFI_ERROR(Status)) {
        return (PngHuffmanTree *)NULL;
    }
    pBS->SetMem(root, sizeof(PngHuffmanTree), 0); 

    for (i = 0; i < n; i++)
    {
        if (hLength[i] > 0)
        {
            ptr = root;
            mask = (1<<(hLength[i]-1));
            for (j = 0; j < hLength[i]; j++)
            {
                if (hCode[i] & mask)
                {
                    if (ptr->one == NULL)
                    {
                        pBS->AllocatePool(EfiBootServicesData, \
                                sizeof(PngHuffmanTree), \
                                (VOID**)&ptr->one);
                        
                        pBS->SetMem(ptr->one, sizeof(PngHuffmanTree), 0); 
                    }
                    ptr = ptr->one;
                }
                else
                {
                    if (ptr->zero == NULL)
                    {
                        pBS->AllocatePool(EfiBootServicesData, \
                                sizeof(PngHuffmanTree), \
                                (VOID**)&ptr->zero);

                        pBS->SetMem(ptr->zero, sizeof(PngHuffmanTree), 0); 
                    }
                    ptr = ptr->zero;
                }
                mask >>= 1;
            }
            ptr->dat = i;
        }
    }

    return root;
}
/**@internal
    Deleting the created Trees

    @param PngHuffmanTree *node

    @retval VOID
  @endinternal
**/
void DeleteHuffmanTree(PngHuffmanTree *node)
{
    if (node != NULL)
    {
        DeleteHuffmanTree(node->zero);			//Delete the Huffman tree
        DeleteHuffmanTree(node->one);
        pBS->FreePool(node);
    }
}
/**@internal
    Decodeing the Dynamic Huffman Code

    @param &hLit
    @param &hDist
    @param &hCLen
    @param &hLengthLiteral
    @param *&hCodeLiteral
    @param *&hLengthDist
    @param *&hCodeDist
    @param hLengthBuf[322]
    @param hCodeBuf[322]
    @param dat[]
    @param &bytePtr
    @param &bitPtr

    @retval EFI_ABORTED HuffmanCode tree length is Null
    @retval EFI_SUCCESS Decoded the dynamic Huffman code
   @endinternal
**/
EFI_STATUS DecodeDynamicHuffmanCode
(       UINT32 *hLit, UINT32 *hDist, UINT32 *hCLen,
        UINT32 **hLengthLiteral, UINT32 **hCodeLiteral,
        UINT32 **hLengthDist, UINT32 **hCodeDist,
        UINT32 *hLengthBuf, UINT32 *hCodeBuf,
        const UINT8 dat[], UINT32 *bytePtr, UINT32 *bitPtr)
{
    UINT32 i;
    UINT32 nExtr=0;	
    PngHuffmanTree *lengthTree = (PngHuffmanTree *)NULL;
    PngHuffmanTree *lengthTreePtr = (PngHuffmanTree *)NULL;
    UINT32 value, copyLength;
    UINT32 codeLengthOrder[codeLengthLen] =
    {
            16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15
    };
    UINT32 codeLengthCode[codeLengthLen];
    UINT32 hLengthCode[codeLengthLen],hCodeCode[codeLengthLen];
    
    if(hLengthBuf == NULL) {
        return EFI_INVALID_PARAMETER;
    }
    
    if(hCodeBuf == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    *hLit = 0;
    *hDist = 0;
    *hCLen = 0;

    *hLit = GetNextMultiBit(dat, bytePtr, bitPtr, 5);
    *hDist = GetNextMultiBit(dat, bytePtr, bitPtr, 5);
    *hCLen = GetNextMultiBit(dat, bytePtr, bitPtr, 4);

    for (i = 0; i < codeLengthLen; i++)
    {
        codeLengthCode[i] = 0;
    }
    for (i = 0; i < *hCLen+4; i++)
    {
        codeLengthCode[codeLengthOrder[i]] = GetNextMultiBit(dat, bytePtr, bitPtr, 3);
    }
    
    MakeDynamicHuffmanCode(hLengthCode, hCodeCode, codeLengthLen, codeLengthCode);

    *hLengthLiteral = hLengthBuf;
    *hCodeLiteral = hCodeBuf;
    *hLengthDist = hLengthBuf + *hLit + 257;
    *hCodeDist = hCodeBuf+ *hLit + 257;

    
    lengthTree = MakeHuffmanTree(codeLengthLen, hLengthCode, hCodeCode);
    if (lengthTree == NULL) {
        return EFI_ABORTED;
    }

    lengthTreePtr = lengthTree;
    while (nExtr < *hLit + 257 + *hDist +1)
    {
        if (GetNextBit(dat, bytePtr, bitPtr))
        {
            if(lengthTreePtr->one){
                lengthTreePtr = lengthTreePtr->one;
            }
        }
        else
        {
            if(lengthTreePtr->zero){
                lengthTreePtr = lengthTreePtr->zero;
            }
        }
        if (lengthTreePtr->zero == NULL && lengthTreePtr->one == NULL)
        {
            
            value = lengthTreePtr->dat;
            
            if (value <= 15)
            {
                hLengthBuf[nExtr++] = value;
            }
            else if (value == 16)
            {
                copyLength = 3 + GetNextMultiBit(dat, bytePtr, bitPtr, 2);
                while (copyLength > 0)
                {
                    hLengthBuf[nExtr] = hLengthBuf[nExtr-1];
                    nExtr++;
                    copyLength--;
                }
            }
            else if (value == 17)
            {
                copyLength = 3 + GetNextMultiBit(dat, bytePtr, bitPtr, 3);
                while (copyLength > 0)
                {
                    hLengthBuf[nExtr++] = 0;
                    copyLength--;
                }
            }
            else if (value == 18)
            {
                copyLength = 11 + GetNextMultiBit(dat, bytePtr, bitPtr, 7);
                while (copyLength > 0)
                {
                    hLengthBuf[nExtr++] = 0;
                    copyLength--;
                }
            }
            
            lengthTreePtr = lengthTree;
        }
    }

    MakeDynamicHuffmanCode(*hLengthLiteral, *hCodeLiteral, *hLit+257, *hLengthLiteral);
    MakeDynamicHuffmanCode(*hLengthDist, *hCodeDist, *hDist+1, *hLengthDist);

    DeleteHuffmanTree(lengthTree);

    return EFI_SUCCESS;
}
/**@internal
    Used to Uncompress the Image data and to convert the RGB format.

    @param length
    @param dat[]

    @retval EFI_ABORTED   Failed to uncompress the image data
    @retval EFI_SUCCESS   Uncompress and image conversion to RGB format is success.
   @endinternal
**/
EFI_STATUS Uncompress(UINT32 length, UINT8 dat[])
{
	EFI_STATUS     Status;
    UINT32 windowUsed;
    UINT8 *windowBuf = (UINT8 *)NULL;
    UINT32 nByteExtracted;
    PngHuffmanTree *codeTree = (PngHuffmanTree *)NULL;
    PngHuffmanTree *codeTreePtr = (PngHuffmanTree *)NULL;
    PngHuffmanTree *distTree = (PngHuffmanTree *)NULL;
    PngHuffmanTree *distTreePtr = (PngHuffmanTree *)NULL;
    UINT32 bytePtr, bitPtr;
    UINT8 cmf, flg;
    UINT32 cm, cInfo, windowSize;
    UINT32 fDict;
    UINT32 *hLengthBuf = (UINT32 *)NULL;
    UINT32 *hCodeBuf = (UINT32 *)NULL;
    UINT32 *hLength = (UINT32 *)NULL;
    UINT32 *hCode = (UINT32 *)NULL;
    UINT32 value;
    UINT32 copyLength,distCode,backDist;
    INT32 i=0;
    
    bytePtr = 0;
    bitPtr = 1;
    nByteExtracted = 0;

    cmf = dat[bytePtr++];
    flg = dat[bytePtr++];

    cm = cmf&0x0f;
    if (cm != 8)
    {
        goto ERREND;
    }

    cInfo = (cmf&0xf0)>>4;
    windowSize = 1 << (cInfo + 8);
    Status = pBS->AllocatePool(EfiBootServicesData, 
                                windowSize, 
                               (VOID**)&windowBuf);

    if (EFI_ERROR(Status)) {
        return Status;
    }
    pBS->SetMem(windowBuf, windowSize, 0); 
    windowUsed = 0;

    fDict = (flg&32) >> 5;

    if (fDict != 0)
    {
        goto ERREND;
    }

    while (1)
    {
        UINT32 bFinal,bType;

        bFinal = GetNextBit(dat, &bytePtr, &bitPtr);
        bType = GetNextMultiBit(dat, &bytePtr, &bitPtr, 2);
        
        if (bytePtr >= length)
        {
            goto ERREND;
        }

        if (bType == 0) // No Compression
        {
            UINT32 len;
            if (bitPtr != 1) //Skip the current byte.
            {
                bitPtr = 1;
                bytePtr++;
            }
            if (bytePtr >= length)
            {
                goto ERREND;
            }

            len = dat[bytePtr] + dat[bytePtr + 1] * 256;
            bytePtr += 4; //Skip bytes for length(2 bytes) and 1's complement of length(2 bytes).
            
            for( i=0; i<(INT32)len; i++) //Feed the image data that is not compressed to output buffer.  
            {
                Output(dat[bytePtr+i]);
            }
            bytePtr += len;
        }
        else if (bType == 1 || bType == 2)
        {
            codeTree = (PngHuffmanTree *)NULL;

            if (bType == 1)
            {
                Status = pBS->AllocatePool(EfiBootServicesData, \
                                            (288 * sizeof(UINT32)), \
                                            (VOID**)&hLength);
                
                if(EFI_ERROR(Status)) {
                	goto ERREND;
                }
                pBS->SetMem(hLength, (288 * sizeof(UINT32)), 0); 
                Status = pBS->AllocatePool(EfiBootServicesData, \
                                            (288 * sizeof(UINT32)), \
                                            (VOID**)&hCode);
                if(EFI_ERROR(Status)) {
                    goto ERREND;
                }
                pBS->SetMem(hCode, (288 * sizeof(UINT32)), 0); 

                MakeFixedHuffmanCode(hLength, hCode);
                codeTree = MakeHuffmanTree(288, hLength, hCode);
                distTree = (PngHuffmanTree *)NULL;
                if (hLength != NULL) {											//Prefast issue fix - Exceeds stack size issue
                    pBS->FreePool(hLength);  
                }
                if (hCode != NULL) {
                    pBS->FreePool(hCode); 
                }
            }
            else
            {
                UINT32 hLit, hDist, hCLen;
                UINT32 *hLengthLiteral = NULL, *hCodeLiteral = NULL;
                UINT32 *hLengthDist = NULL, *hCodeDist = NULL;
                
                Status = pBS->AllocatePool(EfiBootServicesData, \
                                            (322 * sizeof(UINT32)), \
                                            (VOID**)&hLengthBuf);
                if(EFI_ERROR(Status)) {
                	goto ERREND;
                }
                pBS->SetMem(hLengthBuf, (322 * sizeof(UINT32)), 0); 
                
                Status = pBS->AllocatePool(EfiBootServicesData, \
                                            (322 * sizeof(UINT32)), \
                                            (VOID**)&hCodeBuf);
                if(EFI_ERROR(Status)) {
                	goto ERREND;
                }
                pBS->SetMem(hCodeBuf, (322 * sizeof(UINT32)), 0); 

                if (DecodeDynamicHuffmanCode
                        (&hLit, &hDist, &hCLen,
                                &hLengthLiteral, &hCodeLiteral, &hLengthDist, &hCodeDist, hLengthBuf, hCodeBuf,
                                dat, &bytePtr, &bitPtr)) {
                    goto ERREND;
                }

                codeTree = MakeHuffmanTree(hLit+257, hLengthLiteral, hCodeLiteral);
                if (codeTree == NULL) {
                    goto ERREND;
                }
                distTree = MakeHuffmanTree(hDist+1, hLengthDist, hCodeDist);
                if (distTree == NULL) {
                    goto ERREND;
                }
                if (hLengthBuf != NULL) {                           //Prefast issue fix - Exceeds stack size issue
                    pBS->FreePool(hLengthBuf);    
                }
                if (hCodeBuf != NULL) {
                    pBS->FreePool(hCodeBuf); 
                }
            }

            codeTreePtr = codeTree;
            if (codeTree != NULL)
            {
                while (1)
                {
                    if (GetNextBit(dat, &bytePtr, &bitPtr))
                    {
                        codeTreePtr = codeTreePtr->one;
                    }
                    else
                    {
                        codeTreePtr = codeTreePtr->zero;
                    }

                    if (codeTreePtr == NULL)
                    {
                        goto ERREND;
                    }

                    if (codeTreePtr->zero == NULL && codeTreePtr->one == NULL)
                    {
                        
                        value = codeTreePtr->dat;
                        if (value < 256)
                        {
                            windowBuf[windowUsed++] = (UINT8)value;
                            windowUsed &= (windowSize - 1);
                            if (Output((UINT8)value))
                            {
                                goto ERREND;
                            }
                            nByteExtracted++;
                        }
                        else if (value == 256)
                        {
                            break;
                        }
                        else if (value <= 285)
                        {
                            
                            copyLength = GetCopyLength(value, dat, &bytePtr, &bitPtr);

                            if (bType == 1)
                            {
                                distCode = 16 * GetNextBit(dat, &bytePtr, &bitPtr);  // 5 bits fixed
                                distCode += 8 * GetNextBit(dat, &bytePtr, &bitPtr);  // Reversed order
                                distCode += 4 * GetNextBit(dat, &bytePtr, &bitPtr);
                                distCode += 2 * GetNextBit(dat, &bytePtr, &bitPtr);
                                distCode += GetNextBit(dat, &bytePtr, &bitPtr);
                            }
                            else
                            {
                                distTreePtr = distTree;
                                while (distTreePtr->zero != NULL || distTreePtr->one != NULL)
                                {
                                    if (GetNextBit(dat,&bytePtr,&bitPtr))
                                    {
                                        if (distTreePtr->one)					//Fix for Fortify issue - Null Dereference
                                            distTreePtr = distTreePtr->one;
                                    }
                                    else
                                    {
                                        if (distTreePtr->zero)					//Fix for Fortify issue - Null Dereference
                                            distTreePtr = distTreePtr->zero;
                                    }
                                }
                                distCode = distTreePtr->dat;
                            }
                            backDist = GetBackwardDistance(distCode,dat,&bytePtr,&bitPtr);

                            
                            for(i=0; i < (INT32)copyLength; i++)
                            {
                                UINT8 data;
                                data = windowBuf[(windowUsed-backDist)&(windowSize-1)];
                                if (Output(data))
                                {
                                    goto ERREND;
                                }
                                nByteExtracted++;
                                windowBuf[windowUsed++] = data;
                                windowUsed &= (windowSize-1);
                            }
                        }
                        
                        codeTreePtr = codeTree;
                    }
                    
                    if (length <= bytePtr)
                    {
                        goto ERREND;
                    }
                }
            }


            DeleteHuffmanTree(codeTree);
            DeleteHuffmanTree(distTree);
            codeTree = (PngHuffmanTree *)NULL;
            distTree = (PngHuffmanTree *)NULL;
        }
        else
        {
            goto ERREND;
        }

        
        if (bFinal != 0)
        {
            break;
        }
    }
    pBS->FreePool(windowBuf);
    windowBuf = (UINT8 *)NULL;

    return EFI_SUCCESS;

ERREND:
    if (windowBuf != NULL)
    {
        pBS->FreePool(windowBuf);
    }
    if (codeTree != NULL)
    {
        DeleteHuffmanTree(codeTree);
        codeTree = (PngHuffmanTree *)NULL;
    }
    if (distTree != NULL)
    {
        DeleteHuffmanTree(distTree);
        distTree = (PngHuffmanTree *)NULL;
    }
    if (hLength != NULL) {
        pBS->FreePool(hLength);//Prefast issue fix - Exceeds stack size issue
    }
    if (hCode != NULL) {
        pBS->FreePool(hCode);
    }
    if (hLengthBuf != NULL) {
        pBS->FreePool(hLengthBuf);
    }
    if (hCodeBuf != NULL) {
        pBS->FreePool(hCodeBuf);
    }
    return EFI_ABORTED;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
