// level_class_destructors.cpp -- destructors of the level classes and of the engine
// actors that own strings
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class
// are destroyed.
#include "../core/member_array_types.h"
#include "../object/object_destroy.h"

// The array and string members of a script class. The class object constructs them, so the C++
// types have no constructor work of their own; the destructor is the parent's.
template<class T> class TArrayNoInit : public TArray<T> {
public:
    TArrayNoInit() {}
};

class FStringNoInit : public FString {
public:
    FStringNoInit() {}
};

// The second base of a level: one vtable pointer and no destructor. The name is invented.
class FLevelNotify {
public:
    virtual void RainVolumeCheck();
};

// The parent of both level classes; its destructor is at RVA 0xa7df0.
class ULevelBase : public UObject, public FLevelNotify {
public:
    virtual ~ULevelBase();
    virtual void RainVolumeCheck();
    BYTE unk_2c[0x148 - 0x2c];
};

// A level being loaded. Not identified: its vtable is at 0x10c09238.
class ULevelBase_c09238 : public ULevelBase {
public:
    virtual ~ULevelBase_c09238();
    virtual void RainVolumeCheck();

    FString unk_148;
};

// A pair of the level's map, not identified; its destructor is out of line.
struct FLevelPair {
    ~FLevelPair();
    BYTE unk_0[0x1c];
};

// A hash map: an array of pairs and the hash chains that index it.
class FLevelMap {
public:
    TArray<FLevelPair> Pairs;
    INT *Hash;
    INT HashCount;
    ~FLevelMap()
    {
        if (Hash)
            GMalloc->Free(Hash);
        Hash = 0;
        HashCount = 0;
    }
};

// A level member with one virtual function and an empty destructor.
class FLevelMember_1ac {
public:
    virtual void VirtualSlot0();
    virtual ~FLevelMember_1ac() {}
    BYTE unk_4[0x39e8 - 0x1b0];
};

// An object the member below owns.
class FLevelOwned {
public:
    virtual ~FLevelOwned();
};

// A level member that owns an object, three arrays and a list of allocations.
class FLevelMember_39e8 {
public:
    ~FLevelMember_39e8();

    BYTE unk_0[0x4];
    TArray<void *> unk_4;
    BYTE unk_10[0x4];
    FLevelOwned *unk_14;
    TArray<FElement_4> unk_18;
    BYTE unk_24[0x18];
    void *unk_3c;
    BYTE unk_40[0x8];
    TArray<FElement_4> unk_48;
};

struct FLevelRecord_48 {
    BYTE unk_0[0x8];
    TArray<FElement_14> unk_8;
    BYTE unk_14[0x34];
};

struct FLevelRecord_c {
    TArray<FElement_4> unk_0;
};

class ULevel : public ULevelBase {
public:
    virtual ~ULevel();
    virtual void RainVolumeCheck();

    BYTE unk_148[0x198 - 0x148];
    FLevelMap unk_198;
    FLevelMember_1ac unk_1ac;
    FLevelMember_39e8 unk_39e8;
    TArray<FElement_4> unk_3a3c;
    BYTE unk_3a48[0x4a68 - 0x3a48];
    TArray<FElement_4> unk_4a68;
    TArray<FLevelRecord_48> unk_4a74;
    TArray<FLevelRecord_c> unk_4a80;
    TArray<FLevelRecord_c> unk_4a8c;
    TArray<FElement_4> unk_4a98;
    TArray<FElement_4> unk_4aa4;
    TArray<FElement_4> unk_4ab0;
    TArray<FElement_4> unk_4abc;
    TArray<FElement_4> unk_4ac8;
    TArray<FElement_4> unk_4ad4;
};

class AInfo : public UObject {
public:
    virtual ~AInfo();
    BYTE unk_28[0x2f8 - 0x28];
};

class ASecurity : public AInfo {
public:
    virtual ~ASecurity();

