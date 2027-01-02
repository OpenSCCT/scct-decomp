/* pngrtran.c -- turns the rows of a PNG image into the format the user asked for */
#include "png_functions.h"

/* png_set_gamma: gamma of the screen and of the file. Identified by the two values it stores; the
   name is that of libpng. */
void png_set_gamma(png_structp png_ptr, double scrn_gamma, double file_gamma)
{
    if (fabs(scrn_gamma * file_gamma - 1.0) > PNG_GAMMA_THRESHOLD)
        png_ptr->transformations |= PNG_GAMMA;
    png_ptr->gamma = (float)file_gamma;
    png_ptr->screen_gamma = (float)scrn_gamma;
}

/* png_set_expand: asks for the expansion of every pixel format. Identified by its
   place among the functions that set a transformation; the name is that of libpng. */
void png_set_expand(png_structp png_ptr)
{
    png_ptr->transformations |= PNG_EXPAND;
}

/* png_set_palette_to_rgb: asks for the expansion of palettes. Identified by its
   place among the functions that set a transformation; the name is that of libpng. */
void png_set_palette_to_rgb(png_structp png_ptr)
{
    png_ptr->transformations |= PNG_EXPAND;
}

/* png_set_gray_1_2_4_to_8: asks for the expansion of small grays. Identified by its
   place among the functions that set a transformation; the name is that of libpng. */
void png_set_gray_1_2_4_to_8(png_structp png_ptr)
{
    png_ptr->transformations |= PNG_EXPAND;
}

/* png_set_tRNS_to_alpha: asks for the expansion of transparency. Identified by its
   place among the functions that set a transformation; the name is that of libpng. */
void png_set_tRNS_to_alpha(png_structp png_ptr)
{
    png_ptr->transformations |= PNG_EXPAND;
}

/* png_read_transform_info: the format of the image after the transformations. Identified by what it
   changes in the information structure; the name is that of libpng. */
void png_read_transform_info(png_structp png_ptr, png_infop info_ptr)
{
    if (png_ptr->transformations & PNG_EXPAND) {
        if (info_ptr->color_type == PNG_COLOR_TYPE_PALETTE) {
            if (png_ptr->num_trans)
                info_ptr->color_type = PNG_COLOR_TYPE_RGB_ALPHA;
            else
                info_ptr->color_type = PNG_COLOR_TYPE_RGB;
            info_ptr->bit_depth = 8;
            info_ptr->num_trans = 0;
        } else {
            if (png_ptr->num_trans)
                info_ptr->color_type |= PNG_COLOR_MASK_ALPHA;
            if (info_ptr->bit_depth < 8)
                info_ptr->bit_depth = 8;
            info_ptr->num_trans = 0;
        }
    }

    if (png_ptr->transformations & PNG_GAMMA)
        info_ptr->gamma = png_ptr->gamma;

    if ((png_ptr->transformations & PNG_16_TO_8) && (info_ptr->bit_depth == 16))
        info_ptr->bit_depth = 8;

    if (png_ptr->transformations & PNG_DITHER) {
        if (((info_ptr->color_type == PNG_COLOR_TYPE_RGB) ||
                (info_ptr->color_type == PNG_COLOR_TYPE_RGB_ALPHA)) &&
            png_ptr->palette_lookup && info_ptr->bit_depth == 8)
            info_ptr->color_type = PNG_COLOR_TYPE_PALETTE;
    }

    if ((png_ptr->transformations & PNG_PACK) && (info_ptr->bit_depth < 8))
        info_ptr->bit_depth = 8;

    if (info_ptr->color_type == PNG_COLOR_TYPE_PALETTE)
        info_ptr->channels = 1;
    else if (info_ptr->color_type & PNG_COLOR_MASK_COLOR)
        info_ptr->channels = 3;
    else
        info_ptr->channels = 1;

    if (info_ptr->color_type & PNG_COLOR_MASK_ALPHA)
        info_ptr->channels++;

    if ((png_ptr->transformations & PNG_FILLER) &&
        ((info_ptr->color_type == PNG_COLOR_TYPE_RGB) ||
            (info_ptr->color_type == PNG_COLOR_TYPE_GRAY)))
        info_ptr->channels++;

    info_ptr->pixel_depth = (png_byte)(info_ptr->channels * info_ptr->bit_depth);
    info_ptr->rowbytes = ((info_ptr->width * info_ptr->pixel_depth + 7) >> 3);
}

/* png_do_unpack: one byte for each pixel of less than eight bits. Identified by its caller and its
   shifts; the name is that of libpng. */
