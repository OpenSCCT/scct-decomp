// package_map_level.cpp -- how a level's package map sends objects over a connection
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/archive.h"
#include "object.h"
#include "../actor/actor_types.h"
#include "../actor/actor.h"
#include "../net/channels.h"
#include "uclass.h"


enum { INDEX_NONE = -1 };
enum { MAX_ACTOR_CHANNELS = 4 };

#define SLOT(n) virtual void VirtualSlot##n();

inline UBOOL UObject::IsA(UClass *Base) const
{
    for (const UClass *Test = Class; Test; Test = Test->GetSuperClass())
        if (Test == Base)
            return 1;
    return 0;
}

template<class T> inline T *Cast(UObject *Object)
{
    return Object && Object->IsA(&T::PrivateStaticClass) ? (T *)Object : 0;
}

class UPackageMap : public UObject {
public:
    SLOT(22)
    virtual UBOOL CanSerializeObject(UObject *Object);
    virtual UBOOL SerializeObject(FArchive &Ar, UClass *Class, UObject *&Object);
    virtual INT ObjectToIndex(UObject *Object);
    virtual UObject *IndexToObject(INT Index, UBOOL Load);

    BYTE  unk_28[0x6c - 0x28];
    DWORD MaxObjectIndex;       // +0x6c
};

class UPackageMapLevel : public UPackageMap {
public:
    virtual UBOOL CanSerializeObject(UObject *Object);
    virtual UBOOL SerializeObject(FArchive &Ar, UClass *Class, UObject *&Object);

    UNetConnection *Connection; // +0x70
};
#undef SLOT

// The channel the actor has on the connection. The retail function is at 0x92150.
__declspec(noinline) UActorChannel *AActor::FindChannel(UNetConnection *Connection)
{
    if (bMustInitNetChannels)
        return 0;
    for (INT i = 0; i < MAX_ACTOR_CHANNELS; i++) {
        if (ActorNetChannels[i].ActorConnection == Connection)
            return ActorNetChannels[i].NetChannel;
    }
    return 0;
}

// UPackageMapLevel::CanSerializeObject (name inferred): an actor made during play can only be sent
// by its channel.
UBOOL UPackageMapLevel::CanSerializeObject(UObject *Object)
{
    AActor *Actor = Cast<AActor>(Object);
    if (Actor && !Actor->bStatic && !Actor->bNoDelete)
        return Actor->FindChannel(Connection) != 0;
    return 1;
}

// UPackageMapLevel::SerializeObject (name inferred): an actor made during play goes as the index of
// its channel, anything else as an index into the packages. Returns whether the other end is known
// to have the object.
UBOOL UPackageMapLevel::SerializeObject(FArchive &Ar, UClass *Class, UObject *&Object)
{
    DWORD Index = 0;
    if (Ar.IsLoading()) {
        Object = 0;
        BYTE bChannel = 0;
        Ar.SerializeBits(&bChannel, 1);
        if (bChannel) {
            Ar.SerializeInt(Index, MAX_CHANNELS);
            if (Index == 0) {
                Object = 0;
                return 1;
            }
            UChannel *Channel = Connection->Channels[Index];
            if (!Ar.IsError() && Index < MAX_CHANNELS && Channel &&
                Channel->ChType == CHTYPE_Actor && !Channel->Closing)
                Object = ((UActorChannel *)Channel)->Actor;
        } else {
            Ar.SerializeInt(Index, MaxObjectIndex);
            if (!Ar.IsError())
                Object = IndexToObject(Index, 1);
        }
        if (Object && Class && !Object->IsA(Class))
            Object = 0;
        return 1;
    }
    AActor *Actor = Cast<AActor>(Object);
    if (Actor && !Actor->bStatic && !Actor->bNoDelete) {
        BYTE bChannel = 1;
        Ar.SerializeBits(&bChannel, 1);
        UActorChannel *Channel = Actor->FindChannel(Connection);
        UBOOL bMapped = 0;
        if (Channel) {
            Index = Channel->ChIndex;
            bMapped = Channel->OpenAcked;
        }
        Ar.SerializeInt(Index, MAX_CHANNELS);
        return bMapped;
    }
    if (Object && (Index = ObjectToIndex(Object)) != INDEX_NONE) {
        BYTE bChannel = 0;
        Ar.SerializeBits(&bChannel, 1);
        Ar.SerializeInt(Index, MaxObjectIndex);
    } else {
        BYTE bChannel = 1;
        Ar.SerializeBits(&bChannel, 1);
        Ar.SerializeInt(Index, MAX_CHANNELS);
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Escape(void *);
void Driver_PackageMapLevel(void *Mem) { Escape(new (Mem) UPackageMapLevel); }
