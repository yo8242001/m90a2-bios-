#include <math.h>
#include <math1.h>
#ifndef __cplusplus
//#pragma GCC optimize ("O0")
#else
void sincos (double x, double *psin, double *pcos) __attribute__((optimize("-O0")));
void sincosf (float x, float *psin, float *pcos) __attribute__((optimize("-O0")));
void sincosl (long double x, long double *psin, long double *pcos) __attribute__((optimize("-O0")));
#endif

void sincos (double x, double *psin, double *pcos)
{
  *psin = sin (x);
  *pcos = cos (x);
}

void sincosf (float x, float *psin, float *pcos)
{
  *psin = sinf (x);
  *pcos = cosf (x);
}

/* unused / ARM build error
void sincosl (long double x, long double *psin, long double *pcos)
{
  *psin =  sin ((double)x);
  *pcos =  cos ((double)x);
}
*/
