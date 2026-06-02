//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <AmiDxeLib.h>
#include <OA2RomHoleData.h>
#include <LogoRomHoleData.h>
#include <Protocol\SmmBase.h>
#include <Protocol\DevicePath.h>
#include <Protocol\LoadedImage.h>
#include <Protocol\Decompress.h> 
#include <Protocol\OemBadging.h>
#include <Protocol\FirmwareVolume.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <Library\OEMEMLib.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Flash.h>
#include <Hob.h>
#include <Protocol\FlashProtocol.h>
#include <Protocol\LEMFlashUpdateSmmProtocol.h>
#include "OemBadging.h"
#include <Protocol\RomHoleReplacementProtocol.h>
#include <Library\LEMBoardIdsLib.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
EFI_STATUS
CheckAndGetLogoImage(
  IN  EFI_OEM_BADGING_PROTOCOL              *This,
  IN OUT UINT32                             *Instance,
  OUT EFI_BADGING_FORMAT                    *Format,
  OUT UINT8                                 **ImageData,
  OUT UINTN                                 *ImageSize,
  OUT EFI_BADGING_DISPLAY_ATTRIBUTE         *Attribute,
  OUT UINTN                                 *CoordinateX,   
  OUT UINTN                                 *CoordinateY
);

EFI_STATUS
BadgingGetImage(
  IN  EFI_OEM_BADGING_PROTOCOL              *This,
  IN  OUT UINT32                            *Instance,
  OUT EFI_BADGING_FORMAT                    *Format,
  OUT UINT8                                 **ImageData,
  OUT UINTN                                 *ImageSize,
  OUT EFI_BADGING_DISPLAY_ATTRIBUTE         *Attribute,
  OUT UINTN                                 *CoordinateX,   
  OUT UINTN                                 *CoordinateY   
);

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static EFI_OEM_BADGING_PROTOCOL gOemBadgingProtocol = { CheckAndGetLogoImage };

//static EFI_OEM_BADGING_PROTOCOL gOemBadgingProtocol = { BadgingGetImage };
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

UINT32 mInstanceCount = 0;
#define Xposition 530// OBS on the right

UINT8   LenovoBrandType;
//LEM_D20150814_CZ_logo
 

EFI_OEM_BADGING_PROVIDE_DATA mBadgingData = {
  {EFI_DETAILED_LOGO_FILENAME,
   EfiBadgingFormatBMP,
   EfiBadgingDisplayAttributeCenter,
   0, 0,
   FALSE},
  {EFI_DEFAULT_BMP_LOGO_GUID,
   EfiBadgingFormatGIF, //EfiBadgingFormatBMP,
   EfiBadgingDisplayAttributeCenter,
   0, 0,
   TRUE},
#if defined(NEC_BOARDID_PRESENT) && NEC_BOARDID_PRESENT == 1 
   //NEC BMP
  {NEC_BMP_LOGO_GUID,
   EfiBadgingFormatBMP,
//LEM_D20150814_CZ_LOGOImprove Start 
//   EfiBadgingDisplayAttributeCenter,    
   LemBmpLogoAttribute,
//LEM_D20150814_CZ_LOGOImprove End   
   0, 0,
   FALSE},
#else
    //Lenovo BMP
  {Lenovo_BMP_LOGO_GUID,
   EfiBadgingFormatBMP,
   EfiBadgingDisplayAttributeCenter,
   0, 0,
   FALSE},
#endif
   //LENOVO BMP
  {LENOVO_BMP_LOGO_GUID,
   EfiBadgingFormatBMP,
//LEM_D20150814_CZ_LOGOImprove Start 
//   EfiBadgingDisplayAttributeCenter,    
   LemBmpLogoAttribute,
//LEM_D20150814_CZ_LOGOImprove End   
   0, 0,
   FALSE},
//all types of cpu use only one osb logo start
  {EFI_OEM_BADGING_FILENAME_INTEL,
   EfiBadgingFormatBMP,
//modify... from left-top to right-bottom 
//   EfiBadgingDisplayAttributeLeftTop,
//   Xposition,380,
   EfiBadgingDisplayAttributeRightTop,
   50, 50,
//modify...
   FALSE},
//all types of cpu use only one osb logo end
};

