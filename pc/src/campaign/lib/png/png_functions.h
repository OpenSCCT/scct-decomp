/* png_functions.h -- functions of the PNG library inside D3DX, under the names of libpng */
#ifndef CAMPAIGN_LIB_PNG_PNG_FUNCTIONS_H
#define CAMPAIGN_LIB_PNG_PNG_FUNCTIONS_H

#include "png_struct.h"

void __cdecl free(void *block);
void *__cdecl malloc(size_t size);
void *__cdecl memcpy(void *to, const void *from, size_t size);
void *__cdecl memset(void *to, int value, size_t size);
int __cdecl memcmp(const void *a, const void *b, size_t size);
double __cdecl pow(double base, double exponent);
double __cdecl fabs(double value);
#pragma intrinsic(memcpy, memset, memcmp, pow, fabs)

/* zlib */
unsigned long d3dx_crc32(unsigned long crc, const png_byte *buffer, unsigned int length);
int inflate(z_stream *stream, int flush);
int d3dx_inflateReset(z_stream *stream);
int d3dx_inflateEnd(z_stream *stream);

void png_error(png_structp png_ptr, png_const_charp message);
void png_warning(png_structp png_ptr, png_const_charp message);
void png_chunk_error(png_structp png_ptr, png_const_charp message);
void png_chunk_warning(png_structp png_ptr, png_const_charp message);

png_voidp png_create_struct(int type);
void png_destroy_struct(png_voidp struct_ptr);
png_voidp png_malloc(png_structp png_ptr, png_uint_32 size);
void png_free(png_structp png_ptr, png_voidp ptr);
png_voidp png_memcpy_check(png_structp png_ptr, png_voidp to, png_voidp from, png_uint_32 length);
png_voidp png_memset_check(png_structp png_ptr, png_voidp to, int value, png_uint_32 length);

png_voidp png_zalloc(png_voidp png_ptr, unsigned int items, unsigned int size);
void png_reset_crc(png_structp png_ptr);
void png_calculate_crc(png_structp png_ptr, png_bytep ptr, png_size_t length);
void png_read_data(png_structp png_ptr, png_bytep data, png_size_t length);

void png_set_gAMA(png_structp png_ptr, png_infop info_ptr, double file_gamma);
void png_set_IHDR(png_structp png_ptr, png_infop info_ptr, png_uint_32 width, png_uint_32 height,
    int bit_depth, int color_type, int interlace_type, int compression_type, int filter_type);
void png_set_PLTE(png_structp png_ptr, png_infop info_ptr, png_colorp palette, int num_palette);
void png_set_sRGB(png_structp png_ptr, png_infop info_ptr, int intent);
void png_set_sRGB_gAMA_and_cHRM(png_structp png_ptr, png_infop info_ptr, int intent);
void png_set_tRNS(png_structp png_ptr, png_infop info_ptr, png_bytep trans, int num_trans,
    png_color_16p trans_values);

png_uint_32 png_get_uint_32(png_bytep buf);
void png_crc_read(png_structp png_ptr, png_bytep buf, png_size_t length);
int png_crc_finish(png_structp png_ptr, png_uint_32 skip);
int png_crc_error(png_structp png_ptr);
void png_check_chunk_name(png_structp png_ptr, png_bytep chunk_name);

void png_init_read_transformations(png_structp png_ptr);
void png_do_bgr(png_row_infop row_info, png_bytep row);
void png_do_swap(png_row_infop row_info, png_bytep row);
void png_do_unpack(png_row_infop row_info, png_bytep row);
void png_do_unshift(png_row_infop row_info, png_bytep row, png_color_8p sig_bits);
void png_do_chop(png_row_infop row_info, png_bytep row);
void png_do_read_filler(png_row_infop row_info, png_bytep row, png_uint_32 filler,
    png_uint_32 flags);
void png_do_gamma(png_row_infop row_info, png_bytep row, png_bytep gamma_table,
    png_uint_16pp gamma_16_table, int gamma_shift);
void png_do_expand_palette(png_row_infop row_info, png_bytep row, png_colorp palette,
    png_bytep trans, int num_trans);
void png_do_expand(png_row_infop row_info, png_bytep row, png_color_16p trans_value);
void png_do_dither(png_row_infop row_info, png_bytep row, png_bytep palette_lookup,
    png_bytep dither_lookup);
void png_build_gamma_table(png_structp png_ptr);

#endif
