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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <AmiLib.h>
#include "minisetup.h"
#include <token.h>
#include <LEMTseEsa.h>
#include "AutoId.h"


#if TSE_CLANG_SUPPORT
#define HiiGetString TseHiiGetString
#endif

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
VOID _DateUpdateEntry(DATE_DATA *date);

UINT16 DayNames1[] =
{
    STRING_TOKEN(STR_DAY_SUNDAY),
    STRING_TOKEN(STR_DAY_MONDAY),
    STRING_TOKEN(STR_DAY_TUESDAY),
    STRING_TOKEN(STR_DAY_WEDNESDAY),
    STRING_TOKEN(STR_DAY_THURSDAY),
    STRING_TOKEN(STR_DAY_FRIDAY),
    STRING_TOKEN(STR_DAY_SATURDAY),
};
CHAR16 DateTempNum[5];
PAGE_INFO *pageInfo = NULL;

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

//LENOVO_D20101227_RTC >>
BOOLEAN IsLeapYear (
  IN UINT16   Year )
/*++

Routine Description:

  This function verifies the leap year

Arguments:
      Year    year in YYYY format.


Returns:

--*/
{
  if ( Year % 4 == 0 ) {
    if ( Year % 100 == 0 ) {
      if ( Year % 400 == 0 ) {
        return TRUE;
      } else {
        return FALSE;
      }
    } else {
      return TRUE;
    }
  } else {
    return FALSE;  
  }
}


#if defined WakeUp_SUPPORT && WakeUp_SUPPORT == 1

VOID _RTCDateDecrease( DATE_DATA *date )
{
//LEM_D20110627_UEFI2.1 >>
#if EFI_SPECIFICATION_VERSION>0x20000

    EFI_TIME Tm;
    //gRT->GetTime( &Tm, NULL );
    UefiGetTime(&date->ControlData, &Tm);

    switch ( date->Sel )
    {
        case 0:
            if ( Tm.Month > 1 )
                    Tm.Month--;
            else 
                    Tm.Month = 12;
            break;
        case 1:
            if(Tm.Month ==2){
                if (IsLeapYear(Tm.Year)){       
                    if(Tm.Day > 1) Tm.Day --;
                    else Tm.Day = 29;
                }else{
                    if(Tm.Day > 1) Tm.Day --;
                    else Tm.Day = 28;
              }
            }else if(Tm.Month == 4 || Tm.Month == 6 || Tm.Month == 9|| Tm.Month == 11){
                    if(Tm.Day > 1) Tm.Day --;
                    else Tm.Day = 30;
            }else {
                    if(Tm.Day > 1) Tm.Day --;
                    else Tm.Day = 31;
            }
            break;
        case 2:
            if(Tm.Year > 1999)Tm.Year --;
            else
                    Tm.Year = 2099;
            break;
    }
    UefiSetTime(&date->ControlData, &Tm);

#else
    UINT32  Offset = (UINT32)((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)date->ControlData.ControlPtr)+(date->Sel<2 ? (date->Sel+1):0)))->QuestionId;
    UINTN   Size = (UINTN)((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)date->ControlData.ControlPtr)+(date->Sel<2 ? (date->Sel+1):0)))->Width;
    UINT16  MinValue = ((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)date->ControlData.ControlPtr)+(date->Sel<2 ? (date->Sel+1):0)))->Minimum;             
    UINT16  MaxValue = ((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)date->ControlData.ControlPtr)+(date->Sel<2 ? (date->Sel+1):0)))->Maximum; 

        
    
    UINT16  Buffer;

    VarGetValue( date->ControlData.ControlVariable, 
                Offset , //squence Hour Minute Second
                Size, &Buffer );

    switch ( date->Sel )
    {
        case 0:
            Buffer = (UINT8)Buffer;
            if(Buffer>12) Buffer =12;
            Buffer--;
            if(Buffer<1) Buffer =12;
            break;
        case 1:
            Buffer = (UINT8)Buffer;
            Buffer--;
            if(Buffer<1) Buffer =31;
            break;
        case 2:
            if(Buffer >2099) Buffer =2099;
            Buffer--;
            if(Buffer <1999) Buffer =2099;
            break;
    }

    VarSetValue( date->ControlData.ControlVariable, 
            Offset  , //squence Hour Minute Second 
            Size, (VOID*)&Buffer );

