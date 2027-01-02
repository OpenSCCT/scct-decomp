/* png_read.h -- functions of the PNG library inside D3DX that read a file, under the names of libpng */
#ifndef CAMPAIGN_LIB_PNG_PNG_READ_H
#define CAMPAIGN_LIB_PNG_PNG_READ_H

#include "png_functions.h"

typedef int jmp_buf[16];
typedef png_structp *png_structpp;
typedef png_infop *png_infopp;
typedef void (__cdecl *png_read_status_ptr)(png_structp png_ptr, png_uint_32 row_number, int pass);

#define PNG_LIBPNG_VER_STRING "1.0.5"
#define PNG_ZBUF_SIZE 8192
#define PNG_FILLER_AFTER 1

#define ZLIB_VERSION "1.1.4"
#define Z_OK 0
#define Z_STREAM_END 1
#define Z_STREAM_ERROR (-2)
#define Z_MEM_ERROR (-4)
#define Z_VERSION_ERROR (-6)
#define Z_PARTIAL_FLUSH 1
#define inflateInit(strm) inflateInit_((strm), ZLIB_VERSION, sizeof(z_stream))

extern const png_byte png_IHDR[5];
extern const png_byte png_IDAT[5];
extern const png_byte png_IEND[5];
extern const png_byte png_PLTE[5];
extern const png_byte png_gAMA[5];
extern const png_byte png_sRGB[5];
extern const png_byte png_tRNS[5];

#define setjmp _setjmp
int __cdecl _setjmp(jmp_buf environment);
__declspec(noreturn) void __cdecl longjmp(jmp_buf environment, int value);

int inflateInit_(z_stream *stream, const char *version, int stream_size);
png_voidp png_zalloc(png_voidp png_ptr, unsigned int items, unsigned int size);
void png_zfree(png_voidp png_ptr, png_voidp ptr);

void png_set_error_fn(png_structp png_ptr, png_voidp error_ptr, png_error_ptr error_fn,
    png_error_ptr warning_fn);
void png_set_read_fn(png_structp png_ptr, png_voidp io_ptr, png_rw_ptr read_data_fn);
int png_sig_cmp(png_bytep sig, png_size_t start, png_size_t num_to_check);
int png_set_interlace_handling(png_structp png_ptr);
void png_info_destroy(png_structp png_ptr, png_infop info_ptr);

void png_handle_IHDR(png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
void png_handle_PLTE(png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
void png_handle_IEND(png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
void png_handle_gAMA(png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
void png_handle_sRGB(png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
void png_handle_tRNS(png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
void png_handle_unknown(png_structp png_ptr, png_infop info_ptr, png_uint_32 length);

void png_read_start_row(png_structp png_ptr);
void png_read_transform_info(png_structp png_ptr, png_infop info_ptr);
void png_read_filter_row(png_structp png_ptr, png_row_infop row_info, png_bytep row,
    png_bytep prev_row, int filter);
void png_do_read_transformations(png_structp png_ptr);
void png_do_read_interlace(png_row_infop row_info, png_bytep row, int pass,
    png_uint_32 transformations);
void png_combine_row(png_structp png_ptr, png_bytep row, int mask);
void png_read_finish_row(png_structp png_ptr);

#endif