/**
    Procedure: BadgingCommunicateFlashInterface
    Description: 

    @param  IN     UINT8  FunctionNumber,
    @retval  EFI_STATUS
     
**/
/*
EFI_STATUS
BadgingCommunicateFlashInterface(
  VOID* FlashAddress,
  UINTN Size,
  VOID* DataBuffer
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_SMM_COMMUNICATION_PROTOCOL  *gSmmCommunication = NULL;
    VOID                        *CommunicateBuffer = NULL;
    UINTN                       CommunicateBufferSize;
    EFI_SMM_COMMUNICATE_HEADER  *SmmCommunicateHeader;
    BADGING_COMMUNICATE_FLASH_DATA   *BadgingCommunicateFlashData;
    EFI_GUID                    BadgingCommunicateFlashGuid = BADGING_COMMUNICATE_FLASH_GUID;
    
    Status = pBS->LocateProtocol (&gEfiSmmCommunicationProtocolGuid, NULL, (VOID **)&gSmmCommunication);
    if(EFI_ERROR(Status)) return Status;
    
    CommunicateBufferSize = OFFSET_OF(EFI_SMM_COMMUNICATE_HEADER, Data) + sizeof(BADGING_COMMUNICATE_FLASH_DATA);
    Status = pBS->AllocatePool(EfiBootServicesData, CommunicateBufferSize, &CommunicateBuffer);
    if(EFI_ERROR(Status)) return Status;
    MemSet(CommunicateBuffer, CommunicateBufferSize, 0x00);
    
    SmmCommunicateHeader = (EFI_SMM_COMMUNICATE_HEADER *)CommunicateBuffer;
    SmmCommunicateHeader->MessageLength  = sizeof(BADGING_COMMUNICATE_FLASH_DATA);
    pBS->CopyMem(&SmmCommunicateHeader->HeaderGuid, &BadgingCommunicateFlashGuid, sizeof(EFI_GUID));
    
    BadgingCommunicateFlashData = (BADGING_COMMUNICATE_FLASH_DATA *)SmmCommunicateHeader->Data;
    BadgingCommunicateFlashData->Signature = '$BCF';
    BadgingCommunicateFlashData->FlashAddress = (UINT32)FlashAddress;
    BadgingCommunicateFlashData->Size = Size;
    BadgingCommunicateFlashData->DataBuffer = (UINT32)DataBuffer;
    
    Status = gSmmCommunication->Communicate(gSmmCommunication, CommunicateBuffer, &CommunicateBufferSize);
    Status = BadgingCommunicateFlashData->Function_Status;
    
    pBS->FreePool(CommunicateBuffer);  
    
    return Status;
}
*/
/**
    Procedure:   UpdateCheckSumValue
    Description: this routine will update the checksum value to romhole
        
    @param UINT8   RLogoCheckSum,
    @param UINT8   CLogoCheckSum,
    @param UINT8   LogoIndex,
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
UpdateCheckSumValue(
    UINT8   RLogoCheckSum,
    UINT8   CLogoCheckSum,
    UINT8   LogoIndex
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINTN                           DataSize = 0;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;  
    OEM_LOGO_ROMHOLE_STRUCTURE      *LogoDataAddr = NULL;
    
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = gRomHoleReplacementProtocol->GetRomHoleReplacement(RomHoleReplaceMentLogo, &DataSize, &LogoDataAddr);
    if(EFI_ERROR(Status)) return Status;  
    
    LogoDataAddr->OemLogoRomHoleCheckSum.CCheckSum = CLogoCheckSum;
    LogoDataAddr->OemLogoRomHoleCheckSum.RCheckSum = RLogoCheckSum;
    LogoDataAddr->OemLogoRomHoleCheckSum.LogoIndex = LogoIndex;
    
    Status = gRomHoleReplacementProtocol->SetRomHoleReplacement(RomHoleReplaceMentLogo, DataSize, LogoDataAddr);  
    if(EFI_ERROR(Status)) return Status;

    if(LogoDataAddr) pBS->FreePool(LogoDataAddr);
    return EFI_SUCCESS;
}

/**
    Procedure:   ReadLogoImage
    Description: This function will get logo image by FV protocol.
        
    @param[in]EFI_GUID            *Guid,
    @param[in]EFI_SECTION_TYPE    SectionType,
    @param[out]UINT8               **ImageData,
    @param[out]UINTN               *ImageSize
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadSectionByFVProtocol (
  IN    EFI_GUID            *Guid,
  IN    EFI_SECTION_TYPE    SectionType,
  OUT   UINT8               **ImageData,
  OUT   UINTN               *ImageSize
)
{
    EFI_STATUS                    Status;
    UINTN                         FvProtocolCount;
    EFI_HANDLE                    *FvHandles;
    EFI_FIRMWARE_VOLUME_PROTOCOL  *Fv;
    UINTN                         Index;
    UINT32                        AuthenticationStatus;
  
    Status = pBS->LocateHandleBuffer (ByProtocol,
                                      &gEfiFirmwareVolume2ProtocolGuid,
                                      NULL, 
                                      &FvProtocolCount,
                                      &FvHandles
                                      );
                                      
    if (EFI_ERROR (Status)) return Status;
  
  
    for (Index = 0; Index < FvProtocolCount; Index++) {
        Status = pBS->HandleProtocol (FvHandles[Index], 
                                    &gEfiFirmwareVolume2ProtocolGuid,
                                    (VOID **)&Fv
                                    );
  
        if(EFI_ERROR(Status))   return  Status;
            
        Status = Fv->ReadSection (
                    Fv, 
                    Guid,
                    SectionType,
                    0,
                    ImageData, 
                    ImageSize, 
                    &AuthenticationStatus
                    );
                    
      if (!EFI_ERROR (Status))  return EFI_SUCCESS;

    }
  
    return EFI_NOT_FOUND;
}

/**
    Procedure:   BadgingGetImage
    Description: This function will get logo image from FFS.
        
    @param[in]EFI_OEM_BADGING_PROTOCOL              *This,
    @param[in][out]UINT32                            *Instance,
    @param[out]EFI_BADGING_FORMAT                    *Format,
    @param[out]UINT8                                 **ImageData,
    @param[out]UINTN                                 *ImageSize,
    @param[out]EFI_BADGING_DISPLAY_ATTRIBUTE         *Attribute,
    @param[out]UINTN                                 *CoordinateX,   
    @param[out]UINTN                                 *CoordinateY      
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
BadgingGetImage (
  IN  EFI_OEM_BADGING_PROTOCOL              *This,
  IN  OUT UINT32                            *Instance,
  OUT EFI_BADGING_FORMAT                    *Format,
  OUT UINT8                                 **ImageData,
  OUT UINTN                                 *ImageSize,
  OUT EFI_BADGING_DISPLAY_ATTRIBUTE         *Attribute,
  OUT UINTN                                 *CoordinateX,   
  OUT UINTN                                 *CoordinateY   
  )
{
    EFI_OEM_BADGING_LOGO_DATA     *logos;
    EFI_STATUS                    Status = EFI_SUCCESS;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;

    LEM_DEBUG (( DEBUG_VERBOSE, "BadgingGetImage Entry \n"));

    logos = (EFI_OEM_BADGING_LOGO_DATA*)&mBadgingData;
  
    while ((*Instance) < mInstanceCount) {

        if ( (logos[*Instance].Visible) && \
          !EFI_ERROR( ReadSectionByFVProtocol( &logos[*Instance].FileName, EFI_SECTION_RAW, ImageData, ImageSize ))) {
            *Format = logos[*Instance].Format;
            *CoordinateX = logos[*Instance].CoordinateX;
            *CoordinateY = logos[*Instance].CoordinateY;
            *Attribute = logos[*Instance].Attribute;
  
            LEM_DEBUG (( DEBUG_VERBOSE, "BadgingGetImage \n"));

              if (*((UINT32 *)(*ImageData + 0x1c)) == 0x414d4904) {
                  
                  LEM_DEBUG (( DEBUG_VERBOSE, "BadgingGetImage 0x414d4904 \n"));
                
                mBadgingData.Logo.Visible = FALSE;
                
                mBadgingData.Logo1.Visible = FALSE;//NEC Logo
                mBadgingData.Logo2.Visible = TRUE;//Lenovo Logo
                
#if defined(NEC_BOARDID_PRESENT) && NEC_BOARDID_PRESENT == 1 
                Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
                if(!EFI_ERROR(Status)){
                    if(IsNecBoardId()){
                        mBadgingData.Logo1.Visible = TRUE;//NEC Logo
                        mBadgingData.Logo2.Visible = FALSE;//Lenovo Logo
                    }else{
                        mBadgingData.Logo1.Visible = FALSE;//NEC Logo
                        mBadgingData.Logo2.Visible = TRUE;//Lenovo Logo
                    }
                }
#endif
                if ((ImageData != NULL) && (*ImageData != NULL)) {
                    pBS->FreePool( *ImageData );
                    *ImageData = NULL;  
                }              
            } else {
                (*Instance) ++;
                return EFI_SUCCESS;
            }
        }

        (*Instance) ++;
    } 
  
    return EFI_NOT_FOUND;
}

/**
    Procedure:   GetLogoFlag
    Description: 
        
    @param
    
    @retval UINT8
    
**/
UINT8
GetLogoFlag(
)
{
    EFI_STATUS    Status=EFI_SUCCESS;
    UINTN                           DataSize = 0;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;  
    OEM_LOGO_ROMHOLE_STRUCTURE      *LogoDataAddr = NULL;
    UINT8                           Temp = 0;
    
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(EFI_ERROR(Status)) return 1; //if error , show default
    
    Status = gRomHoleReplacementProtocol->GetRomHoleReplacement(RomHoleReplaceMentLogo, &DataSize, &LogoDataAddr);
    if(EFI_ERROR(Status)) return 1; //if error , show default  
    
    Temp = LogoDataAddr->OemLogoRomHoleCheckSum.LogoIndex;
    
    if(LogoDataAddr) pBS->FreePool(LogoDataAddr);
    
    return  Temp;
}

