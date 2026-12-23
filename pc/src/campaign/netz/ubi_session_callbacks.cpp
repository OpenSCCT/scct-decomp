// ubi_session_callbacks.cpp -- functions at file offsets 0x219350 to 0x21c3e0.

#include "netz_globals.h"
#include "../lib/win32/kernel32.h"

// A member function at VA 0x10b19350 that walks the 0x84-byte entries at 0x1914 (count in the
// signed byte at 0x1b25), passing each entry and its 16-bit value at 0x82 to the function at VA
// 0x10ee83d0 until one returns true; it then sets the int at 0x16fc to 4 when one did, otherwise to
// 0. The class, function, method and member names are invented; the offsets, sizes, constants and
// addresses are the binary's.

class UnkType_10b19350_Entry
{
public:
    unsigned char unk_00[0x82];
    unsigned short unk_82;
};

bool __stdcall Unk_10ee83d0(UnkType_10b19350_Entry* Entry, unsigned short Value);

class UnkType_10b19350
{
public:
    void Unk_10b19350();

private:
    unsigned char unk_0000[0x16fc];
    int unk_16fc;
    unsigned char unk_1700[0x1914 - 0x1700];
    UnkType_10b19350_Entry unk_1914[4];
    unsigned char unk_1b24;
    signed char unk_1b25;
};

// UnkType_10b19350::Unk_10b19350
void UnkType_10b19350::Unk_10b19350()
{
    bool Found = false;
    for ( int i = 0; !Found && i < unk_1b25; i++ )
    {
        Found = Unk_10ee83d0(&unk_1914[i], unk_1914[i].unk_82);
    }
    if ( Found )
    {
        unk_16fc = 4;
    }
    else
    {
        unk_16fc = 0;
    }
}

// A member function at VA 0x10b19910: it clears the byte at 0x23ec; when the byte at 0x23e9 is set
// it sets the int at 0x16f0 to 1 and calls the member at VA 0x10efe000; otherwise, inside the
// critical section the global at VA 0x112238a4 holds (entered and left with the Win32
// EnterCriticalSection and LeaveCriticalSection), it passes the global at VA 0x110dc79c, the narrow
// strings at 0x2406 and 0x2416 and four empty strings to the member at VA 0x10efe080. The class,
// method, member and global names are invented; the offsets and addresses are the binary's, and the
// two imports are named by the import table.

class UnkType_10b19910
{
public:
    void Unk_10efe000();
    void Unk_10efe080(int Value, const char* First, const char* Second, const char* Third,
        const char* Fourth, const char* Fifth, const char* Sixth);
    void Unk_10b19910();

private:
    unsigned char unk_0000[0x16f0];
    int unk_16f0;
    unsigned char unk_16f4[0x23e9 - 0x16f4];
    bool unk_23e9;
    unsigned char unk_23ea[0x23ec - 0x23ea];
    bool unk_23ec;
    unsigned char unk_23ed[0x2406 - 0x23ed];
    char unk_2406[0x10];
    char unk_2416[0x10];
};

// UnkType_10b19910::Unk_10b19910
void UnkType_10b19910::Unk_10b19910()
{
    unk_23ec = false;
    if ( unk_23e9 )
    {
        unk_16f0 = 1;
        Unk_10efe000();
        return;
    }
    EnterCriticalSection(&GUnk_112238a4);
    Unk_10efe080(GUnk_110dc79c, unk_2406, unk_2416, "", "", "", "");
    LeaveCriticalSection(&GUnk_112238a4);
}

// A member function at VA 0x10b19980: inside the critical section the global at VA 0x112238a4 holds
// (entered and left with the Win32 EnterCriticalSection and LeaveCriticalSection), it calls the
// member at VA 0x10efe000 after setting the int at 0x16f0 to 1 when the byte at 0x23e9 is set;
// otherwise it sets the byte at 0x23ec and passes the narrow strings at 0x2406 and 0x2416, the
// global at VA 0x110dc79c and 1 to the member at VA 0x10efe010. The class, method, member and
// global names are invented; the offsets and addresses are the binary's, and the two imports are
// named by the import table.

class UnkType_10b19980
{
public:
    void Unk_10efe000();
    void Unk_10efe010(const char* First, const char* Second, int Value, int Flags);
    void Unk_10b19980();

private:
    unsigned char unk_0000[0x16f0];
    int unk_16f0;
    unsigned char unk_16f4[0x23e9 - 0x16f4];
    bool unk_23e9;
    unsigned char unk_23ea[0x23ec - 0x23ea];
    bool unk_23ec;
    unsigned char unk_23ed[0x2406 - 0x23ed];
    char unk_2406[0x10];
    char unk_2416[0x10];
};

