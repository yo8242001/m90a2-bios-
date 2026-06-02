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
#include <AmiLib.h>
#include <LEMHddSecurity.h>
#include <OA2RomHoleData.h>
#include <LEMHddSecurity.h>
#include <Library\OEMEMLib.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Protocol\AssetIDProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <PasswordOperPrivilege.h>
#include "WMISwSmi.h"
#include <Protocol\RomHoleReplacementProtocol.h>
#include <SysMgmtPsw.h>
#include <Library/ManufactureLib.h>

#include <Library/WmiPasswordLib.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern ACPI_WMI_OperationRegion    	*ACPIWMIO;
extern BOOLEAN     PopInSystem;
extern BOOLEAN     PapInSystem;
extern BOOLEAN     HdpInSystem;
extern EFI_LENOVO_ASSETID_PROTOCOL  *gAssetIdSmmProtocol;
extern EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL  *gEfiLenovoPasswordEncodeSmmProtocol;
extern LEM_PASSWORD_SMM_READ_PROTOCOL	*gLemPasswordSmmRead;
extern EFI_GUID    	    gSetupGuid;
extern SETUP_DATA       SetupData;
extern BOOLEAN CheckDeploymentMode();
AMITSESETUP             AMITSESetupVar;
UINT32                  Attributes = 0;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
static BOOLEAN     PasswordChangFlag = FALSE;
static EFI_STATUS  WmiSetBiosPasswordStatus = EFI_ABORTED; //LEM_D20180523_BZ_WMI_CFGWIN_ERROR
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#define _CharIsAlphaNumericSpecial(c) ((c >= 0x20) && (c <= 0x7E))

BOOLEAN     PAPChangFlag=FALSE;
BOOLEAN     POPChangFlag=FALSE;

BOOLEAN     PapInSystemOem = FALSE;
BOOLEAN     PopInSystemOem = FALSE;
UINT64      PopRetryTimes=0,PapRetryTimes=0;
LEM_HDD_SECURITY_CONFIG_ALL   LemHddSecurityConfig;

#define _CharIsAlphaNumericSpecial(c) ((c >= 0x20) && (c <= 0x7E))
//#define CharIsNotAllowed(c) ((c == ':') || (c == ',') || (c == '"'))

UINT64 WMI_MAX_PAPPOP_RETRY_COUNT = 3;
extern BOOLEAN     WMI_RECURSION_INVOKE;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

EFI_STATUS  GetHDPStatus()
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINTN                   VariableSize = sizeof(LEM_HDD_SECURITY_CONFIG_ALL);

    Status = pRS->GetVariable (LEMHddSecurityConfigVarName, \
                                  &gLEMHddSecurityConfigVariableGuid, \
                                  NULL, 
                                  &VariableSize,
                                  &LemHddSecurityConfig
                                 );
    return  Status;
}
//LEM_D20151110_CZ_WMICreatMasterHDP End
 
/**
    Procedure:   ComputeBufferCRC
    Description: compute buffer CRC 
    
    @param  UINT8 *Buffer, 
    @param  UINT32 Length, 
    @param  UINT16 *Crc16Value
    
    @retval    
            
**/
VOID  ComputeBufferCRC(UINT8 *Buffer, UINT32 Length, UINT16 *Crc16Value)
{
    UINT8 i;
    UINT16 crc = 0x00;
    while(Length--)
    {
        for(i=0x80; i!=0; i>>=1)
        {
            if((crc&0x8000)!=0) {crc<<=1; crc^=0x1021;}
            else crc<<=1;
            if((*Buffer&i)!=0) crc^=0x1021;
        }
        Buffer++;
    }
    *Crc16Value = crc;
}
 
/**
    Procedure:   CheckPapStatus
    Description: check PAP Status
    
    @param  
    
    @retval    
            
**/
EFI_STATUS  CheckPapStatus()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINTN                           VariableSize = sizeof(AMITSESETUP);
    CHAR16                          TestPassword[SETUP_PASSWORD_LENGTH + 1],i=0;
    
    
    Status = pRS->GetVariable(L"AMITSESetup",
        &gAmiTseSetupVarGuid,
        NULL,
        &VariableSize,
        &AMITSESetupVar
    );
    if(EFI_ERROR(Status)) return Status;
    
    MemSet( TestPassword, sizeof(TestPassword), 0 );
        
    if (MemCmp( TestPassword, &AMITSESetupVar.AdminPassword[0], SETUP_PASSWORD_LENGTH * sizeof(CHAR16) ) ){
        PapInSystemOem = TRUE;
    }else{
        PapInSystemOem = FALSE;
    }
    
    if (MemCmp( TestPassword, &AMITSESetupVar.UserPassword[0], SETUP_PASSWORD_LENGTH * sizeof(CHAR16) ) ){
        PopInSystemOem = TRUE;
    }else{
        PopInSystemOem = FALSE;
    }
    
    return EFI_SUCCESS;
}

/**
    Performs Strong password check

    @param UINT8 *pPasswordBuffer,
    @param UINTN PasswordSize
    
    @retval EFI_STATUS
        EFI_UNSUPPORTED - If password input doesn't meet Lenovo Strong password requirement.
        EFI_SUCCESS - If password input meets Lenovo Strong password requirement.
    
**/
EFI_STATUS
WMIStrongPasswordCheck(UINT8 *pPasswordBuffer, UINTN   PasswordSize)
{
    EFI_STATUS                Status;
    CHAR16                    Password[PASSWORD_MAX_SIZE];
    UINT8                     *ConversionBuf = NULL;
    UINTN                     Index = 0;
    UINT8                     Index1 = 0;
    
    
    //skip EfiLenovoStrongPasswordCheck if input password is empty.
    if(PasswordSize == 0) return EFI_SUCCESS;
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"  WMIStrongPasswordCheck start \n"));
    
    if(ACPIWMIO->WENC== 0) {      //if ascii us
        if(ACPIWMIO->WKBD==1) {
            //It is French
            ConversionBuf = (UINT8*) FrToUs;
        } else if(ACPIWMIO->WKBD==2) {
            ConversionBuf = (UINT8*) GrToUs;
        }
        
    // Get the equivalent conversion character as per the Keyboard selected.
        if(ConversionBuf) {
            for( Index=0; Index < PasswordSize; Index++) {
                //for(Index1=0; Index1 < AsciiStrLen(ConversionBuf); Index1+=3) {
                for(Index1=0; ; Index1+=3) {
                    if(('\0' == ConversionBuf[Index1 + 0]) && ('\0' == ConversionBuf[Index1 + 1]) && ('\0' == ConversionBuf[Index1 + 2]))
                    {
                        LEM_DEBUG((DEBUG_VERBOSE,"  ConversionBuf[%x] break \n",Index1));
                        break;
                    }
                    
                    if((pPasswordBuffer[Index] == ConversionBuf[Index1 + 0]) || \
                             (pPasswordBuffer[Index] == ConversionBuf[Index1 + 1]) ){
                        pPasswordBuffer[Index] = ConversionBuf[Index1 + 2];
                        break;
                    }
                }
            }
        }
    }
    
    //Convert ASCII password string to Unicode string.
    AsciiStrToUnicodeStr(pPasswordBuffer,Password);
    Status = gEfiLenovoPasswordEncodeSmmProtocol->EfiLenovoStrongPasswordCheck(
                    Password,
                    PasswordSize
                    );
    if(Status == EFI_UNSUPPORTED) {
        LEM_DEBUG((DEBUG_VERBOSE,"\n [LEM} Strong password check failed!!!"));
        ACPIWMIO->PAR0 = WmiStrongPasswordCheckFailed;
    }
    
    return Status;
}

