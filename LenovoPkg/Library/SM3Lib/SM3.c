//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

//----------------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------------

#include <AmiLib.h>


#define T1 0x79CC4519
#define T2 0x7A879D8A
#define IVA 0x7380166f
#define IVB 0x4914b2b9
#define IVC 0x172442d7
#define IVD 0xda8a0600
#define IVE 0xa96f30bc
#define IVF 0x163138aa
#define IVG 0xe38dee4d
#define IVH 0xb0fb0e4e

/* Various logical functions */
#define p1(x)   (x^rotl32(x,15)^rotl32(x,23))
#define p0(x)   (x^rotl32(x,9)^rotl32(x,17))
#define ff0(a,b,c)   (a^b^c)
#define ff1(a,b,c)   ((a&b)|(a&c)|(b&c))
#define gg0(e,f,g)   (e^f^g)
#define gg1(e,f,g)   ((e&f)|((~e)&g))
#define rotl32(x,n)   (((x) << n) | ((x) >> (32 - n)))
#define rotr32(x,n)   (((x) >> n) | ((x) << (32 - n)))

//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)

typedef struct {
unsigned long   state[8];
unsigned long   length;
unsigned long   curlen;
unsigned char   buf[64];
} SM3_STATE;


#ifndef U8
typedef unsigned char U8;
#endif

#ifndef U16
typedef unsigned short U16;
#endif

#ifndef U32
typedef unsigned int  U32;
#endif

#ifndef S8
typedef  char S8;
#endif

#ifndef S16
typedef  short S16;
#endif

#ifndef S32
typedef  int  S32;
#endif

#ifndef BYTE
typedef unsigned char  BYTE;
#endif

#ifndef UINT16
typedef unsigned short UINT16;
#endif

#ifndef uint32
typedef unsigned long  uint32;
#endif

#ifndef uint16
typedef unsigned short uint16;
#endif

#ifndef uint8
typedef unsigned char  uint8;
#endif

#ifndef UINT8
typedef unsigned char  UINT8;
#endif

#ifndef UINT8
typedef unsigned char       UINT8;
#endif

#ifndef UINT32
typedef unsigned int        UINT32;
#endif

#ifndef INT32
typedef  int          INT32;
#endif


/*
BiToWj is used to do Ext from Bi to Wj.
*/
void BiToWj(unsigned long *Bi, unsigned long *Wj)
{
    int j;
    unsigned long temp1;
    for(j=0;j<=15;j++)
    {
        *Wj=*Bi;
        Wj++;
        Bi++;
    }
    for(j=16;j<=67;j++)
    {
        temp1=(*(Wj-16))^(*(Wj-9))^rotl32(*(Wj-3),15);
        *Wj=p1(temp1)^(rotl32(*(Wj-13),7))^(*(Wj-6));
        Wj++;
    }
}

/*
BiToWj is used to calculate Wj1 from Wj.
*/
void WjToWj1(unsigned long *Wj, unsigned long *Wj1)
{
    int j;
    for(j=0;j<=63;j++)
    {
      *Wj1=*Wj^(*(Wj+4));
      Wj++;
      Wj1++;
    }
}

void Vload(unsigned long *A, unsigned long *B, unsigned long *C, unsigned long *D, 
unsigned long *E, unsigned long *F, unsigned long *G, unsigned long *H, unsigned long *V)
{
    *V=*A^*V;
    *(V+1)=*B^(*(V+1));
    *(V+2)=*C^(*(V+2));
    *(V+3)=*D^(*(V+3));
    *(V+4)=*E^(*(V+4));
    *(V+5)=*F^(*(V+5));
    *(V+6)=*G^(*(V+6));
    *(V+7)=*H^(*(V+7));
}

#if 1
void reg_init(unsigned long *A, unsigned long *B, unsigned long *C, unsigned long *D, 
unsigned long *E, unsigned long *F, unsigned long *G, unsigned long *H, unsigned long *V)
{
    *A=*V;
    *B=*(V+1);
    *C=*(V+2);
    *D=*(V+3);
    *E=*(V+4);
    *F=*(V+5);
    *G=*(V+6);
    *H=*(V+7);
}
#endif