// UnkType_10b19980::Unk_10b19980
void UnkType_10b19980::Unk_10b19980()
{
    if ( unk_23e9 )
    {
        unk_16f0 = 1;
        EnterCriticalSection(&GUnk_112238a4);
        Unk_10efe000();
        LeaveCriticalSection(&GUnk_112238a4);
        return;
    }
    unk_23ec = true;
    EnterCriticalSection(&GUnk_112238a4);
    Unk_10efe010(unk_2406, unk_2416, GUnk_110dc79c, 1);
    LeaveCriticalSection(&GUnk_112238a4);
}

// A member function at VA 0x10b19a80: inside the critical section the global at VA 0x112238a4 holds
// (entered and left with the Win32 EnterCriticalSection and LeaveCriticalSection), it calls the
// member at VA 0x10efe000 after setting the int at 0x16f0 to 1 when the byte at 0x23e9 is set;
// otherwise it passes the narrow strings at 0x2406 and 0x2416, the global at VA 0x110dc79c and 1 to
// the member at VA 0x10efe010. The class, method, member and global names are invented; the offsets
// and addresses are the binary's, and the two imports are named by the import table.

class UnkType_10b19a80
{
public:
    void Unk_10efe000();
    void Unk_10efe010(const char* First, const char* Second, int Value, int Flags);
    void Unk_10b19a80();

private:
    unsigned char unk_0000[0x16f0];
    int unk_16f0;
    unsigned char unk_16f4[0x23e9 - 0x16f4];
    bool unk_23e9;
    unsigned char unk_23ea[0x2406 - 0x23ea];
    char unk_2406[0x10];
    char unk_2416[0x10];
};

// UnkType_10b19a80::Unk_10b19a80
void UnkType_10b19a80::Unk_10b19a80()
{
    if ( unk_23e9 )
    {
        unk_16f0 = 1;
        EnterCriticalSection(&GUnk_112238a4);
        Unk_10efe000();
        LeaveCriticalSection(&GUnk_112238a4);
        return;
    }
    EnterCriticalSection(&GUnk_112238a4);
    Unk_10efe010(unk_2406, unk_2416, GUnk_110dc79c, 1);
    LeaveCriticalSection(&GUnk_112238a4);
}

// A member function at VA 0x10b19af0: inside the critical section the global at VA 0x112238a4 holds
// (entered and left with the Win32 EnterCriticalSection and LeaveCriticalSection), it passes the
// narrow string at 0x1f5a and the unsigned short at 0x1fdc to the member at VA 0x10efdfe0. When
// that returns true and the byte at 0x23e9 is set, it sets the int at 0x16f0 to 1 and calls the
// member at VA 0x10efe000 inside the critical section; when it returns true and the byte is clear,
// it sets the int to 8. It stores the result in the byte at 0x23eb and returns it. The class,
// method, member and global names are invented; the offsets and addresses are the binary's, and the
// two imports are named by the import table.

class UnkType_10b19af0
{
public:
    bool Unk_10efdfe0(const char* Text, unsigned short Value);
    void Unk_10efe000();
    bool Unk_10b19af0();

private:
    unsigned char unk_0000[0x16f0];
    int unk_16f0;
    unsigned char unk_16f4[0x1f5a - 0x16f4];
    char unk_1f5a[0x1fdc - 0x1f5a];
    unsigned short unk_1fdc;
    unsigned char unk_1fde[0x23e9 - 0x1fde];
    bool unk_23e9;
    unsigned char unk_23ea;
    bool unk_23eb;
};

// UnkType_10b19af0::Unk_10b19af0
bool UnkType_10b19af0::Unk_10b19af0()
{
    EnterCriticalSection(&GUnk_112238a4);
    bool Result = Unk_10efdfe0(unk_1f5a, unk_1fdc);
    LeaveCriticalSection(&GUnk_112238a4);
    if ( Result )
    {
        if ( unk_23e9 )
        {
            unk_16f0 = 1;
            EnterCriticalSection(&GUnk_112238a4);
            Unk_10efe000();
            LeaveCriticalSection(&GUnk_112238a4);
        }
        else
        {
            unk_16f0 = 8;
        }
    }
    unk_23eb = Result;
    return Result;
}

// A member function at VA 0x10b1c040 taking nine arguments: when the free function at VA
// 0x10ccae40, given the second argument and the narrow string at 0x2406, returns zero, it copies at
// most 15 characters of the second argument to 0x2406 with strncpy (the C runtime's, named in
// pc/evidence/library-functions.tsv); then, when the int at 0x16fc is 1, it copies at most 9
// characters of the seventh argument to 0x2449, sets the int at 0x16fc to 2 and passes the string
// at 0x2406 to the function at VA 0x10ee8e10. The class, method, member and parameter names are
// invented; the offsets, counts and addresses are the binary's.

