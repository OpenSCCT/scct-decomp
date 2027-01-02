/* jdcolor.c -- output color conversion of the decompressor, from the public IJG release 6b. The D3DX
 * build adds an MMX form of the YCbCr conversion and conversions from CMYK and YCCK to RGB, which
 * model the printing inks with ten tables (names of those additions invented). */
#include "jpeglib.h"
#include "jdcolor_mmx.h"

typedef struct {
    struct jpeg_color_deconverter pub;
    int *Cr_r_tab;
    int *Cb_b_tab;
    INT32 *Cr_g_tab;
    INT32 *Cb_g_tab;
    unsigned int *black_tab;
    unsigned int *cyan_r_tab;
    unsigned int *cyan_g_tab;
    unsigned int *cyan_b_tab;
    unsigned int *magenta_r_tab;
    unsigned int *magenta_g_tab;
    unsigned int *magenta_b_tab;
    unsigned int *yellow_r_tab;
    unsigned int *yellow_g_tab;
    unsigned int *yellow_b_tab;
} my_color_deconverter;

typedef my_color_deconverter *my_cconvert_ptr;

#define RGB_RED       0
#define RGB_GREEN     1
#define RGB_BLUE      2
#define RGB_PIXELSIZE 3

#define SCALEBITS 16
#define ONE_HALF  ((INT32) 1 << (SCALEBITS - 1))
#define FIX(x)    ((INT32) ((x) * (1L << SCALEBITS) + 0.5))

/* build_ycc_rgb_table: builds the tables of the YCbCr to RGB conversion (name from the release) */
static void build_ycc_rgb_table(j_decompress_ptr cinfo)
{
    my_cconvert_ptr cconvert = (my_cconvert_ptr) cinfo->cconvert;
    int i;
    INT32 x;

    cconvert->Cr_r_tab = (int *) (*cinfo->mem->alloc_small)
        ((j_common_ptr) cinfo, JPOOL_IMAGE, (MAXJSAMPLE + 1) * sizeof(int));
    cconvert->Cb_b_tab = (int *) (*cinfo->mem->alloc_small)
        ((j_common_ptr) cinfo, JPOOL_IMAGE, (MAXJSAMPLE + 1) * sizeof(int));
    cconvert->Cr_g_tab = (INT32 *) (*cinfo->mem->alloc_small)
        ((j_common_ptr) cinfo, JPOOL_IMAGE, (MAXJSAMPLE + 1) * sizeof(INT32));
    cconvert->Cb_g_tab = (INT32 *) (*cinfo->mem->alloc_small)
        ((j_common_ptr) cinfo, JPOOL_IMAGE, (MAXJSAMPLE + 1) * sizeof(INT32));

    for (i = 0, x = -CENTERJSAMPLE; i <= MAXJSAMPLE; i++, x++) {
        cconvert->Cr_r_tab[i] = (int) RIGHT_SHIFT(FIX(1.40200) * x + ONE_HALF, SCALEBITS);
        cconvert->Cb_b_tab[i] = (int) RIGHT_SHIFT(FIX(1.77200) * x + ONE_HALF, SCALEBITS);
        cconvert->Cr_g_tab[i] = (-FIX(0.71414)) * x;
        cconvert->Cb_g_tab[i] = (-FIX(0.34414)) * x + ONE_HALF;
    }
}

