#define PLDM_FUNCTION_LIST 
 

typedef VOID (PLDM_IMPORT_HOOK) (VOID);




    PLDM_IMPORT_HOOK *PldmImportTblBefore_HookList[] = {

   NULL
};
	
	PLDM_IMPORT_HOOK *PldmImportTblAfter_HookList[] = {

   NULL
};

typedef VOID (PLDM_EXPORT_HOOK) (VOID);




    PLDM_EXPORT_HOOK *PldmExportTblBefore_HookList[] = {

   NULL
};
    
    PLDM_EXPORT_HOOK *PldmExportTblAfter_HookList[] = {

   NULL
};

#include <Token.h>