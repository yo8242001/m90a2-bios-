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
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Universal\MainPage\SMBMainPage.c   2013/11/5 15:47:11 CliffZhu $
//
// $Revision: 1 $
//
// $Date:2013/11/5 15:47:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\MainPage\SMBMainPage.c $
//
// 2. 2015/05/21 16:15:11  $
//		Update Setup Main Page "Boot Block Revision Level" as X.YY£¨SMBIOS Type 11 string2£©
//		refer to Lenovo BIOS Setup Layout_multi-laguage V2.4.xls
//
// 1. 2013/11/5 15:47:11 CliffZhu $
//   	Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SMBMainPage.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

#include <AmiLib.h>
#include <AmiDxeLib.h>
//LEM_D20110627_UEFI2.1 >>
#if EFI_SPECIFICATION_VERSION>0x20000
#include <Protocol/HiiString.h>
#include <Protocol/HiiDatabase.h>
#else
#include <Protocol/Hii.h>
#endif
//LEM_D20110627_UEFI2.1 <<
#include <Setup.h>
#include <SetupStrDefs.h>
#include "Protocol\SmbiosGetFlashDataProtocol.h"
#include "Library\OEMEMLib.h"
#include "Library\LnvSmbiosLib.h"
#include "Include\LEMBuildNamingFFS.h"
//LEM_D20140718_IG_LicenseSpecUpdate Start
#include "GenericVar.h"
//LEM_D20140718_IG_LicenseSpecUpdate End
//LEM_D20150417_CZ_Multilanguage Start  
#include "MainPage.h"
//LEM_D20150417_CZ_Multilanguage End  
#include <Token.h>
#include <Protocol\AmiSmbios.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
//EFI_GUID  gAmiSmbiosProtocolGuid  =  AMI_SMBIOS_PROTOCOL_GUID;

#pragma pack(1)
typedef struct {
  UINT8   Type;
  UINT8   Length;
  UINT16  Handle;
} LEM_SMBIOS_STRUCTURE;

#if (BuildNaming_SUPPORT)
typedef struct {
   UINT8 BBMinV1;
   UINT8 BBMinV2;
} BBVersionHob;

// {08838476-4FB4-4b74-B097-410C600646D7}
#define LEM_BB_VERSION_HOB_GUID \
        {0x8838476, 0x4fb4, 0x4b74, 0xb0, 0x97, 0x41, 0xc, 0x60, 0x6, 0x46, 0xd7}
#endif

#pragma pack()

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    InitSMBStrings
        
    @param EFI_HII_HANDLE HiiHandle
    @param UINT16 Class
    
    @retval VOID
    
**/
VOID InitSMBStrings(EFI_HII_HANDLE HiiHandle, UINT16 Class)
{
    EFI_STATUS                  Status = EFI_SUCCESS; 
    AMI_SMBIOS_PROTOCOL         *AmiSmbiosProtocol = NULL; 
    SMBIOS_TABLE_ENTRY_POINT    *SmbiosTableEntryPoint = NULL;
    UINT8                       *SmbiosDataTable = NULL;
    UINT8                       *SrcBuffer, *StructureFoundPtr, *DataPtr;
    CHAR16                      s16[100];
    UINT8                       i;
    EFI_GUID                    BuildNamingFfsGuid = BUILD_NAMING_FFS_GUID;
    UINTN                       DataAddr = 0;
    UINTN                       DataSize = 0;
    CHAR16                      *LicenseDefault = L"Not Defined                   ";
    BOOLEAN                     IsDefault = TRUE;
    UINT8                       strLenLimit = 0; 
//LEM_D20140718_IG_LicenseSpecUpdate Start
    CHAR16                      *StringY = L"Y",*StringN = L"N";
    UINT8                       count = 0,OA21Flag = 0;
    UINTN                       VariableSize;
//LEM_D20140718_IG_LicenseSpecUpdate End
//LEM_D20150417_CZ_Multilanguage Start    
    EFI_GUID			        gLenovoGlobalGuid = LENOVO_GLOBAL_VARIABLE_GUID;
    OA21_MARKER			        OA21Marker;
    UINT32			            Attributes = 0;
    CHAR16                      *ECVersion = CONVERT_TO_WSTRING(Lenovo_EC_VERSION);
    UINTN                       VarSize;
    UINT8                       EcMajorVersion = 'A', EcMinorVersion = 0;
    
    
//LEM_D20150417_CZ_Multilanguage End
    if ( Class != MAIN_FORM_SET_CLASS ) return;
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM] InitSMBStrings entry \n" ));
    
    VarSize = sizeof(EcMajorVersion);
    // Get EC version from ECRev1 & ECRev2 variables
    Status = pRS->GetVariable( L"ECRev1",   //'A' ~ 'Z'
                               &gLenovoGlobalVariableGuid,
                               NULL,
                               &VarSize,
                               &EcMajorVersion );
    LEM_DEBUG((DEBUG_VERBOSE,"  GetVariable ECRev1 %r, EcMajorVersion %x \n",Status, EcMajorVersion ));
    
    VarSize = sizeof(EcMinorVersion);
    Status = pRS->GetVariable( L"ECRev2",   //00 ~ 99
                               &gLenovoGlobalVariableGuid,
                               NULL,
                               &VarSize,
                               &EcMinorVersion );
    LEM_DEBUG((DEBUG_VERBOSE,"  GetVariable ECRev2 %r, EcMinorVersion %x \n",Status, EcMinorVersion ));
    
    InitString(HiiHandle, STRING_TOKEN(STR_EBD_CONTL_VER_STRING_VALUE), L"%s%02d%c", ECVersion, EcMinorVersion, EcMajorVersion);
    
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if (EFI_ERROR(Status)) return;

    SmbiosTableEntryPoint = AmiSmbiosProtocol->SmbiosGetTableEntryPoint();
    if(SmbiosTableEntryPoint == NULL){
        ASSERT(FALSE);
        return ;
    }
    SmbiosDataTable = (UINT8*)SmbiosTableEntryPoint->TableAddress;