/* ycc_rgb_convert: converts rows from YCbCr to RGB (name from the release) */
void ycc_rgb_convert(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row,
                     JSAMPARRAY output_buf, int num_rows)
{
    my_cconvert_ptr cconvert = (my_cconvert_ptr) cinfo->cconvert;
    register int y, cb, cr;
    register JSAMPROW outptr;
    register JSAMPROW inptr0, inptr1, inptr2;
    register JDIMENSION col;
    JDIMENSION num_cols = cinfo->output_width;
    register JSAMPLE *range_limit = cinfo->sample_range_limit;
    register int *Crrtab = cconvert->Cr_r_tab;
    register int *Cbbtab = cconvert->Cb_b_tab;
    register INT32 *Crgtab = cconvert->Cr_g_tab;
    register INT32 *Cbgtab = cconvert->Cb_g_tab;

    while (--num_rows >= 0) {
        inptr0 = input_buf[0][input_row];
        inptr1 = input_buf[1][input_row];
        inptr2 = input_buf[2][input_row];
        input_row++;
        outptr = *output_buf++;
        for (col = 0; col < num_cols; col++) {
            y = GETJSAMPLE(inptr0[col]);
            cb = GETJSAMPLE(inptr1[col]);
            cr = GETJSAMPLE(inptr2[col]);
            outptr[RGB_RED] = range_limit[y + Crrtab[cr]];
            outptr[RGB_GREEN] = range_limit[y + ((int) RIGHT_SHIFT(Cbgtab[cb] + Crgtab[cr],
                                                                   SCALEBITS))];
            outptr[RGB_BLUE] = range_limit[y + Cbbtab[cb]];
            outptr += RGB_PIXELSIZE;
        }
    }
}

/* null_convert: rearranges planes into pixels without converting them (name from the release) */
void null_convert(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row,
                  JSAMPARRAY output_buf, int num_rows)
{
    register JSAMPROW inptr, outptr;
    register JDIMENSION count;
    register int num_components = cinfo->num_components;
    JDIMENSION num_cols = cinfo->output_width;
    int ci;

    while (--num_rows >= 0) {
        for (ci = 0; ci < num_components; ci++) {
            inptr = input_buf[ci][input_row];
            outptr = output_buf[0] + ci;
            for (count = num_cols; count > 0; count--) {
                *outptr = *inptr++;
                outptr += num_components;
            }
        }
        input_row++;
        output_buf++;
    }
}

/* grayscale_convert: copies the luminance plane (name from the release) */
void grayscale_convert(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row,
                       JSAMPARRAY output_buf, int num_rows)
{
    jcopy_sample_rows(input_buf[0], (int) input_row, output_buf, 0, num_rows, cinfo->output_width);
}

/* gray_rgb_convert: writes each luminance value three times (name from the release) */
void gray_rgb_convert(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row,
                      JSAMPARRAY output_buf, int num_rows)
{
    register JSAMPROW inptr, outptr;
    register JDIMENSION col;
    JDIMENSION num_cols = cinfo->output_width;

    while (--num_rows >= 0) {
        inptr = input_buf[0][input_row++];
        outptr = *output_buf++;
        for (col = 0; col < num_cols; col++) {
            outptr[RGB_RED] = outptr[RGB_GREEN] = outptr[RGB_BLUE] = inptr[col];
            outptr += RGB_PIXELSIZE;
        }
    }
}

/* ycck_cmyk_convert: converts Adobe-style YCCK to CMYK (name from the release) */
void ycck_cmyk_convert(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row,
                       JSAMPARRAY output_buf, int num_rows)
{
    my_cconvert_ptr cconvert = (my_cconvert_ptr) cinfo->cconvert;
    register int y, cb, cr;
    register JSAMPROW outptr;
    register JSAMPROW inptr0, inptr1, inptr2, inptr3;
    register JDIMENSION col;
    JDIMENSION num_cols = cinfo->output_width;
    register JSAMPLE *range_limit = cinfo->sample_range_limit;
    register int *Crrtab = cconvert->Cr_r_tab;
    register int *Cbbtab = cconvert->Cb_b_tab;
    register INT32 *Crgtab = cconvert->Cr_g_tab;
    register INT32 *Cbgtab = cconvert->Cb_g_tab;

    while (--num_rows >= 0) {
        inptr0 = input_buf[0][input_row];
        inptr1 = input_buf[1][input_row];
        inptr2 = input_buf[2][input_row];
        inptr3 = input_buf[3][input_row];
        input_row++;
        outptr = *output_buf++;
        for (col = 0; col < num_cols; col++) {
            y = GETJSAMPLE(inptr0[col]);
            cb = GETJSAMPLE(inptr1[col]);
            cr = GETJSAMPLE(inptr2[col]);
            outptr[0] = range_limit[MAXJSAMPLE - (y + Crrtab[cr])];
            outptr[1] = range_limit[MAXJSAMPLE - (y + ((int) RIGHT_SHIFT(Cbgtab[cb] + Crgtab[cr],
                                                                         SCALEBITS)))];
            outptr[2] = range_limit[MAXJSAMPLE - (y + Cbbtab[cb])];
            outptr[3] = inptr3[col];
            outptr += 4;
        }
    }
}

