// versus_sbase_string_constructors.cpp -- constructors of the SBase script classes that hold arrays
// of strings
//
// The only work left to each constructor is its vtable, its parent and the element constructors
// of the string arrays, which leave the strings alone.
#include "versus_object_construction.h"

// An array member of a script class: the class object supplies its value.
template<class T> class TArrayNoInit : public TArray<T> {
public:
    TArrayNoInit() : TArray<T>(E_NoInit) {}
};

struct FActorLink {
    FActorLink() : unk_0(0), unk_4(0) {}
    INT unk_0;
    INT unk_4;
};

// Engine.Actor. The names of the members the constructor sets are open.
class AActor : public UObject {
public:
    AActor();
    virtual ~AActor();

    BYTE unk_28[0xc8 - 0x28];
    FLOAT unk_c8;
    BYTE unk_cc[0xd4 - 0xcc];
    INT unk_d4;
    BYTE unk_d8[0x10c - 0xd8];
    FActorLink unk_10c[4];
    BYTE unk_12c[0x2e8 - 0x12c];
    BITFIELD unk_2e8 : 1;
    BYTE unk_2ec[0x2f8 - 0x2ec];
};

// AActor::AActor
AActor::AActor() : unk_c8(1.f), unk_d4(0)
{
    unk_2e8 = 0;
}

// Engine.PersistentData
class UPersistentData : public UObject {
public:
    UPersistentData() {}
    virtual ~UPersistentData();

    BYTE unk_28[0x7c - 0x28];
};

class USPersistentData : public UPersistentData {
public:
    USPersistentData() {}
    virtual ~USPersistentData();
    static void InternalConstructor(void *Storage);

    BYTE               unk_7c[0xc4 - 0x7c];
    TArrayNoInit<INT>  RandomMaps;
    INT                LastTutoTeam;
    FStringNoInit      TutoMapsA[5];
    FStringNoInit      TutoMapsD[4];
    BYTE               unk_140[0x148 - 0x140];
    FStringNoInit      sStatPlayerName[4];
};

// SZoneTips. What its two pairs of strings hold is not recovered.
class ASZoneTips : public AActor {
public:
    ASZoneTips() {}
    virtual ~ASZoneTips();
    static void InternalConstructor(void *Storage);

    BYTE          unk_2f8[0x4];
    FStringNoInit unk_2fc[2];
    FStringNoInit unk_314[2];
};

class ASGadStickyCam : public AActor {
public:
    ASGadStickyCam() {}
    virtual ~ASGadStickyCam();
    static void InternalConstructor(void *Storage);

    BYTE          unk_2f8[0x358 - 0x2f8];
    FStringNoInit TextMenu[3];
};

class ASGadMultiMinesLauncher : public AActor {
public:
    ASGadMultiMinesLauncher() {}
    virtual ~ASGadMultiMinesLauncher();
    static void InternalConstructor(void *Storage);

    BYTE          unk_2f8[0x37c - 0x2f8];
    FStringNoInit MineName[5];
    FStringNoInit SpawnText[4];
};

// InternalConstructor
void USPersistentData::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) USPersistentData;
}

// InternalConstructor
void ASZoneTips::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) ASZoneTips;
}

// InternalConstructor
void ASGadStickyCam::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) ASGadStickyCam;
}

// InternalConstructor
void ASGadMultiMinesLauncher::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) ASGadMultiMinesLauncher;
}

// Scaffolding for the link, not part of the unit.
void Driver_StringOwners(void *Storage)
{
    USPersistentData::InternalConstructor(Storage);
    ASZoneTips::InternalConstructor(Storage);
    ASGadStickyCam::InternalConstructor(Storage);
    ASGadMultiMinesLauncher::InternalConstructor(Storage);
    new ((EInternal *)Storage) AActor;
}
