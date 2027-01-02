/* jchuff.h -- derived Huffman tables of the encoders, from the public IJG release 6b. */
#ifndef CAMPAIGN_LIB_JPEG_JCHUFF_H
#define CAMPAIGN_LIB_JPEG_JCHUFF_H

#define MAX_COEF_BITS 10

typedef struct {
    unsigned int ehufco[256];
    char ehufsi[256];
} c_derived_tbl;

void jpeg_make_c_derived_tbl(j_compress_ptr cinfo, boolean isDC, int tblno, c_derived_tbl **pdtbl);
void jpeg_gen_optimal_table(j_compress_ptr cinfo, JHUFF_TBL *htbl, long freq[]);

#endif