/* INK_LIGHT: how much light an ink of density i lets through, in units of 1/65280: it falls by slope
 * per step up to density 192, then to solid at density 255 */
#define INK_KNEE 192
#define INK_LIGHT(i, slope, solid)                                                   \
    ((i) < INK_KNEE ? 255 * 255 + 128 - (i) * (slope)                                \
                    : 255 * 256 - INK_KNEE * (slope) -                               \
                          (((i) - INK_KNEE) * (255 * 256 - INK_KNEE * (slope) - (solid)) + 31) / \
                              (MAXJSAMPLE - INK_KNEE))
#define INK_FACTOR(i, slope, solid) ((unsigned int) (INK_LIGHT(i, slope, solid) * 0x10101) >> 16)

/* FILL_INK_TABLES: the ten table entries for ink density i */
#define FILL_INK_TABLES(i) \
    cconvert->black_tab[i] = INK_LIGHT(i, 0xdf, 0);              \
    cconvert->cyan_r_tab[i] = INK_FACTOR(i, 0xce, 0);            \
    cconvert->cyan_g_tab[i] = INK_FACTOR(i, 0x5e, 153 * 255);    \
    cconvert->cyan_b_tab[i] = INK_FACTOR(i, 0, 244 * 255);       \
    cconvert->magenta_r_tab[i] = INK_FACTOR(i, 0x18, 208 * 255); \
    cconvert->magenta_g_tab[i] = INK_FACTOR(i, 0xba, 0);         \
    cconvert->magenta_b_tab[i] = INK_FACTOR(i, 0x84, 112 * 255); \
    cconvert->yellow_r_tab[i] = INK_FACTOR(i, 0, 256 * 255);     \
    cconvert->yellow_g_tab[i] = INK_FACTOR(i, 7, 245 * 255);     \
    cconvert->yellow_b_tab[i] = INK_FACTOR(i, 0xab, 28 * 255)

