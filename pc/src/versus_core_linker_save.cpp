// versus_core_linker_save.cpp -- destructor of the package saver
#include "versus_core_linkers.h"

// ULinkerSave::~ULinkerSave
ULinkerSave::~ULinkerSave()
{
    ConditionalDestroy();
}
