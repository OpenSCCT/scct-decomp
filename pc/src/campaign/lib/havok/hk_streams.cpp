// hk_streams.cpp -- functions at file offsets 0x5017d0 to 0x502740.

// File offset 0x5017d0, VA 0x10e017d0: it passes Item to the virtual method in slot 1 of the object
// at offset 8 and returns Item. The class, method and member names are invented; the offset and the
// bytes are the binary's.

class UnkType_10e017d0_Inner
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Item);
};

class UnkType_10e017d0
{
public:
    int unk_0;
    int unk_4;
    UnkType_10e017d0_Inner* unk_8;

    void* Unk_10e017d0(void* Item);
};

// UnkType_10e017d0::Unk_10e017d0
void* UnkType_10e017d0::Unk_10e017d0(void* Item)
{
    unk_8->VirtualSlot1(Item);
    return Item;
}

// Free function at VA 0x10e01c40: calls the fourth virtual method of the object at offset 8 of its
// argument and returns the argument. All names are invented.

class UnkType_10e01c40_Obj
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
};

struct UnkType_10e01c40
{
    int unk_00;
    int unk_04;
    UnkType_10e01c40_Obj* unk_08;
};

// Unk_10e01c40
UnkType_10e01c40* Unk_10e01c40(UnkType_10e01c40* Value)
{
    Value->unk_08->VirtualSlot3();
    return Value;
}

// Method at VA 0x10e01ef0: copies a count of bytes from its argument into the character array at
// 0x08 at the position at 0x0c (copy function at VA 0x10dffe80), first lengthening the array to fit
// (growing it through the function at VA 0x10dfc3c0) and keeping a zero byte after its last
// character, then advances the position and returns the count. The class, method and member names
// are invented; the offsets and the addresses are the binary's.

class UnkType_10e01ef0_Text;

void Unk_10dfc3c0(UnkType_10e01ef0_Text* Array, int NewMax, int ElementSize);

void* Unk_10dffe80(void* Destination, const void* Source, int Count);

class UnkType_10e01ef0_Text
{
public:
    void Reserve(int Count)
    {
        int Capacity = Max & 0x7fffffff;
        if ( Capacity < Count )
        {
            Capacity *= 2;
            Unk_10dfc3c0(this, Count < Capacity ? Capacity : Count, 1);
        }
    }

    char* Data;
    int Num;
    int Max;
};

class UnkType_10e01ef0
{
public:
    int Unk_10e01ef0(const char* Source, int Count);

    unsigned char unk_00[0x08];
    UnkType_10e01ef0_Text* unk_08;
    int unk_0c;
};

// UnkType_10e01ef0::Unk_10e01ef0
int UnkType_10e01ef0::Unk_10e01ef0(const char* Source, int Count)
{
    int Available = unk_08->Num - unk_0c;
    if ( Count > Available )
    {
        int NewNum = unk_08->Num - Available + Count;
        unk_08->Reserve(NewNum + 1);
        unk_08->Num = NewNum;
        unk_08->Data[NewNum] = 0;
    }
    else if ( ( unk_08->Max & 0x7fffffff ) > unk_08->Num )
    {
        unk_08->Data[unk_08->Num] = 0;
    }
    Unk_10dffe80(unk_08->Data + unk_0c, Source, Count);
    unk_0c += Count;
    return Count;
}

// Method at VA 0x10e021f0: copies a count of bytes out of the buffer at 0x0c from the position at
// 0x10 up to the limit at 0x14 (copy function at VA 0x10dffe80), refilling the buffer through the
// method at VA 0x10e02100 whenever it runs short, and returns the count copied: all of it, or what
// was copied before a refill failed. The class, method and member names are invented; the offsets
// and the addresses are the binary's.

class UnkType_10e021f0
{
public:
    int Unk_10e021f0(char* Destination, int Count);
    int Unk_10e02100();

    unsigned char unk_00[0x0c];
    char* unk_0c;
    int unk_10;
    int unk_14;
};

// UnkType_10e021f0::Unk_10e021f0
int UnkType_10e021f0::Unk_10e021f0(char* Destination, int Count)
{
    int Left = Count;
    int Available = unk_14 - unk_10;
    while ( Left > Available )
    {
        Unk_10dffe80(Destination, unk_0c + unk_10, Available);
        Destination += Available;
        Left -= Available;
        unk_10 += Available;
        if ( Unk_10e02100() != 0 )
        {
            return Count - Left;
        }
        Available = unk_14 - unk_10;
    }
    Unk_10dffe80(Destination, unk_0c + unk_10, Left);
    unk_10 += Left;
    return Count;
}

// Constructor at VA 0x10e02740: its base sets the count at 0x06 to 1; clears 0x08 and 0x10, stores
// the buffer at 0x0c and the limit at 0x14 (one less than the size when the buffer is to be
// cleared), clears the byte at 0x18, and clears the buffer through the function at VA 0x10dffeb0
// when asked. The class, member and parameter names are invented; the offsets, the vtable and the
// address are the binary's.

void* Unk_10dffeb0(void* Data, int Value, int Size);

class UnkType_10e02740_Counted
{
public:
    UnkType_10e02740_Counted()
        : unk_06(1)
    {
    }
    virtual ~UnkType_10e02740_Counted();

    unsigned short unk_04;
    unsigned short unk_06;
};

class UnkType_10e02740 : public UnkType_10e02740_Counted
{
public:
    UnkType_10e02740(char* Data, int Size, bool Clear);
    virtual ~UnkType_10e02740();

    int unk_08;
    char* unk_0c;
    int unk_10;
    int unk_14;
    bool unk_18;
};

// UnkType_10e02740::UnkType_10e02740
UnkType_10e02740::UnkType_10e02740(char* Data, int Size, bool Clear)
{
    unk_08 = 0;
    unk_0c = Data;
    unk_10 = 0;
    unk_14 = Clear ? Size - 1 : Size;
    unk_18 = false;
    if ( Clear )
    {
        Unk_10dffeb0(Data, 0, Size);
    }
}