/* build_cmyk_rgb_table: builds the tables of the conversions from inks to RGB (name invented) */
static void build_cmyk_rgb_table(j_decompress_ptr cinfo)
{
    my_cconvert_ptr cconvert = (my_cconvert_ptr) cinfo->cconvert;
    int i;

    cconvert->black_tab = (unsigned int *) (*cinfo->mem->alloc_small)
        ((j_common_ptr) cinfo, JPOOL_IMAGE, (MAXJSAMPLE + 1) * sizeof(unsigned int));
    cconvert->cyan_r_tab = (unsigned int *) (*cinfo->mem->alloc_small)
        ((j_common_ptr) cinfo, JPOOL_IMAGE, (MAXJSAMPLE + 1) * sizeof(unsigned int));
    cconvert->cyan_g_tab = (unsigned int *) (*cinfo->mem->alloc_small)
        ((j_common_ptr) cinfo, JPOOL_IMAGE, (MAXJSAMPLE + 1) * sizeof(unsigned int));
    cconvert->cyan_b_tab = (unsigned int *) (*cinfo->mem->alloc_small)
        ((j_common_ptr) cinfo, JPOOL_IMAGE, (MAXJSAMPLE + 1) * sizeof(unsigned int));
    cconvert->magenta_r_tab = (unsigned int *) (*cinfo->mem->alloc_small)
        ((j_common_ptr) cinfo, JPOOL_IMAGE, (MAXJSAMPLE + 1) * sizeof(unsigned int));
    cconvert->magenta_g_tab = (unsigned int *) (*cinfo->mem->alloc_small)
        ((j_common_ptr) cinfo, JPOOL_IMAGE, (MAXJSAMPLE + 1) * sizeof(unsigned int));
    cconvert->magenta_b_tab = (unsigned int *) (*cinfo->mem->alloc_small)
        ((j_common_ptr) cinfo, JPOOL_IMAGE, (MAXJSAMPLE + 1) * sizeof(unsigned int));
    cconvert->yellow_r_tab = (unsigned int *) (*cinfo->mem->alloc_small)
        ((j_common_ptr) cinfo, JPOOL_IMAGE, (MAXJSAMPLE + 1) * sizeof(unsigned int));
    cconvert->yellow_g_tab = (unsigned int *) (*cinfo->mem->alloc_small)
        ((j_common_ptr) cinfo, JPOOL_IMAGE, (MAXJSAMPLE + 1) * sizeof(unsigned int));
    cconvert->yellow_b_tab = (unsigned int *) (*cinfo->mem->alloc_small)
        ((j_common_ptr) cinfo, JPOOL_IMAGE, (MAXJSAMPLE + 1) * sizeof(unsigned int));

    for (i = 0; i <= MAXJSAMPLE; i += 4) {
        FILL_INK_TABLES(i);
        FILL_INK_TABLES(i + 1);
        FILL_INK_TABLES(i + 2);
        FILL_INK_TABLES(i + 3);
    }
}

/* cmyk_rgb_convert: converts Adobe-style inverted CMYK to RGB (name invented) */
void cmyk_rgb_convert(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row,
                      JSAMPARRAY output_buf, int num_rows)
{
    my_cconvert_ptr cconvert = (my_cconvert_ptr) cinfo->cconvert;
    register unsigned int c, m, y, k;
    register JSAMPROW outptr;
    register JSAMPROW inptr0, inptr1, inptr2, inptr3;
    register JDIMENSION col;
    unsigned int *black_tab = cconvert->black_tab;
    unsigned int *cyan_r_tab = cconvert->cyan_r_tab;
    unsigned int *cyan_g_tab = cconvert->cyan_g_tab;
    unsigned int *cyan_b_tab = cconvert->cyan_b_tab;
    unsigned int *magenta_r_tab = cconvert->magenta_r_tab;
    unsigned int *magenta_g_tab = cconvert->magenta_g_tab;
    unsigned int *magenta_b_tab = cconvert->magenta_b_tab;
    unsigned int *yellow_r_tab = cconvert->yellow_r_tab;
    unsigned int *yellow_g_tab = cconvert->yellow_g_tab;
    unsigned int *yellow_b_tab = cconvert->yellow_b_tab;
    JDIMENSION num_cols = cinfo->output_width;

    while (--num_rows >= 0) {
        inptr0 = input_buf[0][input_row];
        inptr1 = input_buf[1][input_row];
        inptr2 = input_buf[2][input_row];
        inptr3 = input_buf[3][input_row];
        outptr = *output_buf++;
        input_row++;
        for (col = 0; col < num_cols; col++) {
            c = MAXJSAMPLE - GETJSAMPLE(inptr0[col]);
            m = MAXJSAMPLE - GETJSAMPLE(inptr1[col]);
            y = MAXJSAMPLE - GETJSAMPLE(inptr2[col]);
            k = MAXJSAMPLE - GETJSAMPLE(inptr3[col]);
            outptr[RGB_RED] = (JSAMPLE)
                ((((cyan_r_tab[c] * black_tab[k] >> 16) * magenta_r_tab[m] >> 16) * yellow_r_tab[y]) >> 24);
            outptr[RGB_GREEN] = (JSAMPLE)
                ((((magenta_g_tab[m] * black_tab[k] >> 16) * yellow_g_tab[y] >> 16) * cyan_g_tab[c]) >> 24);
            outptr[RGB_BLUE] = (JSAMPLE)
                ((((yellow_b_tab[y] * black_tab[k] >> 16) * cyan_b_tab[c] >> 16) * magenta_b_tab[m]) >> 24);
            outptr += RGB_PIXELSIZE;
        }
    }
}