// update SMBIOS BIOS version value (type 0)
    SrcBuffer = SmbiosDataTable;
    if (LnvFindStructureType(&SrcBuffer, &StructureFoundPtr, 0, 1)) { 

        //First String!!        
        StructureFoundPtr += ((LEM_SMBIOS_STRUCTURE*)StructureFoundPtr)->Length;
        DataPtr = StructureFoundPtr;
        while(*DataPtr != 0) DataPtr++;
        DataPtr++;
        //Second String!!
        i = 0;
        strLenLimit = 0;
        while(DataPtr[i] != 0) {
            if(strLenLimit <20){
                s16[i] = (CHAR16)DataPtr[i]; //BIOS Version
                strLenLimit++;
            }
            i++;
        }
        s16[strLenLimit] = L'\0';
        DataPtr += i+1;
        InitString(HiiHandle, STRING_TOKEN(STR_SMB_BIOS_VERSION_VALUE), L"%s", s16);

        //Third String!!
        i = 0;
        strLenLimit = 0;
        while(DataPtr[i] != 0) {
            if(strLenLimit <20){
                s16[i] = (CHAR16)DataPtr[i]; //BIOS Release Date
                strLenLimit++;
            }
            i++;
        }
        s16[strLenLimit] = L'\0';
        DataPtr += i+1;
        InitString(HiiHandle, STRING_TOKEN(STR_SMB_BIOS_DATE_VALUE), L"%s", s16);
    }

