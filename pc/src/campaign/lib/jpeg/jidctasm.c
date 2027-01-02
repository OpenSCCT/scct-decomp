/* jidctasm.c -- the two entries of the slow inverse DCT that lead to the assembly routines of the
 * D3DX build. The public IJG release has nothing like it; file and function names are invented. */
#include "jpeglib.h"
#include "jdct.h"

/* room that the assembly routines use as their workspace */
#define ASM_WORKSPACE_SIZE 0x120

void idct_islow_pentium_asm(JCOEFPTR coef_block, void *quantptr, void *workspace,
                            JSAMPARRAY output_buf, JDIMENSION output_col, JSAMPLE *range_limit);
void idct_islow_mmx_asm(JCOEFPTR coef_block, void *quantptr, void *workspace,
                        JSAMPARRAY output_buf, JDIMENSION output_col, JSAMPLE *range_limit);

/* jpeg_idct_islow_pentium: jpeg_idct_islow by the routine for the Pentium (name invented) */
void jpeg_idct_islow_pentium(j_decompress_ptr cinfo, jpeg_component_info *compptr,
                             JCOEFPTR coef_block, JSAMPARRAY output_buf, JDIMENSION output_col)
{
    char workspace[ASM_WORKSPACE_SIZE];

    idct_islow_pentium_asm(coef_block, compptr->dct_table, workspace, output_buf, output_col,
                           IDCT_range_limit(cinfo));
}

/* jpeg_idct_islow_mmx: jpeg_idct_islow by the routine for MMX (name invented) */
void jpeg_idct_islow_mmx(j_decompress_ptr cinfo, jpeg_component_info *compptr,
                         JCOEFPTR coef_block, JSAMPARRAY output_buf, JDIMENSION output_col)
{
    char workspace[ASM_WORKSPACE_SIZE];

    idct_islow_mmx_asm(coef_block, compptr->dct_table, workspace, output_buf, output_col,
                       IDCT_range_limit(cinfo));
}
