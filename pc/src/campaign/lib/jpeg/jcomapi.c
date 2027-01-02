/* jcomapi.c -- IJG JPEG library, release 6b, as D3DX carries it: the application interface that the
 * compressor and the decompressor share. */
#include "jpeglib.h"

/* jpeg_abort: ends an operation and keeps the object. Identified by the pool it frees and the states
 * it sets; the name is that of the public release. */
void jpeg_abort(j_common_ptr cinfo)
{
    int pool;

    if (cinfo->mem == NULL)
        return;

    for (pool = JPOOL_NUMPOOLS - 1; pool > JPOOL_PERMANENT; pool--) {
        (*cinfo->mem->free_pool)(cinfo, pool);
    }

    if (cinfo->is_decompressor) {
        cinfo->global_state = DSTATE_START;
        ((j_decompress_ptr) cinfo)->marker_list = NULL;
    } else {
        cinfo->global_state = CSTATE_START;
    }
}

/* jpeg_destroy: frees the object and everything it owns. Identified by the memory manager's function
 * it calls; the name is that of the public release. */
void jpeg_destroy(j_common_ptr cinfo)
{
    if (cinfo->mem != NULL)
        (*cinfo->mem->self_destruct)(cinfo);
    cinfo->mem = NULL;
    cinfo->global_state = 0;
}

/* jpeg_alloc_quant_table: a new quantization table. Identified by its size; the name is that of the
 * public release. */
JQUANT_TBL *jpeg_alloc_quant_table(j_common_ptr cinfo)
{
    JQUANT_TBL *tbl;

    tbl = (JQUANT_TBL *) (*cinfo->mem->alloc_small)(cinfo, JPOOL_PERMANENT, sizeof(JQUANT_TBL));
    tbl->sent_table = FALSE;
    return tbl;
}

/* jpeg_alloc_huff_table: a new Huffman table. Identified by its size; the name is that of the public
 * release. */
JHUFF_TBL *jpeg_alloc_huff_table(j_common_ptr cinfo)
{
    JHUFF_TBL *tbl;

    tbl = (JHUFF_TBL *) (*cinfo->mem->alloc_small)(cinfo, JPOOL_PERMANENT, sizeof(JHUFF_TBL));
    tbl->sent_table = FALSE;
    return tbl;
}
