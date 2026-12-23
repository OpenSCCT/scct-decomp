// scx_material_declarations.cpp -- virtual function 24 of USCX_decal_material.

#include "../core/allocator_global.h"
#include "materials_globals.h"

// File offset 0x11aed0, VA 0x10a1aed0: it appends a 0x18-byte entry to the array its argument
// refers to, growing the array through the allocator at VA 0x111c88a0 with the tag "FArray", and
// fills the entry with the pointer at VA 0x111f5f4c (created on first use by the functions at VA
// 0x1096b640 and 0x1096b6b0) and zero. The class, method and member names are invented; the offset
// and the bytes are the binary's.

void* Unk_1096b640(const unsigned short* Package);

void Unk_1096b6b0();

inline void* GetUnk111f5f4c()
{
    if ( !GUnk_111f5f4c )
    {
        GUnk_111f5f4c = Unk_1096b640(L"Engine");
        Unk_1096b6b0();
    }
    return GUnk_111f5f4c;
}

struct UnkType_10a1aed0_List
{
    void* unk_0;
    int unk_4;
    int unk_8;

    UnkType_10a1aed0_List()
        : unk_0(0), unk_4(0), unk_8(0)
    {
    }
};

struct UnkType_10a1aed0_Entry
{
    void* unk_0;
    int unk_4;
    int unk_8;
    UnkType_10a1aed0_List unk_c;
};

struct UnkType_10a1aed0_Array
{
    UnkType_10a1aed0_Entry* Data;
    int ArrayNum;
    int ArrayMax;
};

inline void* operator new(unsigned int Size, UnkType_10a1aed0_Array& Array)
{
    int Index = Array.ArrayNum;
    if ( ++Array.ArrayNum > Array.ArrayMax )
    {
        Array.ArrayMax = Array.ArrayNum + 3 * Array.ArrayNum / 8 + 2;
        Array.Data = (UnkType_10a1aed0_Entry*)GUnk_111c88a0->Realloc(Array.Data,
            Array.ArrayMax * sizeof(UnkType_10a1aed0_Entry), L"FArray");
    }
    return &Array.Data[Index];
}

class UnkType_10a1aed0
{
public:
    void Unk_10a1aed0(UnkType_10a1aed0_Array& Array);
};

// UnkType_10a1aed0::Unk_10a1aed0
void UnkType_10a1aed0::Unk_10a1aed0(UnkType_10a1aed0_Array& Array)
{
    UnkType_10a1aed0_Entry* Entry = new(Array) UnkType_10a1aed0_Entry;
    Entry->unk_0 = GetUnk111f5f4c();
    Entry->unk_4 = 0;
}

// File offset 0x11af70, VA 0x10a1af70: it appends a 0x18-byte entry to the array its argument
// refers to, growing the array through the allocator at VA 0x111c88a0 with the tag "FArray", and
// fills the entry with the pointer at VA 0x111f5f4c (created on first use by the functions at VA
// 0x1096b640 and 0x1096b6b0) and zero. The class, method and member names are invented; the offset
// and the bytes are the binary's.

struct UnkType_10a1af70_List
{
    void* unk_0;
    int unk_4;
    int unk_8;

    UnkType_10a1af70_List()
        : unk_0(0), unk_4(0), unk_8(0)
    {
    }
};

struct UnkType_10a1af70_Entry
{
    void* unk_0;
    int unk_4;
    int unk_8;
    UnkType_10a1af70_List unk_c;
};

struct UnkType_10a1af70_Array
{
    UnkType_10a1af70_Entry* Data;
    int ArrayNum;
    int ArrayMax;
};

inline void* operator new(unsigned int Size, UnkType_10a1af70_Array& Array)
{
    int Index = Array.ArrayNum;
    if ( ++Array.ArrayNum > Array.ArrayMax )
    {
        Array.ArrayMax = Array.ArrayNum + 3 * Array.ArrayNum / 8 + 2;
        Array.Data = (UnkType_10a1af70_Entry*)GUnk_111c88a0->Realloc(Array.Data,
            Array.ArrayMax * sizeof(UnkType_10a1af70_Entry), L"FArray");
    }
    return &Array.Data[Index];
}

class UnkType_10a1af70
{
public:
    void Unk_10a1af70(UnkType_10a1af70_Array& Array);
};

// UnkType_10a1af70::Unk_10a1af70
void UnkType_10a1af70::Unk_10a1af70(UnkType_10a1af70_Array& Array)
{
    UnkType_10a1af70_Entry* Entry = new(Array) UnkType_10a1af70_Entry;
    Entry->unk_0 = GetUnk111f5f4c();
    Entry->unk_4 = 0;
}

// File offset 0x11b290, VA 0x10a1b290: it appends a 0x18-byte entry to the array its argument
// refers to, growing the array through the allocator at VA 0x111c88a0 with the tag "FArray", and
// fills the entry with the pointer at VA 0x111f5f4c (created on first use by the functions at VA
// 0x1096b640 and 0x1096b6b0) and zero. The class, method and member names are invented; the offset
// and the bytes are the binary's.

struct UnkType_10a1b290_List
{
    void* unk_0;
    int unk_4;
    int unk_8;

    UnkType_10a1b290_List()
        : unk_0(0), unk_4(0), unk_8(0)
    {
    }
};

