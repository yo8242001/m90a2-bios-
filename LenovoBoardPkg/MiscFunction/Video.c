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
#include <token.h>
#include <AmiLib.h>
//EIP589303 [USI][Lenovo-AIO][M90a-2] BIOS Item "Active Video" has error.>>+
#include <AmiDxeLib.h>
#include <Setup.h> 
//EIP589303 [USI][Lenovo-AIO][M90a-2] BIOS Item "Active Video" has error.<<+

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

//EIP589303 [USI][Lenovo-AIO][M90a-2] BIOS Item "Active Video" has error. >>*
/**
    This function check ActiveVideoValue.
  
    @param[in][out] ActiveVideoItem   Pointer to the ActiveVideoItem.
                                      //-0-IGD;1-IGD+PEG

    @retval    EFI_STATUS
**/
EFI_STATUS 
GetActiveVideoValueRoutine(
  IN OUT UINTN     *ActiveVideoItem    //out: 0-IGD / 1-IGD+PEG;
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    
//NEED OEM+ODM Porting!!!
//"OEM need to update them according to different platform."
/*
    UINT8           StartBus;
    UINT8           PEGDev;
    UINT8           Buffer8;
    UINT8           IGDVGA = 0;     //0:Absent 1:Present
    UINT8           PEGVGA = 0;     //0:Absent 1:Present
    UINT8           PCIVGA = 0;     //0:Absent 1:Present
    EFI_GUID        gSetupGuid = SETUP_GUID;
    SETUP_DATA      gSetup;
    UINTN           VariableSize=sizeof(SETUP_DATA);

    Status = pRS->GetVariable(L"Setup",&gSetupGuid, NULL, &VariableSize, &gSetup);
//IGDVGA
    if (MmPci32(0, 2, 0, 0) != 0xffffffff) IGDVGA = 1;

//PEGVGA
    for (PEGDev = 1; PEGDev <= 6; PEGDev++) {    //Device1~6
        StartBus = MmPci8(0, PEGDev, 0, 0x19);
        if (MmPci32(StartBus, 0, 0, 0) != 0xffffffff){
            Buffer8=MmPci8(StartBus,0,0,11);
            if (Buffer8 == 3) PEGVGA = 1;
        }
    }

//PCIVGA
    StartBus = MmPci8(0, 0x1e, 0, 0x1A);
    if (MmPci32(StartBus, 0, 0, 0) != 0xffffffff){
        Buffer8=MmPci8(StartBus,0,0,11);
        if (Buffer8 == 3) PCIVGA = 1;
    }
        *ActiveVideoItem = 2;

    //IGD (IGD->PEG->PCI)
        if (gSetup.PrimaryVideo == 0) {
            if (IGDVGA == 1) {   
            *ActiveVideoItem = 2;
            return Status;
            }
            if (PEGVGA == 1) {
            *ActiveVideoItem = 0;
            return Status;
            }
            if (PCIVGA == 1) {
            *ActiveVideoItem = 1;
            return Status;
            }
        }
    //PEG (PEG->IGD->PCI)
        if (gSetup.PrimaryVideo == 4) {
            if (PEGVGA == 1) {
            *ActiveVideoItem = 0;
            return Status;
            }
            if (IGDVGA == 1) {   
            *ActiveVideoItem = 2;
            return Status;
            }
            if (PCIVGA == 1) {
            *ActiveVideoItem = 1;
            return Status;
            }
        }
    //PCI (PCI->IGD->PEG)
        if (gSetup.PrimaryVideo == 2) {
            if (PCIVGA == 1) {
            *ActiveVideoItem = 1;
            return Status;
            }
            if (IGDVGA == 1) {   
            *ActiveVideoItem = 2;
            return Status;
            }
            if (PEGVGA == 1) {
            *ActiveVideoItem = 0;
            return Status;
            }
        }
    //Auto (PCI->PEG->IGD)
        if (gSetup.PrimaryVideo == 5) {
            if (PEGVGA == 1) {
            *ActiveVideoItem = 0;
            return Status;
            }
            if (PCIVGA == 1) {
            *ActiveVideoItem = 1;
            return Status;
            }   
            if (IGDVGA == 1) {   
            *ActiveVideoItem = 2;
            return Status;
            }       
        }
    
//After Porting Done, return EFI_SUCCESS; !!!
    return EFI_SUCCESS;
*/
/*    
    LEM_DEBUG (( DEBUG_VERBOSE ,
            "[!!!NEED OEM ODM PORTING!!!] you must porting the %a function according your project, if you have done it, please remove this\n" ,
            __FUNCTION__ )) ;
    return EFI_NOT_READY ;
*/
//Note: Current implementation assumes that M90a2/M848z/M930z series are only support SG in dGPU Sku in PEG10(B0/D1/F0)
// Which can be detected through a designated GPI pin and the GPI status is saved in SetupData.GpuDetect
    SETUP_DATA      SetupData;
    UINTN           VariableSize;
    EFI_GUID        gEfiSetupGuid = SETUP_GUID;
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(
            L"Setup",
            &gEfiSetupGuid,
            NULL,
            &VariableSize,
            &SetupData
            ); 
    if(EFI_ERROR(Status)) return EFI_NOT_READY;
    *ActiveVideoItem  = SetupData.GpuDetect;
    return EFI_SUCCESS;
}
//EIP589303 [USI][Lenovo-AIO][M90a-2] BIOS Item "Active Video" has error. <<*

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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
