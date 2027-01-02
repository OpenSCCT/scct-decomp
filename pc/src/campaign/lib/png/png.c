/* png.c -- signature, checksums and structures of the PNG reader */
#include "png_functions.h"

extern png_byte png_sig[8];

/* png_set_sig_bytes: how many bytes of the signature the program has read itself. Identified by its
   message; the name is that of libpng. */
void png_set_sig_bytes(png_structp png_ptr, int num_bytes)
{
    if (num_bytes > 8)
        png_error(png_ptr, "Too many bytes for PNG signature.");
    png_ptr->sig_bytes = (png_byte)(num_bytes < 0 ? 0 : num_bytes);
}

/* png_sig_cmp: compares bytes with the signature of a PNG file. Identified by its caller, which
   reports that the file is no PNG; the name is that of libpng. */
int png_sig_cmp(png_bytep sig, png_size_t start, png_size_t num_to_check)
{
    if (num_to_check > 8)
        num_to_check = 8;
    else if (num_to_check < 1)
        return 0;
    if (start > 7)
        return 0;
    if (start + num_to_check > 8)
        num_to_check = 8 - start;
    return memcmp(&sig[start], &png_sig[start], num_to_check);
}

/* png_zalloc: cleared memory for zlib. Identified by its place beside png_zfree in the zlib stream;
   the name is that of libpng. */
png_voidp png_zalloc(png_voidp png_ptr, unsigned int items, unsigned int size)
{
    png_uint_32 num_bytes;
    png_voidp ptr;

    num_bytes = (png_uint_32)items * size;
    ptr = png_malloc((png_structp)png_ptr, num_bytes);
    if (ptr == NULL)
        return NULL;
    if (num_bytes > 0x8000L) {
        memset(ptr, 0, 0x8000L);
        memset((png_bytep)ptr + 0x8000L, 0, (png_size_t)(num_bytes - 0x8000L));
    } else
        memset(ptr, 0, (png_size_t)num_bytes);
    return ptr;
}

/* png_reset_crc: starts the checksum of a chunk. Identified by its callers; the name is that of
   libpng. */
void png_reset_crc(png_structp png_ptr)
{
    png_ptr->crc = d3dx_crc32(0, NULL, 0);
}

/* png_calculate_crc: adds bytes to the checksum unless the flags leave it out. Identified by its
   callers; the name is that of libpng. */
void png_calculate_crc(png_structp png_ptr, png_bytep ptr, png_size_t length)
{
    int need_crc = 1;

    if (png_ptr->chunk_name[0] & 0x20) {
        if ((png_ptr->flags & PNG_FLAG_CRC_ANCILLARY_MASK) ==
            (PNG_FLAG_CRC_ANCILLARY_USE | PNG_FLAG_CRC_ANCILLARY_NOWARN))
            need_crc = 0;
    } else {
        if (png_ptr->flags & PNG_FLAG_CRC_CRITICAL_IGNORE)
            need_crc = 0;
    }
    if (need_crc)
        png_ptr->crc = d3dx_crc32(png_ptr->crc, ptr, length);
}

/* png_zfree: the function of zlib's stream that frees memory. Identified by its place next to
   png_zalloc; the name is that of libpng. */
void png_zfree(png_voidp png_ptr, png_voidp ptr)
{
    png_free((png_structp)png_ptr, ptr);
}

/* png_info_init: clears an information structure. Identified by its size; the name is that of
   libpng. */
void png_info_init(png_infop info_ptr)
{
    memset(info_ptr, 0, sizeof(png_info));
}

/* png_info_destroy: clears an information structure before it is freed. Identified by its size and
   its caller; the name is that of libpng. */
void png_info_destroy(png_structp png_ptr, png_infop info_ptr)
{
    memset(info_ptr, 0, sizeof(png_info));
}

/* png_create_info_struct: a cleared information structure. Identified by its size; the name is that
   of libpng. */
png_infop png_create_info_struct(png_structp png_ptr)
{
    png_infop info_ptr;

    if (png_ptr == NULL)
        return NULL;
    if ((info_ptr = (png_infop)png_create_struct(PNG_STRUCT_INFO)) != NULL)
        memset(info_ptr, 0, sizeof(png_info));
    return info_ptr;
}

/* png_destroy_info_struct: clears and frees an information structure. Identified by its size; the
   name is that of libpng. */
void png_destroy_info_struct(png_structp png_ptr, png_infop *info_ptr_ptr)
{
    png_infop info_ptr = NULL;

    if (info_ptr_ptr != NULL)
        info_ptr = *info_ptr_ptr;
    if (info_ptr != NULL) {
        memset(info_ptr, 0, sizeof(png_info));
        png_destroy_struct(info_ptr);
        *info_ptr_ptr = NULL;
    }
}
