//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AssetQrCodeHelper.c

**/
#include <AssetQrCode.h>
#include "LogoBinData.h"

#define ASSET_TAG_INDEX 7

EFI_GRAPHICS_OUTPUT_PROTOCOL   *gGop = NULL;

SMBIOS_TABLE_TYPE0      *gSmbiosType0 = NULL;
SMBIOS_TABLE_TYPE1      *gSmbiosType1 = NULL;
SMBIOS_TABLE_TYPE2      *gSmbiosType2 = NULL;
SMBIOS_TABLE_TYPE3      *gSmbiosType3 = NULL;
SMBIOS_TABLE_TYPE4      *gSmbiosType4 = NULL;
SMBIOS_TABLE_TYPE19     *gSmbiosType19 = NULL;


CHAR8   *gQrStringPtr = NULL;
CHAR16  *gAttributeStr[] = { L"Product Name:",
                             L"Manufacturer:",
                             L"BIOS Version:",
                             L"BIOS Date:",
                             L"Embedded Controller Version:",
                             L"Machine Type Model:",
                             L"System-unit serial number:",
                             L"System board serial number:",
                             L"Asset Tag:",
                             L"CPU Type:",
                             L"CPU Speed:",
                             L"Installed Memory:",
                             L"UUID:" };

/**
  @internal
  
    Sets GOP mode

    @param  ResX
    @param  ResY

    @retval EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
SetGopMode(
    IN UINT32   ResX,
    IN UINT32   ResY
)
{
    EFI_STATUS                              Status;
    UINT32                                  Index;
    UINTN                                   SizeOfInfo;
    EFI_GRAPHICS_OUTPUT_MODE_INFORMATION    *ModeInfo = NULL;
    
    Status = gBS->LocateProtocol( &gEfiGraphicsOutputProtocolGuid,
                                  NULL,
                                  &gGop );
    if(EFI_ERROR(Status)) {
        DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] Locate Graphics Output Protocol - %r\n", Status));
        return Status;
    }
    
    // Check whether 1024 x 768 supported.
    for(Index=0; Index < gGop->Mode->MaxMode; Index++) {
        Status = gGop->QueryMode(gGop, Index, &SizeOfInfo, &ModeInfo);
        if(EFI_ERROR(Status) || !SizeOfInfo) {
            continue;
        }
        
        if((ModeInfo->HorizontalResolution == ResX) &&
           (ModeInfo->VerticalResolution == ResY)) {
            return gGop->SetMode(gGop, Index);
        }
    }
    
    DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] Resolution %d x %d is not supported\n", ResX,ResY));
    return EFI_NOT_FOUND;
}

/**
  @internal
  
    Reads SMBIOS string based on String number

    @param  Record
    @param  StringNumber

    @retval CHAR8*
    
  @endinternal
**/
CHAR8*
GetSmbiosString (
    IN  SMBIOS_STRUCTURE     *Record,
    IN  UINT16               StringNumber
)
{
    UINT16  Index;
    CHAR8   *String;
    
    if(Record == NULL) {
        return NULL;
    }
    
    // Skip formatted section
    String = (CHAR8 *)Record + Record->Length;
    
    // Check string in unformated section
    for (Index = 1; Index <= StringNumber; Index++) {
        if (StringNumber == Index) {
            return String;
        }
        
        // Move to next String
        for (; *String != 0; String++);
        
        String++;
        
        if (*String == 0) {
            // If double NULL then reached end of SMBIOS table
            return NULL;
        }
    }
    
    return NULL;
}

