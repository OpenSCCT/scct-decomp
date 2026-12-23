// asm_helpers.h -- inline helpers with assembly, for the list in config/asm_helpers.tsv
#ifndef ASM_HELPERS_H
#define ASM_HELPERS_H

// Listed: its block is no finding on a function that has code of its own.
inline void AsmFill(void *Dest, int Count)
{
    __asm {
        mov ecx, Count
        mov edi, Dest
        xor eax, eax
        rep stosb
    }
}

// Listed as well, and an instruction without a block.
inline unsigned long AsmClock()
{
    __asm rdtsc
}

// Not listed.
inline void AsmUnlisted(void *Dest)
{
    __asm {
        mov edi, Dest
        stosb
    }
}

// Listed, but no inline function: the row allows nothing.
void AsmOutOfLine(void *Dest)
{
    __asm {
        mov edi, Dest
        stosb
    }
}

// Listed, but its bytes are emitted: the row allows nothing.
inline void AsmEmitted()
{
    __asm {
        __emit 0x0f
        __emit 0x31
    }
}

// FAKEMATCH: the original is not known. The list excuses the assembly, never the mark.
inline void AsmMarked(void *Dest)
{
    __asm {
        mov edi, Dest
        stosb
    }
}

// Only passes its arguments on.
inline void FillAll(void *Dest, int Count)
{
    AsmFill(Dest, Count);
}

#endif
