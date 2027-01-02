/* jdsample.c -- the upsampler of the decompressor, from the public IJG release 6b. The D3DX build
 * adds MMX routines for the two triangle filters and a check of the row alignment before them. */
#include "jpeglib.h"

typedef void (*upsample1_ptr)(j_decompress_ptr cinfo, jpeg_component_info *compptr,
                              JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr);

typedef struct {
    struct jpeg_upsampler pub;
    JSAMPARRAY color_buf[MAX_COMPONENTS];
    upsample1_ptr methods[MAX_COMPONENTS];
    int next_row_out;
    JDIMENSION rows_to_go;
    int rowgroup_height[MAX_COMPONENTS];
    UINT8 h_expand[MAX_COMPONENTS];
    UINT8 v_expand[MAX_COMPONENTS];
} my_upsampler;

typedef my_upsampler *my_upsample_ptr;

/* start_pass_upsample: initializes for an upsampling pass (name from the release) */
void start_pass_upsample(j_decompress_ptr cinfo)
{
    my_upsample_ptr upsample = (my_upsample_ptr) cinfo->upsample;

    upsample->next_row_out = cinfo->max_v_samp_factor;
    upsample->rows_to_go = cinfo->output_height;
}

/* sep_upsample: upsamples each component on its own, then converts the colors (name from the
 * release) */
void sep_upsample(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION *in_row_group_ctr,
                  JDIMENSION in_row_groups_avail, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr,
                  JDIMENSION out_rows_avail)
{
    my_upsample_ptr upsample = (my_upsample_ptr) cinfo->upsample;
    int ci;
    jpeg_component_info *compptr;
    JDIMENSION num_rows;

    if (upsample->next_row_out >= cinfo->max_v_samp_factor) {
        for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
            (*upsample->methods[ci])(cinfo, compptr,
                                     input_buf[ci] +
                                         (*in_row_group_ctr * upsample->rowgroup_height[ci]),
                                     upsample->color_buf + ci);
        }
        upsample->next_row_out = 0;
    }

    num_rows = (JDIMENSION) (cinfo->max_v_samp_factor - upsample->next_row_out);
    if (num_rows > upsample->rows_to_go)
        num_rows = upsample->rows_to_go;
    out_rows_avail -= *out_row_ctr;
    if (num_rows > out_rows_avail)
        num_rows = out_rows_avail;

    (*cinfo->cconvert->color_convert)(cinfo, upsample->color_buf,
                                      (JDIMENSION) upsample->next_row_out,
                                      output_buf + *out_row_ctr, (int) num_rows);

    *out_row_ctr += num_rows;
    upsample->rows_to_go -= num_rows;
    upsample->next_row_out += num_rows;
    if (upsample->next_row_out >= cinfo->max_v_samp_factor)
        (*in_row_group_ctr)++;
}

/* fullsize_upsample: passes a component that needs no upsampling on (name from the release) */
void fullsize_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data,
                       JSAMPARRAY *output_data_ptr)
{
    *output_data_ptr = input_data;
}

/* noop_upsample: the method of a component nobody needs (name from the release) */
void noop_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data,
                   JSAMPARRAY *output_data_ptr)
{
    *output_data_ptr = NULL;
}

/* int_upsample: replicates pixels by any integral factors (name from the release) */
void int_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data,
                  JSAMPARRAY *output_data_ptr)
{
    my_upsample_ptr upsample = (my_upsample_ptr) cinfo->upsample;
    JSAMPARRAY output_data = *output_data_ptr;
    register JSAMPROW inptr, outptr;
    register JSAMPLE invalue;
    register int h;
    JSAMPROW outend;
    int h_expand, v_expand;
    int inrow, outrow;

    h_expand = upsample->h_expand[compptr->component_index];
    v_expand = upsample->v_expand[compptr->component_index];

    inrow = outrow = 0;
    while (outrow < cinfo->max_v_samp_factor) {
        inptr = input_data[inrow];
        outptr = output_data[outrow];
        outend = outptr + cinfo->output_width;
        while (outptr < outend) {
            invalue = *inptr++;
            for (h = h_expand; h > 0; h--) {
                *outptr++ = invalue;
            }
        }
        if (v_expand > 1) {
            jcopy_sample_rows(output_data, outrow, output_data, outrow + 1, v_expand - 1,
                              cinfo->output_width);
        }
        inrow++;
        outrow += v_expand;
    }
}