/**
  @internal
  
    Locates requested SMBIOS table

    @param  Type
    @param  Record

    @retval EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
LocateSmbiosTable(
    IN  EFI_SMBIOS_TYPE     Type,
    OUT VOID                **Record
)
{
    EFI_STATUS                     Status;
    EFI_SMBIOS_HANDLE              SmbiosHandle;
    static EFI_SMBIOS_PROTOCOL     *Smbios = NULL;
    
    if(Smbios == NULL) {
        Status = gBS->LocateProtocol(&gEfiSmbiosProtocolGuid, NULL, &Smbios);
        if(EFI_ERROR(Status)) {
            DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] Locate SMBIOS Protocol - %r\n", Status));
            return Status;
        }
    }
    
    SmbiosHandle = SMBIOS_HANDLE_PI_RESERVED;
    Status = Smbios->GetNext( Smbios, 
                              &SmbiosHandle, 
                              &Type, 
                              (EFI_SMBIOS_TABLE_HEADER**)Record, 
                              NULL );
    DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] LocateSmbiosTable Type %d - %r\n", Type, Status));
    return Status;
}

/**
  @internal
  
    Displays string in given co-ordinates

    @param  String
    @param  FgColour
    @param  BgColour
    @param  StartX
    @param  StartY

    @retval EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
PrintString(
    CHAR16                          *String,
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *FgColour,
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *BgColour,
    UINTN                            StartX,
    UINTN                            StartY
)
{
    EFI_STATUS                    Status;
    EFI_FONT_DISPLAY_INFO         FontDisplayInfo;
    EFI_IMAGE_OUTPUT              *Blt = NULL;
    static EFI_HII_FONT_PROTOCOL  *HiiFont = NULL;
    
    if(gGop == NULL) {
        return EFI_NOT_FOUND;
    }
    
    if(HiiFont == NULL) {
        Status = gBS->LocateProtocol( &gEfiHiiFontProtocolGuid,
                                       NULL,
                                      &HiiFont );
        if(EFI_ERROR(Status)) {
            DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] Locate HiiFont Protocol - %r\n", Status));
            return Status;
        }
    }
    
    ZeroMem (&FontDisplayInfo, sizeof(FontDisplayInfo));
    
    // Select System Font to display the string
    FontDisplayInfo.FontInfoMask = EFI_FONT_INFO_SYS_FONT;
    CopyMem(&FontDisplayInfo.ForegroundColor, FgColour, sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
    CopyMem(&FontDisplayInfo.BackgroundColor, BgColour, sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
    
    Blt = AllocateZeroPool (sizeof (EFI_IMAGE_OUTPUT));
    if(Blt == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }
    
    Blt->Width = gGop->Mode->Info->HorizontalResolution;
    Blt->Height = gGop->Mode->Info->VerticalResolution;
    Blt->Image.Screen = gGop;
    
    Status = HiiFont->StringToImage ( 
                         HiiFont,
                         EFI_HII_IGNORE_IF_NO_GLYPH | EFI_HII_OUT_FLAG_CLIP |
                         EFI_HII_OUT_FLAG_CLIP_CLEAN_X | EFI_HII_OUT_FLAG_CLIP_CLEAN_Y |
                         EFI_HII_IGNORE_LINE_BREAK | EFI_HII_DIRECT_TO_SCREEN,
                         String,
                         &FontDisplayInfo,
                         &Blt,
                         StartX,
                         StartY,
                         NULL,
                         NULL,
                         NULL );
                         
    FreePool(Blt);
    DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] PrintString: %s - %r\n", String,Status));
    return Status;
}

/**
  @internal
  
    Draws line based on co-ordinates

    @param  StartX
    @param  StopX
    @param  StartY
    @param  StopY

    @retval EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
DrawLine(
    IN UINTN   StartX,
    IN UINTN   StopX,
    IN UINTN   StartY,
    IN UINTN   StopY
)
{
    EFI_STATUS                     Status;
    UINTN                          Column;
    UINTN                          Row;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL  LineColour = LINE_COLOUR;
    
    if(gGop == NULL) {
        return EFI_NOT_FOUND;
    }
    
    for(Row = StartY; Row < StopY; Row++) {
        for(Column = StartX; Column < StopX; Column++) {
            
            Status = gGop->Blt ( gGop,
                                 &LineColour,
                                 EfiBltBufferToVideo,
                                 0,
                                 0,
                                 Column,
                                 Row,
                                 1,
                                 1,
                                 0 );
            if (EFI_ERROR (Status)) {
                return Status;
            }
        }
    }
    
    return Status;
}

/**
  @internal
  
    Converts BMP image to BLT and displays it using GOP protocol

    @param  ImageBuffer
    @param  ImageSize
    @param  StartX
    @param  StartY

    @retval EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
DisplayImage(
    IN UINT8   *ImageBuffer,
    IN UINTN   ImageSize,
    IN UINTN   StartX,
    IN UINTN   StartY
)
{
    EFI_STATUS                     Status;
    UINTN                          BltSize;
    UINTN                          Height;
    UINTN                          Width;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL  *Blt = NULL;
    
    if(gGop == NULL) {
        return EFI_NOT_FOUND;
    }
    
    Status = TranslateBmpToGopBlt ( ImageBuffer,
                                    ImageSize,
                                    &Blt,
                                    &BltSize,
                                    &Height,
                                    &Width );
    if (EFI_ERROR (Status)) {
        DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] TranslateBmpToGopBlt - %r\n", Status));
        return Status;
    }
    
    Status = gGop->Blt ( gGop,
                         Blt,
                         EfiBltBufferToVideo,
                         0,
                         0,
                         StartX,
                         StartY,
                         Width,
                         Height,
                         0 );
    FreePool(Blt);
    DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] DisplayImage - %r\n", Status));
    return Status;
}

/**
  @internal
  
    Displays logo based on Manufacturer attribute value

    @param  IsLenovoLogo

    @retval EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
DisplayLogo(
    IN BOOLEAN IsLenovoLogo
)
{
    EFI_STATUS   Status;
    
    if(IsLenovoLogo) {
        // Display Lenovo logo
        Status = DisplayImage( LenovoLogoData, 
                               sizeof(LenovoLogoData), 
                               LOGO_START_X, 
                               LOGO_START_Y );
    } else {
        // Display NEC logo
        Status = DisplayImage( NecLogoData, 
                               sizeof(NecLogoData), 
                               LOGO_START_X, 
                               LOGO_START_Y );
    }
    
    return Status;
}

/**
  @internal
  
    Prepare background to display asset information

    @param  None

    @retval EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
DrawBackground()
{
    EFI_STATUS                     Status;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL  WhiteColour = WHITE_COLOUR;
    
    if(gGop == NULL) {
        return EFI_NOT_FOUND;
    }
    
    // Fill Background with white colour
    Status = gGop->Blt( gGop,
                        &WhiteColour,
                        EfiBltVideoFill,
                        0,
                        0,
                        0,
                        0,
                        gGop->Mode->Info->HorizontalResolution,
                        gGop->Mode->Info->VerticalResolution,
                        0 );
    if(EFI_ERROR(Status)) {
    	DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] Draw white Background- %r\n", Status));
        return Status;
    }
    
    // Draws Horizontal Line
    Status = DrawLine( HORIZONTAL_LINE_START_X, 
                       HORIZONTAL_LINE_STOP_X, 
                       HORIZONTAL_LINE_START_Y,
                       HORIZONTAL_LINE_STOP_Y );  
    if (EFI_ERROR (Status)) {
    	DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] Draw Horizontal Line- %r\n", Status));
        return Status;
    }
    
    // Draws Vertical Line
    Status = DrawLine( VERTICAL_LINE_START_X, 
                       VERTICAL_LINE_STOP_X, 
                       VERTICAL_LINE_START_Y, 
                       VERTICAL_LINE_STOP_Y );
    if (EFI_ERROR (Status)) {
    	DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] Draw Vertical Line- %r\n", Status));
        return Status;
    }
    
    Status = DisplayImage( TitleImageData, 
                           sizeof(TitleImageData), 
                           TITLE_START_X, 
                           TITLE_START_Y );
    if (EFI_ERROR (Status)) {
        return Status;
    }
    
    Status = DisplayImage( RestartMsgData, 
                           sizeof(RestartMsgData), 
                           RESTART_MSG_START_X, 
                           RESTART_MSG_START_Y );
    if (EFI_ERROR (Status)) {
        return Status;
    }
    
    Status = DisplayImage( QrScanImgData, 
                           sizeof(QrScanImgData), 
                           QR_SCAN_MSG_START_X, 
                           QR_SCAN_MSG_START_Y );
    return Status;
}

/**
  @internal
  
    Converts QR code data to BMP image and displays it

    @param  QrCode

    @retval EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
DisplayQrCode(
    IN QR_CODE    *QrCode
)
{
    EFI_STATUS                     Status;
    BMP_IMAGE_HEADER               BmpHeader;
    UINT32                         BytesPerLine;
    UINT32                         QrRgbDataSize;
    UINT32                         PaddingBytes;
    UINT8                          ScaleFactor, l, n;
    UINT8                          *RgbData = NULL;
    UINT8                          *FlipQrData = NULL;
    UINT8                          *SourceData = NULL;
    UINT8                          *DestinationData  = NULL;
    UINT32                         Column, Row;
    UINT8                          *BmpImage = NULL;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL  BlackColour = BLACK_COLOUR;
    UINT32                         QrcodeHeightWith;
    
    DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] DisplayQrCode Start!\n"));
    
    if(QrCode == NULL) {
        return EFI_INVALID_PARAMETER;
    }
#if QR_CODE_VERSION != 0
    QrcodeHeightWith = QR_CODE_WIDTH;
    // Each QR code version has its own width. Refer QR_CODE_DATA_WIDTH macro
    // If re-scale width is not multiple of QR code width, modify it based on width QR code generator return.
    if( (QrcodeHeightWith % QrCode->Width)
        ||(QrcodeHeightWith > (HORIZONTAL_RESOLUTION - QR_CODE_START_X)) ) {
        QrcodeHeightWith = QrCode->Width * 2;
        DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] Re-scale width %d\n",QrcodeHeightWith));
    }
#else
    QrcodeHeightWith =  QrCode->Width * 2;
#endif    
    
    
    FlipQrData = AllocatePool(QrCode->Width * QrCode->Width);
    if(FlipQrData == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }
    
    // QrCodeLib returns vertically flipped QR code data.
    // So, flip QR Code data vertically to make it straight
    for (Row = 0; Row < QrCode->Width; Row++) {
        for (Column = 0; Column < QrCode->Width; Column++) {
            FlipQrData[(QrCode->Width - Row - 1) * QrCode->Width + Column] = QrCode->Data[Row * QrCode->Width + Column];
        }
    }

    // ScaleFactor will say one pixel in QR code data to be represented as 
    // how many (pixels x pixels) in BMP image
    ScaleFactor = QrcodeHeightWith / QrCode->Width;
    
    // Bytes Per Line(row) should be multiple of four in BMP image.
    // If it is not multiple of four, then add padding bytes in every row to make it multiple of four.
    BytesPerLine = QrCode->Width * ScaleFactor * 3;
    PaddingBytes = (4 - BytesPerLine % 4) % 4; 
    
    // Total size of BMP image data (i.e without BMP header)
    QrRgbDataSize = BytesPerLine * QrCode->Width * ScaleFactor + (PaddingBytes * QrcodeHeightWith);
    
    RgbData = AllocatePool(QrRgbDataSize);
    if(RgbData == NULL) {
        FreePool(FlipQrData);
        return EFI_OUT_OF_RESOURCES;
    }
    
    // Fill white color in all pixels
    SetMem(RgbData, QrRgbDataSize, 0xFF);
    
    // Re-scale the QR code data as per ScaleFactor
    DestinationData = RgbData;
    for (Row = 0; Row < QrCode->Width; Row++) {
        for (l = 0; l < ScaleFactor; l++) {
            
            SourceData = FlipQrData + QrCode->Width * Row;
            for (Column = 0; Column < QrCode->Width; Column++) {
                
                if (*SourceData & BIT0) { // Black Pixel
                    for (n = 0; n < ScaleFactor; n++) {
                        CopyMem(DestinationData, &BlackColour, 3);
                        DestinationData += 3;
                    }
                } else {
                    // As already white filled, skip white pixel
                    DestinationData += 3 * ScaleFactor;
                }
                
                SourceData++;
            }
            
            if(PaddingBytes) {
                // Set Padding bytes to zero
                SetMem(DestinationData, PaddingBytes, 0);
                DestinationData += PaddingBytes;
            }
        }
    }
    
    FreePool(FlipQrData);
    
    // Prepare BMP image
    ZeroMem(&BmpHeader, sizeof(BmpHeader));
    BmpHeader.CharB = 'B';
    BmpHeader.CharM = 'M';
    BmpHeader.Size = sizeof(BMP_IMAGE_HEADER) + QrRgbDataSize;
    BmpHeader.ImageOffset = sizeof(BMP_IMAGE_HEADER);
    BmpHeader.HeaderSize = sizeof (BMP_IMAGE_HEADER) - OFFSET_OF (BMP_IMAGE_HEADER, HeaderSize);
    BmpHeader.PixelHeight = QrcodeHeightWith;
    BmpHeader.PixelWidth = QrcodeHeightWith;
    BmpHeader.Planes = 1;
    BmpHeader.BitPerPixel = 24;
    BmpHeader.CompressionType = 0;
    BmpHeader.ImageSize = QrRgbDataSize;
    
    BmpImage = AllocatePool(BmpHeader.Size);
    if(BmpImage == NULL) {
        FreePool(RgbData);
        return EFI_OUT_OF_RESOURCES;
    }
    
    CopyMem(BmpImage, &BmpHeader, sizeof(BmpHeader));
    CopyMem(BmpImage + sizeof(BmpHeader), RgbData, QrRgbDataSize);
    
    // Display QR Code
    Status = DisplayImage(BmpImage, BmpHeader.Size, QR_CODE_START_X, QR_CODE_START_Y);

    FreePool(RgbData);
    FreePool(BmpImage);
    
    DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] DisplayQrCode End!\n"));
    return Status;
}

/**
  @internal
  
    Displays asset information data

    @param  Record
    @param  StringNumber
    @param  NumStr
    @param  Index

    @retval None
    
  @endinternal
**/
VOID
DisplayAttributeString(
    IN  EFI_SMBIOS_TABLE_HEADER     *Record,
    IN  SMBIOS_TABLE_STRING         StringNumber,
    IN  CHAR8                       *NumStr,
    IN  UINT16                      Index
)
{
    EFI_STATUS                     Status;
    CHAR16                         UnicodeString[100];
    CHAR16                         *UnicodeStrPtr = NULL;
    CHAR16                         TempString[40];
    CHAR8                          AsciiString[100];
    UINTN                          StrLen;
    CHAR8                          *SmbiosString = NULL;
    CHAR8                          *NecString = "NEC";
    static INT16                   ExtraLine = 0;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL  BlackColour = BLACK_COLOUR;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL  WhiteColour = WHITE_COLOUR;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL  BlueColour = BLUE_COLOUR;
    CHAR8                          *DefaultString = "                         "; //its length is 20 now,maybe 25 later.
    UINTN                          SmbiosStringLength = CHASSIS_ASSET_DEFAULT_LENGTH;

    DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] DisplayAttributeString Index:%d Start\n",Index));
    
    // Display Attribute name
    PrintString( gAttributeStr[Index], 
                 &BlueColour, 
                 &WhiteColour, 
                 ATTR_NAME_START_X, 
                 ATTR_NAME_START_Y(Index + ExtraLine));
    
    if(NumStr == NULL) {
        // Read string from SMBIOS table using String Number
        SmbiosString = GetSmbiosString(Record, StringNumber);
    } else {
        SmbiosString = NumStr;
    }
    
    // If it is Manufacturer string, check for its value
    // If value is NEC, then display NEC logo instead of Lenovo logo
    if(Index == 1) {
        if(SmbiosString != NULL) {
            DisplayLogo((BOOLEAN)AsciiStrCmp(SmbiosString, NecString)); 
        } else {
            DisplayLogo(TRUE);
        }
    }
    
    // If Smbios string is valid then display
    if(SmbiosString != NULL) {

//EIP588954 [USI][Lenovo-AIO][M90a-2]After flash BIOS, "Asset Tag" BIOS item is not normal >>/*
#if defined(ASSET_TAG_INFORMATION_SUPPORT) && (ASSET_TAG_INFORMATION_SUPPORT == 1)
        // If No Asset Information that is SYS_CHASSIS_ASSET_TAG_NUM content , dont display this line
        if( Index == ASSET_TAG_INDEX )
        {         
            SmbiosStringLength = AsciiStrSize(SmbiosString)-1;
            if( (SmbiosStringLength == 20) && (!AsciiStrnCmp(SmbiosString,DefaultString,SmbiosStringLength)) )
            {
                ExtraLine--;
                return;
            }
        }
#endif
//EIP588954 [USI][Lenovo-AIO][M90a-2]After flash BIOS, "Asset Tag" BIOS item is not normal <</*
        
        // Convert SMBIOS table string to Unicode to display
        ZeroMem(UnicodeString, sizeof(UnicodeString));
        Status = AsciiStrToUnicodeStrS(SmbiosString, UnicodeString, sizeof(UnicodeString)/sizeof(CHAR16));
        if(EFI_ERROR(Status)) {
            return;
        }
        
        // If Attribute value exceeds 39 characters, then truncate remaining characters in next line
        StrLen = StrnLenS(UnicodeString, sizeof(UnicodeString)/sizeof(CHAR16));
        if(StrLen > ATTR_VALUE_MAX_CHAR_LEN) {
            ZeroMem(TempString, sizeof(TempString));
            CopyMem( TempString, 
                     UnicodeString, 
                     ATTR_VALUE_MAX_CHAR_LEN * sizeof(CHAR16) );
            TempString[ATTR_VALUE_MAX_CHAR_LEN] = 0;
            
            PrintString( TempString, 
                         &BlackColour, 
                         &WhiteColour, 
                         ATTR_VALUE_START_X, 
                         ATTR_NAME_START_Y(Index + ExtraLine) );
            ExtraLine++;
            
            CopyMem( TempString, 
                     &UnicodeString[ATTR_VALUE_MAX_CHAR_LEN], 
                     (StrLen - ATTR_VALUE_MAX_CHAR_LEN) * sizeof(CHAR16) );
            TempString[StrLen - ATTR_VALUE_MAX_CHAR_LEN] = 0;
            
            UnicodeStrPtr = TempString;
        } else {
            UnicodeStrPtr = UnicodeString;
        }
        
        // Print SMBIOS table string (value of attribute)
        PrintString( UnicodeStrPtr, 
                     &BlackColour, 
                     &WhiteColour, 
                     ATTR_VALUE_START_X, 
                     ATTR_NAME_START_Y(Index + ExtraLine) );
    }
      
    // Convert attribute name to ASCII to frame QR encode string
    ZeroMem(AsciiString, sizeof(AsciiString));
    Status = UnicodeStrToAsciiStrS(gAttributeStr[Index], AsciiString, sizeof(AsciiString));
    if(EFI_ERROR(Status)) {
        return;
    }
    
    // Copy Attribute name first
    StrLen = AsciiStrnLenS(AsciiString, sizeof(AsciiString));
    CopyMem(gQrStringPtr, AsciiString, StrLen);
    gQrStringPtr += StrLen;
    
    // In between attribute name and value, if space needed in QR code string,
    // uncomment below line
    //*gQrStringPtr++ = ' '; // Space
    
    // If Smbios string is valid then add to QR code string
    if(SmbiosString != NULL) {
        // Then copy attribute value
        StrLen = AsciiStrnLenS(SmbiosString, sizeof(AsciiString));
        CopyMem(gQrStringPtr, SmbiosString, StrLen);
        gQrStringPtr += StrLen;
    }
    
    // At the end of every attribute, add carriage return and line feed characters
    *gQrStringPtr++ = CHAR_CARRIAGE_RETURN;
    *gQrStringPtr++ = CHAR_LINEFEED;
    *gQrStringPtr = 0;
    
    DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] DisplayAttributeString Index:%d End\n",Index));
    return;
}

