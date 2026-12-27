// Work item 0159 (wave 3): Versus RVA 0xc97b0-0xc982b.
//   0xc97b0 compiler-generated destructor of a record with three TArray
//           members (+0x08, +0x14, +0x20). Built with /GL and linked with
//           /LTCG: `this` on the stack, ret 4. Record and element names are
//           neutral.
//   0xc9810 AShadowProjector virtual (vtable slot 78) that calls the
//           AProjector version, then sets flag 0x40 on the object at +0x464.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../actor/projectors.h"

class UObject;
// Out of line in another unit (retail 0x1ef20, thiscall).

#pragma pack(push, 4)

// Element types without destructors; only their sizes are known.
struct UnnamedElement_20 { BYTE Body[0x20]; }; // TArray dtor retail 0xaee510
struct UnnamedElement_34 { BYTE Body[0x34]; }; // TArray dtor retail 0xa78e00

template <> TArray<UnnamedElement_20>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(UnnamedElement_20));
}
template <> TArray<UnnamedElement_34>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(UnnamedElement_34));
}

class UnnamedRecord_c97b0
{
public:
    __declspec(noinline) ~UnnamedRecord_c97b0() {}
    INT Field00;
    INT Field04;
    TArray<UnnamedElement_20> Array08;
    TArray<UnnamedElement_34> Array14;
    TArray<UObject *> Objects20;
};

#pragma pack(pop)

// ---------------------------------------------------------------------------
// 0xc9810: AShadowProjector override of vtable slot 78 (the method's engine
// name is not recovered). The object at +0x464 is unnamed; bit 0x40 of its
// word at +0x15c is set after the AProjector version runs.
struct UnnamedTarget_c9810
{
    BYTE unk_0[0x15c];
    DWORD Flags;
};

// RVA 0xc9810
void AShadowProjector::Attach()
{
    AProjector::Attach();
    if (RenderInfo)
        ((UnnamedTarget_c9810 *)RenderInfo)->Flags |= 0x40;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_c97b0(UnnamedRecord_c97b0 *R) { Escape(&GMalloc); R->~UnnamedRecord_c97b0(); Escape(R); }