/* ycck_rgb_convert: converts Adobe-style YCCK to RGB (name invented) */
void ycck_rgb_convert(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row,
                      JSAMPARRAY output_buf, int num_rows)
{
    my_cconvert_ptr cconvert = (my_cconvert_ptr) cinfo->cconvert;
    register int y, cb, cr;
    register unsigned int cyan, magenta, yellow, k;
    register JSAMPROW outptr;
    register JSAMPROW inptr0, inptr1, inptr2, inptr3;
    register JDIMENSION col;
    unsigned int *black_tab = cconvert->black_tab;
    unsigned int *cyan_r_tab = cconvert->cyan_r_tab;
    unsigned int *cyan_g_tab = cconvert->cyan_g_tab;
    unsigned int *cyan_b_tab = cconvert->cyan_b_tab;
    unsigned int *magenta_r_tab = cconvert->magenta_r_tab;
    unsigned int *magenta_g_tab = cconvert->magenta_g_tab;
    unsigned int *magenta_b_tab = cconvert->magenta_b_tab;
    unsigned int *yellow_r_tab = cconvert->yellow_r_tab;
    unsigned int *yellow_g_tab = cconvert->yellow_g_tab;
    unsigned int *yellow_b_tab = cconvert->yellow_b_tab;
    register int *Crrtab = cconvert->Cr_r_tab;
    register int *Cbbtab = cconvert->Cb_b_tab;
    register INT32 *Crgtab = cconvert->Cr_g_tab;
    register INT32 *Cbgtab = cconvert->Cb_g_tab;
    JDIMENSION num_cols = cinfo->output_width;
    register JSAMPLE *range_limit = cinfo->sample_range_limit;

    while (--num_rows >= 0) {
        inptr0 = input_buf[0][input_row];
        inptr1 = input_buf[1][input_row];
        inptr2 = input_buf[2][input_row];
        inptr3 = input_buf[3][input_row];
        outptr = *output_buf++;
        input_row++;
        for (col = 0; col < num_cols; col++) {
            y = GETJSAMPLE(inptr0[col]);
            cb = GETJSAMPLE(inptr1[col]);
            cr = GETJSAMPLE(inptr2[col]);
            cyan = range_limit[y + Crrtab[cr]];
            magenta = range_limit[y + ((int) RIGHT_SHIFT(Cbgtab[cb] + Crgtab[cr], SCALEBITS))];
            yellow = range_limit[y + Cbbtab[cb]];
            k = MAXJSAMPLE - GETJSAMPLE(inptr3[col]);
            outptr[RGB_RED] = (JSAMPLE)
                ((((cyan_r_tab[cyan] * black_tab[k] >> 16) * magenta_r_tab[magenta] >> 16) *
                  yellow_r_tab[yellow]) >> 24);
            outptr[RGB_GREEN] = (JSAMPLE)
                ((((magenta_g_tab[magenta] * black_tab[k] >> 16) * yellow_g_tab[yellow] >> 16) *
                  cyan_g_tab[cyan]) >> 24);
            outptr[RGB_BLUE] = (JSAMPLE)
                ((((yellow_b_tab[yellow] * black_tab[k] >> 16) * cyan_b_tab[cyan] >> 16) *
                  magenta_b_tab[magenta]) >> 24);
            outptr += RGB_PIXELSIZE;
        }
    }
}

/* start_pass_dcolor: an empty pass method (name from the release) */
void start_pass_dcolor(j_decompress_ptr cinfo)
{
}

