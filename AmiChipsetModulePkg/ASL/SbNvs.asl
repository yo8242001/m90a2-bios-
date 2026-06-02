//*************************************************************************
//**                                                                     **
//**   Copyright (c) 1985-2020, American Megatrends International LLC.   **
//**                                                                     **
//**      All rights reserved. Subject to AMI licensing agreement.       **
//**                                                                     **
//*************************************************************************

Name (SNVB, 0xFFFF0000)  // SB NVS Base address
Name (SNVL, 0xAA55)      // SB NVS Length
OperationRegion(SBNV,SystemMemory,SNVB,SNVL)
Field(SBNV,AnyAcc,Lock,Preserve)
{  
  Offset(0),    PIRA, 8,  // Offset(0),   PIRQA -> IRQx mapping
  Offset(1),    PIRB, 8,  // Offset(1),   PIRQB -> IRQx mapping
  Offset(2),    PIRC, 8,  // Offset(2),   PIRQC -> IRQx mapping
  Offset(3),    PIRD, 8,  // Offset(3),   PIRQD -> IRQx mapping
  Offset(4),    PIRE, 8,  // Offset(4),   PIRQE -> IRQx mapping
  Offset(5),    PIRF, 8,  // Offset(5),   PIRQF -> IRQx mapping
  Offset(6),    PIRG, 8,  // Offset(6),   PIRQG -> IRQx mapping
  Offset(7),    PIRH, 8,  // Offset(7),   PIRQH -> IRQx mapping
}

