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
// $Header:\AmiTsePkg\EDK\MiniSetup\LenovoSetupUI\Lemtime.c   2012/8/31 10:00:15  YorkShan $
//
// $Revision: 1 $
//
// $Date:2012/8/31 10:03:37  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\AmiTsePkg\EDK\MiniSetup\LenovoSetupUI\Lemtime.c $
//
// 1. 2012/8/31 10:04:58    YorkShan
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: Lemtime.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <AmiLib.h>
#include "minisetup.h"
#include <token.h>
#include <LEMTseEsa.h>

#undef  WakeUp_SUPPORT
#define	WakeUp_SUPPORT 1

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
VOID _TimeDecrease(TIME_DATA *time );
VOID _TimeIncrease(TIME_DATA *time );
VOID _TimeUpdateEntry(TIME_DATA *time);
CHAR16 TimeTempNum[3];

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

//LenovoTSE start
//LENOVO_D20101227_RTC >>
#if (WakeUp_SUPPORT)
VOID _RTCTimeDecrease(TIME_DATA *time)
{
//LEM_D20110627_UEFI2.1 >>
#if EFI_SPECIFICATION_VERSION>0x20000

    EFI_TIME Tm;
    time->ControlActive =TRUE;

    UefiGetTime(&time->ControlData, &Tm);


    switch(time->Sel)
    {
        case 0:
            if(Tm.Hour  > 0)
                Tm.Hour --;
            else
                Tm.Hour  = 23 ;
            break;
        case 1:
            if(Tm.Minute > 0)
                Tm.Minute--;
            else
                Tm.Minute = 59;  // 59; 
            break;
        case 2:
            if( Tm.Second > 0)
                Tm.Second--;
            else
                Tm.Second = 59;  // 59; 
    }

    UefiSetTime(&time->ControlData, &Tm);

    time->ControlActive =FALSE;

#else
    UINT32  Offset = (UINT32)((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)time->ControlData.ControlPtr)+time->Sel))->QuestionId;
    UINTN   Size = (UINTN)((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)time->ControlData.ControlPtr)+time->Sel))->Width;
    UINT16  MinValue = ((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)time->ControlData.ControlPtr)+time->Sel))->Minimum;               
    UINT16  MaxValue = ((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)time->ControlData.ControlPtr)+time->Sel))->Maximum;   

    UINT8  Buffer;

    VarGetValue( time->ControlData.ControlVariable, 
                        Offset , //squence Hour Minute Second
                        Size, &Buffer );   

    switch(time->Sel)
    {
        case 0:
            if(Buffer > 0)
                Buffer--;
            else
                Buffer = 23 ;
            break;
        case 1:
            if(Buffer > 0)
                Buffer--;
            else
                Buffer = 59;  // 59; 
            break;
        case 2:
            if( Buffer > 0)
                Buffer--;
            else
                Buffer = 59;  // 59; 
            break;
    }

    VarSetValue( time->ControlData.ControlVariable, 
            Offset  , //squence Hour Minute Second 
            Size, (VOID*)&Buffer );
#endif
//LEM_D20110627_UEFI2.1 <<
}

VOID _RTCTimeIncrease(TIME_DATA *time)
{
//LEM_D20110627_UEFI2.1 >>     
#if EFI_SPECIFICATION_VERSION>0x20000


    EFI_TIME Tm;
    time->ControlActive =TRUE;

    UefiGetTime(&time->ControlData, &Tm);

    switch(time->Sel)
    {
        case 0:
            if(Tm.Hour < 23)
                Tm.Hour++;
            else
                Tm.Hour =0;
            break;
        case 1:
            if(Tm.Minute <59)
                Tm.Minute++;
            else
                Tm.Minute =0;
            break;
        case 2:
            if(Tm.Second <59)
                Tm.Second++;
            else
                Tm.Second =0;
            break;
    }
    UefiSetTime(&time->ControlData, &Tm);

    time->ControlActive =FALSE;



#else
    UINT32  Offset = (UINT32)((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)time->ControlData.ControlPtr)+time->Sel))->QuestionId;
    UINTN   Size = (UINTN)((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)time->ControlData.ControlPtr)+time->Sel))->Width;
    UINT16  MinValue = ((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)time->ControlData.ControlPtr)+time->Sel))->Minimum;               
    UINT16  MaxValue = ((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)time->ControlData.ControlPtr)+time->Sel))->Maximum;   

    UINT8  Buffer;

    VarGetValue( time->ControlData.ControlVariable, 
                        Offset , //squence Hour Minute Second
                        Size, &Buffer );

    switch(time->Sel)
    {
        case 0:
            if(Buffer < 23)
                Buffer++;
            else
                Buffer =0;
            break;
        case 1:
            if(Buffer <59)
                Buffer++;
            else
                Buffer =0;
            break;
        case 2:
            if(Buffer <59)
                Buffer++;
            else
                Buffer =0;
            break;
    }
    VarSetValue( time->ControlData.ControlVariable, 
            Offset  , //squence Hour Minute Second 
            Size, (VOID*)&Buffer );
