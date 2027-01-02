/* jdctint.h -- constants of the accurate integer DCT routines of the IJG JPEG library, from the
 * public release 6b. */
#ifndef CAMPAIGN_LIB_JPEG_JDCTINT_H
#define CAMPAIGN_LIB_JPEG_JDCTINT_H

#define CONST_BITS 13
#define PASS1_BITS 2

#define FIX_0_298631336 ((INT32) 2446)
#define FIX_0_390180644 ((INT32) 3196)
#define FIX_0_541196100 ((INT32) 4433)
#define FIX_0_765366865 ((INT32) 6270)
#define FIX_0_899976223 ((INT32) 7373)
#define FIX_1_175875602 ((INT32) 9633)
#define FIX_1_501321110 ((INT32) 12299)
#define FIX_1_847759065 ((INT32) 15137)
#define FIX_1_961570560 ((INT32) 16069)
#define FIX_2_053119869 ((INT32) 16819)
#define FIX_2_562915447 ((INT32) 20995)
#define FIX_3_072711026 ((INT32) 25172)

#define MULTIPLY(var, const) ((var) * (const))

#endif