/**
    Procedure:   GetRomholeImage
    Description: 
        
    @param[in]EFI_OEM_BADGING_PROTOCOL               *This,
    @param[in][out]UINT32                            *Instance,
    @param[out]EFI_BADGING_FORMAT                    *Format,
    @param[out]UINT8                                 **ImageData,
    @param[out]UINTN                                 *ImageSize,
    @param[out]EFI_BADGING_DISPLAY_ATTRIBUTE         *Attribute,
    @param[out]UINTN                                 *CoordinateX,   
    @param[out]UINTN                                 *CoordinateY      
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetRomholeImage(
     IN  EFI_OEM_BADGING_PROTOCOL              *This,
     IN OUT UINT32                             *Instance,
     OUT EFI_BADGING_FORMAT                    *Format,
     OUT UINT8                                 **ImageData,
     OUT UINTN                                 *ImageSize,
     OUT EFI_BADGING_DISPLAY_ATTRIBUTE         *Attribute,
     OUT UINTN                                 *CoordinateX,   
     OUT UINTN                                 *CoordinateY
)
{
    EFI_STATUS      Status=EFI_SUCCESS;
    UINT32          scrsz, imgsz;
    VOID            *imgb, *scrb;
    UINTN                           DataSize = 0;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;  
    OEM_LOGO_ROMHOLE_STRUCTURE      *LogoDataAddr = NULL;


    EFI_DECOMPRESS_PROTOCOL         *dcp = NULL;
    VOID                            *FFStempbuff = NULL;

    if((*Instance)!=0) return   EFI_NOT_FOUND;
    
    *Format = EfiBadgingFormatBMP;
    *CoordinateX = 0;
    *CoordinateY = 0;
    *Attribute = EfiBadgingDisplayAttributeCenter;
    
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(EFI_ERROR(Status)) return EFI_NOT_FOUND;
    
    Status = gRomHoleReplacementProtocol->GetRomHoleReplacement(RomHoleReplaceMentLogo, &DataSize, &LogoDataAddr);
    if(EFI_ERROR(Status)) return EFI_NOT_FOUND;  
    
//    Status = pBS->LocateProtocol(&gEfiTianoDecompressProtocolGuid, NULL,(VOID**)&dcp);
//    if(EFI_ERROR(Status))return Status;
    
    Status = pBS->LocateProtocol(&gEfiDecompressProtocolGuid, NULL,(VOID**)&dcp);
    if(EFI_ERROR(Status)) return Status;
    
//LEM_D20140804_FL_EIP175100 - Status = dcp->GetInfo(dcp,(VOID*)FFStempbuff,(UINT32)FfsSize, &imgsz, &scrsz);
    LemGetInfo((VOID*)LogoDataAddr,(UINT32)DataSize, &imgsz, &scrsz);
    
    Status = pBS->AllocatePool(EfiBootServicesData, imgsz, (VOID**)&imgb);
    if (EFI_ERROR(Status)){
        if(LogoDataAddr) pBS->FreePool(LogoDataAddr);
        return Status;
    }
    
    Status=pBS->AllocatePool(EfiBootServicesData, scrsz, (VOID**)&scrb);
    if (EFI_ERROR(Status)){
        if(LogoDataAddr) pBS->FreePool(LogoDataAddr);
        return Status;
    }
    
//LEM_D20140804_FL_EIP175100 - Status=dcp->Decompress(dcp,(VOID*)FFStempbuff,(UINT32)FfsSize,imgb,imgsz,scrb,scrsz);
    LemDecompress((VOID*)LogoDataAddr,(UINT32)DataSize,imgb,imgsz,scrb,scrsz);

    *ImageData=imgb;
    *ImageSize=imgsz;
    (*Instance)++;
    
    if(LogoDataAddr) pBS->FreePool(LogoDataAddr);
    
    return    EFI_SUCCESS;
}

/**
    Procedure:   IsChangeLogoChanged
    Description: This function will check if the change logo is updated.
        
    @param[in] UINT8    *pCheckSum
    @retval BOOLEAN
    
**/
BOOLEAN
IsChangeLogoChanged(
	UINT8	*pCheckSum
)
{
    EFI_STATUS  Status;
    UINT8	    CLogoCheckSum_Hole=0,CLogoCheckSum=0;
    EFI_GUID    DefaultLogoGuid = EFI_DEFAULT_BMP_LOGO_GUID;
    UINTN       FfsAddr=0,FfsSize=0;
    UINTN                           DataSize = 0;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;  
    OEM_LOGO_ROMHOLE_STRUCTURE      *LogoDataAddr = NULL;
    
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(EFI_ERROR(Status)) return FALSE;
    
    Status = gRomHoleReplacementProtocol->GetRomHoleReplacement(RomHoleReplaceMentLogo, &DataSize, &LogoDataAddr);
    if(EFI_ERROR(Status)) return FALSE; 

    CLogoCheckSum_Hole = LogoDataAddr->OemLogoRomHoleCheckSum.CCheckSum;
    
    if(LogoDataAddr) pBS->FreePool(LogoDataAddr);

    //get check sum value of default logo ffs
    FfsAddr=FfsSize=0;
    Status=GetFFSDataAddress(DefaultLogoGuid,FV_MAIN_BASE,&FfsAddr,&FfsSize);
    if(EFI_ERROR(Status)) return    FALSE; 
    
    FfsAddr -= sizeof(EFI_FFS_FILE_HEADER);
        
    CLogoCheckSum=~((EFI_FFS_FILE_HEADER*)FfsAddr)->IntegrityCheck.Checksum.File;

	*pCheckSum=CLogoCheckSum;

    if(CLogoCheckSum==CLogoCheckSum_Hole) return    FALSE;

    return	TRUE;
}

