// no_init_array_index.h -- indexing an array member of a script class
//
// The class of these members is TArrayNoInit (its name is among the strings of the shipped editor).
// Its accessor calls the one of TArray: retail keeps such a function at 0xe59f0, unoptimized.
#ifndef VERSUS_CORE_NO_INIT_ARRAY_INDEX_H
#define VERSUS_CORE_NO_INIT_ARRAY_INDEX_H

#include "../static_mesh/static_mesh_arrays.h"

template<class T> class TArrayNoInit : public TArray<T> {
public:
    T &operator()(INT Index) { return TArray<T>::operator()(Index); }
};

#endif
