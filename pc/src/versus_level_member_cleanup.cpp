// versus_level_member_cleanup.cpp -- the ULevel constructor, with the members its clean-up shows
//
// The functions of versus_level_constructors.cpp. The clean-up code destroys the string map and the
// member at 0x1ac, so both have the destructors the executable calls there. Members named by offset
// are the ones the constructors set or the destructors destroy.
#include "versus_object_construction.h"

struct FElement_4 { BYTE unk_0[0x4]; };
struct FElement_c {
    ~FElement_c();
    BYTE unk_0[0xc];
};
struct FElement_48 {
    ~FElement_48();
    BYTE unk_0[0x48];
};

// A parsed address of a level; its constructor is at RVA 0x133490.
class FURL {
public:
    FURL(const TCHAR *LocalFilename = 0);
    ~FURL();
    BYTE unk_0[0x44];
};

// A key and a value of the map below, with the index of the next pair of its hash chain.
struct FStringPair {
    ~FStringPair();
    BYTE unk_0[0x1c];
};

// A map from string to string: the pairs and the hash chains that index them. Its constructor is
// at RVA 0x14200.
class FStringMap {
public:
    TArray<FStringPair> Pairs;
    INT *Hash;
    INT HashCount;

    FStringMap();
};

// The second base of a level. Its constructor's vtable names it.
class FNetworkNotify {
public:
    FNetworkNotify() {}
    virtual void VirtualSlot0();
};

// The parent of the level classes. The name is inferred from its members: a list of actors and
// the address the level was loaded from.
class ULevelBase : public UObject, public FNetworkNotify {
public:
    ULevelBase();
    virtual ~ULevelBase();
    virtual void VirtualSlot0();

    TTransArray<FElement_4> unk_2c;
    TTransArray<FElement_4> unk_3c;
    TTransArray<FElement_4> unk_4c;
    TTransArray<FElement_4> unk_5c;
    TTransArray<FElement_4> unk_6c;
    TTransArray<FElement_4> unk_7c;
    TTransArray<FElement_4> unk_8c;
    TTransArray<FElement_4> unk_9c;
    TTransArray<FElement_4> unk_ac;
    TTransArray<FElement_4> unk_bc;
    TTransArray<FElement_4> unk_cc;
    TTransArray<FElement_4> unk_dc;
    BYTE unk_ec[0x8];
    FURL URL;
    BYTE unk_138[0x148 - 0x138];
};

// The level's index of geometric elements: the elements, their search tree and the bounds.
class FGeometricIndex {
public:
    FGeometricIndex();
    ~FGeometricIndex();

    BYTE *KindMask;
    TArray<FElement_4> Elements;
    INT Version;
    void *Root;
    TArray<FElement_4> List;
    FVector Min;
    FVector Max;
    void **FoundFirst;
    void **FoundLast;
    void **FoundEnd;
    TArray<FElement_4> AllElements;
};

// The map type the engine's classes use: it adds no data to the plain map. The clean-up code calls
// one destructor for it, at RVA 0xab0d0, which frees the hash chains and then the pairs.
class FStringTable : public FStringMap {
public:
    FStringTable() {}
    ~FStringTable()
    {
        if (Hash)
            GMalloc->Free(Hash);
        Hash = 0;
        HashCount = 0;
    }
};

// A level member with one virtual function, and data its constructor leaves alone.
class FLevelMember_1ac {
public:
    FLevelMember_1ac() {}
    virtual ~FLevelMember_1ac() {}
    BYTE unk_4[0x39e8 - 0x1b0];
};

class ULevel : public ULevelBase {
public:
    ULevel() {}
    virtual ~ULevel();
    virtual void VirtualSlot0();
    static void InternalConstructor(void *Storage);

    BYTE unk_148[0x198 - 0x148];
    FStringTable unk_198;
    FLevelMember_1ac unk_1ac;
    FGeometricIndex unk_39e8;
    TArray<FElement_4> unk_3a3c;
    BYTE unk_3a48[0x4a68 - 0x3a48];
    TArray<FElement_4> unk_4a68;
    TArray<FElement_48> unk_4a74;
    TArray<FElement_c> unk_4a80;
    TArray<FElement_c> unk_4a8c;
    TArray<FElement_4> unk_4a98;
    TArray<FElement_4> unk_4aa4;
    TArray<FElement_4> unk_4ab0;
    TArray<FElement_4> unk_4abc;
    TArray<FElement_4> unk_4ac8;
    TArray<FElement_4> unk_4ad4;
};

// ULevelBase::ULevelBase
ULevelBase::ULevelBase()
    : unk_2c(this), unk_3c(this), unk_4c(this), unk_5c(this), unk_6c(this), unk_7c(this),
      unk_8c(this), unk_9c(this), unk_ac(this), unk_bc(this), unk_cc(this), unk_dc(this), URL(0)
{
}

// FGeometricIndex::FGeometricIndex
FGeometricIndex::FGeometricIndex()
{
    Version = 4;
    Root = 0;
    Min.X = 0.f;
    Min.Y = 0.f;
    Min.Z = 0.f;
    Max.X = 0.f;
    Max.Y = 0.f;
    Max.Z = 0.f;
    FoundFirst = (void **)GMalloc->Malloc(sizeof(void *), L"geo");
    FoundLast = FoundFirst;
    FoundEnd = FoundFirst + 1;
}

// ULevel::InternalConstructor
void ULevel::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) ULevel;
}

// Scaffolding for the link, not part of the unit.
void Driver_LevelConstructors(void *Storage, const TCHAR *Filename)
{
    new ((EInternal *)Storage) FURL(Filename);
    ULevel::InternalConstructor(Storage);
    new ((EInternal *)Storage) ULevelBase;
}