#endif
//LEM_D20110627_UEFI2.1 <<

}

VOID _RTCDateIncrease( DATE_DATA *date )
{

//LEM_D20110627_UEFI2.1 >>
#if EFI_SPECIFICATION_VERSION>0x20000
    EFI_TIME Tm;
    //gRT->GetTime( &Tm, NULL );
    UefiGetTime(&date->ControlData, &Tm);

    switch ( date->Sel )
    {
        case 0:
            if ( Tm.Month < 12 )
                    Tm.Month++;
            else 
                    Tm.Month = 1;
            break;
        case 1:
            if(Tm.Month ==2){
                if (IsLeapYear(Tm.Year)){       
                    if(Tm.Day < 29) Tm.Day ++;
                    else Tm.Day = 1;
                }else{
                    if(Tm.Day < 28) Tm.Day ++;
                    else Tm.Day = 1;
              }
            }else if(Tm.Month == 4 || Tm.Month == 6 || Tm.Month == 9|| Tm.Month == 11){
                    if(Tm.Day < 30) Tm.Day ++;
                    else Tm.Day = 1;
            }else {
                    if(Tm.Day < 31) Tm.Day ++;
                    else Tm.Day = 1;
            }
            break;
        case 2:
            if(Tm.Year < 2099)Tm.Year ++;
            else
                    Tm.Year = 1999;
            break;
    }

    UefiSetTime(&date->ControlData, &Tm);


#else
    UINT32  Offset = (UINT32)((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)date->ControlData.ControlPtr)+(date->Sel<2 ? (date->Sel+1):0)))->QuestionId;
    UINTN   Size = (UINTN)((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)date->ControlData.ControlPtr)+(date->Sel<2 ? (date->Sel+1):0)))->Width;
    UINT16  MinValue = ((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)date->ControlData.ControlPtr)+(date->Sel<2 ? (date->Sel+1):0)))->Minimum;             
    UINT16  MaxValue = ((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)date->ControlData.ControlPtr)+(date->Sel<2 ? (date->Sel+1):0)))->Maximum; 

    UINT16  Buffer,Year;
    UINT8   Month;    

    VarGetValue( date->ControlData.ControlVariable, 
                (UINT32)((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)date->ControlData.ControlPtr)+1))->QuestionId,
                (UINTN)((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)date->ControlData.ControlPtr)+1))->Width,
                &Month );

    VarGetValue( date->ControlData.ControlVariable, 
                (UINT32)((EFI_IFR_NUMERIC*)((EFI_IFR_NUMERIC*)date->ControlData.ControlPtr))->QuestionId,
                (UINTN)((EFI_IFR_NUMERIC*)((EFI_IFR_NUMERIC*)date->ControlData.ControlPtr))->Width,
                &Year );


    VarGetValue( date->ControlData.ControlVariable, 
                Offset , //squence Hour Minute Second
                Size, &Buffer );

    switch ( date->Sel )
    {
        case 0:
            Buffer = (UINT8)Buffer;
            if(Buffer <1)Buffer =1;
            Buffer++;
            if(Buffer >12) Buffer =1;
            break;
        case 1:
            Buffer = (UINT8)Buffer;
            Buffer++;
            if(Month ==2){
                if (IsLeapYear(Year)){       
                    if(Buffer >29) Buffer =1;
                }else{
                    if(Buffer >28) Buffer =1;
              }
            }else if(Month == 4 || Month == 6 || Month == 9|| Month == 11){
              if(Buffer >30)Buffer =1;
            }else if(Buffer >31)Buffer =1;
            break;
        case 2:
            if(Buffer < 1999)Buffer =1999;
            Buffer++;
            if(Buffer > 2099)Buffer = 1999;
            break;
    }

    VarSetValue( date->ControlData.ControlVariable, 
            Offset  , //squence Hour Minute Second 
            Size, (VOID*)&Buffer );
#endif
//LEM_D20110627_UEFI2.1 <<
}
#endif //WakeUp_SUPPORT
//LENOVO_D20101227_RTC <<


