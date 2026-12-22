// versus_core_link.cpp -- the engine's array and string routines, linked in as context
//
// Versus was linked with link-time code generation: a caller's code depends on the bodies of the
// functions it calls. This file is never a unit of its own. Units name it as ltcg_context so that
// the linker sees what FArray and FString really do. Each body is the one recorded, byte for
// byte, in the unit the comment above it names. Retail calls each from many places, too many to
// inline; noinline stands for the callers this link does not have.

typedef int INT;
typedef unsigned long DWORD;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src, unsigned int Count);
extern "C" void *__cdecl memset(void *Dest, int Value, unsigned int Count);
#pragma intrinsic(memset)

class FArray {
public:
    __declspec(noinline) INT Add(INT Count, INT ElementSize);
    __declspec(noinline) INT AddZeroed(INT ElementSize, INT Count);
    __declspec(noinline) void Insert(INT Index, INT Count, INT ElementSize);
    __declspec(noinline) void Remove(INT Index, INT Count, INT ElementSize);
    __declspec(noinline) void Empty(INT ElementSize, INT Slack);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

// FArray::Insert (versus-vd-4450)
void FArray::Insert(INT Index, INT Count, INT ElementSize)
{
    INT OldNum = ArrayNum;
    if ((ArrayNum += Count) > ArrayMax) {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Insert");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    memmove((BYTE *)Data + (Index + Count) * ElementSize, (BYTE *)Data + Index * ElementSize,
            (OldNum - Index) * ElementSize);
}

// FArray::Add (versus-array-add)
INT FArray::Add(INT Count, INT ElementSize)
{
    INT Index = ArrayNum;
    if ((ArrayNum += Count) > ArrayMax) {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    return Index;
}

// FArray::Empty (versus-vd-4550)
void FArray::Empty(INT ElementSize, INT Slack)
{
    ArrayNum = 0;
    if (Slack) {
        if (ArrayMax != Slack) {
            ArrayMax = Slack;
            if (!Data)
                Data = GMalloc->Malloc(ElementSize * Slack, L"FArray::Empty");
            else
                Data = GMalloc->Realloc(Data, ElementSize * Slack, L"FArray");
        }
    } else if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// FArray::Remove (versus-array-remove)
void FArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize, (BYTE *)Data + (Index + Count) * ElementSize,
                (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if ((3 * ArrayNum < 2 * ArrayMax || (ArrayMax - ArrayNum) * ElementSize >= 16384)
            && (ArrayMax - ArrayNum > 64 || ArrayNum == 0)) {
            ArrayMax = ArrayNum;
            if (!ArrayNum) {
                GMalloc->Free(Data);
                Data = 0;
            } else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
    }
}

// FArray::AddZeroed (versus-array-add-zeroed)
INT FArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    memset((BYTE *)Data + Index * ElementSize, 0, Count * ElementSize);
    return Index;
}

// Retail also calls these three from objects built without link-time code generation, which holds
// them to the ordinary member convention. Taking their addresses has the same effect here.
INT (FArray::*GCoreLinkAdd)(INT, INT) = &FArray::Add;
void (FArray::*GCoreLinkRemove)(INT, INT, INT) = &FArray::Remove;
void (FArray::*GCoreLinkEmpty)(INT, INT) = &FArray::Empty;