void png_do_unpack(png_row_infop row_info, png_bytep row)
{
    if (row_info->bit_depth < 8) {
        png_uint_32 i;
        png_uint_32 row_width = row_info->width;

        switch (row_info->bit_depth) {
        case 1: {
            png_bytep sp = row + (png_size_t)((row_width - 1) >> 3);
            png_bytep dp = row + (png_size_t)row_width - 1;
            png_uint_32 shift = 7 - ((row_width - 1) & 7);

            for (i = 0; i < row_width; i++) {
                *dp = (png_byte)((*sp >> shift) & 1);
                if (shift == 7) {
                    shift = 0;
                    sp--;
                } else
                    shift++;
                dp--;
            }
            break;
        }
        case 2: {
            png_bytep sp = row + (png_size_t)((row_width - 1) >> 2);
            png_bytep dp = row + (png_size_t)row_width - 1;
            png_uint_32 shift = 6 - (((row_width - 1) & 3) << 1);

            for (i = 0; i < row_width; i++) {
                *dp = (png_byte)((*sp >> shift) & 3);
                if (shift == 6) {
                    shift = 0;
                    sp--;
                } else
                    shift += 2;
                dp--;
            }
            break;
        }
        case 4: {
            png_bytep sp = row + (png_size_t)((row_width - 1) >> 1);
            png_bytep dp = row + (png_size_t)row_width - 1;
            png_uint_32 shift = 4 - (((row_width - 1) & 1) << 2);

            for (i = 0; i < row_width; i++) {
                *dp = (png_byte)((*sp >> shift) & 0xf);
                if (shift == 4) {
                    shift = 0;
                    sp--;
                } else
                    shift = 4;
                dp--;
            }
            break;
        }
        }
        row_info->bit_depth = 8;
        row_info->pixel_depth = (png_byte)(8 * row_info->channels);
        row_info->rowbytes = row_width * row_info->channels;
    }
}

/* png_do_unshift: shifts the pixels down to their significant bits. Identified by its caller and its
   masks; the name is that of libpng. */
void png_do_unshift(png_row_infop row_info, png_bytep row, png_color_8p sig_bits)
{
    if (row_info->color_type != PNG_COLOR_TYPE_PALETTE) {
        int shift[4];
        int channels = 0;
        int c;
        png_uint_16 value = 0;
        png_uint_32 row_width = row_info->width;

        if (row_info->color_type & PNG_COLOR_MASK_COLOR) {
            shift[channels++] = row_info->bit_depth - sig_bits->red;
            shift[channels++] = row_info->bit_depth - sig_bits->green;
            shift[channels++] = row_info->bit_depth - sig_bits->blue;
        } else {
            shift[channels++] = row_info->bit_depth - sig_bits->gray;
        }
        if (row_info->color_type & PNG_COLOR_MASK_ALPHA) {
            shift[channels++] = row_info->bit_depth - sig_bits->alpha;
        }

        for (c = 0; c < channels; c++) {
            if (shift[c] <= 0)
                shift[c] = 0;
            else
                value = 1;
        }

        if (!value)
            return;

        switch (row_info->bit_depth) {
        case 2: {
            png_bytep bp;
            png_uint_32 i;
            png_uint_32 istop = row_info->rowbytes;

            for (bp = row, i = 0; i < istop; i++) {
                *bp >>= 1;
                *bp++ &= 0x55;
            }
            break;
        }
        case 4: {
            png_bytep bp = row;
            png_uint_32 i;
            png_uint_32 istop = row_info->rowbytes;
            png_byte mask = (png_byte)((((int)0xf0 >> shift[0]) & (int)0xf0) |
                (png_byte)((int)0xf >> shift[0]));

            for (i = 0; i < istop; i++) {
                *bp >>= shift[0];
                *bp++ &= mask;
            }
            break;
        }
        case 8: {
            png_bytep bp = row;
            png_uint_32 i;
            png_uint_32 istop = row_width * channels;

            for (i = 0; i < istop; i++)
                *bp++ >>= shift[i % channels];
            break;
        }
        case 16: {
            png_bytep bp = row;
            png_uint_32 i;
            png_uint_32 istop = channels * row_width;

            for (i = 0; i < istop; i++) {
                value = (png_uint_16)((*bp << 8) + *(bp + 1));
                value >>= shift[i % channels];
                *bp++ = (png_byte)(value >> 8);
                *bp++ = (png_byte)(value & 0xff);
            }
            break;
        }
        }
    }
}

/* png_do_chop: keeps the upper byte of 16-bit samples. Identified by its caller; the name is that of
   libpng. */
void png_do_chop(png_row_infop row_info, png_bytep row)
{
    if (row_info->bit_depth == 16) {
        png_bytep sp = row;
        png_bytep dp = row;
        png_uint_32 i;
        png_uint_32 istop = row_info->width * row_info->channels;

        for (i = 0; i < istop; i++, sp += 2, dp++)
            *dp = *sp;
        row_info->bit_depth = 8;
        row_info->pixel_depth = (png_byte)(8 * row_info->channels);
        row_info->rowbytes = row_info->width * row_info->channels;
    }
}

