//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Token.h"
#include <Efi.h>
#include <Protocol/SimpleTextIn.h>
#include <Protocol/SimpleTextOut.h>
#include <Setup.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <Protocol/EfiOemBadging.h>
#include <Protocol/AMIPostMgr.h>
#include "AMITSEStrTokens.h"
#include "AMITSEElinks.h"
#include <AmiDxeLib.h>
#include "minisetup.h"
#include "AMITSEElinks.h"
#include <Library\OEMEMLib.h>
//LEM_Customized_PostLogo_MOD >>
#include <Protocol\AmiBdsAllDriversConnected.h>
#include <Protocol/BlockIo.h>          
#include <Protocol/SimpleFileSystem.h> 
#include <GenericVar.h>
#include <Library/UefiLib.h>
#include <Protocol/SmmBase2.h>
#include <Protocol\RomHoleReplacementProtocol.h>
#include <OA2RomHoleData.h>
#include "LEMDrawQuietBootLogo.h"
//LEM_Customized_PostLogo_MOD <<

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_STATUS SetNativeResFromEdid (VOID);
void ClearGrphxScreen (void);
extern UINT8 gAddBgrtResolutions;
//LEM_Customized_PostLogo_MOD >>
extern BOOLEAN Sha256Init (
VOID  *Sha256Context
  );

extern BOOLEAN Sha256Update (
  VOID        *Sha256Context,
  CONST VOID  *Data,
  UINTN       DataLength
  );

extern BOOLEAN
Sha256Final (
  VOID   *Sha256Context,
  UINT8  *HashValue
  );

extern UINTN
Sha256GetContextSize (
  VOID
  );
//LEM_Customized_PostLogo_MOD <<
VOID ContribBGRTTableToAcpi (BOOLEAN);
extern BOOLEAN GifImageFlag;    //flag to denote the gif animation
extern UINTN gMaxRows;
extern UINTN gMaxCols;

//LEM_D20121017_LL_LenovoSpecialLogo+ start
//LEM_Customized_PostLogo_MOD >>
//#if defined(LENOVO_SPECIAL_LOGO_SUPPORT) && LENOVO_SPECIAL_LOGO_SUPPORT == 1 //normal mode 
extern void SetDesiredTextMode();
typedef struct _TEXT_MODE  {
    INT32   ModeNum;
    INT32   Col;
    INT32   Row;
    UINT32  VideoCol; // horizontal pixels
    UINT32  VideoRow; // vertical pixels
} TEXT_MODE;
//#endif
//LEM_Customized_PostLogo_MOD <<
//LEM_D20121017_LL_LenovoSpecialLogo+ end
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#ifndef EFI_DEFAULT_BMP_LOGO_GUID
#define EFI_DEFAULT_BMP_LOGO_GUID \
  {0x7BB28B99,0x61BB,0x11d5,0x9A,0x5D,0x00,0x90,0x27,0x3F,0xC1,0x4D}
#endif
extern UINTN   CurrentScreenresolutionX, CurrentScreenresolutionY;

UINTN   LenovoLogoScreenresolutionX, LenovoLogoScreenresolutionY;

//LEM_Customized_PostLogo_MOD >>
VOID LEMDrawQuietBootLogo(VOID);

BOOLEAN IsCreateEvent = FALSE;
BOOLEAN IsShowLogo = TRUE;
UINT8 *LogoFileBuf = NULL;
UINTN FileInfoSize = 0;
UINTN OemLogoCurrentRows; //Lenovo_Innovation_MOD+
UINTN OemLogoCurrentCols; //Lenovo_Innovation_MOD+

