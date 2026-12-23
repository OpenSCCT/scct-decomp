// versus_ubi_config_pairs.cpp -- the elements of the settings maps: a name and what it stands for

#include "versus_ubi_config_file.h"

// pair::pair: the elements the two maps put in for a name they do not have.
template struct _STL::pair<const clDataText, clElement*>;
template struct _STL::pair<const clDataText, clSection*>;
