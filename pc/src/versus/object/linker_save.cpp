// linker_save.cpp -- destructor of the package saver
#include "linkers.h"
#include "../core/memory_operators.h"
#include "object_destroy.h"

// ULinkerSave::~ULinkerSave
ULinkerSave::~ULinkerSave()
{
    ConditionalDestroy();
}
