// jpeg_memory.cpp -- functions at file offsets 0x6abf10 to 0x6ac0b0.

// Stdcall function at VA 0x10fabf10 taking an unused pointer and a size: allocates the size plus 16
// bytes with the cdecl function at VA 0x10f32558, rounds the block up to the next 16-byte boundary
// past its start, stores the distance in the byte before it and returns the rounded address, or
// null when the allocation fails. The function names are invented; the addresses are the binary's.

void* __cdecl Unk_10f32558(unsigned int Size);

// Unk_10fabf10
void* __stdcall Unk_10fabf10(void* Info, unsigned int Size)
{
    unsigned char* Block = (unsigned char*)Unk_10f32558(Size + 16);
    unsigned char* Aligned;

    if ( Block == 0 )
    {
        return 0;
    }
    Aligned = (unsigned char*)( ( (unsigned int)Block + 16 ) & ~15 );
    Aligned[-1] = (unsigned char)( Aligned - Block );
    return Aligned;
}

// Stdcall function at VA 0x10fabf40 taking three arguments: when the second is not null, frees the
// block it lies in with the C runtime free (VA 0x10f3256a, named in
// pc/evidence/library-functions.tsv); the byte just before the pointer holds its distance from the
// start of the block. The first and third arguments are unused. All other names are invented.

extern "C" void __cdecl free(void* Block);

// Unk_10fabf40
void __stdcall Unk_10fabf40(void* Unused, unsigned char* Pointer, int UnusedSize)
{
    if ( Pointer )
    {
        free(Pointer - Pointer[-1]);
    }
}

// Stdcall function at VA 0x10fabf60 taking an unused pointer and a size: allocates the size plus 16
// bytes with the cdecl function at VA 0x10f32558, rounds the block up to the next 16-byte boundary
// past its start, stores the distance in the byte before it and returns the rounded address, or
// null when the allocation fails. The function names are invented; the addresses are the binary's.

// Unk_10fabf60
void* __stdcall Unk_10fabf60(void* Info, unsigned int Size)
{
    unsigned char* Block = (unsigned char*)Unk_10f32558(Size + 16);
    unsigned char* Aligned;

    if ( Block == 0 )
    {
        return 0;
    }
    Aligned = (unsigned char*)( ( (unsigned int)Block + 16 ) & ~15 );
    Aligned[-1] = (unsigned char)( Aligned - Block );
    return Aligned;
}

// Stdcall function at VA 0x10fabf90 taking three arguments: when the second is not null, frees the
// block it lies in with the C runtime free (VA 0x10f3256a, named in
// pc/evidence/library-functions.tsv); the byte just before the pointer holds its distance from the
// start of the block. The first and third arguments are unused. All other names are invented.

// Unk_10fabf90
void __stdcall Unk_10fabf90(void* Unused, unsigned char* Pointer, int UnusedSize)
{
    if ( Pointer )
    {
        free(Pointer - Pointer[-1]);
    }
}

// Stdcall function at VA 0x10fac0b0 taking three arguments: stores the result of the function at VA
// 0x110938b8 at 0x0c of the second; when it is null, stores 0x3f at 0x14 of the error structure the
// first points to, copies an empty string into its buffer at 0x18 with strncpy (at most 80 bytes)
// and calls the error structure's function at 0x00. It then fills the second structure with three
// function addresses. The third argument is unused. The shape follows the IJG JPEG library's
// backing-store opener, but no evidence names it: the type, function and member names are invented;
// the offsets and addresses are the binary's.

extern "C" char* __cdecl strncpy(char* Dest, const char* Source, unsigned int Count);
struct UnkType_10fac0b0;

struct UnkType_10fac0b0_Error
{
    void (__stdcall* unk_00)(UnkType_10fac0b0* Info);
    unsigned char unk_04[0x14 - 0x4];
    int unk_14;
    char unk_18[80];
};

struct UnkType_10fac0b0
{
    UnkType_10fac0b0_Error* unk_00;
};

struct UnkType_10fac0b0_Store
{
    void (__stdcall* unk_00)(UnkType_10fac0b0* Info, UnkType_10fac0b0_Store* Store);
    void (__stdcall* unk_04)(UnkType_10fac0b0* Info, UnkType_10fac0b0_Store* Store);
    void (__stdcall* unk_08)(UnkType_10fac0b0* Info, UnkType_10fac0b0_Store* Store);
    void* unk_0c;
};

void* __cdecl Unk_110938b8();

void __stdcall Unk_10fabfd0(UnkType_10fac0b0* Info, UnkType_10fac0b0_Store* Store);

void __stdcall Unk_10fac030(UnkType_10fac0b0* Info, UnkType_10fac0b0_Store* Store);

void __stdcall Unk_10fac090(UnkType_10fac0b0* Info, UnkType_10fac0b0_Store* Store);

// Unk_10fac0b0
void __stdcall Unk_10fac0b0(UnkType_10fac0b0* Info, UnkType_10fac0b0_Store* Store, long Size)
{
    UnkType_10fac0b0_Error* Error;

    if ( ( Store->unk_0c = Unk_110938b8() ) == 0 )
    {
        Error = Info->unk_00;
        Error->unk_14 = 0x3f;
        strncpy(Error->unk_18, "", 80);
        Info->unk_00->unk_00(Info);
    }
    Store->unk_00 = Unk_10fabfd0;
    Store->unk_04 = Unk_10fac030;
    Store->unk_08 = Unk_10fac090;
}
