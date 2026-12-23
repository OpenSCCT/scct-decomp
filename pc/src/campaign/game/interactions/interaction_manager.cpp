// interaction_manager.cpp -- functions at file offsets 0x9da60 to 0x9f890.

#include "../../core/allocator_global.h"

// Method at VA 0x1099da60 assigning one dynamic array of wide characters (data pointer at 0x00,
// count at 0x04, capacity at 0x08) to another: unless both are the same object, sets count and
// capacity to the other's count, reallocates the data through virtual slot 1 of the allocator
// global at VA 0x111c88a0 with the tag "FArray::_WORD" and copies the other's characters, or the
// empty string when it has none; returns the array. guess: the engine's FString copy assignment.
// The class, member and method names are invented; the offsets and the addresses are the binary's.

extern "C" void* __cdecl memcpy(void* Dest, const void* Source, unsigned int Count);

class UnkType_1099da60
{
public:
    UnkType_1099da60& Unk_1099da60(const UnkType_1099da60& Other);

    void Realloc()
    {
        unk_00 = (unsigned short*)GUnk_111c88a0->Realloc(
            unk_00, unk_08 * sizeof(unsigned short), L"FArray::_WORD");
    }

    const unsigned short* operator*() const
    {
        return unk_04 ? unk_00 : L"";
    }

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_1099da60::Unk_1099da60
UnkType_1099da60& UnkType_1099da60::Unk_1099da60(const UnkType_1099da60& Other)
{
    if ( this != &Other )
    {
        unk_04 = unk_08 = Other.unk_04;
        Realloc();
        if ( unk_04 )
        {
            memcpy(unk_00, *Other, unk_04 * sizeof(unsigned short));
        }
    }
    return *this;
}

// File offset 0x9db20, VA 0x1099db20: it returns 0 when bit 14 of the word at offset 0x284 is set;
// otherwise it returns the word at offset 0x29c. The class and method names are invented; the
// offset and the bytes are the binary's.

class UnkType_1099db20
{
public:
    int UnkValue() const;

private:
    unsigned char unk_00[0x284];    // not read by this function
    int unk_284;
    unsigned char unk_288[0x14];    // not read by this function
    int unk_29c;
};

// UnkType_1099db20::UnkValue
int UnkType_1099db20::UnkValue() const
{
    if ( ( unk_284 & 0x4000 ) != 0 )
    {
        return 0;
    }
    return unk_29c;
}

// Constructor at VA 0x1099f4a0 (vtable at VA 0x110c9910): runs the base class constructor at VA
// 0x10cd7930, then stores -1 at 0x34 and copies the base class word at 0x18 to 0x3c. The class and
// member names are invented; the offsets and the addresses are the binary's.

class UnkType_1099f4a0_Base
{
public:
    UnkType_1099f4a0_Base();
    virtual ~UnkType_1099f4a0_Base();

protected:
    unsigned char unk_04[0x18 - 0x04];
    int unk_18;
    unsigned char unk_1c[0x34 - 0x1c];
};

class UnkType_1099f4a0 : public UnkType_1099f4a0_Base
{
public:
    UnkType_1099f4a0();
    virtual ~UnkType_1099f4a0();

private:
    int unk_34;
    int unk_38;
    int unk_3c;
};

// UnkType_1099f4a0::UnkType_1099f4a0
UnkType_1099f4a0::UnkType_1099f4a0() : unk_34(-1), unk_3c(unk_18)
{
}

// Method at VA 0x1099f890: stores its second argument at 0x38; if it is not null, calls the method
// at VA 0x1099f590 on the object it points to with the first argument. The class, member and method
// names are invented; the offsets and the address are the binary's.

class UnkType_1099f890_1099f590
{
public:
    void Unk_1099f590(int Value);
};

class UnkType_1099f890
{
public:
    void Unk_1099f890(int Value, UnkType_1099f890_1099f590* Target);

private:
    unsigned char unk_00[0x38];
    UnkType_1099f890_1099f590* unk_38;
};

// UnkType_1099f890::Unk_1099f890
void UnkType_1099f890::Unk_1099f890(int Value, UnkType_1099f890_1099f590* Target)
{
    unk_38 = Target;
    if ( Target )
    {
        Target->Unk_1099f590(Value);
    }
}