/* jinit_color_deconverter: selects the output color conversion (name from the release) */
void jinit_color_deconverter(j_decompress_ptr cinfo)
{
    my_cconvert_ptr cconvert;
    int ci;

    cconvert = (my_cconvert_ptr) (*cinfo->mem->alloc_small)
        ((j_common_ptr) cinfo, JPOOL_IMAGE, sizeof(my_color_deconverter));
    cinfo->cconvert = (struct jpeg_color_deconverter *) cconvert;
    cconvert->pub.start_pass = start_pass_dcolor;

    switch (cinfo->jpeg_color_space) {
    case JCS_GRAYSCALE:
        if (cinfo->num_components != 1)
            ERREXIT(cinfo, JERR_BAD_J_COLORSPACE);
        break;
    case JCS_RGB:
    case JCS_YCbCr:
        if (cinfo->num_components != 3)
            ERREXIT(cinfo, JERR_BAD_J_COLORSPACE);
        break;
    case JCS_CMYK:
    case JCS_YCCK:
        if (cinfo->num_components != 4)
            ERREXIT(cinfo, JERR_BAD_J_COLORSPACE);
        break;
    default:
        if (cinfo->num_components < 1)
            ERREXIT(cinfo, JERR_BAD_J_COLORSPACE);
        break;
    }

    switch (cinfo->out_color_space) {
    case JCS_GRAYSCALE:
        cinfo->out_color_components = 1;
        if (cinfo->jpeg_color_space == JCS_GRAYSCALE || cinfo->jpeg_color_space == JCS_YCbCr) {
            cconvert->pub.color_convert = grayscale_convert;
            for (ci = 1; ci < cinfo->num_components; ci++)
                cinfo->comp_info[ci].component_needed = FALSE;
        } else
            ERREXIT(cinfo, JERR_CONVERSION_NOTIMPL);
        break;
    case JCS_RGB:
        cinfo->out_color_components = RGB_PIXELSIZE;
        if (cinfo->jpeg_color_space == JCS_YCbCr) {
            if (cinfo->dct_method == JDCT_ISLOW_MMX || cinfo->dct_method == JDCT_IFAST_MMX) {
                cconvert->pub.color_convert = ycc_rgb_convert_mmx;
                build_ycc_rgb_table(cinfo);
            } else {
                cconvert->pub.color_convert = ycc_rgb_convert;
                build_ycc_rgb_table(cinfo);
            }
        } else if (cinfo->jpeg_color_space == JCS_GRAYSCALE) {
            cconvert->pub.color_convert = gray_rgb_convert;
        } else if (cinfo->jpeg_color_space == JCS_RGB && RGB_PIXELSIZE == 3) {
            cconvert->pub.color_convert = null_convert;
        } else if (cinfo->jpeg_color_space == JCS_CMYK) {
            cconvert->pub.color_convert = cmyk_rgb_convert;
            build_cmyk_rgb_table(cinfo);
        } else if (cinfo->jpeg_color_space == JCS_YCCK) {
            cconvert->pub.color_convert = ycck_rgb_convert;
            build_ycc_rgb_table(cinfo);
            build_cmyk_rgb_table(cinfo);
        } else
            ERREXIT(cinfo, JERR_CONVERSION_NOTIMPL);
        break;
    case JCS_CMYK:
        cinfo->out_color_components = 4;
        if (cinfo->jpeg_color_space == JCS_YCCK) {
            cconvert->pub.color_convert = ycck_cmyk_convert;
            build_ycc_rgb_table(cinfo);
        } else if (cinfo->jpeg_color_space == JCS_CMYK) {
            cconvert->pub.color_convert = null_convert;
        } else
            ERREXIT(cinfo, JERR_CONVERSION_NOTIMPL);
        break;
    default:
        if (cinfo->out_color_space == cinfo->jpeg_color_space) {
            cinfo->out_color_components = cinfo->num_components;
            cconvert->pub.color_convert = null_convert;
        } else
            ERREXIT(cinfo, JERR_CONVERSION_NOTIMPL);
        break;
    }

    if (cinfo->quantize_colors)
        cinfo->output_components = 1;
    else
        cinfo->output_components = cinfo->out_color_components;
}
