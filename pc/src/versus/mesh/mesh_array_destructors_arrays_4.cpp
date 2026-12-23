// mesh_array_destructors_arrays_4.cpp -- destructors of three arrays of a skeletal mesh instance
// The channels, the bone scalers and the coordinate systems of the bones.

#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_add_zeroed.h"
#include "../core/array_add.h"
#include "../core/array_construct.h"
#include "../core/array_remove.h"

struct Unnamed_Elem90 { char unk_0[0x90]; };
struct Unnamed_Elem3c { char unk_0[0x3c]; };
struct Unnamed_Elem30 { char unk_0[0x30]; };

template class TArray<Unnamed_Elem90>;
template class TArray<Unnamed_Elem3c>;
template class TArray<Unnamed_Elem30>;

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_a52b0(TArray<Unnamed_Elem90> *A) { Escape(&GMalloc); A->~TArray<Unnamed_Elem90>(); }
void Driver_a5320(TArray<Unnamed_Elem3c> *A) { Escape(&GMalloc); A->~TArray<Unnamed_Elem3c>(); }
void Driver_a5390(TArray<Unnamed_Elem30> *A) { Escape(&GMalloc); A->~TArray<Unnamed_Elem30>(); }

// Unreal-style InternalConstructor placement thunk
// (new((EInternal*)X) TClass()). The constructed class is unidentified, so
// a neutral name is used. Its constructor at RVA 0xa5440 was link-time
// generated and takes "this" on the stack (ret 4); it is declared as a
// __stdcall function taking the object, and the inline constructor forwards
// to it.
enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Mem) { return Mem; }
inline void operator delete(void *, EInternal *) {}

class UnnamedClass_a5440;
// FAKEMATCH: the original is an ordinary member function; the link passes its
// object on the stack, which __stdcall imitates here.
void __stdcall UnnamedClass_a5440_Construct(UnnamedClass_a5440 *This);

class UnnamedClass_a5440 {
public:
    UnnamedClass_a5440() { UnnamedClass_a5440_Construct(this); }
};

void InternalConstructor_a5400(void *X)
{
    new ((EInternal *)X) UnnamedClass_a5440();
}
