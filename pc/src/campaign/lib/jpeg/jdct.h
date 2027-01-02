/* jdct.h -- what the DCT managers and the DCT routines of the IJG JPEG library share, from the public
 * release 6b. The D3DX build adds two slow integer routines in assembly (names invented). */
#ifndef CAMPAIGN_LIB_JPEG_JDCT_H
#define CAMPAIGN_LIB_JPEG_JDCT_H

typedef short DCTELEM;
typedef void (*forward_DCT_method_ptr)(DCTELEM *data);
typedef void (*float_DCT_method_ptr)(float *data);

typedef short ISLOW_MULT_TYPE;
typedef short IFAST_MULT_TYPE;
#define IFAST_SCALE_BITS 2
typedef float FLOAT_MULT_TYPE;
typedef float FAST_FLOAT;

#define IDCT_range_limit(cinfo) ((cinfo)->sample_range_limit + CENTERJSAMPLE)
#define RANGE_MASK              (MAXJSAMPLE * 4 + 3)

#define ONE           ((INT32) 1)
#define DESCALE(x, n) RIGHT_SHIFT((x) + (ONE << ((n) - 1)), n)

void jpeg_fdct_islow(DCTELEM *data);
void jpeg_fdct_ifast(DCTELEM *data);
void jpeg_fdct_float(float *data);

void jpeg_idct_islow(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block,
                     JSAMPARRAY output_buf, JDIMENSION output_col);
void jpeg_idct_ifast(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block,
                     JSAMPARRAY output_buf, JDIMENSION output_col);
void jpeg_idct_float(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block,
                     JSAMPARRAY output_buf, JDIMENSION output_col);
void jpeg_idct_islow_pentium(j_decompress_ptr cinfo, jpeg_component_info *compptr,
                             JCOEFPTR coef_block, JSAMPARRAY output_buf, JDIMENSION output_col);
void jpeg_idct_islow_mmx(j_decompress_ptr cinfo, jpeg_component_info *compptr,
                         JCOEFPTR coef_block, JSAMPARRAY output_buf, JDIMENSION output_col);
void jpeg_idct_4x4(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block,
                   JSAMPARRAY output_buf, JDIMENSION output_col);
void jpeg_idct_2x2(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block,
                   JSAMPARRAY output_buf, JDIMENSION output_col);
void jpeg_idct_1x1(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block,
                   JSAMPARRAY output_buf, JDIMENSION output_col);

#endif
