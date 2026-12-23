// versus_ubi_data_byte_size.cpp -- how many bytes a block of the ubi.com library holds

#include "versus_ubi_data_list.h"

// clDataBin::ByteSize
unsigned clDataBin::ByteSize() const
{
    return size();
}