//Check the file is BMP/GIF or not, GIF file first  
BOOLEAN IsBmpGifFile(                   
        EFI_FILE_PROTOCOL           *pFile
)
{
    EFI_STATUS          Status = EFI_SUCCESS; 
    EFI_GUID            EfiFileInfoGuid = EFI_FILE_INFO_ID;
    EFI_FILE_INFO       *FileInfo = NULL; 
    BMP_IMAGE_HEADER    *BmpHeader;
    BOOLEAN             IsBmpGifFileFormat = FALSE;
    UINTN               BufferSize =  sizeof(BMP_IMAGE_HEADER)+0x1000;
    EFI_GUID            gSetupGuid = SETUP_GUID;
    SETUP_DATA          SetupData;
    UINTN               VariableSize=sizeof(SETUP_DATA);
    UINT32              VarAttributes = 0;
    UINT32              ImageHeight = 0, ImageWidth = 0;
    UINT8               ImageHeightOffset = 4, ImageWidthOffset = 3;
    EFI_GUID            gLnvOemLogoDataGuid = LNV_OEMLOGO_DATA_GUID;
    LNV_OEMLOGO_DATA    LnvOemLogoData;
    UINTN               LnvOemLogoDataSize=sizeof(LNV_OEMLOGO_DATA);
    

    Status = pRS->GetVariable ( L"LnvOemLogoData", 
                                &gLnvOemLogoDataGuid, 
                                NULL,
                                &LnvOemLogoDataSize, 
                                &LnvOemLogoData );
    

    if(EFI_ERROR(Status)) {
        return FALSE; 
    }
    
    Status = pRS->GetVariable ( L"Setup", 
                                &gSetupGuid, 
                                &VarAttributes,
                                &VariableSize, 
                                &SetupData );
    if(EFI_ERROR(Status)) {
        return FALSE; 
    }
    
    //Get the Screen Resolution Rows,Cols
    GetScreenResolution(&OemLogoCurrentRows, &OemLogoCurrentCols); //Lenovo_Innovation_MOD+
    
    FileInfoSize = sizeof(EFI_FILE_INFO) + 0x100;
    Status = gBS->AllocatePool( EfiBootServicesData, FileInfoSize, &FileInfo);
    ASSERT_EFI_ERROR(Status);
    if (EFI_ERROR (Status)) {
        return IsBmpGifFileFormat;
    }

    Status = pFile->GetInfo(
                                    pFile,
                                    &EfiFileInfoGuid,
                                    &FileInfoSize,
                                    FileInfo 
    );
    ASSERT_EFI_ERROR(Status);

    FileInfoSize = (UINTN)FileInfo->FileSize;

    Status = gBS->AllocatePool( EfiBootServicesData, FileInfoSize, &LogoFileBuf );
    ASSERT_EFI_ERROR(Status);
    if (EFI_ERROR (Status)) {
        return IsBmpGifFileFormat;
    }

    Status = pFile->Read(
            pFile,
            &FileInfoSize,
            LogoFileBuf 
    );
    ASSERT_EFI_ERROR(Status);
    if (EFI_ERROR (Status)) {
        return IsBmpGifFileFormat;
    }
    

    //Check for GIF file
    if ((LnvOemLogoData.LogoCap & BIT2) && (0 == EfiCompareMem(LogoFileBuf, "GIF87a", 6) || 0 == EfiCompareMem(LogoFileBuf, "GIF89a", 6)) ){
        ImageWidth = ((UINT16*)LogoFileBuf)[ImageWidthOffset];
        ImageHeight = ((UINT16*)LogoFileBuf)[ImageHeightOffset];
    }
    else if (LnvOemLogoData.LogoCap & BIT1){//Check for BMP file
        BmpHeader = (BMP_IMAGE_HEADER *) LogoFileBuf;

        if (BmpHeader->CharB == 'B' && BmpHeader->CharM == 'M'){
            ImageWidth = BmpHeader->PixelWidth;
            ImageHeight = BmpHeader->PixelHeight;
        }
    }

    if(ImageWidth && ImageHeight){
        if(SetupData.OEM_LOGO_RESOLUTION == 0){  //Check Resolution item, if "Auto"
            //Check if file's resolutions match the display's resolution Rows,Cols
            Status = SetScreenResolution(ImageWidth,ImageHeight);
            if(!EFI_ERROR (Status)) IsBmpGifFileFormat = TRUE;
        }else{ //Check Resolution item, if "800x600"
            //Check if file's resolutions match 800x600 resolutions
            IsBmpGifFileFormat = (ImageWidth == 800 && ImageHeight == 600);
        }
    } 
    
    if (!IsBmpGifFileFormat){
        MemFreePointer((VOID **)&LogoFileBuf);
    }
    
    return IsBmpGifFileFormat;
}

EFI_STATUS OemLogoDataHash(
    UINT8                           *stringToHash,
    IN CONST UINTN                  HashSize,
    OUT UINT8                       *HashOutput
    )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    BOOLEAN                     Result = FALSE;
    VOID                        *Sha256Context;
    
    Status = gBS->AllocatePool( EfiBootServicesData, Sha256GetContextSize(), &Sha256Context);  
    Result = Sha256Init ((VOID*)Sha256Context);
    Result = Sha256Update ((VOID*)Sha256Context, (VOID*)stringToHash, HashSize);
    Result = Sha256Final ((VOID*)Sha256Context,  HashOutput);
    gBS->FreePool(Sha256Context);
    
    if(!Result) {
        return EFI_UNSUPPORTED;
    }
    return  EFI_SUCCESS;
}

EFI_STATUS SetOemLogoDataHashKey(
)
{
    EFI_STATUS                  Status = EFI_SUCCESS; 
    EFI_GUID                    gLnvOemLogoSecurityGuid = LNV_OEMLOGO_SECURITY_GUID;
    LNV_OEMLOGO_SECURITY        LnvOemLogoSecurity;
    UINTN                       LnvOemLogoSecuritySize=sizeof(LNV_OEMLOGO_SECURITY);
    
    LnvOemLogoSecurity.BiosHashKey = GetCpuTimer();
    OemLogoDataHash((UINT8*)&(LnvOemLogoSecurity.BiosHashKey), sizeof(LnvOemLogoSecurity.BiosHashKey)/sizeof(UINT8), LnvOemLogoSecurity.AppConfirmKey);
    Status = pRS->SetVariable (L"LnvSecData", 
                                &gLnvOemLogoSecurityGuid, 
                                EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                                LnvOemLogoSecuritySize, 
                                &LnvOemLogoSecurity);
    
        
        
    return Status;
}

