// jpeg_marker_writer.cpp -- functions at file offsets 0x681d00 to 0x681e50.

// Stdcall function at VA 0x10f81d00 taking one structure: writes the bytes 0xff and 0xd9 through
// the output structure its member 0x18 points to (next byte at 0x00, bytes free at 0x04, a flush
// function at 0x0c). When the buffer fills and the flush function returns zero it stores 0x18 at
// 0x14 of the structure at 0x00 and calls the function at its start. The shape follows the IJG JPEG
// library's end-of-image marker writer, but no evidence names it: the type, function and member
// names are invented; the offsets are the binary's.

struct UnkType_10f81d00;

struct UnkType_10f81d00_Error
{
    void (__stdcall* unk_00)(UnkType_10f81d00* Info);
    unsigned char unk_04[0x14 - 0x4];
    int unk_14;
};

struct UnkType_10f81d00_Output
{
    unsigned char* unk_00;
    unsigned int unk_04;
    void* unk_08;
    int (__stdcall* unk_0c)(UnkType_10f81d00* Info);
};

struct UnkType_10f81d00
{
    UnkType_10f81d00_Error* unk_00;
    unsigned char unk_04[0x18 - 0x4];
    UnkType_10f81d00_Output* unk_18;
};

// EmitByte: writes one byte to the output, flushing it when full. Name invented.
static void EmitByte(UnkType_10f81d00* Info, int Value)
{
    UnkType_10f81d00_Output* Output = Info->unk_18;
    UnkType_10f81d00_Error* Error;
    unsigned char* Next;

    Next = Output->unk_00;
    *Next = (unsigned char)Value;
    Output->unk_00 = Next + 1;
    if ( --Output->unk_04 == 0 )
    {
        if ( !Output->unk_0c(Info) )
        {
            Error = Info->unk_00;
            Error->unk_14 = 0x18;
            Error->unk_00(Info);
        }
    }
}

// Unk_10f81d00
void __stdcall Unk_10f81d00(UnkType_10f81d00* Info)
{
    EmitByte(Info, 0xff);
    EmitByte(Info, 0xd9);
}

// Stdcall function at VA 0x10f81e50 taking one structure: allocates 0x20 bytes through the function
// at 0x00 of the structure its member 0x04 points to (with the arguments structure, 1, 0x20),
// stores the block at 0x164 and fills it with seven function addresses and a zero. The shape
// follows the IJG JPEG library's module initialisers, but no evidence names it: the type, function
// and member names are invented; the offsets and addresses are the binary's.

struct UnkType_10f81e50;

struct UnkType_10f81e50_Memory
{
    void* (__stdcall* unk_0)(UnkType_10f81e50* Info, int Pool, unsigned int Size);
};

struct UnkType_10f81e50_Methods
{
    void (__stdcall* unk_00)(UnkType_10f81e50* Info);
    void (__stdcall* unk_04)(UnkType_10f81e50* Info);
    void (__stdcall* unk_08)(UnkType_10f81e50* Info);
    void (__stdcall* unk_0c)(UnkType_10f81e50* Info);
    void (__stdcall* unk_10)(UnkType_10f81e50* Info);
    void (__stdcall* unk_14)(UnkType_10f81e50* Info);
    void (__stdcall* unk_18)(UnkType_10f81e50* Info);
    int unk_1c;
};

struct UnkType_10f81e50
{
    void* unk_000;
    UnkType_10f81e50_Memory* unk_004;
    unsigned char unk_008[0x164 - 0x8];
    UnkType_10f81e50_Methods* unk_164;
};

void __stdcall Unk_10f81ac0(UnkType_10f81e50* Info);

void __stdcall Unk_10f81b50(UnkType_10f81e50* Info);

void __stdcall Unk_10f81c40(UnkType_10f81e50* Info);

void __stdcall Unk_10f81d00(UnkType_10f81e50* Info);

void __stdcall Unk_10f81d60(UnkType_10f81e50* Info);

void __stdcall Unk_10f81a10(UnkType_10f81e50* Info);

void __stdcall Unk_10f81a90(UnkType_10f81e50* Info);

// Unk_10f81e50
void __stdcall Unk_10f81e50(UnkType_10f81e50* Info)
{
    UnkType_10f81e50_Methods* Methods;

    Methods = (UnkType_10f81e50_Methods*)Info->unk_004->unk_0(Info, 1, sizeof(UnkType_10f81e50_Methods));
    Info->unk_164 = Methods;
    Methods->unk_00 = Unk_10f81ac0;
    Methods->unk_04 = Unk_10f81b50;
    Methods->unk_08 = Unk_10f81c40;
    Methods->unk_0c = Unk_10f81d00;
    Methods->unk_10 = Unk_10f81d60;
    Methods->unk_14 = Unk_10f81a10;
    Methods->unk_18 = Unk_10f81a90;
    Methods->unk_1c = 0;
}
