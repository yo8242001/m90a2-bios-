//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AssetQrCode.h

**/
#ifndef _ASSET_QR_CODE_H_
#define _ASSET_QR_CODE_H_

#include <Token.h>
#include <Uefi.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiLib.h>
#include <Library/DebugLib.h>
#include <Library/PrintLib.h>
#include <Library/BmpSupportLib.h>
#include <Protocol/Smbios.h>
#include <Protocol/GraphicsOutput.h>
#include <Protocol/HiiFont.h>
#include <Protocol/SimpleTextOut.h>
#include <IndustryStandard/Bmp.h>

#define BLACK_COLOUR                {0,0,0,0}
#define WHITE_COLOUR                {0xFF,0xFF,0xFF,0}
#define BLUE_COLOUR                 {0x98,0,0,0}        // EFI_BLUE
#define LINE_COLOUR                 {0xE0,0xC0,0x39,0}

#define HORIZONTAL_RESOLUTION       1024
#define VERTICAL_RESOLUTION         768

#define LOGO_START_X                40
#define LOGO_START_Y                50

#define TITLE_START_X               240
#define TITLE_START_Y               60

#define RESTART_MSG_START_X         40
#define RESTART_MSG_START_Y         720

#define QR_SCAN_MSG_START_X         620
#define QR_SCAN_MSG_START_Y         600

#define HORIZONTAL_LINE_START_X     40
#define HORIZONTAL_LINE_STOP_X      984
#define HORIZONTAL_LINE_START_Y     120
#define HORIZONTAL_LINE_STOP_Y      123

#define VERTICAL_LINE_START_X       600
#define VERTICAL_LINE_STOP_X        603
#define VERTICAL_LINE_START_Y       123
#define VERTICAL_LINE_STOP_Y        700

#define QR_CODE_START_X             660
#define QR_CODE_START_Y             230

#define ATTR_NAME_START_X           40
#define ATTR_NAME_START_Y(Line)     171 + ((Line) * EFI_GLYPH_HEIGHT)
#define ATTR_VALUE_START_X          280
#define ATTR_VALUE_MAX_CHAR_LEN     39

#if QR_CODE_VERSION != 0
#define QR_CODE_DATA_WIDTH          (((QR_CODE_VERSION - 1) * 4) + 21)
#define QR_CODE_WIDTH               (QR_CODE_DATA_WIDTH * 3)
#endif

#define MAX_STRING_SIZE             1024

#define QUIT_AND_RESET              1
#define ONLY_QUIT                   2
/**
 * Encoding mode.
 */
typedef enum {
    QR_MODE_NUL = -1,  ///< Terminator (NUL character). Internal use only
    QR_MODE_NUM = 0,   ///< Numeric mode
    QR_MODE_AN,        ///< Alphabet-numeric mode
    QR_MODE_8,         ///< 8-bit data mode
    QR_MODE_KANJI,     ///< Kanji (shift-jis) mode
    QR_MODE_STRUCTURE, ///< Internal use only
    QR_MODE_ECI,       ///< ECI mode
    QR_MODE_FNC1FIRST,  ///< FNC1, first position
    QR_MODE_FNC1SECOND, ///< FNC1, second position
} QR_ENCODE_MODE;

/**
 * Level of error correction.
 */
typedef enum {
    QR_ECLEVEL_L = 0, ///< lowest
    QR_ECLEVEL_M,
    QR_ECLEVEL_Q,
    QR_ECLEVEL_H      ///< highest
} QR_ERROR_CORRECTION_LEVEL;

typedef struct {
    UINT32  Version;     // version of the symbol
    UINT32  Width;       // width of the symbol
    UINT8   *Data;       // symbol data
} QR_CODE;


/**
  @internal
  
    Collect Asset Information and transform to QRCode.
    Then Display the Asset information and QRCode in a new interface.
    According to QuitStatus choose Reset or just quit.

    @param  UINT8 QuitStatus

    @retval None
    
  @endinternal
**/
VOID
CollectAndDisplayAssetInfo( 
    IN UINT8 QuitStatus
);

/**
    Checks whether all necessary SMBIOS tables are published or not.

    @param  None

    @retval EFI_STATUS
**/
EFI_STATUS
CheckSmbiosTables();

/**
    Sets GOP mode

    @param  ResX
    @param  ResY

    @retval EFI_STATUS
**/
EFI_STATUS
SetGopMode(
    IN UINT32   ResX,
    IN UINT32   ResY
);

/**
    Prepares background to display asset information

    @param  None

    @retval EFI_STATUS
**/
EFI_STATUS
DrawBackground();

/**
    Collects asset data from SMBIOS tables and convert it into QR code
    and displays both asset data and QR code

    @param  None

    @retval EFI_STATUS
**/
EFI_STATUS
FrameQrCodeString();

/**
    Displays Asset Information Page if hotkey F5 is pressed
    
    @param Event
    @param Context

    @retval   VOID
**/
VOID
EFIAPI
DisplayAssetInformationPage (
    IN EFI_EVENT  Event,
    IN VOID       *Context
);

QR_CODE*
QRcode_encodeString(
    CONST CHAR8                *string, 
    INT32                      version, 
    QR_ERROR_CORRECTION_LEVEL  level, 
    QR_ENCODE_MODE             hint, 
    INT32                      casesensitive
);

VOID 
QRcode_free(
    QR_CODE *qrcode
);
#endif