VOID 
EFIAPI 
OemLogoOnExitBootServices(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_GUID                    gLnvOemLogoDataGuid = LNV_OEMLOGO_DATA_GUID;
    LNV_OEMLOGO_DATA            LnvOemLogoData;
    UINTN                       LnvOemLogoDataSize=sizeof(LNV_OEMLOGO_DATA);
        

        Status = pRS->GetVariable(L"LnvOemLogoData",
                    &gLnvOemLogoDataGuid, 
                    NULL,
                    &LnvOemLogoDataSize, 
                    &LnvOemLogoData );
            

        if (!EFI_ERROR(Status)){
            if (LnvOemLogoData.PCMgt){
                    LnvOemLogoData.PCMgt = FALSE; 
					
                    SetOemLogoDataHashKey();

                    Status = pRS->SetVariable(L"LnvOemLogoData",
                                &gLnvOemLogoDataGuid, 
                                EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE, 
                                LnvOemLogoDataSize, 
                                &LnvOemLogoData);
        	}
        }
}


VOID OemLogoDataOverride(
)
{
    EFI_STATUS                  Status = EFI_SUCCESS; 
    EFI_GUID                    gSetupGuid = SETUP_GUID;
    EFI_GUID                    gLnvOemLogoDataGuid = LNV_OEMLOGO_DATA_GUID;
    EFI_GUID                    gRomHoleReplacementProtocolGuid = ROMHOLE_REPLACEMENT_PROTOCOL_GUID;
    EFI_EVENT                   gExitBootServicesEvent;
    SETUP_DATA                  SetupData;
    LNV_OEMLOGO_DATA            LnvOemLogoData;
	ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;

    UINTN                       LnvOemLogoDataSize=sizeof(LNV_OEMLOGO_DATA);
    UINT32                      VarAttributes = 0;
    UINTN                       VariableSize=sizeof(SETUP_DATA);

    gBS->CreateEvent (
                 EVT_SIGNAL_EXIT_BOOT_SERVICES,
                 EFI_TPL_NOTIFY,
                 OemLogoOnExitBootServices,
                 NULL,
                 &gExitBootServicesEvent
             );
			 
    SetOemLogoDataHashKey();
    Status = pRS->GetVariable ( L"LnvOemLogoData", 
                                &gLnvOemLogoDataGuid, 
                                NULL,
                                &LnvOemLogoDataSize, 
                                &LnvOemLogoData );
    
    if(EFI_ERROR(Status)) {
#if SETUP_GIF_LOGO_SUPPORT
        LnvOemLogoData.LogoCap = BIT0|BIT1|BIT2;
#else
        LnvOemLogoData.LogoCap = BIT0|BIT1;
#endif
        LnvOemLogoData.LogoCtrl = 0;
        LnvOemLogoData.PCMgt = 1;
        StrCpy(LnvOemLogoData.LogoPath, DefaultDirectoryName);
        
    }

    Status = gBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);

    if(!EFI_ERROR(Status))
    {
        Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);

        if(!EFI_ERROR(Status)){
            LnvOemLogoData.LogoCap &= ~BIT0;
        
            if(SysManuSetting.reserved25)
                LnvOemLogoData.LogoCap |= BIT0;
        }
    }

    if (!LnvOemLogoData.PCMgt){
        LnvOemLogoData.LogoCtrl &= ~(BIT0|BIT1); 
        StrCpy(LnvOemLogoData.LogoPath, DefaultDirectoryName);
    }
        Status = pRS->SetVariable (L"LnvOemLogoData", 
                                &gLnvOemLogoDataGuid, 
                                EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE, 
                                LnvOemLogoDataSize, 
                                &LnvOemLogoData);
    
    if(!EFI_ERROR(Status)) {
        Status = pRS->GetVariable ( L"Setup", 
                                    &gSetupGuid, 
                                    &VarAttributes,
                                    &VariableSize, 
                                    &SetupData );
        

        if(!EFI_ERROR(Status)) {
            SetupData.OEM_LOGO_FEATURE_SUPPORT  = (LnvOemLogoData.LogoCap & BIT0);
            SetupData.OEM_LOGO_SUPPORT = ((LnvOemLogoData.LogoCap & BIT0) == 0)? 0: (LnvOemLogoData.LogoCtrl&(BIT0|BIT1));
            SetupData.WINDOWS_BGRT_SUPPORT = (LnvOemLogoData.LogoCtrl & BIT2)? 1: 0;

            Status = pRS->SetVariable (L"Setup", 
                                    &gSetupGuid, 
                                    VarAttributes, 
                                    VariableSize, 
                                    &SetupData);
        }
    }
        
    
}

VOID
LEMOemLogoCallBack()
{
    EFI_STATUS                  Status = EFI_SUCCESS; 
    EFI_GUID                    gLnvOemLogoDataGuid = LNV_OEMLOGO_DATA_GUID;
    LNV_OEMLOGO_DATA            LnvOemLogoData;
    UINTN                       LnvOemLogoDataSize=sizeof(LNV_OEMLOGO_DATA);
    UINT32                      VarAttributes = 0;
    EFI_GUID                    gSetupGuid = SETUP_GUID;
    SETUP_DATA                  SetupData;
    UINTN                       VariableSize=sizeof(SETUP_DATA);

    Status = pRS->GetVariable ( L"LnvOemLogoData", 
                                    &gLnvOemLogoDataGuid, 
                                    NULL,
                                    &LnvOemLogoDataSize, 
                                    &LnvOemLogoData );

     if(!EFI_ERROR(Status)) {
            Status = pRS->GetVariable ( L"Setup", 
                                        &gSetupGuid, 
                                        &VarAttributes,
                                        &VariableSize, 
                                        &SetupData );
            

            if(!EFI_ERROR(Status)) {
                LnvOemLogoData.LogoCap &= ~BIT0;
                LnvOemLogoData.LogoCap |= SetupData.OEM_LOGO_FEATURE_SUPPORT ;
                    
                LnvOemLogoData.LogoCtrl &= ~(BIT0|BIT1);
                LnvOemLogoData.LogoCtrl |= SetupData.OEM_LOGO_SUPPORT;

                LnvOemLogoData.LogoCtrl &= ~(BIT2);
                LnvOemLogoData.LogoCtrl |= (SetupData.WINDOWS_BGRT_SUPPORT<<2);
                
                LnvOemLogoData.PCMgt = TRUE;

                SetOemLogoDataHashKey();
                
                Status = pRS->SetVariable (L"LnvOemLogoData", 
                                                    &gLnvOemLogoDataGuid, 
                                                    EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE, 
                                                    LnvOemLogoDataSize, 
                                                    &LnvOemLogoData);
        }
    }
        
    
}

