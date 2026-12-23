// station_url.cpp -- functions at file offsets 0x491210 to 0x4915f0.

// Thiscall method at VA 0x10d91210, from StationURL.cpp (the wide file name and line 408 it passes
// to the allocator). It frees the length-prefixed 16-bit buffer at 0x00; given a text, it measures
// it with 0x10f32740, allocates a buffer for its characters and terminator plus the length word,
// stores the length, points 0x00 at the characters and copies the text there with 0x10f331b9. The
// class, method and parameter names are invented.

unsigned int Unk_10f32740(const unsigned short* Text);

void Unk_10f331b9(unsigned short* Target, const unsigned short* Source);

void* Unk_10d8b460();

void* Unk_10d8b4e0(void* Heap, int Size, const unsigned short* File, int Line, int Tag);

void Unk_10d8b550(void* Heap, void* Block, int Tag);

class UnkType_10d91210
{
public:
    void Unk_10d91210(const unsigned short* Text);

private:
    unsigned short* unk_0;
};

// UnkType_10d91210::Unk_10d91210
void UnkType_10d91210::Unk_10d91210(const unsigned short* Text)
{
    int Length;
    int* Block;
    unsigned short* Buffer;

    if ( unk_0 )
    {
        Unk_10d8b550(Unk_10d8b460(), (int*)unk_0 - 1, 9);
    }
    if ( Text )
    {
        Length = Unk_10f32740(Text) + 1;
        Block = (int*)Unk_10d8b4e0(Unk_10d8b460(), Length * 2 + 4, L"StationURL.cpp", 0x198, 9);
        Buffer = (unsigned short*)(Block + 1);
        *Block = Length;
        unk_0 = Buffer;
        Unk_10f331b9(Buffer, Text);
    }
}

// Constructor at VA 0x10d914e0: clears the dword at offset 0, then passes its argument to the
// method at VA 0x10d91210 on the same object. All names are invented.

class UnkType_10d914e0
{
public:
    UnkType_10d914e0(int Value);
    void Unk_10d91210(int Value);

private:
    int unk_00;
};

// UnkType_10d914e0::UnkType_10d914e0
UnkType_10d914e0::UnkType_10d914e0(int Value)
{
    unk_00 = 0;
    Unk_10d91210(Value);
}

// Constructor at VA 0x10d91500: clears the dword at offset 0, then passes the dword its argument
// refers to to the method at VA 0x10d91210 on the same object. All names are invented.

class UnkType_10d91500
{
public:
    UnkType_10d91500(const int& Value);
    void Unk_10d91210(int Value);

private:
    int unk_00;
};

// UnkType_10d91500::UnkType_10d91500
UnkType_10d91500::UnkType_10d91500(const int& Value)
{
    unk_00 = 0;
    Unk_10d91210(Value);
}

// Thiscall at VA 0x10d915f0: passes the dword its argument refers to to the method at VA 0x10d91210
// on the same object, and returns the object. All names are invented.

class UnkType_10d915f0
{
public:
    void Unk_10d91210(int Value);
    UnkType_10d915f0& Unk_10d915f0(const int& Value);
};

// UnkType_10d915f0::Unk_10d915f0
UnkType_10d915f0& UnkType_10d915f0::Unk_10d915f0(const int& Value)
{
    Unk_10d91210(Value);
    return *this;
}
