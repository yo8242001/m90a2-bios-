//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:		BootOnlyTseBinCommonHelper.c
//
// Description:	This file is Helper file for Boot only TSE module
// 
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#ifndef __GNUC__
//#if !TSE_GNUC_BUILD_SUPPORT
#pragma warning( disable : 4028 )
#endif

#ifdef TSE_FOR_APTIO_4_50

#include "Token.h"  
#include <Efi.h>
#include <Protocol/SimpleTextIn.h>
#include <Protocol/SimpleTextOut.h>
#include <Protocol/EfiOemBadging.h>
#include <Protocol/AMIPostMgr.h>
#include "AMITSEStrTokens.h"
#include <Protocol/FirmwareVolume.h>
#include "AmiLib.h"				//Added for using CONVERT_TO_STRING macro
#include "AmiDxeLib.h"
#include "AMITSEElinks.h"
#include "variable.h"
#include "TimeStamp.h"

VOID *
EfiLibAllocateZeroPool (
  IN  UINTN   AllocationSize
  );

#else //#ifdef TSE_FOR_APTIO_4_50

#include "minisetup.h"

#endif //#ifdef TSE_FOR_APTIO_4_50

#if TSE_CLANG_SUPPORT
CHAR16 *TseHiiGetString( VOID* handle, UINT16 token );
#define HiiGetString TseHiiGetString
#else
CHAR16 *HiiGetString( VOID* handle, UINT16 token );
#endif

#include "commonoem.h"
#include "LogoLib.h"
#include "mem.h"
#include "HiiLib.h"
#include "PwdLib.h"
#include "boot.h"
#include "bootflow.h"
#include "Include/AMIVfr.h" 
#include "AMITSEOem.h"

#if SUPPORT_ESRT
#include "Protocol/AmiReflashProtocol.h"
extern VOID DrawBltBuffer( EFI_UGA_PIXEL *UgaBlt, CO_ORD_ATTRIBUTE Attribute, UINTN Width,  UINTN Height,
    		INTN DestX, INTN DestY,  UINTN BufferWidth);
#endif
#include "Protocol/EsaTseInterfaces.h" 
//#include EFI_PROTOCOL_DEFINITION(LegacyBios)

#if ACPI_SUPPORT    
#include "AcpiOemElinks.h"
#endif


#define	NOTIFY_MASK_UGA					(0x00000001)
#define	NOTIFY_MASK_CONSOLE_CONTROL	(0x00000002)
#define	NOTIFY_MASK_CONSOLE_IN			(0x00000004)
#define	NOTIFY_MASK_CONSOLE_OUT			(0x00000008)
#define	NOTIFY_MASK_MOUSE_DRIVER		(0x00000010)

#if SETUP_DELAY_POST_TILL_GOP
	#if SETUP_DELAY_LOGO_TILL_INPUT
		#define	SOMETHING	(NOTIFY_MASK_UGA | NOTIFY_MASK_CONSOLE_CONTROL | NOTIFY_MASK_CONSOLE_IN | NOTIFY_MASK_CONSOLE_OUT /*| NOTIFY_MASK_MOUSE_DRIVER*/) 		//No need of mouse dependency lets have only if pwd set
	#else
		#define	SOMETHING	(NOTIFY_MASK_UGA | NOTIFY_MASK_CONSOLE_CONTROL | NOTIFY_MASK_CONSOLE_OUT /*| NOTIFY_MASK_MOUSE_DRIVER*/)	
	#endif
#else
	#if SETUP_DELAY_LOGO_TILL_INPUT
		#define	SOMETHING	( NOTIFY_MASK_CONSOLE_CONTROL | NOTIFY_MASK_CONSOLE_IN | NOTIFY_MASK_CONSOLE_OUT /*| NOTIFY_MASK_MOUSE_DRIVER*/)	
	#else
		#define	SOMETHING	( NOTIFY_MASK_CONSOLE_CONTROL | NOTIFY_MASK_CONSOLE_OUT /*| NOTIFY_MASK_MOUSE_DRIVER*/)	
	#endif
#endif


extern EFI_BOOT_SERVICES *gBS;
extern EFI_SYSTEM_TABLE *gST;
extern EFI_RUNTIME_SERVICES *gRT;
extern BOOLEAN gQuietBoot;
VOID *VarGetNvramName( CHAR16 *name, EFI_GUID *guid, UINT32 *attributes, UINTN *size );
#define CharIsAlphaNumericSpecial(c) ((c >= (CHAR16)0x20) && (c <= (CHAR16)0x7E))

#if TSE_FOR_64BIT
CHAR16 gBootFileName[]=L"\\EFI\\BOOT\\BOOTX64.EFI";
#else
CHAR16 gBootFileName[]=L"\\EFI\\BOOT\\BOOTIA32.EFI";
#endif //TSE_FOR_64BIT

#if TSE_CAPITAL_BOOT_OPTION
CHAR16 gBootFormarSpecifier[]=L"Boot%04X";
#else
CHAR16 gBootFormarSpecifier[]=L"Boot%04x";
#endif

BOOLEAN gPopupMenuShowAllBbsDev = POPUP_MENU_SHOW_ALL_BBS_DEVICES;
BOOLEAN gShowAllBbsDev = SETUP_SHOW_ALL_BBS_DEVICES;
BOOLEAN gIsSaveDisabledBBSDevicePath = TSE_SAVE_DISABLED_BBS_DEVICEPATH;

const UINTN TsePasswordLength = SETUP_PASSWORD_LENGTH;

#define _CharIsUpper(c) ((c >= L'A') && (c <= L'Z'))
#define _CharIsLower(c) ((c >= L'a') && (c <= L'z'))
#define _CharIsAlpha(c) (_CharIsUpper(c) || _CharIsLower(c)) 
#define _CharIsNumeric(c) ((c >= L'0') && (c <= L'9'))
#define _CharIsAlphaNumeric(c) (_CharIsAlpha(c) || _CharIsNumeric(c))
#define _CharIsAlphaNumericSpecial(c) ((c >= (CHAR16)0x20) && (c <= (CHAR16)0x7E))

#ifdef TSE_LOAD_OPTION_HIDDEN
BOOLEAN gLoadOptionHidden = TSE_LOAD_OPTION_HIDDEN;// Global declerations to access the tokens from Binary
#else
BOOLEAN gLoadOptionHidden = 0;
#endif
INTN  gHotKeyBootOption = -1;

typedef struct {
  CHAR8         CharB;
  CHAR8         CharM;
  UINT32        Size;
  UINT16        Reserved[2];
  UINT32        ImageOffset;
  UINT32        HeaderSize;
  UINT32        PixelWidth;
  UINT32        PixelHeight;
  UINT16        Planes;       // Must be 1
  UINT16        BitPerPixel;  // 1, 4, 8, or 24
  UINT32        CompressionType;
  UINT32        ImageSize;    // Compressed image size in bytes
  UINT32        XPixelsPerMeter;
  UINT32        YPixelsPerMeter;
  UINT32        NumberOfColors;
  UINT32        ImportantColors;
} BMP_IMAGE_HEADER;

extern EFI_STATUS ConvertBmpToUgaBlt (IN VOID *BmpImage, IN UINTN BmpImageSize, IN OUT VOID **UgaBlt,
			IN OUT UINTN  *UgaBltSize, OUT UINTN *PixelHeight, OUT UINTN *PixelWidth );
EFI_STATUS ConvertBmpToUgaBltWrapper (IN VOID *BmpImage, IN UINTN BmpImageSize, IN OUT VOID **UgaBlt,
			IN OUT UINTN  *UgaBltSize, OUT UINTN *PixelHeight, OUT UINTN *PixelWidth );

VOID ConvertBmpandAddBGRT (
	BOOLEAN GifImagePresence
    );
VOID InvalidateStatusInBgrt (VOID);
VOID *HelperGetVariable (UINT32 variable, CHAR16 *name, EFI_GUID *guid, UINT32 *attributes, UINTN *size);	

VOID UninstallBGRT (VOID);					// Support to uninstall the BGRT on legacy boot

extern EFI_GUID _gBootFlowGuid;
extern EFI_STATUS EFIAPI PostManagerInitProgressBar( UINTN x, UINTN y, UINTN w, UINTN h,   UINTN delta);
extern VOID SetProgressBarQuiteBootActive(BOOLEAN quiteBootActive);

VOID SetupDebugPrint(IN CONST CHAR8  *Format, ...) ;
#if SUPPRESS_PRINT
    #define SETUP_DEBUG_TSE(format,...)
#else //Else of SUPPRESS_PRINT
#if BUILD_OS == BUILD_OS_LINUX
    #define SETUP_DEBUG_TSE(format,...) SetupDebugPrint(format, ##__VA_ARGS__)
#else //Else of TSE_GNUC_BUILD_SUPPORT
    #define SETUP_DEBUG_TSE(format,...) SetupDebugPrint(format, __VA_ARGS__)
#endif //End of TSE_GNUC_BUILD_SUPPORT
#endif

#ifdef ACPI_OEM_TBL_ID_MAK
UINT8   OemTblIdMak[8] = ACPI_OEM_TBL_ID_MAK;
#endif

VOID TSEMouseInit(VOID);
VOID TSEMouseStop(VOID);
EFI_STATUS TSEGetCoordinates(INT32 *x, INT32 *y, INT32 *z);
BOOLEAN TSEIsMouseClickedonSoftkbd(VOID);
VOID TSEMouseRefresh(VOID);
VOID TSEMouseFreeze(VOID);
VOID TSEMouseStart(VOID);
EFI_STATUS TSEMouseReadInfo(VOID *MouseInfo);
VOID TSEMouseDestroy(VOID);
void TseUpdateAddDeleteBootVar (void);
void SetDesiredTextMode();
VOID ClearScreen( UINT8 Attrib );
BOOLEAN TSEMouseIgnoreMouseActionHook(VOID);
VOID TSEStringReadLoopExitHook(VOID);
void CheckandDeactivateSoftkbd(); 
UINTN GetANSIEscapeCode(CHAR16 *String,UINT8 *Bold,UINT8 *Foreground, UINT8 *Background);
CHAR16 *SkipEscCode(CHAR16 *String);
CHAR16 *StrDup( CHAR16 *string );
VOID ProcessProceedToBootNowHook(VOID);
extern UINTN   gTableKey;
extern BOOLEAN GifImageFlag;
extern VOID StartGIFTimer();
extern VOID StopGIFTimer();
extern VOID *SavePostScreen( UINTN *SizeOfX, UINTN *SizeOfY );
extern VOID RestorePostScreen( VOID *UgaBlt, UINTN SizeOfX, UINTN SizeOfY );
extern void SaveActiveBuffer(void **TempScreenBuffer);
extern void RestoreActiveBuffer(void **TempScreenBuffer);
void UpdateAddDeleteBootVar(void)
{
#if SETUP_SUPPORT_ADD_BOOT_OPTION
//	TseUpdateAddDeleteBootVar();
#endif //#if SETUP_SUPPORT_ADD_BOOT_OPTION
}

BOOLEAN IsPreservedDisabledBootOptionOrder()
{
#if TSE_PRESERVE_DISABLED_BBS_DEVICE_ORDER
	return 1;
#else
	return 0;
#endif  
}

BOOLEAN IsReservedBootOptionNamesEnable()
{
#if SETUP_SUPPORT_RES_ADD_DEL_BOOT_OPTION_NAME
	return 1;
#else
	return 0;
#endif  //#if SETUP_SUPPORT_RES_ADD_DEL_BOOT_OPTION_NAME
}

BOOT_DATA * BootGetBootNowBootData(BOOT_DATA *bootData, UINT16 *BootOrder, UINTN i )
{
#if TSE_BOOT_NOW_IN_BOOT_ORDER
	return BootGetBootData(BootOrder[i]);
#else
	return (bootData + i);
#endif
}

#if TSE_BOOT_NOW_IN_BOOT_ORDER
UINT16 * TseBootNowinBootOrderInit(VOID);

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TseBootNowinBootOrderInit
//
// Description:	function build the AMI defaults
//
// Input:		None
//
// Output:		boot order string
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT16 * TseBootNowinBootOrderInit(VOID)
{
    UINT16 *BootOrder=NULL;
    UINTN size = 0;
    UINTN j,k,i;

    BootOrder = HelperGetVariable(VARIABLE_ID_BOOT_ORDER, L"BootOrder", &gEfiGlobalVariableGuid, NULL, &size );
	//Suppress the warnings from static code analyzer
    if (NULL == BootOrder) {
        ASSERT (0);
        return NULL;
    }
    //Find the first disabled option
    for ( i = 0; i < gBootOptionCount; i++ )
    {
        if ( DISABLED_BOOT_OPTION == BootOrder[i] ){

            //There are disabled options replace them with valid options
            for(j=0;j<gBootOptionCount;j++)
            {
                for(k=0;k<gBootOptionCount;k++)
                {
                    if(BootOrder[k] == gBootData[j].Option)
                        break;
                }

                if(k >= gBootOptionCount)
                {
                    //gBootData[j].Option is not present in BootOrder; fill it
                    BootOrder[i] = gBootData[j].Option;
                    break;
                }
            }
        }
    }
    return BootOrder;
}
#endif

UINT16 * BootNowinBootOrderInit(VOID)
{
#if TSE_BOOT_NOW_IN_BOOT_ORDER
	return TseBootNowinBootOrderInit();
#else
	return NULL;
#endif
	
}

/*
EFI_STATUS TseVarBuildAMIDefaults(VOID);
EFI_STATUS VarBuildAMIDefaults(VOID)
{
#if SETUP_USE_AMI_DEFAULTS
	return TseVarBuildAMIDefaults();
#else
    return EFI_UNSUPPORTED;
#endif // SETUP_USE_AMI_DEFAULTS
}
*/

///
/// Mouse Functions
///
VOID MouseInit(VOID)
{
#if MINISETUP_MOUSE_SUPPORT
	TSEMouseInit();	
#endif	
}

/*BOOLEAN IsMouseSupported(VOID)
{
#if MINISETUP_MOUSE_SUPPORT
	return TRUE;
#else
	return FALSE;
#endif	
}*/

BOOLEAN gUSERPwdInstalled = FALSE;


BOOLEAN IsMouseSupported(VOID)
{
#if (MINISETUP_MOUSE_SUPPORT || gUSERPwdInstalled)
      return TRUE;
#else
	  UINT32 PasswordInstalled = 0;
      PasswordInstalled = PasswordCheckInstalled();
      if(CheckSystemPasswordPolicy(PasswordInstalled))
      {     
			gUSERPwdInstalled = TRUE;
            return  TRUE;
      }
      return FALSE;
#endif      
}


BOOLEAN IsSoftKbdSupported(VOID)
{
#if AMITSE_SOFTKBD_SUPPORT
	return TRUE;
#else
	return FALSE;
#endif	
}

VOID MouseStop(VOID)
{
#if MINISETUP_MOUSE_SUPPORT
	TSEMouseStop();	
#endif	
}