/**
    Procedure:   IsRomHoleLogoChanged
    Description: This function will check if the romhole of logo is updated.
        
    @param[in] UINT8    *pCheckSum
    @retval BOOLEAN
    
**/
BOOLEAN
IsRomHoleLogoChanged(
    IN    UINT8    *pCheckSum
)
{
    EFI_STATUS  Status;
    UINT8	    CheckSum_Hole=0, CheckSum=0, i;
    UINTN                           DataSize = 0;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;  
    OEM_LOGO_ROMHOLE_STRUCTURE      *LogoDataAddr = NULL;
    
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(EFI_ERROR(Status)) return FALSE;
    
    Status = gRomHoleReplacementProtocol->GetRomHoleReplacement(RomHoleReplaceMentLogo, &DataSize, &LogoDataAddr);
    if(EFI_ERROR(Status)) return FALSE; 

    CheckSum_Hole = LogoDataAddr->OemLogoRomHoleCheckSum.RCheckSum;

    for(i=0;i<20;i++)
        CheckSum+=*((UINT8*)LogoDataAddr + i);

	*pCheckSum=CheckSum;
	
    if(LogoDataAddr) pBS->FreePool(LogoDataAddr);

    if (CheckSum==CheckSum_Hole) return FALSE;

    return  TRUE;
}