/* png_do_read_filler: adds a filler channel before or after the pixels. Identified by its caller and
   the flag it tests; the name is that of libpng. */
void png_do_read_filler(png_row_infop row_info, png_bytep row, png_uint_32 filler,
    png_uint_32 flags)
{
    png_uint_32 i;
    png_uint_32 row_width = row_info->width;
    png_byte hi_filler = (png_byte)((filler >> 8) & 0xff);
    png_byte lo_filler = (png_byte)(filler & 0xff);

    if (row_info->color_type == PNG_COLOR_TYPE_GRAY) {
        if (row_info->bit_depth == 8) {
            if (flags & PNG_FLAG_FILLER_AFTER) {
                png_bytep sp = row + (png_size_t)row_width;
                png_bytep dp = sp + (png_size_t)row_width;

                for (i = 1; i < row_width; i++) {
                    *(--dp) = lo_filler;
                    *(--dp) = *(--sp);
                }
                *(--dp) = lo_filler;
                row_info->channels = 2;
                row_info->pixel_depth = 16;
                row_info->rowbytes = row_width * 2;
            } else {
                png_bytep sp = row + (png_size_t)row_width;
                png_bytep dp = sp + (png_size_t)row_width;

                for (i = 0; i < row_width; i++) {
                    *(--dp) = *(--sp);
                    *(--dp) = lo_filler;
                }
                row_info->channels = 2;
                row_info->pixel_depth = 16;
                row_info->rowbytes = row_width * 2;
            }
        } else if (row_info->bit_depth == 16) {
            if (flags & PNG_FLAG_FILLER_AFTER) {
                png_bytep sp = row + (png_size_t)row_width;
                png_bytep dp = sp + (png_size_t)row_width;

                for (i = 1; i < row_width; i++) {
                    *(--dp) = hi_filler;
                    *(--dp) = lo_filler;
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                }
                *(--dp) = hi_filler;
                *(--dp) = lo_filler;
                row_info->channels = 2;
                row_info->pixel_depth = 32;
                row_info->rowbytes = row_width * 4;
            } else {
                png_bytep sp = row + (png_size_t)row_width;
                png_bytep dp = sp + (png_size_t)row_width;

                for (i = 0; i < row_width; i++) {
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = hi_filler;
                    *(--dp) = lo_filler;
                }
                row_info->channels = 2;
                row_info->pixel_depth = 32;
                row_info->rowbytes = row_width * 4;
            }
        }
    } else if (row_info->color_type == PNG_COLOR_TYPE_RGB) {
        if (row_info->bit_depth == 8) {
            if (flags & PNG_FLAG_FILLER_AFTER) {
                png_bytep sp = row + (png_size_t)row_width * 3;
                png_bytep dp = sp + (png_size_t)row_width;

                for (i = 1; i < row_width; i++) {
                    *(--dp) = lo_filler;
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                }
                *(--dp) = lo_filler;
                row_info->channels = 4;
                row_info->pixel_depth = 32;
                row_info->rowbytes = row_width * 4;
            } else {
                png_bytep sp = row + (png_size_t)row_width * 3;
                png_bytep dp = sp + (png_size_t)row_width;

                for (i = 0; i < row_width; i++) {
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = lo_filler;
                }
                row_info->channels = 4;
                row_info->pixel_depth = 32;
                row_info->rowbytes = row_width * 4;
            }
        } else if (row_info->bit_depth == 16) {
            if (flags & PNG_FLAG_FILLER_AFTER) {
                png_bytep sp = row + (png_size_t)row_width * 3;
                png_bytep dp = sp + (png_size_t)row_width;

                for (i = 1; i < row_width; i++) {
                    *(--dp) = hi_filler;
                    *(--dp) = lo_filler;
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                }
                *(--dp) = hi_filler;
                *(--dp) = lo_filler;
                row_info->channels = 4;
                row_info->pixel_depth = 64;
                row_info->rowbytes = row_width * 8;
            } else {
                png_bytep sp = row + (png_size_t)row_width * 3;
                png_bytep dp = sp + (png_size_t)row_width;

                for (i = 0; i < row_width; i++) {
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = hi_filler;
                    *(--dp) = lo_filler;
                }
                row_info->channels = 4;
                row_info->pixel_depth = 64;
                row_info->rowbytes = row_width * 8;
            }
        }
    }
}

/* png_build_grayscale_palette: a palette of even steps of gray. Identified by its steps; the name is
   that of libpng. */
void png_build_grayscale_palette(int bit_depth, png_colorp palette)
{
    int num_palette;
    int color_inc;
    int i;
    int v;

    if (palette == NULL)
        return;

    switch (bit_depth) {
    case 1:
        num_palette = 2;
        color_inc = 0xff;
        break;
    case 2:
        num_palette = 4;
        color_inc = 0x55;
        break;
    case 4:
        num_palette = 16;
        color_inc = 0x11;
        break;
    case 8:
        num_palette = 256;
        color_inc = 1;
        break;
    default:
        num_palette = 0;
        color_inc = 0;
        break;
    }

    for (i = 0, v = 0; i < num_palette; i++, v += color_inc) {
        palette[i].red = (png_byte)v;
        palette[i].green = (png_byte)v;
        palette[i].blue = (png_byte)v;
    }
}

