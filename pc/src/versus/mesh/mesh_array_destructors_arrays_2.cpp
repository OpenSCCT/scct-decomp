// mesh_array_destructors_arrays_2.cpp -- arrays of animation sequences and of mesh sections

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../object/object_flags.h"
#include "../object/object_destroy.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"

template <class T> __declspec(noinline) void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

// The elements' destructors.
struct UnnamedElement_2C;
struct UnnamedElement_5C;
// FAKEMATCH: the original is an ordinary member function; the link passes its
// object on the stack, which __stdcall imitates here.
void __stdcall UnnamedElement_2C_Destroy(UnnamedElement_2C *Self); // 0x86010
void __stdcall UnnamedElement_5C_Destroy(UnnamedElement_5C *Self); // 0x861a0

struct UnnamedElement_2C
{
    DWORD unk_0[11];
    ~UnnamedElement_2C() { UnnamedElement_2C_Destroy(this); }
};

struct UnnamedElement_5C
{
    DWORD unk_0[23];
    ~UnnamedElement_5C() { UnnamedElement_5C_Destroy(this); }
};

// ---------------------------------------------------------------------------
// 0xa4060: destructor of a UObject subclass (vtable at 0x10c0a6b0).

// The destructors of the members.
// FAKEMATCH: the original is an ordinary member function; the link passes its object on the stack,
// which __stdcall imitates here.
void __stdcall UnnamedArray_Release(void *Array);            // 0x17bf30
// FAKEMATCH: the original is an ordinary member function; the link passes its
// object on the stack, which __stdcall imitates here.
void __stdcall UnnamedMember_124_Destroy(void *Member);      // 0x1edf20
// FAKEMATCH: the original is an ordinary member function; the link passes its
// object on the stack, which __stdcall imitates here.
void __stdcall UnnamedMember_130_Destroy(void *Member);      // 0x1fb4d0
// FAKEMATCH: the original is an ordinary member function; the link passes its
// object on the stack, which __stdcall imitates here.
void __stdcall UnnamedMember_14C_Destroy(void *Member);      // 0x1ee510
// FAKEMATCH: the original is an ordinary member function; the link passes its
// object on the stack, which __stdcall imitates here.
void __stdcall UnnamedArray2C_Destroy(TArray<UnnamedElement_2C> *Array); // 0xa4170

struct UnnamedArray_Member
{
    DWORD Data[3];
    ~UnnamedArray_Member() { UnnamedArray_Release(this); }
};
struct UnnamedArray2C_Member
{
    DWORD Data[3];
    ~UnnamedArray2C_Member() { UnnamedArray2C_Destroy((TArray<UnnamedElement_2C> *)this); }
};
struct UnnamedMember_124
{
    DWORD Data[3];
    ~UnnamedMember_124() { UnnamedMember_124_Destroy(this); }
};
struct UnnamedMember_130
{
    DWORD Data[7];
    ~UnnamedMember_130() { UnnamedMember_130_Destroy(this); }
};
struct UnnamedMember_14C
{
    DWORD Data[9];
    ~UnnamedMember_14C() { UnnamedMember_14C_Destroy(this); }
};

inline void *operator new(unsigned int, void *Mem) { return Mem; }

enum { INDEX_NONE = -1 };

// Base class (destructor at 0xa3f50). UObject layout for the first fields.
class UnnamedBase_A3F50
{
public:
    INT Index;          // 0x04
    DWORD unk_8[5];
    DWORD ObjectFlags;  // 0x1c
    DWORD unk_20[0x35];
    __declspec(dllimport) void Destroy();
    virtual ~UnnamedBase_A3F50();
    void ConditionalDestroy()
    {
        if (Index != INDEX_NONE && !(ObjectFlags & RF_Destroyed))
        {
            ObjectFlags |= RF_Destroyed;
            ObjectFlags &= ~RF_DebugDestroy;
            Destroy();
        }
    }
};

class UnnamedClass_A4060 : public UnnamedBase_A3F50
{
public:
    UnnamedArray_Member ArrayF4;      // 0xf4
    UnnamedArray_Member Array100;     // 0x100
    UnnamedArray_Member Array10C;     // 0x10c
    UnnamedArray2C_Member Array118;   // 0x118
    UnnamedMember_124 Member124;      // 0x124
    UnnamedMember_130 Member130;      // 0x130
    UnnamedMember_14C Member14C;      // 0x14c
    UnnamedElement_2C Elements[4];    // 0x170
    ~UnnamedClass_A4060();
};

UnnamedClass_A4060::~UnnamedClass_A4060()
{
    ConditionalDestroy();
}

// The section list: its index buffer draws an id from the counter that all render resources share.
extern void *const UnnamedMember_1126E0_vftable[];
extern unsigned __int64 UnnamedMember_1126E0_Counter; // 0x10c96930
#pragma pack(push, 4)
struct UnnamedMember_1126E0
{
    void *const *VfTable;
    DWORD Field04;
    DWORD Field08;
    DWORD Field0C;
    unsigned __int64 Id;   // 0x10
    DWORD Field18;
    __declspec(noinline) UnnamedMember_1126E0()
    {
        VfTable = UnnamedMember_1126E0_vftable;
        Field04 = 0;
        Field08 = 0;
        Field0C = 0;
        Id = UnnamedMember_1126E0_Counter++ * 0x100 + 0xe2;
        Field18 = 0;
    }
};
#pragma pack(pop)

struct UnnamedStruct_A4230
{
    DWORD Field00;
    UnnamedMember_1126E0 Member;          // 0x04
    TArray<UnnamedElement_2C> Array;      // 0x20 (element type unknown)
    UnnamedStruct_A4230();
};

__declspec(noinline) UnnamedStruct_A4230::UnnamedStruct_A4230()
{
    Array.Data = 0;
    Array.ArrayNum = 0;
    Array.ArrayMax = 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_a4170(TArray<UnnamedElement_2C> *Array)
{
    Escape(&GMalloc);
    Array->~TArray();
}
void Driver_a4250(TArray<UnnamedElement_5C> *Array)
{
    Escape(&GMalloc);
    Array->~TArray();
}
// The constructor has callers outside the module too, so its address is taken as well.
UnnamedStruct_A4230 *Driver_a4230(UnnamedStruct_A4230 *Mem)
{
    return new (Mem) UnnamedStruct_A4230;
}