/**
    Procedure:   NeedUseDefaultLenovoLog
    Description:  the routie will separate change logo and rom hole logo
                  their checksum value will be calculated if someone's
                  checksum change ,it will be show, if they all change or 
                  all no change ,change logo will be show firstly
        
    @param

    @retval BOOLEAN
    
**/
BOOLEAN
NeedUseDefaultLenovoLogo(
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       TempFlag = 0;
    UINTN       Size = 0;
    EFI_HOB_HANDOFF_INFO_TABLE *pHit = NULL;
    UINTN                           DataSize = 0;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;  
    OEM_LOGO_ROMHOLE_STRUCTURE      *LogoDataAddr = NULL;
    
    pHit = GetEfiConfigurationTable(pST, &gEfiHobListGuid);
    
    //if recovery mode, we only use default logo.
    if(!pHit || pHit->BootMode == BOOT_IN_RECOVERY_MODE) return TRUE;
    
    //If don't support logo romhole , then we use default lenovo logo.
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(EFI_ERROR(Status)) return TRUE;
    
    Status = gRomHoleReplacementProtocol->GetRomHoleReplacement(RomHoleReplaceMentLogo, &DataSize, &LogoDataAddr);
    if(EFI_ERROR(Status)) return TRUE;
    
    if(*(UINT32*)LogoDataAddr == 0xffffffff) {
        if(LogoDataAddr){
            pBS->FreePool(LogoDataAddr);
            LogoDataAddr = NULL;
        }
        return TRUE;//if logo romhole is empty,then we use default lenovo logo
    }
    
    if(LogoDataAddr) pBS->FreePool(LogoDataAddr);
    
    //if logo hole updates failed, need use default logo.

    Size = sizeof(UINT8);
    Status = pRS->GetVariable(LogoUpdateSuccessfullyVarName, &gLenovoGlobalVariableGuid, NULL, &Size, &TempFlag);
    if(Status == EFI_NOT_FOUND) return TRUE;
    if(!EFI_ERROR(Status) && (TempFlag != 0xaa)) return TRUE;

    
    return  FALSE;
}