/**
    Procedure:   WMIPasswordEncode
    Description: encode password
    
    @param  UINT8 *pPasswordBuffer,
    @param  UINT8 *pHashResult,
    @param  BOOLEAN EncodeHDP
    
    @retval EFI_STATUS 
            
**/
EFI_STATUS  WMIPasswordEncode(UINT8 *pPasswordBuffer,UINT8 *pHashResult,BOOLEAN EncodeHDP)
{
    EFI_STATUS  Status = EFI_ABORTED;
    UINTN   i, j;
    UINT8   Ascii = 0xff;
    UINT16   Password[PASSWORD_MAX_SIZE];
    CHAR16      TestPassword[PASSWORD_MAX_SIZE];
    BOOLEAN    NullInputNewPWD = TRUE;      

    
    LEM_DEBUG((DEBUG_VERBOSE,"  WMIPasswordEncode start \n"));
    
    //Clear buffer;
    MemSet( Password, PASSWORD_MAX_SIZE*sizeof(UINT16), 0 );
    for( i=0; i<PASSWORD_MAX_SIZE; i++ ) {
        if((pPasswordBuffer[i] != 0x00))
            NullInputNewPWD = FALSE;
    }
        
    if(ACPIWMIO->WENC==0){      //if ascii us
        if(ACPIWMIO->WKBD==1){
            //It is French
            for( i=0; i<PASSWORD_MAX_SIZE; i++ ){
                for(j=0; j<(sizeof(FrToUs)/3); j++) {
                    if(('\0' == FrToUs[j][0]) && ('\0' == FrToUs[j][1]) && ('\0' == FrToUs[j][2]))
                    {
                        LEM_DEBUG((DEBUG_VERBOSE,"  FrToUs[%x][] break \n",j));
                        break;
                    }
                    
                    if( pPasswordBuffer[i] ==FrToUs[j][0] || pPasswordBuffer[i] ==FrToUs[j][1]){
                        pPasswordBuffer[i]= FrToUs[j][2];
                        break;
                    }
                }
            }
        }
        
        if(ACPIWMIO->WKBD==2){
            //It is German
            for( i=0; i<PASSWORD_MAX_SIZE; i++ ){
                for(j=0; j<(sizeof(GrToUs)/3); j++) {
                    if(('\0' == GrToUs[j][0]) && ('\0' == GrToUs[j][1]) && ('\0' == GrToUs[j][2]))
                    {
                        LEM_DEBUG((DEBUG_VERBOSE,"  GrToUs[%x][] break \n",j));
                        break;
                    }
                    
                    if( pPasswordBuffer[i] ==GrToUs[j][0] || pPasswordBuffer[i] ==GrToUs[j][1]){
                        pPasswordBuffer[i]= GrToUs[j][2];
                        break;
                    }
                }
            }
        }
        
        for( i=0; i<PASSWORD_MAX_SIZE; i++ ) {
            if(pPasswordBuffer[i] == 0x00) break;
            Password[i] =(UINT16)pPasswordBuffer[i];
        }
    }else{/*
        //convert  PS2Scan code to ascii us
        for( i=0; i<PASSWORD_MAX_SIZE; i++ ) {
            j=2*i;
            if((pPasswordBuffer[j] == 0x00)||(pPasswordBuffer[j+1] == 0x00)) break;                                 //Q20100818_ZDF
            if('0'<=pPasswordBuffer[j]&&pPasswordBuffer[j]<='9') Password[i]=(UINT16)(pPasswordBuffer[j]-'0');      //Q20100818_ZDF
                else if('a'<=pPasswordBuffer[j]&&pPasswordBuffer[j]<='f') Password[i]=(UINT16)(pPasswordBuffer[j]-'a')+10;  //Q20100818_ZDF
                    else if('A'<=pPasswordBuffer[j]&&pPasswordBuffer[j]<='F') Password[i]=(UINT16)(pPasswordBuffer[j]-'A')+10;  //Q20100818_ZDF
                        else return EFI_ABORTED;
            if('0'<=pPasswordBuffer[j+1]&&pPasswordBuffer[j+1]<='9') Password[i]=Password[i]*0x10+(UINT16)(pPasswordBuffer[j+1]-'0');               //Q20100818_ZDF
                else if('a'<=pPasswordBuffer[j+1]&&pPasswordBuffer[j+1]<='f') Password[i]=Password[i]*0x10+(UINT16)(pPasswordBuffer[j+1]-'a')+10;   //Q20100818_ZDF
                    else if('A'<=pPasswordBuffer[j+1]&&pPasswordBuffer[j+1]<='F') Password[i]=Password[i]*0x10+(UINT16)(pPasswordBuffer[j+1]-'A')+10;//Q20100818_ZDF
                        else return EFI_ABORTED;
        }
        //convert  PS2Scan code to ascii 
        for( i=0; i<PASSWORD_MAX_SIZE; i++ ) {
            if(Password[i] == 0x00) break;
            for(j=0; j<(sizeof(Ascii_Scancode)/4); j++) {
                if( Password[i] ==Ascii_Scancode[j][3]) {
                    Ascii = Ascii_Scancode[j][1];
                    break;
                }
            }
            if(j == (sizeof(Ascii_Scancode)/4)) Ascii = 0xff;   //Q20100816A_ZDF    
            Password[i] = Ascii;
        }
    */}
    
    //Check whether password is valid, should be 0~9 or A~Z or a~z
    for( i=0; i<PASSWORD_MAX_SIZE; i++ ) {
        if(Password[i]!=0){
            //#define _CharIsAlphaNumericSpecial(c) ((c >= (CHAR16)0x20) && (c <= (CHAR16)0x7E))
            //#define CharIsNotAllowed(c) ((c == L':') || (c == L',') || (c == L'"'))
            //if(CharIsNotAllowed(Password[i])) return WmiInvalidParameter;
            if(!_CharIsAlphaNumericSpecial(Password[i])) {
                ACPIWMIO->PAR0 = WmiInvalidParameter;
                return EFI_INVALID_PARAMETER;
            }
            
            //if((Password[i]<'0')||('9'<Password[i]&&Password[i]<'A')||('Z'<Password[i]&&Password[i]<'a')||('z'<Password[i])){
            //    if(Password[i]!=';'){//if not FR keyboard's "m"
            //            return WmiInvalidParameter;
            //    }
            //}
        }
    }
    //skip EfiLenovoPapPopEncode if input password is empty
    MemSet( TestPassword, sizeof(TestPassword), 0 );
    if (!MemCmp( TestPassword, Password, PASSWORD_MAX_SIZE * sizeof(CHAR16) ) ){
        MemCpy(pHashResult,Password,ASSETID_PW_LENGTH);  
        if( NullInputNewPWD )    
            return EFI_SUCCESS;
        else
            return EFI_ABORTED;
    }

    if(EncodeHDP){
        Status = gEfiLenovoPasswordEncodeSmmProtocol->EfiLenovoPasswordEncode (
                    Password,
                    PASSWORD_MAX_SIZE,
                    pHashResult,
                    VALID_HASH_RESULT_LENGTH);
    }else{
        Status = gEfiLenovoPasswordEncodeSmmProtocol->EfiLenovoPapPopEncode (
                    Password,
                    PASSWORD_MAX_SIZE,
                    pHashResult,
                    ASSETID_PW_LENGTH);
    }
    return EFI_SUCCESS;
}
#if RBM_SUPPORT_HDP

