// asm_evasions.h -- helpers and tricks that the list in config/asm_helpers.tsv must not excuse
#ifndef ASM_EVASIONS_H
#define ASM_EVASIONS_H

#include "asm_helpers.h"

// Listed, but the function is naked: the row allows nothing.
__declspec(naked) inline void AsmNaked()
{
    __asm {
        emms
        ret
    }
}

#define BARE __declspec(naked)

// Listed, but naked behind a macro. The macro is a finding of its own.
BARE inline void AsmBare()
{
    __asm {
        emms
        ret
    }
}

#define CLOCK_BYTES __asm __emit 0x0f __asm __emit 0x31

// Listed, but its bytes are emitted by a macro. The macro is a finding of its own.
inline void AsmHiddenBytes()
{
    __asm emms
    CLOCK_BYTES
}

// Listed, but the file has two functions of this name: the row allows neither.
inline void AsmTwice(void *Dest)
{
    __asm {
        mov edi, Dest
        stosb
    }
}

// The second one: more than the proof covers.
inline void AsmTwice(void *Dest, int Count)
{
    __asm {
        mov ecx, Count
        mov edi, Dest
        rep movsd
    }
}

#define FILL_BUFFER(Dest, Count) AsmFill(Dest, Count)
#define FILL_DATA AsmFill(Data, Num)
#define END_MEDIA __asm emms

// An object whose constructor is the helper.
struct FCleared {
    FCleared() { AsmFill(Data, 16); }
    char Data[16];
};

// An object that holds one.
struct FClearedHolder {
    FClearedHolder() {}
    FCleared Item;
};

// A class with two methods of one name.
struct FStore {
    void Clear() {}
    void Clear(int Count) { AsmFill(Data, Count); }
    char Data[16];
    unsigned long Start;
    void Begin();
};

#endif
