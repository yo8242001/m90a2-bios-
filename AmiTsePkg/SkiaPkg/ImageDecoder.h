//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2014, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
// $Archive: /Alaska/BIN/Modules/AMITSE2_0/AMITSE/Include/Protocol/AMIPostMgr.h $
//
// $Author: Blaines $
//
// $Revision: 9 $
//
// $Date: 11/10/11 7:17p $
//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:		ImageDecoder.h
//
// Description:	ESA Image Decoder protocol related code
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#ifndef _IMAGE_DECOEDR_H_
#define	_IMAGE_DECOEDR_H_

#define ESA_IMAGE_DECODER_PROTOCOL_GUID \
   { 0x8A92B2E2, 0x56D7, 0x4ADC, {0x0B, 0x9B, 0x1C, 0x2C, 0xA2, 0x71, 0x9E, 0xFF }}

typedef enum _IMAGE_TYPE {
    IMAGE_TYPE_JPEG,
    IMAGE_TYPE_GIF,
    IMAGE_TYPE_PCX,
    IMAGE_TYPE_BMP,
    IMAGE_TYPE_PNG,
    IMAGE_TYPE_UNSUPPORTED
} IMAGE_TYPE;

typedef 
EFI_STATUS 
(EFIAPI * ESA_IMAGE_TYPE) (
    IN UINT8 *ImageData,	// Raw data read from the image 
    OUT IMAGE_TYPE *ImageType
);

typedef 
EFI_STATUS 
(EFIAPI * ESA_IMAGE_DECODER) (
    IN IMAGE_TYPE ImageType,	//e.g. PNG, BMP, PCX, GIF, JPEG
    IN VOID *ImageData, 	//Raw data read from the image
    IN UINTN ImageDataSize, //Raw data size
    IN OUT VOID **BltBuffer, 	//Converted BltBuffer from the image raw data
    IN OUT UINTN *BltBufferSize, //BltBuffer size
    OUT UINTN *PixelHeight, 
    OUT UINTN *PixelWidth
);

typedef struct _ESA_IMAGE_DECODER_PROTOCOL {
	ESA_IMAGE_TYPE GetImageType;
	ESA_IMAGE_DECODER ImageDecoder;
} ESA_IMAGE_DECODER_PROTOCOL;

extern EFI_GUID gEsaImageDecoderProtocolGuid;

#endif /* _IMAGE_DECOEDR_H_ */

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**     5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