EFI_FILE_PROTOCOL* GetOEMLogoFile(
        EFI_FILE_PROTOCOL           *pRootFile
)
{
    EFI_STATUS                  Status = EFI_SUCCESS; 
    EFI_FILE_PROTOCOL           *pFile = NULL;
    EFI_FILE_INFO               *DirInfo = NULL;
    EFI_GUID                    gSetupGuid = SETUP_GUID;
    SETUP_DATA                  SetupData;
    UINTN                       VariableSize=sizeof(SETUP_DATA);
    UINTN                       BufferSize;
    UINT32                      VarAttributes = 0;
    EFI_GUID                    gLnvOemLogoDataGuid = LNV_OEMLOGO_DATA_GUID;
    LNV_OEMLOGO_DATA            LnvOemLogoData;
    UINTN                       LnvOemLogoDataSize=sizeof(LNV_OEMLOGO_DATA);
    CHAR16                      *TempFileName;
    CHAR16                      *ImageFileName[255];
    UINT16                      ImageFileCount = 0;
    UINT16                      RandomNumber = 0;
    UINT8                       SlideShowFileNumberDigit1 = 34, SlideShowFileNumberDigit2 = 35;
    UINT8                       CurrentSlideShowFileNumber = 0;
    UINT8                       MaxSlideShowFileNumber = 10;
    UINT8                       i=0, j=0;
  
    
    Status = pRS->GetVariable ( L"Setup", 
                                &gSetupGuid, 
                                &VarAttributes,
                                &VariableSize, 
                                &SetupData );    

    if(EFI_ERROR(Status)) {
        return pFile; 
    }
    

    Status = pRS->GetVariable ( L"LnvOemLogoData", 
                                &gLnvOemLogoDataGuid, 
                                NULL,
                                &LnvOemLogoDataSize, 
                                &LnvOemLogoData );
    
    if(EFI_ERROR(Status)) {
        return pFile; 
    }

    if (SetupData.OEM_LOGO_SUPPORT == 1){ //By User    
#if SETUP_GIF_LOGO_SUPPORT
        Status = gBS->AllocatePool( EfiBootServicesData, sizeof(LnvOemLogoData.LogoPath)+sizeof(L"\\User.gif")+1, &TempFileName);                               
        StrCpy(TempFileName, LnvOemLogoData.LogoPath);
        StrCat(TempFileName, L"\\User.gif");
        
        Status = pRootFile->Open(pRootFile, &pFile, TempFileName, EFI_FILE_MODE_READ, 0); //Check GIF file first
        if (!EFI_ERROR (Status) && IsBmpGifFile(pFile)) {                   
            gBS->FreePool(TempFileName);
            
            return pFile; 
        }
        else  
#endif
        {
            Status = gBS->AllocatePool( EfiBootServicesData, sizeof(LnvOemLogoData.LogoPath)+sizeof(L"\\User.bmp")+1, &TempFileName);                               
            StrCpy(TempFileName, LnvOemLogoData.LogoPath);
            StrCat(TempFileName, L"\\User.bmp");

            Status = pRootFile->Open(pRootFile, &pFile, TempFileName, EFI_FILE_MODE_READ, 0);  //Check BMP file
            if (!EFI_ERROR (Status) && IsBmpGifFile(pFile)) {                  
                gBS->FreePool(TempFileName);
                
                return pFile; 
            }
        }
    }
    else if (SetupData.OEM_LOGO_SUPPORT == 2){ //Slide Show

        Status = pRootFile->Open(pRootFile, &pFile, LnvOemLogoData.LogoPath, EFI_FILE_MODE_READ, 0);
        if(EFI_ERROR(Status)) {
            return pFile; 
        }
        
        pFile->SetPosition(pFile, 0);

        for (;;){
                    DirInfo = NULL;
                    BufferSize = sizeof (EFI_FILE_INFO) + 0x100;
                    Status = gBS->AllocatePool( EfiBootServicesData, BufferSize, &DirInfo);
                    Status = pFile->Read (pFile, &BufferSize, DirInfo);
                    
                    
                    if (EFI_ERROR (Status) || BufferSize == 0 /*|| DirInfo == NULL*/)
                    {
                        break;
                    }
                    else{

                       Status = gBS->AllocatePool( EfiBootServicesData, sizeof(LnvOemLogoData.LogoPath)+sizeof(DirInfo->FileName)+1, &TempFileName);
                       
                       StrCpy(TempFileName, LnvOemLogoData.LogoPath);
                       StrCat(TempFileName, L"\\");
                       StrCat(TempFileName, DirInfo->FileName);

                       
                if (StrStr(TempFileName, L".bmp")                         
#if SETUP_GIF_LOGO_SUPPORT
                        || StrStr(TempFileName, L".gif")
#endif
                        ) {
                           ImageFileName[ImageFileCount] = TempFileName;
                           ImageFileCount++;
                       }
                       MemFreePointer((VOID **)&DirInfo);
                       i++;
                    }
        }
        RandomNumber = (UINT16)GetCpuTimer();
        
        if (ImageFileCount){
            
      
            
            for (i=0;i<ImageFileCount;i++){
         

                pFile = NULL;
                Status = pRootFile->Open(pRootFile, &pFile, ImageFileName[(RandomNumber+i)%ImageFileCount], EFI_FILE_MODE_READ, 0);
            
                if (!EFI_ERROR (Status) && IsBmpGifFile(pFile)) {

                    for (j=0;j<ImageFileCount;j++){
                        MemFreePointer((VOID **)&ImageFileName[j]);
                    }
                    
                    gBS->FreePool(TempFileName);
                    
                    return pFile;
                } 
            }
        }
    }
    
    
    gBS->FreePool(TempFileName);
    
    return NULL;
}

