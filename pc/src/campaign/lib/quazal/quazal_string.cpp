// quazal_string.cpp -- functions at file offsets 0x47ccc0 to 0x47d200.

// Thiscall at VA 0x10d7ccc0: returns 0 when the pointer at offset 0 is null, else the result of
// passing it to the free function at VA 0x10f32740. All names are invented.

int Unk_10f32740(void* Pointer);

class UnkType_10d7ccc0
{
public:
    int Unk_10d7ccc0();

private:
    void* unk_00;
};

// UnkType_10d7ccc0::Unk_10d7ccc0
int UnkType_10d7ccc0::Unk_10d7ccc0()
{
    if (!unk_00) {
        return 0;
    }
    return Unk_10f32740(unk_00);
}

// Function at VA 0x10d7cd80, from String.cpp (line 47 with the wide file name at 0x1113c300). Given
// no text it stores a null pointer. Otherwise it allocates room for the text's characters and
// terminator as 16-bit characters plus a length word in front, stores the length, hands the caller
// the character buffer and fills it with MultiByteToWideChar (code page 0). The function and
// parameter names are invented.

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage,
    unsigned long Flags, const char* Text, int TextLength, unsigned short* Wide, int WideLength);

extern "C" unsigned int strlen(const char* Text);

void* Unk_10d8b460();

void* Unk_10d8b4e0(void* Heap, int Size, const unsigned short* File, int Line, int Tag);

// Unk_10d7cd80
void Unk_10d7cd80(unsigned short** Result, const char* Text)
{
    int Length;
    int* Block;
    unsigned short* Buffer;

    if ( Text == 0 )
    {
        *Result = 0;
        return;
    }
    Length = strlen(Text) + 1;
    Block = (int*)Unk_10d8b4e0(Unk_10d8b460(), Length * 2 + 4, L"String.cpp", 0x2f, 9);
    Buffer = (unsigned short*)(Block + 1);
    *Block = Length;
    *Result = Buffer;
    MultiByteToWideChar(0, 0, Text, -1, Buffer, Length);
}

// Function at VA 0x10d7cde0, from String.cpp (line 57 with the wide file name at 0x1113c300). Given
// no text it stores a null pointer. Otherwise it measures the 16-bit text with the function at
// 0x10f32740, allocates room for its characters and terminator as bytes plus a length word in
// front, stores the length, hands the caller the byte buffer and fills it with WideCharToMultiByte
// (code page 0). The function and parameter names are invented.

extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage,
    unsigned long Flags, const unsigned short* Wide, int WideLength, char* Text, int TextLength,
    const char* DefaultChar, int* UsedDefaultChar);

unsigned int Unk_10f32740(const unsigned short* Text);

// Unk_10d7cde0
void Unk_10d7cde0(char** Result, const unsigned short* Text)
{
    int Length;
    int* Block;
    char* Buffer;

    if ( Text == 0 )
    {
        *Result = 0;
        return;
    }
    Length = Unk_10f32740(Text) + 1;
    Block = (int*)Unk_10d8b4e0(Unk_10d8b460(), Length + 4, L"String.cpp", 0x39, 9);
    Buffer = (char*)(Block + 1);
    *Block = Length;
    *Result = Buffer;
    WideCharToMultiByte(0, 0, Text, -1, Buffer, Length, 0, 0);
}

// Thiscall at VA 0x10d7cee0: calls the free function at VA 0x10d7cd80 with the object and its
// argument, and returns the object. All names are invented.

class UnkType_10d7cee0;

void Unk_10d7cd80(UnkType_10d7cee0* Object, int Value);

class UnkType_10d7cee0
{
public:
    UnkType_10d7cee0& Unk_10d7cee0(int Value);
};

// UnkType_10d7cee0::Unk_10d7cee0
UnkType_10d7cee0& UnkType_10d7cee0::Unk_10d7cee0(int Value)
{
    Unk_10d7cd80(this, Value);
    return *this;
}

