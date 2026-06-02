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
#include <AmiLib.h>
#include <Library/DebugLib.h>
#include <Library/TimerLib.h>
#include <Library/LnvBeepLib.h>

/**
    Initiates generation of the sound corresponding
    to the passed in musical note/octave pair using legacy PC/AT speaker.

        
    @param UINT8 note   - A note to play
    @param UINT8 octave - An octave for the note.

         
    @retval VOID

**/
VOID LemBeepOn(UINT8 note, UINT8 octave)
{
    // beep tones
#define note(x) ((119318200+(x)/2)/(x))
    UINT16 tones[8]={note(26163),note(29366),note(32963),note(34923),note(39200),note(44000),note(49388),note(26163*2)};
    UINT16 Frequency=tones[(note%8)];
    
    if (octave-1>=0) Frequency>>=octave-1;
    else             Frequency<<=1-octave;
    
    LEM_DEBUG ((DEBUG_VERBOSE, "[LEM] LemBeepOn \n"));
    
    //set up channel 1 (used for delays)
    IoWrite8(0x43,0x54);
    IoWrite8(0x41,0x12);
    //set up channel 2 (used by speaker)
    IoWrite8(0x43,0xb6);
    IoWrite8(0x42,(UINT8)Frequency);
    IoWrite8(0x42,(UINT8)(Frequency>>8));
    //turn the speaker on
    IoWrite8(0x61,IoRead8(0x61)|3);
}

/**
    Stop the sound made by the legacy PC/AT speaker through LnvBeepOn Function.
    
    @param VOID
    
    @retval VOID

**/
VOID LemBeepOff()
{
    IoWrite8(0x61,IoRead8(0x61)&0xfc);
}

/**
    Delay with the microseconds users' want to.(Especially for LemBeep)
    
    @param PeiServices   Not used.
    @param Microseconds  The number of microseconds that used to delay.
    
    @retval VOID
**/
VOID LemBeepDelay(VOID **PeiServices, UINT32 Microseconds)
{
    MicroSecondDelay (Microseconds);
    //UINT64 DelayCount;
    //for (DelayCount = 0; DelayCount <= 10*Microseconds; DelayCount++);
    return;
}

/**
    Generates sound of the specified duration corresponding
    to the passed in musical note/octave pair using legacy PC/AT speaker.
    Control flow:
    BeepOn
    Delay
    BeepOff

        
    @param PeiServices  Pointer to the PEI Boot Services table.
    @param note         A note to play.
    @param octave       An octave for the note.
    @param duration     Sound duration in microseconds.

         
    @retval VOID

**/
VOID LemBeep(VOID *PeiServices, UINT8 note, UINT8 octave, UINT32 duration)
{
    LemBeepOn(note,octave);
    LemBeepDelay(PeiServices, duration);
    LemBeepOff();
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
