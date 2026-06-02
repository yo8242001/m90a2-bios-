//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//
// $Header:$
//
// $Revision:$
//
// $Date:$
//
//**********************************************************************
// Revision History
// ----------------
// $Log:$
//*****************************************************************************
#if defined(BUILD_LEMCSP_DXE_LIB) || defined(BUILD_LEMCSP_PEI_LIB)
//--------------------------------------------------------------->>
#include <EFI.h>
#include <token.h>
#include <AmiLib.h>
#include <Library\AmiShadowLib.h>
#include <Library\AmiSbMiscLib.h>
#include <Setup.h>
#include <Library\LEMBSPLib.h>
#include <Library\LEMCSPLib.h>
#include <SBCspLib.h>
#include <NBCspLib.h>


/**
  Procedure:   LemSBLibShutDown
  Description: Chipset Porting don't generic sblibshutdown routine, so define it here.
               
  @param NULL
  
  @retval None
  
**/
void
LemSBLibShutDown( )
{
//    SBLib_Shutdown();
}

/**
  Procedure:   LNVFixedDelay
  Description: This routine delays for specified number of micro seconds
               
  @param wCount      Amount of delay
  
  @retval None
  
**/
void
LNVFixedDelay(UINTN dCount)
{
/*
    UINT8   Reference = IoRead8(0x61) & 0x10;
    UINT8   Current;

    while(dCount)
    {
        Current = IoRead8(0x61) & 0x10;
        if (Reference != Current)
        {
            Reference = Current;
            dCount--;
        }
    }
*/
    UINT64 DelayCount;
    for (DelayCount = 0; DelayCount <= 10*dCount; DelayCount++);
    return;
    
    //CountTime(dCount, PM_BASE_ADDRESS);
}

//---------------------------------------------------------------<<
#endif //#if defined(BUILD_OEMCSP_DXE_LIB) || defined(BUILD_OEMCSP_PEI_LIB)

#if defined(BUILD_LEMCSP_PEI_LIB)
//--------------------------------------------------------------->>

//---------------------------------------------------------------<<
#endif //#if defined(BUILD_OEMCSP_PEI_LIB) 

#if defined(BUILD_LEMCSP_DXE_LIB)
//--------------------------------------------------------------->>

//---------------------------------------------------------------<<
#endif //#if defined(BUILD_OEMCSP_DXE_LIB)

VOID LemEnableDisableAllShadowWriteRoutine(
  IN BOOLEAN Enable
)
{
  NbRuntimeShadowRamWrite(Enable);
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