#endif
//LEM_D20110627_UEFI2.1 <<
}
#endif //#if (WakeUp_SUPPORT)
//LENOVO_D20101227_RTC <<
//LenovoTSE end
 
/**
    Procedure:   LemTimeHandleActionKeyMouse
    Description: function to handle the action key of time
    
    @param   TIME_DATA *time, ACTION_DATA *Data
    
    @retval EFI_STATUS
    
**/
EFI_STATUS LemTimeHandleActionKeyMouse(TIME_DATA *time, ACTION_DATA *Data)
{
    CONTROL_ACTION Action;
    EFI_STATUS Status = EFI_UNSUPPORTED;
    EFI_TIME Tm;
    AMI_EFI_KEY_DATA key = Data->Input.Data.AmiKey;
    if(time->ControlData.ControlFlags.ControlReadOnly)
        return EFI_UNSUPPORTED;

    //Get time
    //gRT->GetTime( &Tm, NULL );
    UefiGetTime(&time->ControlData, &Tm);
    
    //Get mapping
    if(Data->Input.Type == ACTION_TYPE_KEY)
    {
      Action = MapControlKeysHook(key);
    }
    else if(Data->Input.Type == ACTION_TYPE_MOUSE)
    {
        if(ControlActionSelect == MapControlMouseActionHook(&Data->Input.Data.MouseInfo))
        {
            if( time->Top == (Data->Input.Data.MouseInfo.Top) )
            {
                Action = ControlActionSelect;       
            }
        }
    }

    switch(Action)
    {
        case ControlActionNextLeft:
//#if !SETUP_STYLE_EZPORT
//LEM_D20101208_TimeDate_016 --#if SETUP_STYLE_AWARD
            if ( time->ControlActive )
                _TimeUpdateEntry(time);

            if ( time->Sel == 0 )
                time->Sel = 2;
            else
                time->Sel--;

            Status = EFI_SUCCESS;
        break;
//LEM_D20101208_TimeDate_016 --#endif

        case ControlActionNextRight:
            if ( time->ControlActive )
                _TimeUpdateEntry(time);

//LEM_D20101208_TimeDate_016 --#if SETUP_STYLE_AWARD
            if ( time->Sel == 2 )
                time->Sel = 0;
            else
                time->Sel++;

            Status = EFI_SUCCESS;
//LEM_D20101208_TimeDate_016 --#endif
        break;

        case ControlActionNextUp:
        case ControlActionNextDown:
            if ( time->ControlActive )
                _TimeUpdateEntry(time);
        break;

        case ControlActionAbort:
            if ( time->ControlActive )
            {
                time->ControlActive = FALSE;
                Status = EFI_SUCCESS;
            }               
        break;

        case ControlActionSelect:
            _TimeUpdateEntry(time);
            _TimeUpdateHelp( time );
// for EZPORT: expressely to go to next entry in time control after hitting enter
//#if ! SETUP_STYLE_EZPORT
//LEM_D20101208_TimeDate_016 --#if SETUP_STYLE_AWARD
//duly add for Lenovo eModule start
            if ( time->Sel == 2 )
                time->Sel = 0;
            else
                time->Sel++;

            Status = EFI_SUCCESS;
//duly end
        break;
//LEM_D20101208_TimeDate_016 --#endif

        case ControlActionNextSelection:
            if ( time->ControlActive )
                _TimeUpdateEntry(time);

            if ( time->Sel == 2 )
                time->Sel = 0;
            else
                time->Sel++;

            Status = EFI_SUCCESS; 
        break;

        case ControlActionPrevSelection:
            if ( time->ControlActive )
                _TimeUpdateEntry(time);

            if ( time->Sel == 0 )
                time->Sel = 2;
            else
                time->Sel--;

            Status = EFI_SUCCESS; 
        break;


        case ControlActionDecreament:
            if(time->ControlActive)
            {
                _TimeUpdateEntry(time);
            }

//LENOVO_D20101227_RTC >>
#if defined WakeUp_SUPPORT && WakeUp_SUPPORT == 1
    if(time->ControlData.ControlPageID == 0x03){
        _TimeDecrease( time);
        time->ControlActive = TRUE; //Set control state to active, so that control string is updated with the static time string
    }
        else    
        _RTCTimeDecrease( time );
#endif //WakeUp_SUPPORT
//LENOVO_D20101227_RTC <<

            Status = EFI_SUCCESS;
        break;

        case ControlActionIncreament:


            if(time->ControlActive)
            {
                _TimeUpdateEntry(time);
            }


//LENOVO_D20101227_RTC >>
#if defined WakeUp_SUPPORT && WakeUp_SUPPORT == 1
    if(time->ControlData.ControlPageID == 0x03){
        _TimeIncrease( time);
        time->ControlActive = TRUE; //Set control state to active, so that control string is updated with the static time string
    }
        else
        _RTCTimeIncrease( time );
#endif //WakeUp_SUPPORT
//LENOVO_D20101227_RTC <<

            Status = EFI_SUCCESS;
        break;

        case ControlActionNumeric:
            if( !(time->ControlActive))
            {
                time->ControlActive = TRUE;
                switch(time->Sel)
                {
                    case 0: //month
                        SPrint(TimeTempNum,sizeof(TimeTempNum),L"%d", time->EditTime->Hour);            
                        break;
                    case 1: // day
                        SPrint(TimeTempNum,sizeof(TimeTempNum),L"%d", time->EditTime->Minute);          
                        break;
                    case 2: //year
                        SPrint(TimeTempNum,sizeof(TimeTempNum),L"%d", time->EditTime->Second );         
                        break;
                }
            }


            if(EfiStrLen(TimeTempNum)>1)
                TimeTempNum[0] = TimeTempNum[1];

            TimeTempNum[1] = key.Key.UnicodeChar;
            Status = gTime.Draw(time);
        break;
        default:
            if ( time->ControlActive )
                _TimeUpdateEntry(time);
        break;
    }

    _TimeUpdateHelp( time );
    return Status;
}

