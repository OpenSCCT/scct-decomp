/* png_dither.c -- libpng 1.0.5: png_set_dither, the first function of the public pngrtran.c; the other
 * functions of that file stand in pngrtran.c */
#include "png_read.h"

int __cdecl abs(int value);
#pragma intrinsic(abs)

/* Two palette entries that are close to each other */
typedef struct png_dsort_struct {
    struct png_dsort_struct *next;
    png_byte left;
    png_byte right;
} png_dsort;
typedef png_dsort *png_dsortp;
typedef png_dsort **png_dsortpp;

#define PNG_DITHER_RED_BITS 5
#define PNG_DITHER_GREEN_BITS 5
#define PNG_DITHER_BLUE_BITS 5

#define PNG_COLOR_DIST(c1, c2) (abs((int)((c1).red) - (int)((c2).red)) + \
    abs((int)((c1).green) - (int)((c2).green)) + \
    abs((int)((c1).blue) - (int)((c2).blue)))

/* png_set_dither: asks for palette indices, reducing the palette to a number of colours if need be. */
void png_set_dither(png_structp png_ptr, png_colorp palette, int num_palette, int maximum_colors,
    png_uint_16p histogram, int full_dither)
{
    png_ptr->transformations |= PNG_DITHER;

    if (!full_dither) {
        int i;

        png_ptr->dither_index = (png_bytep)png_malloc(png_ptr,
            (png_uint_32)(num_palette * sizeof(png_byte)));
        for (i = 0; i < num_palette; i++)
            png_ptr->dither_index[i] = (png_byte)i;
    }

    if (num_palette > maximum_colors) {
        if (histogram != NULL) {
            /* With a histogram the colours that are used least go. */
            int i;
            png_bytep sort;

            sort = (png_bytep)png_malloc(png_ptr, (png_uint_32)(num_palette * sizeof(png_byte)));
            for (i = 0; i < num_palette; i++)
                sort[i] = (png_byte)i;

            /* A bubble sort that stops when the colours to keep stand in front. */
            for (i = num_palette - 1; i >= maximum_colors; i--) {
                int done;
                int j;

                done = 1;
                for (j = 0; j < i; j++) {
                    if (histogram[sort[j]] < histogram[sort[j + 1]]) {
                        png_byte t;

                        t = sort[j];
                        sort[j] = sort[j + 1];
                        sort[j + 1] = t;
                        done = 0;
                    }
                }
                if (done)
                    break;
            }

            if (full_dither) {
                int j = num_palette;

                for (i = 0; i < maximum_colors; i++) {
                    if ((int)sort[i] >= maximum_colors) {
                        do
                            j--;
                        while ((int)sort[j] >= maximum_colors);
                        palette[i] = palette[j];
                    }
                }
            }
            else {
                int j = num_palette;

                for (i = 0; i < maximum_colors; i++) {
                    if ((int)sort[i] >= maximum_colors) {
                        png_color tmp_color;

                        do
                            j--;
                        while ((int)sort[j] >= maximum_colors);

                        tmp_color = palette[j];
                        palette[j] = palette[i];
                        palette[i] = tmp_color;
                        png_ptr->dither_index[j] = (png_byte)i;
                        png_ptr->dither_index[i] = (png_byte)j;
                    }
                }
                for (i = 0; i < num_palette; i++) {
                    if ((int)png_ptr->dither_index[i] >= maximum_colors) {
                        int min_d, k, min_k, d_index;

                        /* the closest colour that stays */
                        d_index = png_ptr->dither_index[i];
                        min_d = PNG_COLOR_DIST(palette[d_index], palette[0]);
                        for (k = 1, min_k = 0; k < maximum_colors; k++) {
                            int d;

                            d = PNG_COLOR_DIST(palette[d_index], palette[k]);
                            if (d < min_d) {
                                min_d = d;
                                min_k = k;
                            }
                        }
                        png_ptr->dither_index[i] = (png_byte)min_k;
                    }
                }
            }
            png_free(png_ptr, sort);
        }
        else {
            /* Without one the colours that are closest to each other are joined. */
            int i;
            int max_d;
            int num_new_palette;
            png_dsortpp hash;
            png_bytep index_to_palette;
            png_bytep palette_to_index;

            index_to_palette = (png_bytep)png_malloc(png_ptr,
                (png_uint_32)(num_palette * sizeof(png_byte)));
            palette_to_index = (png_bytep)png_malloc(png_ptr,
                (png_uint_32)(num_palette * sizeof(png_byte)));

            for (i = 0; i < num_palette; i++) {
                index_to_palette[i] = (png_byte)i;
                palette_to_index[i] = (png_byte)i;
            }

            hash = (png_dsortpp)png_malloc(png_ptr, (png_uint_32)(769 * sizeof(png_dsortp)));
            for (i = 0; i < 769; i++)
                hash[i] = NULL;

            num_new_palette = num_palette;

            /* Distances up to 96 come first; the limit grows while there are too many colours. */
            max_d = 96;
            while (num_new_palette > maximum_colors) {
                for (i = 0; i < num_new_palette - 1; i++) {
                    int j;

                    for (j = i + 1; j < num_new_palette; j++) {
                        int d;

                        d = PNG_COLOR_DIST(palette[i], palette[j]);

                        if (d <= max_d) {
                            png_dsortp t;

                            t = (png_dsortp)png_malloc(png_ptr, (png_uint_32)(sizeof(png_dsort)));
                            t->next = hash[d];
                            t->left = (png_byte)i;
                            t->right = (png_byte)j;
                            hash[d] = t;
                        }
                    }
                }

                for (i = 0; i <= max_d; i++) {
                    if (hash[i] != NULL) {
                        png_dsortp p;

                        for (p = hash[i]; p; p = p->next) {
                            if ((int)index_to_palette[p->left] < num_new_palette &&
                                (int)index_to_palette[p->right] < num_new_palette) {
                                int j, next_j;

                                if (num_new_palette & 0x01) {
                                    j = p->left;
                                    next_j = p->right;
                                }
                                else {
                                    j = p->right;
                                    next_j = p->left;
                                }

                                num_new_palette--;
                                palette[index_to_palette[j]] = palette[num_new_palette];
                                if (!full_dither) {
                                    int k;

                                    for (k = 0; k < num_palette; k++) {
                                        if (png_ptr->dither_index[k] == index_to_palette[j])
                                            png_ptr->dither_index[k] = index_to_palette[next_j];
                                        if ((int)png_ptr->dither_index[k] == num_new_palette)
                                            png_ptr->dither_index[k] = index_to_palette[j];
                                    }
                                }

                                index_to_palette[palette_to_index[num_new_palette]] = index_to_palette[j];
                                palette_to_index[index_to_palette[j]] = palette_to_index[num_new_palette];

                                index_to_palette[j] = (png_byte)num_new_palette;
                                palette_to_index[num_new_palette] = (png_byte)j;
                            }
                            if (num_new_palette <= maximum_colors)
                                break;
                        }
                        if (num_new_palette <= maximum_colors)
                            break;
                    }
                }

                for (i = 0; i < 769; i++) {
                    if (hash[i] != NULL) {
                        png_dsortp p = hash[i];
                        while (p) {
                            png_dsortp t;

                            t = p->next;
                            png_free(png_ptr, p);
                            p = t;
                        }
                    }
                    hash[i] = 0;
                }
                max_d += 96;
            }
            png_free(png_ptr, hash);
            png_free(png_ptr, palette_to_index);
            png_free(png_ptr, index_to_palette);
        }
        num_palette = maximum_colors;
    }
    if (png_ptr->palette == NULL)
        png_ptr->palette = palette;
    png_ptr->num_palette = (png_uint_16)num_palette;

    if (full_dither) {
        /* The table gives the nearest palette entry for every colour of 15 bits. */
        int i;
        png_bytep distance;
        int total_bits = PNG_DITHER_RED_BITS + PNG_DITHER_GREEN_BITS + PNG_DITHER_BLUE_BITS;
        int num_red = (1 << PNG_DITHER_RED_BITS);
        int num_green = (1 << PNG_DITHER_GREEN_BITS);
        int num_blue = (1 << PNG_DITHER_BLUE_BITS);
        png_size_t num_entries = ((png_size_t)1 << total_bits);

        png_ptr->palette_lookup = (png_bytep)png_malloc(png_ptr,
            (png_uint_32)(num_entries * sizeof(png_byte)));

        memset(png_ptr->palette_lookup, 0, num_entries * sizeof(png_byte));

        distance = (png_bytep)png_malloc(png_ptr, (png_uint_32)(num_entries * sizeof(png_byte)));

        memset(distance, 0xff, num_entries * sizeof(png_byte));

        for (i = 0; i < num_palette; i++) {
            int ir, ig, ib;
            int r = (palette[i].red >> (8 - PNG_DITHER_RED_BITS));
            int g = (palette[i].green >> (8 - PNG_DITHER_GREEN_BITS));
            int b = (palette[i].blue >> (8 - PNG_DITHER_BLUE_BITS));

            for (ir = 0; ir < num_red; ir++) {
                int dr = abs(ir - r);
                int index_r = (ir << (PNG_DITHER_BLUE_BITS + PNG_DITHER_GREEN_BITS));

                for (ig = 0; ig < num_green; ig++) {
                    int dg = abs(ig - g);
                    int dt = dr + dg;
                    int dm = ((dr > dg) ? dr : dg);
                    int index_g = index_r | (ig << PNG_DITHER_BLUE_BITS);

                    for (ib = 0; ib < num_blue; ib++) {
                        int d_index = index_g | ib;
                        int db = abs(ib - b);
                        int dmax = ((dm > db) ? dm : db);
                        int d = dmax + dt + db;

                        if (d < (int)distance[d_index]) {
                            distance[d_index] = (png_byte)d;
                            png_ptr->palette_lookup[d_index] = (png_byte)i;
                        }
                    }
                }
            }
        }

        png_free(png_ptr, distance);
    }
}
