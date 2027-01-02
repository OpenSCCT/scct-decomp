/* jdcolor_mmx.h -- the MMX form of the YCbCr to RGB conversion (retail file offset 0x6a9d70) and the
 * assembly routine behind it (0x6e2360; names invented). */
#ifndef CAMPAIGN_LIB_JPEG_JDCOLOR_MMX_H
#define CAMPAIGN_LIB_JPEG_JDCOLOR_MMX_H

void ycc_rgb_row_mmx(JDIMENSION num_cols, JSAMPROW inptr0, JSAMPROW inptr1, JSAMPROW inptr2,
                     JSAMPROW outptr);
void ycc_rgb_convert_mmx(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row,
                         JSAMPARRAY output_buf, int num_rows);

#endif