/*
CF is used to do CF function.
input: Wj, Wj1, V
output: next V
*/
void CF(unsigned long *Wj, unsigned long *Wj1, unsigned long *V)
{
    unsigned long SS1;
    unsigned long SS2;
    unsigned long TT1;
    unsigned long TT2;
    unsigned long A,B,C,D,E,F,G,H;
    unsigned long T=T1;
    unsigned long FF;
    unsigned long GG;
    int j;
    //reg init
    reg_init(&A,&B,&C,&D,&E,&F,&G,&H,&V[0]);
    for(j=0;j<=63;j++)
    {
        //SS1
        if(j==0)
          T=T1;
        else if(j==16)
          T=rotl32((unsigned long) T2,16);
        else
          T=rotl32(T,1);
        SS1=rotl32((rotl32(A,12)+E+T),7);
        //SS2
        SS2=SS1^rotl32(A,12);
        //TT1
        if(j<=15)
          FF=ff0(A,B,C);
        else
          FF=ff1(A,B,C);
        TT1=FF+D+SS2+*Wj1;
        Wj1++;
        //TT2
        if(j<=15)
          GG=gg0(E,F,G);
        else
          GG=gg1(E,F,G);
        TT2=GG+H+SS1+*Wj;
        Wj++;
        //D
        D=C;
        //C
        C=rotl32(B,9);
        //B
        B=A;
        //A
        A=TT1;
        //H
        H=G;
        //G
        G=rotl32(F,19);
        //F
        F=E;
        //E
        E=p0(TT2);
    }
    Vload(&A,&B,&C,&D,&E,&F,&G,&H,&V[0]);
}

/* init the SM3 state */

void SM3_init(SM3_STATE *md)
{
    md->curlen = md->length = 0;
    md->state[0] = IVA;
    md->state[1] = IVB;
    md->state[2] = IVC;
    md->state[3] = IVD;
    md->state[4] = IVE;
    md->state[5] = IVF;
    md->state[6] = IVG;
    md->state[7] = IVH;

}

/* U32 endian converse.
 *  INPUT:
 * c[bytelen]: input buffer
 * bytelen: bytelen of c, must be multiple of 4
 *  OUTPUT:
 * a[bytelen]: output buffer
 *Note: inplace converse is permitted!
 */
void converse(unsigned char *c, unsigned int bytelen, unsigned char *a)
{
    unsigned char tmp = 0;
    unsigned long i = 0;
    
    for(i=0; i<bytelen/4; i++)
    {
        tmp = *(a+4*i);
        *(a+4*i) = *(c+4*i+3);
        *(c+4*i+3) = tmp;

        tmp = *(a+4*i+1);
        *(a+4*i+1) = *(c+4*i+2);
        *(a+4*i+2) = tmp;
    }
   

}
void SM3_compress(SM3_STATE * md)
{
    unsigned long Wj[68];
    unsigned long Wj1[64];
    //unsigned char tmp[64] = {0};
    
    converse(md->buf, 64, md->buf);
    //memcpy(md->buf, (unsigned char *)tmp, 64);

    BiToWj((unsigned long *)md->buf,Wj);
    WjToWj1(Wj,Wj1);
    CF(Wj, Wj1, md->state); 
}

void SM3_process(SM3_STATE *md, unsigned char *buf, U32 len)
{
    while (len--) 
    {
        /* copy byte */
        md->buf[md->curlen] = *buf++;
        md->curlen++; 
        /* is 64 bytes full? */
        if (md->curlen == 64)
        {
            SM3_compress(md);
            md->length += 512;
            md->curlen = 0;
        }
    }
}

void SM3_done(SM3_STATE *md, unsigned char *hash)
{
    int i;

    /* increase the length of the message */
    md->length += md->curlen <<3;

    /* append the '1' bit */
    *((U8 *)md->buf+md->curlen) = 0x80;
    md->curlen++;
    /* if the length is currenlly above 56 bytes we append zeros
     * then compress.  Then we can fall back to padding zeros and length
     * encoding like normal.
     */
    if (md->curlen >56) 
    {
        while(md->curlen < 64)
        {
            *((U8 *)md->buf+md->curlen) = 0;
            md->curlen++;
        }
        SM3_compress(md);
        md->curlen = 0;
    }

    /* pad upto 56 bytes of zeroes */
    while(md->curlen < 56)
    {
        *((U8 *)md->buf+md->curlen) = 0;
        md->curlen++;
    }

    /* since all messages are under 2^32 bits we mark the top bits zero -- done by the front step*/
    for (i = 56; i < 60; i++)
        md->buf[i] = 0;
    
    md->buf[63] = (UINT8)(md->length) & 0xff;//CARLPEI UINT8
    md->buf[62] = (UINT8)(md->length >> 8) & 0xff;//CARLPEI UINT8
    md->buf[61] = (UINT8)(md->length >> 16) & 0xff;//CARLPEI UINT8
    md->buf[60] = (UINT8)(md->length >> 24) & 0xff;//CARLPEI UINT8

    SM3_compress(md);
    
    converse((U8*)md->state, 32, (U8*)md->state);
    
    memcpy(hash,md->state,32);
}

/* SM3 a block of memory */
void Sm3_Main(unsigned char *buf, UINT32 len, unsigned char *hash)     // len = size of buf;
{
    SM3_STATE md;
    
    SM3_init(&md);
    SM3_process(&md, buf, len);
    SM3_done(&md, hash);

//  converse(hash, out_len, hash);
}
//sm3-e

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