VOID OemLogoSupport(
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  *Handle;
    EFI_GUID                    gSimpleFileSystemGuid   = EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;
    EFI_GUID                    gBlockIoGuid   = EFI_BLOCK_IO_PROTOCOL_GUID;
    EFI_GUID                    AmiPostManagerProtocolGuid = AMI_POST_MANAGER_PROTOCOL_GUID;
    EFI_GUID                    EfiFileInfoGuid = EFI_FILE_INFO_ID;
    EFI_DEVICE_PATH_PROTOCOL    *PartDevicePath=NULL;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL    *FileSystem = NULL; 
    EFI_FILE_PROTOCOL           *pRootFile = NULL;
    EFI_FILE_PROTOCOL           *pFile = NULL;
    EFI_FILE_INFO               *FileInfo = NULL;   
    UINTN                       Count, n;
    BOOLEAN                     FileFound = FALSE;
   
    
    //get list of available Block I/O devices    
    Status=gBS->LocateHandleBuffer(ByProtocol, &gBlockIoGuid, NULL, &Count, &Handle);
    //No BlockIo Present
    if(EFI_ERROR(Status)) {

        return;
    }
    
    for(n=0; n<Count; n++){
        EFI_BLOCK_IO_PROTOCOL *BlockIo;
        EFI_DEVICE_PATH_PROTOCOL *PartitionDevicePath;
        HARDDRIVE_DEVICE_PATH* PartitionNode;
        
        Status = gBS->HandleProtocol(Handle[n], &gBlockIoGuid, &BlockIo);
        if(EFI_ERROR(Status)) {
            continue;
        }
        
         // if this is not partition, continue
        if(!BlockIo->Media->LogicalPartition) {
            continue;
        }
        
        Status = gBS->HandleProtocol(Handle[n], &gEfiDevicePathProtocolGuid, &PartitionDevicePath);
        if(EFI_ERROR(Status)) {
            continue;
        }
        
        // Get last node of the device path. It should be partition node
        PartitionNode = (HARDDRIVE_DEVICE_PATH*)DPGetLastNode(PartitionDevicePath);
        //Check GPT partiton.
        if(PartitionNode->MBRType != 0x02) {
            //continue;
        }
        
        //Check if our partition matches Boot partition
        if(PartitionNode->Header.Type != MEDIA_DEVICE_PATH
                || PartitionNode->Header.SubType != MEDIA_HARDDRIVE_DP
        ) {
            continue;
        }
        
        Status = gBS->HandleProtocol(Handle[n], &gSimpleFileSystemGuid, &FileSystem);
        if(EFI_ERROR(Status)) {
            continue;
        }
        
        Status = FileSystem->OpenVolume(FileSystem,&pRootFile);
        if(EFI_ERROR (Status)) {
            continue;
        }
        
        pFile = GetOEMLogoFile(pRootFile); 
        
        if(pFile){
            
                FileFound = TRUE;
                        
                        
                pFile->Close(pFile);
                pFile = NULL;
        }else{
            continue;
        }

        break;
    }

    
    return ;
}

EFI_STATUS
OemLogoSupportEvent(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_STATUS Status = EFI_SUCCESS;  
    EFI_PHYSICAL_ADDRESS       ImageDataAddr = 0;
    
    IsCreateEvent = TRUE;
	
    LEMDrawQuietBootLogo();
    
    return Status;
}
//LEM_Customized_PostLogo_MOD <<
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    SetLenovoLogoScreenResolution
        
    @param 
    
    @retval VOID
    