/* Takes a sample of 16 bits at sp through the gamma table */
#define GAMMA_16(sp) \
    v = gamma_16_table[*((sp) + 1) >> gamma_shift][*(sp)]; \
    *(sp) = (png_byte)((v >> 8) & 0xff); \
    *((sp) + 1) = (png_byte)(v & 0xff)

/* png_do_gamma: corrects the gamma of the samples with tables. Identified by its caller; the name is
   that of libpng. */
void png_do_gamma(png_row_infop row_info, png_bytep row, png_bytep gamma_table,
    png_uint_16pp gamma_16_table, int gamma_shift)
{
    png_bytep sp;
    png_uint_32 i;
    png_uint_32 row_width = row_info->width;

    if (((row_info->bit_depth <= 8 && gamma_table != NULL) ||
            (row_info->bit_depth == 16 && gamma_16_table != NULL))) {
        switch (row_info->color_type) {
        case PNG_COLOR_TYPE_RGB:
            if (row_info->bit_depth == 8) {
                sp = row;
                for (i = 0; i < row_width; i++) {
                    *sp = gamma_table[*sp];
                    sp++;
                    *sp = gamma_table[*sp];
                    sp++;
                    *sp = gamma_table[*sp];
                    sp++;
                }
            } else {
                sp = row;
                for (i = 0; i < row_width; i++) {
                    png_uint_16 v;

                    GAMMA_16(sp);
                    sp += 2;
                    GAMMA_16(sp);
                    sp += 2;
                    GAMMA_16(sp);
                    sp += 2;
                }
            }
            break;
        case PNG_COLOR_TYPE_RGB_ALPHA:
            if (row_info->bit_depth == 8) {
                sp = row;
                for (i = 0; i < row_width; i++) {
                    *sp = gamma_table[*sp];
                    sp++;
                    *sp = gamma_table[*sp];
                    sp++;
                    *sp = gamma_table[*sp];
                    sp++;
                    sp++;
                }
            } else {
                sp = row;
                for (i = 0; i < row_width; i++) {
                    png_uint_16 v;

                    GAMMA_16(sp);
                    sp += 2;
                    GAMMA_16(sp);
                    sp += 2;
                    GAMMA_16(sp);
                    sp += 4;
                }
            }
            break;
        case PNG_COLOR_TYPE_GRAY_ALPHA:
            if (row_info->bit_depth == 8) {
                sp = row;
                for (i = 0; i < row_width; i++) {
                    *sp = gamma_table[*sp];
                    sp += 2;
                }
            } else {
                sp = row;
                for (i = 0; i < row_width; i++) {
                    png_uint_16 v;

                    GAMMA_16(sp);
                    sp += 4;
                }
            }
            break;
        case PNG_COLOR_TYPE_GRAY:
            if (row_info->bit_depth == 2) {
                sp = row;
                for (i = 0; i < row_width; i += 4) {
                    int a = *sp & 0xc0;
                    int b = *sp & 0x30;
                    int c = *sp & 0x0c;
                    int d = *sp & 0x03;

                    *sp = (png_byte)(
                        ((((int)gamma_table[a | (a >> 2) | (a >> 4) | (a >> 6)])) & 0xc0) |
                        ((((int)gamma_table[(b << 2) | b | (b >> 2) | (b >> 4)]) >> 2) & 0x30) |
                        ((((int)gamma_table[(c << 4) | (c << 2) | c | (c >> 2)]) >> 4) & 0x0c) |
                        ((((int)gamma_table[(d << 6) | (d << 4) | (d << 2) | d]) >> 6)));
                    sp++;
                }
            }
            if (row_info->bit_depth == 4) {
                sp = row;
                for (i = 0; i < row_width; i += 2) {
                    int msb = *sp & 0xf0;
                    int lsb = *sp & 0x0f;

                    *sp = (png_byte)((((int)gamma_table[msb | (msb >> 4)]) & 0xf0) |
                        (((int)gamma_table[(lsb << 4) | lsb]) >> 4));
                    sp++;
                }
            } else if (row_info->bit_depth == 8) {
                sp = row;
                for (i = 0; i < row_width; i++) {
                    *sp = gamma_table[*sp];
                    sp++;
                }
            } else if (row_info->bit_depth == 16) {
                sp = row;
                for (i = 0; i < row_width; i++) {
                    png_uint_16 v;

                    GAMMA_16(sp);
                    sp += 2;
                }
            }
            break;
        }
    }
}

