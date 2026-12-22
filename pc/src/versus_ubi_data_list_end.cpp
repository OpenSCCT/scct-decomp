// versus_ubi_data_list_end.cpp -- the place behind the last piece of data of a list

#include "versus_cldata_list.h"

// UbiDataListBase::end
UbiDataIterator UbiDataListBase::end()
{
    return Header;
}
