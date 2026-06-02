/** @file
  Floating-point Math functions and macros.

  Copyright (c) 2010 - 2011, Intel Corporation. All rights reserved.<BR>
  This program and the accompanying materials are licensed and made available under
  the terms and conditions of the BSD License that accompanies this distribution.
  The full text of the license may be found at
  http://opensource.org/licenses/bsd-license.

  THE PROGRAM IS DISTRIBUTED UNDER THE BSD LICENSE ON AN "AS IS" BASIS,
  WITHOUT WARRANTIES OR REPRESENTATIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED.

 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================

    NetBSD: math.h,v 1.44 2006/03/25 16:41:11 xtraeme Exp
    dlibm.h 5.1 93/09/24
**/

#ifndef _MATH1_H_
#define _MATH1_H_



#include  <sys/EfiCdefs.h>
#include  <sys/featuretest.h>



__BEGIN_DECLS
int abs (int);
float sqrtf (float);
float acosf (float);
float logf (float);
float asinf (float);
float atan2f (float, float);
float atanf (float);
float expf (float);
float fmodf (float, float);
float scalbnf (float, int);
float ceilf (float);
float fabsf (float);
float floorf (float);
float copysignf (float, float);
float cosf (float);
float sinf (float);
float tanf (float);
float powf(float, float);
void sincos (double, double*, double*);
void sincosf (float, float*, float*);
/* unused / ARM build error
void sincosl (long double, long double*, long double*);
*/
void __vdecl_floor2();
// $$RG$$ added end

__END_DECLS


#endif
