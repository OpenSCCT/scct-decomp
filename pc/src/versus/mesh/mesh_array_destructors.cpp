// mesh_array_destructors_arrays.cpp -- the destructor of an array of 36-byte elements
#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"

struct Element_a36e0 { INT Fields[9]; };

template class TArray<Element_a36e0>;

// Scaffolding for the link, not part of the units.
void Escape(void *);

void Driver_a36e0(TArray<Element_a36e0> *A, TArray<Element_a36e0> *B)
{
    Escape(&GMalloc);
    A->~TArray<Element_a36e0>();
    B->~TArray<Element_a36e0>();
}
