// game_info_object.cpp -- construction and destruction of Engine.GameInfo
//
// Member names and offsets are those of the script package Engine. The constructor leaves every
// member to the class object; its unwind code and the destructor release the strings.
#include "../object/object_construction.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// An array member of a script class. The compiler writes its destructor.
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

// Engine.Info
class AInfo : public AActor {
public:
    AInfo() {}
    virtual ~AInfo();
};

// Engine.GameInfo.VoiceChatterInfo. The script structure ends after Id; the executable destroys
// an array of 12-byte elements.
struct FVoiceChatterInfo {
    UObject *Controller;
    BYTE     Id;
    BYTE     unk_8[0x4];
};

// Engine.GameInfo
class AGameInfo : public AInfo {
public:
    AGameInfo() {}
    virtual ~AGameInfo();
    static void InternalConstructor(void *Storage);

    BYTE                            unk_2f8[0x314 - 0x2f8];
    FStringNoInit                   BotMenuType;
    FStringNoInit                   RulesMenuType;
    FStringNoInit                   SettingsMenuType;
    FStringNoInit                   GameUMenuType;
    FStringNoInit                   MultiplayerUMenuType;
    FStringNoInit                   GameOptionsMenuType;
    FStringNoInit                   MapPrefix;
    FStringNoInit                   BeaconName;
    INT                             MaxSpectators;
    INT                             NumSpectators;
    INT                             MaxPlayers;
    INT                             NumPlayers;
    INT                             CurrentID;
    FStringNoInit                   DefaultPlayerName;
    FStringNoInit                   GameName;
    BYTE                            unk_3a0[0x3d4 - 0x3a0];
    TArrayNoInit<FVoiceChatterInfo> VoiceChatters;
    UObject                        *SecurityClass;
    FStringNoInit                   ScreenShotName;
    FStringNoInit                   DecoTextName;
    FStringNoInit                   Acronym;
    FStringNoInit                   GIPropsDisplayText[11];
    FStringNoInit                   GIPropsExtras[2];
};

// AGameInfo::~AGameInfo
AGameInfo::~AGameInfo()
{
    ConditionalDestroy();
}

// InternalConstructor
void AGameInfo::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) AGameInfo;
}

// Scaffolding for the link, not part of the units.
void Driver_GameInfo(void *Storage, AGameInfo *Info)
{
    AGameInfo::InternalConstructor(Storage);
    AGameInfo::InternalConstructor(Info);
    new ((EInternal *)Storage) AActor;
    Info->AGameInfo::~AGameInfo();
}
