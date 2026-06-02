#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Protocol\LEMPostFlagProtocol.h>


extern EFI_BOOT_SERVICES      *gBS;
extern EFI_RUNTIME_SERVICES   *gRT;

/**
  call this function when enter setup menu
**/
VOID InitLEMPostFlagSetupData (VOID)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_POST_FLAG_PROTOCOL      *PostFlagProtocol = NULL;
    EFI_GUID                    mEfiLEMPostFlagProtocolGuid = EFI_LEM_POST_FLAG_PROTOCOL_GUID;
    LEM_POSTFLAG                mLEMPostFlagSetupData;
    UINTN                       DataSize = 0;
    EFI_GUID                    mLenovoGlobalVariableGuid = LENOVO_GLOBAL_VARIABLE_GUID;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] InitLEMPostFlagSetupData \n"  )) ;
    
    Status = pBS->LocateProtocol(&mEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(!EFI_ERROR(Status)){
        if(PostFlagProtocol->Signature == 0x55AA){
            Status = PostFlagProtocol->ReadPostFlag(0, sizeof(LEM_POSTFLAG), &mLEMPostFlagSetupData);
            if(!EFI_ERROR(Status)){
                DataSize = sizeof(LEM_POSTFLAG);
                
                Status = gRT->SetVariable ( LEMPostFlagSetupDataVarName,
                        &mLenovoGlobalVariableGuid,
                        EFI_VARIABLE_BOOTSERVICE_ACCESS,
                        DataSize,
                        &mLEMPostFlagSetupData
                      );
            }
        }
    }
    
    return;
}
