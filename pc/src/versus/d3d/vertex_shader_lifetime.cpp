// Work item 0033: RVA 0x6a2f0, the constructor of a vertex shader record from a declaration.
// It turns the declaration's streams into a list of codes and links the record into the owner's
// list at owner+0x40b4. The class name is neutral.
#include "shader_lists.h"
#include "../core/memory_allocator.h"

struct UnnamedOwner_6a790
{
    char unk_0[0x40b4];
    UnnamedRecord_6a790 *Records;       // +0x40b4: list head
};

// FArray::Add, the function at RVA 0x118f0. The compiler expands it here.
inline INT FArray::Add(INT Count, INT ElementSize)
{
    INT Index = ArrayNum;
    if ((ArrayNum += Count) > ArrayMax) {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (Data == 0)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    return Index;
}

UnnamedRecord_6a790::UnnamedRecord_6a790(UnnamedOwner_6a790 *InOwner, const FShaderDeclaration &InDeclaration)
{
    Owner = InOwner;
    Declaration = InDeclaration;
    for (INT i = 0; i < Declaration.NumStreams; i++) {
        Codes.AddItem(i | 0x20000000);
        for (INT j = 0; j < Declaration.Streams[i].NumComponents; j++) {
            DWORD Hi = 0;
            DWORD Lo = 0;
            INT A = Declaration.Streams[i].Components[j].Type;
            if (A == 0) Hi = 3;
            else if (A == 1) Hi = 2;
            else if (A == 2) Hi = 1;
            else if (A == 3) Hi = 0;
            else if (A == 4) Hi = 4;
            INT B = Declaration.Streams[i].Components[j].Function;
            if (B == 0) Lo = 0;
            else if (B == 1) Lo = 3;
            else if (B == 2) Lo = 5;
            else if (B == 3) Lo = 6;
            else if (B == 4) Lo = 7;
            else if (B == 5) Lo = 8;
            else if (B == 6) Lo = 9;
            else if (B == 7) Lo = 10;
            else if (B == 8) Lo = 11;
            else if (B == 9) Lo = 12;
            else if (B == 10) Lo = 13;
            else if (B == 11) Lo = 14;
            Codes.AddItem(((Hi | 0x4000) << 16) | Lo);
        }
    }
    Codes.AddItem(0xffffffff);
    Next = Owner->Records;
    Owner->Records = this;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }
inline void operator delete(void *, void *) {}
void Driver_6a2f0(void *Mem, UnnamedOwner_6a790 *O, const FShaderDeclaration *T)
{
    Escape(&GMalloc);
    new (Mem) UnnamedRecord_6a790(O, *T);
}
