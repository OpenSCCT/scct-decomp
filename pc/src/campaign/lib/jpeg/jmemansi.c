/* jmemansi.c -- the temporary files of the memory manager, from the public IJG release 6b. The D3DX
 * build answers the question for the available memory from max_memory_to_use, as jmemname.c does. */
#include "jpeglib.h"
#include "jmemansi.h"

#define DEFAULT_MAX_MEM 1000000L

/* jpeg_mem_available: the memory that may still be allocated (name from the release) */
long jpeg_mem_available(j_common_ptr cinfo, long min_bytes_needed, long max_bytes_needed,
                        long already_allocated)
{
    return cinfo->mem->max_memory_to_use - already_allocated;
}

/* read_backing_store: reads a stretch of a temporary file (name from the release) */
void read_backing_store(j_common_ptr cinfo, backing_store_ptr info, void *buffer_address,
                        long file_offset, long byte_count)
{
    if (fseek(info->temp_file, file_offset, SEEK_SET))
        ERREXIT(cinfo, JERR_TFILE_SEEK);
    if (fread(buffer_address, 1, byte_count, info->temp_file) != (unsigned int) byte_count)
        ERREXIT(cinfo, JERR_TFILE_READ);
}

/* write_backing_store: writes a stretch of a temporary file (name from the release) */
void write_backing_store(j_common_ptr cinfo, backing_store_ptr info, void *buffer_address,
                         long file_offset, long byte_count)
{
    if (fseek(info->temp_file, file_offset, SEEK_SET))
        ERREXIT(cinfo, JERR_TFILE_SEEK);
    if (fwrite(buffer_address, 1, byte_count, info->temp_file) != (unsigned int) byte_count)
        ERREXIT(cinfo, JERR_TFILE_WRITE);
}

/* close_backing_store: closes a temporary file (name from the release) */
void close_backing_store(j_common_ptr cinfo, backing_store_ptr info)
{
    fclose(info->temp_file);
}

/* jpeg_mem_init: gives the default limit for the memory in use (name from the release) */
long jpeg_mem_init(j_common_ptr cinfo)
{
    return DEFAULT_MAX_MEM;
}

/* jpeg_mem_term: nothing to clean up (name from the release) */
void jpeg_mem_term(j_common_ptr cinfo)
{
}
