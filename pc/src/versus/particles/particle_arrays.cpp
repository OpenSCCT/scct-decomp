// particle_arrays.cpp -- the destructor of the emitters' array of particles

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/sized_elements.h"
#include "../core/containers.h"
#include "../core/array_remove.h"

// FAKEMATCH: the original is not known. Every other copy of this destructor clears ArrayMax as well;
// the two here leave it alone.
inline FArray::~FArray()
{
	if( Data )
	{
		GMalloc->Free( Data );
		Data = 0;
	}
	ArrayNum = 0;
}

template<class T> __declspec(noinline) TArray<T>::~TArray()
{
	FArray::Remove( 0, ArrayNum, sizeof(T) );
}

template class TArray<UnnamedElement_a2960>;

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_a2960(TArray<UnnamedElement_a2960> *A) { Escape(&GMalloc); A->~TArray(); }