/**
    Function to draw the date.

    @param date 

    @retval status

**/
EFI_STATUS LemDateDraw( DATE_DATA *date )
{
    CHAR16 *t,text[50],txt[5];
    UINTN day;
    EFI_TIME Tm;
    UINTN nIndex,nDateLen,nEFIDateLen,i = 0;
    EFI_STATUS Status = EFI_SUCCESS;
    UINT8 ColorDate = date->NSelFGColor /*date->FGColor*/ , NScolor,SColor;
    UINT16 MarginLeft = date->Left + date->LabelMargin;
    UINT8 ColorLabelDate = (date->ControlFocus) ? date->LabelFGColor:date->NSelLabelFGColor ;
    BOOLEAN bShowDay = StyleShowDay() ;
    UINTN dateFormat = StyleGetDateFormat() ;
    
    
//-    if(date->ControlData.ControlPageID == 0x03)
#if defined MainPage_SUPPORT && MainPage_SUPPORT == 1
    pageInfo = (PAGE_INFO *)((UINTN)gApplicationData + gPages->PageList[date->ControlData.ControlPageID]);	if(pageInfo->PageFormID == SYSTEM_DATE_TIME_FORM_ID)
//      gRT->GetTime(&Tm,NULL);
        UefiGetTime(&date->ControlData, &Tm);
    else
#endif  //#if defined MainPage_SUPPORT && MainPage_SUPPORT == 1 
    {
//LEM_D20110627_UEFI2.1 >>
#if EFI_SPECIFICATION_VERSION>0x20000

    UefiGetTime(&date->ControlData, &Tm);
    LEM_DEBUG (( DEBUG_VERBOSE, "\n Year:%x DaY:%x Month:%x \n",Tm.Year,Tm.Month,Tm.Day));

    if(Tm.Year > 2099 )Tm.Year = 2099;
    if(Tm.Year < 1999 )Tm.Year = 1999;

    if(Tm.Month < 1 )Tm.Month = 1;
    if(Tm.Month > 12 )Tm.Month = 12;

    if(Tm.Day < 1 )Tm.Day = 1;

    if(Tm.Month == 4 || Tm.Month == 6 || Tm.Month == 9|| Tm.Month == 11){
        if(Tm.Day > 30 )Tm.Day = 30;
    }else if(Tm.Month == 2){
        if (IsLeapYear(Tm.Year)) {
            if(Tm.Day > 29 )Tm.Day = 29;
        }else{
            if(Tm.Day > 28 )Tm.Day = 28;
        }
    }else {
        if(Tm.Day > 31 )Tm.Day = 31;
    }

    UefiSetTime(&date->ControlData, &Tm);

#else
        UINT16  *Buffer;
        UINT16 i;
//  EFI_IFR_TIME *ifr =(EFI_IFR_TIME *)time->ControlData.ControlPtr;

    for(i=0;i<3;i++)
    {
        UINT32  Offset = (UINT32)((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)date->ControlData.ControlPtr)+i))->QuestionId;
        UINTN   Size = (UINTN)((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)date->ControlData.ControlPtr)+i))->Width;
        UINT16  MinValue = ((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)date->ControlData.ControlPtr)+i))->Minimum;               
        UINT16  MaxValue = ((EFI_IFR_NUMERIC*)(((EFI_IFR_NUMERIC*)date->ControlData.ControlPtr)+i))->Maximum;   
    
        Buffer = EfiLibAllocateZeroPool( (Size <2)? 2:Size );           

        VarGetValue( date->ControlData.ControlVariable, 
                Offset , //squence Hour Minute Second
                Size, Buffer );

//LENOVO_D20101227_RTC >>
#if defined WakeUp_SUPPORT && WakeUp_SUPPORT == 1
{
    if(i == 2){

        if(Tm.Month == 4 || Tm.Month == 6 || Tm.Month == 9|| Tm.Month == 11){
             MaxValue = 30;   
        }else MaxValue = 31;  
           
        if(Tm.Month == 2){
             if (IsLeapYear(Tm.Year)) MaxValue = 29; else MaxValue = 28;
        }
   
    }
        if(*Buffer < MinValue)*Buffer = MinValue;
        if(*Buffer > MaxValue)*Buffer = MaxValue;
        VarSetValue( date->ControlData.ControlVariable, 
                        Offset  , //squence Hour Minute Second 
                        Size, (VOID*)Buffer );
}
#endif //WakeUp_SUPPORT
//LENOVO_D20101227_RTC <<

        // check that value is in range
    if(*Buffer < MinValue || *Buffer > MaxValue)
    {
            // try to use the default
        if(date->ControlData.ControlDataWidth != 0)
        {
            VarGetDefaults( date->ControlData.ControlVariable, 
                    Offset , //squence Hour Minute Second
                    Size, Buffer );
        }
    }

    if(*Buffer < MinValue )
        *Buffer = MinValue;//revert to minimum value 

    if(*Buffer > MaxValue )
        *Buffer = MaxValue;//revert to maximum value 


    switch ( i )
    {
        case 0:
            Tm.Year = (UINT16)*Buffer;
            break;

        case 1:
            Tm.Month = (UINT8)*Buffer;
            break;

        case 2:
            Tm.Day = (UINT8)*Buffer;
            break;

        default:
            break;
    }

    MemFreePointer( (VOID **)&Buffer );
  }
