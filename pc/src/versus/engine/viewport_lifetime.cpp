// viewport_lifetime.cpp -- FViewportRecords::FViewportRecords
// This is TArray<T>::RemoveItem for a 4-byte element. This constructs an unidentified
// FArray-derived container with an initial capacity of 4 sixteen-byte elements.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_remove_item.h"

template INT TArray<INT>::RemoveItem(const INT &Item);

struct FViewportRecord { DWORD A, B, C, D; };

// FViewportRecords
class FViewportRecords : public FArray
{
public:
    FViewportRecords()
    {
        ArrayMax = 4;
        Data = GMalloc->Malloc(ArrayMax * sizeof(FViewportRecord), L"FArray::Empty");
    }
};

// Scaffolding for the link, not part of the units.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Escape(void *);
INT Driver_10bd60(TArray<INT> *A, INT *Item) { return A->RemoveItem(*Item); }
void Driver_10bda0(void *Mem) { Escape(&GMalloc); new(Mem) FViewportRecords; }