/**
    Procedure:   CheckHdpSystemSettingWithMailBox
    Description: Check Hdd password status
    
    @param  MAILBOX_HDP_CHG_INPUT *HddPasswordMailBox
    
    @retval EFI_STATUS 
            
**/
EFI_STATUS  
CheckHdpSystemSettingWithMailBox(ASSETID_MAILBOX_BLOCK_STRUC *HddPasswordMailBox)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT8                   HdpSetFlagTemp = 0;
    
    UINT8                   HddPasswordType = 0;
    UINT8                   PrintedPortNum = 0;
    UINT8                   i = 0;
    UINT8                   *OrgUHDPHashed = NULL;
    UINT8                   *OrgMHDPHashed = NULL;
    UINT32                  PasswordSize = VALID_HASH_RESULT_LENGTH;
    UINT8                   SystemHDDPWDType = 0; //LEM_D20150625_IH_WMIHDPWType
    BOOLEAN                 MFGModeCreatHDPFlag = FALSE;

    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] CheckHdpSystemSettingWithMailBox entry \n"));
    if(!gLemPasswordSmmRead) return EFI_ABORTED;
    if((ACPIWMIO->WPTY) > MNVP9Type) return EFI_ABORTED; //skip pop pap
    
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, VALID_HASH_RESULT_LENGTH, &OrgUHDPHashed);
    if(EFI_ERROR(Status)) goto FreeHdpAlloPool;
    
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, VALID_HASH_RESULT_LENGTH, &OrgMHDPHashed);
    if(EFI_ERROR(Status)) goto FreeHdpAlloPool;
    
    // WMI >>
    if((ACPIWMIO->WPTY >= UHDP0Type) && (ACPIWMIO->WPTY <= MHDP19Type)){
        PrintedPortNum = (ACPIWMIO->WPTY - UHDP0Type)/2;
        HddPasswordMailBox->MailboxHdp.HddMask = PrintedPortNum;
        
        MemSet(OrgUHDPHashed, VALID_HASH_RESULT_LENGTH, 0);
        Status = gLemPasswordSmmRead->SmmReadHddPasswordByPrintPort(LEM_ATA_HARDDISK_PASSWORD, PrintedPortNum, USER_HDP, &PasswordSize, OrgUHDPHashed);
        if(!EFI_ERROR(Status)) HdpSetFlagTemp |= bit0;
                    
        MemSet(OrgMHDPHashed, VALID_HASH_RESULT_LENGTH, 0);
        Status = gLemPasswordSmmRead->SmmReadHddPasswordByPrintPort(LEM_ATA_HARDDISK_PASSWORD, PrintedPortNum, MASTER_HDP, &PasswordSize, OrgMHDPHashed);
        if(!EFI_ERROR(Status)) HdpSetFlagTemp |= bit1;
        
        Status = gLemPasswordSmmRead->SmmReadHddPasswordType(LEM_ATA_HARDDISK_PASSWORD, PrintedPortNum, &SystemHDDPWDType); //LEM_D20150625_IH_WMIHDPWType
    }else if((ACPIWMIO->WPTY >= UNVP0Type) && (ACPIWMIO->WPTY <= MNVP9Type)){
        PrintedPortNum = (ACPIWMIO->WPTY - UNVP0Type)/2;
        HddPasswordMailBox->MailboxHdp.HddMask = PrintedPortNum +
#if defined AssetIDChangeHdp && AssetIDChangeHdp == 1
            MAILBOX_HDDMASK_NVMEOFFSET
#else
            0x32
#endif
            ;
        
        MemSet(OrgUHDPHashed, VALID_HASH_RESULT_LENGTH, 0);
        Status = gLemPasswordSmmRead->SmmReadHddPasswordByPrintPort(LEM_NVME_HARDDISK_PASSWORD, PrintedPortNum, USER_NVME_HDP, &PasswordSize, OrgUHDPHashed);
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SmmReadHddPasswordByPrintPort1 status = %r \n" , Status));
        if(!EFI_ERROR(Status)) HdpSetFlagTemp |= bit0;
                    
        MemSet(OrgMHDPHashed, VALID_HASH_RESULT_LENGTH, 0);
        Status = gLemPasswordSmmRead->SmmReadHddPasswordByPrintPort(LEM_NVME_HARDDISK_PASSWORD, PrintedPortNum, ADMIN_NVME_HDP, &PasswordSize, OrgMHDPHashed);
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SmmReadHddPasswordByPrintPort2 status = %r \n" , Status));
        if(!EFI_ERROR(Status)) HdpSetFlagTemp |= bit1;
        
        Status = gLemPasswordSmmRead->SmmReadHddPasswordType(LEM_NVME_HARDDISK_PASSWORD, PrintedPortNum, &SystemHDDPWDType);
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SmmReadHddPasswordType status = %r \n" , Status));
    }
    // WMI << 
 
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SystemHDDPWDType = %x \n" ,SystemHDDPWDType));
//LEM_D20150625_IH_WMIHDPWType >>>    
   //if(HdpSetFlagTemp == 0) { //TYPE 1:no hdd passwrod exist
    if(SystemHDDPWDType == 0) { //TYPE 1:no hdd passwrod exist
//LEM_D20150625_IH_WMIHDPWType <<<	
        //no old Mhdp exist
        for(i=0;i<ASSETID_PW_LENGTH;i++) {
            if(HddPasswordMailBox->MailboxHdp.OldMhdp[i] != 0x00){
                LEM_DEBUG (( DEBUG_INFO, "[LEM] Free step1 \n" ));
                goto FreeHdpAlloPool;
             }       
        }
        //no old Uhdp exist
        for(i=0;i<ASSETID_PW_LENGTH;i++) {
            if(HddPasswordMailBox->MailboxHdp.OldUhdp[i] != 0x00){ 
                LEM_DEBUG (( DEBUG_INFO, "[LEM] Free step2 \n" ));
                    goto FreeHdpAlloPool;
            }        
        }
        
        //if chanage Mhdp,New MASTER HDP cann't be zero,else error.
        if(HddPasswordMailBox->MailboxHdp.ReqType & BIT00 ) {
            for(i=0;i<ASSETID_PW_LENGTH;i++) {
                if(HddPasswordMailBox->MailboxHdp.NewMhdp[i] != 0x00) {
                    break;
                }
            }
            if(i >= ASSETID_PW_LENGTH){
                LEM_DEBUG (( DEBUG_INFO, "[LEM] Free step3 \n" ));
                goto FreeHdpAlloPool;           
            }
        }
        
        //MUST SET USER HDP,else return error.
        if((HddPasswordMailBox->MailboxHdp.ReqType & BIT01) == 0){
            LEM_DEBUG (( DEBUG_INFO, "[LEM] Free step4 \n" ));
            goto FreeHdpAlloPool;
        }
        
        //New USER HDP cann't be zero,else error.
        for(i=0;i<ASSETID_PW_LENGTH;i++) {
            if(HddPasswordMailBox->MailboxHdp.NewUhdp[i] != 0x00) {
                LEM_DEBUG (( DEBUG_INFO, "[LEM] Free step5 \n" ));
                break;
            }
        }
        if(i >= ASSETID_PW_LENGTH){
            LEM_DEBUG (( DEBUG_INFO, "[LEM] Free step6 \n" ));
            goto FreeHdpAlloPool;           
        }
//LEM_D20151110_CZ_WMICreatMasterHDP Start
        // WMI >>
        if((ACPIWMIO->WPTY >= UHDP0Type) && (ACPIWMIO->WPTY <= MHDP10Type))
		{
            Status = GetHDPStatus();
            if(EFI_ERROR(Status)) {
                LEM_DEBUG (( DEBUG_INFO, "[LEM] Free step7 \n" ));
                goto FreeHdpAlloPool;
            }
            if(CheckMfgDone()||(LemHddSecurityConfig.Enabled[PrintedPortNum]))  
            {
                LEM_DEBUG (( DEBUG_INFO, "[LEM] Free step8 \n" ));
                goto FreeHdpAlloPool;
            }
        }
        // WMI <<
//LEM_D20151110_CZ_WMICreatMasterHDP End 
//LEM_D20150625_IH_WMIHDPWType >>>		
    //}else if(HdpSetFlagTemp == bit0) { //TYPE 2:only user password setted
    }else if(SystemHDDPWDType == 1) { //TYPE 2:only user password setted
//LEM_D20150625_IH_WMIHDPWType <<<    	
        //Check master password input
        for(i = 0; i < ASSETID_PW_LENGTH; i++)
		{
            if(HddPasswordMailBox->MailboxHdp.OldMhdp[i] != 0x00)
			{
                LEM_DEBUG (( DEBUG_INFO, "[LEM] Free step9 \n" ));
                goto FreeHdpAlloPool;
            }    
        }
        
        //Check user password entry
        if(MemCmp(HddPasswordMailBox->MailboxHdp.OldUhdp, OrgUHDPHashed, ASSETID_PW_LENGTH)){
            LEM_DEBUG (( DEBUG_INFO, "[LEM] Free step10 \n" ));
            goto FreeHdpAlloPool;
        }
//LEM_D20150625_IH_WMIHDPWType >>>  
/*      
        //if chanage Mhdp,New MASTER HDP cann't be zero,else error.
        if(HddPasswordMailBox->SwsmiPackage->ReqType & BIT00 ) { //MHDP
            for(i=0;i<ASSETID_PW_LENGTH;i++) {
                if(HddPasswordMailBox->SwsmiPackage->NewMhdp[i] != 0x00) {
                    break;
                }
            } 
            if(i >= ASSETID_PW_LENGTH){
                goto FreeHdpAlloPool;        
            }
        }else if(HddPasswordMailBox->SwsmiPackage->ReqType & BIT1){ //UHDP
            //New UHDP should not be zero
            for(i=0;i<ASSETID_PW_LENGTH;i++) {
                if(HddPasswordMailBox->SwsmiPackage->NewUhdp[i] != 0x00) {
                    break;
                }
            }
            if(i >= ASSETID_PW_LENGTH){
                goto FreeHdpAlloPool;
            }
        }
*/
//LEM_D20150625_IH_WMIHDPWType <<<
//LEM_D20150625_IH_WMIHDPWType >>>		
    //}else if((HdpSetFlagTemp & bit1) == bit1){ //TYPE 3:user and master password  setted
	}else if(SystemHDDPWDType == 2){ //TYPE 3:user and master password  setted
//LEM_D20150625_IH_WMIHDPWType <<<
        //check master password input           
/*        if(MemCmp(HddPasswordMailBox->SwsmiPackage->OldMhdp, OrgMHDPHashed, ASSETID_PW_LENGTH)){
            goto FreeHdpAlloPool;
        }*/
            
        //Check user password entry
        /*if(MemCmp(HddPasswordMailBox->SwsmiPackage->OldUhdp, OrgUHDPHashed, ASSETID_PW_LENGTH)){
            goto FreeHdpAlloPool;
        }else{
            if(HddPasswordMailBox->SwsmiPackage->ReqType & BIT0){ //MHDP
                goto FreeHdpAlloPool;
            }
            if(HddPasswordMailBox->SwsmiPackage->ReqType & BIT1){ //UHDP
                for(i=0;i<ASSETID_PW_LENGTH;i++) {
                    if(HddPasswordMailBox->SwsmiPackage->NewUhdp[i] != 0x00) {
                        break;
                    }
                }
                if(i >= ASSETID_PW_LENGTH){
                    goto FreeHdpAlloPool;
                }
            }
        }*/
        
        //try to modify MHDP
        if(HddPasswordMailBox->MailboxHdp.ReqType & BIT0)
		{ //MHDP
            //New MHDP can be zero, to clear HDP
/*
            for(i=0;i<ASSETID_PW_LENGTH;i++) {
                if(HddPasswordMailBox->SwsmiPackage->NewMhdp[i] != 0x00) {
                    break;
                }
            }
            if(i >= ASSETID_PW_LENGTH){
                goto FreeHdpAlloPool;
            }
*/
            //Old Mhdp should same as Disk
            if(MemCmp(HddPasswordMailBox->MailboxHdp.OldMhdp, OrgMHDPHashed, ASSETID_PW_LENGTH))
                goto FreeHdpAlloPool;
        }
		else if(HddPasswordMailBox->MailboxHdp.ReqType & BIT1) //UHDP
		{ 
            //try to modify uhdp
            for(i=0;i<ASSETID_PW_LENGTH;i++) {
                if(HddPasswordMailBox->MailboxHdp.NewUhdp[i] != 0x00) 
				{
                    break;
                }
            }
            if(i >= ASSETID_PW_LENGTH)
			{
                goto FreeHdpAlloPool;
            }
            
            //old uhdp should same as Disk
            if(MemCmp(HddPasswordMailBox->MailboxHdp.OldUhdp, OrgUHDPHashed, ASSETID_PW_LENGTH))
                goto FreeHdpAlloPool;
        }
    }
	else if(SystemHDDPWDType == 3) 
	{
        if(HddPasswordMailBox->MailboxHdp.ReqType & BIT0)
        { //MHDP
            //New MHDP can be zero, to clear HDP
/*
            for(i=0;i<ASSETID_PW_LENGTH;i++) {
                if(HddPasswordMailBox->SwsmiPackage->NewMhdp[i] != 0x00) {
                    break;
                }
            }
            if(i >= ASSETID_PW_LENGTH){
                goto FreeHdpAlloPool;
            }
*/
            //Old Mhdp should same as Disk
            if(MemCmp(HddPasswordMailBox->MailboxHdp.OldMhdp, OrgMHDPHashed, ASSETID_PW_LENGTH))
            {
                LEM_DEBUG (( DEBUG_INFO, "[LEM] Free step11 \n" ));
                goto FreeHdpAlloPool;
            }
                
        }
        else if(HddPasswordMailBox->MailboxHdp.ReqType & BIT1) //UHDP
        { 
            //try to modify uhdp
            for(i=0;i<ASSETID_PW_LENGTH;i++) {
                if(HddPasswordMailBox->MailboxHdp.NewUhdp[i] != 0x00) 
                {
                    break;
                }
            }
            if(i >= ASSETID_PW_LENGTH)
            {
                LEM_DEBUG (( DEBUG_INFO, "[LEM] Free step12 \n" ));
                goto FreeHdpAlloPool;
            }
            
            //old uhdp should same as Disk
            if(MemCmp(HddPasswordMailBox->MailboxHdp.OldUhdp, OrgMHDPHashed, ASSETID_PW_LENGTH))
            {
                LEM_DEBUG (( DEBUG_INFO, "[LEM] Free step13 \n" ));
                goto FreeHdpAlloPool;
            }
                
        }
	}
	else if(SystemHDDPWDType == 4) { //TYPE 2:only ADMIN NVME password setted
	//LEM_D20150625_IH_WMIHDPWType <<<      
	        //Check master password input
	        for(i = 0; i < ASSETID_PW_LENGTH; i++)
	        {
	            if(HddPasswordMailBox->MailboxHdp.OldUhdp[i] != 0x00)
	            {
	                LEM_DEBUG (( DEBUG_INFO, "[LEM] Free step9 \n" ));
	                goto FreeHdpAlloPool;
	            }    
	        }
	        
	        //Check user password entry
	        if(MemCmp(HddPasswordMailBox->MailboxHdp.OldMhdp, OrgMHDPHashed, ASSETID_PW_LENGTH)){
	            LEM_DEBUG (( DEBUG_INFO, "[LEM] Free step10 \n" ));
	            goto FreeHdpAlloPool;
	        }
	    }
	else 
	{
	    LEM_DEBUG (( DEBUG_INFO, "[LEM] else type \n" ));
        goto FreeHdpAlloPool;
    }

    if(OrgUHDPHashed) pSmst->SmmFreePool(OrgUHDPHashed);    
    if(OrgMHDPHashed) pSmst->SmmFreePool(OrgMHDPHashed);
    return EFI_SUCCESS;

FreeHdpAlloPool:        
    if(OrgUHDPHashed) pSmst->SmmFreePool(OrgUHDPHashed);    
    if(OrgMHDPHashed) pSmst->SmmFreePool(OrgMHDPHashed);

    return EFI_ABORTED;;
}
 
