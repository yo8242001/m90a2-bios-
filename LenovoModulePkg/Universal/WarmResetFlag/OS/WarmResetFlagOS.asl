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
//******************************************************************************
// $Header:\LenovoPkg\Universal\WarmResetFlag\OS\WarmResetFlagOS.ASL   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\WarmResetFlag\OS\WarmResetFlagOS.ASL $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: WarmResetFlagOS.ASL
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

    Method (RPOP, 1) {
        if (LEqual(Arg0,5)) { 
            Store(WVAL, SMIR)        
        }
        Store(Arg0,SSSK)      //SOSS : Store OS State 
    }
  
    OperationRegion(APMP, SystemIO, IOB2, 1)
    Field(APMP, ByteAcc, NoLock, Preserve) {
        SMIR, 8,
    }
    
    
    //SSSA : Sleep State Storing Area
    //SSOR : Sleep State Operation Region
    //For storing OS sleeping state
    
    Name(SSSA, 0x199610) 
    OperationRegion(SSOR, SystemMemory, SSSA, 8)
    Field(SSOR, AnyAcc, NoLock, Preserve) {
          SSSK, 8,
          RES1, 8,
          RES2, 16,
          RES3, 32,
    }
    
    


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