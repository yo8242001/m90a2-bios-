//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

//**********************************************************************
// $Header: /Alaska/Tools/template.c 6     1/13/10 2:13p Felixp $
//
// $Revision: 6 $
//
// $Date: 1/13/10 2:13p $
//**********************************************************************
// Revision History
// ----------------
// $Log: /Alaska/Tools/template.c $
// 
// 6     1/13/10 2:13p Felixp
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:  <This File's Name>
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************
#include <Token.h>
#include <Pei.h>
#include <AmiPeiLib.h>
#include <AmiCspLib.h>
#include <Ppi/NbPpi.h>
#include <Ppi/SbPpi.h>
//EIP579964 [USI][Lenovo-AIO][M90a-2] Intel SST Audio SST SSID wrong >>+ 
#include <Setup.h> 
#include "OemPkg\Include\Library\OEMBoardIdLib.h"
#include <Ppi\ReadOnlyVariable2.h>
#include <Library/PeiServicesLib.h>
//EIP579964 [USI][Lenovo-AIO][M90a-2] Intel SST Audio SST SSID wrong <<+ 

EFI_GUID gAmiPeiNbCustomPpiGuid = AMI_PEI_NB_CUSTOM_PPI_GUID;
EFI_GUID gAmiPeiSbCustomPpiGuid = AMI_PEI_SB_CUSTOM_PPI_GUID;

//AMI_NB_PCI_SSID_TABLE_STRUCT OemNbSsidTable01[] = { NB_PCI_DEVICES_SSID_TABLE_01 };
//AMI_SB_PCI_SSID_TABLE_STRUCT OemSbSsidTable01[] = { SB_PCI_DEVICES_SSID_TABLE_01 };

//static AMI_PEI_NB_CUSTOM_PPI OemNbCustomPpi01 = { OemNbSsidTable01 };
//static AMI_PEI_SB_CUSTOM_PPI OemSbCustomPpi01 = { NULL, OemSbSsidTable01 };
AMI_NB_PCI_SSID_TABLE_STRUCT OemNbSsidTableM90A2GPU[] = { NB_PCI_DEVICES_SSID_TABLE_M90A_2_GPU };
AMI_SB_PCI_SSID_TABLE_STRUCT OemSbSsidTableM90A2GPU[] = { SB_PCI_DEVICES_SSID_TABLE_M90A_2_GPU };

AMI_NB_PCI_SSID_TABLE_STRUCT OemNbSsidTableM90A2UMA[] = { NB_PCI_DEVICES_SSID_TABLE_M90A_2_UMA };
AMI_SB_PCI_SSID_TABLE_STRUCT OemSbSsidTableM90A2UMA[] = { SB_PCI_DEVICES_SSID_TABLE_M90A_2_UMA };

AMI_NB_PCI_SSID_TABLE_STRUCT OemNbSsidTableM848ZGPU[] = { NB_PCI_DEVICES_SSID_TABLE_M848Z_GPU };
AMI_SB_PCI_SSID_TABLE_STRUCT OemSbSsidTableM848ZGPU[] = { SB_PCI_DEVICES_SSID_TABLE_M848Z_GPU };

AMI_NB_PCI_SSID_TABLE_STRUCT OemNbSsidTableM90A2LCGPU[] = { NB_PCI_DEVICES_SSID_TABLE_M90A_2_LC_GPU };
AMI_SB_PCI_SSID_TABLE_STRUCT OemSbSsidTableM90A2LCGPU[] = { SB_PCI_DEVICES_SSID_TABLE_M90A_2_LC_GPU };

AMI_NB_PCI_SSID_TABLE_STRUCT OemNbSsidTableM848ZUMA[] = { NB_PCI_DEVICES_SSID_TABLE_M848Z_UMA };
AMI_SB_PCI_SSID_TABLE_STRUCT OemSbSsidTableM848ZUMA[] = { SB_PCI_DEVICES_SSID_TABLE_M848Z_UMA };

static AMI_PEI_NB_CUSTOM_PPI OemNbCustomPpiM90A2GPU = { OemNbSsidTableM90A2GPU };
static AMI_PEI_SB_CUSTOM_PPI OemSbCustomPpiM90A2GPU = { NULL, OemSbSsidTableM90A2GPU };

static AMI_PEI_NB_CUSTOM_PPI OemNbCustomPpiM90A2UMA = { OemNbSsidTableM90A2UMA };
static AMI_PEI_SB_CUSTOM_PPI OemSbCustomPpiM90A2UMA = { NULL, OemSbSsidTableM90A2UMA };

static AMI_PEI_NB_CUSTOM_PPI OemNbCustomPpiM848ZGPU = { OemNbSsidTableM848ZGPU };
static AMI_PEI_SB_CUSTOM_PPI OemSbCustomPpiM848ZGPU = { NULL, OemSbSsidTableM848ZGPU };

static AMI_PEI_NB_CUSTOM_PPI OemNbCustomPpiM90A2LCGPU= { OemNbSsidTableM90A2LCGPU };
static AMI_PEI_SB_CUSTOM_PPI OemSbCustomPpiM90A2LCGPU = { NULL, OemSbSsidTableM90A2LCGPU };

static AMI_PEI_NB_CUSTOM_PPI OemNbCustomPpiM848ZUMA = { OemNbSsidTableM848ZUMA };
static AMI_PEI_SB_CUSTOM_PPI OemSbCustomPpiM848ZUMA= { NULL, OemSbSsidTableM848ZUMA };