/* png_do_expand_palette: turns palette entries into colours. Identified by its caller; the name is
   that of libpng. */
void png_do_expand_palette(png_row_infop row_info, png_bytep row, png_colorp palette,
    png_bytep trans, int num_trans)
{
    int shift, value;
    png_bytep sp, dp;
    png_uint_32 i;
    png_uint_32 row_width = row_info->width;

    if (row_info->color_type == PNG_COLOR_TYPE_PALETTE) {
        if (row_info->bit_depth < 8) {
            switch (row_info->bit_depth) {
            case 1:
                sp = row + (png_size_t)((row_width - 1) >> 3);
                dp = row + (png_size_t)row_width - 1;
                shift = 7 - (int)((row_width + 7) & 7);
                for (i = 0; i < row_width; i++) {
                    if ((*sp >> shift) & 1)
                        *dp = 1;
                    else
                        *dp = 0;
                    if (shift == 7) {
                        shift = 0;
                        sp--;
                    } else
                        shift++;
                    dp--;
                }
                break;
            case 2:
                sp = row + (png_size_t)((row_width - 1) >> 2);
                dp = row + (png_size_t)row_width - 1;
                shift = (int)((3 - ((row_width + 3) & 3)) << 1);
                for (i = 0; i < row_width; i++) {
                    value = (*sp >> shift) & 3;
                    *dp = (png_byte)value;
                    if (shift == 6) {
                        shift = 0;
                        sp--;
                    } else
                        shift += 2;
                    dp--;
                }
                break;
            case 4:
                sp = row + (png_size_t)((row_width - 1) >> 1);
                dp = row + (png_size_t)row_width - 1;
                shift = (int)((row_width & 1) << 2);
                for (i = 0; i < row_width; i++) {
                    value = (*sp >> shift) & 0xf;
                    *dp = (png_byte)value;
                    if (shift == 4) {
                        shift = 0;
                        sp--;
                    } else
                        shift += 4;
                    dp--;
                }
                break;
            }
            row_info->bit_depth = 8;
            row_info->pixel_depth = 8;
            row_info->rowbytes = row_width;
        }
        switch (row_info->bit_depth) {
        case 8:
            if (trans != NULL) {
                sp = row + (png_size_t)row_width - 1;
                dp = row + (png_size_t)(row_width << 2) - 1;

                for (i = 0; i < row_width; i++) {
                    if ((int)(*sp) >= num_trans)
                        *dp-- = 0xff;
                    else
                        *dp-- = trans[*sp];
                    *dp-- = palette[*sp].blue;
                    *dp-- = palette[*sp].green;
                    *dp-- = palette[*sp].red;
                    sp--;
                }
                row_info->bit_depth = 8;
                row_info->pixel_depth = 32;
                row_info->rowbytes = row_width * 4;
                row_info->color_type = 6;
                row_info->channels = 4;
            } else {
                sp = row + (png_size_t)row_width - 1;
                dp = row + (png_size_t)(row_width * 3) - 1;

                for (i = 0; i < row_width; i++) {
                    *dp-- = palette[*sp].blue;
                    *dp-- = palette[*sp].green;
                    *dp-- = palette[*sp].red;
                    sp--;
                }
                row_info->bit_depth = 8;
                row_info->pixel_depth = 24;
                row_info->rowbytes = row_width * 3;
                row_info->color_type = 2;
                row_info->channels = 3;
            }
            break;
        }
    }
}

/* png_do_expand: eight bits for small gray pixels, and an alpha channel for a transparent colour.
   Identified by its caller; the name is that of libpng. */