/**
    Procedure:   ChangeHardDiskPasswordByMailbox
    Description: change hdd password by mailbox
    
    @param   
    
    @retval EFI_STATUS 
            
**/
EFI_STATUS  
ChangeHardDiskPasswordByMailbox()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8   BlockStatus, CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH]; 
    //UINT8*  pBuffer;
    ASSETID_MAILBOX_BLOCK_STRUC   HddPasswordMailBox; 
    UINTN   VariableSize = sizeof(AMITSESETUP);
    UINT8   HashResult[VALID_HASH_RESULT_LENGTH+1];
    UINT16  CrcValue = 0;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] ChangeHardDiskPasswordByMailbox entry \n"));
    MemSet(&HddPasswordMailBox,sizeof(ASSETID_MAILBOX_BLOCK_STRUC),0);    
    MemSet(HashResult,(VALID_HASH_RESULT_LENGTH+1),0);
    //Hash input old hard disk password
    Status = WMIPasswordEncode(ACPIWMIO->WPAS, HashResult, TRUE);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] WMIPasswordEncode Status = %r \n" , Status));
    if(Status!=EFI_SUCCESS) return Status;     //Q20100816_ZDF start
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] ACPIWMIO->WPTY = %x \n" , ACPIWMIO->WPTY));
    if(ACPIWMIO->WPTY%2)
	{
        MemCpy(HddPasswordMailBox.MailboxHdp.OldMhdp, HashResult, ASSETID_PW_LENGTH);        
    }
	else
	{
        MemCpy(HddPasswordMailBox.MailboxHdp.OldUhdp, HashResult, ASSETID_PW_LENGTH);        
    }
    if((ACPIWMIO->WPTY >= UHDP0Type) && (ACPIWMIO->WPTY <= MNVP9Type))
	{
        HddPasswordMailBox.MailboxHdp.MessageId = 
#if defined AssetIDChangeHdp && AssetIDChangeHdp == 1
                CHANGE_HDP_MESSAGEID
#else
                0xff
#endif
                ;
    }
    // Perform strong password check for new HDD user/master password.
    Status=WMIStrongPasswordCheck(ACPIWMIO->WPNW,AsciiStrLen(ACPIWMIO->WPNW));
    if(EFI_ERROR(Status)) return Status;
    Status=WMIPasswordEncode(ACPIWMIO->WPNW,HashResult,TRUE);

    if(Status!=EFI_SUCCESS) return Status;     //Q20100816_ZDF start
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] WMIPasswordEncode second Status = %r \n" , Status));
    if(ACPIWMIO->WPTY%2)
    {
        MemCpy(HddPasswordMailBox.MailboxHdp.NewMhdp, HashResult, ASSETID_PW_LENGTH);        
        HddPasswordMailBox.MailboxHdp.ReqType |= bit0;// Bit 0 = 1 MHDP
    }
    else
    {
        MemCpy(HddPasswordMailBox.MailboxHdp.NewUhdp, HashResult, ASSETID_PW_LENGTH);        
        HddPasswordMailBox.MailboxHdp.ReqType |= bit1;// Bit 1 = 1 UHDP
    }

    Status = CheckHdpSystemSettingWithMailBox(&HddPasswordMailBox);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] CheckHdpSystemSettingWithMailBox Status = %r \n" , Status));
    if(EFI_ERROR(Status)){
        return Status;
    }
    MemSet(CRCBuffer,ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH,0x00);
    MemCpy(CRCBuffer,&HddPasswordMailBox,ASSETID_MAILBOX_BLOCK_SIZE - 2);        

    if(PapInSystem) {
        MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], AMITSESetupVar.AdminPassword,ASSETID_PW_LENGTH);
    } else if (PopInSystem) {
        MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], AMITSESetupVar.UserPassword,ASSETID_PW_LENGTH);
    } else {
        MemSet(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], ASSETID_PW_LENGTH,0x00);
    }
    
    gEfiLenovoPasswordEncodeSmmProtocol->ComputeBufferCRC(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH, &CrcValue); 
    
    //ComputeBufferCRC(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH, &HddPasswordMailBox.MailboxHdp.ValidationCRC); 
    //Get block protection status.
    Status = gAssetIdSmmProtocol->GetAssetIDAttribute(MailBoxBlockNum, &BlockStatus);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] gAssetIdSmmProtocol->GetAssetIDAttribute Status = %r \n" , Status));
    if(EFI_ERROR(Status))
    {
        return Status;
    }
    else if(BlockStatus == ASSETID_ATTRIBUTE_LOCK)
    {
        return EFI_UNSUPPORTED; //block locked
    }
    HddPasswordMailBox.MailboxHdp.ValidationCRC = CrcValue;
    //pBuffer = (UINT8 *)&HddPasswordMailBox.MailboxHdp.MessageId;
    if(BlockStatus == ASSETID_ATTRIBUTE_RW) 
    {
        Status = gAssetIdSmmProtocol->WriteAssetIDData(MailBoxBlockNum, 0, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), (UINT8 *)&HddPasswordMailBox);      
    }
    
    BlockStatus = ASSETID_ATTRIBUTE_LOCK;
    Status = gAssetIdSmmProtocol->SetAssetIDAttribute(MailBoxBlockNum, &BlockStatus);

    return EFI_SUCCESS;
}
 
/**
    Procedure:   CheckUserAndMasterHdpWithMailBox
    Description: Check Hdd password status
    
    @param   ASSETID_MAILBOX_BLOCK_STRUC *HddPasswordMailBox
    
    @retval EFI_STATUS 
            
**/
EFI_STATUS 
CheckUserAndMasterHdpWithMailBox(ASSETID_MAILBOX_BLOCK_STRUC *HddPasswordMailBox)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT8                   HdpSetFlagTemp = 0;
    UINT8                   HddPasswordType = 0;
    UINT8                   PrintedPortNum = 0;
    UINT8                   i = 0;
    UINT8                   *OrgUHDPHashed = NULL;
    UINT8                   *OrgMHDPHashed = NULL;
    UINT32                  PasswordSize = VALID_HASH_RESULT_LENGTH;
    UINT8                   SystemHDDPWDType = 0; 
    BOOLEAN                 MFGModeCreatHDPFlag = FALSE;

    if(!gLemPasswordSmmRead) return EFI_ABORTED;
    
    if((ACPIWMIO->UMTY >= muhdp0) && (ACPIWMIO->UMTY <= muhdp19))
    {
        PrintedPortNum = ACPIWMIO->UMTY ;
        HddPasswordMailBox->MailboxHdp.HddMask = PrintedPortNum;
    }
    else if((ACPIWMIO->UMTY >= munvp0) && (ACPIWMIO->UMTY <= munvp9))
    {
        PrintedPortNum = ACPIWMIO->UMTY - munvp0 ;
        HddPasswordMailBox->MailboxHdp.HddMask = PrintedPortNum +
#if defined AssetIDChangeHdp && AssetIDChangeHdp == 1
            MAILBOX_HDDMASK_NVMEOFFSET
#else
            0x32
#endif
            ;
    }
    
    //PrintedPortNum = ACPIWMIO->UMTY ;
    //HddPasswordMailBox->SwsmiPackage->HddMask = PrintedPortNum;
    
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, VALID_HASH_RESULT_LENGTH, &OrgUHDPHashed);
    if(EFI_ERROR(Status)) goto FreeHdpAlloPool;
    
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, VALID_HASH_RESULT_LENGTH, &OrgMHDPHashed);
    if(EFI_ERROR(Status)) goto FreeHdpAlloPool;
                
    MemSet(OrgUHDPHashed, VALID_HASH_RESULT_LENGTH, 0);
    Status = gLemPasswordSmmRead->SmmReadHddPasswordByPrintPort(LEM_ATA_HARDDISK_PASSWORD, PrintedPortNum, USER_HDP, &PasswordSize, OrgUHDPHashed);
    if(!EFI_ERROR(Status)) HdpSetFlagTemp |= bit0;
                
    MemSet(OrgMHDPHashed, VALID_HASH_RESULT_LENGTH, 0);
    Status = gLemPasswordSmmRead->SmmReadHddPasswordByPrintPort(LEM_ATA_HARDDISK_PASSWORD, PrintedPortNum, MASTER_HDP, &PasswordSize, OrgMHDPHashed);
    if(!EFI_ERROR(Status)) HdpSetFlagTemp |= bit1;
    
    Status = gLemPasswordSmmRead->SmmReadHddPasswordType(LEM_ATA_HARDDISK_PASSWORD, PrintedPortNum, &SystemHDDPWDType); //LEM_D20150625_IH_WMIHDPWType

    if(SystemHDDPWDType == 0) 
    {
        
        for(i = 0; i < ASSETID_PW_LENGTH; i++) 
        {
            if(HddPasswordMailBox->MailboxHdp.OldMhdp[i] != 0x00)
            {
                goto FreeHdpAlloPool;
            }       
        }
        for(i = 0; i < ASSETID_PW_LENGTH; i++) 
        {
            if(HddPasswordMailBox->MailboxHdp.OldUhdp[i] != 0x00)
            { 
                goto FreeHdpAlloPool;
            }        
        }        
        //if chanage Mhdp,New MASTER HDP cann't be zero,else error.
        for(i = 0; i < ASSETID_PW_LENGTH; i++) 
        {
            if(HddPasswordMailBox->MailboxHdp.NewMhdp[i] != 0x00) 
            {
                break;
            }
        }
        if(i >= ASSETID_PW_LENGTH)
        {
            goto FreeHdpAlloPool;           
        }
        
        //MUST SET USER HDP,else return error.
        for(i=0;i<ASSETID_PW_LENGTH;i++) {
           if(HddPasswordMailBox->MailboxHdp.NewUhdp[i] != 0x00) {
               break;
           }
        }
       if(i >= ASSETID_PW_LENGTH){
               goto FreeHdpAlloPool;           
       }
        Status = GetHDPStatus();
        if(EFI_ERROR(Status)) goto FreeHdpAlloPool;
        if(CheckMfgDone()||(LemHddSecurityConfig.Enabled[PrintedPortNum]))  goto FreeHdpAlloPool;	
    }
    else if(SystemHDDPWDType == 2){
	Status = GetHDPStatus(); 
	if(EFI_ERROR(Status)) goto FreeHdpAlloPool;
        if(!LemHddSecurityConfig.MasterPasswordStatus[PrintedPortNum])  goto FreeHdpAlloPool;	
        if(MemCmp(HddPasswordMailBox->MailboxHdp.OldMhdp, OrgMHDPHashed, ASSETID_PW_LENGTH)){
        	goto FreeHdpAlloPool;
        }

    }else {
        goto FreeHdpAlloPool;
    }

    if(OrgUHDPHashed) pSmst->SmmFreePool(OrgUHDPHashed);    
    if(OrgMHDPHashed) pSmst->SmmFreePool(OrgMHDPHashed);
    return EFI_SUCCESS;

FreeHdpAlloPool:        
    if(OrgUHDPHashed) pSmst->SmmFreePool(OrgUHDPHashed);    
    if(OrgMHDPHashed) pSmst->SmmFreePool(OrgMHDPHashed);

    return EFI_ABORTED;;
}
 
