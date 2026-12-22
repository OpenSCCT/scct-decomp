#ifndef VERSUS_MGM_CONTENT_MAPS_H
#define VERSUS_MGM_CONTENT_MAPS_H

#include "versus_magma_library.h"

// The two maps a text content keeps. Names are invented; the types are what the node sizes and
// the element destructors show.
typedef std::map<INT, MagmaWideString, std::less<INT>,
    MagmaAllocator<std::pair<const INT, MagmaWideString> > > MgmTextMap;
typedef std::map<INT, INT, std::less<INT>, MagmaAllocator<std::pair<const INT, INT> > > MgmIndexMap;

#endif
