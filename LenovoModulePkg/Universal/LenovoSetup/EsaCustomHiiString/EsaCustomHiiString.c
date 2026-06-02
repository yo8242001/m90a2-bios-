#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AutoId.h>
#include <AmiDxeLib.h>
#include <AMIVfr.h>
#include <Protocol/HiiString.h>
#include "SetupStrTokens.h"
#include <Protocol\AMIPostMgr.h>
#include <Protocol\EsaTseInterfaces.h>
#include <GenericVar.h>

static EFI_HII_HANDLE                 gEsaHiiHandle = NULL;

#pragma pack(1)

typedef struct
{
    EFI_STRING_ID TseStringId;  //TSE, ESA share the same StringId
    EFI_STRING_ID EsaStringId;  //update to ESA String
} ESA_STRING_OVERRIDE_STRUCTURE;

#pragma pack()

ESA_STRING_OVERRIDE_STRUCTURE  EsaStringOverrideTable[] = {
        {STRING_TOKEN(STR_TIME_HELP),       STRING_TOKEN(STR_TIME_ESA_HELP)},
        {STRING_TOKEN(STR_DATE_HELP),       STRING_TOKEN(STR_DATE_ESA_HELP)}
};

ESA_STRING_OVERRIDE_STRUCTURE  CptStringOverrideTable[] = {
        { STRING_TOKEN(STR_COMPUTRACE2_ENABLED),    STRING_TOKEN(STR_COMPUTRACE2_ENABLE_ACTIVATED)}
};

/**
  some ESA String are not the same as TSE
**/
VOID
UpdateEsaCustomHiiString(
        IN EFI_EVENT Event,
        IN VOID *Context
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    CHAR8*                          Languages = NULL;
    UINTN                           LangSize = 0;
    CHAR8*                          CurrentLanguage;
    BOOLEAN                         LastLanguage = FALSE;
    EFI_HII_STRING_PROTOCOL         *gEsaHiiString = NULL;
    UINTN                           BufferLength = 0;
    CHAR16                          *StringBuffer = NULL;
    CHAR8                           *SupportedLanguages = NULL;
    UINTN                           i = 0;
    ESA_INTERFACES_FOR_TSE          *sEsaInterfaceForTSE = NULL;
    
    
    //it's ESA mode
    Status = pBS->LocateProtocol(&gEsaInterfacesForTseProtocolGuid, NULL, (void**) &sEsaInterfaceForTSE);
    if(EFI_ERROR(Status)) return;
    
    Status = pBS->LocateProtocol(&gEfiHiiStringProtocolGuid, NULL, (VOID **) &gEsaHiiString);
    if(EFI_ERROR(Status)) return;
    
    Status = gEsaHiiString->GetLanguages(gEsaHiiString, gEsaHiiHandle, Languages, &LangSize);
    if(Status == EFI_BUFFER_TOO_SMALL) {
        Status = pBS->AllocatePool(EfiBootServicesData, LangSize, (VOID**)&Languages);
        if(EFI_ERROR(Status)) {
            //
            //not enough resources to allocate string
            //
            return;
        }
        Status = gEsaHiiString->GetLanguages(gEsaHiiString, gEsaHiiHandle, Languages, &LangSize);
    }
    SupportedLanguages = Languages;
    
    for(i = 0;i<sizeof(EsaStringOverrideTable)/sizeof(ESA_STRING_OVERRIDE_STRUCTURE);i++){
        LastLanguage = FALSE;
        Languages = SupportedLanguages;
        while(!LastLanguage) {
            //
            //point CurrentLanguage to start of new language
            //
            CurrentLanguage = Languages;
            while(*Languages != ';' && *Languages != 0)
                Languages++;
            
            //
            //Last language in language list
            //
            if(*Languages == 0) {
                LastLanguage = TRUE;
                
                BufferLength = 0;
                Status = gEsaHiiString->GetString (gEsaHiiString, CurrentLanguage, gEsaHiiHandle, EsaStringOverrideTable[i].EsaStringId, StringBuffer, &BufferLength, NULL);
                if (Status == EFI_BUFFER_TOO_SMALL){
                    Status = pBS->AllocatePool(EfiBootServicesData, BufferLength, (VOID**)&StringBuffer);
                    if(!EFI_ERROR(Status)){
                        Status = gEsaHiiString->GetString (gEsaHiiString, CurrentLanguage, gEsaHiiHandle, EsaStringOverrideTable[i].EsaStringId, StringBuffer, &BufferLength, NULL);
                        if(!EFI_ERROR(Status)){
                            Status = gEsaHiiString->SetString(gEsaHiiString, gEsaHiiHandle, EsaStringOverrideTable[i].TseStringId, CurrentLanguage, StringBuffer, NULL);
                        }
                        if(StringBuffer) pBS->FreePool(StringBuffer);
                    }
                }
            } else {
                //
                //put null-terminator
                //
                *Languages = 0;
                
                BufferLength = 0;
                Status = gEsaHiiString->GetString (gEsaHiiString, CurrentLanguage, gEsaHiiHandle, EsaStringOverrideTable[i].EsaStringId, StringBuffer, &BufferLength, NULL);
                if (Status == EFI_BUFFER_TOO_SMALL){
                    Status = pBS->AllocatePool(EfiBootServicesData, BufferLength, (VOID**)&StringBuffer);
                    if(!EFI_ERROR(Status)){
                        Status = gEsaHiiString->GetString (gEsaHiiString, CurrentLanguage, gEsaHiiHandle, EsaStringOverrideTable[i].EsaStringId, StringBuffer, &BufferLength, NULL);
                        if(!EFI_ERROR(Status)){
                            Status = gEsaHiiString->SetString(gEsaHiiString, gEsaHiiHandle, EsaStringOverrideTable[i].TseStringId, CurrentLanguage, StringBuffer, NULL);
                        }
                        if(StringBuffer) pBS->FreePool(StringBuffer);
                    }
                }
                
                *Languages = ';';       //restore original character
                Languages++;
            }
        }
    }
    
    if(SupportedLanguages) pBS->FreePool(SupportedLanguages);
    
    return;
}


