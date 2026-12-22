// versus_object_arrays.h -- the object system's own arrays
//
// The arrays stand together in retail at 0x10cc9e74-0x10cc9ec4. Root, Objects and Available are
// known from the functions that fill them; the other names are invented.
#ifndef VERSUS_OBJECT_ARRAYS_H
#define VERSUS_OBJECT_ARRAYS_H

#include "versus_core_class.h"

enum {
    RF_Unreachable = 0x2,
    RF_TagExp = 0x10,
    RF_TagGarbage = 0x40
};

// An array that can free its elements and its storage at once.
template <class T> class TObjectArray : public TArray<T> {
public:
    INT RemoveItem(const T &Item);
    void Clear()
    {
        for (INT i = 0; i < ArrayNum; i++)
            (&(*this)(i))->~T();
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

struct FPreferencesInfo {
    FString A, B, C;
    INT unk_24[2];

    ~FPreferencesInfo();
};
struct UnnamedRecord_1f720 {
    FString A, B, C, D, E;

    ~UnnamedRecord_1f720();
};

class TObjectArrays {
public:
    static void PurgeGarbage();

    static TObjectArray<UObject *> Objects;
    static TObjectArray<UObject *> Loaded;
    static TObjectArray<INT> Available;
    static TObjectArray<UObject *> Loaders;
    static TObjectArray<UObject *> Root;
    static TObjectArray<FPreferencesInfo> Preferences;
    static TObjectArray<UnnamedRecord_1f720> Registry;
    static UBOOL bInitialized;
};

#endif