VOID GetCoordinates(INT32 *x, INT32 *y, INT32 *z)
{
#if MINISETUP_MOUSE_SUPPORT
	TSEGetCoordinates(x,y,z);	
#endif	
}

VOID MouseRefresh(VOID)
{
#if MINISETUP_MOUSE_SUPPORT
	TSEMouseRefresh();	
#endif	
}

VOID MouseFreeze(VOID)
{
#if MINISETUP_MOUSE_SUPPORT
	TSEMouseFreeze();	
#endif	
}

VOID MouseStart(VOID)
{
#if MINISETUP_MOUSE_SUPPORT
	TSEMouseStart();	
#endif	
}

EFI_STATUS MouseReadInfo(VOID *MouseInfo)
{
#if MINISETUP_MOUSE_SUPPORT
	return TSEMouseReadInfo(MouseInfo);	
#else
    return EFI_UNSUPPORTED;
#endif	
}

VOID MouseDestroy(VOID)
{
#if MINISETUP_MOUSE_SUPPORT
	TSEMouseDestroy();	
#endif	
}

EFI_STATUS MouseFrameHandleAction( VOID *frame, VOID *action,VOID *control )
{
    return EFI_UNSUPPORTED;
}

EFI_STATUS MouseSubMenuHandleAction( VOID *submenu, VOID *Data)
{
    return EFI_UNSUPPORTED;
}

