// versus_gameservice_travel.h -- the travel launcher as the game service uses it
//
// The whole class is in versus_travel.h; its size and its constructor are what a caller needs.
#ifndef VERSUS_GAMESERVICE_TRAVEL_H
#define VERSUS_GAMESERVICE_TRAVEL_H

#include "versus_gameservice.h"

enum ETravelType { TRAVEL_Absolute, TRAVEL_Partial, TRAVEL_Relative };

class APlayerController;
class UEngine;

class UPlayer {
public:
    BYTE               unk_0[0x30];
    APlayerController *Actor;
};

// Contacts a host before the player travels there.
class FTravelLauncher {
public:
    BYTE               unk_0[0x4];
    class ULevel      *Level;
    APlayerController *Actor;
    UPlayer           *Player;
    FString            URL;
    UBOOL              bItems;
    ETravelType        TravelType;
    UEngine           *Engine;
    UBOOL              unk_28;
    bool               bOwnNetDriver;
    bool               unk_2d;
    DOUBLE             StartTime;
    bool               bAnswered;
    class UObject     *Connection;
    bool               bMasterDriver;
    class UObject     *NetDriver;

    FTravelLauncher(UPlayer *InPlayer, FString InURL, UBOOL bInItems, ETravelType InTravelType,
                    UEngine *InEngine, UBOOL bExtra);
    void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
};

extern FTravelLauncher *GTravelLauncher;    // 0x10c8bbf4

#endif // VERSUS_GAMESERVICE_TRAVEL_H
