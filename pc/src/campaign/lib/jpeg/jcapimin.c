/* jcapimin.c -- IJG JPEG library, release 6b, as D3DX carries it: the application interface of the
 * compressor that every user needs (creation, end, markers, tables). */
#include "jpeglib.h"

#define JPEG_LIB_VERSION 62

void *__cdecl memset(void *to, int value, unsigned int size);
#pragma intrinsic(memset)

void jpeg_destroy(j_common_ptr cinfo);
void jpeg_abort(j_common_ptr cinfo);

/* jpeg_CreateCompress: sets up a compression object. Identified by the version and the size it checks;
 * the name is that of the public release. */
void jpeg_CreateCompress(j_compress_ptr cinfo, int version, unsigned int structsize)
{
    int i;

    cinfo->mem = NULL;
    if (version != JPEG_LIB_VERSION)
        ERREXIT2(cinfo, JERR_BAD_LIB_VERSION, JPEG_LIB_VERSION, version);
    if (structsize != sizeof(struct jpeg_compress_struct))
        ERREXIT2(cinfo, JERR_BAD_STRUCT_SIZE, (int) sizeof(struct jpeg_compress_struct),
                 (int) structsize);

    {
        struct jpeg_error_mgr *err = cinfo->err;
        void *client_data = cinfo->client_data;
        memset((void *) cinfo, 0, sizeof(struct jpeg_compress_struct));
        cinfo->err = err;
        cinfo->client_data = client_data;
    }
    cinfo->is_decompressor = FALSE;

    jinit_memory_mgr((j_common_ptr) cinfo);

    cinfo->progress = NULL;
    cinfo->dest = NULL;

    cinfo->comp_info = NULL;

    for (i = 0; i < NUM_QUANT_TBLS; i++)
        cinfo->quant_tbl_ptrs[i] = NULL;

    for (i = 0; i < NUM_HUFF_TBLS; i++) {
        cinfo->dc_huff_tbl_ptrs[i] = NULL;
        cinfo->ac_huff_tbl_ptrs[i] = NULL;
    }

    cinfo->script_space = NULL;

    cinfo->input_gamma = 1.0;

    cinfo->global_state = CSTATE_START;
}

/* jpeg_destroy_compress: frees a compression object. Identified by its place between creation and
 * abort; the name is that of the public release. */
void jpeg_destroy_compress(j_compress_ptr cinfo)
{
    jpeg_destroy((j_common_ptr) cinfo);
}

/* jpeg_abort_compress: gives a compression up and keeps the object. Identified by its place after
 * jpeg_destroy_compress; the name is that of the public release. */
void jpeg_abort_compress(j_compress_ptr cinfo)
{
    jpeg_abort((j_common_ptr) cinfo);
}

/* jpeg_finish_compress: writes the remaining passes and the end of the file. Identified by the states
 * it accepts and the module functions it calls; the name is that of the public release. */
void jpeg_finish_compress(j_compress_ptr cinfo)
{
    JDIMENSION iMCU_row;

    if (cinfo->global_state == CSTATE_SCANNING || cinfo->global_state == CSTATE_RAW_OK) {
        if (cinfo->next_scanline < cinfo->image_height)
            ERREXIT(cinfo, JERR_TOO_LITTLE_DATA);
        (*cinfo->master->finish_pass)(cinfo);
    } else if (cinfo->global_state != CSTATE_WRCOEFS)
        ERREXIT1(cinfo, JERR_BAD_STATE, cinfo->global_state);
    while (!cinfo->master->is_last_pass) {
        (*cinfo->master->prepare_for_pass)(cinfo);
        for (iMCU_row = 0; iMCU_row < cinfo->total_iMCU_rows; iMCU_row++) {
            if (cinfo->progress != NULL) {
                cinfo->progress->pass_counter = (long) iMCU_row;
                cinfo->progress->pass_limit = (long) cinfo->total_iMCU_rows;
                (*cinfo->progress->progress_monitor)((j_common_ptr) cinfo);
            }
            if (!(*cinfo->coef->compress_data)(cinfo, (JSAMPIMAGE) NULL))
                ERREXIT(cinfo, JERR_CANT_SUSPEND);
        }
        (*cinfo->master->finish_pass)(cinfo);
    }
    (*cinfo->marker->write_file_trailer)(cinfo);
    (*cinfo->dest->term_destination)(cinfo);
    jpeg_abort((j_common_ptr) cinfo);
}

/* jpeg_write_marker: writes a marker with its data. Identified by the marker writer's functions it
 * calls; the name is that of the public release. */
void jpeg_write_marker(j_compress_ptr cinfo, int marker, const JOCTET *dataptr, unsigned int datalen)
{
    void (*write_marker_byte)(j_compress_ptr info, int val);

    if (cinfo->next_scanline != 0 ||
        (cinfo->global_state != CSTATE_SCANNING && cinfo->global_state != CSTATE_RAW_OK &&
         cinfo->global_state != CSTATE_WRCOEFS))
        ERREXIT1(cinfo, JERR_BAD_STATE, cinfo->global_state);

    (*cinfo->marker->write_marker_header)(cinfo, marker, datalen);
    write_marker_byte = cinfo->marker->write_marker_byte;
    while (datalen--) {
        (*write_marker_byte)(cinfo, *dataptr);
        dataptr++;
    }
}

/* jpeg_write_m_header: starts a marker that is written byte by byte. Identified by the marker writer's
 * function it calls; the name is that of the public release. */
void jpeg_write_m_header(j_compress_ptr cinfo, int marker, unsigned int datalen)
{
    if (cinfo->next_scanline != 0 ||
        (cinfo->global_state != CSTATE_SCANNING && cinfo->global_state != CSTATE_RAW_OK &&
         cinfo->global_state != CSTATE_WRCOEFS))
        ERREXIT1(cinfo, JERR_BAD_STATE, cinfo->global_state);

    (*cinfo->marker->write_marker_header)(cinfo, marker, datalen);
}

/* jpeg_write_m_byte: one byte of a marker. Identified by the marker writer's function it calls; the
 * name is that of the public release. */
void jpeg_write_m_byte(j_compress_ptr cinfo, int val)
{
    (*cinfo->marker->write_marker_byte)(cinfo, val);
}

/* jpeg_write_tables: writes a file of tables only. Identified by the marker writer's function it
 * calls; the name is that of the public release. */
void jpeg_write_tables(j_compress_ptr cinfo)
{
    if (cinfo->global_state != CSTATE_START)
        ERREXIT1(cinfo, JERR_BAD_STATE, cinfo->global_state);

    (*cinfo->err->reset_error_mgr)((j_common_ptr) cinfo);
    (*cinfo->dest->init_destination)(cinfo);
    jinit_marker_writer(cinfo);
    (*cinfo->marker->write_tables_only)(cinfo);
    (*cinfo->dest->term_destination)(cinfo);
}
