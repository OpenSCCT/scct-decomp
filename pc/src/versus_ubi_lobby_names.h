// versus_ubi_lobby_names.h -- the names the ubi.com lobby client keeps to pick rooms by
//
// The class has no type information: its name and the names of its members are invented.

#ifndef VERSUS_UBI_LOBBY_NAMES_H
#define VERSUS_UBI_LOBBY_NAMES_H

#include "versus_ubi_text_stl.h"

// The lobby client, as far as its names go.
class LobbyClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    // HasName: whether a name is one of those asked for, or none was.
    bool HasName( const char* Name );

    // SetNames: takes the names from a text, where they stand between separators.
    void SetNames( const char* Text );

private:
    unsigned char unk_04[0x20];
    ExtAlloc::set<clDataText> Names;
};

#endif
