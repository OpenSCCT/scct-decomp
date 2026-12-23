// text_conversion.cpp -- functions at file offsets 0x4bd810 to 0x4bd830.

// File offset 0x4bd810, VA 0x10dbd810: it converts the null-terminated multibyte Text in the
// default code page into Buffer, of Capacity wide characters, with MultiByteToWideChar, and returns
// its result. The function and parameter names are invented; the offset and the bytes are the
// binary's.

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage,
                                                                   unsigned long Flags,
                                                                   const char* Text, int Length,
                                                                   unsigned short* Buffer,
                                                                   int Capacity);

// Unk_10dbd810
int Unk_10dbd810(const char* Text, unsigned short* Buffer, int Capacity)
{
    return MultiByteToWideChar(0, 0, Text, -1, Buffer, Capacity);
}

// File offset 0x4bd830, VA 0x10dbd830: it converts the null-terminated wide Text into Buffer, of
// Capacity bytes in the default code page, with WideCharToMultiByte, and returns its result. The
// function and parameter names are invented; the offset and the bytes are the binary's.

extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage,
                                                                   unsigned long Flags,
                                                                   const unsigned short* Text,
                                                                   int Length, char* Buffer,
                                                                   int Capacity,
                                                                   const char* DefaultChar,
                                                                   int* UsedDefaultChar);

// Unk_10dbd830
int Unk_10dbd830(const unsigned short* Text, char* Buffer, int Capacity)
{
    return WideCharToMultiByte(0, 0, Text, -1, Buffer, Capacity, 0, 0);
}
