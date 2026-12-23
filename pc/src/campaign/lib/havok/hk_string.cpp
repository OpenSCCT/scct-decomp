// hk_string.cpp -- functions at file offsets 0x4ffc00 to 0x4ffeb0.

// File offset 0x4ffc00, VA 0x10dffc00: it compares two byte strings through the compiler's inline
// strcmp and returns -1, 0 or 1. It has no this pointer. The function and parameter names are
// invented; the bytes are the binary's.

extern "C" int __cdecl strcmp(const char* First, const char* Second);
#pragma intrinsic(strcmp)

// Unk_10dffc00
int Unk_10dffc00(const char* First, const char* Second)
{
    return strcmp(First, Second);
}

// File offset 0x4ffeb0, VA 0x10dffeb0: it fills Count bytes at Dest with Value, through the
// compiler's inline memset. It has no this pointer. The function and parameter names are invented;
// the bytes are the binary's.

extern "C" void* __cdecl memset(void* Dest, int Value, unsigned int Count);
#pragma intrinsic(memset)

// Unk_10dffeb0
void Unk_10dffeb0(void* Dest, int Value, unsigned int Count)
{
    memset(Dest, Value, Count);
}