void png_do_expand(png_row_infop row_info, png_bytep row, png_color_16p trans_value)
{
    int shift, value;
    png_bytep sp, dp;
    png_uint_32 i;
    png_uint_32 row_width = row_info->width;

    if (row_info->color_type == PNG_COLOR_TYPE_GRAY) {
        png_uint_16 gray = trans_value ? trans_value->gray : 0;

        if (row_info->bit_depth < 8) {
            switch (row_info->bit_depth) {
            case 1:
                gray *= 0xff;
                sp = row + (png_size_t)((row_width - 1) >> 3);
                dp = row + (png_size_t)row_width - 1;
                shift = 7 - (int)((row_width + 7) & 7);
                for (i = 0; i < row_width; i++) {
                    if ((*sp >> shift) & 1)
                        *dp = 0xff;
                    else
                        *dp = 0;
                    if (shift == 7) {
                        shift = 0;
                        sp--;
                    } else
                        shift++;
                    dp--;
                }
                break;
            case 2:
                gray *= 0x55;
                sp = row + (png_size_t)((row_width - 1) >> 2);
                dp = row + (png_size_t)row_width - 1;
                shift = (int)((3 - ((row_width + 3) & 3)) << 1);
                for (i = 0; i < row_width; i++) {
                    value = (*sp >> shift) & 3;
                    *dp = (png_byte)(value | (value << 2) | (value << 4) | (value << 6));
                    if (shift == 6) {
                        shift = 0;
                        sp--;
                    } else
                        shift += 2;
                    dp--;
                }
                break;
            case 4:
                gray *= 0x11;
                sp = row + (png_size_t)((row_width - 1) >> 1);
                dp = row + (png_size_t)row_width - 1;
                shift = (int)((1 - ((row_width + 1) & 1)) << 2);
                for (i = 0; i < row_width; i++) {
                    value = (*sp >> shift) & 0xf;
                    *dp = (png_byte)(value | (value << 4));
                    if (shift == 4) {
                        shift = 0;
                        sp--;
                    } else
                        shift = 4;
                    dp--;
                }
                break;
            }
            row_info->bit_depth = 8;
            row_info->pixel_depth = 8;
            row_info->rowbytes = row_width;
        }

        if (trans_value != NULL) {
            if (row_info->bit_depth == 8) {
                sp = row + (png_size_t)row_width - 1;
                dp = row + (png_size_t)(row_width << 1) - 1;
                for (i = 0; i < row_width; i++) {
                    if (*sp == gray)
                        *dp-- = 0;
                    else
                        *dp-- = 0xff;
                    *dp-- = *sp--;
                }
            } else if (row_info->bit_depth == 16) {
                sp = row + row_info->rowbytes - 1;
                dp = row + (row_info->rowbytes << 1) - 1;
                for (i = 0; i < row_width; i++) {
                    if (((png_uint_16)*(sp) | ((png_uint_16)*(sp - 1) << 8)) == gray) {
                        *dp-- = 0;
                        *dp-- = 0;
                    } else {
                        *dp-- = 0xff;
                        *dp-- = 0xff;
                    }
                    *dp-- = *sp--;
                    *dp-- = *sp--;
                }
            }
            row_info->color_type = PNG_COLOR_TYPE_GRAY_ALPHA;
            row_info->channels = 2;
            row_info->pixel_depth = (png_byte)(row_info->bit_depth << 1);
            row_info->rowbytes = ((row_width * row_info->pixel_depth) >> 3);
        }
    } else if (row_info->color_type == PNG_COLOR_TYPE_RGB && trans_value) {
        if (row_info->bit_depth == 8) {
            sp = row + (png_size_t)row_info->rowbytes - 1;
            dp = row + (png_size_t)(row_width << 2) - 1;
            for (i = 0; i < row_width; i++) {
                if (*(sp - 2) == trans_value->red && *(sp - 1) == trans_value->green &&
                    *(sp - 0) == trans_value->blue)
                    *dp-- = 0;
                else
                    *dp-- = 0xff;
                *dp-- = *sp--;
                *dp-- = *sp--;
                *dp-- = *sp--;
            }
        } else if (row_info->bit_depth == 16) {
            sp = row + row_info->rowbytes - 1;
            dp = row + (png_size_t)(row_width << 3) - 1;
            for (i = 0; i < row_width; i++) {
                if ((((png_uint_16)*(sp - 4) | ((png_uint_16)*(sp - 5) << 8)) ==
                        trans_value->red) &&
                    (((png_uint_16)*(sp - 2) | ((png_uint_16)*(sp - 3) << 8)) ==
                        trans_value->green) &&
                    (((png_uint_16)*(sp - 0) | ((png_uint_16)*(sp - 1) << 8)) ==
                        trans_value->blue)) {
                    *dp-- = 0;
                    *dp-- = 0;
                } else {
                    *dp-- = 0xff;
                    *dp-- = 0xff;
                }
                *dp-- = *sp--;
                *dp-- = *sp--;
                *dp-- = *sp--;
                *dp-- = *sp--;
                *dp-- = *sp--;
                *dp-- = *sp--;
            }
        }
        row_info->color_type = PNG_COLOR_TYPE_RGB_ALPHA;
        row_info->channels = 4;
        row_info->pixel_depth = (png_byte)(row_info->bit_depth << 2);
        row_info->rowbytes = ((row_width * row_info->pixel_depth) >> 3);
    }
}

/* The entry of the palette for a colour of five bits a channel */
#define DITHER_INDEX(r, g, b) \
    ((((r) >> 3) & 0x1f) << 10) | ((((g) >> 3) & 0x1f) << 5) | (((b) >> 3) & 0x1f)

/* png_do_dither: looks colours up in a palette. Identified by the message of its caller; the name is
   that of libpng. */
