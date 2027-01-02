// map_info_name.cpp -- the name of the file of a map
//
// The names are invented, except for MapName, which the strings of CMapInfo::Load give.
#include "../core/containers.h"

// VIEW: part of CMapInfo in map_info_views.h
class CMapInfo {
public:
    const TCHAR *GetMapName() const;

    INT unk_0;
    FString MapName;                                // 0x04
};

// CMapInfo::GetMapName -- the name of the map without its folder and extension
const TCHAR *CMapInfo::GetMapName() const
{
    return *MapName;
}