EFI_STATUS LemTimeHandleAction( TIME_DATA *time, ACTION_DATA *Data)
{
	EFI_STATUS Status = EFI_UNSUPPORTED;

	if ( Data->Input.Type == ACTION_TYPE_TIMER )
	{
		if(time->ControlActive)
			return Status;

        if (0 == time->ControlData.ControlFlags.ControlRefresh)     // If control not has refresh no need of proceeding
            return Status;

		if(IsActiveControlPresent(gApp->PageList[gApp->CurrentPage]))
			return Status;

		if( --(time->Interval) == 0 )
		{
			// initialize the interval
			time->Interval = (UINT8)(time->ControlData.ControlFlags.ControlRefresh);
            return UefiRefershQuestionValueNvRAM(&(time->ControlData));
		}
		else
			return Status;
	} 

	if ( ! time->ControlFocus )
		return Status;

    if (( Data->Input.Type == ACTION_TYPE_KEY )||(Data->Input.Type == ACTION_TYPE_MOUSE))
        return LemTimeHandleActionKeyMouse(time, Data);

    return Status;
}
//gTime Redirection
VOID
gTimeRedirection(VOID)
{

    gTime.HandleAction = (OBJECT_METHOD_HANDLE_ACTION)LemTimeHandleAction;
  
    return;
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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
