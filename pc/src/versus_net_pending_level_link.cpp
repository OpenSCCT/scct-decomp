// versus_net_pending_level_link.cpp -- the start of a pending level, linked in as context
//
// The allocator is the function of the unit at 0xedec0. The constructor is a FAKEMATCH: it stands
// for retail's at RVA 0xca160, which also starts the connection. Both give the game engine
// retail's register conventions. Never a unit of its own.
#include "versus_game_engine_layout.h"

void *UNetPendingLevel::operator new(unsigned int Size, UObject *Outer, FName Name, DWORD Flags)
{
    return StaticAllocateObject(StaticClass(), Outer, Name, Flags, 0, GError, 0, 0);
}

// The constructor of the unit at 0xf4e30, without the level's other lists.
__declspec(noinline) ULevelBase::ULevelBase(UEngine *InEngine, const FURL &InURL)
    : Engine(InEngine), URL(InURL)
{
}

inline UPendingLevel::UPendingLevel(UEngine *InEngine, const FURL &InURL)
    : ULevelBase(InEngine, InURL)
{
}

UNetPendingLevel::UNetPendingLevel(UEngine *InEngine, const FURL &InURL)
    : UPendingLevel(InEngine, InURL)
{
    Error = L"";
    NetDriver = 0;
    UClass *NetDriverClass = StaticLoadClass(StaticClass(), 0, NAME_None, NAME_None, NAME_None, 0,
                                             1, 0);
    NetDriver = (UNetDriver *)StaticAllocateObject(NetDriverClass, GetTransientPackage(),
                                                   NAME_None, 0, 0, GError, 0, 0);
    if (NetDriver && !NetDriver->ServerConnection) {
        delete NetDriver;
        NetDriver = 0;
    }
}
