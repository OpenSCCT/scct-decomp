// player_class.h -- the class object of UPlayer, for the functions that ask for it
#ifndef VERSUS_ENGINE_PLAYER_CLASS_H
#define VERSUS_ENGINE_PLAYER_CLASS_H

#include "player.h"

inline UClass *UPlayer::StaticClass()
{
    return &PrivateStaticClass;
}

#endif // VERSUS_ENGINE_PLAYER_CLASS_H
