// lazy_array.h -- FLazyLoader and TLazyArray, an array that is read from its archive on demand
//
// The bodies that retail keeps out of line in some callers and expands in others are in
// lazy_array_load.h, lazy_array_unload.h and lazy_array_destroy.h.
//
// Unload is not virtual: the tables of the arrays (0x308b00 for bytes, 0x309f84 to 0x309f90 for the
// mesh data) hold Load alone, and the sound device calls 0xf4860 with the array in ESI.
#ifndef VERSUS_CORE_LAZY_ARRAY_H
#define VERSUS_CORE_LAZY_ARRAY_H

#include "containers.h"

class FArchive;

class FLazyLoader {
public:
    FLazyLoader() : SavedAr(0), SavedPos(0) {}
    virtual void Load() = 0;

    FArchive *SavedAr;
    INT SavedPos;                           // of the data; negative once it has been loaded
};

template<class T> class TLazyArray : public FLazyLoader, public TArray<T> {
public:
    TLazyArray(INT InNum = 0) : TArray<T>(InNum) {}
    ~TLazyArray();                          // detaches the array from its archive; 0xa8df0 for bytes
    virtual void Load();                    // 0xa8e50 for bytes
    void Unload();                          // 0xf4860 for bytes
};

#endif