    INT LastType;
    FStringNoInit LastParams[2];
};

class AController : public UObject {
public:
    virtual ~AController();
    BYTE unk_28[0x54c - 0x28];
};

class APlayerController : public AController {
public:
    virtual ~APlayerController();

    FStringNoInit ProgressMessage[4];
    FLOAT ProgressTimeOut;
    FStringNoInit ViewingFrom;
    FStringNoInit OwnCamera;
    BYTE unk_598[0x5d8 - 0x598];
    TArrayNoInit<class AActor *> MutedPlayers;
    BYTE unk_5e4[0x5f4 - 0x5e4];
    FStringNoInit m_szGlobalID;
};

class UVertexStreamBase : public UObject {
public:
    virtual ~UVertexStreamBase();
    BYTE unk_28[0x38 - 0x28];
};

class UVertexStreamVECTOR : public UVertexStreamBase {
public:
    virtual ~UVertexStreamVECTOR();

    TArray<FVector> Data;
};

// The second base of a render device: one vtable pointer and no destructor.
class FObjectBase_c0d18c {
public:
    virtual void VirtualSlot0();
};

// The parent of the class below; its destructor is at RVA 0x605d0.
class UObject_c0d198 : public UObject, public FObjectBase_c0d18c {
public:
    virtual ~UObject_c0d198();
    BYTE unk_2c[0x40 - 0x2c];
};

// An object class that is not identified: its vtables are at 0x10c0b7f8 and 0x10c0b7f4.
class UObject_c0b7f8 : public UObject_c0d198 {
public:
    virtual ~UObject_c0b7f8();
    virtual void VirtualSlot0();

    BYTE unk_40[0xe4 - 0x40];
    TArray<BYTE> unk_e4;
};

// FLevelMember_39e8::~FLevelMember_39e8
FLevelMember_39e8::~FLevelMember_39e8()
{
    delete unk_14;
    for (INT i = 0; i < unk_4.Num(); i++)
        GMalloc->Free(unk_4(i));
    GMalloc->Free(unk_3c);
}

// ULevelBase_c09238::~ULevelBase_c09238
ULevelBase_c09238::~ULevelBase_c09238()
{
    ConditionalDestroy();
}

// ULevel::~ULevel
ULevel::~ULevel()
{
    ConditionalDestroy();
}

// ASecurity::~ASecurity
ASecurity::~ASecurity()
{
    ConditionalDestroy();
}

// APlayerController::~APlayerController
APlayerController::~APlayerController()
{
    ConditionalDestroy();
}

// UVertexStreamVECTOR::~UVertexStreamVECTOR
UVertexStreamVECTOR::~UVertexStreamVECTOR()
{
    ConditionalDestroy();
}

// UObject_c0b7f8::~UObject_c0b7f8
UObject_c0b7f8::~UObject_c0b7f8()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the unit.
void Driver_LevelDestructors(ULevelBase_c09238 *Pending, ULevel *Level, ASecurity *Security,
                             APlayerController *Player, UVertexStreamVECTOR *Stream,
                             UObject_c0b7f8 *Object)
{
    Pending->ULevelBase_c09238::~ULevelBase_c09238();
    Level->ULevel::~ULevel();
    Security->ASecurity::~ASecurity();
    Player->APlayerController::~APlayerController();
    Stream->UVertexStreamVECTOR::~UVertexStreamVECTOR();
    Object->UObject_c0b7f8::~UObject_c0b7f8();
}
void Driver_LevelMembers(ULevel *Level, FLevelMap *Map, FLevelMember_39e8 *Member)
{
    Map->Pairs.~TArray();
    Map->~FLevelMap();
    Member->~FLevelMember_39e8();
    Level->unk_4a74.~TArray();
    Level->unk_4a74(0).~FLevelRecord_48();
    Level->unk_4a80.~TArray();
    Level->unk_4a80(0).~FLevelRecord_c();
}
