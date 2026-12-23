// gameservice_travel.h -- the travel launcher as the game service uses it
//
// The whole class is in engine/travel.h; its size and its constructor are what a caller needs.
#ifndef VERSUS_SERVICE_GAMESERVICE_TRAVEL_H
#define VERSUS_SERVICE_GAMESERVICE_TRAVEL_H

#include "gameservice.h"
#include "travel_globals.h"
#include "travel_classes.h"

class APlayerController;
class UEngine;

inline void *__cdecl operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }

class UPlayer {
public:
    BYTE               unk_0[0x30];
    APlayerController *Actor;
};

#endif // VERSUS_GAMESERVICE_TRAVEL_H