/**
    Procedure:   ChangeUserAndMasterPasswordByMailbox
    Description: change hdd password by mailbox
    
    @param  
    
    @retval EFI_STATUS 
            
**/
EFI_STATUS 
ChangeUserAndMasterPasswordByMailbox()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8   BlockStatus,CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH]; 
    ASSETID_MAILBOX_BLOCK_STRUC   HddPasswordMailBox; 
    UINTN   VariableSize = sizeof(AMITSESETUP);
    UINT8   HashResult1[VALID_HASH_RESULT_LENGTH+1];
    UINT8   HashResult2[VALID_HASH_RESULT_LENGTH+1];
    UINT16  CrcValue = 0;
    
    MemSet(&HddPasswordMailBox,sizeof(ASSETID_MAILBOX_BLOCK_STRUC),0);    
    
    //hash input old user&Master hard disk password
    Status = WMIPasswordEncode(ACPIWMIO->WPAS, HashResult1, TRUE);
    if(Status == EFI_SUCCESS)
        Status=WMIPasswordEncode(ACPIWMIO->UMOP, HashResult2, TRUE);
    if(Status!=EFI_SUCCESS) return Status;
      
    MemCpy(HddPasswordMailBox.MailboxHdp.OldUhdp, HashResult1, ASSETID_PW_LENGTH);   
    MemCpy(HddPasswordMailBox.MailboxHdp.OldMhdp, HashResult2, ASSETID_PW_LENGTH);        
// WMI >>
    if((ACPIWMIO->WPTY >= UHDP0Type) && (ACPIWMIO->WPTY <= MNVP9Type))
    {
        HddPasswordMailBox.MailboxHdp.MessageId =
#if defined AssetIDChangeHdp && AssetIDChangeHdp == 1
                CHANGE_HDP_MESSAGEID
#else
                0xff
#endif
                ;
    }
// WMI <<
    // Perform Strong password check for new HDD user password.
    Status = WMIStrongPasswordCheck(ACPIWMIO->WPNW,AsciiStrLen(ACPIWMIO->WPNW));
    if(EFI_ERROR(Status)) return  Status;
    // Perform Strong password check for new HDD master password.
    Status = WMIStrongPasswordCheck(ACPIWMIO->UMNP,AsciiStrLen(ACPIWMIO->UMNP));
    if(EFI_ERROR(Status)) return  Status;
    Status = WMIPasswordEncode(ACPIWMIO->WPNW, HashResult1, TRUE);
    if(EFI_ERROR(Status)) return  Status;
    Status = WMIPasswordEncode(ACPIWMIO->UMNP, HashResult2, TRUE);    
    if(Status!=EFI_SUCCESS) return Status;     //Q20100816_ZDF start
    
    MemCpy(HddPasswordMailBox.MailboxHdp.NewUhdp, HashResult1, ASSETID_PW_LENGTH);        
    HddPasswordMailBox.MailboxHdp.ReqType |= bit1;// Bit 1 = 1 UHDP
    MemCpy(HddPasswordMailBox.MailboxHdp.NewMhdp, HashResult2, ASSETID_PW_LENGTH);        
    HddPasswordMailBox.MailboxHdp.ReqType |= bit0;// Bit 0 = 1 MHDP
    
    Status = CheckUserAndMasterHdpWithMailBox(&HddPasswordMailBox);
    if(EFI_ERROR(Status)){
        return Status;
    }
    MemSet(CRCBuffer,ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH,0x00);
    MemCpy(CRCBuffer,&HddPasswordMailBox,ASSETID_MAILBOX_BLOCK_SIZE - 2);        

    if(PapInSystem) {
        MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], AMITSESetupVar.AdminPassword,ASSETID_PW_LENGTH);
    } else if (PopInSystem) {
        MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], AMITSESetupVar.UserPassword,ASSETID_PW_LENGTH);
    } else {
        MemSet(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], ASSETID_PW_LENGTH,0x00);
    }
    
    //ComputeBufferCRC(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH, &HddPasswordMailBox.SwsmiPackage.ValidationCRC); 
    
    gEfiLenovoPasswordEncodeSmmProtocol->ComputeBufferCRC(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH, &CrcValue); 

    HddPasswordMailBox.MailboxHdp.ValidationCRC = CrcValue;
         
    //Get block protection status.
    Status = gAssetIdSmmProtocol->GetAssetIDAttribute(ASSETID_MAILBOX_BLOCK, &BlockStatus);
    if(EFI_ERROR(Status)){
        return Status;
    }
    else if(BlockStatus == ASSETID_ATTRIBUTE_LOCK){
        return EFI_UNSUPPORTED; //block locked
    }

    //pBuffer=(UINT8*)&HddPasswordMailBox.MailboxHdp.MessageId;
    
    if(BlockStatus == ASSETID_ATTRIBUTE_RW) 
    {
        Status = gAssetIdSmmProtocol->WriteAssetIDData(ASSETID_MAILBOX_BLOCK, 0, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), (UINT8 *)&HddPasswordMailBox);      
    }
  
    BlockStatus = ASSETID_ATTRIBUTE_LOCK;
    Status = gAssetIdSmmProtocol->GetAssetIDAttribute(ASSETID_MAILBOX_BLOCK, &BlockStatus);

    return EFI_SUCCESS;
}
#endif  //  RBM_SUPPORT_HDP

//LEM_D201800516_CZ_CusPSWMode Start
EFI_STATUS
CheckPSWCustomerMode(IN OUT UINT8   *Count,IN OUT BOOLEAN  *CustomPSWdMode)
{
    SETUP_DATA              TempSetupData;
    EFI_STATUS              Status = EFI_SUCCESS; 
    UINTN                   VariableSize = 0;
    UINT32                  SetupAttr = 0;
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup",
                               &gSetupGuid,
                               &SetupAttr,
                               &VariableSize,
                               &TempSetupData
                              );
    
    if(EFI_ERROR(Status))    return    Status;
    
    if(TempSetupData.CustomPasswordMode){
        *Count =TempSetupData.MaxPasswordRetry ;
        *CustomPSWdMode = TRUE;
        return EFI_SUCCESS;
    }else{
        return EFI_UNSUPPORTED; 
    }
}
//LEM_D201800516_CZ_CusPSWMode End

/**
    Procedure:   CheckPAP
    Description: check pap
    
    @param  
    
    @retval EFI_STATUS 
            
**/
EFI_STATUS  CheckPAP()
{
    EFI_STATUS  Status = EFI_ABORTED;
    UINT8   *pValue;
    UINTN   i;
    UINT8   HashResult[ASSETID_PW_LENGTH+1];
//LEM_D201800516_CZ_CusPSWMode Start	
//    UINT8       RetryCount = 0;
//    BOOLEAN     CustomerMode = FALSE;
//    UINT64      MaxRetryCount = WMI_MAX_PAPPOP_RETRY_COUNT;
//LEM_D201800516_CZ_CusPSWMode End
    
    if (!PapInSystem) return EFI_SUCCESS;
//LEM_D201800516_CZ_CusPSWMode Start    
//    Status = CheckPSWCustomerMode(&RetryCount,&CustomerMode);    
//    if(CustomerMode){
//        if(RetryCount == 2){
//            MaxRetryCount = ~1;    
//        }else if(RetryCount == 0){
//            MaxRetryCount = 100;
//        }else{
//            MaxRetryCount = RetryCount;  
//        }        
//    }else{
//            MaxRetryCount = WMI_MAX_PAPPOP_RETRY_COUNT;
//    }
            
//    if (PapRetryTimes>=6)
//    if (PapRetryTimes>=MaxRetryCount)
    if (gLemPasswordSmmRead->PAPRetryCount >= gLemPasswordSmmRead->PAPMaximumRetryCount)
//LEM_D201800516_CZ_CusPSWMode End	
    {
        ACPIWMIO->PAR0=WmiPasswordRetryCountExceeded;
        return EFI_ABORTED;
    }
    
    pValue=(UINT8*)AMITSESetupVar.AdminPassword;
    
    //if no WPAS present
    for(i=0;i<sizeof(ACPIWMIO->WPAS);i++){
        if(ACPIWMIO->WPAS[i]) break;
    }
    if(i == sizeof(ACPIWMIO->WPAS)) return EFI_ABORTED;
    
    Status=WMIPasswordEncode(ACPIWMIO->WPAS,HashResult,FALSE);
    if(Status!=EFI_SUCCESS) return  Status;     //Q20100816_ZDF start
    
    for(i=0;i<ASSETID_PW_LENGTH;i++){
        if(pValue[i]!=HashResult[i]){
            PapRetryTimes++;
            gLemPasswordSmmRead->PAPRetryCount += 1;
//            if(PapRetryTimes >= MaxRetryCount){
            if (gLemPasswordSmmRead->PAPRetryCount >= gLemPasswordSmmRead->PAPMaximumRetryCount){
                ACPIWMIO->PAR0 = WmiPasswordRetryCountExceeded;
            }
            return EFI_ABORTED;     
        }       
    }
    PapRetryTimes=0;
    gLemPasswordSmmRead->PAPRetryCount = 0;
    //clear password buffer
    //MemSet( ACPIWMIO->WPAS, 129, 0 );
    
    return EFI_SUCCESS;
}
 