/**
    Procedure:   CheckAndGetLogoImage
    Description:  the routie will separate change logo and rom hole logo
                  their checksum value will be calculated if someone's
                  checksum change ,it will be show, if they all change or 
                  all no change ,change logo will be show firstly
        
    @param[in]EFI_OEM_BADGING_PROTOCOL               *This,
    @param[in][out]UINT32                            *Instance,
    @param[out]EFI_BADGING_FORMAT                    *Format,
    @param[out]UINT8                                 **ImageData,
    @param[out]UINTN                                 *ImageSize,
    @param[out]EFI_BADGING_DISPLAY_ATTRIBUTE         *Attribute,
    @param[out]UINTN                                 *CoordinateX,   
    @param[out]UINTN                                 *CoordinateY      
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CheckAndGetLogoImage(
     IN  EFI_OEM_BADGING_PROTOCOL              *This,
     IN OUT UINT32                             *Instance,
     OUT EFI_BADGING_FORMAT                    *Format,
     OUT UINT8                                 **ImageData,
     OUT UINTN                                 *ImageSize,
     OUT EFI_BADGING_DISPLAY_ATTRIBUTE         *Attribute,
     OUT UINTN                                 *CoordinateX,   
     OUT UINTN                                 *CoordinateY
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    BOOLEAN         Changelogo = FALSE, RomholeLogo = FALSE;
    UINT8           RomholeLogoChecksum = 0, ChangelogoChecksum = 0, LogoIndex = LogoIndexDefaultLogo;   //default is change logo
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    
    //check if need use default logo.
    if(NeedUseDefaultLenovoLogo()){
        Status = BadgingGetImage(This,Instance,Format,ImageData,ImageSize,Attribute,CoordinateX,CoordinateY);
        return Status;
    }
    
    //1 check rom hole logo checksum
    if(IsRomHoleLogoChanged(&RomholeLogoChecksum)){
        RomholeLogo = TRUE;
        LogoIndex = LogoIndexRomholeLogo;
    }
    
    //2 check change logo checksum
    if(IsChangeLogoChanged(&ChangelogoChecksum)){
        Changelogo = TRUE;
        LogoIndex = LogoIndexChangeLogo;
    }
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) return    Status;
    
    //Record the logo index for special logo resolution support.
    if(PostFlagProtocol) POST_FLAG_WRITE_MARCO(PostFlagProtocol, LogoIndex, sizeof(UINT8), &LogoIndex);
    
    if(RomholeLogo || Changelogo) UpdateCheckSumValue(RomholeLogoChecksum, ChangelogoChecksum, LogoIndex);
    
    //4 show logo by flag
    //change logo checksum change or all change
    if(Changelogo){
        Status = BadgingGetImage(This,Instance,Format,ImageData,ImageSize,Attribute,CoordinateX,CoordinateY);  
        return Status;
    }
    
    //romhoel logo checksum change
    if(RomholeLogo){
        Status = GetRomholeImage(This,Instance,Format,ImageData,ImageSize,Attribute,CoordinateX,CoordinateY);
        return Status;
    }
    
    //all no change
    if((!Changelogo)&&(!RomholeLogo)){
        LogoIndex = GetLogoFlag();
        if(LogoIndex){   //1 change logo flag
            if(PostFlagProtocol) POST_FLAG_WRITE_MARCO(PostFlagProtocol, LogoIndex, sizeof(UINT8), &LogoIndex);
            Status = BadgingGetImage(This,Instance,Format,ImageData,ImageSize,Attribute,CoordinateX,CoordinateY);
        }else{
            //Record the logo index for special logo resolution support.        
            if(PostFlagProtocol) POST_FLAG_WRITE_MARCO(PostFlagProtocol, LogoIndex, sizeof(UINT8), &LogoIndex);
            Status = GetRomholeImage(This,Instance,Format,ImageData,ImageSize,Attribute,CoordinateX,CoordinateY);
        } //LEM_D20121017_LL_LenovoSpecialLogo+
    }
    
    return Status;
}

/**
    Procedure:   PlatformUpdateBadgingVisibility
    Description: This function will be called in post and this function will install
                 OemBadging support protocol for TSE use.
        
    @param
    
    @retval VOID
    
**/
VOID
PlatformUpdateBadgingVisibility (
  )
{
    /*
    EFI_TPL                           OriginalTPL;
    UINT8                             *ImageData;
    UINTN                             ImageSize;
    EFI_STATUS                        Status;
    UINTN                             CpuNumber = 0;
    AMI_CPU_INFO                      *GetCpuInfo = NULL;
    AMI_CPU_INFO_PROTOCOL             *Cpu;
    EFI_GUID                          gAmiCpuInfoProtocolGuid = AMI_CPU_INFO_PROTOCOL_GUID;
  
    Status = pBS->LocateProtocol (&gAmiCpuInfoProtocolGuid, NULL, &Cpu);
  
    if (Status == EFI_SUCCESS){
        Cpu->GetCpuInfo(Cpu, CpuNumber, &GetCpuInfo);
        if (!MemCmp("Intel",GetCpuInfo->BrandString,5)) {  
            //all types of cpu use only one osb logo start
            OriginalTPL = pBS->RaiseTPL (TPL_NOTIFY);
//J_20090410_003 >>
//-            mBadgingData.Intel.Visible = TRUE;
            mBadgingData.Intel.Visible = FALSE;
//J_20090410_003 <<
            pBS->RestoreTPL (OriginalTPL);
        }
    }
    
    if( !EFI_ERROR( ReadLogoImage( &mBadgingData.DetailedLogo, &ImageData, &ImageSize ) ) ) {
      pBS->FreePool( ImageData );
      //
      //Set the badging to Intel HT logo
      //
      OriginalTPL = pBS->RaiseTPL (TPL_NOTIFY);
      mBadgingData.Logo.Visible = FALSE;
      mBadgingData.DetailedLogo.Visible = TRUE;
      pBS->RestoreTPL (OriginalTPL);
    }
  */
  /*
    {
      EFI_STATUS  Status;
//      EFI_GUID    RomHoleFileGuid = gROMHOLE_K0_GUID;
      LE_SLP20_ROMHOLE_DATA RomHoleData;
      UINTN       RomHoleDataSize = sizeof(LE_SLP20_ROMHOLE_DATA);
  
      Status = LocateAndLoadRomHole(&gLenovoOA2RomHoleGuid, &RomHoleData, RomHoleDataSize);
      if (EFI_ERROR(Status))    return ;
  
      LenovoBrandType = RomHoleData.SysManuSettingWord.Brand_Type;
    }
*/
}

