/* pngset.c -- stores what the PNG reader found in the information structure */
#include "png_functions.h"

/* png_set_gAMA: the gamma of the file. Identified by its caller, the reader of the gAMA chunk, and
   by the bit it sets; the name is that of libpng. */
void png_set_gAMA(png_structp png_ptr, png_infop info_ptr, double file_gamma)
{
    if (png_ptr == NULL || info_ptr == NULL)
        return;
    info_ptr->gamma = (float)file_gamma;
    info_ptr->valid |= PNG_INFO_gAMA;
}

/* png_set_IHDR: size and format of the image. Identified by its warning about the width; the name is
   that of libpng. */
void png_set_IHDR(png_structp png_ptr, png_infop info_ptr, png_uint_32 width, png_uint_32 height,
    int bit_depth, int color_type, int interlace_type, int compression_type, int filter_type)
{
    int rowbytes_per_pixel;

    if (png_ptr == NULL || info_ptr == NULL)
        return;
    info_ptr->width = width;
    info_ptr->height = height;
    info_ptr->bit_depth = (png_byte)bit_depth;
    info_ptr->color_type = (png_byte)color_type;
    info_ptr->compression_type = (png_byte)compression_type;
    info_ptr->filter_type = (png_byte)filter_type;
    info_ptr->interlace_type = (png_byte)interlace_type;
    if (info_ptr->color_type == PNG_COLOR_TYPE_PALETTE)
        info_ptr->channels = 1;
    else if (info_ptr->color_type & PNG_COLOR_MASK_COLOR)
        info_ptr->channels = 3;
    else
        info_ptr->channels = 1;
    if (info_ptr->color_type & PNG_COLOR_MASK_ALPHA)
        info_ptr->channels++;
    info_ptr->pixel_depth = (png_byte)(info_ptr->channels * info_ptr->bit_depth);

    /* Whether the size of a row fits */
    rowbytes_per_pixel = (info_ptr->pixel_depth + 7) >> 3;
    if (width > PNG_MAX_UINT / rowbytes_per_pixel) {
        png_warning(png_ptr, "Width too large to process image data; rowbytes will overflow.");
        info_ptr->rowbytes = 0;
    } else
        info_ptr->rowbytes = (info_ptr->width * info_ptr->pixel_depth + 7) >> 3;
}

/* png_set_PLTE: the palette. Identified by its caller, the reader of the PLTE chunk; the name is that
   of libpng. */
void png_set_PLTE(png_structp png_ptr, png_infop info_ptr, png_colorp palette, int num_palette)
{
    if (png_ptr == NULL || info_ptr == NULL)
        return;
    info_ptr->palette = palette;
    info_ptr->num_palette = (png_uint_16)num_palette;
    info_ptr->valid |= PNG_INFO_PLTE;
}

/* png_set_sRGB: the rendering intent of an sRGB image. Identified by its caller and by the bit it
   sets; the name is that of libpng. */
void png_set_sRGB(png_structp png_ptr, png_infop info_ptr, int intent)
{
    if (png_ptr == NULL || info_ptr == NULL)
        return;
    info_ptr->srgb_intent = (png_byte)intent;
    info_ptr->valid |= PNG_INFO_sRGB;
}

/* png_set_sRGB_gAMA_and_cHRM: the intent and the gamma 1/2.2 that goes with it. Identified by its
   caller, the reader of the sRGB chunk; the name is that of libpng. */
void png_set_sRGB_gAMA_and_cHRM(png_structp png_ptr, png_infop info_ptr, int intent)
{
    if (png_ptr == NULL || info_ptr == NULL)
        return;
    png_set_sRGB(png_ptr, info_ptr, intent);
    png_set_gAMA(png_ptr, info_ptr, (float).45455);
}

/* png_set_tRNS: the transparent colours. Identified by its caller, the reader of the tRNS chunk; the
   name is that of libpng. */
void png_set_tRNS(png_structp png_ptr, png_infop info_ptr, png_bytep trans, int num_trans,
    png_color_16p trans_values)
{
    if (png_ptr == NULL || info_ptr == NULL)
        return;
    if (trans != NULL)
        info_ptr->trans = trans;
    if (trans_values != NULL) {
        info_ptr->trans_values = *trans_values;
        if (num_trans == 0)
            num_trans = 1;
    }
    info_ptr->num_trans = (png_uint_16)num_trans;
    info_ptr->valid |= PNG_INFO_tRNS;
}
