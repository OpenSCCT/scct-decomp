// shutdown.cpp -- destroys two of the interfaces the game gives the MGM library

#include "magma_globals.h"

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
