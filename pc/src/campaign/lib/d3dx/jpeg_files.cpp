// jpeg_files.cpp -- D3DX 9: where the IJG library reads and writes for the images in JPEG files
//
// The names are invented, but for those of the IJG library.
#include "file_output.h"

#include <setjmp.h>

#undef TRUE
#undef FALSE
extern "C" {
#include "../jpeg/jpeglib.h"
}

// The error handling of the library with the place to go on at after an error.
struct JpegErrors {
    jpeg_error_mgr base;
    jmp_buf escape;
};

// A file in memory as the source of the decompressor.
struct JpegSource {
    jpeg_source_mgr base;
    const JOCTET *data;
    UINT size;
};

// A file on disk as the destination of the compressor.
struct JpegDestination {
    jpeg_destination_mgr base;
    HANDLE file;
    JOCTET *buffer;
};

#define JPEG_BUFFER_SIZE 4096

// JpegErrorExit: gives the message away. It then goes back to the function that called the library.
// The name is invented.
void JpegErrorExit(j_common_ptr cinfo)
{
    (*cinfo->err->output_message)(cinfo);
    longjmp(((JpegErrors *)cinfo->err)->escape, 1);
}

// JpegFormatMessage: formats a message that nobody sees. The name is invented.
void JpegFormatMessage(j_common_ptr cinfo)
{
    char text[200];

    (*cinfo->err->format_message)(cinfo, text);
}

// JpegFillInput: starts at the beginning of the file again. The name is invented.
boolean JpegFillInput(j_decompress_ptr cinfo)
{
    JpegSource *source = (JpegSource *)cinfo->src;

    source->base.next_input_byte = source->data;
    source->base.bytes_in_buffer = source->size;
    return 1;
}

// JpegSkipInput: leaves out some bytes. The name is invented.
void JpegSkipInput(j_decompress_ptr cinfo, long count)
{
    JpegSource *source = (JpegSource *)cinfo->src;

    source->base.next_input_byte += count;
    source->base.bytes_in_buffer -= count;
}

// JpegInitDestination: makes the buffer for the file. The name is invented.
void JpegInitDestination(j_compress_ptr cinfo)
{
    JpegDestination *destination = (JpegDestination *)cinfo->dest;

    destination->buffer = new JOCTET[JPEG_BUFFER_SIZE];
    destination->base.next_output_byte = destination->buffer;
    destination->base.free_in_buffer = JPEG_BUFFER_SIZE;
}

// JpegEmptyOutput: writes the full buffer. The name is invented.
boolean JpegEmptyOutput(j_compress_ptr cinfo)
{
    JpegDestination *destination = (JpegDestination *)cinfo->dest;
    DWORD written;

    WriteFile(destination->file, destination->buffer, JPEG_BUFFER_SIZE, &written, NULL);
    destination->base.next_output_byte = destination->buffer;
    destination->base.free_in_buffer = JPEG_BUFFER_SIZE;
    return 1;
}

// JpegTermDestination: writes what the buffer still holds. The name is invented.
void JpegTermDestination(j_compress_ptr cinfo)
{
    JpegDestination *destination = (JpegDestination *)cinfo->dest;
    DWORD count = JPEG_BUFFER_SIZE - destination->base.free_in_buffer;
    DWORD written;

    if (count)
        WriteFile(destination->file, destination->buffer, count, &written, NULL);
}
