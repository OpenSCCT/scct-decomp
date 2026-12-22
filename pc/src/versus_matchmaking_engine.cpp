// versus_matchmaking_engine.cpp -- the matchmaking subsystem learns which engine it works for
//
// The names of the two virtual functions are invented: both are known only by their table slots.
#include "versus_viewport_classes.h"

struct UnkType_3923C0;
extern UnkType_3923C0 *unk_3923c0;      // the running game engine

// Core.Subsystem, as far as its virtual table goes.
class USubsystem : public UObject {
public:
    virtual void Tick(FLOAT DeltaTime);
};

// Engine.MatchmakingSubsystem
class UMatchmakingSubsystem : public USubsystem {
public:
    virtual FString GetLobbyName(INT Index);
    virtual void VirtualSlot24();
    virtual const TCHAR *GetServerAddress();
    virtual INT GetServerPort();
    virtual void SetEngine(UnkType_3923C0 *Engine);
    virtual void EngineSet();
};

// UMatchmakingSubsystem::SetEngine
void UMatchmakingSubsystem::SetEngine(UnkType_3923C0 *Engine)
{
    unk_3923c0 = Engine;
    EngineSet();
}