// Thiscall at VA 0x10d7cf00: calls the free function at VA 0x10d7ce40 with the object and its
// argument, and returns the object. All names are invented.

class UnkType_10d7cf00;

void Unk_10d7ce40(UnkType_10d7cf00* Object, int Value);

class UnkType_10d7cf00
{
public:
    UnkType_10d7cf00& Unk_10d7cf00(int Value);
};

// UnkType_10d7cf00::Unk_10d7cf00
UnkType_10d7cf00& UnkType_10d7cf00::Unk_10d7cf00(int Value)
{
    Unk_10d7ce40(this, Value);
    return *this;
}

// Thiscall at VA 0x10d7cf20: calls the free function at VA 0x10d7ce40 with the object and the dword
// its argument refers to, and returns the object. All names are invented.

class UnkType_10d7cf20;

void Unk_10d7ce40(UnkType_10d7cf20* Object, int Value);

class UnkType_10d7cf20
{
public:
    UnkType_10d7cf20& Unk_10d7cf20(const int& Value);
};

// UnkType_10d7cf20::Unk_10d7cf20
UnkType_10d7cf20& UnkType_10d7cf20::Unk_10d7cf20(const int& Value)
{
    Unk_10d7ce40(this, Value);
    return *this;
}

// Thiscall method at VA 0x10d7d160, from String.cpp (the wide file name and line 191 it passes to
// the allocator). It frees the current buffer at 0x00, whose length word sits just before it, then
// allocates room for the given number of 16-bit characters plus that length word, stores the
// length, points 0x00 just past it and empties the string. The class, method and parameter names
// are invented.

void Unk_10d8b550(void* Heap, void* Block, int Tag);

class UnkType_10d7d160
{
public:
    void Unk_10d7d160(int Length);

private:
    unsigned short* unk_0;
};

// UnkType_10d7d160::Unk_10d7d160
void UnkType_10d7d160::Unk_10d7d160(int Length)
{
    int* Block;
    unsigned short* Text;

    if ( unk_0 )
    {
        Unk_10d8b550(Unk_10d8b460(), (int*)unk_0 - 1, 9);
    }
    Block = (int*)Unk_10d8b4e0(Unk_10d8b460(), Length * 2 + 4, L"String.cpp", 0xbf, 9);
    Text = (unsigned short*)(Block + 1);
    *Block = Length;
    unk_0 = Text;
    *Text = 0;
}

// Thiscall at VA 0x10d7d1c0: calls the free function at VA 0x10d7cde0 with its argument and the
// dword at offset 0. All names are invented.

void Unk_10d7cde0(int Value, int Member);

class UnkType_10d7d1c0
{
public:
    void Unk_10d7d1c0(int Value);

private:
    int unk_00;
};

// UnkType_10d7d1c0::Unk_10d7d1c0
void UnkType_10d7d1c0::Unk_10d7d1c0(int Value)
{
    Unk_10d7cde0(Value, unk_00);
}

// Variadic function at VA 0x10d7d200. It formats its arguments into a local buffer of 0x1000 16-bit
// characters with the function at 0x10f33887 and, unless the string already points at that buffer,
// frees the string's length-prefixed buffer and copies the formatted text into it with 0x10d7ce40.
// The function, class and parameter names are invented.

int Unk_10f33887(unsigned short* Dest, int Count, const unsigned short* Format, char* Args);

struct UnkType_10d7d200_String
{
    unsigned short* unk_0;
};

void Unk_10d7ce40(UnkType_10d7d200_String* String, const unsigned short* Text);

// Unk_10d7d200
void Unk_10d7d200(UnkType_10d7d200_String* String, const unsigned short* Format, ...)
{
    unsigned short Buffer[0x1000];

    Unk_10f33887(Buffer, 0x1000, Format, (char*)( &Format + 1 ));
    if ( String->unk_0 != Buffer )
    {
        if ( String->unk_0 )
        {
            Unk_10d8b550(Unk_10d8b460(), (int*)String->unk_0 - 1, 9);
        }
        Unk_10d7ce40(String, Buffer);
    }
}