struct UnkType_10a1b290_Entry
{
    void* unk_0;
    int unk_4;
    int unk_8;
    UnkType_10a1b290_List unk_c;
};

struct UnkType_10a1b290_Array
{
    UnkType_10a1b290_Entry* Data;
    int ArrayNum;
    int ArrayMax;
};

inline void* operator new(unsigned int Size, UnkType_10a1b290_Array& Array)
{
    int Index = Array.ArrayNum;
    if ( ++Array.ArrayNum > Array.ArrayMax )
    {
        Array.ArrayMax = Array.ArrayNum + 3 * Array.ArrayNum / 8 + 2;
        Array.Data = (UnkType_10a1b290_Entry*)GUnk_111c88a0->Realloc(Array.Data,
            Array.ArrayMax * sizeof(UnkType_10a1b290_Entry), L"FArray");
    }
    return &Array.Data[Index];
}

class UnkType_10a1b290
{
public:
    void Unk_10a1b290(UnkType_10a1b290_Array& Array);
};

// UnkType_10a1b290::Unk_10a1b290
void UnkType_10a1b290::Unk_10a1b290(UnkType_10a1b290_Array& Array)
{
    UnkType_10a1b290_Entry* Entry = new(Array) UnkType_10a1b290_Entry;
    Entry->unk_0 = GetUnk111f5f4c();
    Entry->unk_4 = 0;
}

// File offset 0x11b510, VA 0x10a1b510: it appends a 0x18-byte entry to the array its argument
// refers to, growing the array through the allocator at VA 0x111c88a0 with the tag "FArray", and
// fills the entry with the pointer at VA 0x111f5f4c (created on first use by the functions at VA
// 0x1096b640 and 0x1096b6b0) and zero. The class, method and member names are invented; the offset
// and the bytes are the binary's.

struct UnkType_10a1b510_List
{
    void* unk_0;
    int unk_4;
    int unk_8;

    UnkType_10a1b510_List()
        : unk_0(0), unk_4(0), unk_8(0)
    {
    }
};

struct UnkType_10a1b510_Entry
{
    void* unk_0;
    int unk_4;
    int unk_8;
    UnkType_10a1b510_List unk_c;
};

struct UnkType_10a1b510_Array
{
    UnkType_10a1b510_Entry* Data;
    int ArrayNum;
    int ArrayMax;
};

inline void* operator new(unsigned int Size, UnkType_10a1b510_Array& Array)
{
    int Index = Array.ArrayNum;
    if ( ++Array.ArrayNum > Array.ArrayMax )
    {
        Array.ArrayMax = Array.ArrayNum + 3 * Array.ArrayNum / 8 + 2;
        Array.Data = (UnkType_10a1b510_Entry*)GUnk_111c88a0->Realloc(Array.Data,
            Array.ArrayMax * sizeof(UnkType_10a1b510_Entry), L"FArray");
    }
    return &Array.Data[Index];
}

class UnkType_10a1b510
{
public:
    void Unk_10a1b510(UnkType_10a1b510_Array& Array);
};

// UnkType_10a1b510::Unk_10a1b510
void UnkType_10a1b510::Unk_10a1b510(UnkType_10a1b510_Array& Array)
{
    UnkType_10a1b510_Entry* Entry = new(Array) UnkType_10a1b510_Entry;
    Entry->unk_0 = GetUnk111f5f4c();
    Entry->unk_4 = 0;
}

// File offset 0x11b650, VA 0x10a1b650: it appends a 0x18-byte entry to the array its argument
// refers to, growing the array through the allocator at VA 0x111c88a0 with the tag "FArray", and
// fills the entry with the pointer at VA 0x111f5f4c (created on first use by the functions at VA
// 0x1096b640 and 0x1096b6b0) and zero. The class, method and member names are invented; the offset
// and the bytes are the binary's.

struct UnkType_10a1b650_List
{
    void* unk_0;
    int unk_4;
    int unk_8;

    UnkType_10a1b650_List()
        : unk_0(0), unk_4(0), unk_8(0)
    {
    }
};

struct UnkType_10a1b650_Entry
{
    void* unk_0;
    int unk_4;
    int unk_8;
    UnkType_10a1b650_List unk_c;
};

struct UnkType_10a1b650_Array
{
    UnkType_10a1b650_Entry* Data;
    int ArrayNum;
    int ArrayMax;
};

inline void* operator new(unsigned int Size, UnkType_10a1b650_Array& Array)
{
    int Index = Array.ArrayNum;
    if ( ++Array.ArrayNum > Array.ArrayMax )
    {
        Array.ArrayMax = Array.ArrayNum + 3 * Array.ArrayNum / 8 + 2;
        Array.Data = (UnkType_10a1b650_Entry*)GUnk_111c88a0->Realloc(Array.Data,
            Array.ArrayMax * sizeof(UnkType_10a1b650_Entry), L"FArray");
    }
    return &Array.Data[Index];
}

class UnkType_10a1b650
{
public:
    void Unk_10a1b650(UnkType_10a1b650_Array& Array);
};

// UnkType_10a1b650::Unk_10a1b650
void UnkType_10a1b650::Unk_10a1b650(UnkType_10a1b650_Array& Array)
{
    UnkType_10a1b650_Entry* Entry = new(Array) UnkType_10a1b650_Entry;
    Entry->unk_0 = GetUnk111f5f4c();
    Entry->unk_4 = 0;
}
