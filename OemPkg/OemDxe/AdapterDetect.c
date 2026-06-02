//******************************************************************************
// Revision History
// ----------------
// $Log: $
//
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: AdapterDetect.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AmiCspLib.h>
#include <Library\LEMCSPLib.h>
#include "ErrorMessage.h"
#include <AmiCspLib.h>
#include <Protocol\LEMErrorMessage.h>
#include <GenericVar.h>
#include <Library\OEMEMLib.h>
#include <Library/BaseLib.h>
//EIP602436 >>>
//#include <Protocol/CpuInfo.h>
#include <Protocol\AmiCpuInfo.h>
//EIP602436 <<<

//------------------------------------------------------------------------------
// Variable Declaration
//------------------------------------------------------------------------------
#define CPU_35W			35
#define CPU_65W			65

#define	CPU_6C			6
#define	CPU_8C			8

#define ADAPTER_45W		0x2D
#define ADAPTER_65W		0x41
#define ADAPTER_90W		0x5A
#define ADAPTER_120W	0x78	
#define ADAPTER_135W	0x87
#define ADAPTER_150W	0x96	
#define ADAPTER_170W	0xAA
#define ADAPTER_230W	0xE6	
#define ADAPTER_270W	0xFF//0x10E	
#define ADAPTER_300W	0xFF//0x12C	

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:         WaitIBF
//
// Description:       
//
// Input:             VOID 
//
// Output:            VOID
//
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
void WaitIBF()
{
    UINT8 Data = 0;
    UINT16 Count = 3000;
    
    while(Count--){
        Data = IoRead8(0x66);
        if(!(Data&0x02)){
            break;
        }
        pBS->Stall(1);
    }
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:         WaitOBF
//
// Description:       
//
// Input:             VOID 
//
// Output:            VOID
//
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
void WaitOBF()
{
    UINT8 Data = 0;
    UINT16 Count = 3000;
    
    while(Count--){
        Data = IoRead8(0x66);
        if(Data&0x01){
            break;
        }
        pBS->Stall(1);
    }
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:         GetCpuDtp
//
// Description:       
//
// Input:             VOID 
//
// Output:            UINT16
//
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT16 GetCpuTdp(VOID)
{
    UINT16  CpuTdp = 0;
    UINT8   PowerUnit = 0;

    PowerUnit=(UINT8)(AsmReadMsr64(0x606) & 0xf);  
    CpuTdp=(UINT16)((AsmReadMsr64 (0x614) & 0x7fff) >> PowerUnit );
    return CpuTdp;
}

//EIP602436 >>>
//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:         GetCpuCores
//
// Description:       
//
// Input:             VOID 
//
// Output:            UINT8
//
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
/*UINT8 GetCpuCores(VOID)
{
	UINT8				NumCores = 0;
    CPU_INFO            *GetCpuInfo = NULL;
	EFI_STATUS          Status = EFI_SUCCESS;
    CPU_INFO_PROTOCOL	*DxeCpuInfo;

	Status = pBS->LocateProtocol (&gCpuInfoProtocolGuid, NULL, (VOID **) &DxeCpuInfo);
    if (!EFI_ERROR (Status)) 
    {
		GetCpuInfo = DxeCpuInfo->CpuInfo;
		NumCores = GetCpuInfo->NumCores;
    }

	return NumCores;
}*/

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:         GetCpuBrandString
//
// Description:       
//
// Input:             VOID 
//
// Output:            CHAR8*
//
//------------------------------------------------------------------------------
CHAR8 * 
GetCpuBrandString(VOID)
{
    CHAR8               *CPUString;
    //CPU_INFO            *GetCpuInfo = NULL;
    EFI_STATUS          Status = EFI_SUCCESS;
    //CPU_INFO_PROTOCOL   *DxeCpuInfo;
    AMI_CPU_INFO_PROTOCOL   *Cpu = NULL ;
    AMI_CPU_INFO            *CpuInfo = NULL ;
    EFI_GUID                AmiCpuInfoProtocolGuid = AMI_CPU_INFO_PROTOCOL_GUID ;

    /*Status = pBS->LocateProtocol (&gCpuInfoProtocolGuid, NULL, (VOID **) &DxeCpuInfo);
    
    if (!EFI_ERROR (Status)) 
    {
        GetCpuInfo = DxeCpuInfo->CpuInfo;
        CPUString=GetCpuInfo->BrandString;
    }
    //else{*/
        Status = pBS->LocateProtocol ( &AmiCpuInfoProtocolGuid , NULL , &Cpu ) ;

        if (!EFI_ERROR (Status)) {
            Status = Cpu->GetCpuInfo ( Cpu , 0 , &CpuInfo ) ;
            
            if (!EFI_ERROR (Status))
                CPUString = CpuInfo->BrandString;
        }
    //}

    return CPUString;
}
//EIP602436 <<<

//EIP594193 [USI][Lenovo-AIO][M90a-2] Update the M90a2/M930z2/M838z2 auto detect power adaptor function rule. >>*
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   ProcGetDefaultMaxRatio
//
// Description: Get CPU MAX Default Ratio
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT8 GetCpuBrandType ()
{
    UINTN       CpuNumber               =   0;
    CHAR8       *CpuBrandString;
    UINT8       CpuType = 0xFF;
    //i9 = 1;i7 = 2;i5 = 3;i3 = 4;Celeron = 5;Pentium = 6;

    CpuBrandString = GetCpuBrandString();

    while (*CpuBrandString != 0) {
        if (*CpuBrandString == 'i'){
            if (*(CpuBrandString + 1) == '3') {
                CpuType = 4;
                DebugPrint((UINTN)-1,"CPU i3\n");
                break;
            }else if (*(CpuBrandString + 1) == '5') {
                CpuType = 3;
                DebugPrint((UINTN)-1,"CPU i5\n");
                break;
            }else if (*(CpuBrandString + 1) == '7') {
                CpuType = 2;
                DebugPrint((UINTN)-1,"CPU i7\n");
                break;                
            }else if (*(CpuBrandString + 1) == '9') {
                CpuType = 1;
                DebugPrint((UINTN)-1,"CPU i9\n");
                break;
            }
        } else if (*CpuBrandString == 'C' && *(CpuBrandString + 1) == 'e' && *(CpuBrandString + 2) == 'l' && *(CpuBrandString + 3) == 'e' && *(CpuBrandString + 4) == 'r' && *(CpuBrandString + 5) == 'o' && *(CpuBrandString + 6) == 'n' ) {
            CpuType = 5;
            DebugPrint((UINTN)-1,"CPU Celeron\n");
            break;            
        } else if (*CpuBrandString == 'P' && *(CpuBrandString + 1) == 'e' && *(CpuBrandString + 2) == 'n' && *(CpuBrandString + 3) == 't' && *(CpuBrandString + 4) == 'i' && *(CpuBrandString + 5) == 'u' && *(CpuBrandString + 6) == 'm' ) {
            CpuType = 6;
            DebugPrint((UINTN)-1,"CPU Pentium\n");
            break;                    
        } else {
            ++CpuBrandString;
            CpuNumber++;
            if (CpuNumber > 1000){
                break;                
            }
        }
    }

    return CpuType;
}
//EIP594193 [USI][Lenovo-AIO][M90a-2] Update the M90a2/M930z2/M838z2 auto detect power adaptor function rule. <<*

//EIP602436 >>>
//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:         CheckAdapterError
//
// Description:       check if Adapt Power fail. 
//
// Input:             NULL                    
//    
// Output:            NULL    
//
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID
CheckAdapterError(IN UINT16 ErrorNumber)
{
	CHAR16      *TinyMode		= L"Warning: The connected AC adapter has a lower wattage than the recommended model - Please connect the AC adapter which was shipped with the system for best system performance.";	
	CHAR16		*TioMode		= L"Warning: The connected AC adapter has a lower wattage than the recommended model - Please connect the AC adapter with higher wattage which was shipped with the system for best system performance.";
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       offset33 = 0, CurrentAdapterWatt = 0, offset34 = 0;
    //UINT8       CpuCore = 0;
    UINT16      CpuWatt = 0;
	UINT8       CpuType = 0; //EIP594193 [USI][Lenovo-AIO][M90a-2] Update the M90a2/M930z2/M838z2 auto detect power adaptor function rule. >>+
    EFI_GUID    SetupGuid = SETUP_GUID;
    SETUP_DATA  SetupData;
    UINTN       SetupDataSize = sizeof(SETUP_DATA);
    UINT8       ProperAdapterWatt = 0;
    UINT8                   PrevProperAdapterWatt = 0;
    UINTN                   ProperAdapterWattSize = 1;
    UINT8                   PrevCpuType = 0;
    UINTN                   CpuTypeSize = 1;
    UINT8                   PrevIsEPrivacy = 0;
    UINT8                   IsEPrivacy = 0;
    UINTN                   IsEPrivacySize = 1;

	// 1. read offset 33 for Current Adapter Watt
    WaitIBF();
    IoWrite8(0x66,0x80);
    WaitIBF();
    IoWrite8(0x62,0x33);
    WaitOBF();
    offset33 = IoRead8(0x62);
#if defined(STRING_STATUS_SUPPORT) && (STRING_STATUS_SUPPORT == 1)
    DebugPrint((UINTN)-1,"offset33 = %d\n", offset33);
#endif    
    // 1-230W, 2-170W, 3-150W, 4-135W, 5-Others
    switch(offset33)
    {
        case 1:
            CurrentAdapterWatt = 230;
            break;
            
        case 2:
            CurrentAdapterWatt = 170;
            break;
            
        case 3:
            CurrentAdapterWatt = 150;
            break;
            
        case 4:
            CurrentAdapterWatt = 135;
            break;
            
        case 5:
        default:
            CurrentAdapterWatt = 0;
            break;    
    }
#if defined(STRING_STATUS_SUPPORT) && (STRING_STATUS_SUPPORT == 1)
    DebugPrint((UINTN)-1,"CurrentAdapterWatt = %d\n", CurrentAdapterWatt);
#endif 
    // 2. Calculate Proper Adapter Watt by OemBoardID, CpuWatt, CpuCore and E-Privacy
    // read offset 34 for LVDS-Panel type
    WaitIBF();
    IoWrite8(0x66,0x80);
    WaitIBF();
    IoWrite8(0x62,0x34);
    WaitOBF();
    offset34 = IoRead8(0x62);
    
    //CpuCore = GetCpuCores();
    CpuWatt = GetCpuTdp();
//#if defined(STRING_STATUS_SUPPORT) && (STRING_STATUS_SUPPORT == 1)
    //DebugPrint((UINTN)-1,"CpuCore = %d\n", CpuCore);
    //DebugPrint((UINTN)-1,"CpuWatt = %d\n", CpuWatt);
//#endif    
//EIP602436 <<<
	
    Status = pRS->GetVariable(L"Setup",&SetupGuid,NULL,&SetupDataSize,&SetupData);
    if(EFI_ERROR(Status))
        return;
#if defined(STRING_STATUS_SUPPORT) && (STRING_STATUS_SUPPORT == 1)
    DebugPrint((UINTN)-1,"SetupData.OemBoardID = %d\n", SetupData.OemBoardID);    
#endif
//EIP594193 [USI][Lenovo-AIO][M90a-2] Update the M90a2/M930z2/M838z2 auto detect power adaptor function rule. >>*
    /*
     * BoardID = 0 : M90a2 GPU TPM computrace LI 31B817AA 170W
     * BoardID = 1 : M90a2 UMA TPM computrace LI 31BA17AA if i9/i7/E-Privacy 170W else 150  
     * BoardID = 2 : M838z2  GPU  LC 32C117AA 170W(X)
     *               M838z2  GPU  LC 32C117AA 135W(2022/02/16) 
     * BoardID = 3 : M930z2  GPU  LC 31B917AA 170W
     * BoardID = 4 : M838z2  UMA LC 32C217AA if i9/i7 170W else 135(X)  
     *               M838z2  UMA LC 32C217AA 135W(2022/02/16) 
     */
    
    CpuType = GetCpuBrandType ();
    
    switch(SetupData.OemBoardID)
    {
        case 0: 
            ProperAdapterWatt = 170;
            break;
            
        case 1:
            ProperAdapterWatt = 170;
            if((CpuType > 2)) ProperAdapterWatt = 150;
            if((offset34 == 0x0F)) ProperAdapterWatt = 170;
            break;
            
        case 2:
            //24A- ProperAdapterWatt = 170;
            ProperAdapterWatt = 135;
            break;
            
        case 3:
            ProperAdapterWatt = 170;
            break;
            
        case 4:
            //24A- ProperAdapterWatt = 170;
            //24A-if((CpuType > 2)) ProperAdapterWatt = 135;
            ProperAdapterWatt = 135;
            break;
        default:
            ProperAdapterWatt = 0;
            break;    
    }


#if 0
    if(SetupData.OemBoardID == 1)  // UMA
    {
        //EIP531752 [USI][Lenovo-AIO][M90a][27A] New power Adaptor detect rule >>++
        /*
        if(CpuWatt == 58)
        {
            ProperAdapterWatt = 150;
        }
        else if(CpuWatt == 65)
        {
            if(CpuCore == 10)
                ProperAdapterWatt = 170;
            else
                ProperAdapterWatt = 150;
        }
        */
        ProperAdapterWatt = 150;
        //EIP531752 [USI][Lenovo-AIO][M90a][27A] New power Adaptor detect rule <<++
        //offset34 = 0x06 - LG non-Touch LM238WF2
        //         = 0x07 - BOE M238FHM-N20
        //         = 0x0E - LG Touch LM238WF5
        //         = 0x0F - Innolux M238HCR, support E-Privacy
        if(offset34 == 0x0F)
            ProperAdapterWatt = 170;
    }
    else  //dGPU
    {   
        //EIP531752 [USI][Lenovo-AIO][M90a][27A] New power Adaptor detect rule >>++
        /*
        if(CpuWatt == 58)
        {
            ProperAdapterWatt = 170;
        }
        else if(CpuWatt == 65)
        {
            if(CpuCore == 10)
                ProperAdapterWatt = 230;
            else
                ProperAdapterWatt = 170;
        }*/
        if(SetupData.OemBoardID == 0 || SetupData.OemBoardID == 3)
        {
            //M90a Li dGPU & M90a LC
            ProperAdapterWatt = 170;
        }else{
            //M838 & M838 UMA
            ProperAdapterWatt = 150;
        }
    }
#endif
//EIP594193 [USI][Lenovo-AIO][M90a-2] Update the M90a2/M930z2/M838z2 auto detect power adaptor function rule. <<*	
#if defined(STRING_STATUS_SUPPORT) && (STRING_STATUS_SUPPORT == 1)
    DebugPrint((UINTN)-1,"ProperAdapterWatt = %d\n", ProperAdapterWatt);
#endif
    // 3. if CurrentAdapterWatt < ProperAdapterWatt, add error message
    if(CurrentAdapterWatt<ProperAdapterWatt)
    {
        AddErrorMessageToList(0x1803, 0, TinyMode);
       #if ERROR_LOG_SUB_FUNCTION
       LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 29, 0, NULL, NULL);
       #endif
    }
    
//EIP602436 >>>
    Status = pRS->GetVariable(
                    L"ProperAdapterWatt",
                    &SetupGuid,
                    NULL,
                    &ProperAdapterWattSize,
                    &PrevProperAdapterWatt
                    );

    if (Status == EFI_NOT_FOUND || PrevProperAdapterWatt != ProperAdapterWatt){
        Status = pRS->SetVariable(
                    L"ProperAdapterWatt",
                    &SetupGuid, 
                    EFI_VARIABLE_BOOTSERVICE_ACCESS | 
                    EFI_VARIABLE_RUNTIME_ACCESS, 
                    1, 
                    &ProperAdapterWatt
                );
    }

    Status = pRS->GetVariable(
                    L"CpuType",
                    &SetupGuid,
                    NULL,
                    &CpuTypeSize,
                    &PrevCpuType
                    );

    if (Status == EFI_NOT_FOUND || PrevCpuType != CpuType){
        Status = pRS->SetVariable(
                    L"CpuType",
                    &SetupGuid, 
                    EFI_VARIABLE_BOOTSERVICE_ACCESS | 
                    EFI_VARIABLE_RUNTIME_ACCESS, 
                    1, 
                    &CpuType
        );
    }
    Status = pRS->GetVariable(
                        L"IsEPrivacy",
                        &SetupGuid,
                        NULL,
                        &IsEPrivacySize,
                        &PrevIsEPrivacy
                        );
    
    IsEPrivacy = (offset34 == 0x0F)? 1: 0;

    if (Status == EFI_NOT_FOUND || PrevIsEPrivacy != IsEPrivacySize){
        Status = pRS->SetVariable(
                    L"IsEPrivacy",
                    &SetupGuid, 
                    //EFI_VARIABLE_NON_VOLATILE | 
                    EFI_VARIABLE_BOOTSERVICE_ACCESS | 
                    EFI_VARIABLE_RUNTIME_ACCESS, 
                    1, 
                    &IsEPrivacy
        );
    }
//EIP602436 <<<
	    
    return;
}
