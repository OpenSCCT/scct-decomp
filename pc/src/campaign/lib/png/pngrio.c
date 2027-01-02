/* pngrio.c -- input of the PNG reader */
#include "png_functions.h"

/* png_read_data: hands a read to the function of the user. Identified by its message; the name is
   that of libpng. */
void png_read_data(png_structp png_ptr, png_bytep data, png_size_t length)
{
    if (png_ptr->read_data_fn != NULL)
        (*(png_ptr->read_data_fn))(png_ptr, data, length);
    else
        png_error(png_ptr, "Call to NULL read function");
}

/* png_set_read_fn: takes the read function of the user. Identified by its warning; the name is that
   of libpng. */
void png_set_read_fn(png_structp png_ptr, png_voidp io_ptr, png_rw_ptr read_data_fn)
{
    png_ptr->io_ptr = io_ptr;
    png_ptr->read_data_fn = read_data_fn;
    if (png_ptr->write_data_fn != NULL) {
        png_ptr->write_data_fn = NULL;
        png_warning(png_ptr,
            "It's an error to set both read_data_fn and write_data_fn in the ");
        png_warning(png_ptr, "same structure.  Resetting write_data_fn to NULL.");
    }
    png_ptr->output_flush_fn = NULL;
}