/**
    Procedure:   CheckPAP_
    Description: Check /admin password , now this function is only 
                 invoked by WmiCheckPassword fuction .
    
    @param  
    
    @retval EFI_ABORTED 
            EFI_SUCCESS
            
**/
EFI_STATUS  CheckPAP_()
{
    EFI_STATUS  Status = EFI_ABORTED;
    UINT8   *pValue;
    UINTN   i;
    UINT8   HashResult[ASSETID_PW_LENGTH+1];
//LEM_D201800516_CZ_CusPSWMode Start	
//    UINT8       RetryCount = 0;
//    BOOLEAN     CustomerMode = FALSE;
//    UINT64      MaxRetryCount = WMI_MAX_PAPPOP_RETRY_COUNT;
//LEM_D201800516_CZ_CusPSWMode End     
    BOOLEAN     RetryCountExceed = FALSE;
     
    if (!PapInSystem /*&& !PopInSystem*/) return EFI_SUCCESS;
//LEM_D201800516_CZ_CusPSWMode Start    
//    Status = CheckPSWCustomerMode(&RetryCount,&CustomerMode); 
//    if(CustomerMode){
//        if(RetryCount == 2){
//            MaxRetryCount = ~1;    
//        }else if(RetryCount == 0){
//            MaxRetryCount = 100;
//        }else{
//            MaxRetryCount = RetryCount;  
//        }        
//    }else{
//            MaxRetryCount = WMI_MAX_PAPPOP_RETRY_COUNT;
//    }
//  if(!CheckMfgDone()) return EFI_SUCCESS; //Without Mfgdone, WMI ignore PAP check even enter wrong PAP
    
    if(PapInSystem){
        if (gLemPasswordSmmRead->PAPRetryCount >= gLemPasswordSmmRead->PAPMaximumRetryCount) RetryCountExceed = TRUE;
    }
    //WMI do not support POP
    /*else if(PopInSystem){
        if (gLemPasswordSmmRead->POPRetryCount >= gLemPasswordSmmRead->POPMaximumRetryCount) RetryCountExceed = TRUE;
    }*/
    //WMI do not support POP
    
//    if (PapRetryTimes>=6)
//    if (PapRetryTimes>=MaxRetryCount)
    if (RetryCountExceed)
//LEM_D201800516_CZ_CusPSWMode End	
    {
        ACPIWMIO->PAR0=WmiPasswordRetryCountExceeded;
        return EFI_ABORTED;
    }
    
    if(PapInSystem)
        pValue=(UINT8*)AMITSESetupVar.AdminPassword;
    //WMI do not support POP
    /*else if(PopInSystem)
        pValue=(UINT8*)AMITSESetupVar.UserPassword;
    */
    //WMI do not support POP
    
    //if no WPAP present
    for(i=0;i<sizeof(ACPIWMIO->WPAP);i++){
        if(ACPIWMIO->WPAP[i]) break;
    }
    if(i == sizeof(ACPIWMIO->WPAP)) return EFI_ABORTED;
    
    Status=WMIPasswordEncode(ACPIWMIO->WPAP,HashResult,FALSE);
    if(Status!=EFI_SUCCESS) return  Status;     //Q20100816_ZDF start
    
    for(i=0;i<ASSETID_PW_LENGTH;i++){
        if(pValue[i]!=HashResult[i]){
            PapRetryTimes++;
            
            if(PapInSystem){
                gLemPasswordSmmRead->PAPRetryCount += 1;
                
                if (gLemPasswordSmmRead->PAPRetryCount >= gLemPasswordSmmRead->PAPMaximumRetryCount){
                    RetryCountExceed = TRUE;
                }
            }
            //WMI do not support POP
            /*else if(PopInSystem){
                gLemPasswordSmmRead->POPRetryCount += 1;
                
                if (gLemPasswordSmmRead->POPRetryCount >= gLemPasswordSmmRead->POPMaximumRetryCount){
                    RetryCountExceed = TRUE;
                }
            }
            */
            //WMI do not support POP
//            if(PapRetryTimes >= MaxRetryCount){
            if(RetryCountExceed){
                ACPIWMIO->PAR0 = WmiPasswordRetryCountExceeded;
            }
            return EFI_ABORTED;     
        }       
    }
    
    PapRetryTimes=0;
    if(PapInSystem){
        gLemPasswordSmmRead->PAPRetryCount = 0;
    }
    //WMI do not support POP
    /*else if(PopInSystem){
        gLemPasswordSmmRead->POPRetryCount = 0;
    }*/
    
    //clear password buffer
    //MemSet( ACPIWMIO->WPAP, 129, 0 );
    //WMI do not support POP
    return EFI_SUCCESS;
}

/**
    Procedure:   CheckPOP
    Description: check POP
    
    @param  
    
    @retval EFI_STATUS 
            
**/
EFI_STATUS  CheckPOP()
{
    EFI_STATUS  Status = EFI_ABORTED;
    UINT8   *pValue;
    UINTN   i;
    UINT8   HashResult[ASSETID_PW_LENGTH+1];
//LEM_D201800516_CZ_CusPSWMode Start   
//    UINT8       RetryCount = 0;
//    BOOLEAN     CustomerMode = FALSE;
//    UINT64      MaxRetryCount = WMI_MAX_PAPPOP_RETRY_COUNT;
//LEM_D201800516_CZ_CusPSWMode End

    if (!PopInSystem) return EFI_SUCCESS;
    
//LEM_D201800516_CZ_CusPSWMode Start
    //if POP set only(without set an PAP), the privilege of POP is equal to PAP
//    if(!PapInSystem){
//        Status = CheckPSWCustomerMode(&RetryCount,&CustomerMode); 
//        if(CustomerMode){
//            if(RetryCount == 2){
//                MaxRetryCount = ~1;    
//            }else if(RetryCount == 0){
//                MaxRetryCount = 100;
//            }else{
//                MaxRetryCount = RetryCount;  
//            }        
//        }else{
//                MaxRetryCount = WMI_MAX_PAPPOP_RETRY_COUNT;
//        }
//        PopRetryTimes = PapRetryTimes;//sync retry count
//    }
//LEM_D201800516_CZ_CusPSWMode End
    
//    if (PopRetryTimes>=MaxRetryCount) {
    if (gLemPasswordSmmRead->POPRetryCount >= gLemPasswordSmmRead->POPMaximumRetryCount) {
        ACPIWMIO->PAR0=WmiPasswordRetryCountExceeded;
        return EFI_ABORTED;
    }
    
    pValue=(UINT8*)AMITSESetupVar.UserPassword;
    
    //if no WPAS present
    for(i=0;i<sizeof(ACPIWMIO->WPAS);i++){
        if(ACPIWMIO->WPAS[i]) break;
    }
    if(i == sizeof(ACPIWMIO->WPAS)) return EFI_ABORTED;
    
    Status=WMIPasswordEncode(ACPIWMIO->WPAS,HashResult,FALSE);
    if(Status!=EFI_SUCCESS) return  Status;     //Q20100816_ZDF start
    
    for(i=0;i<ASSETID_PW_LENGTH;i++){
        if(pValue[i]!=HashResult[i]){
                PopRetryTimes++;
                gLemPasswordSmmRead->POPRetryCount += 1;
                
                //if POP set only(without set an PAP), the privilege of POP is equal to PAP,sync retry count
//                if(!PapInSystem) PapRetryTimes = PopRetryTimes;
//                if(PopRetryTimes >= MaxRetryCount){
                if (gLemPasswordSmmRead->POPRetryCount >= gLemPasswordSmmRead->POPMaximumRetryCount) {
                    ACPIWMIO->PAR0 = WmiPasswordRetryCountExceeded;
                }
                return EFI_ABORTED;     
        }       
    }
    PopRetryTimes=0;
    gLemPasswordSmmRead->POPRetryCount = 0;
//    if(!PapInSystem) PapRetryTimes = 0;
    
    //clear password buffer
    //MemSet( ACPIWMIO->WPAS, 129, 0 );
    return EFI_SUCCESS;
}
 
/**
    Procedure:   GetCheckSysPassword
    Description: check if PAP and POP is installed in the system
    
    @param  
    
    @retval EFI_STATUS 
            
**/
EFI_STATUS  GetCheckSysPassword()
{
    UINTN       VariableSize = sizeof(AMITSESETUP);
    CHAR16      TestPassword[SETUP_PASSWORD_LENGTH + 1],i=0;
    EFI_GUID    gAMITSESetupGuid = AMITSESETUP_GUID;
    EFI_STATUS  Status = EFI_ABORTED;
    
    
    Status = pRS->GetVariable(L"AMITSESetup",
        &gAMITSESetupGuid,
        &Attributes,
        &VariableSize,
        &AMITSESetupVar
    );
    if(EFI_ERROR(Status)) return Status;
    
    MemSet( TestPassword, sizeof(TestPassword), 0 );
    if (MemCmp( TestPassword, &AMITSESetupVar.UserPassword[0], SETUP_PASSWORD_LENGTH * sizeof(CHAR16) ) ){
        PopInSystem=TRUE;       // system has setted pop
    }else{
        PopInSystem=FALSE;      // system has not setted pop
    }   
    if (MemCmp( TestPassword, &AMITSESetupVar.AdminPassword[0], SETUP_PASSWORD_LENGTH * sizeof(CHAR16) ) ){
        PapInSystem=TRUE;       // system has setted pap
    }else{
        PapInSystem=FALSE;      // system has not setted pap
    }
//    MemSet(&ACPIWMIO->HDPS[0],sizeof(HDD_SEC_PASSWORD)/ASSETID_PW_LENGTH,0);    

#if RBM_SUPPORT_HDP
{
    UINT8                   MaxPrintedPortNumber = 0, HddPasswordType = 0;
    UINT8                   PrintedPortNum = 0;
    UINT32                  PasswordSize = VALID_HASH_RESULT_LENGTH;
    UINT8                   *HashedBuffer = NULL;
    
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, VALID_HASH_RESULT_LENGTH, &HashedBuffer);
    if(!EFI_ERROR(Status)){
        if(gLemPasswordSmmRead != NULL){
            //get MHDP UHDP by printed port
            for(PrintedPortNum = 0; PrintedPortNum <= ((MHDP19Type - MHDP0Type)/2); PrintedPortNum++){
                if(PrintedPortNum >= 32) break;
                
                MemSet(HashedBuffer, VALID_HASH_RESULT_LENGTH, 0);
                Status = gLemPasswordSmmRead->SmmReadHddPasswordByPrintPort(LEM_ATA_HARDDISK_PASSWORD, PrintedPortNum, USER_HDP, &PasswordSize, HashedBuffer);
                if(MemCmp(HashedBuffer, TestPassword, VALID_HASH_RESULT_LENGTH)){
                    HdpInSystem = TRUE;
                    ACPIWMIO->HDUP |= 1<<PrintedPortNum; //User password
                }
                
                MemSet(HashedBuffer, VALID_HASH_RESULT_LENGTH, 0);
                Status = gLemPasswordSmmRead->SmmReadHddPasswordByPrintPort(LEM_ATA_HARDDISK_PASSWORD, PrintedPortNum, MASTER_HDP, &PasswordSize, HashedBuffer);
                if(MemCmp(HashedBuffer, TestPassword, VALID_HASH_RESULT_LENGTH)){
                    HdpInSystem = TRUE;
                    ACPIWMIO->HDMP |= 1<<PrintedPortNum; //Master password
                }
            }
            //get NUPS NMPS by printed port
            for(PrintedPortNum = 0; PrintedPortNum <= ((MNVP16Type - MNVP0Type)/2); PrintedPortNum++){
                if(PrintedPortNum >= 32) break;
                
                MemSet(HashedBuffer, VALID_HASH_RESULT_LENGTH, 0);
                Status = gLemPasswordSmmRead->SmmReadHddPasswordByPrintPort(LEM_NVME_HARDDISK_PASSWORD, PrintedPortNum, USER_HDP, &PasswordSize, HashedBuffer);
                if(MemCmp(HashedBuffer, TestPassword, VALID_HASH_RESULT_LENGTH)){
                    HdpInSystem = TRUE;
                    ACPIWMIO->NUPS |= 1<<PrintedPortNum; //User password
                }
                
                MemSet(HashedBuffer, VALID_HASH_RESULT_LENGTH, 0);
                Status = gLemPasswordSmmRead->SmmReadHddPasswordByPrintPort(LEM_NVME_HARDDISK_PASSWORD, PrintedPortNum, MASTER_HDP, &PasswordSize, HashedBuffer);
                if(MemCmp(HashedBuffer, TestPassword, VALID_HASH_RESULT_LENGTH)){
                    HdpInSystem = TRUE;
                    ACPIWMIO->NMPS |= 1<<PrintedPortNum; //Master password
                }
            }
        }
    }
    
    //free pool
    if(HashedBuffer) pSmst->SmmFreePool(HashedBuffer);
}   
#endif  //  RBM_SUPPORT_HDP
    
    return EFI_SUCCESS;
}
 