extern "C" char* __cdecl strncpy(char* Dest, const char* Source, unsigned int Count);

int Unk_10ccae40(const char* First, const char* Second);

void __stdcall Unk_10ee8e10(const char* Name);

class UnkType_10b1c040
{
public:
    void Unk_10b1c040(int, const char* Name, int, int, int, int, const char* Code, int, int);

private:
    unsigned char unk_0000[0x16fc];
    int unk_16fc;
    unsigned char unk_1700[0x2406 - 0x1700];
    char unk_2406[0x2449 - 0x2406];
    char unk_2449[9];
};

// UnkType_10b1c040::Unk_10b1c040
void UnkType_10b1c040::Unk_10b1c040(int, const char* Name, int, int, int, int,
                                    const char* Code, int, int)
{
    if ( Unk_10ccae40(Name, unk_2406) == 0 )
    {
        strncpy(unk_2406, Name, 15);
        if ( unk_16fc == 1 )
        {
            strncpy(unk_2449, Code, 9);
            unk_16fc = 2;
            Unk_10ee8e10(unk_2406);
        }
    }
}

// A member function at VA 0x10b1c0a0 taking a byte, a narrow string, a 16-bit value and an int:
// when the byte at 0x23e9 is clear and the byte argument is 0x26 it copies at most 0x80 characters
// of the string to 0x1f5a with strncpy (the C runtime's, named in
// pc/evidence/library-functions.tsv), stores the 16-bit value at 0x1fdc and sets the int at 0x16f0
// to 7. Otherwise, when the byte at 0x23e9 is clear, it calls the member at VA 0x10b090d0 with 0,
// the int argument and 1; in both of those cases it then sets the int at 0x16f0 to 1, calls the
// member at VA 0x10efe000 and sets the int at 0x16f8 to 1. The class, method, member and parameter
// names are invented; the offsets, constants and addresses are the binary's.

class UnkType_10b1c0a0
{
public:
    void Unk_10b090d0(int First, int Value, int Third);
    void Unk_10efe000();
    void Unk_10b1c0a0(unsigned char Key, const char* Text, unsigned short Code, int Value);

private:
    unsigned char unk_0000[0x16f0];
    int unk_16f0;
    unsigned char unk_16f4[0x16f8 - 0x16f4];
    int unk_16f8;
    unsigned char unk_16fc[0x1f5a - 0x16fc];
    char unk_1f5a[0x80];
    unsigned char unk_1fda[0x1fdc - 0x1fda];
    unsigned short unk_1fdc;
    unsigned char unk_1fde[0x23e9 - 0x1fde];
    bool unk_23e9;
};

// UnkType_10b1c0a0::Unk_10b1c0a0
void UnkType_10b1c0a0::Unk_10b1c0a0(unsigned char Key, const char* Text, unsigned short Code,
                                    int Value)
{
    if ( !unk_23e9 )
    {
        if ( Key == 0x26 )
        {
            strncpy(unk_1f5a, Text, 0x80);
            unk_1fdc = Code;
            unk_16f0 = 7;
            return;
        }
        Unk_10b090d0(0, Value, 1);
    }
    unk_16f0 = 1;
    Unk_10efe000();
    unk_16f8 = 1;
}

// A member function at VA 0x10b1c3e0 taking a byte and an int: when the byte at 0x23e9 is set it
// sets the int at 0x16f0 to 1 and calls the member at VA 0x10efe000; when the byte argument is 0x26
// it sets the int at 0x16f0 to 6; otherwise it calls the member at VA 0x10b090d0 with 1, the int
// argument and 1, sets the int at 0x16f0 to 1, calls the member at VA 0x10efe000 and sets the int
// at 0x16f8 to 1. The class, method, member and parameter names are invented; the offsets,
// constants and addresses are the binary's.

class UnkType_10b1c3e0
{
public:
    void Unk_10b090d0(int First, int Value, int Third);
    void Unk_10efe000();
    void Unk_10b1c3e0(unsigned char Key, int Value);

private:
    unsigned char unk_0000[0x16f0];
    int unk_16f0;
    unsigned char unk_16f4[0x16f8 - 0x16f4];
    int unk_16f8;
    unsigned char unk_16fc[0x23e9 - 0x16fc];
    bool unk_23e9;
};

// UnkType_10b1c3e0::Unk_10b1c3e0
void UnkType_10b1c3e0::Unk_10b1c3e0(unsigned char Key, int Value)
{
    if ( unk_23e9 )
    {
        unk_16f0 = 1;
        Unk_10efe000();
        return;
    }
    if ( Key == 0x26 )
    {
        unk_16f0 = 6;
        return;
    }
    Unk_10b090d0(1, Value, 1);
    unk_16f0 = 1;
    Unk_10efe000();
    unk_16f8 = 1;
}