**/
VOID
SetLenovoLogoScreenResolution()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SetLenovoLogoScreenResolution entry \n")) ;
    
    if( ( NULL != gGOP ) && (LenovoLogoScreenresolutionX && LenovoLogoScreenresolutionY) &&
        ((LenovoLogoScreenresolutionX != gGOP->Mode->Info->HorizontalResolution) || (LenovoLogoScreenresolutionY != gGOP->Mode->Info->VerticalResolution)) //If current and quietboot resolution is different
    )
    {
        Status = SetScreenResolution(LenovoLogoScreenresolutionX, LenovoLogoScreenresolutionY);
        LEM_DEBUG (( DEBUG_VERBOSE , "  SetScreenResolution %d %d %r \n" , LenovoLogoScreenresolutionX, LenovoLogoScreenresolutionY, Status)) ;
    }
    
    if( NULL != gGOP )
    {
        Status = GetScreenResolution(&CurrentScreenresolutionX, &CurrentScreenresolutionY);
        LEM_DEBUG (( DEBUG_VERBOSE , "  CurrentMode %x CurrentScreenresolutionX = %d, CurrentScreenresolutionY = %d \n",gGOP->Mode->Mode, CurrentScreenresolutionX, CurrentScreenresolutionY )) ;
    }

    return;
}

/**
    LEMDrawQuietBootLogo
        
    @param 
    
    @retval VOID
    
**/
VOID LEMDrawQuietBootLogo(VOID)
{
    EFI_STATUS  Status;
    BOOLEAN     LogoToDo = TRUE;
    EFI_OEM_BADGING_PROTOCOL *Badging = NULL;
    UINT32      Instance = 0;
    EFI_BADGING_FORMAT Format;
    UINT8       *ImageData = NULL;
    UINTN       ImageSize = 0;
    EFI_BADGING_DISPLAY_ATTRIBUTE Attribute;
    INTN        CoordinateX = 0;
    INTN        CoordinateY = 0;
    EFI_GUID    LogoFile = EFI_DEFAULT_BMP_LOGO_GUID;
    UINTN       Width, Height;
    BOOLEAN     AdjustSize = TRUE;
    UINTN       NoOfHandles = 0;
    EFI_HANDLE  *Handles;
    UINTN       HandleIndex = 0;
    BOOLEAN     AddBgrtToAcpi = TRUE;
    UINT8       LogoIndex = LogoIndexDefaultLogo;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;  
//[Mod]LEM_D20121017_LL_LenovoSpecialLogo+ start
#if defined(LENOVO_SPECIAL_LOGO_SUPPORT) && LENOVO_SPECIAL_LOGO_SUPPORT == 1 //normal mode
    TEXT_MODE   SpecialLogoGcMode[] = {SPECIAL_LOGO_GC_MODE};
#endif
//[Mod]LEM_D20121017_LL_LenovoSpecialLogo+ end    
//LEM_D20150814_CZ_LOGOImprove Start    
    BOOLEAN        LEMBmpLogo = FALSE;
//LEM_D20150814_CZ_LOGOImprove End     
    UINT8       RomholeLogoType = 0;
    UINTN       LogoVideoCol = 0;
    UINTN       LogoVideoRow = 0;
//LEM_Customized_PostLogo_MOD >> 
    TEXT_MODE   OEMLogoGcMode[] = { 0, 100, 31, 800, 600};
    BOOLEAN     RomHoleLogoFullScreen = FALSE;
    EFI_EVENT   LEMDrawQuietBootLogoEvent;
    VOID        *LEMDrawQuietBootLogoReg;
    EFI_GUID    BdsAllDriversConnectedProtocolGuid = AMI_BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID;
    EFI_GUID    gSetupGuid = SETUP_GUID;
    SETUP_DATA  SetupData;
    UINTN       VariableSize=sizeof(SETUP_DATA);
//LEM_Customized_PostLogo_MOD <<
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] LEMDrawQuietBootLogo entry \n"));
    
    Status = gBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    
    PERF_START (NULL,"LEMDrawQuietBootLogo", NULL, 0);
    
//LEM_Customized_PostLogo_MOD >>
    if (!IsCreateEvent)
        OemLogoDataOverride();
    
    Status = pRS->GetVariable ( L"Setup", 
                                &gSetupGuid, 
                                NULL,
                                &VariableSize, 
                                &SetupData );
    if (SetupData.OEM_LOGO_SUPPORT){ //1: By user, 2: Slide show
        if (!IsShowLogo) //Avoid screen blinking
            return;
    }
//LEM_Customized_PostLogo_MOD <<
    
    // Draw the Logo
#if TSE_SUPPORT_NATIVE_RESOLUTION
    SetNativeResFromEdid ();        
#endif
    
    if(gGOP)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  gGOP Mode Start = %x ResX %d ResY %d \n" , gGOP->Mode->Mode, gGOP->Mode->Info->HorizontalResolution, gGOP->Mode->Info->VerticalResolution )) ;
    }
    
    ClearGrphxScreen();     //LEM_FL_D20150611_ClearVGABuffer