/**
    Procedure:   FreeWmiPasswordPools
    Description: Free WMI Password Pools
    
    @param  
    
    @retval   
            
**/
void
FreeWmiPasswordPools()
{
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] FreeWmiPasswordPools entry \n"));
    
    
    
    ACPIWMIO->WENC = 0;
    ACPIWMIO->WKBD = 0;
    ACPIWMIO->WPTY = 0;
    ACPIWMIO->UMTY = 0;
    
    //clear password buffer
    MemSet( ACPIWMIO->WPAS, 129, 0 );
    MemSet( ACPIWMIO->WPNW, 129, 0 );
    MemSet( ACPIWMIO->UMOP, 129, 0 );
    MemSet( ACPIWMIO->UMNP, 129, 0 );
    
    MemSet( ACPIWMIO->WPAP, 129, 0 );
    
    return;
}
 
/**
    Procedure:   WmiSetBiosPassword
    Description: This function will set bios password.
    
    @param  
    
    @retval   EFI_STATUS
            
**/
EFI_STATUS  WmiSetBiosPassword()
{
    EFI_STATUS  Status = EFI_SUCCESS;  
    EFI_STATUS  Status2 = EFI_SUCCESS; 
    UINT8   BlockStatus,CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH]; //Q20090703_ZDF 
    UINTN   VariableSize = sizeof(AMITSESETUP);
    UINT8   HashResult[ASSETID_PW_LENGTH+1];
    ASSETID_MAILBOX_BLOCK_STRUC   PasswordMailBox;  
    UINT16  CrcValue = 0;
    static UINT32 WmiSetBiosPasswordPAR0 = WmiSuccess;
    EFI_GUID    gAMITSESetupGuid = AMITSESETUP_GUID;
    BOOLEAN     InDeploymentMode = FALSE;
    BOOLEAN     MailBoxUpdatePapPopOneCycle = FALSE;
    UINT8               *bTemp8 = NULL;
    UINT8               i = 0;
    
    
    ACPIWMIO->ERR = 0xff; 
    ACPIWMIO->PAR0 = WmiInvalidParameter;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] ACPIWMIO->WPTY = %x \n" , ACPIWMIO->WPTY));
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] WmiSetBiosPassword entry \n"));
    LEM_DEBUG (( DEBUG_VERBOSE , "[SMP]The Passwrod Type is %a \n" ,
            (ACPIWMIO->WPTY == SmpType)?"SMP":"not SMP" )) ;
    if(PasswordChangFlag && WMI_RECURSION_INVOKE) 
    {
        PasswordChangFlag = FALSE;
        if(EFI_ERROR(WmiSetBiosPasswordStatus)){
            ACPIWMIO->ERR = 0xff;
            ACPIWMIO->PAR0 = WmiSetBiosPasswordPAR0;
        }
        FreeWmiPasswordPools();
        return WmiSetBiosPasswordStatus;
    }
    PasswordChangFlag = TRUE;  
    
//Linux_WMI End
    if(GetCheckSysPassword() != EFI_SUCCESS) 
    {
        Status = EFI_ABORTED;
        goto Exit;//return EFI_ABORTED;
    }
    ACPIWMIO->WSPS = 0;
    
    if(PopInSystem) ACPIWMIO->WSPS |= bit0;
    if(PapInSystem) ACPIWMIO->WSPS |= bit1;   
    if(HdpInSystem) ACPIWMIO->WSPS |= bit2;
    if( SysMgmtPswPresent() ) ACPIWMIO->WSPS |= bit3;
    
    if(CheckDeploymentMode())  InDeploymentMode = TRUE;
    
    //check if going to change hard disk password
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    //if((ACPIWMIO->WPTY>=MMMM)&&(ACPIWMIO->WPTY<=NNNN))
    //OEM Should modify MMMM & NNNN according to SETUP_MAX_HDD_NUMBER
    //-----------------------------------------------------------------------------------------
    if((ACPIWMIO->WPTY >= UHDP0Type)&&(ACPIWMIO->WPTY <= MNVP9Type))
    {
#if RBM_SUPPORT_HDP
        Status = ChangeHardDiskPasswordByMailbox();
        goto Exit;
#else
        goto Exit;
#endif
    }
    
//LEM_D20151110_CZ_WMICreatMasterHDP Start			
    if(((ACPIWMIO->UMTY >= muhdp0) && (ACPIWMIO->UMTY <= munvp9)) && (ACPIWMIO->WPTY == 0xfe))
    {
#if RBM_SUPPORT_HDP
        Status = ChangeUserAndMasterPasswordByMailbox();
        goto Exit;
#else
        goto Exit;
#endif
    }
//LEM_D20151110_CZ_WMICreatMasterHDP End    
    
    //Get current MailBox
    Status = gAssetIdSmmProtocol->ReadAssetIDData(MailBoxBlockNum, 0, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), (UINT8 *)&PasswordMailBox);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] ReadAssetIDData Status = %r \n" , Status));
    //is CHANGE_PASSWORD_MESSAGEID
    if(!EFI_ERROR(Status))
    {
        if( (PasswordMailBox.SwsmiPackage.MessageID) ==
                
    #if defined AssetIDChangePassword_SUPPORT && AssetIDChangePassword_SUPPORT == 1
                CHANGE_PASSWORD_MESSAGEID
    #else
                0xff
    #endif
        )
        {
            MailBoxUpdatePapPopOneCycle = TRUE;
            
            BlockStatus = ASSETID_ATTRIBUTE_RW;
            Status = gAssetIdSmmProtocol->SetAssetIDAttribute(MailBoxBlockNum, &BlockStatus);
            LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] MailBoxUpdatePapPopOneCycle, Set AssetID MailBox attributes to RW %r \n" ,Status )) ;
        }
    }
    
    if(MailBoxUpdatePapPopOneCycle == FALSE)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , " init PasswordMailBox to all 0x00 \n" )) ;
        MemSet(&PasswordMailBox, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), 0);
    }
    
    //For WMI ISSUE : New type to check password 
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI]Password type when judge the condition = %x \n" , ACPIWMIO->WPTY )) ;
    if(ACPIWMIO->WPTY == PAPType)
    {
        if(!PapInSystem) {   //Check whether to set or change PAP 
            if(!InDeploymentMode)  //If not in Deployment mode ,PAP cannot be set .
            {
                Status = EFI_ABORTED;
                ACPIWMIO->PAR0 = WmiNotSupported;
                LEM_DEBUG (( DEBUG_VERBOSE , "[WMI]Can't set SVP without deployment mode \n" )) ;
                goto Exit;//return EFI_ABORTED;
            }
            else {
                LEM_DEBUG (( DEBUG_VERBOSE , "[WMI]Set SVP in deployment mode \n" )) ;
                //goto Exit;  //Do not check privilege when set PAP in deployment mode.
            }
                
        }
        //means System has SVP ,check the privilege for change SVP
        else {
            if( !GetPrivilegeForPwdChange(ChangeSvp) )   
            {
                Status = EFI_ABORTED;
                ACPIWMIO->PAR0 = WmiAccessDenied;
                LEM_DEBUG (( DEBUG_VERBOSE , "[WMI]The password level was not allowed to change SVP \n" )) ;
                goto Exit;//return EFI_ABORTED;
            }
            if(CheckPAP() != EFI_SUCCESS)  //Check the current password
            {
                Status = EFI_ABORTED;
                ACPIWMIO->PAR0 = WmiMFGDoneAndPasswordChkFailed;
                goto Exit;//return EFI_ABORTED;
            }
        }
        PasswordMailBox.SwsmiPackage.PWChgReqType |= ChangePAP;
    }
    else if ( ACPIWMIO->WPTY == SmpType )
    { //Check if SMP was installed first .
        if( SysMgmtPswPresent() )
        {
            if ( !GetPrivilegeForPwdChange(ChangeSmp) )
            {
                Status = EFI_ABORTED;
                ACPIWMIO->PAR0 = WmiAccessDenied;
                LEM_DEBUG (( DEBUG_VERBOSE , "[WMI]The password level was not allowed to change SMP \n" )) ;
                goto Exit;//return EFI_ABORTED;
            }
            if ( !OrgSysMgmtPswMatch(gLemPasswordSmmRead, ACPIWMIO) )
            {
                Status = EFI_ABORTED ;
                ACPIWMIO->PAR0 = WmiMFGDoneAndPasswordChkFailed;
                LEM_DEBUG (( DEBUG_VERBOSE , "[WMI]The system password was set, wrong input password \n" )) ;
                goto Exit ;
            }
            //PasswordMailBox.SwsmiPackage.PWChgReqType |= WMI_CHG_SMP ;
        }
        else {
            //SMP was not installed , RemoteSetSMP should be enabled 
            /*if ( !AllowRemoteSetSmp() )
            {
                Status = EFI_ABORTED;
                ACPIWMIO->PAR0 = WmiAccessDenied;
                LEM_DEBUG (( DEBUG_VERBOSE , "[WMI]Remote set SMP was disabled  \n" )) ;
                goto Exit;//return EFI_ABORTED;
            }*/
            if ( !GetPrivilegeForPwdChange(SetSmp) || !EmptyOldPsw(ACPIWMIO) )
            {
                Status = EFI_ABORTED;
                ACPIWMIO->PAR0 = WmiAccessDenied;
                LEM_DEBUG (( DEBUG_VERBOSE , "[WMI]The password level was not allowed to set SMP\n" )) ;
                goto Exit;//return EFI_ABORTED;
            }
            //PasswordMailBox.SwsmiPackage.PWChgReqType |= WMI_SET_SMP ;  //when change SMP , does BIT need to be set ?
        }
        PasswordMailBox.SwsmiPackage.PWChgReqType |= WMI_SET_SMP ;
    }
    
    else if(ACPIWMIO->WPTY == POPType)
    {
        if( PopInSystem )
        {
            if ( !GetPrivilegeForPwdChange(ChangePop) )
            {
                Status = EFI_ABORTED;
                ACPIWMIO->PAR0 = WmiAccessDenied;
                LEM_DEBUG (( DEBUG_VERBOSE , "[WMI]Password level was not allowed to change POP\n" )) ;
                goto Exit;
            }
        }
        else {
            if(!InDeploymentMode) 
            {
                if ( !GetPrivilegeForPwdChange(SetPop) )
                {
                    Status = EFI_ABORTED;
                    ACPIWMIO->PAR0 = WmiAccessDenied;
                    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI]The password level was not allowed to set POP\n" )) ;
                    goto Exit;
                }
            }
        }
       PasswordMailBox.SwsmiPackage.PWChgReqType |= ChangePOP;
    }