/**
    Procedure:   NoInSmmFunction
    Description: This function will be called in post and this function will install
                 OemBadging support protocol for TSE use.
        
    @param[in] EFI_HANDLE              ImageHandle,
    @param[in] EFI_SYSTEM_TABLE        *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
NoInSmmFunction(
  IN    EFI_HANDLE              ImageHandle,
  IN    EFI_SYSTEM_TABLE        *SystemTable
  )
{
    EFI_STATUS  Status;
    EFI_HANDLE  NewHandle;
    
    
    PlatformUpdateBadgingVisibility();
    
    mInstanceCount = sizeof (mBadgingData) / sizeof (EFI_OEM_BADGING_LOGO_DATA);
    NewHandle = NULL;
    
    Status = pBS->InstallProtocolInterface (&NewHandle,
                                            &gEfiOEMBadgingProtocolGuid, 
                                            EFI_NATIVE_INTERFACE,
                                            &gOemBadgingProtocol
                                            );
    
    return Status;
}

/**
    Procedure:   LenovoEmoduleTemplate
    Description: This function is the entry point of OemBadging Support.
        
    @param[in] EFI_HANDLE              ImageHandle,
    @param[in] EFI_SYSTEM_TABLE        *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
OEMBadgingEntryPoint (
  IN EFI_HANDLE         ImageHandle,
  IN EFI_SYSTEM_TABLE   *SystemTable
)
{
	EFI_STATUS                      Status = EFI_SUCCESS;
    UINTN                           DataSize = 0;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;  
    UINT8                           RomholeLogoType = 0;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if (EFI_ERROR(Status)) goto Exit;
    
    Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
    if(!EFI_ERROR(Status)){
        if(SysManuSetting.LogoType == 1)
        {
            RomholeLogoType = 1;
        }else{
            RomholeLogoType = 0;
        }
        Status = SetRomholeLogoTpye(&RomholeLogoType);
    }

Exit:    
    return InitSmmHandler(ImageHandle, SystemTable, NULL, NoInSmmFunction);
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
