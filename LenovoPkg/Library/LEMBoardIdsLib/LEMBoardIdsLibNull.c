//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2016, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

#include <Base.h>
#include <Library/DebugLib.h>
#include <Token.h>

//EIP567015 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART2. >>
#include <Efi.h>
#include <OemPkg\Include\Library\OemBoardIdLib.h>
//EIP567015 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART2. <<
/**
    LEMGetBoardIDLib
    
    This function return current MB's BoardID
    Lenovo usually use several gpio to generate BoardID
    
    @param 

    @return UINT8
    @retval
*/ 
UINT8
LEMGetBoardIDLib(
)
{
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting] LEMGetBoardIDLib return 0 as default \n" )) ;
    
    return OemGetBoardId();  //EIP567015 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART2.
}

/**
  Is Lenovo Prc BoardId ? ( PRC: People's Republic of China )

  @retval TRUE : is Lenovo Prc BoardId
  @retval FALSE : default setting
 
**/
BOOLEAN
IsLenovoPrcBoardId (
  VOID
  )
{
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting] IsLenovoPrcBoardId return FALSE as default \n" )) ;
    
    return FALSE;
}

/**
  Is Nec BoardId ?

  @retval TRUE : is Nec BoardId
  @retval FALSE : default setting
 
**/
BOOLEAN
IsNecBoardId(
)
{
    UINT8 LEMBoardId = 0;
    
    
    LEMBoardId = LEMGetBoardIDLib();
    
#if defined NEC_BOARDID_PRESENT && NEC_BOARDID_PRESENT
    if(LEMBoardId == NEC_BOARDID_NUMBER) return TRUE;
#endif
    
    return FALSE;
}

/**
  Is Lenovo Gaming Product

  @retval TRUE : is Lenovo Gaming Product
  @retval FALSE : default setting
 
**/
BOOLEAN
IsLenovoGamingProduct (
  VOID
)
{
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting] IsLenovoGamingProduct return FALSE as default \n" )) ;
    
    //"LNV_PRODUCT_GAMING" "=" "6"
#if defined LNV_PRODUCT_TYPE && LNV_PRODUCT_TYPE == 6
    return TRUE;
#endif
    
    return FALSE;
}