#endif
//LEM_D20110627_UEFI2.1 >>
}
    //gRT->GetTime(&Tm,NULL);
    //UefiGetTime(&date->ControlData, &Tm);
    
    // check conditional ptr if necessary

    if ( date->ControlData.ControlConditionalPtr != 0x0 )
    {
        switch( CheckControlCondition( &date->ControlData ) )
        {
            case COND_NONE:
                break;
            case COND_GRAYOUT:
                Status = EFI_WARN_WRITE_FAILURE;
                ColorDate = ColorLabelDate = CONTROL_GRAYOUT_COLOR;
                break;
            default:
                return EFI_UNSUPPORTED;
                break;
        }
    }

    NScolor = date->BGColor | ColorDate;
    SColor = date->SelBGColor | date->SelFGColor;

    // label
    t = HiiGetString( date->ControlData.ControlHandle, UefiGetPromptField(date->ControlData.ControlPtr));
    // boundary overflow  check
#if TSE_MULTILINE_CONTROLS
    if(date->Height>1)
    {
        DrawMultiLineStringWithAttribute( date->Left , date->Top, 
                (UINTN)(date->LabelMargin - date->Left ),(UINTN) date->Height,
                t, date->BGColor | ColorLabelDate );
    }
    else
#endif
    {
        if ( (TestPrintLength(t) / (NG_SIZE)) > (UINTN)(date->LabelMargin - date->Left  )/*21*/ )
                t[date->LabelMargin - date->Left ] = L'\0';
    
        DrawStringWithAttribute( date->Left , date->Top, (CHAR16*)t, 
                date->BGColor | ColorLabelDate );
    }
    MemFreePointer ((VOID **)&t);

//-    if(date->ControlData.ControlPageID == 0x03)
#if defined MainPage_SUPPORT && MainPage_SUPPORT == 1
    pageInfo = (PAGE_INFO *)((UINTN)gApplicationData + gPages->PageList[date->ControlData.ControlPageID]);	if(pageInfo->PageFormID == SYSTEM_DATE_TIME_FORM_ID)
    {
#endif  //#if defined MainPage_SUPPORT && MainPage_SUPPORT == 1 

    day = _DateGetWeekDay( &Tm );

    t = HiiGetString( gHiiHandle, (bShowDay)? DayNames1[day]:STRING_TOKEN(STR_EMPTY_STRING));
    
    nIndex = TestPrintLength(t) / (NG_SIZE);
    nDateLen = TestPrintLength(t) / (NG_SIZE);
    nEFIDateLen = EfiStrLen(t);
    
    if ( t != NULL )
    {
        SPrint( text, sizeof(text), L"[%s ", t );
        text[nEFIDateLen + 1] = L' ';
        i = (bShowDay)? (nEFIDateLen + 2):(nEFIDateLen + 1);

        if ((dateFormat == DATE_STYLE_MMDDYYYY) || (dateFormat == DATE_STYLE_DDMMYYYY))
            EfiStrCpy(text+(i),L"XX/XX/XXXX]");
        else
            EfiStrCpy(text+(i),L"XXXX/XX/XX]");
    }
    MemFreePointer( (VOID **)&t );
    i = (bShowDay)? (nDateLen + 2):(nDateLen + 1) ; //(StyleShowDay()==TRUE)?2:1;

#if defined MainPage_SUPPORT && MainPage_SUPPORT == 1
    }else {
        EfiStrCpy(text,L"[XX/XX/XXXX]");
        i = 1;
    }
