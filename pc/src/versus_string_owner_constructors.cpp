// versus_string_owner_constructors.cpp -- constructors of the script classes that hold arrays
// of strings
//
// The only work left to each constructor is its vtable, its parent and the element constructors
// of the string arrays, which leave the strings alone.
#include "versus_object_construction.h"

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

class ASecurity : public AActor {
public:
    ASecurity() {}
    virtual ~ASecurity();
    static void InternalConstructor(void *Storage);

    INT LastType;
    FStringNoInit LastParams[2];
};

class APlayerController : public AActor {
public:
    APlayerController() {}
    virtual ~APlayerController();
    static void InternalConstructor(void *Storage);

    BYTE unk_2f8[0x54c - 0x2f8];
    FStringNoInit ProgressMessage[4];
};

struct FConsoleMessage {
    FConsoleMessage() {}
    FStringNoInit Text;
    DWORD TextColor;
    FLOAT MessageLife;
    class APlayerReplicationInfo *PRI;
    INT MsgType;
};

class AHUD : public AActor {
public:
    AHUD() {}
    virtual ~AHUD();
    static void InternalConstructor(void *Storage);

    BYTE unk_2f8[0x4];
    FConsoleMessage TextMessages[8];
};

// The input class: it holds one string for each of the 256 input keys. The class name is
// inferred from that; its vtable is at 0x10c077c8.
class UInput : public UObject {
public:
    UInput() {}
    virtual ~UInput();
    static void InternalConstructor(void *Storage);

    BYTE unk_28[0xc];
    FStringNoInit Bindings[256];
};

class UConsole : public UObject {
public:
    UConsole() {}
    virtual ~UConsole();
    static void InternalConstructor(void *Storage);

    BYTE unk_28[0xc];
    BYTE ConsoleKey;
    INT HistoryTop;
    INT HistoryBot;
    INT HistoryCur;
    FStringNoInit TypedStr;
    FStringNoInit History[16];
    INT CmdHistoryTop;
    INT CmdHistoryBot;
    INT CmdHistoryCur;
    FStringNoInit CmdHistory[16];
};

// InternalConstructor
void ASecurity::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) ASecurity;
}

// InternalConstructor
void APlayerController::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) APlayerController;
}

// InternalConstructor
void AHUD::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) AHUD;
}

// InternalConstructor
void UInput::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UInput;
}

// InternalConstructor
void UConsole::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UConsole;
}

// Scaffolding for the link, not part of the unit.
void Driver_StringOwners(void *Storage)
{
    ASecurity::InternalConstructor(Storage);
    APlayerController::InternalConstructor(Storage);
    AHUD::InternalConstructor(Storage);
    UInput::InternalConstructor(Storage);
    UConsole::InternalConstructor(Storage);
    new ((EInternal *)Storage) AActor;
}
