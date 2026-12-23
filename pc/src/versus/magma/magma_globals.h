// magma_globals.h -- the interfaces the Magma library keeps, and how the game gives them
//
// The names are invented.
#ifndef VERSUS_MAGMA_MAGMA_GLOBALS_H
#define VERSUS_MAGMA_MAGMA_GLOBALS_H

#include "factory.h"
#include "../menus/mgm_menu_system.h"

// Plays the sounds of the menus. Vtable at VA 0x10c032f8.
class MgmSoundPlayer {
public:
    virtual ~MgmSoundPlayer() {}
    virtual void PlayerSlot1(INT, INT);
    virtual void PlaySound(INT Sound);
};

extern MgmHost *GMgmHost;
extern MgmSoundPlayer *GMgmSoundPlayer;
extern MgmFontCache *GMgmFontCache;

// The text every font file starts with.
extern const char *GMgmFontTag;

// What stands between a font's name and a page's number: one space, in writable data.
extern char GMgmPageSeparator[];

void SetMgmMenuSystem(FMagmaManager *MenuSystem);
void SetMgmSoundPlayer(MgmSoundPlayer *Player);
void SetMgmHost(MgmHost *Host);

void CreateMgmInterpolator();
void CreateMgmTimings();
void CreateMgmRenderState();
void DestroyMgmRenderState();
void CreateMgmFontCache(MgmFontFactory *Factory);
void CreateMgmObjectFactory(MgmContentFactory *Contents, MgmReaderFactory *Readers,
    MgmActionFactory *Actions);

// Each destroys one of the interfaces.
void MagmaShutdownA();
void MagmaShutdownB();
void MagmaShutdownC();
void MagmaShutdownD();

inline void DestroyMgmTimings()
{
    delete GMgmTimings;
    GMgmTimings = 0;
}

#endif