//LEM_Customized_PostLogo_MOD >>
    if (SetupData.OEM_LOGO_SUPPORT){ //1: By user, 2: Slide show
        
        OemLogoSupport();
        
        //Set Display Mode to 800*600 if file is null 
        if(SetupData.OEM_LOGO_RESOLUTION && LogoFileBuf != NULL){
            gMaxRows = OEMLogoGcMode[0].Row;    //31
            gMaxCols = OEMLogoGcMode[0].Col;    //100
            SetDesiredTextMode();
            SetScreenResolution(OEMLogoGcMode[0].VideoCol,OEMLogoGcMode[0].VideoRow);
        }    

        if (LogoFileBuf == NULL && !IsCreateEvent){
            Status = pBS->CreateEvent (
                        EFI_EVENT_NOTIFY_SIGNAL,
                        TPL_CALLBACK,
                        OemLogoSupportEvent,
                        NULL,
                        &LEMDrawQuietBootLogoEvent
                        );

            Status = gBS->RegisterProtocolNotify (
                       &BdsAllDriversConnectedProtocolGuid,
                       LEMDrawQuietBootLogoEvent,
                       &LEMDrawQuietBootLogoReg
                 );
        
            return;
        }
        
        if(LogoFileBuf != NULL){
            if (!gAddBgrtResolutions)       //to support oem logo module. If logo.ffs not present from TSE then this wiil set the gAddBgrtResolutions.
            {
                gAddBgrtResolutions = 1;
            }
        
            Attribute =  EfiBadgingDisplayAttributeCenter; 
        
            Status = DrawImage( 
                            LogoFileBuf,
                            FileInfoSize,
                            (CO_ORD_ATTRIBUTE)Attribute,
                            CoordinateX,
                            CoordinateY,
                            AdjustSize,
                            &Width,
                            &Height
                        );
            AdjustSize = FALSE;
            if (EFI_SUCCESS != Status || SetupData.WINDOWS_BGRT_SUPPORT == 0){
                AddBgrtToAcpi = FALSE;          //Not Adding BGRT table to ACPI
            }
            
            //In case of gif animation not to clear the image data
            if (!GifImageFlag)
                MemFreePointer((VOID **)&LogoFileBuf);
            
            goto Exit;
        }
    }
//LEM_Customized_PostLogo_MOD <<

    //Locate Badging protocol Handles
    Status = gBS->LocateHandleBuffer(ByProtocol,&gEfiOEMBadgingProtocolGuid,NULL,&NoOfHandles,&Handles);
    if (!EFI_ERROR (Status))
    {
        if (!gAddBgrtResolutions)       //to support oem logo module. If logo.ffs not present from TSE then this wiil set the gAddBgrtResolutions.
        {
            gAddBgrtResolutions = 1;
        }
        
        GetScreenResolution(&CurrentScreenresolutionX, &CurrentScreenresolutionY);
        
        // for each badging protocol
        for(HandleIndex=0; HandleIndex<NoOfHandles;HandleIndex++)
        {
            Badging = NULL;
            Instance = 0;
            gBS->HandleProtocol(Handles[HandleIndex],&gEfiOEMBadgingProtocolGuid,(VOID**)&Badging);
            if(Badging != NULL)
                LogoToDo = TRUE;

            //Draw all Logo obtained from Badging protocol or FV
            while ( LogoToDo )
            {
                Status = Badging->GetImage (
                                Badging,
                                &Instance,
                                &Format,
                                &ImageData,
                                &ImageSize,
                                &Attribute,
                                (UINTN*)&CoordinateX,
                                (UINTN*)&CoordinateY
                                );
                if(EFI_ERROR (Status))
                {
                    LogoToDo = FALSE;
                    break;
                }

                // if use romhole full screen logo, do not add BRGT
                if(PostFlagProtocol != NULL){
                //Record the logo index for special logo resolution support.        
                    POST_FLAG_READ_MARCO(PostFlagProtocol, LogoIndex, sizeof(UINT8), &LogoIndex);
                    if(LogoIndex == LogoIndexRomholeLogo){ // image is romhole logo, skip BGRT  
                        if ( ((BMP_IMAGE_HEADER*)ImageData)->CharB== 'B' && ((BMP_IMAGE_HEADER*)ImageData)->CharM == 'M' )
                        {
                            LogoVideoCol = ((BMP_IMAGE_HEADER*)ImageData)->PixelWidth;
                            LogoVideoRow = ((BMP_IMAGE_HEADER*)ImageData)->PixelHeight;
                            Status = SetScreenResolution(LogoVideoCol,LogoVideoRow);
                            if(!EFI_ERROR(Status))
                            {
                                if((LogoVideoCol != CurrentScreenresolutionX) || (LogoVideoRow != CurrentScreenresolutionY))
                                    RomHoleLogoFullScreen = TRUE;
                            }
                            else
                            {
//LEM_D20121017_LL_LenovoSpecialLogo+ start
#if defined(LENOVO_SPECIAL_LOGO_SUPPORT) && LENOVO_SPECIAL_LOGO_SUPPORT == 1 //normal mode
                                // Romhole logo need fix resolution to 800x600 for full screen support
                                gMaxRows = SpecialLogoGcMode[0].Row;    //31
                                gMaxCols = SpecialLogoGcMode[0].Col;    //100
                                SetDesiredTextMode();
                                Status = SetScreenResolution(SpecialLogoGcMode[0].VideoCol,SpecialLogoGcMode[0].VideoRow);
                                if(!EFI_ERROR(Status))
                                {
                                    if((SpecialLogoGcMode[0].VideoCol != CurrentScreenresolutionX) || (SpecialLogoGcMode[0].VideoRow != CurrentScreenresolutionY))
                                        RomHoleLogoFullScreen = TRUE;
                                }
#endif
//LEM_D20121017_LL_LenovoSpecialLogo+ end
                            }
                        }
                        else
                        {
//LEM_D20121017_LL_LenovoSpecialLogo+ start
#if defined(LENOVO_SPECIAL_LOGO_SUPPORT) && LENOVO_SPECIAL_LOGO_SUPPORT == 1 //normal mode
                            // Romhole logo need fix resolution to 800x600 for full screen support
                            gMaxRows = SpecialLogoGcMode[0].Row;    //31
                            gMaxCols = SpecialLogoGcMode[0].Col;    //100
                            SetDesiredTextMode();
                            Status = SetScreenResolution(SpecialLogoGcMode[0].VideoCol,SpecialLogoGcMode[0].VideoRow);
                            if(!EFI_ERROR(Status))
                            {
                                if((SpecialLogoGcMode[0].VideoCol != CurrentScreenresolutionX) || (SpecialLogoGcMode[0].VideoRow != CurrentScreenresolutionY))
                                    RomHoleLogoFullScreen = TRUE;
                            }
#endif
//LEM_D20121017_LL_LenovoSpecialLogo+ end
                        }
                    }
                }
                
//LEM_D20150814_CZ_LOGOImprove Start
                if(Attribute == LemBmpLogoAttribute){
                    Attribute =  EfiBadgingDisplayAttributeCenter; 
                    LEMBmpLogo = TRUE; 
                }
//LEM_D20150814_CZ_LOGOImprove End 

                Status = DrawImage( 
                                ImageData,
                                ImageSize,
                                (CO_ORD_ATTRIBUTE)Attribute,
                                CoordinateX,
                                CoordinateY,
                                AdjustSize,
                                &Width,
                                &Height
                                );
                if (EFI_SUCCESS != Status)          //Not Adding BGRT table to ACPI
                {
                    AddBgrtToAcpi = FALSE;
                }
                AdjustSize = FALSE;

//LEM_D20150814_CZ_LOGOImprove Start                
                if(LEMBmpLogo){
                    ContribBGRTTableToAcpi (GifImageFlag);  //Only Add Lenovo Default Logo to BGRT Table
                    LEM_DEBUG (( DEBUG_VERBOSE , "  ContribBGRTTableToAcpi done \n\n"));
                    AddBgrtToAcpi = FALSE; 
                    LEMBmpLogo = FALSE;
                }
//LEM_D20150814_CZ_LOGOImprove End
                
//LEM_D20121017_LL_LenovoSpecialLogo+ start
//#if defined(LENOVO_SPECIAL_LOGO_SUPPORT) && LENOVO_SPECIAL_LOGO_SUPPORT == 1
                if(LogoIndex == LogoIndexRomholeLogo){  //Show Lenovo RomHole Logo
                    //Romhole full screen logo will not support BGRT
                    if(RomHoleLogoFullScreen)
                    {
                        AddBgrtToAcpi = FALSE;
                        RomHoleLogoFullScreen = FALSE; //re-init
                        
                        LEM_DEBUG (( DEBUG_VERBOSE , "  RomHoleLogoFullScreen AddBgrtToAcpi set to FALSE \n"));
                    }
                    Status = GetRomholeLogoTpye(&RomholeLogoType);
                    if( !EFI_ERROR(Status) && RomholeLogoType == 1) gBS->Stall(4 * 1000 * 1000);
                }
//#endif
//LEM_D20121017_LL_LenovoSpecialLogo+ end
                
            //In case of gif animation not to clear the image data
            if(!GifImageFlag)
                MemFreePointer((VOID **)&ImageData);
            }
        }
        if(NoOfHandles)
            gBS->FreePool(Handles);
    }
