// Work item 0025: Versus RVA 0x5f90, the destructor of FObjectsItem.
//
// FAKEMATCH: the original is FObjectsItem::~FObjectsItem, which the compiler writes from the members
// (versus_window_tree_items.h). Link-time code generation gave it `this` on the stack. The plain
// class builds the same code but for one call: this link expands ~FPropertyItemBase in it and
// retail calls that function at 0x5ed0. Extra callers, /Ob1 and the units that define the base did
// not change that. Here a by-value "frame" handle to the object stands for the destructor: the
// compiler destroys it in the callee, member first, then the base, with the same unwind states.
typedef unsigned long DWORD;

// ---------------------------------------------------------------------------
// The item. Its base part is destroyed by RVA 0x5ed0.
struct UnnamedObject_5f90
{
    void* const* VfTable;      // 0x00
    void* const* VfTable2;     // 0x04
    DWORD unk_8[0x12];
    DWORD Field50;             // 0x50
    DWORD Field54;             // 0x54
    DWORD Array[3];            // 0x58 (TArray-like: data, num, max)
};

// Retail 0x10a7bf30: releases a TArray-like member, `this` on the stack.
void __stdcall UnnamedArray_Release(DWORD* Array);
// Retail RVA 0x5ed0: base destructor of UnnamedObject_5f90.
void __stdcall UnnamedObject_5ed0_Destructor(UnnamedObject_5f90* Self);

struct UnnamedObject_5f90_Frame
{
    UnnamedObject_5f90* Self;
    ~UnnamedObject_5f90_Frame() { UnnamedObject_5ed0_Destructor(Self); }
};

struct UnnamedArray_Guard
{
    DWORD* Array;
    UnnamedArray_Guard(DWORD* InArray) : Array(InArray) {}
    ~UnnamedArray_Guard() { UnnamedArray_Release(Array); }
};

// Retail RVA 0x5f90: destructor of UnnamedObject_5f90.
void __stdcall UnnamedObject_5f90_Destructor(UnnamedObject_5f90_Frame Base)
{
    UnnamedArray_Guard Member(Base.Self->Array);
}