void png_do_dither(png_row_infop row_info, png_bytep row, png_bytep palette_lookup,
    png_bytep dither_lookup)
{
    png_bytep sp, dp;
    png_uint_32 i;
    png_uint_32 row_width = row_info->width;

    if (row_info->color_type == PNG_COLOR_TYPE_RGB && palette_lookup &&
        row_info->bit_depth == 8) {
        int r, g, b, p;

        sp = row;
        dp = row;
        for (i = 0; i < row_width; i++) {
            r = *sp++;
            g = *sp++;
            b = *sp++;
            p = DITHER_INDEX(r, g, b);
            *dp++ = palette_lookup[p];
        }
        row_info->color_type = PNG_COLOR_TYPE_PALETTE;
        row_info->channels = 1;
        row_info->pixel_depth = row_info->bit_depth;
        row_info->rowbytes = ((row_width * row_info->pixel_depth + 7) >> 3);
    } else if (row_info->color_type == PNG_COLOR_TYPE_RGB_ALPHA && palette_lookup != NULL &&
        row_info->bit_depth == 8) {
        int r, g, b, p;

        sp = row;
        dp = row;
        for (i = 0; i < row_width; i++) {
            r = *sp++;
            g = *sp++;
            b = *sp++;
            sp++;
            p = DITHER_INDEX(r, g, b);
            *dp++ = palette_lookup[p];
        }
        row_info->color_type = PNG_COLOR_TYPE_PALETTE;
        row_info->channels = 1;
        row_info->pixel_depth = row_info->bit_depth;
        row_info->rowbytes = ((row_width * row_info->pixel_depth + 7) >> 3);
    } else if (row_info->color_type == PNG_COLOR_TYPE_PALETTE && dither_lookup &&
        row_info->bit_depth == 8) {
        sp = row;
        for (i = 0; i < row_width; i++, sp++)
            *sp = dither_lookup[*sp];
    }
}

/* Factors that spread an index of fewer bits over 16 bits */
extern int png_gamma_shift[8];

/* png_build_gamma_table: the tables of the gamma correction. Identified by the tables it fills; the
   name is that of libpng. */
void png_build_gamma_table(png_structp png_ptr)
{
    if (png_ptr->gamma != 0.0) {
        if (png_ptr->bit_depth <= 8) {
            int i;
            double g;

            if (png_ptr->screen_gamma > .000001)
                g = 1.0 / (png_ptr->gamma * png_ptr->screen_gamma);
            else
                g = 1.0;

            png_ptr->gamma_table = (png_bytep)png_malloc(png_ptr, 256);

            for (i = 0; i < 256; i++)
                png_ptr->gamma_table[i] = (png_byte)(pow((double)i / 255.0, g) * 255.0 + .5);
        } else {
            double g;
            int i, j, shift, num;
            int sig_bit;
            png_uint_32 ig;

            if (png_ptr->color_type & PNG_COLOR_MASK_COLOR) {
                sig_bit = (int)png_ptr->sig_bit.red;
                if ((int)png_ptr->sig_bit.green > sig_bit)
                    sig_bit = png_ptr->sig_bit.green;
                if ((int)png_ptr->sig_bit.blue > sig_bit)
                    sig_bit = png_ptr->sig_bit.blue;
            } else {
                sig_bit = (int)png_ptr->sig_bit.gray;
            }

            if (sig_bit > 0)
                shift = 16 - sig_bit;
            else
                shift = 0;

            if (png_ptr->transformations & PNG_16_TO_8) {
                if (shift < 5)
                    shift = 5;
            }

            if (shift > 8)
                shift = 8;
            if (shift < 0)
                shift = 0;

            png_ptr->gamma_shift = (png_byte)shift;

            num = (1 << (8 - shift));

            if (png_ptr->screen_gamma > .000001)
                g = 1.0 / (png_ptr->gamma * png_ptr->screen_gamma);
            else
                g = 1.0;

            png_ptr->gamma_16_table =
                (png_uint_16pp)png_malloc(png_ptr, (png_uint_32)(num * sizeof(png_uint_16p)));

            if (png_ptr->transformations & (PNG_16_TO_8 | PNG_BACKGROUND)) {
                double fin, fout;
                png_uint_32 last, max;

                for (i = 0; i < num; i++)
                    png_ptr->gamma_16_table[i] = (png_uint_16p)png_malloc(png_ptr,
                        (png_uint_32)(256 * sizeof(png_uint_16)));

                g = 1.0 / g;
                last = 0;
                for (i = 0; i < 256; i++) {
                    fout = ((double)i + 0.5) / 256.0;
                    fin = pow(fout, g);
                    max = (png_uint_32)(fin * (double)((png_uint_32)num << 8));
                    while (last <= max) {
                        png_ptr->gamma_16_table[(int)(last & (0xff >> shift))]
                                               [(int)(last >> (8 - shift))] =
                            (png_uint_16)((png_uint_16)i | ((png_uint_16)i << 8));
                        last++;
                    }
                }
                while (last < ((png_uint_32)num << 8)) {
                    png_ptr->gamma_16_table[(int)(last & (0xff >> shift))]
                                           [(int)(last >> (8 - shift))] = (png_uint_16)65535L;
                    last++;
                }
            } else {
                for (i = 0; i < num; i++) {
                    png_ptr->gamma_16_table[i] = (png_uint_16p)png_malloc(png_ptr,
                        (png_uint_32)(256 * sizeof(png_uint_16)));

                    ig = (((png_uint_32)i * (png_uint_32)png_gamma_shift[shift]) >> 4);
                    for (j = 0; j < 256; j++) {
                        png_ptr->gamma_16_table[i][j] = (png_uint_16)(
                            pow((double)(ig + ((png_uint_32)j << 8)) / 65535.0, g) * 65535.0 + .5);
                    }
                }
            }
        }
    }
}

