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
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************


//******************************************************************************
// SHA256C.C															      //
//																		      //
//     Copyright (C) 2005-2008 Lenovo Corporation						      //
//     This program contains proprietary and confidential information	      //
//     Licensed Material - Program Property of Lenovo					      //
//						   All Rights Reserved							      //
//																		      //
//     Description:  This is the sample code for SHA256 implememt.		      //
//                   This is a sasy-understanding version which simply	      //
//					 follow the FIPS PUB 180-2 steps.					      //
//					 This is also the version for release to NDA Partner      //
//******************************************************************************
//	   Version: 0.01													  	  //
//	   Date:	2008.10.22												      //
//	   Coder:	Alex Ma													      //
//****************************************************************************//

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <AmiLib.h>
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#define memcpy  MemCpy
#define BYTE  unsigned char
#define WORD  unsigned short
#define DWORD unsigned long int

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
//Follow is the common function used or defined by FIPS PUB 180-2             //

//"Right Shift" operation: SHR(x,n) = x>>n, defined in Chapter 3.2
#define  SHR(x,n) ((x & 0xFFFFFFFF) >> n)
//"Rotate Right" operation: Defined in Chapter 3.2
#define ROTR(x,n) (SHR(x,n) | (x << (32 - n)))
//Six SHA256 special functions:
//No.1, Ch(x,y,z) Defined in Chapter 4.1.2
#define Ch(x,y,z) (z ^ (x & (y ^ z)))
//No.2, Maj(x,y,z) Defined in Chapter 4.1.2
#define Maj(x,y,z) ((x & y) | (z & (x | y)))
//No.3, SUM_0(x) Defined in Chapter 4.1.2
#define SUM_0(x) (ROTR(x, 2) ^ ROTR(x,13) ^ ROTR(x,22))
//No.4, SUM_1(x) Defined in Chapter 4.1.2
#define SUM_1(x) (ROTR(x, 6) ^ ROTR(x,11) ^ ROTR(x,25))
//No.5, sum_0(x) Defined in Chapter 4.1.2
#define SUM_3(x) (ROTR(x, 7) ^ ROTR(x,18) ^  SHR(x, 3))
//No.6, sum_1(x) Defined in Chapter 4.1.2
#define SUM_4(x) (ROTR(x,17) ^ ROTR(x,19) ^  SHR(x,10))

//SHA256 Hash computation define
//{W[t]}16<=t<=63, Defined in Chapter 6.2.2 Step 1
#define RW(t)                                   \
(                                               \
    W[t] = SUM_4(W[t -  2]) + W[t -  7] +       \
           SUM_3(W[t - 15]) + W[t - 16]         \
)
//Processing function, Defined in Chapter 6.2.2 Step 3
#define Process(a,b,c,d,e,f,g,h,x,K)            \
{                                               \
    T1 = h + SUM_1(e) + Ch(e,f,g) + K + x;      \
    T2 = SUM_0(a) + Maj(a,b,c);                 \
	h = g; g = f; f = e;						\
    e = d + T1;									\
	d = c; c = b; b = a;						\
	a = T1 + T2;								\
}
//Format the message from 8bit(BYTE) style to 32bit(DWORD) style
#define Format_DWORD(n,b,i)                     \
{                                               \
    (n) = ( (DWORD) (b)[(i)    ] << 24 )       \
        | ( (DWORD) (b)[(i) + 1] << 16 )       \
        | ( (DWORD) (b)[(i) + 2] <<  8 )       \
        | ( (DWORD) (b)[(i) + 3]       );      \
}
//Format the message from 32bit(DWORD) style to 8bit(BYTE) style
#define Format_BYTE(n,b,i)                      \
{                                               \
    (b)[(i)    ] = (BYTE) ( (n) >> 24 );       \
    (b)[(i) + 1] = (BYTE) ( (n) >> 16 );       \
    (b)[(i) + 2] = (BYTE) ( (n) >>  8 );       \
    (b)[(i) + 3] = (BYTE) ( (n)       );       \
}

//**********************General Length define*********************************//
#define	Block_Length	64