//LEM_Customized_PostLogo_MOD >>
Exit:
//LEM_Customized_PostLogo_MOD <<
    gAddBgrtResolutions = 0;
    LEM_DEBUG (( DEBUG_VERBOSE, "  AddBgrtToAcpi %x \n",AddBgrtToAcpi));
    if (TRUE == AddBgrtToAcpi)
    {
        ContribBGRTTableToAcpi (GifImageFlag);
    }
    MouseRefresh();
    GetScreenResolution(&CurrentScreenresolutionX, &CurrentScreenresolutionY);
    LEM_DEBUG (( DEBUG_VERBOSE , "  CurrentScreenresolutionX %d CurrentScreenresolutionY %d \n" , CurrentScreenresolutionX, CurrentScreenresolutionY)) ;
    
    GetScreenResolution(&LenovoLogoScreenresolutionX, &LenovoLogoScreenresolutionY);
    LEM_DEBUG (( DEBUG_VERBOSE , "  LenovoLogoScreenresolutionX %d LenovoLogoScreenresolutionY %d \n" , LenovoLogoScreenresolutionX, LenovoLogoScreenresolutionY)) ;
    
//LEM_Customized_PostLogo_MOD >>
    IsShowLogo = FALSE;
//LEM_Customized_PostLogo_MOD <<
    
    PERF_END (NULL,"LEMDrawQuietBootLogo", NULL, 0);
    
    if(gGOP)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  gGOP Mode End = %x ResX %d ResY %d \n" , gGOP->Mode->Mode, gGOP->Mode->Info->HorizontalResolution, gGOP->Mode->Info->VerticalResolution )) ;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] LEMDrawQuietBootLogo exit \n"));
    
    return;
}
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
