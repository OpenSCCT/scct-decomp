// string_free.h -- the destructor of FString for the functions that have it in line
#ifndef VERSUS_CORE_STRING_FREE_H
#define VERSUS_CORE_STRING_FREE_H

#include "containers.h"

inline FString::~FString()
{
    Empty();
}

#endif