#endif	//#if defined MainPage_SUPPORT && MainPage_SUPPORT == 1 

    DrawStringWithAttribute( MarginLeft/*date->Left + date->LabelMargin*/ , date->Top, (CHAR16*)text, 
            date->BGColor | ColorDate );

    nIndex = i;

    if ((dateFormat == DATE_STYLE_MMDDYYYY)||(dateFormat == DATE_STYLE_DDMMYYYY))
    {   
    DrawStringWithAttribute( MarginLeft/*date->Left + date->LabelMargin*/ + nIndex , date->Top, 
    ( (date->Sel==0) && (date->ControlActive == TRUE ) ) ? DateTempNum :StrZeroPad((dateFormat == DATE_STYLE_MMDDYYYY)?Tm.Month:Tm.Day,txt), 
            (UINT8)((((date->Sel == 0) && (date->ControlFocus)) ? 
                     SColor/*date->SelBGColor | date->SelFGColor*/ : 
                     NScolor/*date->BGColor | ColorDate*/ )) );

    nIndex+=3;
    DrawStringWithAttribute( MarginLeft/*date->Left + date->LabelMargin*/ + nIndex , date->Top, 
    ( (date->Sel==1) && (date->ControlActive == TRUE ) ) ? DateTempNum :StrZeroPad((dateFormat == DATE_STYLE_MMDDYYYY)?Tm.Day:Tm.Month,txt), 
            (UINT8)( (((date->Sel == 1) && (date->ControlFocus)) ? 
                      SColor/*date->SelBGColor | date->SelFGColor*/ :
                      NScolor/*date->BGColor | ColorDate*/ )) );

    nIndex+=3;
    DrawStringWithAttribute( MarginLeft/*date->Left + date->LabelMargin*/ + nIndex , date->Top, 
        ( (date->Sel==2) && (date->ControlActive == TRUE ) ) ? DateTempNum :StrZeroPad( Tm.Year,txt), 
            (UINT8)( (((date->Sel == 2) && (date->ControlFocus)) ? 
                      SColor/*date->SelBGColor | date->SelFGColor*/ :
                      NScolor/*date->BGColor | ColorDate*/ )) );
    }
    else 
    {
    DrawStringWithAttribute( MarginLeft/*date->Left + date->LabelMargin*/ + nIndex , date->Top, 
    ( (date->Sel==0) && (date->ControlActive == TRUE ) ) ? DateTempNum :StrZeroPad( Tm.Year,txt), 
            (UINT8)( (((date->Sel == 0) && (date->ControlFocus)) ? 
                      SColor/*date->SelBGColor | date->SelFGColor*/ :
                      NScolor/*date->BGColor | ColorDate*/ )) );

    nIndex+=5;
    DrawStringWithAttribute( MarginLeft/*date->Left + date->LabelMargin*/ + nIndex , date->Top, 
    ( (date->Sel==1) && (date->ControlActive == TRUE ) ) ? DateTempNum :StrZeroPad((dateFormat == DATE_STYLE_YYYYDDMM)?Tm.Day:Tm.Month,txt), 
            (UINT8)( (((date->Sel == 1) && (date->ControlFocus)) ? 
                      SColor/*date->SelBGColor | date->SelFGColor*/ :
                      NScolor/*date->BGColor | ColorDate*/ )) );

    nIndex+=3;
    DrawStringWithAttribute( MarginLeft/*date->Left + date->LabelMargin*/ + nIndex , date->Top, 
    ( (date->Sel==2) && (date->ControlActive == TRUE ) ) ? DateTempNum :StrZeroPad((dateFormat == DATE_STYLE_YYYYDDMM)?Tm.Month:Tm.Day,txt), 
            (UINT8)((((date->Sel == 2) && (date->ControlFocus)) ? 
                     SColor/*date->SelBGColor | date->SelFGColor*/ : 
                     NScolor/*date->BGColor | ColorDate*/ )) );
    }

    FlushLines(date->Top, date->Top);
    return Status;

}