EFI_STATUS MouseMsgBoxHandleAction( VOID *msgbox, VOID *Data,BOOLEAN * pRedraw)
{
    return EFI_UNSUPPORTED;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetactualScreentop
//
// Description:	function to get the actual screen top value for mouse
//
// Input:		None
//
// Output:		INT32
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
INT32 GetactualScreentop(VOID)
{
	return 0;
}
EFI_STATUS MousePopupSelHandleAction( VOID *popupSel, VOID *Data)
{
    return EFI_UNSUPPORTED;
}

EFI_STATUS MousePopupEditHandleAction( VOID *PopupEdit, VOID *Data, BOOLEAN * pRedraw )
{
    return EFI_UNSUPPORTED;
}

EFI_STATUS MouseMenuHandleAction( VOID *menu, VOID *Data )
{
    return EFI_UNSUPPORTED;
}

EFI_STATUS MouseListBoxHandleAction( VOID *listbox, VOID *Data)
{
    return EFI_UNSUPPORTED;
}

LOGO_TYPE GetBmpLogoType(UINT8 *ImageData);
LOGO_TYPE GetBmpLogoType(UINT8 *ImageData)
{
#if SETUP_BMP_LOGO_SUPPORT
	if ( ((BMP_IMAGE_HEADER *)ImageData)->CharB == 'B' && ((BMP_IMAGE_HEADER *)ImageData)->CharM == 'M' ) 
  		return BMP_Logo;
#endif
	return Unsupported_Logo;
}



//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	ConvertBmpToUgaBltWrapper
//
// Description:	Wrapper function to process ConvertBmpToUgaBlt 
//              functionallity based on SDL token.
//
// Input:		BmpImage      - Pointer to BMP file
//					BmpImageSize  - Number of bytes in BmpImage
//					UgaBlt        - Buffer containing UGA version of BmpImage.
//					UgaBltSize    - Size of UgaBlt in bytes.
//					PixelHeight   - Height of UgaBlt/BmpImage in pixels
//					PixelWidth    - Width of UgaBlt/BmpImage in pixels
//
// Output:		EFI_SUCCESS           - UgaBlt and UgaBltSize are returned. 
//					EFI_UNSUPPORTED       - BmpImage is not a valid *.BMP image
//					EFI_BUFFER_TOO_SMALL  - The passed in UgaBlt buffer is not big enough.
//                      UgaBltSize will contain the required size.
//					EFI_OUT_OF_RESOURCES  - No enough buffer to allocate
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS ConvertBmpToUgaBltWrapper(
  IN  VOID      *BmpImage,
  IN  UINTN     BmpImageSize,
  IN OUT VOID   **UgaBlt,
  IN OUT UINTN  *UgaBltSize,
  OUT UINTN     *PixelHeight,
  OUT UINTN     *PixelWidth)
{
	EFI_STATUS Status = EFI_UNSUPPORTED;

#if SETUP_BMP_LOGO_SUPPORT
	Status = ConvertBmpToUgaBlt(
	        BmpImage,
	        BmpImageSize,
	        UgaBlt,
	        UgaBltSize,
	        PixelHeight,
	        PixelWidth
	        );
#endif
	return Status ;
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	CleanUpExtendedLogoWrapper
//
// Description:	function to clear the logo
//
// Input:		None
//
// Output:		None
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
void ClearGrphxScreen (void);
VOID CleanUpGif(VOID);
VOID CleanUpExtendedLogoWrapper()
{
#if SETUP_GIF_LOGO_SUPPORT
	CleanUpGif();
#endif
#if SETUP_OEM_FORMAT_LOGO_SUPPORT
	CleanUpOEMLogo();
#endif
   ClearGrphxScreen ();
}

/*
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	ConvertAdvancedImageToUgaBlt
//
// Description:	Convert a advanced graphics image to a UGA blt buffer. 
//
// Input:			IN  VOID      *ImageData,
//					IN  UINTN     ImageSize,
//					IN OUT VOID   **UgaBlt,
//					IN OUT UINTN  *UgaBltSize,
//					OUT UINTN     *Height,
//					OUT UINTN     *Width,
//					OUT BOOLEAN *Animate
//
// Output:			EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
ConvertAdvancedImageToUgaBlt (
  IN  VOID      *ImageData,
  IN  UINTN     ImageSize,
  IN OUT VOID   **UgaBlt,
  IN OUT UINTN  *UgaBltSize,
  OUT UINTN     *Height,
  OUT UINTN     *Width,
  OUT BOOLEAN *Animate
)
{
	return EFI_UNSUPPORTED;
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	DoLogoAnimate
//
// Description:	function to Handle logo animation
//
// Input:		CO_ORD_ATTRIBUTE Attribute, 
//				INTN CoordinateX,INTN CoordinateY
//
// Output:		None
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID DoLogoAnimate(CO_ORD_ATTRIBUTE Attribute,INTN CoordinateX,INTN CoordinateY)
{

}
*/

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	RTIfrProcessExitWrapper
//
// Description:	Wrapper function to process the RuntimeParsing Exit 
//              functionallity based on SDL token.
//
// Input:		none
//
// Output:		none
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID RTIfrProcessExitWrapper(VOID)
{
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	RTIfrProcessAddVarListAndPageIDListWrapper
//
// Description:	Wrapper function to add runtime variable and Pages 
//              based on SDL token.
//
// Input:		none
//
// Output:		none
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID RTIfrProcessAddVarListAndPageIDListWrapper(VOID)
{
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	RTIfrProcessFormIfUpdatedWrapper
//
// Description:	Wrapper function to include RTIfrProcessFormIfUpdated
//              based on SDL token.
//
// Input:		Link
//
// Output:		Bool
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN RTIfrProcessFormIfUpdatedWrapper(UINT16 link)
{
	return FALSE;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	RTIfrProcessRunTimeFormsWrapper
//
// Description:	Wrapper function to process runtime Ifrs 
//              based on SDL token.
//
// Input:		Link
//
// Output:		Bool
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID RTIfrProcessRunTimeFormsWrapper(VOID*ref)
{
}

EFI_STATUS Uefi21HiiInitializeProtocol(VOID);
EFI_STATUS HiiInitializeProtocol( VOID )
{
	return Uefi21HiiInitializeProtocol();
}

CHAR16 *Uefi21HiiGetStringLanguage(VOID * handle, UINT16 token, CHAR16 *lang);
CHAR16 *HiiGetStringLanguage( VOID* handle, UINT16 token, CHAR16 *lang )
{
	return Uefi21HiiGetStringLanguage(handle,token,lang);
}

UINT16 Uefi21HiiChangeStringLanguage(VOID* handle, UINT16 token, CHAR16 *lang, CHAR16 *string);
UINT16 HiiChangeStringLanguage( VOID* handle, UINT16 token, CHAR16 *lang, CHAR16 *string )
{
	return Uefi21HiiChangeStringLanguage( handle, token, lang, string );
}

UINTN Uefi21HiiGetGlyphWidth(VOID);
UINTN Uefi21HiiGetGlyphHeight(VOID);
UINTN HiiGetGlyphWidth(VOID)
{
	return Uefi21HiiGetGlyphWidth();
}

UINTN HiiGetGlyphHeight(VOID)
{
	return Uefi21HiiGetGlyphHeight();
}


EFI_STATUS GetUnicodeCollection2Protocol(VOID **Protocol);
EFI_STATUS GetUnicodeCollectionProtocol(VOID **Protocol);
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure	:	InitUnicodeCollectionProtocol
//
// Description	:	function to add a string
//
// Input		:	. 
//
// Output		:	status and VOID** UnicodeCollectionProtocol
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS InitUnicodeCollectionProtocol(VOID **Protocol)
{
	return GetUnicodeCollection2Protocol(Protocol);
}

//----------------------------------------------------------------------------
// In Aptio UnicodeCollation2 protocol is supported in the same file as
// UnicodeCollation Protocol depending on EFI_SPECIFICATION_VERSION
//----------------------------------------------------------------------------

#ifndef TSE_FOR_APTIO_4_50
#include EFI_PROTOCOL_DEFINITION(UnicodeCollation2)
#endif


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure	:	MetaiMatch
//
// Description	:	Calles MetaiMatch of EFI_UNICODE_COLLATION2_PROTOCOL
//
// Input		:	
//
// Output		:	Boolean
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN MetaiMatch(VOID *Protocol,IN CHAR16 *String,IN CHAR16 *Pattern)
{
return ((EFI_UNICODE_COLLATION2_PROTOCOL*)Protocol)->MetaiMatch((EFI_UNICODE_COLLATION2_PROTOCOL*)Protocol,String,Pattern);
}


UINTN HiiTestPrintLength ( IN CHAR16   *String );
UINTN EfiTestPrintLength ( IN CHAR16   *String );
UINTN TestPrintLength ( IN CHAR16   *String )
{
	return EfiTestPrintLength ( String );
}

//#undef TSE_CSM_SUPPORT
//#define TSE_CSM_SUPPORT 0

VOID BBSSetBootPriorities( BOOT_DATA *pBootData, UINT16 *pOrder, UINTN u16OrderCount);
VOID CsmBBSSetBootPriorities( BOOT_DATA *pBootData, UINT16 *pOrder, UINTN u16OrderCount)
{
#if TSE_CSM_SUPPORT
	BBSSetBootPriorities( pBootData, pOrder, u16OrderCount);
#endif
}

BOOLEAN IsBBSDevicePath( EFI_DEVICE_PATH_PROTOCOL *DevicePath );
BOOLEAN BBSValidDevicePath( EFI_DEVICE_PATH_PROTOCOL *DevicePath )
{
#if TSE_CSM_SUPPORT
	return IsBBSDevicePath(DevicePath);
#else
	return FALSE;
#endif
}

#if !OVERRIDE_CsmBBSBootOptionName
CHAR16 * GetBBSBootOptionName( BOOT_DATA *bootData);
CHAR16 * CsmBBSBootOptionName( BOOT_DATA *bootData)
{
#if TSE_CSM_SUPPORT
	return GetBBSBootOptionName( bootData);
#else
	return NULL;
#endif
}
#endif

EFI_STATUS BBSSetBootNowPriority( BOOT_DATA *BootData,UINTN uiPrefferedDevice,BOOLEAN ShowAllBbsDev);
EFI_STATUS CsmBBSSetBootNowPriority( BOOT_DATA *BootData,UINTN uiPrefferedDevice,BOOLEAN ShowAllBbsDev)
{
#if TSE_CSM_SUPPORT
	return BBSSetBootNowPriority( BootData, uiPrefferedDevice, ShowAllBbsDev);
#else
	return EFI_UNSUPPORTED;
#endif
}

VOID BBSGetDeviceList( VOID );
VOID CsmBBSGetDeviceList( VOID )
{
#if TSE_CSM_SUPPORT
	BBSGetDeviceList();
#endif
}
EFI_STATUS BBSLaunchDevicePath( EFI_DEVICE_PATH_PROTOCOL *DevicePath );
EFI_STATUS CsmBBSLaunchDevicePath( EFI_DEVICE_PATH_PROTOCOL *DevicePath )
{
#if TSE_CSM_SUPPORT
	return BBSLaunchDevicePath( DevicePath);
#else
	return EFI_UNSUPPORTED;
#endif
}


VOID BBSBuildDefaultName( CHAR16 *String, BBS_TABLE *info, UINTN index, HDD_INFO *HDDInfo );
VOID BBSBuildDevicePathName( CHAR16 *String, BBS_TABLE *info, UINTN index, HDD_INFO *HDDInfo );

#if !OVERRIDE_BBSBuildName
VOID BBSBuildName( CHAR16 *String, BBS_TABLE *info, UINTN index, HDD_INFO *HDDInfo )
{
#if TSE_CSM_SUPPORT
#if TSE_DEVICE_PATH_NAME
	BBSBuildDevicePathName(String, info, index, HDDInfo);
#else
	BBSBuildDefaultName(String, info, index, HDDInfo );
#endif
#endif
}
#endif

VOID GetProgressColor(EFI_UGA_PIXEL * BGColor, EFI_UGA_PIXEL * BDRColor, EFI_UGA_PIXEL * FillColor)
{
	EFI_UGA_PIXEL	backgroundColor = PROGRESSBAR_BACKGROUNDCOLOR;
	EFI_UGA_PIXEL	borderColor = PROGRESSBAR_BORDERCOLOR;
	EFI_UGA_PIXEL	fillColor = PROGRESSBAR_FILLCOLOR;

	MemCopy( BGColor, &backgroundColor, sizeof(EFI_UGA_PIXEL) );
	MemCopy( BDRColor, &borderColor, sizeof(EFI_UGA_PIXEL) );
	MemCopy( FillColor, &fillColor, sizeof(EFI_UGA_PIXEL) );
}

///IDE Password Hooks...
UINTN   gCurrIDESecPage;

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TSEIDEPasswordGetName
//
// Description:	Hook function for the IDE Password fuctionality based on
//				the security token SETUP_IDE_SECURITY_SUPPORT  
//				It can be overriden by other module, this is used to get the HDD name
//
// Input:		UINT16 Index
//
// Output:		UINT16
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_TSEIDEPasswordGetName
UINT16 TSEIDEPasswordGetName(UINT16 Index)
{	
#if SETUP_IDE_SECURITY_SUPPORT
	 return IDEPasswordGetName(Index);
#else
	return 0;
#endif
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TSEIDEPasswordAuthenticate
//
// Description:	Hook function for the IDE Password fuctionality based on
//				the security token SETUP_IDE_SECURITY_SUPPORT 
//				Hook function to validate IDE Password for the HDDs based on
//              the token ALL_HDD_SAME_PW
//				It can be overriden by other module.
//
// Input:		CHAR16 *Password,  VOID*  DataPtr, BOOLEAN bCheckUser
//
// Output:		EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_TSEIDEPasswordAuthenticate
EFI_STATUS TSEIDEPasswordAuthenticate(CHAR16 *Password,  VOID*  DataPtr, BOOLEAN bCheckUser)
{
#if SETUP_IDE_SECURITY_SUPPORT
	 return IDEPasswordAuthenticate(Password, DataPtr, bCheckUser);
#else
	return EFI_UNSUPPORTED;
#endif
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TSEIDEPasswordUpdate
//
// Description:	Hook function for the IDE Password fuctionality based on
//				the security token SETUP_IDE_SECURITY_SUPPORT
//				Hook function to update the password for the HDDs based 
//              on the token ALL_HDD_SAME_PW.
//				It can be overriden by other modules.
//
// Input:		UINT32 DeviceIndex, CHAR16 *Password, BOOLEAN bCheckUser
//
// Output:		BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_TSEIDEPasswordUpdate
BOOLEAN TSEIDEPasswordUpdate( UINT32 DeviceIndex, CHAR16 *Password, BOOLEAN bCheckUser)
{
#if SETUP_IDE_SECURITY_SUPPORT
	 return IDEPasswordUpdate(DeviceIndex, Password, bCheckUser);
#else
	return FALSE;
#endif

}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TSEIDEPasswordGetDataPtr
//
// Description:	Hook function for the IDE Password fuctionality based on
//				the security token SETUP_IDE_SECURITY_SUPPORT 
//				Get the Ide password Data pointer, this hook can be overriden by othe board module.
//
// Input:		UINTN Index
//
// Output:		VOID*
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_TSEIDEPasswordGetDataPtr
VOID* TSEIDEPasswordGetDataPtr(UINTN Index)
{
#if SETUP_IDE_SECURITY_SUPPORT
	 return IDEPasswordGetDataPtr(Index);
#else
	return NULL;
#endif
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TSEIDEPasswordGetLocked
//
// Description:	Hook function for the IDE Password fuctionality based on
//				the security token SETUP_IDE_SECURITY_SUPPORT 
//				Return Hdd Locked Information, this hook can be overriden by other OEM modules.
//
// Input:		UINTN Index
//
// Output:		BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_TSEIDEPasswordGetLocked
BOOLEAN TSEIDEPasswordGetLocked(UINTN Index)
{
#if SETUP_IDE_SECURITY_SUPPORT
	 return IDEPasswordGetLocked(Index);
#else
	return FALSE;
#endif
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TSEIDEPasswordCheck
//
// Description:	Hook function for the IDE Password fuctionality based on
//				the security token SETUP_IDE_SECURITY_SUPPORT 
//				This function will validate the IDE password and restore post screen afetr that.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_TSEIDEPasswordCheck
extern EFI_STATUS InitEsaTseInterfaces (void);	
VOID TSEIDEPasswordCheck()
{
#if defined SECURITY_SUPPORT && SECURITY_SUPPORT == 1
	VOID *UgaBlt = NULL;
    UINTN SizeOfX=0, SizeOfY=0;
    VOID *TempScreenBuffer = (VOID*)NULL;
    
    InitEsaTseInterfaces ();
    if(GifImageFlag)
        StopGIFTimer();
    UgaBlt = SavePostScreen(&SizeOfX, &SizeOfY);
    SaveActiveBuffer(&TempScreenBuffer);
    IDEPasswordCheck();
    RestoreActiveBuffer(&TempScreenBuffer);
    RestorePostScreen( UgaBlt, SizeOfX, SizeOfY);
    if(GifImageFlag)
        StartGIFTimer();
#endif
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TSEIDEPasswordFreezeDevices
//
// Description:	Hook function for the IDE Password fuctionality based on
//				the security token SETUP_IDE_SECURITY_SUPPORT 
//				Send Frezze command all the HDD. This hook can be overriden by other OEM modules.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_TSEIDEPasswordFreezeDevices
VOID TSEIDEPasswordFreezeDevices()
{
#if defined SECURITY_SUPPORT && SECURITY_SUPPORT == 1
	 IDEPasswordFreezeDevices();
#endif
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TSEUnlockHDD
//
// Description:	Hook function for the IDE Password fuctionality based on
//				the security token SETUP_IDE_SECURITY_SUPPORT 
//				This function is used to unlock the HDD.
//				This override can be overriden by other board module.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_TSEUnlockHDD
VOID TSEUnlockHDD()
{
#if defined SECURITY_SUPPORT && SECURITY_SUPPORT == 1
	 UnlockHDD();
#endif
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TSESetHDDPassword
//
// Description:	Hook function for the IDE Password fuctionality based on
//				the security token SETUP_IDE_SECURITY_SUPPORT 
//				This will Set the HDD password
//				This can be overriden by other board module.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_TSESetHDDPassword
VOID TSESetHDDPassword()
{
#if defined SECURITY_SUPPORT && SECURITY_SUPPORT == 1
	 SetHDDPassword();
#endif
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TSEIDEUpdateConfig
//
// Description:	Hook function for the IDE Password fuctionality based on
//				the security token SETUP_IDE_SECURITY_SUPPORT 
//				Hook function to Initialize the structure IDE_SECURITY_CONFIG 
//              for the HDDs based on the token ALL_HDD_SAME_PW. This
//				can be overriden by other module.
//
// Input:		VOID *ideSecConfig, UINTN value
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_TSEIDEUpdateConfig
VOID TSEIDEUpdateConfig(VOID *ideSecConfig, UINTN value)
{
#if SETUP_IDE_SECURITY_SUPPORT
	 IDEUpdateConfig(ideSecConfig, value);
#endif
}
#endif

UINTN TseGetANSIEscapeCode(CHAR16 *String,UINT8 *Bold,UINT8 *Foreground, UINT8 *Background)
{
#if TSE_ANSI_ESC_CODE_SUPPORT
	return GetANSIEscapeCode(String, Bold, Foreground, Background);
#else
	return 0;
#endif
}

CHAR16 *TseSkipEscCode(CHAR16 *String)
{
#if TSE_ANSI_ESC_CODE_SUPPORT
	return (CHAR16 *)SkipEscCode(String);
#else
	return StrDup(String);
#endif
}

BOOLEAN TseCheckShiftState(AMI_EFI_KEY_DATA ActionKey, UINT32 HotkeyState)
{
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
	return (TSE_CHECK_SHIFTSTATE(ActionKey.KeyState.KeyShiftState, HotkeyState));
#else
	return 1;
#endif
}

BOOLEAN SupportPrintScreenEvent();
BOOLEAN TsePrintScreenEventSupport(UINT16 ScanCode)
{

#if TSE_PRN_SCRN_EVENT_SUPPORT
	return SupportPrintScreenEvent(ScanCode);
#endif
	return 0;
}

VOID SupportPrintScreen();
VOID TseHotkeyPrintScreenSupport()
{
#if TSE_PRN_SCRN_EVENT_SUPPORT
	SupportPrintScreen();
#endif
}

BOOLEAN CheckSystemPasswordPolicy(UINT32 PasswordInstalled)
{
#if SETUP_USER_PASSWORD_POLICY
	return (PasswordInstalled & AMI_PASSWORD_USER)?TRUE:FALSE;
#else
	return (PasswordInstalled & AMI_PASSWORD_ANY)?TRUE:FALSE;
#endif
}

#define VARIABLE_NAME_LENGTH	40
#define	VARIABLE_ID_LANGUAGE	1

extern VOID EfiStrCpy(IN CHAR16 *Destination, IN CHAR16 *Source);

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure	:	GetVariableNameByID
//
// Description	:	function to get Variable Name based on ID
//
// Input		:	UINT32 VariableID
//
// Output		:	CHAR16 *
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
CHAR16 *GetVariableNameByID( UINT32 VariableID )
{
	CHAR16 *varName = (CHAR16 *)EfiLibAllocateZeroPool(VARIABLE_NAME_LENGTH);
	if(varName != NULL)
	{
		switch(VariableID)
		{
			case VARIABLE_ID_LANGUAGE:
#if SETUP_SUPPORT_PLATFORM_LANG_VAR
				EfiStrCpy(varName, L"PlatformLang");
#else
				EfiStrCpy(varName, L"Lang");
#endif
				break;

			default:
				break;
		}
	}	

	return varName;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure	:	GetGUIDNameByID
//
// Description	:	function to get GUID Name based on Variable ID
//
// Input		:	UINT32 VariableID
//
// Output		:	CHAR16 *
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
CHAR16 *GetGUIDNameByID( UINT32 VariableID )
{
	CHAR16 *guidName = (CHAR16 *)EfiLibAllocateZeroPool(VARIABLE_NAME_LENGTH);
	if(guidName != NULL)
	{
		switch(VariableID)
		{
			case VARIABLE_ID_LANGUAGE:
#if SETUP_SUPPORT_PLATFORM_LANG_VAR
				EfiStrCpy(guidName, L"PlatformLangCodes");
#else
				EfiStrCpy(guidName, L"LangCodes");
#endif
				break;
			default:
				break;
		}
	}
  return guidName;
}

VOID GetBootLanguages( VOID );
VOID GetPlatformBootLanguages( VOID );
VOID BootGetLanguages()
{
#if SETUP_SUPPORT_PLATFORM_LANG_VAR
	GetPlatformBootLanguages();
#else
	GetBootLanguages();
#endif
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	PasswordCheckInstalled
//
// Description:	Function to read key strokes and function to check the password type.
//				This function can be overriden by other modules.
//				
// Input:		VOID
//
// Output:		UINT32
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_PasswordCheckInstalled
UINT32 PasswordCheckInstalledLocal(VOID);
UINT32 PasswordCheckInstalled( VOID )
{
	UINT32	Installed = AMI_PASSWORD_NONE;	

	Installed = PasswordCheckInstalledLocal();

	return Installed;
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	NoVarStoreSupport
//
// Description:	This function will return the value of NO_VARSTORE_SUPPORT. This can 
//				be overriden by other modules. Other modules can also change the value of 
//				NO_VARSTORE_SUPPORT in their module.
//				
// Input:		VOID
//
// Output:		BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_NoVarStoreSupport
BOOLEAN NoVarStoreSupport(VOID)
{
	return NO_VARSTORE_SUPPORT;
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	NoVarStoreUpdateSystemAccess
//
// Description:	Empty function in ESA, which can be overriden by other module
//				we pass system access value which can be utiltized here.
//				
// Input:		UINT8 sysAccessValue
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_NoVarStoreUpdateSystemAccess
VOID NoVarStoreUpdateSystemAccess(UINT8 sysAccessValue)
{
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	ItkSupport
//
// Description:	This function will return the value of SETUP_ITK_COMPATIBILITY. This can 
//				be overriden by other modules. Other modules can also change the value of 
//				SETUP_ITK_COMPATIBILITY in their module.
//				
// Input:		VOID
//
// Output:		BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_ItkSupport
BOOLEAN ItkSupport(VOID)
{
	return SETUP_ITK_COMPATIBILITY;
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	BbsItkBoot
//
// Description:	This function will return the EFI_UNSUPPORTED. This can 
//				be overriden by other modules.
//				
// Input:		VOID
//
// Output:		EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_BbsItkBoot
EFI_STATUS BbsItkBoot()
{
	return EFI_UNSUPPORTED;
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	SetSystemAccessValueItk
//
// Description:	Empty function in ESA, which can be overriden by other module
//				we pass system access value which can be utiltized here related to ITK.
//				
// Input:		UINT8 sysAccessValue
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_SetSystemAccessValueItk
VOID SetSystemAccessValueItk(UINT8 sysAccessValue)
{
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	FindVarFromITKQuestionId
//
// Description:	The question ID supplied of a variable to find the right variable.
//				This function can be overriden.
//				
// Input:		UINT16 QuestionId
//
// Output:		UINT32
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_FindVarFromITKQuestionId
UINT32 FindVarFromITKQuestionId(UINT16 QuestionId)
{
    return 0;
}
#endif

BOOLEAN BootNowInBootOrderSupport()
{
#if TSE_BOOT_NOW_IN_BOOT_ORDER
	return 1;
#endif
	return 0;
}

VOID BBSSetBootPriorities_BootOrder(UINT16);
VOID TseBBSSetBootPriorities_BootOrder(UINT16 Priority)
{
#if TSE_CONTINUE_BOOT_NOW_ON_FAIL
	BBSSetBootPriorities_BootOrder(Priority);
#endif
}

EFI_STATUS GetAdvanceDeviceName( CHAR16 *String, VOID *info, UINTN index, VOID *HDDInfo )
{
#if 0
	BBSBuildDevicePathName(String, info, index, HDDInfo);
	return EFI_SUCCESS;
#endif
	return EFI_UNSUPPORTED;
}

CHAR16 *GetUefiDevPathString(EFI_DEVICE_PATH_PROTOCOL *DevPath);
CHAR16 *TseGetUefiDevPathString(EFI_DEVICE_PATH_PROTOCOL *DevPath)
{
	return NULL;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	FastBootLaunch
//
// Description:	This function is to do fast boot to the first boot option, this is overriden by Fast boot module.
//				
// Input:		VOID
//
// Output:		EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_FastBootLaunch
EFI_STATUS FastBootLaunch()
{
    return EFI_UNSUPPORTED;
}
#endif

extern UINT32 gBootFlow;
EFI_STATUS	FBBootFlow ( BOOT_FLOW * Bflow)
{
	gBootFlow = BOOT_FLOW_CONDITION_FAST_BOOT;
	return EFI_SUCCESS;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	    PasswordAuthenticate
//
// Description: Authenticates current password. This function can be overriden.
//
// Parameter:	    CHAR16 *Password
//
// Return value:  UINT32
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_PasswordAuthenticate
UINT32 PasswordAuthenticateLocal( CHAR16 *Password );
UINT32 PasswordAuthenticate( CHAR16 *Password )
{
	UINT32 PasswordType = AMI_PASSWORD_NONE;

	PasswordType = PasswordAuthenticateLocal(Password);

	return PasswordType;
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TSEMouseIgnoreMouseActionHook
//
// Description:	Hook function which can make TSE to Ignore the mouse action.
//     This function is called whenever TSE read the mouse action 
//     This hook need to be used carefully. It can used in the cases when Mouse 
//     actions consumes by modules like Softkeyboard and not to be used by TSE 
//
// Input:	VOID
//
// Output:	BOOLEAN
//          TRUE - Mouse actions will be ignored by TSE
//          FALSE - Mouse action
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_TSEMouseIgnoreMouseActionHook
BOOLEAN TSEMouseIgnoreMouseActionHook(VOID)
{
    return FALSE;    
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TSEStringReadLoopEntryHook
//
// Description:	Hook function which is called when Strings/Password is going to be read. 
//
// Input:	VOID
//
// Output:	VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_TSEStringReadLoopEntryHook
VOID TSEStringReadLoopEntryHook(VOID)
{
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TSEStringReadLoopExitHook
//
// Description:	Hook function which is called after Strings/Password read. 
//
// Input:	VOID
//
// Output:	VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_TSEStringReadLoopExitHook
VOID TSEStringReadLoopExitHook(VOID)
{

}
#endif


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetAMITSEVariable
//
// Description:	function to get the local NvRam variable
//
// Input:	AMITSESETUP **mSysConf, UINT8 **setup, UINTN *VarSize
//
// Output:	void
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_GetAMITSEVariable
VOID GetAMITSEVariableLocal(AMITSESETUP **mSysConf, UINT8 **setup, UINTN *VarSize);
VOID GetAMITSEVariable(VOID **mSysConf, UINT8 **setup, UINTN *VarSize)
{
	GetAMITSEVariableLocal((AMITSESETUP **)mSysConf, setup, VarSize);
}
#endif


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	CheckIsAllowedPasswordChar
//
// Description:	Check is the char allowed for password control 
//              based on SDL token.
//
// Input:		Input character
//
// Output:		Bool
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_CheckIsAllowedPasswordChar
BOOLEAN CheckIsAllowedPasswordChar(CHAR16 Char)
{
    //Here we allow efikey,ps2scancode and unicode as char.
#if (TSE_USE_AMI_EFI_KEYCODE_PROTOCOL && SETUP_STORE_KEYCODE_PASSWORD)
    return TRUE;
#else

#if PASSWORD_WITH_SPECIAL_CHAR_SUPPORT
    return (BOOLEAN)_CharIsAlphaNumericSpecial(Char);
#else
    return (BOOLEAN)_CharIsAlphaNumeric(Char);
#endif
#endif//#if (TSE_USE_AMI_EFI_KEYCODE_PROTOCOL && SETUP_STORE_KEYCODE_PASSWORD)
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	HelperIsPasswordCharValid
//
// Description:	function to check whether the password char is valid
//
// Input:		EFI_INPUT_KEY *Key,
//				AMI_EFI_KEY_DATA *KeyData,
//				UINTN StrIndex,
//				UINTN PasswordLength, 
//				CHAR16 *OutChar
//
// Output:		EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#define PW_EFI_KEY		1
#define PW_SCAN_CODE	2
EFI_STATUS HelperIsPasswordCharValid(EFI_INPUT_KEY *Key,AMI_EFI_KEY_DATA *KeyData,UINTN StrIndex,UINTN PasswordLength, CHAR16 *OutChar)
{
#if (TSE_USE_AMI_EFI_KEYCODE_PROTOCOL && SETUP_STORE_KEYCODE_PASSWORD )
    switch( SETUP_STORE_KEYCODE_PASSWORD )
    {
    case PW_EFI_KEY:
        if ( CheckIsAllowedPasswordChar((0x8000)^(CHAR16)(KeyData->EfiKey))&&(StrIndex < PasswordLength) && (KeyData->EfiKeyIsValid) ) {
            /// Get EFI Key with the help of AMI key code protocol
            *OutChar = (0x8000)^(CHAR16)(KeyData->EfiKey);
            return EFI_SUCCESS;
        }
        break;
    case PW_SCAN_CODE:
        if (CheckIsAllowedPasswordChar((CHAR16)(KeyData->PS2ScanCode))&& (StrIndex < PasswordLength) && (KeyData->PS2ScanCodeIsValid) ) {
            *OutChar = (CHAR16)(KeyData->PS2ScanCode);
            return EFI_SUCCESS;
        }
        break;
    default:
        break;
    }

#else
    // if tokens not enabled then, check whether the character is alphanumeric and return the key
    if ( CheckIsAllowedPasswordChar(Key->UnicodeChar) && ( StrIndex < PasswordLength ) )
    {
        *OutChar = Key->UnicodeChar;
        return EFI_SUCCESS;
    }
#endif
    // If AMI key code support TOKEN not enabled and the character is not alphanumeric then return as Unsupported.
    return EFI_UNSUPPORTED;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	AMIReadKeyStroke
//
// Description:	function to read a key stroke
//
// Input:		EFI_INPUT_KEY *Key,
//				AMI_EFI_KEY_DATA *KeyData
//
// Output:		EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS AMIReadKeyStroke(EFI_INPUT_KEY *Key,AMI_EFI_KEY_DATA *KeyData)
{
	EFI_STATUS Status;
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
    AMI_EFIKEYCODE_PROTOCOL *pKeyCodeProtocol;

  	Status = gBS->HandleProtocol(gST->ConsoleInHandle, &gAmiEfiKeycodeProtocolGuid, (void*)&pKeyCodeProtocol);
   	if (EFI_ERROR(Status)) return Status;

	Status = pKeyCodeProtocol->ReadEfikey( pKeyCodeProtocol, KeyData );

    // If it Partial Key make the Status as Error to ignore 
    // the Partial Key.
    if((KeyData->KeyState.KeyToggleState & KEY_STATE_EXPOSED) ==  KEY_STATE_EXPOSED) {
        if( (!EFI_ERROR( Status )) && (KeyData->Key.ScanCode==0) && (KeyData->Key.UnicodeChar==0)) {
            Status = EFI_NOT_READY;
        } 
    }
    *Key = KeyData->Key;
#else
    Status = gST->ConIn->ReadKeyStroke( gST->ConIn, Key );
#endif
	return Status;
}

// ROMHole support Start
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsOEMPOSTLogoSupport
//
// Description:	To Return OEMLogo Draw Support token value
//
// Input:		VOID
//
// Output:		BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN IsOEMPOSTLogoSupport()
{
#ifdef TSE_OEM_POSTLOGO_SUPPORT
	return TSE_OEM_POSTLOGO_SUPPORT;
#else
	return 0;
#endif
}
//ROMHole support End

//<AMI_PHDR_START>
//-------------------------------------------------------------------------------------------------------------
// Procedure:	GetGraphicsBitMapFromFV
//
// Description:	Return the graphics image file named FileNameGuid into Image
//					and return it's size in ImageSize. All Firmware Volumes (FV)
//					in the system are searched for the file name.
//
// Input:	FileNameGuid  - File Name of graphics file in the FV(s).
//					Image         - Pointer to pointer to return graphics image.
//										If NULL, a buffer will be allocated.
//					ImageSize     - Size of the graphics Image in bytes. Zero if no image found.
//
// Output:	EFI_SUCCESS          - Image and ImageSize are valid.
//					EFI_BUFFER_TOO_SMALL - Image not big enough. ImageSize has required size
//					EFI_NOT_FOUND        - FileNameGuid not found
//
//-------------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>

EFI_STATUS
GetGraphicsBitMapFromFV ( IN EFI_GUID *FileNameGuid, OUT VOID **Image, OUT UINTN *ImageSize )
{
	EFI_STATUS                    Status;
	UINTN                         FvProtocolCount;
	EFI_HANDLE                    *FvHandles;
	UINTN                         Index;
	UINT32                        AuthenticationStatus;

#if (TSE_ROMHOLE_SUPPORT)	
	EFI_FV_FILE_ATTRIBUTES		Attrib 			= 0;
	EFI_FIRMWARE_VOLUME_HEADER  *FvVolume 		= (EFI_FIRMWARE_VOLUME_HEADER  *)NULL;
	EFI_HANDLE					processFvHandle	= NULL;	
	DXE_SERVICES *DXE_Service = NULL;
	EFI_TPL CurrentTpl = 0;
	EFI_GUID DxeServicesTableGuid = DXE_SERVICES_TABLE_GUID;
	EFI_GUID AMIROMHOLEGuid = TSE_ROMHOLE_HEADER_GUID;
	EFI_FV_FILETYPE             FvType;
#endif 


    EFI_FIRMWARE_VOLUME2_PROTOCOL *Fv;


	Status = gBS->LocateHandleBuffer (
                  ByProtocol,
       &gEfiFirmwareVolume2ProtocolGuid,
                  NULL,
                  &FvProtocolCount,
                  &FvHandles
                  );
	if (EFI_ERROR (Status)) 
		return EFI_NOT_FOUND;

	for (Index = 0; Index < FvProtocolCount; Index++)
	{
		Status = gBS->HandleProtocol (
                   FvHandles[Index],
                   &gEfiFirmwareVolume2ProtocolGuid,
                   (VOID **) &Fv
                   );

		// Assuming Image and ImageSize are correct on input.
		Status = Fv->ReadSection (
		          Fv,
                  FileNameGuid,
                  EFI_SECTION_RAW,
                  0,
                  Image,
                  ImageSize,
                  &AuthenticationStatus
                  );

		if (!EFI_ERROR (Status))
		{
		//81617 : Avoiding memory leaks in TSE
			gBS->FreePool(FvHandles);
			return EFI_SUCCESS;
		}
		else if (Status == EFI_BUFFER_TOO_SMALL) // ImageSize updated to needed size so return
		{
		//Avoiding memory leaks in TSE
			gBS->FreePool(FvHandles);
            return EFI_BUFFER_TOO_SMALL;
		}
	}

#if (TSE_ROMHOLE_SUPPORT)

	for (Index = 0; Index < FvProtocolCount; Index++)
	{
		Status = gBS->HandleProtocol (
                   FvHandles[Index],
                   &gEfiFirmwareVolume2ProtocolGuid,
                   (VOID **) &Fv
                   );
		if (EFI_ERROR (Status)) {
			continue;
		}

		// Get FV buffer and FV_ImageSize from RomHole FV
		Status = Fv->ReadFile (
		          Fv,
                  &AMIROMHOLEGuid,
                  Image,
                  ImageSize,
                  &FvType,
				  &Attrib,
                  &AuthenticationStatus
                  );

		if (!EFI_ERROR (Status))//If it found before end of iteration then break the loop
		{
			if (*ImageSize)
				*ImageSize = 0;
			break;
		}

	}

//cppcheck-suppress autovarInvalidDeallocation
	MemFreePointer ((VOID **)&FvHandles);
	if (EFI_ERROR (Status)){		
		return EFI_NOT_FOUND;
	}

	DXE_Service = (DXE_SERVICES *)GetEfiConfigurationTable(gST,&DxeServicesTableGuid);	
	FvVolume = (EFI_FIRMWARE_VOLUME_HEADER  *)*Image;

	//Raise TPL level to Install FV protocol for ROMHole
	CurrentTpl = gBS->RaiseTPL( TPL_HIGH_LEVEL );
	gBS->RestoreTPL( TPL_APPLICATION);

	//Install new FV protocol for ROMHole
	Status = DXE_Service->ProcessFirmwareVolume (FvVolume, FvVolume->HeaderLength, &processFvHandle);

	//Free Image data after ProcessFirmwareVolume
	MemFreePointer((VOID **)Image);
		
	if (EFI_ERROR(Status)){
		return Status;
	}

	gBS->RaiseTPL( TPL_HIGH_LEVEL );
	gBS->RestoreTPL( CurrentTpl );	

	Status = gBS->LocateHandleBuffer (
                  ByProtocol,
                  &gEfiFirmwareVolume2ProtocolGuid,
                  NULL,
                  &FvProtocolCount,
                  &FvHandles
                  );

	if (EFI_ERROR (Status)){		
		return EFI_NOT_FOUND;
	}

	for (Index = 0; Index < FvProtocolCount; Index++)
	{
		Status = gBS->HandleProtocol (
                   FvHandles[Index],
                   &gEfiFirmwareVolume2ProtocolGuid,
                   (VOID **) &Fv
                   );
				   
		if (EFI_ERROR (Status)) {
			continue;
		}			   

		// Assuming Image and ImageSize are correct on input.
		Status = Fv->ReadSection (
		          Fv,
                  FileNameGuid,
                  EFI_SECTION_RAW,
                  0,
                  Image,
                  ImageSize,
                  &AuthenticationStatus
                  );

		if (!EFI_ERROR (Status))
		{
//cppcheck-suppress autovarInvalidDeallocation
			MemFreePointer ((VOID **)&FvHandles);
			return EFI_SUCCESS;
		}
		else if (EFI_BUFFER_TOO_SMALL == Status) // ImageSize updated to needed size so return
		{
//cppcheck-suppress autovarInvalidDeallocation
			MemFreePointer ((VOID **)&FvHandles);
            return EFI_BUFFER_TOO_SMALL;
		}
	}
#endif


	//Avoiding memory leaks in TSE
	gBS->FreePool(FvHandles);
	return EFI_NOT_FOUND;
}

//Support to uninstall the BGRT on legacy boot starts
//<AMI_PHDR_START>
//-------------------------------------------------------------------------------------------------------------
// Procedure:	UninstallBgrtWrapper
//
// Description:	Wrapper function to call UninstallBgrtWrapper
//
// Input:	    BOOLEAN
//
// Output:      VOID 
//
//-------------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID UninstallBgrtWrapper (
    )
{
#if CONTRIB_BGRT_TABLE_TO_ACPI
    UninstallBGRT ();
#endif
}


#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
//<AMI_PHDR_START>
//----------------------------------------------------------------------------------------
// Procedure:	CheckAdvShiftState
//
// Description:	Checks the input shift state with the condition shift state
//
// Input:		UINT32 = Key shift state obtained from console input devices
//              UINT32 = Shift state condition to match with input key shift state
//
// Output:		BOOLEAN = TRUE => When input and condition shift states matches
//                        FALSE => When input and condition shift states not matches  
//
//-----------------------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN CheckAdvShiftState (UINT32 AmiKeyShiftState, UINT32 CondShiftState)
{
	BOOLEAN 	Result = TRUE;

	AmiKeyShiftState =  AmiKeyShiftState & (~SHIFT_STATE_VALID);
	CondShiftState = CondShiftState & (~SHIFT_STATE_VALID);

	if (AmiKeyShiftState == CondShiftState)		
	{
		goto DONE;
	}
	else
	{
		Result = FALSE;
		//If condition shift state has both the shift key set then checking for any one pressed
		if ((CondShiftState & RIGHT_LEFT_SHIFT_PRESSED) == RIGHT_LEFT_SHIFT_PRESSED)
		{	
			if (!(AmiKeyShiftState & RIGHT_LEFT_SHIFT_PRESSED))
			{
				goto DONE;
			}
			AmiKeyShiftState &= ~RIGHT_LEFT_SHIFT_PRESSED;			//Clearing the left right bits
			CondShiftState &= ~RIGHT_LEFT_SHIFT_PRESSED;
		}
		//If condition shift state has both the Ctrl key set then checking for any one pressed
		if ((CondShiftState & RIGHT_LEFT_CONTROL_PRESSED) == RIGHT_LEFT_CONTROL_PRESSED)
		{
			if (!(AmiKeyShiftState & RIGHT_LEFT_CONTROL_PRESSED))
			{
				goto DONE;
			}
			AmiKeyShiftState &= ~RIGHT_LEFT_CONTROL_PRESSED;
			CondShiftState &= ~RIGHT_LEFT_CONTROL_PRESSED;
		}
		//If condition shift state has both the Alt key set then checking for any one pressed
		if ((CondShiftState & RIGHT_LEFT_ALT_PRESSED) == RIGHT_LEFT_ALT_PRESSED)
		{
			if (!(AmiKeyShiftState & RIGHT_LEFT_ALT_PRESSED))
			{
				goto DONE;
			}
			AmiKeyShiftState &= ~RIGHT_LEFT_ALT_PRESSED;
			CondShiftState &= ~RIGHT_LEFT_ALT_PRESSED;
		}
		//If condition shift state has both the logo key set then checking for any one pressed
		if ((CondShiftState & RIGHT_LEFT_LOGO_PRESSED) == RIGHT_LEFT_LOGO_PRESSED)
		{
			if (!(AmiKeyShiftState & RIGHT_LEFT_LOGO_PRESSED))
			{
				goto DONE;
			}
			AmiKeyShiftState &= ~RIGHT_LEFT_LOGO_PRESSED;
			CondShiftState &= ~RIGHT_LEFT_LOGO_PRESSED;
		}
		if (CondShiftState == AmiKeyShiftState)
		{
			Result = TRUE;
		}					
	}
DONE:
	return Result;
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GOPSetScreenResolutionHook
//
// Description:	Hook function to set GOPScreen Resolution. This function can be overriden.
//
// Input:	UINTN *Width, UINTN *Height, UINT32 Index
//
// Output:	EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_GOPSetScreenResolutionHook
EFI_STATUS GOPSetScreenResolutionHook(UINTN *Width, UINTN *Height, UINT32 Index)
{
	return EFI_SUCCESS;
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	LaunchHotKeyBootOption
//
// Description:	Board module hook for LaunchHotKeyBootOption function
//
// Input:		BOOT_FLOW *
//
// Output:		EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_LaunchHotKeyBootOption
EFI_STATUS LaunchHotKeyBootOption (BOOT_FLOW *Bflow)
{
    if (-1 != gHotKeyBootOption)
    {
        ProcessProceedToBootNowHook();
        return (BootLaunchBootOption ((UINT16)gHotKeyBootOption, NULL, 0) );
    }
    return EFI_NOT_FOUND;
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	DriverHealthSystemReset
//
// Description:	Board module hook for DriverHealthSystemReset function
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_DriverHealthSystemReset
VOID DriverHealthSystemReset (VOID)
{
    CHAR16 *Text = NULL;
    Text = HiiGetString (gHiiHandle, STRING_TOKEN (STR_DRV_HLTH_REBOOT_POST));
    PostManagerDisplayPostMessage (Text);
    if(Text) //For MemoryLeak Fix[Freeing the Memory Allcoated for Text]
    {
//cppcheck-suppress autovarInvalidDeallocation
   	 MemFreePointer((VOID **)&Text);
   	 Text = NULL;
    }
    gBS->Stall (2000000);
    gRT->ResetSystem (EfiResetWarm, EFI_SUCCESS, 0, NULL);
}
#endif

//<AMI_PHDR_START>
//-------------------------------------------------------------------------------------------------------------
// Procedure:	InvalidateStatusInBgrtWrapper
//
// Description:	Wrapper function to call InvalidateStatusInBgrt
//
// Input:	    BOOLEAN
//
// Output:      VOID 
//
//-------------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID InvalidateStatusInBgrtWrapper (VOID)
{
#if CONTRIB_BGRT_TABLE_TO_ACPI
    InvalidateStatusInBgrt ();
#endif
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	CheckandDeactivateSoftkbd
//
// Description:	This function is  called to check and Deactivate the Softkbd
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
void CheckandDeactivateSoftkbd()
{
	 if(TSEMouseIgnoreMouseActionHook() == TRUE)
		TSEStringReadLoopExitHook();
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	LegacyBootFailHook
//
// Description:	Board module hook for LegacyBootFailHook function
//				This function invoked when LoadImage fails. This is already overriden by ESA, so cant be overriden by other module.
//
// Input:		EFI_STATUS => Status returned from CsmBBSLaunchDevicePath
//
// Output:		VOID 
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

#if !OVERRIDE_LegacyBootFailHook
VOID LegacyBootFailHook (EFI_STATUS Status)
{
	UINT8 	Sel;
	UINT16 	OptionToken = STR_CTRL_OK;
    CHAR16	*Title = NULL;
    CHAR16	*Message = NULL;
	AMI_POST_MGR_KEY Key;

	if(EFI_SECURITY_VIOLATION == Status)
	{
		
		CheckandDeactivateSoftkbd ();
#if (!(ESA_BINARY_SUPPORT && defined(ESA_TSE_FULL_SUPPORT )&& (ESA_TSE_FULL_SUPPORT ==0)) && !(defined(BUILD_FOR_ESA) && (ESA_TSE_FULL_SUPPORT == 1)))
		
		SetDesiredTextMode();
		MouseInit();
		ClearScreen( EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );
#endif		
	   Title = HiiGetString (gHiiHandle, STRING_TOKEN (STR_SECBOOT_VIOLATION));
		Message = HiiGetString (gHiiHandle, STRING_TOKEN (STR_SECBOOT_INV_SIGN));
		
		PostManagerDisplayMsgBoxEx (
			Title,
			Message,
			NULL,
			MSGBOX_EX_CATAGORY_ERROR,
			MSGBOX_TYPE_CUSTOM,
			&OptionToken,
			1,
			NULL,
			0,
			&Sel,
			&Key
			);
//cppcheck-suppress autovarInvalidDeallocation
		MemFreePointer( (VOID **)&Title );
//cppcheck-suppress autovarInvalidDeallocation
		MemFreePointer( (VOID **)&Message );
#if (!(ESA_BINARY_SUPPORT && defined(ESA_TSE_FULL_SUPPORT )&& (ESA_TSE_FULL_SUPPORT ==0)) && !(defined(BUILD_FOR_ESA) && (ESA_TSE_FULL_SUPPORT == 1)))
		MouseDestroy(); 
#endif		
	} 
}
#endif

#if (OVERRIDE_LegacyBootFailHook && TSE_BUILD <= 0x1264)
VOID LegacyBootFailHook (EFI_STATUS Status)
{
	UINT8 	Sel;
	UINT16 	OptionToken = STR_CTRL_OK;
    CHAR16	*Title = NULL;
    CHAR16	*Message = NULL;
	AMI_POST_MGR_KEY Key;

	if(EFI_SECURITY_VIOLATION == Status)
	{
//		MouseInit();
		CheckandDeactivateSoftkbd (); //Disabling any softkbd activated while showing msgbox
		
		//SetDesiredTextMode();			
	   Title = HiiGetString (gHiiHandle, STRING_TOKEN (STR_SECBOOT_VIOLATION));
		Message = HiiGetString (gHiiHandle, STRING_TOKEN (STR_SECBOOT_INV_SIGN));
		//ClearScreen( EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );
		PostManagerDisplayMsgBoxEx (
			Title,
			Message,
			NULL,
			MSGBOX_EX_CATAGORY_ERROR,
			MSGBOX_TYPE_OK,
			&OptionToken,
			1,
			NULL,
			0,
			&Sel,
			&Key
			);
		if(Title)//For MemoryLeak Fix[Freeing Memory Allocated For Title]
		{
			MemFreePointer((VOID **)&Title);
			Title = NULL;
		}
		if(Message)//For MemoryLeak Fix[Freeing Memory Allocated For Message]
		{
			MemFreePointer((VOID **)&Message);
			Message = NULL;
		}
	//	MouseDestroy(); 
	} 
}
#endif
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	UefiBootFailHook
//
// Description:	Board module hook for UefiBootFailHook function
//				This function invoked when LoadImage fails
//				This is already overriden by ESA so cant be overriden by other modules.
//
// Input:		EFI_STATUS => Status returned from LoadImage
//
// Output:		VOID 
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_UefiBootFailHook
VOID UefiBootFailHook (EFI_STATUS Status)
{
	UINT8 	Sel;
	UINT16 	OptionToken = STR_CTRL_OK;
    CHAR16	*Title = NULL;
    CHAR16	*Message = NULL;
	AMI_POST_MGR_KEY Key;

	if ((EFI_SECURITY_VIOLATION == Status) || (EFI_ACCESS_DENIED == Status))
	{
		CheckandDeactivateSoftkbd ();

#if (!(ESA_BINARY_SUPPORT && defined(ESA_TSE_FULL_SUPPORT )&& (ESA_TSE_FULL_SUPPORT ==0)) && !(defined(BUILD_FOR_ESA) && (ESA_TSE_FULL_SUPPORT == 1)))
	
		SetDesiredTextMode();
	    MouseInit();		
		ClearScreen( EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );
		ClearFlushBuffer(EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY);
#endif
		
		Title = HiiGetString (gHiiHandle, STRING_TOKEN (STR_SECBOOT_VIOLATION));
		Message = HiiGetString (gHiiHandle, STRING_TOKEN (STR_SECBOOT_INV_SIGN));
		PostManagerDisplayMsgBoxEx (
			Title,
			Message,
			NULL,
			MSGBOX_EX_CATAGORY_ERROR,
			MSGBOX_TYPE_CUSTOM,
			&OptionToken,
			1,
			NULL,
			0,
			&Sel,
			&Key
			);
//cppcheck-suppress autovarInvalidDeallocation
		MemFreePointer( (VOID **)&Title );
//cppcheck-suppress autovarInvalidDeallocation
		MemFreePointer( (VOID **)&Message );
		InvalidateStatusInBgrtWrapper ();
#if (!(ESA_BINARY_SUPPORT && defined(ESA_TSE_FULL_SUPPORT )&& (ESA_TSE_FULL_SUPPORT ==0)) && !(defined(BUILD_FOR_ESA) && (ESA_TSE_FULL_SUPPORT == 1)))
		MouseDestroy(); 
#endif
	} 
}
#endif

#if (OVERRIDE_UefiBootFailHook && TSE_BUILD <= 0x1264)
VOID UefiBootFailHook (EFI_STATUS Status)
{
	UINT8 	Sel;
	UINT16 	OptionToken = STR_CTRL_OK;
    CHAR16	*Title = NULL;
    CHAR16	*Message = NULL;
	AMI_POST_MGR_KEY Key;

	if ((EFI_SECURITY_VIOLATION == Status) || (EFI_ACCESS_DENIED == Status))
	{
		CheckandDeactivateSoftkbd (); //Disabling any softkbd activated while showing msgbox			
		Title = HiiGetString (gHiiHandle, STRING_TOKEN (STR_SECBOOT_VIOLATION));
		Message = HiiGetString (gHiiHandle, STRING_TOKEN (STR_SECBOOT_INV_SIGN));
		PostManagerDisplayMsgBoxEx (
			Title,
			Message,
			NULL,
			MSGBOX_EX_CATAGORY_ERROR,
			MSGBOX_TYPE_OK,
			&OptionToken,
			1,
			NULL,
			0,
			&Sel,
			&Key
			);
		if(Title)//For MemoryLeak Fix[Freeing the Memory Allocated For Title]
		{
			MemFreePointer((VOID **)&Title);
			Title = NULL;
		}
		if(Message)//For MemoryLeak Fix[Freeing the Memory Allocated For Message]
		{
			MemFreePointer((VOID **)&Message);
			Message = NULL;
		}
		InvalidateStatusInBgrtWrapper ();					//Since mode changed invalidating status field in BGRT table. 
	} 
}
#endif




//<AMI_PHDR_START>
//------------------------------------------------------------------------------
// Procedure:	IsDriverHealthSupported
//
// Description:	Retrurns DRIVER_HEALTH_SUPPORT token value
//
// Input:	    VOID
//
// Output:      BOOLEAN
//
//-----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN  IsDriverHealthSupported (VOID)
{
#ifdef DRIVER_HEALTH_SUPPORT
    return DRIVER_HEALTH_SUPPORT;
#else
    return 0;					//Defaultly disabled.
#endif
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
// Procedure:	AdvancedRepairSupported
//
// Description:	Returns the SHOW_DRV_HEALTH_BOOT_TIME_SENDFORM token value
//
// Input:	    UINT16
//
// Output:      BOOLEAN
//
//-----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN AdvancedRepairSupported (VOID)
{
#ifdef HONOR_DRVHLTH_CONFIGREQD_ON_BOOTFAIL
	return HONOR_DRVHLTH_CONFIGREQD_ON_BOOTFAIL;
#else
	return 0;
#endif
}

//<AMI_PHDR_START>
//-----------------------------------------------------------------------------------------
// Procedure:		UpdategScreenParams
//
// Description:		Verifies and corrects the gScreen params with the current uni strings
//				
// Input:		    VOID
//
// Output:		    VOID
//
//-----------------------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID UpdategScreenParams (VOID)
{

}

/*
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetExtendedLogoType
//
// Description:	function to get the type of extended logo
//
// Input:		UINT8 *ImageData
//
// Output:		LOGO_TYPE
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
LOGO_TYPE GetExtendedLogoType(UINT8 *ImageData)
{
	return Unsupported_Logo;
}
*/

//<AMI_PHDR_START>
//-------------------------------------------------------------------------------------------------------------
// Procedure:	GetACPIOEMID
//
// Description:	Returns the ACPI OEM ID
//
// Input:	VOID
//
// Output:	UINT8 * => OEM ID String
//
//-------------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT8 *GetACPIOEMID (VOID)
{
#ifdef T_ACPI_OEM_ID
    return (UINT8 *)CONVERT_TO_STRING (T_ACPI_OEM_ID);
#else
    return 0;
#endif
}

//<AMI_PHDR_START>
//-------------------------------------------------------------------------------------------------------------
// Procedure:	GetACPIOEMTableID
//
// Description:	Returns the ACPI OEM Table ID
//
// Input:	VOID
//
// Output:	UINT8 * => OEM Table ID String
//
//-------------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT8 *GetACPIOEMTableID (VOID)
{
#ifdef ACPI_OEM_TBL_ID_MAK
	return (UINT8 *)&OemTblIdMak; //ACPI_OEM_TBL_ID_MAK
#else
    return 0;
#endif  
}

//<AMI_PHDR_START>
//-------------------------------------------------------------------------------------------------------------
// Procedure:	GetACPIOEMRevision
//
// Description:	Returns the ACPI OEM Revision
//
// Input:	VOID
//
// Output:  UINT32 => ACPI OEM Revision	
//
//-------------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT32 GetACPIOEMRevision (VOID)
{
#ifdef ACPI_OEM_REV
    return ACPI_OEM_REV;
#else
    return 0;
#endif
}

//<AMI_PHDR_START>
//-------------------------------------------------------------------------------------------------------------
// Procedure:	ContribBGRTTableToAcpi
//
// Description:	Wrapper function to call ConvertBmpandAddBGRT
//
// Input:	    BOOLEAN
//
// Output:      VOID 
//
//-------------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID ContribBGRTTableToAcpi (
	BOOLEAN	GifImagePresence
    )
{
#if CONTRIB_BGRT_TABLE_TO_ACPI
    ConvertBmpandAddBGRT (GifImagePresence);
#endif
}


//<AMI_PHDR_START>
//-------------------------------------------------------------------------------------------------------------
// Procedure:	GetTseBuildVersion
//
// Description:	Function to fill the TSE build information
//
// Input:	    UINTN *TseMajor, UINTN *TseMinor, UINTN *TseBuild
//
// Output:      VOID 
//
//-------------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID GetTseBuildVersion(UINTN *TseMajor, UINTN *TseMinor, UINTN *TseBuild)
{
	*TseMajor = TSE_MAJOR;
	*TseMinor = TSE_MINOR;
	*TseBuild = TSE_BUILD;
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsBootOptionsGroupingEnabled
//
// Description:	Returns the value for grouping the boot options
//
// Input:		void
//
// Output:		UINT8 - Value for grouping boot options
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

UINT8   IsBootOptionsGroupingEnabled (void)
{
#ifdef GROUP_BOOT_OPTIONS_BY_TAG
    return ((UINT8)GROUP_BOOT_OPTIONS_BY_TAG);
#else              
    return 1;        //In older version grouping is defaultly enabled
#endif
}


//<AMI_PHDR_START>
//--------------------------------------------------------------------------------------
// Procedure:	UpdatePasswordToNonCaseSensitive
//
// Description:	function to update the given password to non case sensitive
//				Copied from TseLite\PopupPassword.c, used in Hddpassword\HddPassword.c
//
// Input:	CHAR16 *Password, UINTN PwdLength
//
// Output:	VOID
//
//-------------------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID UpdatePasswordToNonCaseSensitive(CHAR16 *Password, UINTN PwdLength)
{
	UINTN Idx;
	for ( Idx = 0; Idx < PwdLength; Idx++ )
		Password[Idx] = ((Password[Idx]>=L'a')&&(Password[Idx]<=L'z'))?(Password[Idx]+L'A'-L'a'):Password[Idx];
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsSetupHideBiosSignOnMsg
//
// Description:	Returns the value for hiding the bios signon msg
//
// Input:		void
//
// Output:		UINT8 - Value for hiding bios signon msg
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

UINT8   IsSetupHideBiosSignOnMsg (void)
{
#ifdef SETUP_HIDE_BIOS_SIGNON_MESSAGE2
    return ((UINT8)SETUP_HIDE_BIOS_SIGNON_MESSAGE2);
#else              
    return 0;        //In older version no chance for hiding sign on msg
#endif
}

// Set Password Popup Window and PopupTextBox color
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetPasswordPopupTextBoxColor
//
// Description:	Function to Get PasswordPopupTextBox Color
//
// Input:		VOID
//
// Output:		
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT8 GetPasswordPopupTextBoxColor(VOID)
{
#if TSE_STYLE_GTSE_BIN_SUPPORT
	return (EFI_BACKGROUND_BLACK | EFI_WHITE);//For GTSE
#else
	return (EFI_BACKGROUND_LIGHTGRAY | EFI_BLUE);//For TSE
#endif
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetPasswordPopupWindowColor
//
// Description:	Function to Get PasswordPopupWindow Color
//
// Input:		VOID
//
// Output:		
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT8 GetPasswordPopupWindowColor(VOID)
{
#if TSE_STYLE_GTSE_BIN_SUPPORT
	return (EFI_BACKGROUND_LIGHTGRAY | EFI_WHITE);//For GTSE
#else
	return (EFI_BACKGROUND_BLUE | EFI_WHITE);//For TSE
#endif
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetPasswordReportInboxcolor
//
// Description:	Function to Get PasswordReportInBox Color
//
// Input:		VOID
//
// Output:		
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT8 GetPasswordReportInboxcolor(VOID)
{
#if TSE_STYLE_GTSE_BIN_SUPPORT
	return (EFI_BACKGROUND_LIGHTGRAY | EFI_WHITE);//For GTSE IDE security password dialog label name displayed in text field 
#else
	return (EFI_BACKGROUND_BLUE | EFI_WHITE);//For TSE
#endif	
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	SetDriverHealthCount
//
// Description:	Sets the DriverHealthCount and DriverHlthEnable variables
//
// Input:	VOID
//
// Output:	VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID SetDriverHealthCount (VOID)
{
	//Empty function for BootOnly
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	MainSetupLoopHook
//
// Description:	 Set OVERRIDE_MainSetupLoopHook to 1, it will check for EsaTseInterface, set the necessary boot/drivers data to ESA
//				and launch ESA.
//
// Input:	VOID
//
// Output:	EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_MainSetupLoopHook
EFI_STATUS MainSetupLoop( VOID );
VOID StopClickEvent(VOID);
extern ESA_INTERFACES_FOR_TSE	*gEsaInterfaceForTSE;
VOID UpdateGoPUgaDraw( VOID );
extern BOOLEAN gLaunchOtherSetup;
extern EFI_STATUS InitEsaTseInterfaces (void);
EFI_STATUS MainSetupLoopHook( VOID )
{
	EFI_STATUS 	Status = EFI_SUCCESS;
	
	StopClickEvent();// Mouse and SoftKbd does not work after displaying "No option to boot to" in POST

	Status =	InitEsaTseInterfaces ();
	
	if (!EFI_ERROR (Status))
	{
		//Set the tse data to esa
		Status = gEsaInterfaceForTSE->EsaTseSetGetVariables (BOOTDATA,1, (void**)&gBootData, &gBootOptionCount);
		Status = gEsaInterfaceForTSE->EsaTseSetGetVariables (DRIVERDATA,1, (void**)&gDriverData, &gDriverOptionCount);
		
		if (!EFI_ERROR (Status))
		{
			gLaunchOtherSetup = TRUE;
			gEsaInterfaceForTSE->LaunchEsaSetup ();
			gLaunchOtherSetup = FALSE;
			Status = gEsaInterfaceForTSE->EsaTseSetGetVariables (BOOTDATA,0, (void**)&gBootData, &gBootOptionCount);				//Get the data from ESA
			Status = gEsaInterfaceForTSE->EsaTseSetGetVariables (DRIVERDATA,0, (void**)&gDriverData, &gDriverOptionCount);
			Status = gEsaInterfaceForTSE->EsaTseSetGetVariables (TableKey, 0, 0, (UINTN*)&gTableKey);
		}
	}
	else
	{
		return MainSetupLoop();
	}
	return EFI_SUCCESS;
}
//	return MainSetupLoop();
//}
#endif


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetAMITSEVariableLocal
//
// Description:	function to get the local NvRam variable
//
// Input:	AMITSESETUP **mSysConf, UINT8 **setup, UINTN *VarSize
//
// Output:	void
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID GetAMITSEVariableLocal(AMITSESETUP **mSysConf, UINT8 **setup, UINTN *VarSize)
{
    EFI_GUID amitsesetupGuid = AMITSESETUP_GUID;
	*mSysConf = HelperGetVariable (0, L"AMITSESetup", &amitsesetupGuid, NULL, VarSize);
}


//<AMI_PHDR_START>
//------------------------------------------------------------------------------
// Procedure:	IsBGRTSupported
//
// Description:	Retrurns CONTRIB_BGRT_TABLE_TO_ACPI token value
//
// Input:	    VOID
//
// Output:      BOOLEAN
//
//-----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN  IsBGRTSupported (VOID)
{
#ifdef CONTRIB_BGRT_TABLE_TO_ACPI
    return CONTRIB_BGRT_TABLE_TO_ACPI;	//Default is ENABLE
#else
    return FALSE;					
#endif    
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	SetPwdKeyboardLayout
//
// Description:	function to initialize SetKeyboardLayout
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID SetPwdKeyboardLayout(VOID)
{

}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	ResetPwdKeyboardLayout
//
// Description:	function to exit ResetKeyboardLayout and reset with default keyboard layout
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID ResetPwdKeyboardLayout(VOID)
{
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
// Procedure:	IsDelayLogoTillInputSupported
//
// Description:	Retrurns SETUP_DELAY_LOGO_TILL_INPUT token value
//
// Input:	    VOID
//
// Output:      BOOLEAN
//
//-----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN  IsDelayLogoTillInputSupported (VOID)
{
#ifdef SETUP_DELAY_LOGO_TILL_INPUT
	return SETUP_DELAY_LOGO_TILL_INPUT;
#else
	return 0;
#endif
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
// Procedure:	GetNotifyMaskValue
//
// Description:	Retrurns notify mask vaule
//
// Input:	    VOID
//
// Output:      BOOLEAN
//
//-----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT32  GetNotifyMaskValue (VOID)
{
//#if AMITSE_SOFTKBD_SUPPORT
	return SOMETHING;
/*#else
	return (SOMETHING & (~NOTIFY_MASK_MOUSE_DRIVER));
#endif*/
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   TseIgnoreKeyForFastBoot
//
// Description: Function to return FastBoot is ENABLED or DISABLED
//
// Parameter:   VOID
//
// Return value: BOOLEAN
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN TseIgnoreKeyForFastBoot()
{
#if TSE_IGNORE_KEY_FOR_FASTBOOT
	UINT32 *currentBootFlow;
	UINTN size = 0;

	currentBootFlow = VarGetNvramName( L"BootFlow", &_gBootFlowGuid, NULL, &size );	
	if (currentBootFlow != NULL  && *currentBootFlow == BOOT_FLOW_CONDITION_FAST_BOOT)
	{
//cppcheck-suppress autovarInvalidDeallocation
		MemFreePointer( (VOID **)&currentBootFlow );
		return TRUE;
	}	
	else
	{
		if (currentBootFlow)
		{
//cppcheck-suppress autovarInvalidDeallocation
			MemFreePointer ((VOID **)&currentBootFlow );
		}
		return FALSE;
	}
#else
 	return FALSE;
#endif	
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
// Procedure:	IsTSECursorSupport
//
// Description:	Function to return TSE_CURSOR_SUPPORT token value
//
// Input:	    VOID
//
// Output:      BOOLEAN
//
//-----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN  IsTSECursorSupport (VOID)
{
#ifdef TSE_CURSOR_SUPPORT
	return TSE_CURSOR_SUPPORT;
#else
	return 0;
#endif
}

//<AMI_PHDR_START>
//-----------------------------------------------------------------------------------------------------
// Procedure:		OsUpdateCapsuleWrap
//
// Description:	Dispalys the image obtained form OS Update and calls the capsule to update
//
// Input:	    	BOOT_FLOW *
//
// Output:      	EFI_STATUS - EFI_SUCCESS -> Capsule update is success
//									 	!EFI_SUCCESS -> Fault happenend in capsule update
//
//------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_OsUpdateCapsuleWrap
TSE_POST_STATUS	EFIAPI PostManagerGetPostStatus(VOID);
extern EFI_GRAPHICS_OUTPUT_PROTOCOL *gGOP;
LOGO_TYPE GetLogoType(UINT8 *ImageData);
EFI_STATUS OsUpdateCapsuleWrap (BOOT_FLOW *bootFlowPtr)
{
    EFI_STATUS  Status = EFI_SUCCESS;
#if SUPPORT_ESRT
    UINTN HorizontalResolution = 0;
    UINTN VerticalResolution = 0;
    EFI_GUID    ReflashGuid = EFI_REFLASH_PROTOCOL_GUID;
    UINT8       *ImageData = NULL;
    UINTN       ImageSize       = 0;
    UINTN       CoordinateX     = 0;
    UINTN       CoordinateY     = 0;
    UINTN       Width           = 0;
    UINTN       Height          = 0;
    UINTN           LogoType        = 0;
    UINTN           UgaBltSize      = 0;
    UINTN           unBufferWidth   = 0;
    EFI_BADGING_DISPLAY_ATTRIBUTE Attribute;
    EFI_UGA_PIXEL                   *UgaBlt = NULL;
    EFI_REFLASH_PROTOCOL            *ReFlash = NULL;

    SETUP_DEBUG_TSE ("\nEntering OsUpdateCapsuleWrap");
    Status = gBS->LocateProtocol (&ReflashGuid, NULL, (VOID**)&ReFlash);
    if (!EFI_ERROR (Status))
    {
        Status = ReFlash->GetDisplayImage (ReFlash, &CoordinateX,  &CoordinateY, (VOID**)&ImageData);       //Recovery module have to allocate and send the image data
        if (!EFI_ERROR (Status))                                                                                        //TSE wont free the ImageData
        {                                                                                                                       //Recovery module have to provide the X,Y coordinates too
            Attribute = EfiBadgingDisplayAttributeCustomized;   //and wont free the memory
            Height = 0;
            Width = 0;
            LogoType = GetLogoType (ImageData);

            if (BMP_Logo ==  LogoType)          //Draw only for BMP image
            {
                Status = ConvertBmpToUgaBltWrapper(
                        ImageData,
                        ImageSize,
                        (VOID**)&UgaBlt,
                        &UgaBltSize,
                        &Height,
                        &Width );
                if (!EFI_ERROR (Status)) 
                {
                    unBufferWidth = Width;
                    //this needs to be customized if the gif used is interfering with reflash
                    //they may want to stop animation or move the coordinates
                    /*
                    if(GifImageFlag) 
                    {   
                        StopGIFTimer();
                        GifImageFlag = FALSE;
                    } */

                    if ( gGOP)
                    {

                        gGOP->Blt (
                                gGOP,
                                UgaBlt,
                                EfiBltBufferToVideo,
                                0, 0,
                                CoordinateX, CoordinateY,
                                Width, Height,
                                unBufferWidth * sizeof (EFI_UGA_PIXEL)
                        );
                    }


                    SETUP_DEBUG_TSE ("\nDrawing Reflash logo, size (%d x %d) at (%d, %d)",Width,Height,CoordinateX,CoordinateY);
                    GetScreenResolution(&HorizontalResolution, &VerticalResolution);
                    if (Height<VerticalResolution-CoordinateY-10)
                    { // UINTN x, UINTN y, UINTN w, UINTN h,UINTN delta  
                        PostManagerInitProgressBar( HorizontalResolution/5, 
                                CoordinateY+Height+1,
                                //calculate, put in the middle between logo and the end of the screen 
                                3*HorizontalResolution/5, 
                                10,
                                100);
                    }
                    else  // if it doesn't fit nicely, display at the last 10 px on the bottom of the screen, on top of the logo
                    {   PostManagerInitProgressBar( HorizontalResolution/5, 
                            VerticalResolution - 10, 
                            3*HorizontalResolution/5, 
                            10,
                            100);
                    }
#if TSE_BUILD >= 0x1270
                    SetProgressBarQuiteBootActive(TRUE);
#endif
                    Status = ReFlash->CapUpdProgress (ReFlash);
                }
            }
        }
    }

#endif
   SETUP_DEBUG_TSE ("\nExiting OsUpdateCapsuleWrap");
	return Status;
}
#endif

//<AMI_PHDR_START>		
//----------------------------------------------------------------------------
//
// Procedure:   DrawPostLogoAt0Pos
//
// Description: Retrurns DRAW_POST_LOGO_AT_0POS token value
//
// Parameter:   VOID
//
// Return value: BOOLEAN
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN DrawPostLogoAt0Pos (VOID)
{
#ifdef DRAW_POST_LOGO_AT_0POS
	 return DRAW_POST_LOGO_AT_0POS;	
#else
    return FALSE;
#endif	
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsBootTimeOutValueZero
//
// Description:	function to return  TSE_BOOT_TIME_OUT_AS_ZERO value
//
// Input:		VOID
//
// Output:		BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN IsBootTimeOutValueZero()
{
#ifdef TSE_BOOT_TIME_OUT_AS_ZERO
	return TSE_BOOT_TIME_OUT_AS_ZERO;
#else
	return 0;
#endif  //#if TSE_BOOT_TIME_OUT_AS_ZERO
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
// Procedure:	ShellTextMode
//
// Description:	Returns type of shell text mode
//
// Input:	    VOID
//
// Output:      UINT32
//
//-----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT32  ShellTextMode (VOID)
{// OEM needs Token to assign the display mode of SHELL.
#ifdef SHELL_TEXT_MODE
	return SHELL_TEXT_MODE;
#else
	return 0xFF;
#endif
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetBootTimeOut
//
// Description:	Timeout value from the variable.
//
// Input:		DefaultValue
//
// Output:		Timeout value
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT16 GetBootTimeOutLocal(UINT16 DefaultValue)
{
	UINT16 *TimeOut=NULL, Value = 0;
	UINTN size = 0;

	// Install boot timeout
//	TimeOut = VarGetNvram( VARIABLE_ID_BOOT_TIMEOUT, &size );
	TimeOut  = VarGetNvramName (L"Timeout", &gEfiGlobalVariableGuid, NULL, &size );
	
	if ( TimeOut != NULL )
	{
		Value = *TimeOut;
	}
	else
	{
		Value = DefaultValue;
//		VarSetNvram( VARIABLE_ID_BOOT_TIMEOUT, &Value, sizeof(UINT16) );
		VarSetNvramName (L"Timeout", &gEfiGlobalVariableGuid, EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS, &Value, sizeof(Value));
	}
	
	if(TimeOut) //For MemoryLeak Fix
//cppcheck-suppress autovarInvalidDeallocation
		MemFreePointer((void **) &TimeOut);

	return Value;
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetBootTimeOut
//
// Description:	This function is to return the boot itme out.
//				This function can be overriden by other board module.
//				
// Input:		UINT16 DefaultValue
//
// Output:		UINT16
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_GetBootTimeOut
UINT16 GetBootTimeOutLocal(UINT16 DefaultValue);
UINT16 GetBootTimeOut(UINT16 DefaultValue)
{
	UINT16 Val;

	Val = GetBootTimeOutLocal(SETUP_DEFAULT_TIMEOUT);

	if(Val == 0xFFFF)
		return Val;
	if(SETUP_TIMEOUT_IN_TENTHOFSEC)
		return Val; //timeout Value Calcualted in 1/0 Sec. Value is already in 1/10 Sec.
	else
	{
		//timeout Value Calcualted in 1/0 Sec. Value is in Sec and Multiply by 10 to make 1/10.
		if((65530/10) > Val) // To avoid overflow
			return Val*10; 
		else
			return 0xFFFE; // return Max timeout possible.
	}

}
#endif

#if TSE_BUILD < 0x1278
UINTN   PISpecVersion(VOID)
{
    return 0x00010028;
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   MainSetupLoopInitHook
//
// Description:  Set OVERRIDE_MainSetupLoopInitHook to 1, ESA overrides this and
//				calls main function that initializes the setup Loops for ESA, so it
//				cant be overriden by other module
//
// Input:   VOID
//
// Output:  VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID MainSetupLoopInit(VOID);
VOID MainSetupLoopInitHook ( VOID )
{	// Modified MainSetupLoopInit as module hook for TSE
	MainSetupLoopInit();
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:		IsANSIEscapeCodeSupported
//
// Description:		Returns token value TSE_ANSI_ESC_CODE_SUPPORT
//
// Input:			VOID
//
// Output:			BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN   IsANSIEscapeCodeSupported(VOID)
{
#if TSE_ANSI_ESC_CODE_SUPPORT
	return TSE_ANSI_ESC_CODE_SUPPORT;
#else
	return 0;
#endif
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	ConvertPNGToUgaBltWrapper
//
// Description:	Wrapper function to process ConvertPNGToUgaBlt 
//              functionallity based on SDL token.
//
// Input:		VOID *PNGImage - Pointer to the memory that has the PNG
//						Image that need to be decoded.
//					UINT32 PNGImageSize - Size of the PNG Image
//					OUT VOID **UgaBlt - Two cases
//						Case 1: Memory is expected to be allocated by the callee.
//							Address provided as input should be NULL.
//							pointer that will receive the address of the UGA buffer. 
//							The buffer is allocated by callee.	
//							This buffer need to be freed by the caller. 		
//						Case 2: Memory is allocated by the caller
//					OUT UINT32 *UgaBltSize - Pointer that stores Size of UgaBlt in bytes. 
//						This will be treated as an input. This should have value ZERO for Case 2 above.
//					UINT32 *PixelHeight - Height of UgaBlt/PNG Image in pixels
//					UINT32 *PixelWidth - Width of UgaBlt/PNG Image in pixels
//
// Output:		EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
extern EFI_STATUS ConvertPNGToUgaBlt ( IN VOID *PCXImage, IN UINT32 PCXImageSize, IN OUT VOID **UgaBlt, 
		IN OUT UINT32 *UgaBltSize, OUT UINT32 *PixelHeight, OUT UINT32 *PixelWidth);
EFI_STATUS ConvertPNGToUgaBltWrapper ( 
	IN VOID *PNGImage, 
	IN UINT32 PNGImageSize, 
	IN OUT VOID **UgaBlt, 
	IN OUT UINT32 *UgaBltSize, 
	OUT UINT32 *PixelHeight, 
	OUT UINT32 *PixelWidth)
{
	EFI_STATUS Status = EFI_UNSUPPORTED;

#if SETUP_PNG_LOGO_SUPPORT
	Status = ConvertPNGToUgaBlt ( 
		PNGImage, 
		PNGImageSize, 
		UgaBlt, 
		UgaBltSize, 
		PixelHeight, 
		PixelWidth);
#endif

	return Status;
}

INTN
EfiCompareMem (
  IN VOID     *MemOne,
  IN VOID     *MemTwo,
  IN UINTN    Length
  );
LOGO_TYPE GetGifLogoType(UINT8 *ImageData)
{
#if SETUP_GIF_LOGO_SUPPORT
	if ( 0 == EfiCompareMem(ImageData, "GIF87a", 6) || 0 == EfiCompareMem(ImageData, "GIF89a", 6) )
		return GIF_Logo;
#endif

	return Unsupported_Logo;
}

LOGO_TYPE GetOEMLogoType(UINT8 *ImageData)
{

#if SETUP_OEM_FORMAT_LOGO_SUPPORT
	if(IsOEMLogoType(ImageData))
		return OEM_Format_LOGO;
#endif

	return Unsupported_Logo;
}

LOGO_TYPE GetJPEGLogoType(UINT8 *ImageData)
{

#if SETUP_JPEG_LOGO_SUPPORT
    // Start of Image
    if(0x0D8FF == *((UINT16*)ImageData))
		return JPEG_Logo;
#endif

	return Unsupported_Logo;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	ConvertJPEGToUgaBltWrapper
//
// Description:	Wrapper function to process ConvertJPEGToUgaBlt 
//              functionallity based on SDL token.
//
// Input:	IN VOID *JPEGImage - Pointer to the memory that has the 
//										 JPEG Image that need to be decoded.
//					IN UINT32 JPEGImageSize - Size of the JPEG Image
//					IN OUT VOID **UgaBlt - Two cases
//						Case 1: Memory is expected to be allocated by the callee.
//								Address provided as input should be NULL.
//								pointer that will recieve the address of the UGA buffer.
//								The buffer is allocated by callee.
//								This buffer need to be freed by the caller.
//						Case 2: Memory is allocated by the caller
//					IN OUT UINT32 *UgaBltSize - Pointer that stores Size of UgaBlt 
//						in bytes. This will be treated as an input. This should have 
//						value ZERO for Case 2 above.
//					OUT UINT32 *PixelHeight - Height of UgaBlt/JPEG Image in pixels
//					OUT UINT32 *PixelWidth - Width of UgaBlt/JPEG Image in pixels
//					OUT UINT32 *pun32BufferWidth - Width of UgaBlt/JPEG Buffer
//
// Output:	EFI_SUCCESS	- The image was successfully decoded and placed in the buffer
//					EFI_UNSUPPORTED
//					EFI_BUFFER_TOO_SMALL
//					EFI_OUT_OF_RESOURCES
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
extern EFI_STATUS ConvertJPEGToUgaBlt ( IN VOID *JPEGImage, IN UINT32 JPEGImageSize, IN OUT VOID **UgaBlt, 
		IN OUT UINT32 *UgaBltSize, OUT UINT32 *PixelHeight, OUT UINT32 *PixelWidth, OUT UINT32 *punBufferWidth);
EFI_STATUS ConvertJPEGToUgaBltWrapper ( 
	IN VOID *JPEGImage, 
	IN UINT32 JPEGImageSize, 
	IN OUT VOID **UgaBlt, 
	IN OUT UINT32 *UgaBltSize, 
	OUT UINT32 *PixelHeight, 
	OUT UINT32 *PixelWidth, 
	OUT UINT32 *pun32BufferWidth)
{
	EFI_STATUS Status = EFI_UNSUPPORTED;

#if SETUP_JPEG_LOGO_SUPPORT
	Status = ConvertJPEGToUgaBlt(
                JPEGImage,
                (UINT32)JPEGImageSize,
                UgaBlt,
                (UINT32*)UgaBltSize,
                (UINT32*)PixelHeight,
                (UINT32*)PixelWidth,
                (UINT32*)pun32BufferWidth
                );
#endif 
	
	return Status;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	DoLogoAnimateWrapper
//
// Description:	function to Handle logo animation
//
// Input:		CO_ORD_ATTRIBUTE Attribute, 
//				INTN CoordinateX,INTN CoordinateY
//
// Output:		None
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID DoGifAnimate(CO_ORD_ATTRIBUTE Attribute,INTN CoordinateX,INTN CoordinateY);
VOID DoLogoAnimateWrapper(CO_ORD_ATTRIBUTE Attribute,INTN CoordinateX,INTN CoordinateY)
{

#if SETUP_GIF_LOGO_SUPPORT
	DoGifAnimate(Attribute,CoordinateX,CoordinateY);
#endif

#if SETUP_OEM_FORMAT_LOGO_SUPPORT
	DoOEMLogoAnimate(Attribute,CoordinateX,CoordinateY);
#endif
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	ConvertGifToUgaBltWrapper
//
// Description:	Wrapper function to process ConvertGifToUgaBlt 
//              functionallity based on SDL token.
//
//
// Input:	GifImage      - Pointer to GIF file
//					GifImageSize  - Number of bytes in BmpImage
//					UgaBlt        - Buffer containing UGA version of GifImage.
//					UgaBltSize    - Size of UgaBlt in bytes.
//					PixelHeight   - Height of UgaBlt/BmpImage in pixels
//					PixelWidth    - Width of UgaBlt/BmpImage in pixels
//					GifDelay      -
//
// Output:	EFI_SUCCESS - UgaBlt and UgaBltSize are returned. 
//					EFI_UNSUPPORTED       - GifImage is not a valid *.GIF image
//					EFI_BUFFER_TOO_SMALL  - The passed in UgaBlt buffer is not big enough.
//                          UgaBltSize will contain the required size.
//					EFI_OUT_OF_RESOURCES  - No enough buffer to allocate
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
extern EFI_STATUS ConvertGifToUgaBlt ( IN VOID *GifImage, IN UINTN GifImageSize, IN OUT VOID **UgaBlt, 
		IN OUT UINTN *UgaBltSize, OUT UINTN *PixelHeight, OUT UINTN *PixelWidth, OUT UINTN *GifDelay );;
EFI_STATUS
ConvertGifToUgaBltWrapper (
  IN  VOID      *GifImage,
  IN  UINTN     GifImageSize,
  IN OUT VOID   **UgaBlt,
  IN OUT UINTN  *UgaBltSize,
  OUT UINTN     *PixelHeight,
  OUT UINTN     *PixelWidth,
  OUT BOOLEAN 	*Animate
  )
{
	EFI_STATUS Status = EFI_UNSUPPORTED;
#if SETUP_GIF_LOGO_SUPPORT 
	UINTN 		GifDelay;	

	GifDelay = 0;
	
	Status = ConvertGifToUgaBlt(
                GifImage,
                GifImageSize,
                UgaBlt,
                UgaBltSize,
                PixelHeight,
                PixelWidth,
                &GifDelay
                );
	//the first frame usually doesn't have valid data so we get the
	//second one and set the timer
	if(!EFI_ERROR(Status) )
	{
	    if(GifDelay)
	    {
			*Animate = TRUE;
	    }
	}

#endif
	return Status ;
}

LOGO_TYPE GetPNGLogoType(UINT8 *ImageData)
{

#if SETUP_PNG_LOGO_SUPPORT
	 if ((ImageData[0] == 0x89) && (ImageData[1] == 0x50) && (ImageData[2] == 0x4E ) && (ImageData[3] == 0x47 ) && (ImageData[4] == 0x0D ) && (ImageData[5] == 0x0A ) && (ImageData[6] == 0x1A ) && (ImageData[7] == 0x0A ))
		return PNG_Logo;
#endif

	return Unsupported_Logo;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	ConvertPCXToUgaBltWrapper
//
// Description:	Wrapper function to process ConvertPCXToUgaBlt 
//              functionallity based on SDL token.
//
// Input:		VOID *PCXImage - Pointer to the memory that has the PCX 
//						Image that need to be decoded.
//					UINT32 PCXImageSize - Size of the PCX Image
//					OUT VOID **UgaBlt - Two cases
//						Case 1: Memory is expected to be allocated by the callee.
//							Address provided as input should be NULL.
//							pointer that will receive the address of the UGA buffer. 
//							The buffer is allocated by callee.	
//							This buffer need to be freed by the caller. 		
//						Case 2: Memory is allocated by the caller
//					OUT UINT32 *UgaBltSize - Pointer that stores Size of UgaBlt in bytes. 
//						This will be treated as an input. This should have value ZERO for Case 2 above.
//					UINT32 *PixelHeight - Height of UgaBlt/PCX Image in pixels
//					UINT32 *PixelWidth - Width of UgaBlt/PCX Image in pixels
//
// Output:		EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
extern EFI_STATUS ConvertPCXToUgaBlt ( IN VOID *PCXImage, IN UINT32 PCXImageSize, IN OUT VOID **UgaBlt, 
		IN OUT UINT32 *UgaBltSize, OUT UINT32 *PixelHeight, OUT UINT32 *PixelWidth);
EFI_STATUS ConvertPCXToUgaBltWrapper ( 
	IN VOID *PCXImage, 
	IN UINT32 PCXImageSize, 
	IN OUT VOID **UgaBlt, 
	IN OUT UINT32 *UgaBltSize, 
	OUT UINT32 *PixelHeight, 
	OUT UINT32 *PixelWidth)
{
	EFI_STATUS Status = EFI_UNSUPPORTED;

#if SETUP_PCX_LOGO_SUPPORT
	Status = ConvertPCXToUgaBlt ( 
		PCXImage, 
		PCXImageSize, 
		UgaBlt, 
		UgaBltSize, 
		PixelHeight, 
		PixelWidth);
#endif

	return Status;
}

LOGO_TYPE GetPCXLogoType(UINT8 *ImageData)
{

#if SETUP_PCX_LOGO_SUPPORT
	 if (((*ImageData) == 0x0A) && (*(ImageData+2) == 0x01))
		return PCX_Logo;
#endif

	return Unsupported_Logo;
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	ConvertOEMFormatToUgaBltWrapper
//
// Description:	Wrapper function to process ConvertOEMFormatToUgaBlt 
//              functionallity based on SDL token.
//
//
// Input:	OEMImage      - Pointer to GIF file
//					OEMImageSize  	- Number of bytes in BmpImage
//					UgaBlt        	- Buffer containing UGA version of GifImage.
//					UgaBltSize	- Size of UgaBlt in bytes.
//					Height   	- Height of UgaBlt/BmpImage in pixels
//					Width    	- Width of UgaBlt/BmpImage in pixels
//					Animate		-
//
// Output:	EFI_SUCCESS - UgaBlt and UgaBltSize are returned. 
//					EFI_UNSUPPORTED       - GifImage is not a valid *.GIF image
//					EFI_BUFFER_TOO_SMALL  - The passed in UgaBlt buffer is not big enough.
//                          		UgaBltSize will contain the required size.
//					EFI_OUT_OF_RESOURCES  - No enough buffer to allocate
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS ConvertOEMFormatToUgaBltWrapper ( IN VOID *OEMImage, IN UINT32 OEMImageSize, IN OUT VOID **UgaBlt, 
		IN OUT UINT32 *UgaBltSize, OUT UINT32 *Height, OUT UINT32 *Width, BOOLEAN * Animate)
{
	EFI_STATUS Status = EFI_UNSUPPORTED;

#if SETUP_OEM_FORMAT_LOGO_SUPPORT
            Status = ConvertOEMFormatToUgaBlt(
                                ImageData,
            			(UINT32)ImageSize,
            			UgaBlt,
            			(UINT32*)UgaBltSize,
            			(UINT32*)Height,
            			(UINT32*)Width,
				Animate
				);
#endif
	return Status ;
}

//<AMI_PHDR_START>
//-----------------------------------------------------------------------------------------------------
// Procedure:		LaunchSecondaryPath
//
// Description:	Launches default image from the path \EFI\BOOT\BOOT{machine type short-name}.EFI
//
// Input:	    	CHAR16 *
//
// Output:      	EFI_STATUS - EFI_SUCCESS -> If default image loaded successfully
//									 	!EFI_SUCCESS -> If default image not loaded successfully
//
//------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
extern EFI_STATUS LaunchSecBootPathFromEnabledDevs (CHAR16 *FileName);
#if !OVERRIDE_LaunchSecondaryBootPath
EFI_STATUS LaunchSecondaryBootPath (CHAR16 *FileName)
{
#if SECONDARY_BOOT_FROM_ENABLED_DEVICES
	return LaunchSecBootPathFromEnabledDevs (FileName);		//If user need to boot the default image from only enabled devices
#else																			//Default case
	return BootLaunchFilename (FileName);	            		// loads the default image from any of the file system
#endif
}
#endif



BOOLEAN SetupDebugKeyHandler(UINT16 ItemIndex, UINT16 Unicode, CHAR16 *Value)
{
	return FALSE;
}

VOID StyleOverRideComponent(VOID)
{
	
}

EFI_STATUS TSEMouseListBoxScrollBarMove(  void *listbox, BOOLEAN bScrollUp, UINT16 Size )
{
	return EFI_UNSUPPORTED;
}

EFI_STATUS TSEMouseListBoxHandleAction( void *listbox, void *Data)
{
	return EFI_UNSUPPORTED;
}

EFI_STATUS TSEMouseFrameHandleAction( void *frame, void *action, void **control )
{
	return EFI_UNSUPPORTED;
}

EFI_STATUS TSEMouseScrollBarMove( void *frame, BOOLEAN bScrollUp, UINT32 Size )
{
	return EFI_UNSUPPORTED;
}

EFI_STATUS TSEMouseMenuHandleAction( void *menu, void *Data )
{
	return EFI_UNSUPPORTED;
}

EFI_STATUS TSEMouseMsgBoxHandleAction( void *msgbox, void *Data,BOOLEAN * pRedraw)
{
	return EFI_UNSUPPORTED;
}

// Providing defaults through sdl tokens starts
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:		TseDefaultSetupPasswordSupported
//
// Description:		Returns token value TSE_DEFAULT_SETUP_PASSWORD_SUPPORT
//
// Input:			VOID
//
// Output:			BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN TseDefaultSetupPasswordSupported (void)
{
#ifdef TSE_DEFAULT_SETUP_PASSWORD_SUPPORT
	return TSE_DEFAULT_SETUP_PASSWORD_SUPPORT;
#else
	return FALSE;
#endif
}

//<AMI_PHDR_START>
//-------------------------------------------------------------------------------------------------------------
// Procedure:	GetTseBuildYear
//
// Description:	Function to fill the TSE build Year
//
// Input:	    UINT16 *TseBuildYear
//
//
// Output:      VOID 
//
//-------------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
#define Str2No(A)	(A - '0')
VOID GetTseBuildYear(UINT16 *TseBuildYear)
{
	CHAR8 BuildYear[5]=FOUR_DIGIT_YEAR;
	*TseBuildYear=(Str2No(BuildYear[0])*0x1000+Str2No(BuildYear[1])*0x100+Str2No(BuildYear[2])*0x10+Str2No(BuildYear[3]));
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
// Procedure:	IsTSEMultilineControlSupported
//
// Description:	Retrurns TSE_MULTILINE_CONTROLS token value
//
// Input:	    VOID
//
// Output:      BOOLEAN
//
//-----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN  IsTSEMultilineControlSupported (VOID)
{
#ifdef TSE_MULTILINE_CONTROLS
    return TSE_MULTILINE_CONTROLS;
#else
    return FALSE;					//Defaultly disabled.
#endif    
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	HelperGetVariable
//
// Description:	This function is the protocol to display messages with
//              attributes in the post screen.
//
// Input:		UINT32 variable :
//				CHAR16 *name
//				EFI_GUID *guid
//				UINT32 *attributes
//				UINTN *size
//
// Output:		Return Status based on errors that occurred in library
//              functions.
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

VOID * HelperGetVariable( UINT32 variable, CHAR16 *name, EFI_GUID *guid, UINT32 *attributes, UINTN *size )
{
	*size = 0;
	if(name == NULL)
	{
		if(variable == VARIABLE_ID_AMITSESETUP){
			    EFI_GUID 	amitsesetupGuid = AMITSESETUP_GUID;
			return VarGetNvramName( L"AMITSESetup", &amitsesetupGuid, attributes, size );
		}
		return NULL;			
	}
	else
		return VarGetNvramName( name, guid, attributes, size );
	
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TSEMouseInitHook
//
// Description:	Hook function which is called when Mouse init is done. 
//
// Input:	VOID
//
// Output:	VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_TSEMouseInitHook
VOID TSEMouseInitHook(VOID)
{
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TSEMouseStopHook
//
// Description:	Hook function which is called when Mouse Stop is done. 
//
// Input:	VOID
//
// Output:	VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_TSEMouseStopHook
VOID TSEMouseStopHook(VOID)
{
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TSEMouseRefreshHook
//
// Description:	Hook function which is called when Mouse Refresh action is done. 
//
// Input:	VOID
//
// Output:	VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_TSEMouseRefreshHook
VOID TSEMouseRefreshHook(VOID)
{
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TSEMouseStartHook
//
// Description:	Hook function which is called when Mouse start action is done. 
//
// Input:	VOID
//
// Output:	VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_TSEMouseStartHook
VOID TSEMouseStartHook(VOID)
{
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TSEMouseDestroyHook
//
// Description:	Hook function which is called when Mouse Destory is done. 
//
// Input:	VOID
//
// Output:	VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_TSEMouseDestoryHook
VOID TSEMouseDestroyHook(VOID)
{
}
#endif


extern EFI_DEVICE_PATH_PROTOCOL *_BootBuildFileDevicePath( UINT32 *, CHAR16 *);
extern EFI_STATUS _BootLaunchDevicePath( EFI_DEVICE_PATH_PROTOCOL *DevicePath, VOID *Options, UINTN OptionSize, BOOLEAN ValidBootOption );

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
// Procedure:	FindDevPathTotLength
//
// Description: Find the length of the complete device path	
//
// Input:	    EFI_DEVICE_PATH_PROTOCOL *
//
// Output:      UINTN	
//
//-----------------------------------------------------------------------------
//<AMI_PHDR_END>

UINTN FindDevPathTotLength (EFI_DEVICE_PATH_PROTOCOL *DevPath)
{
	EFI_DEVICE_PATH_PROTOCOL *TempDevPath = DevPath;
	UINTN TotalLength = sizeof (EFI_DEVICE_PATH_PROTOCOL);

	while (!isEndNode (TempDevPath))
	{
		TotalLength += NODE_LENGTH (TempDevPath);
		TempDevPath = NEXT_NODE (TempDevPath);
	}
	return TotalLength;
}

//<AMI_PHDR_START>
//-----------------------------------------------------------------------------------------------------
// Procedure:		BootDevPathMatchEnabled
//
// Description:	Checks whether the input device path matches exactly with any of the boot options
//						device path. This will be useful for USB, Floppy....
//
// Input:	    	EFI_DEVICE_PATH_PROTOCOL *
//
// Output:      	BOOLEAN - TRUE - Device path matched and the corresponding boot option is enabled
//									 FALSE - Device path matched and the corresponding boot option is disbled
//
//------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN BootDevPathMatchEnabled (EFI_DEVICE_PATH_PROTOCOL *DevicePath)
{
	UINTN iIndex = 0;
//	UINTN CmpLength = 0; Not used
	EFI_DEVICE_PATH_PROTOCOL *TempDevPath = DevicePath;
	
	while (!isEndNode (TempDevPath))
	{
		if ((MEDIA_DEVICE_PATH == TempDevPath->Type) && (MEDIA_FILEPATH_DP == TempDevPath->SubType))
		{
			for (iIndex = 0; iIndex < gBootOptionCount; iIndex ++)
			{
				if (((UINTN)TempDevPath - (UINTN)DevicePath) <= FindDevPathTotLength (gBootData [iIndex].DevicePath))
				{
					if (!MemCmp (DevicePath, gBootData [iIndex].DevicePath, (UINTN)TempDevPath - (UINTN)DevicePath))
					{
						if (!gBootData [iIndex].Active)
						{
							return FALSE;
						}
					}
				}
			}
			break;
		}
		TempDevPath = NEXT_NODE (TempDevPath);
	}
	return TRUE;					//If nothing matched then boot from that device path
}

//<AMI_PHDR_START>
//-----------------------------------------------------------------------------------------------------
// Procedure:		MediaDevPathMatchEnabled
//
// Description:	Checks whether the input device path matches with any of the boot options
//						media device path. This will be useful for drives with partition.
//
// Input:	    	EFI_DEVICE_PATH_PROTOCOL *
//
// Output:      	BOOLEAN - TRUE - Device path matched and the corresponding boot option is enabled
//									 FALSE - Device path matched and the corresponding boot option is disbled
//
//------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN MediaDevPathMatchEnabled (EFI_DEVICE_PATH_PROTOCOL *DevicePath)
{
	UINTN 	iIndex = 0;
	UINTN 	CmpLength = 0;
	EFI_DEVICE_PATH_PROTOCOL *TempDevPath = DevicePath;

	while (!isEndNode (TempDevPath))
	{
		if ((MEDIA_DEVICE_PATH == TempDevPath->Type) && (MEDIA_HARDDRIVE_DP == TempDevPath->SubType))
		{
			CmpLength = NODE_LENGTH (TempDevPath);
			break;
		}
		TempDevPath = NEXT_NODE (TempDevPath);
	}
	if (CmpLength)
	{	
		for (iIndex = 0; iIndex < gBootOptionCount; iIndex ++)
		{
			if (CmpLength <= FindDevPathTotLength (gBootData [iIndex].DevicePath))
			{
				if (!MemCmp (TempDevPath, gBootData [iIndex].DevicePath, CmpLength))
				{
					if (!gBootData [iIndex].Active)
					{
						return FALSE;
					}
				}
			}
		}		
	}	
	return TRUE;			//If nothing matched then boot from that device path
}

//<AMI_PHDR_START>
//-----------------------------------------------------------------------------------------------------
// Procedure:		LaunchSecBootPathFromEnabledDevs
//					This is override function. OEM can override default behaviour of this function
//
// Description:		Launches default image from the path \EFI\BOOT\BOOT{machine type short-name}.EFI
//					from the enabled devices in setup.
//
// Input:	    	CHAR16 *
//
// Output:      	EFI_STATUS - EFI_SUCCESS -> If default image loaded successfully
//					!EFI_SUCCESS -> If default image not loaded successfully
//
//------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_LaunchSecBootPathFromEnabledDevs
EFI_STATUS LaunchSecBootPathFromEnabledDevs (CHAR16 *FileName)
{
	EFI_STATUS Status = EFI_UNSUPPORTED;
	UINT32     index = 0;
	
	EFI_DEVICE_PATH_PROTOCOL *devicePath;
	do
	{
		devicePath = _BootBuildFileDevicePath (&index, FileName);
		if (index != (UINT32)-1)
		{
			if ((BootDevPathMatchEnabled (devicePath)) && (MediaDevPathMatchEnabled (devicePath)))
			{
				Status = _BootLaunchDevicePath (devicePath, NULL, 0,FALSE);
			}
		}
//cppcheck-suppress autovarInvalidDeallocation
		MemFreePointer ((VOID **)&devicePath);
	} while ((EFI_ERROR (Status)) && (index != (UINT32)-1));
	return Status;
}
#endif

#if !TSE_FOR_EDKII_SUPPORT
#if !defined(MDE_PKG_VERSION) ||  (MDE_PKG_VERSION < 10)
UINTN EfiStrLen (IN CHAR16   *String);
EFI_STATUS EFIAPI StrCpyS (
  OUT CHAR16       *Destination,
  IN  UINTN        DestMax,
  IN  CONST CHAR16 *Source
  )
{  
    if(DestMax <  EfiStrLen((CHAR16 *)Source))
    {
        MemCpy(Destination,(VOID*)Source,(DestMax * sizeof(CHAR16)));
        Destination[DestMax] =L'\0';
    }
    else
        EfiStrCpy(Destination,(CHAR16 *)Source);

    return EFI_SUCCESS;
}
#endif
#endif

