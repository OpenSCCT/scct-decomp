/* pngtrans.c -- libpng 1.0.5: transformations that reading and writing share (the public pngtrans.c) */
#include "png_read.h"

#define PNG_COLOR_MASK_COLOR 2
#define PNG_COLOR_TYPE_GRAY 0
#define PNG_COLOR_TYPE_RGB 2
#define PNG_COLOR_TYPE_RGB_ALPHA 6

#ifndef PNG_FILLER
#define PNG_FILLER 0x8000
#endif
#define PNG_FLAG_FILLER_AFTER 0x0080

/* png_set_bgr: asks for blue, green, red in place of red, green, blue. */
void png_set_bgr(png_structp png_ptr)
{
    png_ptr->transformations |= PNG_BGR;
}

/* png_set_swap: asks for 16-bit values with the low byte first. */
void png_set_swap(png_structp png_ptr)
{
    if (png_ptr->bit_depth == 16)
        png_ptr->transformations |= PNG_SWAP_BYTES;
}

/* png_set_packing: asks for one byte a pixel where the file packs several into one. */
void png_set_packing(png_structp png_ptr)
{
    if (png_ptr->bit_depth < 8) {
        png_ptr->transformations |= PNG_PACK;
        png_ptr->usr_bit_depth = 8;
    }
}

/* png_set_interlace_handling: asks the library to take care of interlacing; returns the passes. */
int png_set_interlace_handling(png_structp png_ptr)
{
    if (png_ptr->interlaced) {
        png_ptr->transformations |= PNG_INTERLACE;
        return (7);
    }

    return (1);
}

/* png_set_filler: asks for a filler byte before or behind every pixel. */
void png_set_filler(png_structp png_ptr, png_uint_32 filler, int filler_loc)
{
    png_ptr->transformations |= PNG_FILLER;
    png_ptr->filler = (png_byte)filler;
    if (filler_loc == PNG_FILLER_AFTER)
        png_ptr->flags |= PNG_FLAG_FILLER_AFTER;
    else
        png_ptr->flags &= ~PNG_FLAG_FILLER_AFTER;

    if (png_ptr->color_type == PNG_COLOR_TYPE_RGB)
        png_ptr->usr_channels = 4;

    if (png_ptr->color_type == PNG_COLOR_TYPE_GRAY && png_ptr->bit_depth >= 8)
        png_ptr->usr_channels = 2;
}

/* png_do_swap: swaps the bytes of the 16-bit values of a row. */
void png_do_swap(png_row_infop row_info, png_bytep row)
{
    if (row_info->bit_depth == 16) {
        png_bytep rp = row;
        png_uint_32 i;
        png_uint_32 istop = row_info->width * row_info->channels;

        for (i = 0; i < istop; i++, rp += 2) {
            png_byte t = *rp;
            *rp = *(rp + 1);
            *(rp + 1) = t;
        }
    }
}

/* png_do_bgr: swaps red and blue in a row. */
void png_do_bgr(png_row_infop row_info, png_bytep row)
{
    if (row_info->color_type & PNG_COLOR_MASK_COLOR) {
        png_uint_32 row_width = row_info->width;
        if (row_info->bit_depth == 8) {
            if (row_info->color_type == PNG_COLOR_TYPE_RGB) {
                png_bytep rp;
                png_uint_32 i;

                for (i = 0, rp = row; i < row_width; i++, rp += 3) {
                    png_byte save = *rp;
                    *rp = *(rp + 2);
                    *(rp + 2) = save;
                }
            }
            else if (row_info->color_type == PNG_COLOR_TYPE_RGB_ALPHA) {
                png_bytep rp;
                png_uint_32 i;

                for (i = 0, rp = row; i < row_width; i++, rp += 4) {
                    png_byte save = *rp;
                    *rp = *(rp + 2);
                    *(rp + 2) = save;
                }
            }
        }
        else if (row_info->bit_depth == 16) {
            if (row_info->color_type == PNG_COLOR_TYPE_RGB) {
                png_bytep rp;
                png_uint_32 i;

                for (i = 0, rp = row; i < row_width; i++, rp += 6) {
                    png_byte save = *rp;
                    *rp = *(rp + 4);
                    *(rp + 4) = save;
                    save = *(rp + 1);
                    *(rp + 1) = *(rp + 5);
                    *(rp + 5) = save;
                }
            }
            else if (row_info->color_type == PNG_COLOR_TYPE_RGB_ALPHA) {
                png_bytep rp;
                png_uint_32 i;

                for (i = 0, rp = row; i < row_width; i++, rp += 8) {
                    png_byte save = *rp;
                    *rp = *(rp + 4);
                    *(rp + 4) = save;
                    save = *(rp + 1);
                    *(rp + 1) = *(rp + 5);
                    *(rp + 5) = save;
                }
            }
        }
    }
}
