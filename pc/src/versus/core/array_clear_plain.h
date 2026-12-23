// array_clear_plain.h -- TArray::Empty with a slack for arrays whose elements have no destructor
//
// Include it before anything that reads core/array_clear.h, whose place it takes.
#ifndef VERSUS_CORE_ARRAY_CLEAR_H
#define VERSUS_CORE_ARRAY_CLEAR_H

#include "containers.h"

template<class T> inline void TArray<T>::Empty(INT Slack)
{
    FArray::Empty(sizeof(T), Slack);
}

#endif
