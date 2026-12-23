// asm_copy.h -- a helper with a listed name in a file the list does not name

// Not listed: the row is for asm_helpers.h.
inline void AsmFill(void *Dest, int Count)
{
    __asm {
        mov ecx, Count
        mov edi, Dest
        rep stosb
    }
}
