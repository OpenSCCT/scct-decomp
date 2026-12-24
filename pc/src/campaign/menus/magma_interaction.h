// magma_interaction.h -- USCMagmaInteraction and its three classes, what ties the menus to a viewport
//
// The data members are those of the script classes.
#ifndef CAMPAIGN_MENUS_MAGMA_INTERACTION_H
#define CAMPAIGN_MENUS_MAGMA_INTERACTION_H

#include "../core/containers.h"
#ifndef __PLACEMENT_NEW_INLINE
#define __PLACEMENT_NEW_INLINE
#endif
#include "../engine/engine.h"
#include "../engine/viewport.h"
#include "../input/interactions.h"

namespace magma {
class Id;
class Package;
}

class CMenuManager;
class USound;

// Engine.SCMagmaInteraction: 0x98 bytes. Vtable at VA 0x110d1020.
class USCMagmaInteraction : public UInteraction {
public:
    UViewport *GetViewport();                       // 0x10e220; the name is invented
    UGameEngine *GetEngine();                       // 0x10dce0; the name is invented
    // Materials of a package that the menus make from files. The names are invented.
    bool RemoveMaterial(magma::Package *Package, const magma::Id &Id);              // 0x10f320
    bool AddMaterial(magma::Package *Package, const char *Name, const char *FileName, const char *Option);  // 0x10fc40

    TArray<FString> m_arrMenuPackNames;             // 0x34
    INT m_pMenusManager;                            // 0x40
    BYTE m_eMenuPage;                               // 0x44
    USound *m_sndComputerSelect;                    // 0x48
    USound *m_sndPlayNavigateQInventory;            // 0x4c
    USound *m_sndPlayOpenQInventory;                // 0x50
    USound *m_sndPlayCloseQInventory;               // 0x54
    USound *m_sndOpenMenu;                          // 0x58
    USound *m_sndCloseMenu;                         // 0x5c
    USound *m_sndSelect;                            // 0x60
    USound *m_sndHighlight;                         // 0x64
    USound *m_sndOpenPopUp;                         // 0x68
    USound *m_sndScrollPopUp;                       // 0x6c
    USound *m_sndSelectPopUp;                       // 0x70
    USound *m_sndYes;                               // 0x74
    USound *m_sndNo;                                // 0x78
    USound *m_sndProfileLetter;                     // 0x7c
    USound *m_sndProfileName;                       // 0x80
    USound *m_sndOpenSoundMenu;                     // 0x84
    USound *m_sndCloseSoundMenu;                    // 0x88
    TArray<USound *> m_sndMusicList;                // 0x8c
};

// EchelonMenus.SCMagmaInteractionSPGame: 0x98 bytes. Vtable at VA 0x110dee90.
class USCMagmaInteractionSPGame : public USCMagmaInteraction {
public:
};

// EchelonMenus.SCMagmaInteractionMPGame: 0xa4 bytes. Vtable at VA 0x110deb60.
class USCMagmaInteractionMPGame : public USCMagmaInteraction {
public:
    TArray<INT> m_arrMenusManager;                  // 0x98
};

// EchelonMenus.SCMagmaInteractionPREGame.SongData: a piece of the soundtrack and the map that it belongs to
struct FSongData {
    INT m_iMapId;
    FString m_strSongName;
    USound *m_sndSong;
};

// EchelonMenus.SCMagmaInteractionPREGame: 0xa8 bytes. Vtable at VA 0x110ded10.
class USCMagmaInteractionPREGame : public USCMagmaInteraction {
public:
    BITFIELD m_bNoCoopMenu : 1;                     // 0x98
    TArray<FSongData> m_arrSoundtrackList;          // 0x9c
};

#endif // CAMPAIGN_MENUS_MAGMA_INTERACTION_H
