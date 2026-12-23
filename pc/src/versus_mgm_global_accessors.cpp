// versus_mgm_global_accessors.cpp -- the interfaces the Magma library keeps: how the game gives
// them and how the library gets them
//
// The function names are invented, or the ones recorded callers already use.

#include "versus_mgm_globals.h"

// SetMgmMenuSystem
void SetMgmMenuSystem(FMagmaManager *MenuSystem)
{
    GMgmMenuSystem = MenuSystem;
}

// SetMgmSoundPlayer
void SetMgmSoundPlayer(MgmSoundPlayer *Player)
{
    GMgmSoundPlayer = Player;
}

// GetMgmObjectFactory
MgmObjectFactory *GetMgmObjectFactory()
{
    return GMgmObjectFactory;
}

// GetMgmHost
MgmHost *GetMgmHost()
{
    return GMgmHost;
}

// SetMgmHost
void SetMgmHost(MgmHost *Host)
{
    GMgmHost = Host;
}

// GetMgmFontCache
MgmFontCache *GetMgmFontCache()
{
    return GMgmFontCache;
}
