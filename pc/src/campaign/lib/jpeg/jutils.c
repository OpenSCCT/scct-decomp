/* jutils.c -- IJG JPEG library, release 6b, as D3DX carries it: helpers of both directions. */
#include "jpeglib.h"

void *__cdecl memcpy(void *to, const void *from, unsigned int size);
void *__cdecl memset(void *to, int value, unsigned int size);
#pragma intrinsic(memcpy, memset)

/* jdiv_round_up: a / b rounded up. Identified by its arithmetic; the name is that of the public
 * release. */
long jdiv_round_up(long a, long b)
{
    return (a + b - 1L) / b;
}

/* jround_up: a rounded up to a multiple of b. Identified by its arithmetic; the name is that of the
 * public release. */
long jround_up(long a, long b)
{
    a += b - 1L;
    return a - (a % b);
}

/* jcopy_sample_rows: copies rows of samples. Identified by its parameters; the name is that of the
 * public release. */
void jcopy_sample_rows(JSAMPARRAY input_array, int source_row, JSAMPARRAY output_array,
                       int dest_row, int num_rows, JDIMENSION num_cols)
{
    JSAMPROW inptr, outptr;
    unsigned int count = (unsigned int) (num_cols * sizeof(JSAMPLE));
    int row;

    input_array += source_row;
    output_array += dest_row;

    for (row = num_rows; row > 0; row--) {
        inptr = *input_array++;
        outptr = *output_array++;
        memcpy((void *) outptr, (void *) inptr, count);
    }
}

/* jcopy_block_row: copies a row of coefficient blocks. Identified by the block size; the name is that
 * of the public release. */
void jcopy_block_row(JBLOCKROW input_row, JBLOCKROW output_row, JDIMENSION num_blocks)
{
    memcpy((void *) output_row, (void *) input_row, num_blocks * (DCTSIZE2 * sizeof(JCOEF)));
}

/* jzero_far: clears memory. Identified by its callers; the name is that of the public release. */
void jzero_far(void *target, unsigned int bytestozero)
{
    memset(target, 0, bytestozero);
}