//*********************Common SHA256 Constant*********************************//
#define	H0_0 0x6A09E667
#define	H0_1 0xBB67AE85
#define	H0_2 0x3C6EF372
#define	H0_3 0xA54FF53A
#define	H0_4 0x510E527F
#define	H0_5 0x9B05688C
#define	H0_6 0x1F83D9AB
#define	H0_7 0x5BE0CD19
//************************Structure Define************************************//
typedef struct
{
    DWORD	H_Value[8];
    BYTE	Padding_Buffer[64];
}
SHA_Work_area;
//***********************static Value define**********************************//
static BYTE Padding_Value[64] =
{
 0x80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
static	DWORD	SHA256_Constants[64] =
{
    0x428A2F98, 0x71374491, 0xB5C0FBCF, 0xE9B5DBA5, 0x3956C25B, 0x59F111F1, 0x923F82A4, 0xAB1C5ED5,   
    0xD807AA98, 0x12835B01, 0x243185BE, 0x550C7DC3, 0x72BE5D74, 0x80DEB1FE, 0x9BDC06A7, 0xC19BF174,   
    0xE49B69C1, 0xEFBE4786, 0x0FC19DC6, 0x240CA1CC, 0x2DE92C6F, 0x4A7484AA, 0x5CB0A9DC, 0x76F988DA,
	0x983E5152, 0xA831C66D, 0xB00327C8, 0xBF597FC7, 0xC6E00BF3, 0xD5A79147, 0x06CA6351, 0x14292967,
    0x27B70A85, 0x2E1B2138, 0x4D2C6DFC, 0x53380D13, 0x650A7354, 0x766A0ABB, 0x81C2C92E, 0x92722C85,
    0xA2BFE8A1, 0xA81A664B, 0xC24B8B70, 0xC76C51A3, 0xD192E819, 0xD6990624, 0xF40E3585, 0x106AA070,
    0x19A4C116, 0x1E376C08, 0x2748774C, 0x34B0BCB5, 0x391C0CB3, 0x4ED8AA4A, 0x5B9CCA4F, 0x682E6FF3,
    0x748F82EE, 0x78A5636F, 0x84C87814, 0x8CC70208, 0x90BEFFFA, 0xA4506CEB, 0xBEF9A3F7, 0xC67178F2,
};
//******************Follow is rutine declare**********************************//
void Initial_Variable( SHA_Work_area *WorkArea );
void SHA256_process( SHA_Work_area *WorkArea, BYTE P_Byte_Data[64] );
void Generate_Result( SHA_Work_area *WorkArea, BYTE digest[32] );
void SHA256_Main ( SHA_Work_area *WorkArea, BYTE *M_Input, DWORD Total_length, BYTE digest[32] );

//**Starting..................................................................//
//******************All rutins start from here*******************//

//----------------------------------------------------------------------------//

/**
    Procedure:   Initial_Variable
    Description: Initial the H Value    
     
    @param SHA_Work_area *WorkArea - A Pointer which point to a SHA_WorkArea structure

    @retval void

**/
void Initial_Variable( SHA_Work_area *WorkArea )
{
    WorkArea->H_Value[0] = H0_0;
    WorkArea->H_Value[1] = H0_1;
    WorkArea->H_Value[2] = H0_2;
    WorkArea->H_Value[3] = H0_3;
    WorkArea->H_Value[4] = H0_4;
    WorkArea->H_Value[5] = H0_5;
    WorkArea->H_Value[6] = H0_6;
    WorkArea->H_Value[7] = H0_7;
}


/**
    Procedure:   SHA256_process
    Description: FIPS PUB 180-2 Chapter 6.2   
     
    @param SHA_Work_area *WorkArea - A Pointer which point to a SHA_WorkArea structure
    @param BYTE P_Byte_Data[64] - A Pointer which point a 64 bytes array

    @retval void

**/
void SHA256_process( SHA_Work_area *WorkArea, BYTE P_Byte_Data[64] )
{
    DWORD T1, T2, W[64];
    DWORD A, B, C, D, E, F, G, H;
	BYTE	i;
//Chapter 6.2.2, Step 1, Prepare the message schedule,{W[t]},0<=t<=15;
    Format_DWORD( W[0],  P_Byte_Data,  0 );
    Format_DWORD( W[1],  P_Byte_Data,  4 );
    Format_DWORD( W[2],  P_Byte_Data,  8 );
    Format_DWORD( W[3],  P_Byte_Data, 12 );
    Format_DWORD( W[4],  P_Byte_Data, 16 );
    Format_DWORD( W[5],  P_Byte_Data, 20 );
    Format_DWORD( W[6],  P_Byte_Data, 24 );
    Format_DWORD( W[7],  P_Byte_Data, 28 );
    Format_DWORD( W[8],  P_Byte_Data, 32 );
    Format_DWORD( W[9],  P_Byte_Data, 36 );
    Format_DWORD( W[10], P_Byte_Data, 40 );
    Format_DWORD( W[11], P_Byte_Data, 44 );
    Format_DWORD( W[12], P_Byte_Data, 48 );
    Format_DWORD( W[13], P_Byte_Data, 52 );
    Format_DWORD( W[14], P_Byte_Data, 56 );
    Format_DWORD( W[15], P_Byte_Data, 60 );

//Chapter 6.2.2, Step 2,Initialize the eight working varialbles,
    A = WorkArea->H_Value[0];
    B = WorkArea->H_Value[1];
    C = WorkArea->H_Value[2];
    D = WorkArea->H_Value[3];
    E = WorkArea->H_Value[4];
    F = WorkArea->H_Value[5];
    G = WorkArea->H_Value[6];
    H = WorkArea->H_Value[7];

//Chapter 6.2.2, Step 3,For t=0 to 63:
for ( i = 0; i < 16; i++ )
{
	Process( A, B, C, D, E, F, G, H, W[i], SHA256_Constants[i] );
}
for ( i = 16; i < 64; i++ )
{	
	Process( A, B, C, D, E, F, G, H, RW(i), SHA256_Constants[i] );
}
    WorkArea->H_Value[0] += A;
    WorkArea->H_Value[1] += B;
    WorkArea->H_Value[2] += C;
    WorkArea->H_Value[3] += D;
    WorkArea->H_Value[4] += E;
    WorkArea->H_Value[5] += F;
    WorkArea->H_Value[6] += G;
    WorkArea->H_Value[7] += H;
}





/**
    Procedure:   Generate_Result
    Description: Format the hash result and saved to the array  
     
    @param SHA_Work_area *WorkArea - A Pointer which point to a SHA_WorkArea structure
    @param BYTE digest[32] - 32 bytes array for save the hash result

    @retval void

**/
void Generate_Result( SHA_Work_area *WorkArea, BYTE digest[32] )
{
    Format_BYTE( WorkArea->H_Value[0], digest,  0 );
    Format_BYTE( WorkArea->H_Value[1], digest,  4 );
    Format_BYTE( WorkArea->H_Value[2], digest,  8 );
    Format_BYTE( WorkArea->H_Value[3], digest, 12 );
    Format_BYTE( WorkArea->H_Value[4], digest, 16 );
    Format_BYTE( WorkArea->H_Value[5], digest, 20 );
    Format_BYTE( WorkArea->H_Value[6], digest, 24 );
    Format_BYTE( WorkArea->H_Value[7], digest, 28 );
}


/**
    Procedure:   SHA256_Main
    Description: Format the hash result and saved to the array
    Note:   My rutine require Total_length < 1FFF,FFF
     
    @param SHA_Work_area *WorkArea - A Pointer which point to a SHA_WorkArea structure
    @param BYTE *M_Input - A Pointer which point to the original data
    @param DWORD Total_length - The Length of the priginal data     
    @param BYTE digest[32] - 32 bytes array for save the hash result    

    @retval void

**/
void SHA256_Main ( SHA_Work_area *WorkArea, BYTE *M_Input, DWORD Total_length, BYTE digest[32] )
{
	//Pre-define
	DWORD	Left_Length,Hashed_Length,Bit_Count;
	BYTE	Padding_Request,Padding_Length;
	BYTE	msg_length[4];
	//Initial Variables
	Left_Length = Total_length;
	Bit_Count = Total_length << 3;
	Padding_Request = 1; //Default require Padding
	Hashed_Length = 0;
	//Process the Length
	Format_BYTE(Bit_Count,msg_length,0);
	//Every thing start from here.
	Initial_Variable(WorkArea);
	while (Left_Length >= 64)
	{
		SHA256_process( WorkArea, M_Input+Hashed_Length );				
        Left_Length -= 64;
        Hashed_Length  += 64;
	} 
	if (Left_Length > 0) //Still have left value !
	{
		memcpy( (void *) WorkArea->Padding_Buffer,M_Input+Hashed_Length,Left_Length );
		Padding_Length = (BYTE)(64 - Left_Length);
		memcpy( (void *)(WorkArea->Padding_Buffer+Left_Length),Padding_Value,Padding_Length );
		Padding_Request = 0; //Clear the Padding request since we have Padding 80 at here.
		if (Left_Length < 56) //Left == 1~55
		{
		WorkArea->Padding_Buffer[60] = msg_length[0];
		WorkArea->Padding_Buffer[61] = msg_length[1];
		WorkArea->Padding_Buffer[62] = msg_length[2];
		WorkArea->Padding_Buffer[63] = msg_length[3];
		SHA256_process( WorkArea, WorkArea->Padding_Buffer );
		}
		else	//Left == 56~63
		{
		SHA256_process( WorkArea, WorkArea->Padding_Buffer );
		Left_Length = 0; //In this case, The Length can not set in this 512bit...
						 //So, Set Left_Length to 0 for require a final SHA256_process.
		}
	}
	if (Left_Length == 0)//No Left Now!
	{
		memcpy( (void *) WorkArea->Padding_Buffer,Padding_Value, Block_Length );
		WorkArea->Padding_Buffer[60] = msg_length[0];
		WorkArea->Padding_Buffer[61] = msg_length[1];
		WorkArea->Padding_Buffer[62] = msg_length[2];
		WorkArea->Padding_Buffer[63] = msg_length[3];
		if (Padding_Request == 0) //Means 80 have Padded on belove!
		{
			WorkArea->Padding_Buffer[0] = 0;
		}									
		SHA256_process( WorkArea, WorkArea->Padding_Buffer );
	}
	Generate_Result( WorkArea,digest );
}
