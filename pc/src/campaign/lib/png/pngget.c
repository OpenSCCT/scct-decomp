/* pngget.c -- libpng 1.0.5: what the reader found out about an image (the public pngget.c) */
#include "png_read.h"

#define PNG_INFO_gAMA 0x0001
#define PNG_INFO_PLTE 0x0008
#define PNG_INFO_tRNS 0x0010
#define PNG_INFO_sRGB 0x0800
#define PNG_MAX_UINT ((png_uint_32)0x7fffffffL)

#define PNG_COLOR_MASK_COLOR 2
#define PNG_COLOR_MASK_ALPHA 4
#define PNG_COLOR_TYPE_PALETTE 3

/* png_get_valid: whether the image has the chunks that the flag names. */
png_uint_32 png_get_valid(png_structp png_ptr, png_infop info_ptr, png_uint_32 flag)
{
    if (png_ptr != NULL && info_ptr != NULL)
        return (info_ptr->valid & flag);
    else
        return (0);
}

/* png_get_rowbytes: how many bytes a row takes. */
png_uint_32 png_get_rowbytes(png_structp png_ptr, png_infop info_ptr)
{
    if (png_ptr != NULL && info_ptr != NULL)
        return (info_ptr->rowbytes);
    else
        return (0);
}

/* png_get_channels: how many channels a pixel has. */
png_byte png_get_channels(png_structp png_ptr, png_infop info_ptr)
{
    if (png_ptr != NULL && info_ptr != NULL)
        return (info_ptr->channels);
    else
        return (0);
}

/* png_get_gAMA: the gamma value of the file. */
png_uint_32 png_get_gAMA(png_structp png_ptr, png_infop info_ptr, double *file_gamma)
{
    if (png_ptr != NULL && info_ptr != NULL && (info_ptr->valid & PNG_INFO_gAMA) &&
        file_gamma != NULL) {
        *file_gamma = (double)info_ptr->gamma;
        return (PNG_INFO_gAMA);
    }
    return (0);
}

/* png_get_sRGB: the rendering intent of the file. */
png_uint_32 png_get_sRGB(png_structp png_ptr, png_infop info_ptr, int *file_srgb_intent)
{
    if (png_ptr != NULL && info_ptr != NULL && (info_ptr->valid & PNG_INFO_sRGB) &&
        file_srgb_intent != NULL) {
        *file_srgb_intent = (int)info_ptr->srgb_intent;
        return (PNG_INFO_sRGB);
    }
    return (0);
}

/* png_get_IHDR: the size and the format of the image. */
png_uint_32 png_get_IHDR(png_structp png_ptr, png_infop info_ptr, png_uint_32 *width,
    png_uint_32 *height, int *bit_depth, int *color_type, int *interlace_type,
    int *compression_type, int *filter_type)
{
    if (png_ptr != NULL && info_ptr != NULL && width != NULL && height != NULL &&
        bit_depth != NULL && color_type != NULL) {
        int pixel_depth, channels;
        png_uint_32 rowbytes_per_pixel;

        *width = info_ptr->width;
        *height = info_ptr->height;
        *bit_depth = info_ptr->bit_depth;
        *color_type = info_ptr->color_type;
        if (compression_type != NULL)
            *compression_type = info_ptr->compression_type;
        if (filter_type != NULL)
            *filter_type = info_ptr->filter_type;
        if (interlace_type != NULL)
            *interlace_type = info_ptr->interlace_type;

        /* A row that is too wide would overflow the count of its bytes. */
        if (*color_type == PNG_COLOR_TYPE_PALETTE)
            channels = 1;
        else if (*color_type & PNG_COLOR_MASK_COLOR)
            channels = 3;
        else
            channels = 1;
        if (*color_type & PNG_COLOR_MASK_ALPHA)
            channels++;
        pixel_depth = *bit_depth * channels;
        rowbytes_per_pixel = (pixel_depth + 7) >> 3;
        if (*width > PNG_MAX_UINT / rowbytes_per_pixel)
            png_warning(png_ptr, "Width too large for libpng to process image data.");
        return (1);
    }
    return (0);
}

/* png_get_PLTE: the palette of the image. */
png_uint_32 png_get_PLTE(png_structp png_ptr, png_infop info_ptr, png_colorp *palette,
    int *num_palette)
{
    if (png_ptr != NULL && info_ptr != NULL && (info_ptr->valid & PNG_INFO_PLTE) &&
        palette != NULL) {
        *palette = info_ptr->palette;
        *num_palette = info_ptr->num_palette;
        return (PNG_INFO_PLTE);
    }
    return (0);
}

/* png_get_tRNS: the transparent colours of the image. */
png_uint_32 png_get_tRNS(png_structp png_ptr, png_infop info_ptr, png_bytep *trans,
    int *num_trans, png_color_16p *trans_values)
{
    png_uint_32 retval = 0;

    if (png_ptr != NULL && info_ptr != NULL && (info_ptr->valid & PNG_INFO_tRNS)) {
        if (info_ptr->color_type == PNG_COLOR_TYPE_PALETTE) {
            if (trans != NULL) {
                *trans = info_ptr->trans;
                retval |= PNG_INFO_tRNS;
            }
            if (trans_values != NULL)
                *trans_values = &(info_ptr->trans_values);
        }
        else {
            if (trans_values != NULL) {
                *trans_values = &(info_ptr->trans_values);
                retval |= PNG_INFO_tRNS;
            }
            if (trans != NULL)
                *trans = NULL;
        }
        if (num_trans != NULL) {
            *num_trans = info_ptr->num_trans;
            retval |= PNG_INFO_tRNS;
        }
    }
    return (retval);
}