/* h2v1_upsample: doubles each pixel horizontally (name from the release) */
void h2v1_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data,
                   JSAMPARRAY *output_data_ptr)
{
    JSAMPARRAY output_data = *output_data_ptr;
    register JSAMPROW inptr, outptr;
    register JSAMPLE invalue;
    JSAMPROW outend;
    int inrow;

    for (inrow = 0; inrow < cinfo->max_v_samp_factor; inrow++) {
        inptr = input_data[inrow];
        outptr = output_data[inrow];
        outend = outptr + cinfo->output_width;
        while (outptr < outend) {
            invalue = *inptr++;
            *outptr++ = invalue;
            *outptr++ = invalue;
        }
    }
}

/* h2v2_upsample: doubles each pixel in both directions (name from the release) */
void h2v2_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data,
                   JSAMPARRAY *output_data_ptr)
{
    JSAMPARRAY output_data = *output_data_ptr;
    register JSAMPROW inptr, outptr;
    register JSAMPLE invalue;
    JSAMPROW outend;
    int inrow, outrow;

    inrow = outrow = 0;
    while (outrow < cinfo->max_v_samp_factor) {
        inptr = input_data[inrow];
        outptr = output_data[outrow];
        outend = outptr + cinfo->output_width;
        while (outptr < outend) {
            invalue = *inptr++;
            *outptr++ = invalue;
            *outptr++ = invalue;
        }
        jcopy_sample_rows(output_data, outrow, output_data, outrow + 1, 1, cinfo->output_width);
        inrow++;
        outrow += 2;
    }
}

/* h2v1_fancy_upsample_c: the triangle filter for 2:1 horizontal upsampling (the release calls it
 * h2v1_fancy_upsample) */
static void h2v1_fancy_upsample_c(j_decompress_ptr cinfo, jpeg_component_info *compptr,
                                  JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr)
{
    JSAMPARRAY output_data = *output_data_ptr;
    register JSAMPROW inptr, outptr;
    register int invalue;
    register JDIMENSION colctr;
    int inrow;

    for (inrow = 0; inrow < cinfo->max_v_samp_factor; inrow++) {
        inptr = input_data[inrow];
        outptr = output_data[inrow];
        invalue = GETJSAMPLE(*inptr++);
        *outptr++ = (JSAMPLE) invalue;
        *outptr++ = (JSAMPLE) ((invalue * 3 + GETJSAMPLE(*inptr) + 2) >> 2);

        for (colctr = compptr->downsampled_width - 2; colctr > 0; colctr--) {
            invalue = GETJSAMPLE(*inptr++) * 3;
            *outptr++ = (JSAMPLE) ((invalue + GETJSAMPLE(inptr[-2]) + 1) >> 2);
            *outptr++ = (JSAMPLE) ((invalue + GETJSAMPLE(*inptr) + 2) >> 2);
        }

        invalue = GETJSAMPLE(*inptr);
        *outptr++ = (JSAMPLE) ((invalue * 3 + GETJSAMPLE(inptr[-1]) + 1) >> 2);
        *outptr++ = (JSAMPLE) invalue;
    }
}

/* h2v2_fancy_upsample_c: the triangle filter for 2:1 upsampling in both directions (the release
 * calls it h2v2_fancy_upsample) */
static void h2v2_fancy_upsample_c(j_decompress_ptr cinfo, jpeg_component_info *compptr,
                                  JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr)
{
    JSAMPARRAY output_data = *output_data_ptr;
    register JSAMPROW inptr0, inptr1, outptr;
    register int thiscolsum, lastcolsum, nextcolsum;
    register JDIMENSION colctr;
    int inrow, outrow, v;

    inrow = outrow = 0;
    while (outrow < cinfo->max_v_samp_factor) {
        for (v = 0; v < 2; v++) {
            inptr0 = input_data[inrow];
            if (v == 0)
                inptr1 = input_data[inrow - 1];
            else
                inptr1 = input_data[inrow + 1];
            outptr = output_data[outrow++];

            thiscolsum = GETJSAMPLE(*inptr0++) * 3 + GETJSAMPLE(*inptr1++);
            nextcolsum = GETJSAMPLE(*inptr0++) * 3 + GETJSAMPLE(*inptr1++);
            *outptr++ = (JSAMPLE) ((thiscolsum * 4 + 8) >> 4);
            *outptr++ = (JSAMPLE) ((thiscolsum * 3 + nextcolsum + 7) >> 4);
            lastcolsum = thiscolsum;
            thiscolsum = nextcolsum;

            for (colctr = compptr->downsampled_width - 2; colctr > 0; colctr--) {
                nextcolsum = GETJSAMPLE(*inptr0++) * 3 + GETJSAMPLE(*inptr1++);
                *outptr++ = (JSAMPLE) ((thiscolsum * 3 + lastcolsum + 8) >> 4);
                *outptr++ = (JSAMPLE) ((thiscolsum * 3 + nextcolsum + 7) >> 4);
                lastcolsum = thiscolsum;
                thiscolsum = nextcolsum;
            }

            *outptr++ = (JSAMPLE) ((thiscolsum * 3 + lastcolsum + 8) >> 4);
            *outptr++ = (JSAMPLE) ((thiscolsum * 4 + 7) >> 4);
        }
        inrow++;
    }
}

