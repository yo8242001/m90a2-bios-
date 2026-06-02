.title SecCoreLGcc.S -- KERNEL TABLES / PROCEDURES

#include <SecCoreGcc.h>
.INCLUDE "mbiosequGcc.equ"
.INCLUDE "mbiosmacGcc.inc"

#---------------------------------------------------------------------------
# EXTERNS USED
#---------------------------------------------------------------------------
ASM_GLOBAL SECNB_EarlyInit
ASM_GLOBAL SECSB_EarlyInit
ASM_GLOBAL SECCRB_EarlyInit



#---------------------------------------------------------------------------
#GLOBAL USED
#---------------------------------------------------------------------------
#ASM_GLOBAL   ASM_PFX(()End)
ASM_GLOBAL ASM_PFX(SECNB_EarlyInitEnd)
ASM_GLOBAL ASM_PFX(SECSB_EarlyInitEnd)
ASM_GLOBAL ASM_PFX(SECCRB_EarlyInitEnd)



#---------------------------------------------------------------------------
# SEGMENTS USED
#---------------------------------------------------------------------------
.text

#First elink
ASM_GLOBAL ASM_PFX(SecPlatformLibEntry)
ASM_PFX(SecPlatformLibEntry):
  mBODY_JMP_PROC_NEAR 0FFFFh, SECNB_EarlyInit
  mBODY_JMP_PROC_NEAR 0FFFFh, SECSB_EarlyInit
  mBODY_JMP_PROC_NEAR 0FFFFh, SECCRB_EarlyInit
mEND_PROC_WITH_JMP_NEAR SecPlatformLibEntry

#Second elink
ASM_GLOBAL ASM_PFX(SECCoreAtPowerOn)
ASM_PFX(SECCoreAtPowerOn):

mEND_PROC_WITH_JMP_NEAR SECCoreAtPowerOn

#Third elink
ASM_GLOBAL ASM_PFX(BeforeSECEntry)
ASM_PFX(BeforeSECEntry):

mEND_PROC_WITH_JMP_NEAR BeforeSECEntry

