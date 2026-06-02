/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

/*
 * from: @(#)fdlibm.h 5.1 93/09/24
 * $NetBSD: math_private.h,v 1.12 2005/07/21 12:55:58 christos Exp $
 */

#ifndef _MATH_PRIVATE1_H_
#define _MATH_PRIVATE1_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <sys/types.h>

/* The original fdlibm code used statements like:
  n0 = ((*(int*)&one)>>29)^1;   * index of high word *
  ix0 = *(n0+(int*)&x);     * high word of x *
  ix1 = *((1-n0)+(int*)&x);   * low word of x *
   to dig two 32 bit words out of the 64 bit IEEE floating point
   value.  That is non-ANSI, and, moreover, the gcc instruction
   scheduler gets it wrong.  We instead use the following macros.
   Unlike the original code, we determine the endianness at compile
   time, not at run time; I don't see much benefit to selecting
   endianness at run time.  */

/* A union which permits us to convert between a double and two 32 bit
   ints.  */

/*
 * The ARM ports are little endian except for the FPA word order which is
 * big endian.
 */
// $$RG$$ added begin
extern int __ieee754_rem_pio2f (float, float*);
// $$RG$$ added end

// $$RG$$ added begin
extern float __kernel_sinf (float,float,int);
extern float __kernel_cosf (float,float);
extern float __kernel_tanf (float,float,int);
extern int   __kernel_rem_pio2f (float*,float*,int,int,int,const int*);
// $$RG$$ added end

#ifdef __cplusplus
}
#endif

#endif /* _MATH_PRIVATE_H_ */

