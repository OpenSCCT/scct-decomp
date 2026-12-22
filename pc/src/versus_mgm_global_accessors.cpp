// versus_mgm_global_accessors.cpp -- the interfaces the Magma library keeps: how the game gives
// them and how the library gets them
//
// The function names are invented, or the ones recorded callers already use.

struct MgmMenuSystem;
class MgmSoundPlayer;
class MgmObjectFactory;
class MgmHostObject;
class MgmResourceCache;

extern MgmMenuSystem *GMgmMenuSystem;
extern MgmSoundPlayer *GMgmSoundPlayer;
extern MgmObjectFactory *GMgmObjectFactory;
extern MgmHostObject *GMgmHost_c75ea4;
extern MgmResourceCache *GMgmResourceCache;

// SetMgmMenuSystem
void SetMgmMenuSystem(MgmMenuSystem *MenuSystem)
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
MgmHostObject *GetMgmHost()
{
    return GMgmHost_c75ea4;
}

// SetMgmHost
void SetMgmHost(MgmHostObject *Host)
{
    GMgmHost_c75ea4 = Host;
}

// GetMagmaResourceManager
MgmResourceCache *GetMagmaResourceManager()
{
    return GMgmResourceCache;
}