/* png_init_read_transformations: gamma tables and a corrected palette before the first row.
   Identified by its caller; the name is that of libpng. */
void png_init_read_transformations(png_structp png_ptr)
{
    int color_type = png_ptr->color_type;

    if ((png_ptr->transformations & (PNG_GAMMA | PNG_RGB_TO_GRAY))) {
        png_build_gamma_table(png_ptr);
        if (color_type == PNG_COLOR_TYPE_PALETTE) {
            png_colorp palette = png_ptr->palette;
            int num_palette = png_ptr->num_palette;
            int i;

            for (i = 0; i < num_palette; i++) {
                palette[i].red = png_ptr->gamma_table[palette[i].red];
                palette[i].green = png_ptr->gamma_table[palette[i].green];
                palette[i].blue = png_ptr->gamma_table[palette[i].blue];
            }
        }
    }

    if ((png_ptr->transformations & PNG_SHIFT) && color_type == PNG_COLOR_TYPE_PALETTE) {
        png_uint_16 i;
        png_uint_16 istop = png_ptr->num_palette;
        int sr = 8 - png_ptr->sig_bit.red;
        int sg = 8 - png_ptr->sig_bit.green;
        int sb = 8 - png_ptr->sig_bit.blue;

        if (sr < 0 || sr > 8)
            sr = 0;
        if (sg < 0 || sg > 8)
            sg = 0;
        if (sb < 0 || sb > 8)
            sb = 0;
        for (i = 0; i < istop; i++) {
            png_ptr->palette[i].red >>= sr;
            png_ptr->palette[i].green >>= sg;
            png_ptr->palette[i].blue >>= sb;
        }
    }
}

/* png_do_read_transformations: every transformation the user asked for, on one row. Identified by
   its messages; the name is that of libpng. */
void png_do_read_transformations(png_structp png_ptr)
{
    if (png_ptr->row_buf == NULL)
        png_error(png_ptr, "NULL row buffer");

    if (png_ptr->transformations & PNG_EXPAND) {
        if (png_ptr->row_info.color_type == PNG_COLOR_TYPE_PALETTE) {
            png_do_expand_palette(&(png_ptr->row_info), png_ptr->row_buf + 1, png_ptr->palette,
                png_ptr->trans, png_ptr->num_trans);
        } else {
            if (png_ptr->num_trans)
                png_do_expand(&(png_ptr->row_info), png_ptr->row_buf + 1,
                    &(png_ptr->trans_values));
            else
                png_do_expand(&(png_ptr->row_info), png_ptr->row_buf + 1, NULL);
        }
    }

    if ((png_ptr->transformations & PNG_GAMMA) &&
        (png_ptr->color_type != PNG_COLOR_TYPE_PALETTE))
        png_do_gamma(&(png_ptr->row_info), png_ptr->row_buf + 1, png_ptr->gamma_table,
            png_ptr->gamma_16_table, png_ptr->gamma_shift);

    if (png_ptr->transformations & PNG_16_TO_8)
        png_do_chop(&(png_ptr->row_info), png_ptr->row_buf + 1);

    if (png_ptr->transformations & PNG_DITHER) {
        png_do_dither(&(png_ptr->row_info), png_ptr->row_buf + 1, png_ptr->palette_lookup,
            png_ptr->dither_index);
        if (png_ptr->row_info.rowbytes == (png_uint_32)0)
            png_error(png_ptr, "png_do_dither returned rowbytes=0");
    }

    if (png_ptr->transformations & PNG_SHIFT)
        png_do_unshift(&(png_ptr->row_info), png_ptr->row_buf + 1, &(png_ptr->shift));

    if (png_ptr->transformations & PNG_PACK)
        png_do_unpack(&(png_ptr->row_info), png_ptr->row_buf + 1);

    if (png_ptr->transformations & PNG_BGR)
        png_do_bgr(&(png_ptr->row_info), png_ptr->row_buf + 1);

    if (png_ptr->transformations & PNG_FILLER)
        png_do_read_filler(&(png_ptr->row_info), png_ptr->row_buf + 1,
            (png_uint_32)png_ptr->filler, png_ptr->flags);

    if (png_ptr->transformations & PNG_SWAP_BYTES)
        png_do_swap(&(png_ptr->row_info), png_ptr->row_buf + 1);
}
