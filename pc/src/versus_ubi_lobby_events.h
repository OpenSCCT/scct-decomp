// versus_ubi_lobby_events.h -- what the lobby client of the ubi.com library tells the game
//
// clLobbyCallbacks and clLobbyCB are named by the type information of the
// image. The client has none: its name and the names of its members are invented, as are the
// names of the callbacks. A reader carries the number of the message type it waits for.

#ifndef VERSUS_UBI_LOBBY_EVENTS_H
#define VERSUS_UBI_LOBBY_EVENTS_H

#include "versus_ubi_lobby_client.h"

namespace _STL {
    template <class T, class A>
    inline vector<T, A>::~vector()
    {
    }
}

// FAKEMATCH: the original makes this constructor from the template. The compiler tracks which of the
// functions it has compiled can throw. A member of a template waits for the end of the file, a
// member written out for one type follows its first use, and the image shows that the constructor
// was compiled before these messages. How the original got it there is open.
template <>
inline clPointerList<clData*>::clPointerList()
{
}

#endif
