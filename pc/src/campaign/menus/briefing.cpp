// briefing.cpp -- functions at file offsets 0x278280 to 0x279460.

#include "../core/allocator_global.h"

// Destructor of the class at VA 0x10b78280, which destroys two 12-byte members at 0x00 and 0x0c
// with the destructor at VA 0x1090ba70. The class names are invented; the offsets and the member
// destructor's address are the binary's.

class UnkType_1090ba70
{
public:
    ~UnkType_1090ba70();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b78280
{
public:
    ~UnkType_10b78280();

private:
    UnkType_1090ba70 unk_00;
    UnkType_1090ba70 unk_0c;
};

// UnkType_10b78280::~UnkType_10b78280
UnkType_10b78280::~UnkType_10b78280()
{
}

// Destructor at VA 0x10b78bf0 of a class with three base classes, at 0x00, 0x08 and 0x10 (vtables
// VA 0x110e7658, 0x110e7624 and 0x110e761c): calls the method at VA 0x10b78ae0, destroys the member
// at 0x38 (destructor at VA 0x1090ba70), then the base classes in reverse order. The bases at 0x08
// and 0x00 (vtables VA 0x110dfbe4 and 0x110dfc18) each release a counted object held at their 0x04:
// the count at the object's 0x04 is decremented, or the object is deleted through its virtual
// destructor when the count is 1 or less. The class, member and method names are invented; the
// offsets and the addresses are the binary's.

class UnkType_10b78bf0_Counted
{
public:
    virtual ~UnkType_10b78bf0_Counted();

    unsigned int unk_04;
};

class UnkType_10b78bf0_Handle
{
public:
    ~UnkType_10b78bf0_Handle()
    {
        if ( unk_00 )
        {
            unsigned int Count = unk_00->unk_04;
            if ( Count <= 1 )
            {
                delete unk_00;
            }
            else
            {
                unk_00->unk_04 = Count - 1;
            }
        }
    }

private:
    UnkType_10b78bf0_Counted* unk_00;
};

class UnkType_10b78bf0_Base00
{
public:
    virtual ~UnkType_10b78bf0_Base00()
    {
    }

private:
    UnkType_10b78bf0_Handle unk_04;
};

class UnkType_10b78bf0_Base08
{
public:
    virtual ~UnkType_10b78bf0_Base08()
    {
    }

private:
    UnkType_10b78bf0_Handle unk_04;
};

class UnkType_10b78bf0_Base10
{
public:
    virtual ~UnkType_10b78bf0_Base10()
    {
    }

private:
    unsigned char unk_04[0x38 - 0x14];
};

class UnkType_10b78bf0_38
{
public:
    ~UnkType_10b78bf0_38();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b78bf0 : public UnkType_10b78bf0_Base00,
                         public UnkType_10b78bf0_Base08,
                         public UnkType_10b78bf0_Base10
{
public:
    virtual ~UnkType_10b78bf0();

    void Unk_10b78ae0();

private:
    UnkType_10b78bf0_38 unk_38;
};

// UnkType_10b78bf0::~UnkType_10b78bf0
UnkType_10b78bf0::~UnkType_10b78bf0()
{
    Unk_10b78ae0();
}

// Function at VA 0x10b79460 taking a pointer slot by address and a value: when the slot is empty,
// allocates 0x54 bytes tagged L"CBriefing" through slot 0 of the allocator at VA 0x111c88a0,
// constructs the object there with the value through the constructor at VA 0x10b781b0 (null when
// the allocation fails), stores it in the slot, and calls its method at VA 0x10b78c60. The class
// and function names are invented; the size, the string and the addresses are the binary's.

// operator new
inline void* operator new(unsigned int Size, const unsigned short* Tag)
{
    return GUnk_111c88a0->Malloc(Size, Tag);
}

class UnkType_10b79460_Briefing
{
public:
    UnkType_10b79460_Briefing(int Value);

    void Unk_10b78c60();

private:
    unsigned char unk_00[0x54];
};

// Unk_10b79460
void Unk_10b79460(UnkType_10b79460_Briefing*& Briefing, int Value)
{
    if ( !Briefing )
    {
        Briefing = new(L"CBriefing") UnkType_10b79460_Briefing(Value);
        Briefing->Unk_10b78c60();
    }
}
