// Work item 0324: Versus RVA 0x10bd60-0x10bdf3 (LTCG object).
// 0x10bd60 is TArray<T>::RemoveItem for a 4-byte element (array in EDI).
// 0x10bda0 constructs an unidentified FArray-derived container with an
// initial capacity of 4 sixteen-byte elements (neutral name).
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_remove_item.h"

// RVA 0x10bd60
template INT TArray<INT>::RemoveItem(const INT &Item);

struct FElement16_10bda0 { DWORD A, B, C, D; };

// RVA 0x10bda0: neutral name; capacity of four 16-byte elements up front.
class UnnamedArray_10bda0 : public FArray
{
public:
    UnnamedArray_10bda0()
    {
        ArrayMax = 4;
        Data = GMalloc->Malloc(ArrayMax * sizeof(FElement16_10bda0), L"FArray::Empty");
    }
};

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Escape(void *);
INT Driver_10bd60(TArray<INT> *A, INT *Item) { return A->RemoveItem(*Item); }
void Driver_10bda0(void *Mem) { Escape(&GMalloc); new(Mem) UnnamedArray_10bda0; }