// update SMBIOS UUID and Product Name and serial Number Value (type 1)
    SrcBuffer = SmbiosDataTable;
    if (LnvFindStructureType(&SrcBuffer, &StructureFoundPtr, 1, 1)) { 
        
        //UUID
        DataPtr = StructureFoundPtr;
        DataPtr += 0x8; //offset 8 : UUID
 	    InitString(HiiHandle, STRING_TOKEN(STR_SMB_SYSTEM_UUID_VALUE), 
            L"%02X%02X%02X%02X-%02X%02X-%02X%02X-%02X%02X-%02X%02X%02X%02X%02X%02X", 
            DataPtr[3],DataPtr[2],DataPtr[1],DataPtr[0],
            DataPtr[5],DataPtr[4],
            DataPtr[7],DataPtr[6],
            DataPtr[8],DataPtr[9],
            DataPtr[10],DataPtr[11],DataPtr[12],DataPtr[13],DataPtr[14],DataPtr[15]);

        //First String!!        
        StructureFoundPtr += ((LEM_SMBIOS_STRUCTURE*)StructureFoundPtr)->Length;
        DataPtr = StructureFoundPtr;
        while(*DataPtr != 0) DataPtr++;
        DataPtr++;

        //Second String!!  
        i = 0;
        strLenLimit = 0;
        while(DataPtr[i] != 0) {
            if(strLenLimit </*20*/30){
                s16[i] = (CHAR16)DataPtr[i]; //Product Name, type 1 05h
                strLenLimit++;
            }                
            i++;
        }
        s16[strLenLimit] = L'\0';
        DataPtr += i+1;
        InitString(HiiHandle, STRING_TOKEN(STR_SMB_MACHINE_YPTE_MODEL_VALUE), L"%s", s16);

        //Third String!! 
        i = 0;
        strLenLimit = 0;
        while(DataPtr[i] != 0) {
            if(strLenLimit </*20*/30){
                s16[i] = (CHAR16)DataPtr[i];  //Version, type 1 06
                strLenLimit++;
            }
            i++;
        }
        s16[strLenLimit] = L'\0';
        DataPtr += i+1;
        InitString(HiiHandle, STRING_TOKEN(STR_SMB_SYSTEM_BOARD_IDENTIFIER_VALUE), L"%s", s16);

        //Fourth String!! 
        i = 0;
        strLenLimit = 0;
        while(DataPtr[i] != 0) {
//LEM_D20150724_CZ_SerialNumSizeCtr Start
#if defined SmbiosType1_SerialNumber_Maximum_Length && SmbiosType1_SerialNumber_Maximum_Length
            if(strLenLimit < SmbiosType1_SerialNumber_Maximum_Length){
#else
            if(strLenLimit < 20){
#endif
//LEM_D20150724_CZ_SerialNumSize End
                s16[i] = (CHAR16)DataPtr[i]; //Serial Number, type 1 07
                strLenLimit++;
            }
            i++;
        }
        s16[strLenLimit] = L'\0';
        DataPtr += i+1;
        InitString(HiiHandle, STRING_TOKEN(STR_SMB_SERIAL_NUMBER_VALUE), L"%s", s16);
    }

// update SMBIOS license status value (type 2)
    SrcBuffer = SmbiosDataTable;
    if (LnvFindStructureType(&SrcBuffer, &StructureFoundPtr, 2, 1)) { 
        
        i = *(StructureFoundPtr+6)-1;
        StructureFoundPtr += ((LEM_SMBIOS_STRUCTURE*)StructureFoundPtr)->Length;
        DataPtr = StructureFoundPtr;
        //i = 2;
        while(i) {
            if (*DataPtr == 0) i--;
            DataPtr++;
        }

//LEM_D20140718_IG_LicenseSpecUpdate Start
        //Third string
        i = 0;
        strLenLimit = 0;
        while(DataPtr[i] != 0) {
            if(strLenLimit <100) {
                s16[i] = (CHAR16)DataPtr[i];  //Version,Type 2, Offset 06h 
                strLenLimit++;  
            }
            i++;
        }
        s16[strLenLimit] = L'\0';
        if(MemCmp((UINT8*)s16 , (UINT8*)LicenseDefault , strLenLimit*sizeof(CHAR16))) IsDefault = FALSE; 

        //Lenovo Desktop OEM Activation 3.0 BIOS Specification 1.5.docx
        //The string's format is as follows:
        //"<OA3 DPK P/N>" + "<SPACE>" + "WIN" + "<SPACE>" + "<OA3 License Key ID>"

        if(IsDefault)
        {
//LEM_D20150417_CZ_Multilanguage Start         	
//            InitString(HiiHandle, STRING_TOKEN(STR_SMB_LICENSE_STATUS_VALUE), L"%s", s16);
//LEM_D20150417_CZ_Multilanguage End         	
        }
		else
        {
	        i = 0;
	        strLenLimit = 0;
	        while(DataPtr[i] != 0) {
	            if(strLenLimit <100) {
	                s16[i] = (CHAR16)DataPtr[i];  
	                strLenLimit++;  
	            }
	            
	            if(s16[i] == L' ') count++;
	            if(count == 2) break;
	            
                i++;
	        }
	        s16[strLenLimit] = L'\0';
	        InitString(HiiHandle, STRING_TOKEN(STR_SMB_LICENSE_STATUS_VALUE), L"%s", s16);
	        
	        if(count == 2){
	            i++;
	            strLenLimit = 0;
	            while(DataPtr[i] != 0) {
	                if(strLenLimit <100) {
	                    s16[strLenLimit] = (CHAR16)DataPtr[i];  
	                    strLenLimit++;  
	                }
	                i++;
	            }
	            s16[strLenLimit] = L'\0';
	            InitString(HiiHandle, STRING_TOKEN(STR_OA3_LICENSE_KEY_ID_VALUE), L"%s", s16);
	        }
        }
        
        VariableSize = sizeof(UINT8);
        Status = pRS->GetVariable(L"OA2.1MarkerStatus",
                        &gLenovoGlobalVariableGuid,
                        NULL,
                        &VariableSize,
                        &OA21Flag
                        );
//LEM_D20150417_CZ_Multilanguage Start         
//        if(OA21Flag){
//            InitString(HiiHandle, STRING_TOKEN(STR_OA21_MARKER_VALUE), L"%s", StringY);
//        }else{
//            InitString(HiiHandle, STRING_TOKEN(STR_OA21_MARKER_VALUE), L"%s", StringN);
//        }
        VariableSize = sizeof(OA21_MARKER);
        if (!EFI_ERROR(Status))
        OA21Marker.OA21Markerflag = OA21Flag;

        Status = pRS->SetVariable(L"OA21Marker",
                        &gLenovoGlobalGuid,
                        EFI_VARIABLE_BOOTSERVICE_ACCESS,
                        VariableSize,
                        &OA21Marker
                        ); 
//LEM_D20150417_CZ_Multilanguage end 
        DataPtr += i+1; 
//LEM_D20140718_IG_LicenseSpecUpdate End   
    }   

// update SMBIOS Asset Tag value (type 3)
	SrcBuffer = SmbiosDataTable;
    if (LnvFindStructureType(&SrcBuffer, &StructureFoundPtr, 3, 1)) { 
        //jump front three string
        StructureFoundPtr += ((LEM_SMBIOS_STRUCTURE*)StructureFoundPtr)->Length;
        DataPtr = StructureFoundPtr;
        i = 3;
        while(i) {
            if (*DataPtr == 0) i--;
            DataPtr++;
        }
        //Fourth string        
        i = 0;
        strLenLimit = 0;
        while(DataPtr[i] != 0) {
            if(strLenLimit <25) {
                s16[i] = (CHAR16)DataPtr[i]; //Asset Tag Number ,Type 3, Offset 08h up to 25 digits
                strLenLimit++;
            }
            i++;
        }
        s16[strLenLimit] = L'\0';
        DataPtr += i+1;
        InitString(HiiHandle, STRING_TOKEN(STR_SMB_ASSET_TAG_NUMBER_VALUE), L"%s", s16);		
    }
#if (BuildNaming_SUPPORT)
    //Status = GetFFSDataAddress(BuildNamingFfsGuid,BuildNaming_FV_ADDRESS, &DataAddr, &DataSize);
//    if (!EFI_ERROR(Status)) {
//        i = 0;    
//        for(i=0;i<5;i++)
//        s16[i] = (CHAR16)(((UINT8*)DataAddr)[i]);    
//        s16[i] = '\0';       
//    	InitString(HiiHandle, STRING_TOKEN(STR_SMB_BB_VERSION_VALUE), L"%s", s16);
//X.YY£¨SMBIOS Type 11 string2£©
    {
        BBVersionHob            *LEMBBVersionHob = NULL;
        EFI_HOB_GUID_TYPE       *Hob;
        EFI_GUID                gLEMBBVersionHobGuid = LEM_BB_VERSION_HOB_GUID;
        EFI_GUID                guidHobList = HOB_LIST_GUID;
        VOID                    *pHobList = NULL;

        pHobList = GetEfiConfigurationTable(pST,&guidHobList);
        if (pHobList) {
            Hob = (EFI_HOB_GUID_TYPE*)pHobList;  
            while (!EFI_ERROR(Status = FindNextHobByType(EFI_HOB_TYPE_GUID_EXTENSION, &Hob)))  {    
                if (guidcmp(&Hob->Name, &gLEMBBVersionHobGuid)==0) {
                    LEMBBVersionHob = (BBVersionHob*)(Hob + 1);
#if defined SmbiosType11_SUPPORT && SmbiosType11_SUPPORT == 1
                    InitString(HiiHandle, STRING_TOKEN(STR_SMB_BB_VERSION_VALUE), L"%c.%c%c", (BOOT_BLOCK_MAJOR_VERSION+0x30),LEMBBVersionHob->BBMinV1,LEMBBVersionHob->BBMinV2);
#endif
                    break;
                }
            }
        }
    }
//   }
#endif
    return;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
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
