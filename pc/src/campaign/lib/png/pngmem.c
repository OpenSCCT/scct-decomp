/* pngmem.c -- memory for the PNG reader */
#include "png_functions.h"

/* png_create_struct: a cleared structure of the reader or of the image information. Identified by
   its two sizes; the name is that of libpng. */
png_voidp png_create_struct(int type)
{
    png_size_t size;
    png_voidp struct_ptr;

    if (type == PNG_STRUCT_INFO)
        size = sizeof(png_info);
    else if (type == PNG_STRUCT_PNG)
        size = sizeof(png_struct);
    else
        return NULL;
    if ((struct_ptr = malloc(size)) != NULL)
        memset(struct_ptr, 0, size);
    return struct_ptr;
}

/* png_destroy_struct: frees such a structure. Identified by its callers; the name is that of libpng. */
void png_destroy_struct(png_voidp struct_ptr)
{
    if (struct_ptr != NULL)
        free(struct_ptr);
}

/* png_malloc: memory, or the error of the reader. Identified by its message; the name is that of
   libpng. */
png_voidp png_malloc(png_structp png_ptr, png_uint_32 size)
{
    png_voidp ret;

    if (png_ptr == NULL || size == 0)
        return NULL;
    ret = malloc(size);
    if (ret == NULL)
        png_error(png_ptr, "Out of Memory");
    return ret;
}

/* png_free: frees memory of png_malloc. Identified by its callers; the name is that of libpng. */
void png_free(png_structp png_ptr, png_voidp ptr)
{
    if (png_ptr == NULL || ptr == NULL)
        return;
    free(ptr);
}

/* png_memcpy_check: copies a length of 32 bits. Identified by its shape and its callers; the name is
   that of libpng. */
png_voidp png_memcpy_check(png_structp png_ptr, png_voidp to, png_voidp from, png_uint_32 length)
{
    png_size_t size;

    size = (png_size_t)length;
    return memcpy(to, from, size);
}

/* png_memset_check: fills a length of 32 bits. Identified by its shape and its callers; the name is
   that of libpng. */
png_voidp png_memset_check(png_structp png_ptr, png_voidp to, int value, png_uint_32 length)
{
    png_size_t size;

    size = (png_size_t)length;
    return memset(to, value, size);
}