EFI_STATUS _LemDateHandleActionKeyMouse(DATE_DATA *date,  ACTION_DATA *Data)
{
    CONTROL_ACTION Action;
    EFI_STATUS Status = EFI_UNSUPPORTED;
    EFI_TIME Tm;
    AMI_EFI_KEY_DATA key = Data->Input.Data.AmiKey;
    UINTN dateFormat = StyleGetDateFormat() ;

    if(date->ControlData.ControlFlags.ControlReadOnly)
        return EFI_UNSUPPORTED;

    //Get time
    //gRT->GetTime( &Tm, NULL );
    UefiGetTime(&date->ControlData, &Tm);

    //Get mapping
    if(Data->Input.Type == ACTION_TYPE_KEY)
    {
      Action = MapControlKeysHook(key);
    }
    else if(Data->Input.Type == ACTION_TYPE_MOUSE)
    {
        if(ControlActionSelect == MapControlMouseActionHook(&Data->Input.Data.MouseInfo))
        {
            if( date->Top == (Data->Input.Data.MouseInfo.Top) )
            {
                Action = ControlActionSelect;       
            }
        }
    }

    switch(Action)
    {
        case ControlActionNextLeft:
//LEM_D20101208_TimeDate_016 -- #if SETUP_STYLE_AWARD
        if ( date->ControlActive )
            _DateUpdateEntry(date);

        if ( date->Sel == 0 )
            date->Sel = 2;
        else
            date->Sel--;

        Status = EFI_SUCCESS;
        break;
//LEM_D20101208_TimeDate_016 --#endif

        case ControlActionNextRight:
        if ( date->ControlActive )
            _DateUpdateEntry(date);

//LEM_D20101208_TimeDate_016 --#if SETUP_STYLE_AWARD
        if ( date->Sel == 2 )
            date->Sel = 0;
        else
            date->Sel++;

        Status = EFI_SUCCESS;
//LEM_D20101208_TimeDate_016 --#endif
        break;

        case ControlActionNextUp:
        case ControlActionNextDown:
            if ( date->ControlActive )
                _DateUpdateEntry(date);
        break;

        case ControlActionAbort:
        if ( date->ControlActive )
        {
                    date->ControlActive = FALSE;
            Status = EFI_SUCCESS;
        }
        break;

        case ControlActionSelect:
        _DateUpdateEntry(date);
// for EZPORT: expressely to go to next entry in date control after hitting enter
//LEM_D20101208_TimeDate_016 --#if SETUP_STYLE_AWARD
            if ( date->Sel == 2 )
                date->Sel = 0;
            else
                date->Sel++;

            Status = EFI_SUCCESS;
        break;
//LEM_D20101208_TimeDate_016 --#endif

        case ControlActionNextSelection:
        if ( date->ControlActive )
            _DateUpdateEntry(date);

        if ( date->Sel == 2 )
            date->Sel = 0;
        else
            date->Sel++;

        Status = EFI_SUCCESS;
        break;

    case ControlActionPrevSelection:
        if ( date->ControlActive )
            _DateUpdateEntry(date);

        if ( date->Sel == 0 )
            date->Sel = 2;
        else
            date->Sel--;

            Status = EFI_SUCCESS;
        break;

        case ControlActionDecreament:

        
        if(date->ControlActive)
        {
             _DateUpdateEntry(date);
        }

//LENOVO_D20101227_RTC >>
#if defined WakeUp_SUPPORT && WakeUp_SUPPORT == 1
#if defined MainPage_SUPPORT && MainPage_SUPPORT == 1
//-    if(date->ControlData.ControlPageID == 0x03){
    pageInfo = (PAGE_INFO *)((UINTN)gApplicationData + gPages->PageList[date->ControlData.ControlPageID]);	if(pageInfo->PageFormID == SYSTEM_DATE_TIME_FORM_ID){
        _DateDecrease( date );
        date->ControlActive = TRUE;
    }
    else 
        _RTCDateDecrease( date );
#endif  //#if defined MainPage_SUPPORT && MainPage_SUPPORT == 1 
#endif //WakeUp_SUPPORT
//LENOVO_D20101227_RTC <<

        Status = EFI_SUCCESS;
        break;


        case ControlActionIncreament:
    
        if(date->ControlActive)
        {
            _DateUpdateEntry(date);
        }

//LENOVO_D20101227_RTC >>
#if defined WakeUp_SUPPORT && WakeUp_SUPPORT == 1
#if defined MainPage_SUPPORT && MainPage_SUPPORT == 1 
//-    if(date->ControlData.ControlPageID == 0x03){
    pageInfo = (PAGE_INFO *)((UINTN)gApplicationData + gPages->PageList[date->ControlData.ControlPageID]);	if(pageInfo->PageFormID == SYSTEM_DATE_TIME_FORM_ID){
        _DateIncrease( date );
        date->ControlActive = TRUE;
    }
        else //WakeUp_SUPPORT
        _RTCDateIncrease( date );
#endif  //#if defined MainPage_SUPPORT && MainPage_SUPPORT == 1 
#endif //WakeUp_SUPPORT
//LENOVO_D20101227_RTC <<

        Status = EFI_SUCCESS;
        break;

        case ControlActionNumeric:
                if( !(date->ControlActive) )
        {
                    MemSet(DateTempNum, 10, 0x0);
            date->ControlActive = TRUE;
            switch(date->Sel)
            {
                case 0:
                    if((dateFormat == DATE_STYLE_YYYYDDMM) || (dateFormat == DATE_STYLE_YYYYMMDD))
                        SPrint(DateTempNum,sizeof(DateTempNum),L"%d",Tm.Year ); 
                    else if(dateFormat == DATE_STYLE_DDMMYYYY)
                        SPrint(DateTempNum,sizeof(DateTempNum),L"%d",Tm.Day);   
                    else
                        SPrint(DateTempNum,sizeof(DateTempNum),L"%d",Tm.Month);         
                    break;
                case 1:
                    if((dateFormat == DATE_STYLE_DDMMYYYY) || (dateFormat == DATE_STYLE_YYYYMMDD))
                        SPrint(DateTempNum,sizeof(DateTempNum),L"%d",Tm.Month);         
                    else
                        SPrint(DateTempNum,sizeof(DateTempNum),L"%d",Tm.Day);           
                    break;
                case 2:
                    if(dateFormat == DATE_STYLE_YYYYDDMM)
                        SPrint(DateTempNum,sizeof(DateTempNum),L"%d",Tm.Month); 
                    else if(dateFormat == DATE_STYLE_YYYYMMDD)
                        SPrint(DateTempNum,sizeof(DateTempNum),L"%d",Tm.Day);   
                    else
                        SPrint(DateTempNum,sizeof(DateTempNum),L"%d",Tm.Year );         
                    break;
            }
        }

        if(EfiStrLen(DateTempNum)>1)
            DateTempNum[0] =DateTempNum[1];

        if(date->Sel == 2)
        {
            DateTempNum[1] =DateTempNum[2];
            DateTempNum[2] =DateTempNum[3];
            DateTempNum[3] = key.Key.UnicodeChar;
        }else
            DateTempNum[1] = key.Key.UnicodeChar;

        Status = gDate.Draw(date);
            break;

        default:
            if ( date->ControlActive )
                _DateUpdateEntry(date);
            break;
    }

    _DateUpdateHelp( date );
    return Status;
}