//For WMI ISSUE : New type to check password ChasenLi
    
    
    PasswordMailBox.SwsmiPackage.MessageID =
            
#if defined AssetIDChangePassword_SUPPORT && AssetIDChangePassword_SUPPORT == 1
            CHANGE_PASSWORD_MESSAGEID
#else
            0xff
#endif
            ;
    // Perform strong password check for new PAP/POP/SMP
    Status = WMIStrongPasswordCheck(ACPIWMIO->WPNW,AsciiStrLen(ACPIWMIO->WPNW));
    if(EFI_ERROR(Status))
    {
        goto Exit;//return  Status;
    }
    Status = WMIPasswordEncode(ACPIWMIO->WPNW, HashResult, FALSE);
    LEM_DEBUG (( DEBUG_VERBOSE , "[SMP]The new password required is %a \n" ,
            ACPIWMIO->WPNW )) ;
    if(EFI_ERROR(Status))
    {
        goto Exit;//return  Status;     //Q20100816_ZDF start
    }
    
    if(SetupData.PasswordChangeTime && SetupData.CustomPasswordMode){
        LEM_DEBUG (( DEBUG_VERBOSE , "[SMP]Make the password work immediately \n" )) ;
        if(ACPIWMIO->WPTY == PAPType)
        {
            MemCpy(AMITSESetupVar.AdminPassword, HashResult, ASSETID_PW_LENGTH);        
        }
        #if LEM_SMP_SUPPORT
        else if ( ACPIWMIO->WPTY == SmpType )
        {
            MemCpy ( AMITSESetupVar.SystemPassword , HashResult , ASSETID_PW_LENGTH ) ;
        }
        #endif
        else if(ACPIWMIO->WPTY == POPType)
        {
            MemCpy(AMITSESetupVar.UserPassword, HashResult, ASSETID_PW_LENGTH);        
        }
        
        Status = pRS->SetVariable(L"AMITSESetup",
                                  &gAMITSESetupGuid,
                                  Attributes,
                                  VariableSize,
                                  &AMITSESetupVar);
        
        if(EFI_ERROR(Status)) goto Exit;
        
        if(ACPIWMIO->WPTY == PAPType)
            PAPChangFlag=TRUE;
        else 
            POPChangFlag=TRUE;

        goto Exit;
    }
    else
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[SMP]Make the password work in next boot cycle \n" )) ;
        LEM_DEBUG (( DEBUG_VERBOSE , "[WMI]Password type when modify password = %x \n" , ACPIWMIO->WPTY )) ;
        if(ACPIWMIO->WPTY == PAPType)
        {
            MemCpy(PasswordMailBox.SwsmiPackage.NewPAP, HashResult, ASSETID_PW_LENGTH);        
        }
        else if ( ACPIWMIO->WPTY == SmpType )
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "[SMP]Copy the system management password to the mail box \n" )) ;
            MemCpy ( PasswordMailBox.SwsmiPackage.NewSmp , HashResult , ASSETID_PW_LENGTH ) ;
        }
        else if(ACPIWMIO->WPTY == POPType)
        {
            MemCpy(PasswordMailBox.SwsmiPackage.NewPOP, HashResult, ASSETID_PW_LENGTH);        
        }
    }
    
    MemSet(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH, 0x00);
    MemCpy(CRCBuffer, &PasswordMailBox, ASSETID_MAILBOX_BLOCK_SIZE - 2);        

    if(PapInSystem) 
    {
        MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], AMITSESetupVar.AdminPassword, ASSETID_PW_LENGTH);
    } 
    else if(PopInSystem)
    {
        MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], AMITSESetupVar.UserPassword, ASSETID_PW_LENGTH);
    } 
    else
    {
        MemSet(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2], ASSETID_PW_LENGTH, 0x00);
    }
    
    //ComputeBufferCRC(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH, &PasswordMailBox.SwsmiPackage.ValidationCRC); 

    gEfiLenovoPasswordEncodeSmmProtocol->ComputeBufferCRC(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE - 2 + ASSETID_PW_LENGTH, &CrcValue); 
    LEM_DEBUG (( DEBUG_VERBOSE , "  CrcValue = %x \n",CrcValue )) ;

    PasswordMailBox.SwsmiPackage.ValidationCRC = CrcValue;

    //Get block protection status.
    Status = gAssetIdSmmProtocol->GetAssetIDAttribute(MailBoxBlockNum, &BlockStatus);
    LEM_DEBUG (( DEBUG_VERBOSE , "[SMP]The AssetID MailBox attributes is %a \n" ,
            (BlockStatus==ASSETID_ATTRIBUTE_LOCK)?"Lock":
            (BlockStatus==ASSETID_ATTRIBUTE_RW)?"RW":"RO" )) ;
    if(EFI_ERROR(Status)) 
    {
        goto Exit;//return Status;
    }
    else if(BlockStatus == ASSETID_ATTRIBUTE_LOCK)
    {
//        Status = EFI_UNSUPPORTED;
        goto Exit;//return EFI_UNSUPPORTED; //block locked
    }
    
    //pBuffer=(UINT8 *)&PasswordMailBox.SwsmiPackage.MessageID;
    
    if(BlockStatus == ASSETID_ATTRIBUTE_RW) 
    {
        Status = gAssetIdSmmProtocol->WriteAssetIDData(MailBoxBlockNum, 0, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), (UINT8 *)&PasswordMailBox);      
        DEBUG (( DEBUG_VERBOSE , "[SMP] Write AssetID return %r \n" , Status )) ;
        if(!EFI_ERROR(Status))
        {
            bTemp8 = (UINT8 *)&PasswordMailBox;
            for(i = 0; i < sizeof(ASSETID_MAILBOX_BLOCK_STRUC); i++)
            {
                if((i != 0) && (i % 16 == 0)) LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
                LEM_DEBUG (( DEBUG_VERBOSE, "%02X ",bTemp8[i]));
            }
            
            LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
        }
        else
        {
            goto Exit;    //return Status;;
        }
    }
        
    BlockStatus = ASSETID_ATTRIBUTE_LOCK;
    Status = gAssetIdSmmProtocol->SetAssetIDAttribute(MailBoxBlockNum, &BlockStatus);
    
    if(ACPIWMIO->WPTY == PAPType)
        PAPChangFlag=TRUE;
    else 
        POPChangFlag=TRUE;
    
Exit:
    if(Status != EFI_ABORTED )
    {
        if(MailBoxUpdatePapPopOneCycle == TRUE)
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] WmiSetBiosPassword end \n" )) ;
            LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] Is MailBoxUpdatePapPopOneCycle \n" )) ;
            
            Status = gAssetIdSmmProtocol->GetAssetIDAttribute(MailBoxBlockNum, &BlockStatus);
            LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] The AssetID MailBox attributes is %a \n" ,
                    (BlockStatus==ASSETID_ATTRIBUTE_LOCK)?"Lock":
                    (BlockStatus==ASSETID_ATTRIBUTE_RW)?"RW":"RO" )) ;
            
            if(BlockStatus != ASSETID_ATTRIBUTE_LOCK)
            {
                BlockStatus = ASSETID_ATTRIBUTE_LOCK;
                Status = gAssetIdSmmProtocol->SetAssetIDAttribute(MailBoxBlockNum, &BlockStatus);
                LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] SetAssetIDAttribute ASSETID_ATTRIBUTE_LOCK %r \n" ,Status)) ;
            }
        }
    }
    
    FreeWmiPasswordPools();
    WmiSetBiosPasswordPAR0 = ACPIWMIO->PAR0;
    WmiSetBiosPasswordStatus  = Status;  //LEM_D20180523_BZ_WMI_CFGWIN_ERROR
// Clear RSVP remote flag>>
{
typedef struct _LENOVO_DATA {
          UINT8  ClientSalt[32];
          UINT8  SVPHash[32];
          UINT8  LastUpdateTime[7];
          UINT8  Respond;
          UINT8  SystemSVPStatus;
          UINT8  Flags;
} LENOVO_DATA;

    if((!EFI_ERROR(WmiSetBiosPasswordStatus))&&( PAPChangFlag==1)){//if change svp success by setup,clear RSVP local flag
     LENOVO_DATA             Data;
     UINTN                   Size=sizeof(LENOVO_DATA);
     EFI_GUID mLenovoExtendedMessageGuid = { 0x1764daf5, 0x6a8e, 0x4b2f, { 0x97, 0x81, 0x1e, 0x1d, 0x16, 0x81, 0xc8, 0x34 } };
     Status2 = pRS->GetVariable(L"RSVPdata",
                                 &mLenovoExtendedMessageGuid,
                                 NULL,
                                 &Size,
                                 &Data);
#if defined LEM_ABT_DEBUG_ENABLE && LEM_ABT_DEBUG_ENABLE == 1
     LEM_ABT_DEBUG((DEBUG_ERROR, "Get SystemRSvpDatareturn %r\n", Status)); 
#endif
     MemSet( (VOID*)Data.SVPHash , sizeof(Data.SVPHash), 0x00);
     if( (!EFI_ERROR(Status2)) && (Data.SystemSVPStatus&BIT1) ){//if RSVP remote flag set,clear it
            Data.SystemSVPStatus=Data.SystemSVPStatus&0xfd;
            Status2 = pRS->SetVariable(L"RSVPdata",
                                      &mLenovoExtendedMessageGuid,
                                      EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                                      sizeof(LENOVO_DATA),
                                      &Data);
#if defined LEM_ABT_DEBUG_ENABLE && LEM_ABT_DEBUG_ENABLE == 1
            LEM_ABT_DEBUG (( DEBUG_VERBOSE , "Clear RSVP remote flag :%r \n ", Status)) ;
#endif
        }
      } 
   }
// Clear RSVP remote flag<<
    return Status;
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
