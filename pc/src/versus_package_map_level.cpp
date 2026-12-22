// versus_package_map_level.cpp -- how a level's package map sends objects over a connection
typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef unsigned int BITFIELD;

enum { INDEX_NONE = -1 };
enum { MAX_CHANNELS = 511 };
enum { MAX_ACTOR_CHANNELS = 4 };
enum { CHTYPE_Actor = 2 };

class UClass;
class UObject;
class UNetConnection;

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *V, INT Length);
    virtual void SerializeBits(void *V, INT LengthBits);
    virtual void SerializeInt(DWORD &Value, DWORD Max);

    INT   ArVer;
    INT   ArNetVer;
    INT   ArLicenseeVer;
    UBOOL ArIsLoading;          // +0x10
    BYTE  unk_14[0x2c - 0x14];
    UBOOL ArIsError;            // +0x2c

    UBOOL IsLoading() const { return ArIsLoading; }
    UBOOL IsError() const { return ArIsError; }
};

#define SLOT(n) virtual void VirtualSlot##n();

class UObject {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10)
    SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19) SLOT(20)
    SLOT(21)

    BYTE    unk_4[0x24 - 0x4];
    UClass *Class;              // +0x24

    UBOOL IsA(const UClass *Base) const;
};

class UClass : public UObject {
public:
    UClass *SuperClass;         // +0x28
};

inline UBOOL UObject::IsA(const UClass *Base) const
{
    for (const UClass *Test = Class; Test; Test = Test->SuperClass)
        if (Test == Base)
            return 1;
    return 0;
}

template<class T> inline T *Cast(UObject *Object)
{
    return Object && Object->IsA(&T::PrivateStaticClass) ? (T *)Object : 0;
}

class UChannel : public UObject {
public:
    UNetConnection *Connection; // +0x28
    INT             ChIndex;
    BYTE            unk_30[0x54 - 0x30];
    _WORD           ChType;     // +0x54
    BYTE            OpenTemporary : 1;
    BYTE            OpenedLocally : 1;
    BYTE            Broken : 1;
    BYTE            bTornOff : 1;
    BYTE            OpenAcked : 1;
    BYTE            Closing : 1;
};

class AActor;

class UActorChannel : public UChannel {
public:
    BYTE    unk_58[0x5c - 0x58];
    AActor *Actor;              // +0x5c
};

class UNetConnection : public UObject {
public:
    BYTE      unk_28[0xef0 - 0x28];
    UChannel *Channels[MAX_CHANNELS];
};

// The channel an actor has on one connection.
struct FActorNetChannel {
    UNetConnection *ActorConnection;
    UActorChannel  *NetChannel;
};

class AActor : public UObject {
public:
    static UClass PrivateStaticClass;

    UActorChannel *FindNetChannel(UNetConnection *Connection);

    BYTE             unk_28[0x10c - 0x28];
    FActorNetChannel ActorNetChannels[MAX_ACTOR_CHANNELS];
    BYTE             unk_12c[0x2e8 - 0x12c];
    BITFIELD         bMustInitNetChannels : 1;  // +0x2e8
    BITFIELD         unk_2e8_1 : 10;
    BITFIELD         bStatic : 1;
    BITFIELD         unk_2e8_12 : 2;
    BITFIELD         bNoDelete : 1;
};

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
__declspec(noinline) UActorChannel *AActor::FindNetChannel(UNetConnection *Connection)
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
        return Actor->FindNetChannel(Connection) != 0;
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
        UActorChannel *Channel = Actor->FindNetChannel(Connection);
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