/**
    Function to handle the date actions.

    @param date ACTION_DATA *Data

    @retval status

**/

EFI_STATUS LemDateHandleAction( DATE_DATA *date, ACTION_DATA *Data)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;

    if ( Data->Input.Type == ACTION_TYPE_TIMER )
    {
        if(date->ControlActive)
            return Status;

        if (0 == date->ControlData.ControlFlags.ControlRefresh)         //If control not has refresh no need of proceeding
            return Status;

        if(IsActiveControlPresent(gApp->PageList[gApp->CurrentPage]))
            return Status;

        if ( --(date->Interval) == 0 )
        {
            // initialize the interval
            date->Interval = (UINT8)(date->ControlData.ControlFlags.ControlRefresh);
            return UefiRefershQuestionValueNvRAM(&(date->ControlData));
        }
        else
            return Status;
    }

    if ( ! date->ControlFocus )
        return Status;

    if (( Data->Input.Type == ACTION_TYPE_KEY )||(Data->Input.Type == ACTION_TYPE_MOUSE))
        return _LemDateHandleActionKeyMouse(date, Data);

    return Status;
}


//gDate redirection
VOID
gDateredirection(VOID)
{
    gDate.Draw = (OBJECT_METHOD_DRAW)LemDateDraw;
    gDate.HandleAction = (OBJECT_METHOD_HANDLE_ACTION)LemDateHandleAction;
    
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