/* h2v1_fancy_upsample_mmx: the triangle filter for 2:1 horizontal upsampling in MMX; name invented.
 * FAKEMATCH: retail (file offset 0x6a8ec0) has a loop over the rows around hand-written MMX assembly;
 * this is the same filter in C, which gives the function the same register parameters */
static void h2v1_fancy_upsample_mmx(j_decompress_ptr cinfo, jpeg_component_info *compptr,
                                    JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr)
{
    JSAMPARRAY output_data = *output_data_ptr;
    JDIMENSION width = compptr->downsampled_width;
    JSAMPROW inptr, outptr;
    JDIMENSION col;
    int inrow;

    for (inrow = 0; inrow < cinfo->max_v_samp_factor; inrow++) {
        inptr = *input_data++;
        outptr = *output_data++;
        *outptr++ = *inptr;
        for (col = 1; col < width; col++) {
            *outptr++ = (JSAMPLE) ((inptr[0] * 3 + inptr[1] + 2) >> 2);
            *outptr++ = (JSAMPLE) ((inptr[1] * 3 + inptr[0] + 1) >> 2);
            inptr++;
        }
        *outptr = *inptr;
    }
}

/* h2v2_fancy_upsample_mmx: the triangle filter for 2:1 upsampling in both directions in MMX; name
 * invented. FAKEMATCH: retail (file offset 0x6a92b0) has a loop over the rows around hand-written MMX
 * assembly; this is the same filter in C */
static void h2v2_fancy_upsample_mmx(j_decompress_ptr cinfo, jpeg_component_info *compptr,
                                    JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr)
{
    JSAMPARRAY output_data = *output_data_ptr;
    JDIMENSION width = compptr->downsampled_width;
    JSAMPROW inptr, nearptr, outptr;
    JDIMENSION col;
    int outrow;

    for (outrow = 0; outrow < cinfo->max_v_samp_factor; outrow++) {
        inptr = input_data[outrow / 2];
        nearptr = input_data[(outrow & 1) ? outrow / 2 + 1 : outrow / 2 - 1];
        outptr = output_data[outrow];
        outptr[0] = (JSAMPLE) ((inptr[0] * 3 + nearptr[0] + 2) >> 2);
        for (col = 1; col < width; col++) {
            outptr[2 * col - 1] = (JSAMPLE) ((inptr[col - 1] * 9 + nearptr[col - 1] * 3 +
                                              inptr[col] * 3 + nearptr[col] + 7) >> 4);
            outptr[2 * col] = (JSAMPLE) ((inptr[col] * 9 + nearptr[col] * 3 +
                                          inptr[col - 1] * 3 + nearptr[col - 1] + 8) >> 4);
        }
        outptr[2 * width - 1] = (JSAMPLE) ((inptr[width - 1] * 3 + nearptr[width - 1] + 1) >> 2);
    }
}

/* h2v1_fancy_upsample: picks the MMX or the C form of the 2:1 horizontal triangle filter; the MMX
 * form needs rows on 8-byte boundaries */
void h2v1_fancy_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr,
                         JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr)
{
    int inrow;

    if (compptr->downsampled_width > 16) {
        for (inrow = 0; inrow < cinfo->max_v_samp_factor; inrow++) {
            if ((int) input_data[inrow] & 7) {
                WARNMS(cinfo, JERR_BAD_ALIGN_TYPE);
                break;
            }
        }
        if (inrow == cinfo->max_v_samp_factor &&
            (cinfo->dct_method == JDCT_ISLOW_MMX || cinfo->dct_method == JDCT_IFAST_MMX)) {
            h2v1_fancy_upsample_mmx(cinfo, compptr, input_data, output_data_ptr);
            return;
        }
    }
    h2v1_fancy_upsample_c(cinfo, compptr, input_data, output_data_ptr);
}

