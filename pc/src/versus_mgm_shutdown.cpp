// versus_mgm_shutdown.cpp -- destroys two of the interfaces the game gives the MGM library

#include "versus_mgm_globals.h"

// MagmaShutdownD
void MagmaShutdownD()
{
    delete GMgmSoundPlayer;
}

// MagmaShutdownA
void MagmaShutdownA()
{
    delete GMgmHost;
    GMgmHost = 0;
}
