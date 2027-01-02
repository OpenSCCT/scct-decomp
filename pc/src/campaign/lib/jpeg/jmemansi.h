/* jmemansi.h -- what jmemansi.c needs of the C runtime, and the backing store object.
 * VIEW: backing_store_info of jmemmgr.c, to be joined with it in one header. */
#ifndef CAMPAIGN_LIB_JPEG_JMEMANSI_H
#define CAMPAIGN_LIB_JPEG_JMEMANSI_H

typedef struct _iobuf FILE;

#define SEEK_SET 0

int __cdecl fseek(FILE *stream, long offset, int origin);
unsigned int __cdecl fread(void *buffer, unsigned int size, unsigned int count, FILE *stream);
unsigned int __cdecl fwrite(const void *buffer, unsigned int size, unsigned int count,
                            FILE *stream);
int __cdecl fclose(FILE *stream);

typedef struct backing_store_struct *backing_store_ptr;

typedef struct backing_store_struct {
    void (*read_backing_store)(j_common_ptr cinfo, backing_store_ptr info, void *buffer_address,
                               long file_offset, long byte_count);
    void (*write_backing_store)(j_common_ptr cinfo, backing_store_ptr info, void *buffer_address,
                                long file_offset, long byte_count);
    void (*close_backing_store)(j_common_ptr cinfo, backing_store_ptr info);
    FILE *temp_file;
} backing_store_info;

#endif
