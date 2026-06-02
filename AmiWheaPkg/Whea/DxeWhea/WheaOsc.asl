//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**        5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093      **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************;
//**********************************************************************;
// $Header: /Alaska/SOURCE/Modules/Whea/WheaOsc.asl 8     7/16/13 7:05a Niranjanin $
//
// $Revision: 8 $
//
// $Date: 7/16/13 7:05a $
//**********************************************************************;
// Revision HistoryS
// ----------------
// $Log: /Alaska/SOURCE/Modules/Whea/WheaOsc.asl $
// 
// 8     7/16/13 7:05a Niranjanin
// [TAG]  		EIP118816
// [Category]  	Improvement
// [Description]  	Support APEI GUID
// [Files]  		WheaCore.sdl
// WheaOsc.asl
// 
// 7     11/30/12 12:02a Niranjanin
// [TAG]  		EIP96691
// [Category]  	Improvement
// [Description]  	Whea Enhancements for label 08
// [Files]  		WheaBoard.sdl,WheaProtocol.cif,WheaProtcol.h,WheaInclude.cif
// ,WheaInclude.h,Whea.h,Whea.cif,WheaCore.sdl,WheaEinj.h,WheaErrorLib.h,W
// heaErst.c,WheaHest.c,WheaHest.h,WheaInit.c,WheaInit.h,WheaOsc.asl
// 
// 6     1/17/12 4:11p Archanaj
// [TAG]  		EIP72732
// [Category]  	Spec Update
// [Severity]  	Normal
// [Description]  	ME-BIOS I/F Spec v1.2.1: Implement alternate _OSC
// control method for detecting PRAD support.
// [Files]  		ACPI.sdl, ME.asl, MEPlatform.sdl, AmiBoardInfo.mak,
// WheaCore.sdl, WheaOsc.asl.
// 
// 5     5/10/11 2:09a Manishj
// [TAG]  		EIP54379 
// [Category]  	Bug Fix
// [Severity]  	Minor
// [Symptom]  	ASL _OSC Method in WHEA
// [RootCause]  	Return type mismatch - found Integer, expected Buffer.
// [Solution]  	Return type for _OSC in WheaOsc.asl is set to Buffer
// instead of integer even when Whea is not supported. 
// [Files]  		WheaOsc.asl
// 
// 3     6/08/09 12:05p Hari
// Updated AMI copyright Infomation
// 
// 2     6/03/09 12:07p Hari
// Updated AMI function headers and file headers.
// 
// 1     8/19/08 3:42p Niranjanin
// 
// 1     7/04/07 5:24a Davidhsieh
// 1.Update for WHEA Platform Design Guide 1.0
// 
// 
//**********************************************************************/;

//<AMI_FHDR_START>
//---------------------------------------------------------------------------
//
// Name:  WheaOsc.asl
//
// Description:
//  WheaOsc ASL file.This file contains code that checks if WHEA is supported by OS.
//
//---------------------------------------------------------------------------
//<AMI_FHDR_END>
Method(\_SB._OSC,4) {

    
      CreateDWordField(Arg3,0,CDW1)
      If(Lgreater (Arg2,1) ) {
        CreateDWordField(Arg3,4,CDW2)
      }
      
      If(LEqual(Arg0, ToUUID("ed855e0c-6c90-47bf-a62a-26de0fc5ad5c")))
          {
          CreateDWordField(Arg3,8,CDW3)
           If(WHEA)
          {
          If(And(CDW2, 0x01))    {
           //OS supports WHEA , add platform specific code here 
          }
          Return(Arg3)
          }
      }

        //
        //Check for APEI guid
        //

        If(LEqual(Arg0, ToUUID("0811B06E-4A27-44F9-8D60-3CBBC22E7B48")))
          {
           If(WHEA)
	    {
            If(And(CDW2,0x10)) {
                 //Os is requesting APEI support,add platform specific code here
           } 
            Return(Arg3)
            }
         } //If Lequal APEI

         Or(CDW1, 0x4, CDW1)    // Unrecognized UUID
         Return(Arg3)
    
        }

//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**        5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093      **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//