//static EFI_PEI_PPI_DESCRIPTOR OemCustomPpi01[] = {
//    { EFI_PEI_PPI_DESCRIPTOR_PPI , \
//      &gAmiPeiNbCustomPpiGuid, &OemNbCustomPpi01 },
//    { EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST, \
//      &gAmiPeiSbCustomPpiGuid, &OemSbCustomPpi01 }
//};

static EFI_PEI_PPI_DESCRIPTOR OemCustomPpiM90A2GPU[] = {
    { EFI_PEI_PPI_DESCRIPTOR_PPI , \
      &gAmiPeiNbCustomPpiGuid, &OemNbCustomPpiM90A2GPU },
    { EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST, \
      &gAmiPeiSbCustomPpiGuid, &OemSbCustomPpiM90A2GPU }
};

static EFI_PEI_PPI_DESCRIPTOR OemCustomPpiM90A2UMA[] = {
    { EFI_PEI_PPI_DESCRIPTOR_PPI , \
      &gAmiPeiNbCustomPpiGuid, &OemNbCustomPpiM90A2UMA },
    { EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST, \
      &gAmiPeiSbCustomPpiGuid, &OemSbCustomPpiM90A2UMA }
};

static EFI_PEI_PPI_DESCRIPTOR OemCustomPpiM848ZGPU[] = {
    { EFI_PEI_PPI_DESCRIPTOR_PPI , \
      &gAmiPeiNbCustomPpiGuid, &OemNbCustomPpiM848ZGPU },
    { EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST, \
      &gAmiPeiSbCustomPpiGuid, &OemSbCustomPpiM848ZGPU }
};

static EFI_PEI_PPI_DESCRIPTOR OemCustomPpiM90A2LCGPU[] = {
    { EFI_PEI_PPI_DESCRIPTOR_PPI , \
      &gAmiPeiNbCustomPpiGuid, &OemNbCustomPpiM90A2LCGPU },
    { EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST, \
      &gAmiPeiSbCustomPpiGuid, &OemSbCustomPpiM90A2LCGPU }
};

static EFI_PEI_PPI_DESCRIPTOR OemCustomPpiM848ZUMA[] = {
    { EFI_PEI_PPI_DESCRIPTOR_PPI , \
      &gAmiPeiNbCustomPpiGuid, &OemNbCustomPpiM848ZUMA },
    { EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST, \
      &gAmiPeiSbCustomPpiGuid, &OemSbCustomPpiM848ZUMA }
};

EFI_STATUS EFIAPI OemSSIDInit (
    IN       EFI_PEI_FILE_HANDLE   FileHandle,
    IN CONST EFI_PEI_SERVICES     **PeiServices )
{
    EFI_STATUS  Status = EFI_SUCCESS;    
//EIP579964 [USI][Lenovo-AIO][M90a-2] Intel SST Audio SST SSID wrong >>*     
    EFI_PEI_READ_ONLY_VARIABLE2_PPI *ReadOnlyVariable   =   NULL;
    UINTN                           VariableSize        =   sizeof(SETUP_DATA);
    SETUP_DATA                      SetupData; 
    EFI_GUID                        gSetupGuid          =   SETUP_GUID;
    UINT8                           BoardId;

    
    Status = PeiServicesLocatePpi (&gEfiPeiReadOnlyVariable2PpiGuid, 0, NULL, (VOID **) &ReadOnlyVariable);
    if(EFI_ERROR(Status)) return Status;

    Status = ReadOnlyVariable->GetVariable(ReadOnlyVariable, L"Setup", &gSetupGuid, NULL, &VariableSize, &SetupData);
    if(EFI_ERROR(Status)) return Status;
    
    //-UINT8 BoardId = OemGetBoardId(); 
        
    
  //  BoardId = OemGetBoardId();
  
    BoardId = SetupData.OemBoardID;
    /*
     * BoardID = 0 : M90a-2 GPU TPM computrace LI 31B817AA
     * BoardID = 1 : M90a-2 UMA TPM computrace LI 31BA17AA
     * BoardID = 2 : M848z  GPU  LC 32C117AA       
     * BoardID = 3 : M90a-2 GPU  LC 31B917AA
     * BoardID = 4 : M848z  UMA LC 32C217AA
     */
    //STrace ("OemSSIDInit BoardId = %d\n",BoardId);
//EIP579964 [USI][Lenovo-AIO][M90a-2] Intel SST Audio SST SSID wrong <<*       
    switch (BoardId)
    {
    
        case 0:
            Status = (*PeiServices)->InstallPpi( PeiServices, OemCustomPpiM90A2GPU );
            break;
        case 1:
            Status = (*PeiServices)->InstallPpi( PeiServices, OemCustomPpiM90A2UMA );
            break;
        case 2:
            Status = (*PeiServices)->InstallPpi( PeiServices, OemCustomPpiM848ZGPU );
            break;
        case 3:
            Status = (*PeiServices)->InstallPpi( PeiServices, OemCustomPpiM90A2LCGPU );
            break;
        case 4:
            Status = (*PeiServices)->InstallPpi( PeiServices, OemCustomPpiM848ZUMA );
            break; 
        default:
            
            break;            
    }
    //Status = (*PeiServices)->InstallPpi( PeiServices, OemCustomPpi01 );

	return Status;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
