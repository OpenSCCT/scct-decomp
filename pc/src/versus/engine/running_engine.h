// running_engine.h -- the game engine that the online service works for (Versus)
#ifndef VERSUS_ENGINE_RUNNING_ENGINE_H
#define VERSUS_ENGINE_RUNNING_ENGINE_H

class ULevel;
class UMatchmakingSubsystem;
struct FUbiNotices;

// The object that UMatchmakingSubsystem::SetEngine is given: the program's UGameEngine, of which
// the service and the network code read these members only.
struct UnkType_3923C0 {
    BYTE                   unk_0[0x40];
    UMatchmakingSubsystem *Matchmaking;     // 0x40, Engine.Engine.Matchmaking
    BYTE                   unk_44[0x130 - 0x44];
    ULevel                *Level;           // 0x130, the level being played
    BYTE                   unk_134[0x4];
    ULevel                *Entry;           // 0x138, the level before a game
    BYTE                   unk_13c[0x184 - 0x13c];
    FUbiNotices           *Notices;         // 0x184, what the menus have to show
};

extern UnkType_3923C0 *unk_3923c0;

#endif