/**
  @internal
  
    Collects asset data from SMBIOS tables and displays it

    @param  None

    @retval EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
CollectSmbiosData()
{
    UINT16     Index = 0;
    CHAR8      NumStr[100];
    
    DisplayAttributeString(&gSmbiosType1->Hdr, gSmbiosType1->Version, NULL, Index++);
    DisplayAttributeString(&gSmbiosType1->Hdr, gSmbiosType1->Manufacturer, NULL, Index++);
    DisplayAttributeString(&gSmbiosType0->Hdr, gSmbiosType0->BiosVersion, NULL, Index++);
    DisplayAttributeString(&gSmbiosType0->Hdr, gSmbiosType0->BiosReleaseDate, NULL, Index++);
    
    ZeroMem(NumStr, 100);
    AsciiSPrint( NumStr, 
                 sizeof(NumStr), 
                 "%d.%02d", 
                 gSmbiosType0->EmbeddedControllerFirmwareMajorRelease, 
                 gSmbiosType0->EmbeddedControllerFirmwareMinorRelease );
    DisplayAttributeString(&gSmbiosType0->Hdr, 0, NumStr, Index++);
    
    DisplayAttributeString(&gSmbiosType1->Hdr, gSmbiosType1->ProductName, NULL, Index++);
    DisplayAttributeString(&gSmbiosType1->Hdr, gSmbiosType1->SerialNumber, NULL, Index++);
    DisplayAttributeString(&gSmbiosType2->Hdr, gSmbiosType2->SerialNumber, NULL, Index++);
    DisplayAttributeString(&gSmbiosType3->Hdr, gSmbiosType3->AssetTag, NULL, Index++);
    DisplayAttributeString(&gSmbiosType4->Hdr, gSmbiosType4->ProcessorVersion, NULL, Index++);
    
    ZeroMem(NumStr, 100);
    AsciiSPrint( NumStr, 
                 sizeof(NumStr), 
                 "%d.%03d GHz", 
                 gSmbiosType4->CurrentSpeed / 1000, 
                 gSmbiosType4->CurrentSpeed % 1000 );
    DisplayAttributeString(&gSmbiosType4->Hdr, 0, NumStr, Index++);
    
    ZeroMem(NumStr, 100);
    if(gSmbiosType19->EndingAddress == MAX_UINT32) {
        AsciiSPrint( NumStr, 
                     sizeof(NumStr), 
                     "%ld MB", 
                     gSmbiosType19->ExtendedEndingAddress - gSmbiosType19->ExtendedStartingAddress + 1 );
    } else {
        AsciiSPrint( NumStr, 
                     sizeof(NumStr), 
                     "%d MB", 
                     (gSmbiosType19->EndingAddress - gSmbiosType19->StartingAddress + 1)/1024 );
    }
    DisplayAttributeString(&gSmbiosType19->Hdr, 0, NumStr, Index++);
    
    ZeroMem(NumStr, 100);
    AsciiSPrint(NumStr, sizeof(NumStr), "%g", gSmbiosType1->Uuid);
    DisplayAttributeString(&gSmbiosType1->Hdr, 0, NumStr, Index);
    
    return EFI_SUCCESS;
}

/**
  @internal
  
    Collect asset data from SMBIOS tables and convert it into QR code
    and displays both asset data and QR code

    @param  None

    @retval EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
FrameQrCodeString()
{
    EFI_STATUS       Status;
    CHAR8            QrString[MAX_STRING_SIZE];
    QR_CODE          *QrCode = NULL;
    UINTN            StrLen;
    
    ZeroMem(QrString, sizeof(QrString));
    gQrStringPtr = QrString;
    
    // Collect asset data from SMBIOS tables and
    // frame it as single string for QR code
    Status = CollectSmbiosData();
    if(EFI_ERROR(Status)) {
        return Status;
    }
    
    StrLen = AsciiStrnLenS(QrString, sizeof(QrString));
    DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] QrString: \n%a QrStringLength - %d\n", QrString, StrLen));

    // Convert asset data string to QR code
    QrCode = QRcode_encodeString (QrString, QR_CODE_VERSION, QR_CODE_EC_LEVEL, QR_MODE_8, 1);
    if(QrCode == NULL) {
        // Conversion will fail if input characters limit exceeds for this special QR version
        // Change QR version to 0 and convert again, the library will choose the minimum
        // version available based on input data string.
        QrCode = QRcode_encodeString (QrString, 0, QR_CODE_EC_LEVEL, QR_MODE_8, 1);
        if(QrCode == NULL){
            DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] QR Code conversion failed\n"));
            return EFI_UNSUPPORTED;
        }
    }
    
    // Convert QR code data to BMP image and display it
    Status = DisplayQrCode(QrCode);
    QRcode_free(QrCode);
    return Status;
}

/**
  @internal
  
    Checks whether all necessary SMBIOS tables are published or not.

    @param  None

    @retval EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
CheckSmbiosTables()
{
    EFI_STATUS   Status;

    // Get SMBIOS table type 0
    Status = LocateSmbiosTable(SMBIOS_TYPE_BIOS_INFORMATION, &gSmbiosType0);
    if(EFI_ERROR(Status)) {
        return Status;
    }
    
    // Get SMBIOS table type 1
    Status = LocateSmbiosTable(SMBIOS_TYPE_SYSTEM_INFORMATION, &gSmbiosType1);
    if(EFI_ERROR(Status)) {
        return Status;
    }
    
    // Get SMBIOS table type 2
    Status = LocateSmbiosTable(SMBIOS_TYPE_BASEBOARD_INFORMATION, &gSmbiosType2);
    if(EFI_ERROR(Status)) {
        return Status;
    }
    
    // Get SMBIOS table type 3
    Status = LocateSmbiosTable(SMBIOS_TYPE_SYSTEM_ENCLOSURE, &gSmbiosType3);
    if(EFI_ERROR(Status)) {
        return Status;
    }
    
    // Get SMBIOS table type 4
    Status = LocateSmbiosTable(SMBIOS_TYPE_PROCESSOR_INFORMATION, &gSmbiosType4);
    if(EFI_ERROR(Status)) {
        return Status;
    }
    
    // Get SMBIOS table type 19
    Status = LocateSmbiosTable(SMBIOS_TYPE_MEMORY_ARRAY_MAPPED_ADDRESS, &gSmbiosType19);
    return Status;
}
/**
  @internal
  
    Collect Asset Information and transform to QRCode.
    Then Display the Asset information and QRCode in a new interface.
    According to QuitStatus choose Reset or only quit.

    @param  UINT8 QuitStatus

    @retval None
    
  @endinternal
**/
VOID
CollectAndDisplayAssetInfo(
	IN UINT8 QuitStatus 
)
{
    EFI_STATUS          Status = EFI_SUCCESS; 
    EFI_INPUT_KEY       Key;
    UINTN               Index;
    
    // Check whether all necessary SMBIOS tables are published or not
    // If necessary SMBIOS tables are not available, return error
    Status = CheckSmbiosTables();
    if(EFI_ERROR(Status)) {
       DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] CheckSmbiosTables - %r\n", Status));
       return ;
    }
    
    // Sets GOP mode to 1024 x 768
    Status = SetGopMode(HORIZONTAL_RESOLUTION, VERTICAL_RESOLUTION);
    if(EFI_ERROR(Status)) {
       DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] SetGopMode - %r\n", Status));
       return ;
    }
    
    // Prepares background to display Asset Information
    Status = DrawBackground();
    if(EFI_ERROR(Status)) {
       DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] DrawBackground - %r\n", Status));
       return ;
    }
    
    // Collects asset data from SMBIOS tables and convert it into QR code
    // and displays both asset data and QR code
    Status = FrameQrCodeString();
    if(EFI_ERROR(Status)) {
       DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] FrameQrCodeString - %r\n", Status));
       return ;
    }
    
    //Wait Enter key to press
    while (TRUE) {
        gBS->WaitForEvent (1, &gST->ConIn->WaitForKey, &Index);
        Status = gST->ConIn->ReadKeyStroke (gST->ConIn, &Key);
        // If Enter key pressed, then restart the system or only quit this function
        if (!EFI_ERROR (Status) && (Key.UnicodeChar == CHAR_CARRIAGE_RETURN)) {
            if (QuitStatus == QUIT_AND_RESET)
                gRT->ResetSystem(EfiResetWarm, EFI_SUCCESS, 0, NULL);
            else
            {
                gST->ConOut->ClearScreen(gST->ConOut);
                break;
            }
        }
    }
    return ;
}