/**
 update computrace Enable string when computrace2.0 is actived
**/
VOID
UpdateCptActiveHiiString(
        IN EFI_EVENT Event,
        IN VOID *Context
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    CHAR8*                          Languages = NULL;
    UINTN                           LangSize = 0;
    CHAR8*                          CurrentLanguage;
    BOOLEAN                         LastLanguage = FALSE;
    EFI_HII_STRING_PROTOCOL         *gEsaHiiString = NULL;
    UINTN                           BufferLength = 0;
    CHAR16                          *StringBuffer = NULL;
    CHAR8                           *SupportedLanguages = NULL;
    UINTN                           i = 0;
    ESA_INTERFACES_FOR_TSE          *sEsaInterfaceForTSE = NULL;
    COMPUTRACE_DATA                 ComputraceData;
    UINTN                           ComputraceDataSize = sizeof(COMPUTRACE_DATA);
    EFI_GUID                        ComputraceDataGuid=COMPUTRACE_DATA_GUID;
    

    Status = pRS->GetVariable(L"ComputraceDataFlag",
                                &ComputraceDataGuid,
                                NULL,
                                &ComputraceDataSize,
                                &ComputraceData);
    LEM_DEBUG(( DEBUG_VERBOSE , "UpdateCptActiveHiiString getvariable: %r \n" ,Status)) ;
    LEM_DEBUG(( DEBUG_VERBOSE , "UpdateCptActiveHiiString ComputraceData.flag: %x \n" ,ComputraceData.Flag)) ;
    
    if((!EFI_ERROR(Status))&&(ComputraceData.Flag==1)){
    Status = pBS->LocateProtocol(&gEfiHiiStringProtocolGuid, NULL, (VOID **) &gEsaHiiString);
    if(EFI_ERROR(Status)) return;
    LEM_DEBUG(( DEBUG_VERBOSE , "UpdateCptActiveHiiString 1 \n" )) ;
    Status = gEsaHiiString->GetLanguages(gEsaHiiString, gEsaHiiHandle, Languages, &LangSize);
    if(Status == EFI_BUFFER_TOO_SMALL) {
        Status = pBS->AllocatePool(EfiBootServicesData, LangSize, (VOID**)&Languages);
        if(EFI_ERROR(Status)) {
            //
            //not enough resources to allocate string
            //
            return;
            LEM_DEBUG(( DEBUG_VERBOSE , "UpdateCptActiveHiiString 2 \n" )) ;
        }
        Status = gEsaHiiString->GetLanguages(gEsaHiiString, gEsaHiiHandle, Languages, &LangSize);
        LEM_DEBUG(( DEBUG_VERBOSE , "UpdateCptActiveHiiString 3 \n" )) ;
    }
    SupportedLanguages = Languages;
    
    for(i = 0;i<sizeof(CptStringOverrideTable)/sizeof(ESA_STRING_OVERRIDE_STRUCTURE);i++){
        LEM_DEBUG(( DEBUG_VERBOSE , "UpdateCptActiveHiiString 4 \n" )) ;
        LastLanguage = FALSE;
        Languages = SupportedLanguages;
        while(!LastLanguage) {
            //
            //point CurrentLanguage to start of new language
            //
            CurrentLanguage = Languages;
            while(*Languages != ';' && *Languages != 0)
                Languages++;
            
            //
            //Last language in language list
            //
            if(*Languages == 0) {
                LastLanguage = TRUE;
                
                BufferLength = 0;
                Status = gEsaHiiString->GetString (gEsaHiiString, CurrentLanguage, gEsaHiiHandle, CptStringOverrideTable[i].EsaStringId, StringBuffer, &BufferLength, NULL);
                LEM_DEBUG(( DEBUG_VERBOSE , "UpdateCptActiveHiiString 5: %r \n" ,Status)) ;
                if (Status == EFI_BUFFER_TOO_SMALL){
                    Status = pBS->AllocatePool(EfiBootServicesData, BufferLength, (VOID**)&StringBuffer);
                    LEM_DEBUG(( DEBUG_VERBOSE , "UpdateCptActiveHiiString 6: %r \n" ,Status)) ;
                    if(!EFI_ERROR(Status)){
                        Status = gEsaHiiString->GetString (gEsaHiiString, CurrentLanguage, gEsaHiiHandle, CptStringOverrideTable[i].EsaStringId, StringBuffer, &BufferLength, NULL);
                        LEM_DEBUG(( DEBUG_VERBOSE , "UpdateCptActiveHiiString 7: %r \n" ,Status)) ;
                        if(!EFI_ERROR(Status)){
                            Status = gEsaHiiString->SetString(gEsaHiiString, gEsaHiiHandle, CptStringOverrideTable[i].TseStringId, CurrentLanguage, StringBuffer, NULL);
                            LEM_DEBUG(( DEBUG_VERBOSE , "UpdateCptActiveHiiString 8: %r \n" ,Status)) ;
                        }
                        if(StringBuffer) pBS->FreePool(StringBuffer);
                    }
                }
            } else {
                //
                //put null-terminator
                //
                *Languages = 0;
                
                BufferLength = 0;
                Status = gEsaHiiString->GetString (gEsaHiiString, CurrentLanguage, gEsaHiiHandle,CptStringOverrideTable[i].EsaStringId, StringBuffer, &BufferLength, NULL);
                LEM_DEBUG(( DEBUG_VERBOSE , "UpdateCptActiveHiiString 9: %r \n" ,Status)) ;
                if (Status == EFI_BUFFER_TOO_SMALL){
                    Status = pBS->AllocatePool(EfiBootServicesData, BufferLength, (VOID**)&StringBuffer);
                    LEM_DEBUG(( DEBUG_VERBOSE , "UpdateCptActiveHiiString 10: %r \n" ,Status)) ;
                    if(!EFI_ERROR(Status)){
                        Status = gEsaHiiString->GetString (gEsaHiiString, CurrentLanguage, gEsaHiiHandle,CptStringOverrideTable[i].EsaStringId, StringBuffer, &BufferLength, NULL);
                        LEM_DEBUG(( DEBUG_VERBOSE , "UpdateCptActiveHiiString 11: %r \n" ,Status)) ;
                        if(!EFI_ERROR(Status)){
                            Status = gEsaHiiString->SetString(gEsaHiiString, gEsaHiiHandle, CptStringOverrideTable[i].TseStringId, CurrentLanguage, StringBuffer, NULL);
                            LEM_DEBUG(( DEBUG_VERBOSE , "UpdateCptActiveHiiString 12: %r \n" ,Status)) ;
                        }
                        if(StringBuffer) pBS->FreePool(StringBuffer);
                    }
                }
                
                *Languages = ';';       //restore original character
                Languages++;
            }
        }
    }
   }
    if(SupportedLanguages) pBS->FreePool(SupportedLanguages);
    
    return;
}

VOID
EsaCustomHiiString(
    EFI_HII_HANDLE  HiiHandle,
    UINT16          Class
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    static VOID                 *SetupRegistration;
    static EFI_GUID             SetupEnterGuid = AMITSE_SETUP_ENTER_GUID;
    static EFI_EVENT            SetupEnterEvent;
    void                        *Interface = NULL;
    static VOID                 *CptSetupRegistration;
    static EFI_EVENT            CptSetupEnterEvent;
    
    gEsaHiiHandle = HiiHandle;
    
    Status = pBS->LocateProtocol (&SetupEnterGuid, NULL, &Interface);
    if (!EFI_ERROR(Status)) {
        UpdateEsaCustomHiiString(NULL, NULL);
        UpdateCptActiveHiiString(NULL, NULL);

    }else{

        // Register callback on TSE event to update IFR data
        RegisterProtocolCallback(
            &SetupEnterGuid, UpdateEsaCustomHiiString,
            NULL, &SetupEnterEvent, &SetupRegistration
        );
        
        RegisterProtocolCallback(
            &SetupEnterGuid, UpdateCptActiveHiiString,
            NULL, &CptSetupEnterEvent, &CptSetupRegistration
        );

    }
    
    return;
}
