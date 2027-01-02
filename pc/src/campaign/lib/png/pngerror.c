/* pngerror.c -- libpng 1.0.5: errors and warnings (the public pngerror.c, without its output to a console) */
#include "png_read.h"

#define isnonalpha(c) ((c) < 41 || (c) > 122 || ((c) > 90 && (c) < 97))

__declspec(selectany) const char png_digit[16] = {
    '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'
};

/* png_error: tells the program about a fatal error, then leaves through the jump buffer. */
void png_error(png_structp png_ptr, png_const_charp message)
{
    if (png_ptr->error_fn != NULL)
        (*(png_ptr->error_fn))(png_ptr, message);

    longjmp(png_ptr->jmpbuf, 1);
}

/* png_warning: tells the program about something wrong that does not stop the reading. */
void png_warning(png_structp png_ptr, png_const_charp message)
{
    if (png_ptr->warning_fn != NULL)
        (*(png_ptr->warning_fn))(png_ptr, message);
}

/* png_format_buffer: puts the name of the chunk in front of a message. */
static void png_format_buffer(png_structp png_ptr, char *buffer, png_const_charp message)
{
    int iout = 0, iin = 0;

    while (iin < 4) {
        int c = png_ptr->chunk_name[iin++];
        if (isnonalpha(c)) {
            buffer[iout++] = '[';
            buffer[iout++] = png_digit[(c & 0xf0) >> 4];
            buffer[iout++] = png_digit[c & 0x0f];
            buffer[iout++] = ']';
        }
        else {
            buffer[iout++] = (png_byte)c;
        }
    }

    if (message == NULL)
        buffer[iout] = 0;
    else {
        buffer[iout++] = ':';
        buffer[iout++] = ' ';
        memcpy(buffer + iout, message, 64);
        buffer[iout + 63] = 0;
    }
}

/* png_chunk_error: png_error with the name of the chunk. */
void png_chunk_error(png_structp png_ptr, png_const_charp message)
{
    char msg[16 + 64];

    png_format_buffer(png_ptr, msg, message);
    png_error(png_ptr, msg);
}

/* png_chunk_warning: png_warning with the name of the chunk. */
void png_chunk_warning(png_structp png_ptr, png_const_charp message)
{
    char msg[16 + 64];

    png_format_buffer(png_ptr, msg, message);
    png_warning(png_ptr, msg);
}

/* png_set_error_fn: sets the routines of the program for errors and warnings. */
void png_set_error_fn(png_structp png_ptr, png_voidp error_ptr, png_error_ptr error_fn,
    png_error_ptr warning_fn)
{
    png_ptr->error_ptr = error_ptr;
    png_ptr->error_fn = error_fn;
    png_ptr->warning_fn = warning_fn;
}
