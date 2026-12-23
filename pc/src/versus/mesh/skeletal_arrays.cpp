// skeletal_arrays.cpp -- arrays of coordinate systems, motion chunks, tracks and bones

#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"

// Small array (Data, Num) with exact-size allocation; element of 0x30 bytes.
struct UnnamedElement_c0d80 { INT unk_0[12]; };

class FSArray_c0d80
{
public:
    void *Data;
    INT ArrayNum;
    INT Add(INT Count);
};

__declspec(noinline) INT FSArray_c0d80::Add(INT Count)
{
    INT Index = ArrayNum;
    ArrayNum += Count;
    INT Bytes = ArrayNum * sizeof(UnnamedElement_c0d80);
    if (Data == 0)
        Data = Bytes > 0 ? GMalloc->Malloc(Bytes, L"FSArray::Add") : 0;
    else
        Data = GMalloc->Realloc(Data, Bytes, L"FSArray");
    return Index;
}

// 0x68-byte element with a virtual destructor.
class UnnamedElement_c0de0
{
public:
    virtual ~UnnamedElement_c0de0();
    INT unk_4[25];
};

class TArray_c0de0 : public FArray
{
public:
    void Empty(INT Slack);
};

__declspec(noinline) void TArray_c0de0::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&((UnnamedElement_c0de0 *)Data)[i])->~UnnamedElement_c0de0();
    FArray::Empty(sizeof(UnnamedElement_c0de0), Slack);
}

struct UnnamedElement_c0e20 { INT unk_0[10]; };
struct UnnamedElement_c0e90 { INT unk_0[16]; };

class TArray_c0e20 : public FArray
{
public:
    __declspec(noinline) ~TArray_c0e20() { Remove(0, ArrayNum, sizeof(UnnamedElement_c0e20)); }
};

class TArray_c0e90 : public FArray
{
public:
    __declspec(noinline) ~TArray_c0e90() { Remove(0, ArrayNum, sizeof(UnnamedElement_c0e90)); }
};

// Scaffolding for the link, not part of the unit.
void Escape(void *);
INT Driver_c0d80(FSArray_c0d80 *A, INT N) { Escape(&GMalloc); return A->Add(N); }
void Driver_c0de0(TArray_c0de0 *A, INT S) { Escape(&GMalloc); A->Empty(S); }
void Driver_c0e20(TArray_c0e20 *A) { Escape(&GMalloc); A->~TArray_c0e20(); }
void Driver_c0e90(TArray_c0e90 *A) { Escape(&GMalloc); A->~TArray_c0e90(); }
