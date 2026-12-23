// versus_vd8_item_0090.cpp -- the engine's menu system: what it gives the Magma library at its start
#include "versus_magma_system.h"
#include "versus_magma_text.h"

// FMagmaManager::FMagmaManager
FMagmaManager::FMagmaManager()
    : Engine(0)
    , Viewport(0)
{
    CreateMgmObjectFactory(new FMagmaContentFactory, new MgmReaderFactory, new MgmActionFactory);
    CreateMgmInterpolator();
    SetMgmHost(new FMagmaHost);
    CreateMgmFontCache(new FMagmaFontFactory);
    SetMgmSoundPlayer(new FMagmaSoundPlayer);
}

// Scaffolding for the LTCG link, not part of the unit.
void Escape(void *);

// MgmFontCache::GetFont is a unit of its own here.
void Driver_14c0d0(MgmFontCache *Cache, INT Index)
{
    MgmFontReference Font = Cache->GetFont(Index);
    Escape(&Font);
}

void Driver_14c100(FMagmaManager *Manager)
{
    Escape(&GMalloc);
    Manager->FMagmaManager::FMagmaManager();
}