/* h2v2_fancy_upsample: picks the MMX or the C form of the 2:1 triangle filter in both directions */
void h2v2_fancy_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr,
                         JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr)
{
    int inrow;

    if (compptr->downsampled_width > 16) {
        for (inrow = 0; inrow < cinfo->max_v_samp_factor; inrow++) {
            if ((int) input_data[inrow] & 7) {
                WARNMS(cinfo, JERR_BAD_ALIGN_TYPE);
                break;
            }
        }
        if (inrow == cinfo->max_v_samp_factor &&
            (cinfo->dct_method == JDCT_ISLOW_MMX || cinfo->dct_method == JDCT_IFAST_MMX)) {
            h2v2_fancy_upsample_mmx(cinfo, compptr, input_data, output_data_ptr);
            return;
        }
    }
    h2v2_fancy_upsample_c(cinfo, compptr, input_data, output_data_ptr);
}

/* jinit_upsampler: selects the upsampling method of each component (name from the release) */
void jinit_upsampler(j_decompress_ptr cinfo)
{
    my_upsample_ptr upsample;
    int ci;
    jpeg_component_info *compptr;
    boolean need_buffer, do_fancy;
    int h_in_group, v_in_group, h_out_group, v_out_group;

    upsample = (my_upsample_ptr) (*cinfo->mem->alloc_small)
        ((j_common_ptr) cinfo, JPOOL_IMAGE, sizeof(my_upsampler));
    cinfo->upsample = (struct jpeg_upsampler *) upsample;
    upsample->pub.start_pass = start_pass_upsample;
    upsample->pub.upsample = sep_upsample;
    upsample->pub.need_context_rows = FALSE;

    if (cinfo->CCIR601_sampling)
        ERREXIT(cinfo, JERR_CCIR601_NOTIMPL);

    do_fancy = cinfo->do_fancy_upsampling && cinfo->min_DCT_scaled_size > 1;

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        h_in_group = (compptr->h_samp_factor * compptr->DCT_scaled_size) /
                     cinfo->min_DCT_scaled_size;
        v_in_group = (compptr->v_samp_factor * compptr->DCT_scaled_size) /
                     cinfo->min_DCT_scaled_size;
        h_out_group = cinfo->max_h_samp_factor;
        v_out_group = cinfo->max_v_samp_factor;
        upsample->rowgroup_height[ci] = v_in_group;
        need_buffer = TRUE;
        if (!compptr->component_needed) {
            upsample->methods[ci] = noop_upsample;
            need_buffer = FALSE;
        } else if (h_in_group == h_out_group && v_in_group == v_out_group) {
            upsample->methods[ci] = fullsize_upsample;
            need_buffer = FALSE;
        } else if (h_in_group * 2 == h_out_group && v_in_group == v_out_group) {
            if (do_fancy && compptr->downsampled_width > 2)
                upsample->methods[ci] = h2v1_fancy_upsample;
            else
                upsample->methods[ci] = h2v1_upsample;
        } else if (h_in_group * 2 == h_out_group && v_in_group * 2 == v_out_group) {
            if (do_fancy && compptr->downsampled_width > 2) {
                upsample->methods[ci] = h2v2_fancy_upsample;
                upsample->pub.need_context_rows = TRUE;
            } else
                upsample->methods[ci] = h2v2_upsample;
        } else if ((h_out_group % h_in_group) == 0 && (v_out_group % v_in_group) == 0) {
            upsample->methods[ci] = int_upsample;
            upsample->h_expand[ci] = (UINT8) (h_out_group / h_in_group);
            upsample->v_expand[ci] = (UINT8) (v_out_group / v_in_group);
        } else
            ERREXIT(cinfo, JERR_FRACT_SAMPLE_NOTIMPL);
        if (need_buffer) {
            int context_factor = (upsample->pub.need_context_rows == TRUE) ? 3 : 1;

            upsample->color_buf[ci] = (*cinfo->mem->alloc_sarray)
                ((j_common_ptr) cinfo, JPOOL_IMAGE,
                 (JDIMENSION) jround_up((long) cinfo->output_width,
                                        (long) cinfo->max_h_samp_factor),
                 (JDIMENSION) (cinfo->max_v_samp_factor * context_factor));
        }
    }
}
