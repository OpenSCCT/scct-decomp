// aabb_tree_arrays.cpp -- the lists of objects of AABT and of its leaves: template instances
#include "world_tree_views.h"
#include "../level/primitive.h"
#include "../core/array_archive.h"

// The binary keeps this member as a function of its own.
template<> void TSArray<AABTObjectRef>::Empty(INT);             // 0x1dfc00

// The list of all objects of a tree
template INT TArray<AABTObject *>::Add(INT);
template INT TArrayStorage<AABTObject *>::Add(INT, INT);
template void TArrayStorage<AABTObject *>::Empty(INT, INT);

// operator<<: stores the objects of a leaf
template FArchive &operator<<(FArchive &Ar, TSArray<AABTObjectRef> &Array);

// VIEW: part of TSArray, to be joined with core/containers.h. The name is invented.
template<class T> class TCountedArray : public TSArray<T> {
public:
    // Tells an archive that counts memory how large the array is.
    void CountBytes(FArchive &Ar) { Ar.CountBytes(ArrayNum * sizeof(T), ArrayNum * sizeof(T)); }
};

// TCountedArray::CountBytes: tells an archive that counts memory how large a list of pointers is
template void TCountedArray<AABTObject *>::CountBytes(FArchive &);

// Two numbers that belong together. The name is invented.
struct FNumberPair {
    INT unk_0;
    INT unk_4;
};

// A place in an array whose last element is followed by the first. The names are invented.
template<class T> class TRingPlace {
public:
    TArray<T> &Array;
    INT        Index;

    T &GetNext() { return Array(Index < Array.Num() - 1 ? Index + 1 : 0); }
};

// TRingPlace::GetNext: the element behind a place of an array of number pairs that is closed to a ring
template FNumberPair &TRingPlace<FNumberPair>::GetNext();
