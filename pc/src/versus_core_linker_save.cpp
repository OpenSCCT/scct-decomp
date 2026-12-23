// versus_core_linker_save.cpp -- destructor of the package saver
#include "versus_core_linkers.h"
#include "versus_memory_operators.h"

// ULinkerSave::~ULinkerSave
ULinkerSave::~ULinkerSave()
{
    ConditionalDestroy();
}
